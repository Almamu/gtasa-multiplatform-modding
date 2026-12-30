// The core's start/stop sequence, shared by every backend (research R11). Written against
// PlatformServices; the backend provides the log sink, how the game is identified (exe hash for
// the PC DLL, the host's declaration for the embedded core) and the outermost fault guard.
#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "common/core_state.h"
#include "common/log_format.h"
#include "common/mods/storage.h"
#include "common/resources/resources_session.h"

namespace gtasamf::mods {
class GameBackend;
}
#include "common/startup_decision.h"
#include "gtasamf/boundary.h"

#if !defined(GTASAMF_EMBEDDED)
#include <cstdint>
#include <utility>

#include <vector>

#include "common/hook_registry.h"
#include "common/symbol_table.h"
#endif

namespace gtasamf {

struct Identification {
    StartupDecision decision;
    std::string detected; // the BUILD_DETECTED message
};

#if !defined(GTASAMF_EMBEDDED)
// What a backend's symbols step returns (specs/003-asi-symbol-loading research R7). The PC DLL
// loads the game build's symbols file; the embedded core has no symbols step at all.
struct SymbolsLoad {
    bool applicable = false; // false: this backend has no symbols (nothing is logged)
    SymbolTable table;
    std::string path;          // UTF-8, as logged
    std::uint32_t os_error = 0; // the system error, for reason=unreadable
    std::uint32_t load_ms = 0;
};

// The SYMBOLS event's level and message for a load (contracts/log-format-delta.md).
std::pair<LogLevel, std::string> format_symbols_line(const SymbolsLoad& load);
#endif

class PlatformServices {
public:
    virtual ~PlatformServices() = default;
    virtual void open_log(const gtasamf_loader_info& info) = 0;
    virtual void write(LogLevel level, std::string_view event, std::string_view message) = 0;
    virtual void close_log() = 0;
    virtual Identification identify(const gtasamf_loader_info& info) = 0;
#if !defined(GTASAMF_EMBEDDED)
    // Called once, only when the build was identified as supported, before STARTUP_OUTCOME. A
    // bad file is a result (SymbolsLoad), never an exception; an exception is a core fault.
    virtual SymbolsLoad load_symbols(const Identification&) { return {}; }
    // Called after a loaded SYMBOLS line (the test-only probe, research R9).
    virtual void after_symbols(const SymbolTable&) {}
    // 004: installs the entry hooks after SYMBOLS (also when symbols are unavailable, so each
    // target reports why it wasn't hooked) and returns the HOOK lines; remove_hooks() undoes
    // them at stop and returns the HOOK_REMOVED lines. The default: no hooks (the embedded core).
    virtual std::vector<HookLogLine> install_hooks(const SymbolTable&) { return {}; }
    virtual std::vector<HookLogLine> remove_hooks() { return {}; }
#endif
    // The session log's mode (common/session_log.h): written at once during start() and stop(),
    // queued for its writer thread in between. flush_log() writes what is queued before it
    // returns (the core's fatal paths).
    // 006: where mods and gtasamf's state live (contracts/mod-package.md), or nullopt when this
    // backend has no mods (nothing is logged). Called once, when the build is supported.
    virtual std::optional<mods::StoragePaths> mod_paths(const gtasamf_loader_info&) { return std::nullopt; }
#if !defined(GTASAMF_EMBEDDED)
    // 006: the game backend mods read the game through (nullptr: capabilities unavailable).
    virtual mods::GameBackend* game_backend() { return nullptr; }
#endif
    // 008: which resource-pack kinds this build serves (its hooks resolved, or its game table's
    // entries), and its streaming table. The default: none (nothing is served).
    virtual resources::session::Kinds resource_kinds() { return {}; }
    virtual resources::StreamingAccess* resource_streaming() { return nullptr; }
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

#if !defined(GTASAMF_EMBEDDED)
    // contracts/symbol-lookup.md: valid from the end of start() until stop() begins.
    LookupResult lookup(std::string_view name) const { return symbols_.lookup(name); }
#endif

private:
    gtasamf_i32 fail_start(const std::string& reason);

    PlatformServices& services_;
    CoreStateMachine state_;
    bool shutdown_done_ = false;
#if !defined(GTASAMF_EMBEDDED)
    SymbolTable symbols_;
#endif
};

// "<major>.<minor>" of the ABI this core implements.
std::string abi_text();

} // namespace gtasamf
