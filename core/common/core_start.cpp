#include "common/core_start.h"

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

std::string abi_text() {
  return std::to_string(GTASAMF_ABI_MAJOR) + "." +
         std::to_string(GTASAMF_ABI_MINOR);
}

#if !defined(GTASAMF_EMBEDDED)
std::pair<LogLevel, std::string> format_symbols_line(const SymbolsLoad &load) {
  const SymbolTable &t = load.table;
  if (t.loaded()) {
    return {LogLevel::Info,
            "state=loaded path=" + load.path +
                " symbols=" + std::to_string(t.symbol_count()) +
                " ambiguous=" + std::to_string(t.ambiguous_count()) +
                " build=\"" + t.build_line() + "\" revision=" +
                (t.revision().empty() ? "none" : t.revision()) +
                " load_ms=" + std::to_string(load.load_ms)};
  }
  std::string m = std::string("state=unavailable reason=") +
                  to_string(t.reason()) + " path=" + load.path;
  switch (t.reason()) {
  case SymbolsReason::Unreadable:
    m += " error=" + std::to_string(load.os_error);
    break;
  case SymbolsReason::Mismatch:
    m += " file_sha256=" + to_hex(t.file_sha256()) +
         " exe_sha256=" + to_hex(t.exe_sha256());
    break;
  case SymbolsReason::Damaged:
  case SymbolsReason::NotLoaded:
    if (t.line() != 0)
      m += " line=" + std::to_string(t.line());
    m += " detail=\"" + t.detail() + "\"";
    break;
  case SymbolsReason::Missing:
    break;
  }
  return {LogLevel::Warn, m};
}
#endif

gtasamf_i32 CoreSession::fail_start(const std::string &reason) {
  services_.write(LogLevel::Error, "STARTUP_OUTCOME",
                  "failed reason=\"" + reason + "\"");
  state_.finish(CoreOutcome::Failed);
  return GTASAMF_START_FAILED;
}

gtasamf_i32 CoreSession::start(const gtasamf_loader_info *info) {
  if (!info || info->struct_size < GTASAMF_LOADER_INFO_V1_0_SIZE)
    return GTASAMF_START_FAILED;
  if (state_.state() != CoreState::Loaded) {
    auto outcome = state_.outcome();
    return outcome ? to_start_code(*outcome) : GTASAMF_START_FAILED;
  }

  // gtasamf_loader_info is only valid during this call: the backend copies what
  // it keeps.
  services_.open_log(*info);
  services_.write(
      LogLevel::Info, "CORE_START",
      std::string("core=") + GTASAMF_CORE_VERSION + " abi=" + abi_text() +
          " loader=" + (info->loader_version ? info->loader_version : ""));
  state_.begin_start();

#if defined(GTASAMF_TEST_FAULT_THROW)
  throw std::runtime_error("test fault");
#elif defined(GTASAMF_TEST_FAULT_SEH)
  {
    volatile int *volatile p = nullptr;
    *p = 1;
  }
#endif

  Identification id = services_.identify(*info);
  services_.write(id.decision.level, "BUILD_DETECTED", id.detected);
  if (id.decision.outcome == CoreOutcome::Failed)
    return fail_start(id.decision.reason);
#if !defined(GTASAMF_EMBEDDED)
  if (id.decision.outcome == CoreOutcome::Ready) {
    // research R7: a bad file is a result and the outcome stays ready; an
    // exception here is a core fault, contained by start_guarded as a failed
    // start-up.
    SymbolsLoad load = services_.load_symbols(id);
    if (load.applicable) {
      auto [level, message] = format_symbols_line(load);
      services_.write(level, "SYMBOLS", message);
      symbols_ = std::move(load.table);
      if (symbols_.loaded())
        services_.after_symbols(symbols_);
      for (const HookLogLine &h : services_.install_hooks(symbols_))
        services_.write(h.level, h.event, h.message);
    }
  }
#endif
#if defined(GTASAMF_EMBEDDED)
  // 005: the UI, from the host's RenderWare table (contracts/embed-ui.md)
  if (id.decision.outcome == CoreOutcome::Ready) {
    const gtasamf_host_identity *h = info->host;
    std::string build;
    if (h)
      build = std::string(h->product ? h->product : "") + " " +
              (h->version ? h->version : "") + " (" +
              (h->target ? h->target : "") + ")";
    ui::embed_start({GTASAMF_CORE_VERSION, GTASAMF_CORE_REVISION, build},
                    [this](LogLevel l, const char *e, const std::string &m) {
                      services_.write(l, e, m);
                    });
  }
#endif
  // 006: the mods, after the UI line and before STARTUP_OUTCOME
  // (contracts/log-format-delta.md)
  auto mods_backend = [this]() -> mods::GameBackend * {
#if defined(GTASAMF_EMBEDDED)
    (void)this;
    return ui::embed_game_backend(); // the host's gtasamf_embed_game, when it
                                     // passed one
#else
    return services_.game_backend(); // the PC backend over the symbols file
#endif
  };
  if (id.decision.outcome == CoreOutcome::Ready)
    if (auto paths = services_.mod_paths(*info)) {
      mods::session::start(
          *paths, mods::dev_mode_requested(paths->state_dir), mods_backend(),
          [this](LogLevel l, const char *e, const std::string &m) {
            services_.write(l, e, m);
          });
      // 008: the resource packs, after the mods (their resources/ folders)
      std::error_code ec;
#if defined(GTASAMF_EMBEDDED)
      const resources::session::Kinds kinds =
          resources::embed::kinds(); // the host's resources table
      resources::StreamingAccess *streaming = resources::embed::streaming();
      const std::filesystem::path game_root =
          resources::embed::game_dir().value_or(
              std::filesystem::current_path(ec));
#else
      const resources::session::Kinds kinds =
          services_.resource_kinds(); // the PC hooks that went in
      resources::StreamingAccess *streaming = services_.resource_streaming();
      const std::filesystem::path game_root = std::filesystem::current_path(ec);
#endif
      resources::session::Paths rp{paths->mods_dir.parent_path() /
                                       "resourcepacks",
                                   paths->state_dir, game_root};
      rp.modloader_dir = paths->mods_dir.parent_path() /
                         "modloader"; // next to mods/, as modloader keeps it
      resources::session::start(
          rp, kinds, mods::session::mod_resources(),
          mods::session::active_mod_ids(),
          [this](LogLevel l, const char *e, const std::string &m) {
            services_.write(l, e, m);
          });
      resources::session::set_streaming(streaming);
    }
  if (id.decision.outcome == CoreOutcome::Ready)
    services_.write(LogLevel::Info, "STARTUP_OUTCOME", "ready");
  else
    services_.write(id.decision.level, "STARTUP_OUTCOME",
                    std::string(to_string(id.decision.outcome)) + " reason=\"" +
                        id.decision.reason + "\"");
  state_.finish(id.decision.outcome);
  return to_start_code(id.decision.outcome);
}

void CoreSession::stop() {
  if (shutdown_done_)
    return;
  shutdown_done_ = true;
  if (state_.state() == CoreState::Loaded)
    return;                   // never started: nothing was opened
  services_.log_sync();       // the lines queued so far, then SHUTDOWN, written
                              // before stop returns
  resources::session::stop(); // 008: the reader thread joined before the hooks
                              // go
  mods::session::stop(); // 006: on_unloading, MOD_UNLOADED, MOD_STATS before
                         // the hooks go
#if !defined(GTASAMF_EMBEDDED)
  // 004: every hook removed (and checked) before SHUTDOWN
  for (const HookLogLine &h : services_.remove_hooks())
    services_.write(h.level, h.event, h.message);
#endif
#if defined(GTASAMF_EMBEDDED)
  ui::embed_stop(); // UI_STATS before SHUTDOWN
#endif
  services_.write(LogLevel::Info, "SHUTDOWN",
                  std::string("state=") + to_string(state_.state()));
  state_.stop();
  services_.close_log();
#if !defined(GTASAMF_EMBEDDED)
  symbols_.release();
#endif
}

void CoreSession::on_internal_fault(const std::string &what) noexcept {
  try {
    if (state_.state() == CoreState::Detecting)
      fail_start("internal fault " + what);
    services_.flush_log();
  } catch (...) {
  }
}

gtasamf_i32
CoreSession::start_guarded(const gtasamf_loader_info *info) noexcept {
  try {
    gtasamf_i32 rc = start(info);
    services_.log_async(); // start's lines are written; from now on, off the
                           // game's threads
    return rc;
  } catch (const std::exception &e) {
    on_internal_fault(std::string("(exception: ") + e.what() + ")");
  } catch (...) {
    on_internal_fault("(unknown exception)");
  }
  return GTASAMF_START_FAILED;
}

void CoreSession::stop_guarded() noexcept {
  try {
    stop();
  } catch (...) {
  }
}

} // namespace gtasamf
