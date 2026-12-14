#include "common/startup_decision.h"

#include "gtasamf/boundary.h"

namespace gtasamf {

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
