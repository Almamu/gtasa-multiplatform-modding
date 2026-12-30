// Core lifecycle state machine (data-model.md, CoreState). No I/O.
#pragma once

#include <optional>

namespace gtasamf {

enum eCoreState {
  CORE_STATE_LOADED,
  CORE_STATE_DETECTING,
  CORE_STATE_READY,
  CORE_STATE_REFUSED,
  CORE_STATE_FAILED,
  CORE_STATE_STOPPED
};
enum eCoreOutcome {
  CORE_OUTCOME_READY,
  CORE_OUTCOME_REFUSED,
  CORE_OUTCOME_FAILED
};

class CCoreStateMachine {
public:
  // LOADED -> DETECTING. Returns false (no transition) in any other state.
  bool BeginStart();
  // DETECTING -> READY / REFUSED / FAILED. Returns false in any other state.
  bool Finish(eCoreOutcome outcome);
  // READY / REFUSED / FAILED -> STOPPED. Returns false in any other state.
  bool Stop();

  eCoreState State() const { return m_State; }
  // The outcome start() reached, if any (kept after STOPPED).
  std::optional<eCoreOutcome> Outcome() const { return m_Outcome; }

private:
  eCoreState m_State = CORE_STATE_LOADED;
  std::optional<eCoreOutcome> m_Outcome;
};

const char *ToString(eCoreState state);
const char *ToString(eCoreOutcome outcome);

} // namespace gtasamf
