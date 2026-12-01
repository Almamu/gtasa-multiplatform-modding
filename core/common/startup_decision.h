// Maps a build classification to the core's startup outcome (pure).
#pragma once

#include <string>

#include "common/build_catalog.h"
#include "common/core_state.h"
#include "common/log_format.h"

namespace gtasamf {

struct StartupDecision {
    CoreOutcome outcome;
    LogLevel level;
    std::string reason;
};

// Supported -> Ready/Info; Unsupported -> Refused/Warn ("build '<name>' is not supported");
// Unknown -> Refused/Warn ("unknown build").
StartupDecision decide_startup(const BuildMatch& match);

// GTASAMF_START_READY / _REFUSED / _FAILED.
int to_start_code(CoreOutcome outcome);

} // namespace gtasamf
