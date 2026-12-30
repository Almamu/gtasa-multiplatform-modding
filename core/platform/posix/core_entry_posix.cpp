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

class CPosixServices final : public CPlatformServices {
public:
  void OpenLog(const gtasamf_loader_info &info) override {
    m_Log.Open(OpenLogFile(info.struct_size >= GTASAMF_LOADER_INFO_V1_1_SIZE
                               ? info.log_path_utf8
                               : nullptr),
               HostLogFrom(info));
  }
  void Write(eLogLevel level, std::string_view event,
             std::string_view message) override {
    m_Log.Write(level, event, message);
  }
  void CloseLog() override { m_Log.Close(); }
  void LogAsync() override { m_Log.GoAsync(); }
  void LogSync() override { m_Log.GoSync(); }
  void FlushLog() override { m_Log.Flush(); }
  CIdentification Identify(const gtasamf_loader_info &info) override {
    return IdentifyDeclared(info);
  }
  // 006: <user_dir>/mods, and gtasamf's state in <user_dir>/gtasamf (the log is
  // in its logs/)
  std::optional<mods::CStoragePaths>
  ModPaths(const gtasamf_loader_info &info) override {
    const char *pLog = info.struct_size >= GTASAMF_LOADER_INFO_V1_1_SIZE
                           ? info.log_path_utf8
                           : nullptr;
    if (!pLog || !*pLog)
      return std::nullopt;
    std::filesystem::path state =
        std::filesystem::path(pLog).parent_path().parent_path();
    return mods::CStoragePaths{state.parent_path() / "mods", state};
  }

private:
  CSessionLog m_Log{&LocalTime};
};

CPosixServices g_services;
CCoreSession g_session(g_services);

gtasamf_i32 StartEntry(const gtasamf_loader_info *pInfo) {
  return g_session.StartGuarded(pInfo);
}
void StopEntry(void) { g_session.StopGuarded(); }

const gtasamf_core_api G_API = {
    sizeof(gtasamf_core_api), GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR,
    GTASAMF_CORE_VERSION,     &StartEntry,       &StopEntry,
};

} // namespace
} // namespace gtasamf::posix

extern "C" const gtasamf_core_api *gtasamf_core_query(gtasamf_u16,
                                                      gtasamf_u16) {
  return &gtasamf::posix::G_API;
}
