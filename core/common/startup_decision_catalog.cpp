// decide_startup for exe-hash identification. Only the PC DLL (and host tests) build this file:
// the embedded core has no catalog (research R5).
#include "common/build_catalog.h"
#include "common/startup_decision.h"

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

} // namespace gtasamf
