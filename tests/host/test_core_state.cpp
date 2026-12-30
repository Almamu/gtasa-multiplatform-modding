// T014: core state machine (data-model.md).
#include "doctest.h"

#include <string>
#include <utility>

#include "common/core_state.h"

using gtasamf::CCoreStateMachine;
using gtasamf::eCoreOutcome;
using gtasamf::eCoreState;

TEST_CASE("happy path: loaded -> detecting -> ready -> stopped") {
  CCoreStateMachine m;
  CHECK(m.State() == gtasamf::CORE_STATE_LOADED);
  CHECK_FALSE(m.Outcome().has_value());
  CHECK(m.BeginStart());
  CHECK(m.State() == gtasamf::CORE_STATE_DETECTING);
  CHECK(m.Finish(gtasamf::CORE_OUTCOME_READY));
  CHECK(m.State() == gtasamf::CORE_STATE_READY);
  CHECK(m.Stop());
  CHECK(m.State() == gtasamf::CORE_STATE_STOPPED);
  CHECK(m.Outcome() == gtasamf::CORE_OUTCOME_READY);
}

TEST_CASE("refused and failed outcomes") {
  for (auto [outcome, state] :
       {std::pair{gtasamf::CORE_OUTCOME_REFUSED, gtasamf::CORE_STATE_REFUSED},
        std::pair{gtasamf::CORE_OUTCOME_FAILED, gtasamf::CORE_STATE_FAILED}}) {
    CCoreStateMachine m;
    REQUIRE(m.BeginStart());
    CHECK(m.Finish(outcome));
    CHECK(m.State() == state);
    CHECK(m.Stop());
    CHECK(m.State() == gtasamf::CORE_STATE_STOPPED);
  }
}

TEST_CASE("a second start does not transition and keeps the outcome") {
  CCoreStateMachine m;
  REQUIRE(m.BeginStart());
  CHECK_FALSE(m.BeginStart());
  CHECK(m.State() == gtasamf::CORE_STATE_DETECTING);
  REQUIRE(m.Finish(gtasamf::CORE_OUTCOME_REFUSED));
  CHECK_FALSE(m.BeginStart());
  CHECK(m.State() == gtasamf::CORE_STATE_REFUSED);
  CHECK(m.Outcome() == gtasamf::CORE_OUTCOME_REFUSED);
}

TEST_CASE("invalid transitions are rejected") {
  CCoreStateMachine m;
  CHECK_FALSE(m.Finish(gtasamf::CORE_OUTCOME_READY)); // not detecting
  CHECK_FALSE(m.Stop());                              // never started
  CHECK(m.State() == gtasamf::CORE_STATE_LOADED);
  REQUIRE(m.BeginStart());
  CHECK_FALSE(m.Stop()); // still detecting
  REQUIRE(m.Finish(gtasamf::CORE_OUTCOME_READY));
  CHECK_FALSE(m.Finish(gtasamf::CORE_OUTCOME_FAILED)); // already finished
  REQUIRE(m.Stop());
  CHECK_FALSE(m.Stop()); // already stopped
}

TEST_CASE("state names") {
  CHECK(std::string(gtasamf::ToString(gtasamf::CORE_STATE_READY)) == "ready");
  CHECK(std::string(gtasamf::ToString(gtasamf::CORE_STATE_STOPPED)) ==
        "stopped");
  CHECK(std::string(gtasamf::ToString(gtasamf::CORE_OUTCOME_REFUSED)) ==
        "refused");
}
