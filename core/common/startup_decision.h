// Maps an identification result to the core's startup outcome (pure).
#pragma once

#include <string>

#include "common/core_state.h"
#include "common/log_format.h"

namespace gtasamf {

struct BuildMatch;    // common/build_catalog.h (exe-hash identification, the PC
                      // DLL)
struct DeclaredMatch; // common/declared_build.h (a host's declaration, the
                      // embedded core)

struct StartupDecision {
  CoreOutcome outcome;
  LogLevel level;
  std::string reason;
};

// Supported -> Ready/Info; Unsupported -> Refused/Warn ("build '<name>' is not
// supported"); Unknown -> Refused/Warn ("unknown build"). In
// startup_decision_catalog.cpp.
StartupDecision decide_startup(const BuildMatch &match);

// supported -> Ready/Info; refused -> Refused/Warn with the reason. In
// declared_build.cpp.
StartupDecision decide_startup(const DeclaredMatch &match);

// GTASAMF_START_READY / _REFUSED / _FAILED.
int to_start_code(CoreOutcome outcome);

} // namespace gtasamf
