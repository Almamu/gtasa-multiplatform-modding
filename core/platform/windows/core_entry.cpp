// Windows backend of the loader <-> core boundary
// (contracts/loader-core-abi.md, 1.1 delta). Two variants are built from this
// file:
// - gtasamf-core.dll (ASI path, PC 1.0 x86): identifies the game by the SHA-256
// of its exe and
//   never reads a host declaration (research R3);
// - gtasamf_embed (GTASAMF_EMBEDDED, linked into a host): identifies the game
// from the host's
//   declaration and never hashes the exe.
// start() never modifies the game, creates no threads and loads no DLLs (it may
// run under the Windows loader lock): the session log's writer thread starts
// only with a line logged after start() has returned (common/session_log.h).
// C++ exceptions and SEH faults are contained at the boundary.

#include <cstdio>
#include <filesystem>
#include <string>
#include <windows.h>

#include "common/core_start.h"
#include "common/mods/mods_session.h"
#include "gtasamf/boundary.h"
#include "log_sink_win32.h"

#if defined(GTASAMF_EMBEDDED)
#include "common/declared_build.h"
#if defined(GTASAMF_EMBEDDED)
#include "common/resources/embed_resource_backend.h"
#endif
#else
#include "common/build_catalog.h"
#include "exe_fingerprint.h"
#include "symbols_win32.h"
#include <memory>

#include "hook_dispatch.h"
#include "hook_patch_win32.h"
#include "pc_game_backend.h"
#include "pc_resources.h"
#include "pc_ui.h"
#endif

#ifndef GTASAMF_CORE_VERSION
#define GTASAMF_CORE_VERSION "0.0.0"
#endif
#ifndef GTASAMF_CORE_REVISION
#define GTASAMF_CORE_REVISION "unknown"
#endif

namespace gtasamf::pc {
namespace {

std::string Hex32(uint32_t v) {
  char buf[11];
  std::snprintf(buf, sizeof(buf), "0x%08x", v);
  return buf;
}

#if !defined(GTASAMF_EMBEDDED)
std::string Utf8(const wchar_t *pW) {
  if (!pW || !*pW)
    return {};
  int n = WideCharToMultiByte(CP_UTF8, 0, pW, -1, nullptr, 0, nullptr, nullptr);
  if (n <= 1)
    return {};
  std::string s(static_cast<size_t>(n - 1), '\0');
  WideCharToMultiByte(CP_UTF8, 0, pW, -1, s.data(), n, nullptr, nullptr);
  return s;
}

// The PC DLL: SHA-256 of the running exe against the build catalog (001).
CIdentification IdentifyExe(std::optional<Sha256Digest> &exeSha,
                            std::string &buildName) {
  std::string error;
  std::optional<CFingerprint> fp = FingerprintGameExe(error);
  if (!fp)
    return {{CORE_OUTCOME_FAILED, LOG_LEVEL_ERROR, error},
            "source=exe-hash platform=pc-win32-x86 error=\"" + error + "\""};
  exeSha = fp->m_Sha256; // kept for the symbols step (003 research R7)

  CBuildMatch match = Classify(fp->m_Sha256, fp->m_Platform, BuiltinCatalog());
  std::string detected =
      std::string("source=exe-hash platform=") + ToString(fp->m_Platform) +
      " sha256=" + ToHex(fp->m_Sha256) + " class=" + ToString(match.m_Kind);
  if (match.m_pEntry)
    detected += std::string(" name=\"") + match.m_pEntry->m_pName + "\"";
  if (match.m_pEntry)
    buildName = match.m_pEntry->m_pName;
  detected += " pe_timestamp=" + Hex32(fp->m_nPeTimestamp) +
              " image_size=" + std::to_string(fp->m_nImageSize) +
              " hash_ms=" + std::to_string(fp->m_nHashMs) +
              " exe=" + Utf8(fp->m_ExePath.c_str());
  return {DecideStartup(match), detected};
}
#endif

// How stop() leaves the session log's writer thread. The embedded core stops at
// the game's exit (or atexit) and joins it. The DLL stops in DllMain, under the
// loader lock, where a thread can't finish: it isn't joined, and at process
// exit it is already gone.
#if defined(GTASAMF_EMBEDDED)
CSessionLog::eCloseMode g_close_mode = CSessionLog::CLOSE_JOIN;
#else
CSessionLog::eCloseMode g_close_mode = CSessionLog::CLOSE_DETACH;
#endif

#if !defined(GTASAMF_EMBEDDED)
// 008: the game's folder (the exe's), where its relative paths and archives
// start
std::filesystem::path ExeFolder() {
  wchar_t buf[MAX_PATH];
  const DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
  return n ? std::filesystem::path(std::wstring(buf, n)).parent_path()
           : std::filesystem::current_path();
}
#endif

class CWin32Services final : public CPlatformServices {
public:
  void OpenLog(const gtasamf_loader_info &info) override {
    m_Log.Open(OpenLogFile(reinterpret_cast<const wchar_t *>(info.log_path)),
               HostLogFrom(info));
  }
  void Write(eLogLevel level, std::string_view event,
             std::string_view message) override {
    m_Log.Write(level, event, message);
  }
  void CloseLog() override { m_Log.Close(g_close_mode); }
  void LogAsync() override { m_Log.GoAsync(); }
  void LogSync() override { m_Log.GoSync(); }
  void FlushLog() override { m_Log.Flush(); }
  CIdentification Identify(const gtasamf_loader_info &info) override {
#if defined(GTASAMF_EMBEDDED)
    return IdentifyDeclared(info);
#else
    (void)info; // the DLL never trusts a declaration (FR-009)
    return IdentifyExe(m_ExeSha, m_BuildName);
#endif
  }
  // 006: <game folder>\\mods, and gtasamf's state where its log is (gtasamf\\,
  // or 001's fallback)
  std::optional<mods::CStoragePaths>
  ModPaths(const gtasamf_loader_info &info) override {
    wchar_t exe[MAX_PATH * 2];
    DWORD n = GetModuleFileNameW(
        nullptr, exe, static_cast<DWORD>(sizeof exe / sizeof exe[0]));
    if (n == 0 || n >= sizeof exe / sizeof exe[0])
      return std::nullopt;
    std::filesystem::path game = std::filesystem::path(exe).parent_path();
#if defined(GTASAMF_EMBEDDED)
    // Since 0.7.3: the host's game folder (gtasamf_embed_resources.game_dir)
    // when it gives one, and the state in it, not in the user folder (which
    // can be the game's data folder, sa_modern#6219): the state a version
    // before kept there (the log's folder's parent) is copied in once
    if (auto host = resources::embed::GameDir())
      game = *host;
    mods::CStoragePaths paths{game / L"mods", game / L"gtasamf"};
    if (info.log_path && info.log_path[0])
      paths.AdoptState(std::filesystem::path(
                           reinterpret_cast<const wchar_t *>(info.log_path))
                           .parent_path()
                           .parent_path());
    return paths;
#else
    std::filesystem::path state = game / L"gtasamf";
    if (info.log_path && info.log_path[0])
      state = std::filesystem::path(
                  reinterpret_cast<const wchar_t *>(info.log_path))
                  .parent_path()
                  .parent_path();
    return mods::CStoragePaths{game / L"mods", state};
#endif
  }
#if !defined(GTASAMF_EMBEDDED)
  // 003: the game build's symbols file next to the exe, for the exe that was
  // hashed.
  CSymbolsLoad LoadSymbols(const CIdentification &) override {
    if (!m_ExeSha)
      return {}; // can't happen: only a hashed, supported build gets here
    return LoadSymbolsWin32(*m_ExeSha);
  }
#if defined(GTASAMF_TEST_SYMBOL_PROBE)
  void AfterSymbols(const CSymbolTable &table) override {
    RunSymbolsProbe(table, *this);
  }
#endif
  // 004: the lifecycle hooks, installed on the thread that owns the game's
  // window (research R4)
  std::vector<CHookLogLine> InstallHooks(const CSymbolTable &table) override {
    m_Patcher = std::make_unique<CWin32CodePatcher>(GameWindowThread());
    m_Registry = std::make_unique<CHookRegistry>(*m_Patcher);
    m_Backend.Init(table); // 006: what mods read, by name from the symbols file
    m_Backend.GangWars().SetPatcher(m_Patcher.get(),
                                    [this](const CHookLogLine &l) {
                                      Write(l.m_Level, l.m_Event, l.m_Message);
                                    });
    m_bHaveBackend = true;
    m_Dispatch.m_pRegistry = m_Registry.get();
    m_Dispatch.m_pWork = &PhaseWork;
    m_Dispatch.m_pFault = &PhaseFault;
    m_Dispatch.m_pUser = this;
    CLookupResult frames = table.Lookup(FRAME_COUNTER_SYMBOL);
    m_Dispatch.m_pFrameCounter =
        frames.m_Status == LOOKUP_FOUND
            ? reinterpret_cast<const volatile uint32_t *>(
                  static_cast<uintptr_t>(frames.m_nAddress))
            : nullptr;
    SetDispatch(&m_Dispatch);
    m_Registry->InstallAll(PcHookSpecs(), [&table](std::string_view n) {
      return table.Lookup(n);
    });
    std::vector<CHookLogLine> lines;
    for (const CHookTarget &t : m_Registry->Targets())
      lines.push_back(FormatHookLine(t));
    // 008: the resource packs' hooks (contracts/embed-resources.md), each kind
    // on its own
    m_Resources.Install(
        *m_Patcher, table, ExeFolder(),
        [&lines](const CHookLogLine &l) { lines.push_back(l); });
    // 005: the UI, once both of its after-hooks are in
    std::string refused;
    for (eHookPointId p : {HOOK_POINT_MENU, HOOK_POINT_INPUT})
      if (refused.empty() && m_Registry->PointState(p) != POINT_INSTALLED)
        refused = ToString(p);
    m_Ui.Init(
        table, refused.empty(), refused,
        {GTASAMF_CORE_VERSION, GTASAMF_CORE_REVISION, m_BuildName,
         // the notice's game: the detected build ("GTA:SA PC 1.0 US
         // (compact)")
         m_BuildName.empty() ? std::string() : "GTA:SA " + m_BuildName},
        [this](eLogLevel l, const char *pE, const std::string &m) {
          Write(l, pE, m);
        },
        lines);
    return lines;
  }
  mods::CGameBackend *GameBackend() override {
    return m_bHaveBackend ? &m_Backend : nullptr;
  }
  resources::session::CKinds ResourceKinds() override {
    return m_Resources.Kinds();
  }
  resources::CStreamingAccess *ResourceStreaming() override {
    return m_Resources.Streaming();
  }
  std::vector<CHookLogLine> RemoveHooks() override {
    if (!m_Registry)
      return {};
    m_Backend.GangWars().Remove(); // 006: the gang-war replace hooks, if a
                                   // policy still had them in
    std::vector<CHookLogLine> resourceLines;
    m_Resources.Remove([&resourceLines](const CHookLogLine &l) {
      resourceLines.push_back(l);
    }); // 008
    m_Registry->RemoveAll();
    const long long frames = GameFrames();
    SetDispatch(nullptr);
    m_Ui.Shutdown(
        false); // RW is gone by now if CGame::Shutdown didn't run first
    m_Patcher->Shutdown();
    std::vector<CHookLogLine> lines;
    for (const CHookTarget &t : m_Registry->Targets())
      if (t.m_State == TARGET_REMOVED || t.m_State == TARGET_RESTORE_FAILED)
        lines.push_back(FormatHookRemoved(t, frames));
    lines.insert(lines.end(), resourceLines.begin(), resourceLines.end());
    return lines;
  }
#endif

private:
#if !defined(GTASAMF_EMBEDDED)
  // research R6: what each phase does in this feature (logged off the game's
  // thread, async)
  static void PhaseWork(eHookPointId point, size_t target, void *pUser) {
    auto *pSelf = static_cast<CWin32Services *>(pUser);
    if (point == HOOK_POINT_INPUT)
      return pSelf->m_Ui.AfterUpdatePads();
    if (point == HOOK_POINT_MENU)
      return pSelf->m_Ui.AfterDrawMenu();
    if (point == HOOK_POINT_HUD_DRAW)
      return pSelf->m_Ui.AfterHudDraw(); // 006: toasts in play
    // 006: the mods' game end, at the start of CGame::Shutdown and
    // ShutDownForRestart (both targets)
    if (point == HOOK_POINT_GAME_SHUTDOWN)
      mods::session::GameEnd();
    // CGame::Shutdown (not ShutDownForRestart): free the UI's rasters while RW
    // is still open
    if (point == HOOK_POINT_GAME_SHUTDOWN && target == 2)
      pSelf->m_Ui.Shutdown(true);
    if (point == HOOK_POINT_PER_FRAME) {
      mods::session::Frame();      // 006: the start of CGame::Process
      resources::session::Frame(); // 008: a pending pack change, live
      if (pSelf->m_bPerFrameSeen)
        return;
      pSelf->m_bPerFrameSeen = true;
      pSelf->Write(LOG_LEVEL_INFO, "PHASE", "point=per-frame first");
      return;
    }
    pSelf->Write(LOG_LEVEL_INFO, "PHASE",
                 std::string("point=") + ToString(point));
  }
  static void PhaseFault(eHookPointId point, const char *pWhat, void *pUser) {
    static_cast<CWin32Services *>(pUser)->Write(
        LOG_LEVEL_ERROR, "HOOK_FAULT",
        std::string("point=") + ToString(point) + " fault=" + pWhat +
            " action=disabled");
  }
#endif

  CSessionLog m_Log{&LocalTime};
#if !defined(GTASAMF_EMBEDDED)
  std::optional<Sha256Digest> m_ExeSha;
  std::unique_ptr<CWin32CodePatcher> m_Patcher;
  std::unique_ptr<CHookRegistry> m_Registry;
  CDispatchContext m_Dispatch;
  bool m_bPerFrameSeen = false;
  std::string m_BuildName;
  CPcUi m_Ui;
  CPcGameBackend m_Backend;
  bool m_bHaveBackend = false;
  CPcResources m_Resources; // 008
#endif
};

CWin32Services g_services;
CCoreSession g_session(g_services);

// SEH faults are contained too. Kept in frames without C++ objects, as __try
// requires.
gtasamf_i32 StartSeh(const gtasamf_loader_info *pInfo, unsigned long *pFault) {
  __try {
    return g_session.StartGuarded(pInfo);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *pFault = GetExceptionCode();
    return -1;
  }
}

gtasamf_i32 GTASAMF_CDECL StartEntry(const gtasamf_loader_info *pInfo) {
  unsigned long fault = 0;
  gtasamf_i32 rc = StartSeh(pInfo, &fault);
  if (rc == -1) {
    g_session.OnInternalFault("(seh " + Hex32(fault) + ")");
    return GTASAMF_START_FAILED;
  }
  return rc;
}

void StopSeh() {
  __try {
    g_session.StopGuarded();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void GTASAMF_CDECL StopEntry(void) { StopSeh(); }

const gtasamf_core_api G_API = {
    sizeof(gtasamf_core_api), GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR,
    GTASAMF_CORE_VERSION,     &StartEntry,       &StopEntry,
};

} // namespace
} // namespace gtasamf::pc

#if !defined(GTASAMF_EMBEDDED)
// Called from DllMain on DLL_PROCESS_DETACH. At process exit the loader no
// longer calls into the core (001 research R5), so the core records its own
// shutdown here.
void gtasamf_core_on_process_detach(bool processExit) {
  if (processExit)
    gtasamf::pc::g_close_mode = gtasamf::CSessionLog::CLOSE_ABANDON;
  gtasamf::pc::StopSeh();
}
#endif

extern "C" GTASAMF_CORE_EXPORT const gtasamf_core_api *
    GTASAMF_CDECL gtasamf_core_query(gtasamf_u16 /*loader_abi_major*/,
                                     gtasamf_u16 /*loader_abi_minor*/) {
  return &gtasamf::pc::G_API;
}
