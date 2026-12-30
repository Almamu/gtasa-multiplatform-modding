#include "common/core_state.h"

namespace gtasamf {

bool CoreStateMachine::begin_start() {
  if (state_ != CoreState::Loaded)
    return false;
  state_ = CoreState::Detecting;
  return true;
}

bool CoreStateMachine::finish(CoreOutcome outcome) {
  if (state_ != CoreState::Detecting)
    return false;
  switch (outcome) {
  case CoreOutcome::Ready:
    state_ = CoreState::Ready;
    break;
  case CoreOutcome::Refused:
    state_ = CoreState::Refused;
    break;
  case CoreOutcome::Failed:
    state_ = CoreState::Failed;
    break;
  }
  outcome_ = outcome;
  return true;
}

bool CoreStateMachine::stop() {
  if (state_ != CoreState::Ready && state_ != CoreState::Refused &&
      state_ != CoreState::Failed)
    return false;
  state_ = CoreState::Stopped;
  return true;
}

const char *to_string(CoreState state) {
  switch (state) {
  case CoreState::Loaded:
    return "loaded";
  case CoreState::Detecting:
    return "detecting";
  case CoreState::Ready:
    return "ready";
  case CoreState::Refused:
    return "refused";
  case CoreState::Failed:
    return "failed";
  case CoreState::Stopped:
    return "stopped";
  }
  return "unknown";
}

const char *to_string(CoreOutcome outcome) {
  switch (outcome) {
  case CoreOutcome::Ready:
    return "ready";
  case CoreOutcome::Refused:
    return "refused";
  case CoreOutcome::Failed:
    return "failed";
  }
  return "failed";
}

} // namespace gtasamf
