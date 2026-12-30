// The core's single record of every hook it installs in game code (constitution
// Principle IV; specs/004-asi-symbol-hooks, data-model.md,
// contracts/hook-registry.md). Platform-neutral: the writes go through a
// CodePatcher (the PC backend's, over MinHook), so this file is host-tested. PC
// DLL only: the embedded core hooks nothing.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "common/log_format.h"
#include "common/symbol_table.h"

namespace gtasamf {

// The lifecycle phases this feature hooks (spec FR-003).
// Menu and Input (005): after drawMenu and after CPad::UpdatePads, for the UI.
// 006: GangPolicy (the five gang-war functions replaced while a mod's policy
// differs from the game's) and HudDraw (after CHud::Draw: the mods'
// notifications in play). 008: Resources (the resource packs' points: archive
// reads, loose opens, sounds, tracks; contracts/embed-resources.md).
enum eHookPointId : uint8_t {
  HOOK_POINT_GAME_INIT,
  HOOK_POINT_PER_FRAME,
  HOOK_POINT_GAME_SHUTDOWN,
  HOOK_POINT_MENU,
  HOOK_POINT_INPUT,
  HOOK_POINT_GANG_POLICY,
  HOOK_POINT_HUD_DRAW,
  HOOK_POINT_RESOURCES
};
inline constexpr size_t HOOK_POINT_COUNT = 8;
const char *
ToString(eHookPointId id); // "game-init", "per-frame", "game-shutdown", "menu",
                           // "input", "gang-policy", "hud-draw", "resources"

// Before: the core runs, then the game's function (004). After: the game's
// function, then the core (005: the menu drawn, the pads read). Replace (006,
// FR-023): the detour runs instead of the game's function, a reimplementation
// from the decomp, and never calls the trampoline. Every kind hooks the
// function's first instruction only. The detour decides the order; the registry
// records it.
enum eHookKind : uint8_t { HOOK_BEFORE, HOOK_AFTER, HOOK_REPLACE };

enum eTargetState {
  TARGET_PENDING,
  TARGET_INSTALLED,
  TARGET_REFUSED,
  TARGET_REMOVED,
  TARGET_RESTORE_FAILED
};
const char *ToString(eTargetState s);

// One game function to hook: what the PC backend's list says
// (contracts/hook-registry.md).
struct CHookTargetSpec {
  eHookPointId m_Point;
  const char *m_pName;  // linker name, as the symbols file spells it
  void *m_pDetour;      // the function MinHook jumps to
  void **m_pTrampoline; // where MinHook puts the way back into the original
  eHookKind m_Kind = HOOK_BEFORE;
};

inline constexpr size_t HOOK_ORIGINAL_BYTES = 16;

// One target on this run (data-model "HookTarget").
struct CHookTarget {
  eHookPointId m_Point = HOOK_POINT_GAME_INIT;
  std::string m_Name;
  eHookKind m_Kind = HOOK_BEFORE;
  std::string
      m_Owner; // who installed it (Principle IV): "core/<point id>" here
  uint64_t m_nAddress = 0; // only from a `found` lookup
  std::array<uint8_t, HOOK_ORIGINAL_BYTES> m_Original{}; // read before hooking
  eTargetState m_State = TARGET_PENDING;
  std::string m_Reason; // why it was refused, or why restoring failed
  uint64_t m_nCalls = 0;
  uint64_t m_nTotalUs = 0;
  uint64_t m_nMaxUs = 0;
};

enum ePointState { POINT_INSTALLED, POINT_PARTIAL, POINT_UNAVAILABLE };
const char *ToString(ePointState s);

// Writes game code for the registry. The PC's is over MinHook
// (hook_patch_win32); tests fake it.
class CCodePatcher {
public:
  virtual ~CCodePatcher() = default;
  // Copies n bytes at addr; false when they can't be read.
  virtual bool Read(uint64_t addr, uint8_t *pOut, size_t n) = 0;
  // Inside the game executable's code (an executable section of the main
  // module).
  virtual bool IsCode(uint64_t addr) = 0;
  // On the thread that runs the game loop (research R4).
  virtual bool OnMainThread() = 0;
  // Hooks addr: "" on success, else the reason ("minhook MH_ERROR_...").
  virtual std::string Hook(uint64_t addr, void *pDetour,
                           void **pTrampoline) = 0;
  // Undoes hook(): "" on success, else the reason.
  virtual std::string Unhook(uint64_t addr) = 0;
};

using SymbolLookup = std::function<CLookupResult(std::string_view)>;

class CHookRegistry {
public:
  explicit CHookRegistry(CCodePatcher &patcher) : m_Patcher(patcher) {}

  // Every spec ends Installed or Refused (with the contract's reason); refusals
  // never throw and never change a byte. Targets keep the specs' order, so a
  // spec's index is its target's index.
  void InstallAll(const std::vector<CHookTargetSpec> &specs,
                  const SymbolLookup &lookup);

  // Undoes every Installed target and checks the bytes read back equal the
  // originals: Removed, or RestoreFailed. Idempotent.
  void RemoveAll();

  // A detour ran: counts and times it (target = the spec's index).
  void Fired(size_t target, uint64_t micros);

  // After a fault in a point's work (research R7): its work no longer runs.
  void Disable(eHookPointId point) {
    m_Disabled[static_cast<size_t>(point)] = true;
  }
  bool Disabled(eHookPointId point) const {
    return m_Disabled[static_cast<size_t>(point)];
  }

  const std::vector<CHookTarget> &Targets() const { return m_Targets; }
  ePointState PointState(eHookPointId point) const;

private:
  std::string Check(const CHookTargetSpec &spec, CHookTarget &t,
                    const SymbolLookup &lookup);

  CCodePatcher &m_Patcher;
  std::vector<CHookTarget> m_Targets;
  std::array<bool, HOOK_POINT_COUNT> m_Disabled{};
};

// The HOOK and HOOK_REMOVED lines (contracts/log-format-delta.md).
struct CHookLogLine {
  eLogLevel m_Level;
  std::string m_Event;
  std::string m_Message;
};
CHookLogLine FormatHookLine(const CHookTarget &t);
// game_frames: the frame counter's increase over per-frame's calls (< 0:
// unknown; ignored for other points).
CHookLogLine FormatHookRemoved(const CHookTarget &t, long long gameFrames);

} // namespace gtasamf
