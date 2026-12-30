// decide_startup for exe-hash identification. Only the PC DLL (and host tests)
// build this file: the embedded core has no catalog (research R5).
#include "common/build_catalog.h"
#include "common/startup_decision.h"

namespace gtasamf {

CStartupDecision DecideStartup(const CBuildMatch &match) {
  switch (match.m_Kind) {
  case CBuildMatch::MATCH_SUPPORTED:
    return {CORE_OUTCOME_READY, LOG_LEVEL_INFO, "supported build"};
  case CBuildMatch::MATCH_UNSUPPORTED:
    return {CORE_OUTCOME_REFUSED, LOG_LEVEL_WARN,
            std::string("build '") +
                (match.m_pEntry ? match.m_pEntry->m_pName : "?") +
                "' is not supported"};
  case CBuildMatch::MATCH_UNKNOWN:
    break;
  }
  return {CORE_OUTCOME_REFUSED, LOG_LEVEL_WARN, "unknown build"};
}

} // namespace gtasamf
