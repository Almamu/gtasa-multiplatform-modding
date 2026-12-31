#include "common/core_start.h"
#include "common/resources/path_text.h"

#include <exception>
#include <stdexcept>

#include "common/mods/mods_session.h"

#ifndef GTASAMF_CORE_VERSION
#define GTASAMF_CORE_VERSION "0.0.0"
#endif
#ifndef GTASAMF_CORE_REVISION
#define GTASAMF_CORE_REVISION "unknown"
#endif

#if defined(GTASAMF_EMBEDDED)
#include "common/resources/embed_resource_backend.h"
#include "common/ui/ui_embed.h"
#endif

namespace gtasamf {

std::string AbiText() {
  return std::to_string(GTASAMF_ABI_MAJOR) + "." +
         std::to_string(GTASAMF_ABI_MINOR);
}

#if !defined(GTASAMF_EMBEDDED)
std::pair<eLogLevel, std::string> FormatSymbolsLine(const CSymbolsLoad &load) {
  const CSymbolTable &t = load.m_Table;
  if (t.Loaded()) {
    return {LOG_LEVEL_INFO,
            "state=loaded path=" + load.m_Path +
                " symbols=" + std::to_string(t.SymbolCount()) +
                " ambiguous=" + std::to_string(t.AmbiguousCount()) +
                " build=\"" + t.BuildLine() + "\" revision=" +
                (t.Revision().empty() ? "none" : t.Revision()) +
                " load_ms=" + std::to_string(load.m_nLoadMs)};
  }
  std::string m = std::string("state=unavailable reason=") +
                  ToString(t.Reason()) + " path=" + load.m_Path;
  switch (t.Reason()) {
  case SYMBOLS_UNREADABLE:
    m += " error=" + std::to_string(load.m_nOsError);
    break;
  case SYMBOLS_MISMATCH:
    m += " file_sha256=" + ToHex(t.FileSha256()) +
         " exe_sha256=" + ToHex(t.ExeSha256());
    break;
  case SYMBOLS_DAMAGED:
  case SYMBOLS_NOT_LOADED:
    if (t.Line() != 0)
      m += " line=" + std::to_string(t.Line());
    m += " detail=\"" + t.Detail() + "\"";
    break;
  case SYMBOLS_MISSING:
    break;
  }
  return {LOG_LEVEL_WARN, m};
}
#endif

gtasamf_i32 CCoreSession::FailStart(const std::string &reason) {
  m_Services.Write(LOG_LEVEL_ERROR, "STARTUP_OUTCOME",
                   "failed reason=\"" + reason + "\"");
  m_State.Finish(CORE_OUTCOME_FAILED);
  return GTASAMF_START_FAILED;
}

gtasamf_i32 CCoreSession::Start(const gtasamf_loader_info *pInfo) {
  if (!pInfo || pInfo->struct_size < GTASAMF_LOADER_INFO_V1_0_SIZE)
    return GTASAMF_START_FAILED;
  if (m_State.State() != CORE_STATE_LOADED) {
    auto outcome = m_State.Outcome();
    return outcome ? ToStartCode(*outcome) : GTASAMF_START_FAILED;
  }

  // gtasamf_loader_info is only valid during this call: the backend copies what
  // it keeps.
  m_Services.OpenLog(*pInfo);
  m_Services.Write(
      LOG_LEVEL_INFO, "CORE_START",
      std::string("core=") + GTASAMF_CORE_VERSION + " abi=" + AbiText() +
          " loader=" + (pInfo->loader_version ? pInfo->loader_version : ""));
  m_State.BeginStart();

#if defined(GTASAMF_TEST_FAULT_THROW)
  throw std::runtime_error("test fault");
#elif defined(GTASAMF_TEST_FAULT_SEH)
  {
    volatile int *volatile p = nullptr;
    *p = 1;
  }
#endif

  CIdentification id = m_Services.Identify(*pInfo);
  m_Services.Write(id.m_Decision.m_Level, "BUILD_DETECTED", id.m_Detected);
  if (id.m_Decision.m_Outcome == CORE_OUTCOME_FAILED)
    return FailStart(id.m_Decision.m_Reason);
#if !defined(GTASAMF_EMBEDDED)
  if (id.m_Decision.m_Outcome == CORE_OUTCOME_READY) {
    // research R7: a bad file is a result and the m_Outcome stays ready; an
    // exception here is a core fault, contained by start_guarded as a failed
    // start-up.
    CSymbolsLoad load = m_Services.LoadSymbols(id);
    if (load.m_bApplicable) {
      auto [level, message] = FormatSymbolsLine(load);
      m_Services.Write(level, "SYMBOLS", message);
      m_Symbols = std::move(load.m_Table);
      if (m_Symbols.Loaded())
        m_Services.AfterSymbols(m_Symbols);
      for (const CHookLogLine &h : m_Services.InstallHooks(m_Symbols))
        m_Services.Write(h.m_Level, h.m_Event, h.m_Message);
    }
  }
#endif
#if defined(GTASAMF_EMBEDDED)
  // 005: the UI, from the host's RenderWare table (contracts/embed-ui.md)
  if (id.m_Decision.m_Outcome == CORE_OUTCOME_READY) {
    const gtasamf_host_identity *pH = pInfo->host;
    std::string build, game;
    if (pH) {
      build = std::string(pH->product ? pH->product : "") + " " +
              (pH->version ? pH->version : "") + " (" +
              (pH->target ? pH->target : "") + ")";
      // the notice's game: the host's own name and version ("sa_modern
      // v0.5.0")
      game = ui::NoticeGame(pH->product ? pH->product : "",
                            pH->version ? pH->version : "");
    }
    ui::EmbedStart({GTASAMF_CORE_VERSION, GTASAMF_CORE_REVISION, build, game},
                   [this](eLogLevel l, const char *pE, const std::string &m) {
                     m_Services.Write(l, pE, m);
                   });
  }
#endif
  // 006: the mods, after the UI line and before STARTUP_OUTCOME
  // (contracts/log-format-delta.md)
  auto modsBackend = [this]() -> mods::CGameBackend * {
#if defined(GTASAMF_EMBEDDED)
    (void)this;
    return ui::EmbedGameBackend(); // the host's gtasamf_embed_game, when it
                                   // passed one
#else
    return m_Services.GameBackend(); // the PC backend over the symbols file
#endif
  };
  if (id.m_Decision.m_Outcome == CORE_OUTCOME_READY)
    if (auto paths = m_Services.ModPaths(*pInfo)) {
      // a read-only game folder (a system-wide install): packs and mods are
      // read, the order and on/off aren't saved
      if (!paths->StateWritable())
        m_Services.Write(LOG_LEVEL_WARN, "STATE_READ_ONLY",
                         "folder=\"" + resources::Utf8(paths->m_StateDir) +
                             "\" saved=0");
      mods::session::Start(
          *paths, mods::DevModeRequested(paths->m_StateDir), modsBackend(),
          [this](eLogLevel l, const char *pE, const std::string &m) {
            m_Services.Write(l, pE, m);
          });
      // 008: the resource packs, after the mods (their resources/ folders)
      std::error_code ec;
#if defined(GTASAMF_EMBEDDED)
      const resources::session::CKinds kinds =
          resources::embed::Kinds(); // the host's resources table
      resources::CStreamingAccess *pStreaming = resources::embed::Streaming();
      const std::filesystem::path gameRoot =
          resources::embed::GameDir().value_or(
              std::filesystem::current_path(ec));
#else
      const resources::session::CKinds kinds =
          m_Services.ResourceKinds(); // the PC hooks that went in
      resources::CStreamingAccess *pStreaming = m_Services.ResourceStreaming();
      const std::filesystem::path gameRoot = std::filesystem::current_path(ec);
#endif
      resources::session::CPaths rp{paths->m_ModsDir.parent_path() /
                                        "resourcepacks",
                                    paths->m_StateDir, gameRoot};
      rp.m_ModloaderDir = paths->m_ModsDir.parent_path() /
                          "modloader"; // next to mods/, as modloader keeps it
      resources::session::Start(
          rp, kinds, mods::session::ModResources(),
          mods::session::ActiveModIds(),
          [this](eLogLevel l, const char *pE, const std::string &m) {
            m_Services.Write(l, pE, m);
          });
      resources::session::SetStreaming(pStreaming);
    }
  if (id.m_Decision.m_Outcome == CORE_OUTCOME_READY)
    m_Services.Write(LOG_LEVEL_INFO, "STARTUP_OUTCOME", "ready");
  else
    m_Services.Write(id.m_Decision.m_Level, "STARTUP_OUTCOME",
                     std::string(ToString(id.m_Decision.m_Outcome)) +
                         " reason=\"" + id.m_Decision.m_Reason + "\"");
  m_State.Finish(id.m_Decision.m_Outcome);
  return ToStartCode(id.m_Decision.m_Outcome);
}

void CCoreSession::Stop() {
  if (m_bShutdownDone)
    return;
  m_bShutdownDone = true;
  if (m_State.State() == CORE_STATE_LOADED)
    return;                   // never started: nothing was opened
  m_Services.LogSync();       // the lines queued so far, then SHUTDOWN, written
                              // before stop returns
  resources::session::Stop(); // 008: the reader thread joined before the hooks
                              // go
  mods::session::Stop(); // 006: on_unloading, MOD_UNLOADED, MOD_STATS before
                         // the hooks go
#if !defined(GTASAMF_EMBEDDED)
  // 004: every hook removed (and checked) before SHUTDOWN
  for (const CHookLogLine &h : m_Services.RemoveHooks())
    m_Services.Write(h.m_Level, h.m_Event, h.m_Message);
#endif
#if defined(GTASAMF_EMBEDDED)
  ui::EmbedStop(); // UI_STATS before SHUTDOWN
#endif
  m_Services.Write(LOG_LEVEL_INFO, "SHUTDOWN",
                   std::string("state=") + ToString(m_State.State()));
  m_State.Stop();
  m_Services.CloseLog();
#if !defined(GTASAMF_EMBEDDED)
  m_Symbols.Release();
#endif
}

void CCoreSession::OnInternalFault(const std::string &what) noexcept {
  try {
    if (m_State.State() == CORE_STATE_DETECTING)
      FailStart("internal fault " + what);
    m_Services.FlushLog();
    // noexcept: the fault is already being reported; nothing may reach the game
    // NOLINTNEXTLINE(bugprone-empty-catch)
  } catch (...) {
  }
}

gtasamf_i32
CCoreSession::StartGuarded(const gtasamf_loader_info *pInfo) noexcept {
  try {
    gtasamf_i32 rc = Start(pInfo);
    m_Services.LogAsync(); // start's lines are written; from now on, off the
                           // game's threads
    return rc;
  } catch (const std::exception &e) {
    OnInternalFault(std::string("(exception: ") + e.what() + ")");
  } catch (...) {
    OnInternalFault("(unknown exception)");
  }
  return GTASAMF_START_FAILED;
}

void CCoreSession::StopGuarded() noexcept {
  try {
    Stop();
    // noexcept: a stop that throws stops anyway, and nothing may reach the game
    // NOLINTNEXTLINE(bugprone-empty-catch)
  } catch (...) {
  }
}

} // namespace gtasamf
