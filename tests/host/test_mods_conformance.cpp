// 006 T028a (constitution VI): the conformance mods, pre-built in tests/host/mods/, run a whole
// session against the fake backend's known state (mods/conformance-c/known_state.h) and must report
// PASS for every v1 function and event they check. One test per language; Rust, Lua and JavaScript
// join as their tasks land (T024, T025-T028).
#include "doctest.h"

#include <cstring>
#include <fstream>

#include "../../mods/conformance-c/known_state.h"
#include "mods_fixture.h"

using namespace mods_test;

namespace {

void known_state(FakeGameBackend& g)
{
    g.position = Vec3{KS_POS_X, KS_POS_Y, KS_POS_Z};
    g.status = PlayerStatus{KS_HEALTH, KS_ARMOUR, KS_MONEY, KS_WANTED};
    g.vehicle_model = KS_VEHICLE;
    g.globals[KS_GLOBAL_I32_INDEX] = KS_GLOBAL_I32;
    float f = KS_GLOBAL_F32;
    std::int32_t bits;
    std::memcpy(&bits, &f, 4);
    g.globals[KS_GLOBAL_F32_INDEX] = bits;
    g.stats[KS_STAT_ID] = KS_STAT;
    ZoneInfo z0;
    z0.centre_x = KS_ZONE0_X;
    z0.centre_y = KS_ZONE0_Y;
    z0.owner = KS_ZONE0_OWNER;
    z0.densities[KS_ZONE0_OWNER] = KS_ZONE0_GROVE_DENSITY;
    g.zones = {z0, ZoneInfo{}};
    g.collectibles[static_cast<int>(CollectibleKind::Tag)] = {Collectible{{KS_TAG0_X, 0, 0}, true},
                                                              Collectible{{2, 0, 0}, false}};
}

void run_conformance(const std::string& id)
{
    ModsFixture f;
    f.install(id);
    fs::create_directories(f.root / "gtasamf" / "mod-data" / id);
    std::ofstream(f.root / "gtasamf" / "mod-data" / id / "settings.ini") << "conformance.strict=1\n";
    known_state(f.game);
    REQUIRE(f.start());
    if (!f.has("MOD_LOADED", "id=" + id))
        for (const Line& l : f.lines) MESSAGE(l.event << ": " << l.message);
    REQUIRE_MESSAGE(f.has("MOD_LOADED", "id=" + id), "the mod didn't load");
    f.run_frames(5);
    f.manager.debug_action(0, KS_DEBUG_ACTION);
    f.manager.game_end();
    f.manager.stop();

    auto log = f.mod_log(id);
    std::string done;
    for (const char* event : {"on_loaded", "on_game_start", "on_frame", "on_game_end", "on_debug_action", "on_unloading"})
        CHECK_MESSAGE(f.has("MOD_LOG", "id=" + id + " PASS " + std::string(event) + " checks="), event);
    for (const std::string& l : log) {
        CHECK_MESSAGE(l.rfind("FAIL ", 0) != 0, l);
        if (l.rfind("DONE ", 0) == 0) done = l;
    }
    CHECK_FALSE(f.has("MOD_FAULT", id));
    if (done.empty())
        for (const Line& l : f.lines) MESSAGE(l.event << ": " << l.message);
    REQUIRE_MESSAGE(!done.empty(), "no DONE line: the mod didn't reach on_unloading");
    CHECK_MESSAGE(done.find(" fail=0") != std::string::npos, done);
    MESSAGE(done);
    CHECK_FALSE(f.has("MOD_LOG", "lines dropped")); // the mods stay under the log's rate limit
    auto at = done.find(" pass=");
    REQUIRE(at != std::string::npos);
    CHECK(std::stoi(done.substr(at + 6)) > 100);

    // what the mod left in the game, seen from the fake backend and the core
    CHECK(f.game.help_messages == std::vector<std::string>{"Conformance help"});
    CHECK(f.game.blips.empty()); // the kept blip went with the game's end
    CHECK(f.game.policy == GangPolicy::game_default()); // back to the game's rules once the mod left
    CHECK(f.game.policy_applied >= 2);
}

} // namespace

TEST_CASE("conformance: C") { run_conformance("conformance-c"); }
TEST_CASE("conformance: C++") { run_conformance("conformance-cpp"); }
TEST_CASE("conformance: Rust") { run_conformance("conformance-rust"); }
TEST_CASE("conformance: Lua") { run_conformance("conformance-lua"); }
TEST_CASE("conformance: JavaScript") { run_conformance("conformance-js"); }
