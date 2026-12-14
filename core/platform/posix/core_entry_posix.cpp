// Linux/macOS backend of the loader <-> core boundary, for the embedded core only: the game is
// identified from its host's declaration (research R4), never hooked (R5). C++ exceptions are
// contained at the boundary; no signal handlers are installed, because the host (sa_modern)
// owns SIGSEGV/SIGBUS/SIGFPE/SIGABRT for its crash handler (research R10).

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
    void open_log(const gtasamf_loader_info& info) override
    {
        sink_.open(info.struct_size >= GTASAMF_LOADER_INFO_V1_1_SIZE ? info.log_path_utf8
                                                                     : nullptr);
    }
    void write(LogLevel level, std::string_view event, std::string_view message) override
    {
        sink_.write(level, event, message);
    }
    void close_log() override { sink_.close(); }
    Identification identify(const gtasamf_loader_info& info) override
    {
        return identify_declared(info);
    }

private:
    PosixLogSink sink_;
};

PosixServices g_services;
CoreSession g_session(g_services);

gtasamf_i32 start_entry(const gtasamf_loader_info* info) { return g_session.start_guarded(info); }
void stop_entry(void) { g_session.stop_guarded(); }

const gtasamf_core_api g_api = {
    sizeof(gtasamf_core_api), GTASAMF_ABI_MAJOR,  GTASAMF_ABI_MINOR,
    GTASAMF_CORE_VERSION,     &start_entry,       &stop_entry,
};

} // namespace
} // namespace gtasamf::posix

extern "C" const gtasamf_core_api* gtasamf_core_query(gtasamf_u16, gtasamf_u16)
{
    return &gtasamf::posix::g_api;
}
