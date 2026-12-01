#include "common/startup_decision.h"

#include "gtasamf/boundary.h"

namespace gtasamf {

StartupDecision decide_startup(const BuildMatch& match)
{
    switch (match.kind) {
    case BuildMatch::Supported:
        return {CoreOutcome::Ready, LogLevel::Info, "supported build"};
    case BuildMatch::Unsupported:
        return {CoreOutcome::Refused, LogLevel::Warn,
                std::string("build '") + (match.entry ? match.entry->name : "?") +
                    "' is not supported"};
    case BuildMatch::Unknown:
        break;
    }
    return {CoreOutcome::Refused, LogLevel::Warn, "unknown build"};
}

int to_start_code(CoreOutcome outcome)
{
    switch (outcome) {
    case CoreOutcome::Ready: return GTASAMF_START_READY;
    case CoreOutcome::Refused: return GTASAMF_START_REFUSED;
    case CoreOutcome::Failed: return GTASAMF_START_FAILED;
    }
    return GTASAMF_START_FAILED;
}

} // namespace gtasamf
