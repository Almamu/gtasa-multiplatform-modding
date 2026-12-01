// T027: log rotation decision (keep current + one previous session).
#include "doctest.h"

#include "log_rotation.h"

TEST_CASE("first session: just create")
{
    gtasamf_rotation_plan_t p = gtasamf_rotation_plan(false, false);
    REQUIRE(p.count == 1);
    CHECK(p.actions[0] == GTASAMF_ROT_CREATE_CURRENT);
    // A stray previous log without a current one is left alone.
    p = gtasamf_rotation_plan(false, true);
    REQUIRE(p.count == 1);
    CHECK(p.actions[0] == GTASAMF_ROT_CREATE_CURRENT);
}

TEST_CASE("second session: current becomes previous")
{
    gtasamf_rotation_plan_t p = gtasamf_rotation_plan(true, false);
    REQUIRE(p.count == 2);
    CHECK(p.actions[0] == GTASAMF_ROT_RENAME_CURRENT_TO_PREV);
    CHECK(p.actions[1] == GTASAMF_ROT_CREATE_CURRENT);
}

TEST_CASE("later sessions: drop the old previous first")
{
    gtasamf_rotation_plan_t p = gtasamf_rotation_plan(true, true);
    REQUIRE(p.count == 3);
    CHECK(p.actions[0] == GTASAMF_ROT_DELETE_PREV);
    CHECK(p.actions[1] == GTASAMF_ROT_RENAME_CURRENT_TO_PREV);
    CHECK(p.actions[2] == GTASAMF_ROT_CREATE_CURRENT);
}
