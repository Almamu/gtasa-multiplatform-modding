// Linux/macOS backend of the loader <-> core boundary, for the embedded core
// only: the game is identified from its host's declaration (research R4), never
// hooked (R5). C++ exceptions are contained at the boundary; no signal handlers
// are installed, because the host (sa_modern) owns
// SIGSEGV/SIGBUS/SIGFPE/SIGABRT for its crash handler (research R10).

#include "common/core_start.h"
#include "common/declared_build.h"
#include "gtasamf/boundary.h"
#include "log_sink_posix.h"

#ifndef GTASAMF_CORE_VERSION
#define GTASAMF_CORE_VERSION "0.0.0"
#endif

namespace gtasamf::posix {
namespace {

class PosixServices final : public PlatformServices {
public:
  void open_log(const gtasamf_loader_info &info) override {
    log_.open(open_log_file(info.struct_size >= GTASAMF_LOADER_INFO_V1_1_SIZE
                                ? info.log_path_utf8
                                : nullptr),
              host_log_from(info));
  }
  void write(LogLevel level, std::string_view event,
             std::string_view message) override {
    log_.write(level, event, message);
  }
  void close_log() override { log_.close(); }
  void log_async() override { log_.go_async(); }
  void log_sync() override { log_.go_sync(); }
  void flush_log() override { log_.flush(); }
  Identification identify(const gtasamf_loader_info &info) override {
    return identify_declared(info);
  }
  // 006: <user_dir>/mods, and gtasamf's state in <user_dir>/gtasamf (the log is
  // in its logs/)
  std::optional<mods::StoragePaths>
  mod_paths(const gtasamf_loader_info &info) override {
    const char *log = info.struct_size >= GTASAMF_LOADER_INFO_V1_1_SIZE
                          ? info.log_path_utf8
                          : nullptr;
    if (!log || !*log)
      return std::nullopt;
    std::filesystem::path state =
        std::filesystem::path(log).parent_path().parent_path();
    return mods::StoragePaths{state.parent_path() / "mods", state};
  }

private:
  SessionLog log_{&local_time};
};

PosixServices g_services;
CoreSession g_session(g_services);

gtasamf_i32 start_entry(const gtasamf_loader_info *info) {
  return g_session.start_guarded(info);
}
void stop_entry(void) { g_session.stop_guarded(); }

const gtasamf_core_api g_api = {
    sizeof(gtasamf_core_api), GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR,
    GTASAMF_CORE_VERSION,     &start_entry,      &stop_entry,
};

} // namespace
} // namespace gtasamf::posix

extern "C" const gtasamf_core_api *gtasamf_core_query(gtasamf_u16,
                                                      gtasamf_u16) {
  return &gtasamf::posix::g_api;
}
