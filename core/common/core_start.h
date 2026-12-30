// The core's start/stop sequence, shared by every backend (research R11).
// Written against PlatformServices; the backend provides the log sink, how the
// game is identified (exe hash for the PC DLL, the host's declaration for the
// embedded core) and the outermost fault guard.
#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "common/core_state.h"
#include "common/log_format.h"
#include "common/mods/storage.h"
#include "common/resources/resources_session.h"

namespace gtasamf::mods {
class CGameBackend;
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

struct CIdentification {
  CStartupDecision m_Decision;
  std::string m_Detected; // the BUILD_DETECTED message
};

#if !defined(GTASAMF_EMBEDDED)
// What a backend's symbols step returns (specs/003-asi-symbol-loading research
// R7). The PC DLL loads the game build's symbols file; the embedded core has no
// symbols step at all.
struct CSymbolsLoad {
  bool m_bApplicable =
      false; // false: this backend has no symbols (nothing is logged)
  CSymbolTable m_Table;
  std::string m_Path;      // UTF-8, as logged
  uint32_t m_nOsError = 0; // the system error, for reason=unreadable
  uint32_t m_nLoadMs = 0;
};

// The SYMBOLS event's level and message for a load
// (contracts/log-format-delta.md).
std::pair<eLogLevel, std::string> FormatSymbolsLine(const CSymbolsLoad &load);
#endif

class CPlatformServices {
public:
  virtual ~CPlatformServices() = default;
  virtual void OpenLog(const gtasamf_loader_info &info) = 0;
  virtual void Write(eLogLevel level, std::string_view event,
                     std::string_view message) = 0;
  virtual void CloseLog() = 0;
  virtual CIdentification Identify(const gtasamf_loader_info &info) = 0;
#if !defined(GTASAMF_EMBEDDED)
  // Called once, only when the build was identified as supported, before
  // STARTUP_OUTCOME. A bad file is a result (SymbolsLoad), never an exception;
  // an exception is a core fault.
  virtual CSymbolsLoad LoadSymbols(const CIdentification &) { return {}; }
  // Called after a loaded SYMBOLS line (the test-only probe, research R9).
  virtual void AfterSymbols(const CSymbolTable &) {}
  // 004: installs the entry hooks after SYMBOLS (also when symbols are
  // unavailable, so each target reports why it wasn't hooked) and returns the
  // HOOK lines; remove_hooks() undoes them at stop and returns the HOOK_REMOVED
  // lines. The default: no hooks (the embedded core).
  virtual std::vector<CHookLogLine> InstallHooks(const CSymbolTable &) {
    return {};
  }
  virtual std::vector<CHookLogLine> RemoveHooks() { return {}; }
#endif
  // The session log's mode (common/session_log.h): written at once during
  // start() and stop(), queued for its writer thread in between. flush_log()
  // writes what is queued before it returns (the core's fatal paths). 006:
  // where mods and gtasamf's state live (contracts/mod-package.md), or nullopt
  // when this backend has no mods (nothing is logged). Called once, when the
  // build is supported.
  virtual std::optional<mods::CStoragePaths>
  ModPaths(const gtasamf_loader_info &) {
    return std::nullopt;
  }
#if !defined(GTASAMF_EMBEDDED)
  // 006: the game backend mods read the game through (nullptr: capabilities
  // unavailable).
  virtual mods::CGameBackend *GameBackend() { return nullptr; }
#endif
  // 008: which resource-pack kinds this build serves (its hooks resolved, or
  // its game table's entries), and its streaming table. The default: none
  // (nothing is served).
  virtual resources::session::CKinds ResourceKinds() { return {}; }
  virtual resources::CStreamingAccess *ResourceStreaming() { return nullptr; }
  virtual void LogAsync() {}
  virtual void LogSync() {}
  virtual void FlushLog() {}
};

class CCoreSession {
public:
  explicit CCoreSession(CPlatformServices &services) : m_Services(services) {}

  // start() and stop() may throw; the *_guarded forms contain C++ exceptions
  // and are what the boundary calls (wrapped in SEH as well on Windows).
  gtasamf_i32 Start(const gtasamf_loader_info *pInfo);
  void Stop();
  gtasamf_i32 StartGuarded(const gtasamf_loader_info *pInfo) noexcept;
  void StopGuarded() noexcept;

  // Records a fault that escaped start(): STARTUP_OUTCOME failed, if start was
  // under way.
  void OnInternalFault(const std::string &what) noexcept;

  eCoreState State() const { return m_State.State(); }

#if !defined(GTASAMF_EMBEDDED)
  // contracts/symbol-lookup.md: valid from the end of start() until stop()
  // begins.
  CLookupResult Lookup(std::string_view name) const {
    return m_Symbols.Lookup(name);
  }
#endif

private:
  gtasamf_i32 FailStart(const std::string &reason);

  CPlatformServices &m_Services;
  CCoreStateMachine m_State;
  bool m_bShutdownDone = false;
#if !defined(GTASAMF_EMBEDDED)
  CSymbolTable m_Symbols;
#endif
};

// "<major>.<minor>" of the ABI this core implements.
std::string AbiText();

} // namespace gtasamf
