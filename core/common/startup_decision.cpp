#include "common/startup_decision.h"

#include "gtasamf/boundary.h"

namespace gtasamf {

int ToStartCode(eCoreOutcome outcome) {
  switch (outcome) {
  case CORE_OUTCOME_READY:
    return GTASAMF_START_READY;
  case CORE_OUTCOME_REFUSED:
    return GTASAMF_START_REFUSED;
  case CORE_OUTCOME_FAILED:
    return GTASAMF_START_FAILED;
  }
  return GTASAMF_START_FAILED;
}

} // namespace gtasamf
