// The core's start/stop sequence, shared by every backend (research R11). Written against
// PlatformServices; the backend provides the log sink, how the game is identified (exe hash for
// the PC DLL, the host's declaration for the embedded core) and the outermost fault guard.
#pragma once

#include <string>
#include <string_view>

#include "common/core_state.h"
#include "common/log_format.h"
#include "common/startup_decision.h"
#include "gtasamf/boundary.h"

namespace gtasamf {

struct Identification {
    StartupDecision decision;
    std::string detected; // the BUILD_DETECTED message
};

class PlatformServices {
public:
    virtual ~PlatformServices() = default;
    virtual void open_log(const gtasamf_loader_info& info) = 0;
    virtual void write(LogLevel level, std::string_view event, std::string_view message) = 0;
    virtual void close_log() = 0;
    virtual Identification identify(const gtasamf_loader_info& info) = 0;
    // The session log's mode (common/session_log.h): written at once during start() and stop(),
    // queued for its writer thread in between. flush_log() writes what is queued before it
    // returns (the core's fatal paths).
    virtual void log_async() {}
    virtual void log_sync() {}
    virtual void flush_log() {}
};

class CoreSession {
public:
    explicit CoreSession(PlatformServices& services) : services_(services) {}

    // start() and stop() may throw; the *_guarded forms contain C++ exceptions and are what the
    // boundary calls (wrapped in SEH as well on Windows).
    gtasamf_i32 start(const gtasamf_loader_info* info);
    void stop();
    gtasamf_i32 start_guarded(const gtasamf_loader_info* info) noexcept;
    void stop_guarded() noexcept;

    // Records a fault that escaped start(): STARTUP_OUTCOME failed, if start was under way.
    void on_internal_fault(const std::string& what) noexcept;

    CoreState state() const { return state_.state(); }

private:
    gtasamf_i32 fail_start(const std::string& reason);

    PlatformServices& services_;
    CoreStateMachine state_;
    bool shutdown_done_ = false;
};

// "<major>.<minor>" of the ABI this core implements.
std::string abi_text();

} // namespace gtasamf
