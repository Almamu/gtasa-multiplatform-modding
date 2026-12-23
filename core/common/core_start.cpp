#include "common/core_start.h"

#include <exception>
#include <stdexcept>

#ifndef GTASAMF_CORE_VERSION
#define GTASAMF_CORE_VERSION "0.0.0"
#endif

namespace gtasamf {

std::string abi_text()
{
    return std::to_string(GTASAMF_ABI_MAJOR) + "." + std::to_string(GTASAMF_ABI_MINOR);
}

gtasamf_i32 CoreSession::fail_start(const std::string& reason)
{
    services_.write(LogLevel::Error, "STARTUP_OUTCOME", "failed reason=\"" + reason + "\"");
    state_.finish(CoreOutcome::Failed);
    return GTASAMF_START_FAILED;
}

gtasamf_i32 CoreSession::start(const gtasamf_loader_info* info)
{
    if (!info || info->struct_size < GTASAMF_LOADER_INFO_V1_0_SIZE) return GTASAMF_START_FAILED;
    if (state_.state() != CoreState::Loaded) {
        auto outcome = state_.outcome();
        return outcome ? to_start_code(*outcome) : GTASAMF_START_FAILED;
    }

    // gtasamf_loader_info is only valid during this call: the backend copies what it keeps.
    services_.open_log(*info);
    services_.write(LogLevel::Info, "CORE_START",
                    std::string("core=") + GTASAMF_CORE_VERSION + " abi=" + abi_text() +
                        " loader=" + (info->loader_version ? info->loader_version : ""));
    state_.begin_start();

#if defined(GTASAMF_TEST_FAULT_THROW)
    throw std::runtime_error("test fault");
#elif defined(GTASAMF_TEST_FAULT_SEH)
    {
        volatile int* volatile p = nullptr;
        *p = 1;
    }
#endif

    Identification id = services_.identify(*info);
    services_.write(id.decision.level, "BUILD_DETECTED", id.detected);
    if (id.decision.outcome == CoreOutcome::Failed) return fail_start(id.decision.reason);
    if (id.decision.outcome == CoreOutcome::Ready)
        services_.write(LogLevel::Info, "STARTUP_OUTCOME", "ready");
    else
        services_.write(id.decision.level, "STARTUP_OUTCOME",
                        std::string(to_string(id.decision.outcome)) + " reason=\"" +
                            id.decision.reason + "\"");
    state_.finish(id.decision.outcome);
    return to_start_code(id.decision.outcome);
}

void CoreSession::stop()
{
    if (shutdown_done_) return;
    shutdown_done_ = true;
    if (state_.state() == CoreState::Loaded) return; // never started: nothing was opened
    services_.log_sync(); // the lines queued so far, then SHUTDOWN, written before stop returns
    services_.write(LogLevel::Info, "SHUTDOWN", std::string("state=") + to_string(state_.state()));
    state_.stop();
    services_.close_log();
}

void CoreSession::on_internal_fault(const std::string& what) noexcept
{
    try {
        if (state_.state() == CoreState::Detecting) fail_start("internal fault " + what);
        services_.flush_log();
    } catch (...) {
    }
}

gtasamf_i32 CoreSession::start_guarded(const gtasamf_loader_info* info) noexcept
{
    try {
        gtasamf_i32 rc = start(info);
        services_.log_async(); // start's lines are written; from now on, off the game's threads
        return rc;
    } catch (const std::exception& e) {
        on_internal_fault(std::string("(exception: ") + e.what() + ")");
    } catch (...) {
        on_internal_fault("(unknown exception)");
    }
    return GTASAMF_START_FAILED;
}

void CoreSession::stop_guarded() noexcept
{
    try {
        stop();
    } catch (...) {
    }
}

} // namespace gtasamf
