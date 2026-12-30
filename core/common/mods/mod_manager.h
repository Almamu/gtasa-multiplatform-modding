// The mod manager (spec 006, data-model.md "Mod",
// contracts/log-format-delta.md): finds the mods in the mods folder, checks and
// loads them in id order, dispatches the lifecycle events on the main thread,
// keeps per-mod statistics and state, and unloads them at stop.
// Platform-neutral: the platform hands it a GameBackend, the folders and a log
// sink, and calls frame()/game_end(). It also keeps what mods hand to gtasamf's
// UI (toasts, pages, debug entries, textures); the UI reads those through the
// accessors below.
#pragma once

#include <chrono>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "common/log_format.h"
#include "common/mods/game_backend.h"
#include "common/mods/handles.h"
#include "common/mods/host_api.h"
#include "common/mods/manifest.h"
#include "common/mods/runtime.h"
#include "common/mods/storage.h"

namespace gtasamf::mods {

enum eModState {
  MOD_STATE_FAILED,
  MOD_STATE_CHECKED,
  MOD_STATE_RUNNING,
  MOD_STATE_DISABLED
};
const char *ToString(eModState s);

// Per callback kind: calls, total and max microseconds.
struct CCallStats {
  uint64_t m_nCalls = 0, m_nTotalUs = 0, m_nMaxUs = 0;
  void Add(uint64_t us) {
    ++m_nCalls;
    m_nTotalUs += us;
    if (us > m_nMaxUs)
      m_nMaxUs = us;
  }
};

enum eEvent {
  EVENT_LOADED,
  EVENT_GAME_START,
  EVENT_FRAME,
  EVENT_GAME_END,
  EVENT_DEBUG_ACTION,
  EVENT_UNLOADING
};
inline constexpr int EVENT_COUNT = 6;
const char *ExportName(eEvent e); // "gtasamf_on_loaded", ...

struct CModRecord {
  std::string m_Folder; // the folder's name
  std::string
      m_Id; // the manifest's id, or the folder name when the check failed early
  CManifest m_Manifest;
  eModState m_State = MOD_STATE_FAILED;
  std::string m_Failure;  // why it failed (check or fault)
  bool m_bEnabled = true; // gtasamf/mods.ini
  uint32_t m_nFaults = 0;
  CCallStats m_aStats[EVENT_COUNT];

  // while running
  std::unique_ptr<CModule> m_Module;
  std::unique_ptr<CInstance> m_Instance;
  std::unique_ptr<CModContext> m_Context;
  CSettings m_Settings;
  bool m_aExports[EVENT_COUNT] = {};
  bool m_bGameStarted =
      false;           // on_game_start went out to this mod in the current game
  bool m_bRan = false; // was running at some point (MOD_STATS at stop)
};

// What mods give the UI (data-model.md "Mod page", "Notification", "Debug
// entry").
struct CTexture {
  int m_nWidth = 0, m_nHeight = 0;
  std::vector<uint8_t> m_Rgba;
};
struct CPageItem {
  int32_t m_nKind = 0; // GTASAMF_ITEM_*
  Handle m_Texture = 0;
  std::string m_Text;
};
struct CPage {
  std::string m_Title;
  std::vector<CPageItem> m_Items;
};
struct CNotification {
  OwnerId m_Owner = -1;
  std::string m_Text;
  Handle m_Texture = 0;
  float m_fSeconds = 0;
  int64_t m_nUntilMs =
      0; // set when first shown (ModManager::now_ms); 0: still queued
};
enum eDebugKind {
  DEBUG_KIND_I32,
  DEBUG_KIND_F32,
  DEBUG_KIND_BOOL,
  DEBUG_KIND_TEXT,
  DEBUG_KIND_ACTION
};
struct CDebugEntry {
  eDebugKind m_Kind = DEBUG_KIND_I32;
  std::string m_Name;
  uint32_t m_nOffset = 0,
           m_nCapacity = 0; // into the mod's memory (not for actions)
  int32_t m_nImin = 0, m_nImax = 0, m_nAction = 0;
  float m_fFmin = 0, m_fFmax = 0;
};

inline constexpr size_t MAX_PAGE_TITLE = 64, MAX_PAGE_ITEMS = 64,
                        MAX_ITEM_TEXT = 256;
inline constexpr size_t MAX_NOTIFY_TEXT = 256, MAX_NOTIFICATIONS = 8;
inline constexpr int MAX_TEXTURE_SIDE = 1024;
inline constexpr size_t MAX_DEBUG_NAME = 64, MAX_DEBUG_TEXT = 4096;

struct CModManagerConfig {
  CStoragePaths m_Paths;
  bool m_bDevMode = false;
};

using ModLogSink = std::function<void(eLogLevel, const char *pEvent,
                                      const std::string &message)>;

class CModManager {
public:
  CModManager(CGameBackend &backend, ModLogSink log);
  ~CModManager();
  CModManager(const CModManager &) = delete;
  CModManager &operator=(const CModManager &) = delete;

  // MODS, MOD_CAPABILITY, then per folder MOD_FOUND/MOD_REJECTED, and
  // MOD_LOADED for each enabled mod once its on_loaded returned. False (MODS
  // state=unavailable) when the engine can't start; the game goes on without
  // mods.
  bool Start(const CModManagerConfig &config);
  // on_unloading, MOD_UNLOADED, MOD_STATS for every mod that ran; then the
  // engine stops.
  void Stop();

  // Once per frame on the main thread. A game running now and not on the
  // previous frame (or after game_end) is a new game: on_game_start(0) first,
  // then on_frame(dt).
  void Frame(float dtSeconds);
  // The game shut down or restarted: on_game_end to every mod that got
  // on_game_start.
  void GameEnd();
  // The player turns a mod on or off (research R12), at once: off sends
  // on_unloading and removes everything the mod made; on loads it (on_loaded,
  // and on_game_start(1) during a game). Saved in gtasamf/mods.ini. A mod that
  // faulted is off until turned on again; one whose checks failed can't be
  // turned on. Returns false, with the reason, when nothing changed.
  bool SetEnabled(std::string_view id, bool on, std::string *pWhy = nullptr);
  // A debug-menu action of a mod (the UI).
  void DebugAction(OwnerId owner, int32_t id);
  // The debug menu (T055): an entry's value, as the bytes it has in its mod's
  // memory, read or written between frames. False when the entry isn't a live
  // one of `owner`, the mod isn't running, or `size` is more than the entry
  // holds.
  bool DebugRead(OwnerId owner, Handle entry, void *pOut, uint32_t size);
  bool DebugWrite(OwnerId owner, Handle entry, const void *pIn, uint32_t size);

  bool Started() const { return m_Runtime != nullptr; }
  const std::vector<std::unique_ptr<CModRecord>> &Mods() const {
    return m_Mods;
  }
  CModRecord *Find(std::string_view id);
  CModRecord *Record(OwnerId owner);
  const CModManagerConfig &Config() const { return m_Config; }

  // --- for the host functions (host_api.cpp) ---
  CGameBackend &Backend() { return m_Backend; }
  void Log(eLogLevel level, const char *pEvent, const std::string &message) {
    m_Log(level, pEvent, message);
  }
  int64_t NowMs() const;
  int32_t Frames() const { return m_nFrames; }
  // A fatal argument or a native fault inside a host function: ends the current
  // call as a trap; the manager then disables the mod with this reason.
  void FaultInCall(CModContext &ctx, const char *pWhere,
                   const std::string &what);

  CHandleTable<int32_t> &Blips() {
    return m_Blips;
  } // value: the game's blip id
  CHandleTable<CTexture> &Textures() { return m_Textures; }
  CHandleTable<CPage> &Pages() { return m_Pages; }
  CHandleTable<CDebugEntry> &DebugEntries() { return m_Debug; }
  std::deque<CNotification> &Notifications() { return m_Notifications; }

  // The shared gang-war policy (data-model.md): the last call wins. Returns
  // kOverridden when another running mod had set this field to a different
  // value.
  int32_t SetPolicyFightable(OwnerId owner, int gang, bool on);
  int32_t SetPolicyDefensive(OwnerId owner, bool on);
  int32_t SetPolicyColour(OwnerId owner, int mode);
  const CGangPolicy &Policy() const { return m_Policy; }

private:
  void Discover();
  void Load(CModRecord &m);
  void Unload(CModRecord &m, bool callUnloading);
  void ReleaseHandles(OwnerId owner);
  void SaveEnabledStates();
  // Calls an event export if the mod has it. False when the mod faulted (and is
  // now failed).
  bool Call(CModRecord &m, eEvent e, const std::vector<CValue> &args,
            ePhase phase);
  void OnFault(CModRecord &m, const char *pIn, const std::string &what);
  // Calls an export by name with a limit; false when the mod faulted.
  bool Invoke(CModRecord &m, const char *pName, const std::vector<CValue> &args,
              uint64_t limit, ePhase phase, CCallStats *pStats);
  // The language runtime of a script mod, parsed once (nullptr: not built into
  // this core).
  CModule *ScriptRuntime(eModKind kind, std::string *pError);

  // policy fields: 0..9 fightable[gang], 10 defensive, 11 colour
  struct CPolicySet {
    OwnerId m_Owner;
    int m_nValue;
    uint64_t m_nSeq;
  };
  int32_t SetPolicy(OwnerId owner, int field, int value);
  void RecomputePolicy();

  CGameBackend &m_Backend;
  ModLogSink m_Log;
  CModManagerConfig m_Config;
  std::unique_ptr<CRuntime> m_Runtime;
  std::unique_ptr<CModule> m_LuaRuntime, m_JsRuntime;
  std::vector<std::unique_ptr<CModRecord>>
      m_Mods; // id order; the index is the OwnerId
  bool m_bGameRunning = false;
  int32_t m_nFrames = 0;
  std::chrono::steady_clock::time_point m_Epoch =
      std::chrono::steady_clock::now();

  CHandleTable<int32_t> m_Blips{MAX_BLIPS};
  CHandleTable<CTexture> m_Textures{MAX_TEXTURES};
  CHandleTable<CPage> m_Pages{MAX_PAGES};
  CHandleTable<CDebugEntry> m_Debug{MAX_DEBUG_ENTRIES};
  std::deque<CNotification> m_Notifications;

  std::vector<CPolicySet> m_aPolicySets[12];
  uint64_t m_nPolicySeq = 0;
  CGangPolicy m_Policy = CGangPolicy::GameDefault();
};

} // namespace gtasamf::mods
