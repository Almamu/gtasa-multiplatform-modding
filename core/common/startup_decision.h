// Maps an identification result to the core's startup outcome (pure).
#pragma once

#include <string>

#include "common/core_state.h"
#include "common/log_format.h"

namespace gtasamf {

struct CBuildMatch; // common/build_catalog.h (exe-hash identification, the PC
                    // DLL)
struct CDeclaredMatch; // common/declared_build.h (a host's declaration, the
                       // embedded core)

struct CStartupDecision {
  eCoreOutcome m_Outcome;
  eLogLevel m_Level;
  std::string m_Reason;
};

// Supported -> Ready/Info; Unsupported -> Refused/Warn ("build '<name>' is not
// supported"); Unknown -> Refused/Warn ("unknown build"). In
// startup_decision_catalog.cpp.
CStartupDecision DecideStartup(const CBuildMatch &match);

// supported -> Ready/Info; refused -> Refused/Warn with the reason. In
// declared_build.cpp.
CStartupDecision DecideStartup(const CDeclaredMatch &match);

// GTASAMF_START_READY / _REFUSED / _FAILED.
int ToStartCode(eCoreOutcome outcome);

} // namespace gtasamf
