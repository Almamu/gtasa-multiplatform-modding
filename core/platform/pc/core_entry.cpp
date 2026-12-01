// Core side of the loader <-> core boundary (contracts/loader-core-abi.md) for PC.
// start() fingerprints the game, classifies it and reaches READY or REFUSED. It never modifies
// the game, creates no threads and loads no DLLs (it runs under the Windows loader lock).

#include <cstdio>
#include <string>
#include <windows.h>

#include "common/build_catalog.h"
#include "common/core_state.h"
#include "common/startup_decision.h"
#include "exe_fingerprint.h"
#include "gtasamf/boundary.h"
#include "log_sink_win32.h"

#ifndef GTASAMF_CORE_VERSION
#define GTASAMF_CORE_VERSION "0.0.0"
#endif

namespace gtasamf::pc {
namespace {

CoreStateMachine g_state;
Win32LogSink g_log;
std::wstring g_loader_dir;
std::string g_loader_version;
bool g_shutdown_done = false;

std::string utf8(const wchar_t* w)
{
    if (!w || !*w) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    if (n <= 1) return {};
    std::string s(static_cast<std::size_t>(n - 1), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
    return s;
}

std::string hex32(std::uint32_t v)
{
    char buf[11];
    std::snprintf(buf, sizeof(buf), "0x%08x", v);
    return buf;
}

std::string abi_text()
{
    return std::to_string(GTASAMF_ABI_MAJOR) + "." + std::to_string(GTASAMF_ABI_MINOR);
}

gtasamf_i32 fail_start(const std::string& reason)
{
    g_log.write(LogLevel::Error, "STARTUP_OUTCOME", "failed reason=\"" + reason + "\"");
    g_state.finish(CoreOutcome::Failed);
    return GTASAMF_START_FAILED;
}

gtasamf_i32 start_impl(const gtasamf_loader_info* info)
{
    if (!info || info->struct_size < GTASAMF_LOADER_INFO_V1_0_SIZE) return GTASAMF_START_FAILED;
    if (g_state.state() != CoreState::Loaded) {
        auto outcome = g_state.outcome();
        return outcome ? to_start_code(*outcome) : GTASAMF_START_FAILED;
    }

    // gtasamf_loader_info is only valid during this call: copy what is kept.
    g_loader_dir = info->loader_dir ? reinterpret_cast<const wchar_t*>(info->loader_dir) : L"";
    g_loader_version = info->loader_version ? info->loader_version : "";
    g_log.open(reinterpret_cast<const wchar_t*>(info->log_path));

    g_log.write(LogLevel::Info, "CORE_START",
                std::string("core=") + GTASAMF_CORE_VERSION + " abi=" + abi_text() +
                    " loader=" + g_loader_version);
    g_state.begin_start();

    std::string error;
    std::optional<Fingerprint> fp = fingerprint_game_exe(error);
    if (!fp) {
        g_log.write(LogLevel::Error, "BUILD_DETECTED", "platform=pc-win32-x86 error=\"" + error + "\"");
        return fail_start(error);
    }

    BuildMatch match = classify(fp->sha256, fp->platform, builtin_catalog());
    StartupDecision decision = decide_startup(match);

    std::string detected = std::string("platform=") + to_string(fp->platform) +
                           " sha256=" + to_hex(fp->sha256) + " class=" + to_string(match.kind);
    if (match.entry) detected += std::string(" name=\"") + match.entry->name + "\"";
    detected += " pe_timestamp=" + hex32(fp->pe_timestamp) +
                " image_size=" + std::to_string(fp->image_size) +
                " hash_ms=" + std::to_string(fp->hash_ms) + " exe=" + utf8(fp->exe_path.c_str());
    g_log.write(decision.level, "BUILD_DETECTED", detected);

    if (decision.outcome == CoreOutcome::Ready)
        g_log.write(LogLevel::Info, "STARTUP_OUTCOME", "ready");
    else
        g_log.write(decision.level, "STARTUP_OUTCOME",
                    std::string(to_string(decision.outcome)) + " reason=\"" + decision.reason + "\"");
    g_state.finish(decision.outcome);
    return to_start_code(decision.outcome);
}

void shutdown_once()
{
    if (g_shutdown_done) return;
    g_shutdown_done = true;
    if (g_state.state() == CoreState::Loaded) return; // never started: nothing was opened
    g_log.write(LogLevel::Info, "SHUTDOWN", std::string("state=") + to_string(g_state.state()));
    g_state.stop();
    g_log.close();
}

void on_internal_fault(const std::string& what) noexcept
{
    try {
        if (g_state.state() == CoreState::Detecting) fail_start("internal fault " + what);
    } catch (...) {
    }
}

// C++ exceptions never cross the boundary.
gtasamf_i32 start_cpp(const gtasamf_loader_info* info)
{
    try {
        return start_impl(info);
    } catch (const std::exception& e) {
        on_internal_fault(std::string("(exception: ") + e.what() + ")");
    } catch (...) {
        on_internal_fault("(unknown exception)");
    }
    return GTASAMF_START_FAILED;
}

// SEH faults are contained too. Kept in a frame without C++ objects, as __try requires.
gtasamf_i32 start_seh(const gtasamf_loader_info* info, unsigned long* fault)
{
    __try {
        return start_cpp(info);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        *fault = GetExceptionCode();
        return -1;
    }
}

gtasamf_i32 GTASAMF_CDECL start_entry(const gtasamf_loader_info* info)
{
    unsigned long fault = 0;
    gtasamf_i32 rc = start_seh(info, &fault);
    if (rc == -1) {
        on_internal_fault("(seh " + hex32(fault) + ")");
        return GTASAMF_START_FAILED;
    }
    return rc;
}

void stop_cpp()
{
    try {
        shutdown_once();
    } catch (...) {
    }
}

void stop_seh()
{
    __try {
        stop_cpp();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
}

void GTASAMF_CDECL stop_entry(void) { stop_seh(); }

const gtasamf_core_api g_api = {
    sizeof(gtasamf_core_api),
    GTASAMF_ABI_MAJOR,
    GTASAMF_ABI_MINOR,
    GTASAMF_CORE_VERSION,
    &start_entry,
    &stop_entry,
};

} // namespace
} // namespace gtasamf::pc

// Called from DllMain on DLL_PROCESS_DETACH. At process exit the loader no longer calls into the
// core (research R5), so the core records its own shutdown here.
void gtasamf_core_on_process_detach(bool /*process_exit*/) { gtasamf::pc::stop_seh(); }

extern "C" GTASAMF_CORE_EXPORT const gtasamf_core_api* GTASAMF_CDECL
gtasamf_core_query(gtasamf_u16 /*loader_abi_major*/, gtasamf_u16 /*loader_abi_minor*/)
{
    return &gtasamf::pc::g_api;
}
