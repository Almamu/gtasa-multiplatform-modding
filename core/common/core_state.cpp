#include "common/core_state.h"

namespace gtasamf {

bool CCoreStateMachine::BeginStart() {
  if (m_State != CORE_STATE_LOADED)
    return false;
  m_State = CORE_STATE_DETECTING;
  return true;
}

bool CCoreStateMachine::Finish(eCoreOutcome outcome) {
  if (m_State != CORE_STATE_DETECTING)
    return false;
  switch (outcome) {
  case CORE_OUTCOME_READY:
    m_State = CORE_STATE_READY;
    break;
  case CORE_OUTCOME_REFUSED:
    m_State = CORE_STATE_REFUSED;
    break;
  case CORE_OUTCOME_FAILED:
    m_State = CORE_STATE_FAILED;
    break;
  }
  m_Outcome = outcome;
  return true;
}

bool CCoreStateMachine::Stop() {
  if (m_State != CORE_STATE_READY && m_State != CORE_STATE_REFUSED &&
      m_State != CORE_STATE_FAILED)
    return false;
  m_State = CORE_STATE_STOPPED;
  return true;
}

const char *ToString(eCoreState state) {
  switch (state) {
  case CORE_STATE_LOADED:
    return "loaded";
  case CORE_STATE_DETECTING:
    return "detecting";
  case CORE_STATE_READY:
    return "ready";
  case CORE_STATE_REFUSED:
    return "refused";
  case CORE_STATE_FAILED:
    return "failed";
  case CORE_STATE_STOPPED:
    return "stopped";
  }
  return "unknown";
}

const char *ToString(eCoreOutcome outcome) {
  switch (outcome) {
  case CORE_OUTCOME_READY:
    return "ready";
  case CORE_OUTCOME_REFUSED:
    return "refused";
  case CORE_OUTCOME_FAILED:
    return "failed";
  }
  return "failed";
}

} // namespace gtasamf
