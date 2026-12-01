// T014: core state machine (data-model.md).
#include "doctest.h"

#include <string>
#include <utility>

#include "common/core_state.h"

using gtasamf::CoreOutcome;
using gtasamf::CoreState;
using gtasamf::CoreStateMachine;

TEST_CASE("happy path: loaded -> detecting -> ready -> stopped")
{
    CoreStateMachine m;
    CHECK(m.state() == CoreState::Loaded);
    CHECK_FALSE(m.outcome().has_value());
    CHECK(m.begin_start());
    CHECK(m.state() == CoreState::Detecting);
    CHECK(m.finish(CoreOutcome::Ready));
    CHECK(m.state() == CoreState::Ready);
    CHECK(m.stop());
    CHECK(m.state() == CoreState::Stopped);
    CHECK(m.outcome() == CoreOutcome::Ready);
}

TEST_CASE("refused and failed outcomes")
{
    for (auto [outcome, state] : {std::pair{CoreOutcome::Refused, CoreState::Refused},
                                  std::pair{CoreOutcome::Failed, CoreState::Failed}}) {
        CoreStateMachine m;
        REQUIRE(m.begin_start());
        CHECK(m.finish(outcome));
        CHECK(m.state() == state);
        CHECK(m.stop());
        CHECK(m.state() == CoreState::Stopped);
    }
}

TEST_CASE("a second start does not transition and keeps the outcome")
{
    CoreStateMachine m;
    REQUIRE(m.begin_start());
    CHECK_FALSE(m.begin_start());
    CHECK(m.state() == CoreState::Detecting);
    REQUIRE(m.finish(CoreOutcome::Refused));
    CHECK_FALSE(m.begin_start());
    CHECK(m.state() == CoreState::Refused);
    CHECK(m.outcome() == CoreOutcome::Refused);
}

TEST_CASE("invalid transitions are rejected")
{
    CoreStateMachine m;
    CHECK_FALSE(m.finish(CoreOutcome::Ready)); // not detecting
    CHECK_FALSE(m.stop());                     // never started
    CHECK(m.state() == CoreState::Loaded);
    REQUIRE(m.begin_start());
    CHECK_FALSE(m.stop()); // still detecting
    REQUIRE(m.finish(CoreOutcome::Ready));
    CHECK_FALSE(m.finish(CoreOutcome::Failed)); // already finished
    REQUIRE(m.stop());
    CHECK_FALSE(m.stop()); // already stopped
}

TEST_CASE("state names")
{
    CHECK(std::string(gtasamf::to_string(CoreState::Ready)) == "ready");
    CHECK(std::string(gtasamf::to_string(CoreState::Stopped)) == "stopped");
    CHECK(std::string(gtasamf::to_string(CoreOutcome::Refused)) == "refused");
}
