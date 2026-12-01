// Core lifecycle state machine (data-model.md, CoreState). No I/O.
#pragma once

#include <optional>

namespace gtasamf {

enum class CoreState { Loaded, Detecting, Ready, Refused, Failed, Stopped };
enum class CoreOutcome { Ready, Refused, Failed };

class CoreStateMachine {
public:
    // LOADED -> DETECTING. Returns false (no transition) in any other state.
    bool begin_start();
    // DETECTING -> READY / REFUSED / FAILED. Returns false in any other state.
    bool finish(CoreOutcome outcome);
    // READY / REFUSED / FAILED -> STOPPED. Returns false in any other state.
    bool stop();

    CoreState state() const { return state_; }
    // The outcome start() reached, if any (kept after STOPPED).
    std::optional<CoreOutcome> outcome() const { return outcome_; }

private:
    CoreState state_ = CoreState::Loaded;
    std::optional<CoreOutcome> outcome_;
};

const char* to_string(CoreState state);
const char* to_string(CoreOutcome outcome);

} // namespace gtasamf
