// 006 T019: discovery, load order, the lifecycle events and phases, unloading, the MOD_* lines,
// with the pre-built test-lifecycle mod and the fake backend.
#include "doctest.h"

#include <fstream>

#include "mods_fixture.h"

using namespace mods_test;

TEST_CASE("lifecycle: an empty or missing mods folder starts with found=0")
{
    ModsFixture f;
    fs::remove_all(f.root / "mods");
    REQUIRE(f.start());
    REQUIRE(f.events("MODS").size() == 1);
    CHECK(f.has("MODS", "state=available runtime=wamr-2.4.6 api=1.0"));
    CHECK(f.has("MODS", "dev_mode=off"));
    CHECK(f.has("MODS", "found=0"));
    REQUIRE(f.events("MOD_CAPABILITY").size() == 1);
    CHECK(f.events("MOD_CAPABILITY")[0].message ==
          "player=available script_vars=available stats=available gangs=available collectibles=available "
          "blips=available notify=available");
}

TEST_CASE("lifecycle: MOD_FOUND, MOD_LOADED and on_loaded in the loading phase")
{
    ModsFixture f;
    f.install("test-lifecycle");
    REQUIRE(f.start());
    CHECK(f.has("MODS", "found=1"));
    CHECK(f.has("MOD_FOUND", "id=test-lifecycle name=\"Lifecycle test\" version=1.0 api=1.0 kind=compiled"));
    CHECK(f.has("MOD_LOADED", "id=test-lifecycle load_ms="));
    CHECK(f.has("MOD_LOADED", "source=module"));
    CHECK(f.has("MOD_LOADED", "memory_kib=128"));
    auto log = f.mod_log("test-lifecycle");
    REQUIRE(log.size() >= 2);
    CHECK(log[0] == "on_loaded api_minor=0 api=10000");
    CHECK(log[1] == "phase loading game_time_ms=-1"); // GTASAMF_E_PHASE
    CHECK(f.index_of("MOD_FOUND") < f.index_of("MOD_LOADED"));
    CHECK(f.index_of("MODS") < f.index_of("MOD_FOUND"));
}

TEST_CASE("lifecycle: discovery order is by id, rejected folders are reported")
{
    ModsFixture f;
    f.install("test-lifecycle", "test-lifecycle");
    fs::create_directories(f.root / "mods" / "a-broken");
    std::ofstream(f.root / "mods" / "a-broken" / "mod.ini") << "[mod]\nid = a-broken\nname = Broken\n";
    f.install("test-lifecycle", "z-wrong-folder");
    std::ofstream(f.root / "mods" / "stray-file.txt") << "not a mod";
    REQUIRE(f.start());
    CHECK(f.has("MODS", "found=3"));
    auto rejected = f.events("MOD_REJECTED");
    REQUIRE(rejected.size() == 2);
    CHECK(rejected[0].message == "id=a-broken reason=\"no mod.wasm\"");
    CHECK(rejected[1].message ==
          "id=z-wrong-folder reason=\"the folder name (z-wrong-folder) isn't the mod's id (test-lifecycle)\"");
    REQUIRE(f.manager.mods().size() == 3);
    CHECK(f.manager.mods()[0]->folder == "a-broken");
    CHECK(f.manager.mods()[1]->folder == "test-lifecycle");
    CHECK(f.manager.mods()[1]->state == ModState::Running);
    CHECK(f.manager.mods()[2]->state == ModState::Failed);
}

TEST_CASE("lifecycle: on_game_start on the first frame, on_frame once per frame, on_game_end")
{
    ModsFixture f;
    f.install("test-lifecycle");
    f.game.position = Vec3{1, 2, 3};
    f.game.status = PlayerStatus{87.0f, 0, 0, 0};
    REQUIRE(f.start());
    f.manager.frame(0.016f); // the front end: no game, no events
    CHECK(f.mod_log("test-lifecycle").size() == 2);

    f.run_frames(250);
    auto log = f.mod_log("test-lifecycle");
    REQUIRE(log.size() == 5);
    CHECK(log[2] == "on_game_start mid_game=0 running=1 health_status=0 health=87");
    CHECK(log[3] == "on_frame n=100 dt_ms=33");
    CHECK(log[4] == "on_frame n=200 dt_ms=33");
    const ModRecord* m = f.manager.find("test-lifecycle");
    CHECK(m->stats[static_cast<int>(Event::Frame)].calls == 250);
    CHECK(m->stats[static_cast<int>(Event::GameStart)].calls == 1);

    f.manager.game_end();
    CHECK(f.mod_log("test-lifecycle").back() == "on_game_end frames=250");
    f.manager.game_end(); // once only
    CHECK(f.mod_log("test-lifecycle").size() == 6);

    // a new game (a restart): on_game_start again, frames count from zero
    f.run_frames(100);
    log = f.mod_log("test-lifecycle");
    CHECK(log[6].rfind("on_game_start mid_game=0", 0) == 0);
    CHECK(log[7] == "on_frame n=100 dt_ms=33");
}

TEST_CASE("lifecycle: the game stopping by itself ends it too")
{
    ModsFixture f;
    f.install("test-lifecycle");
    REQUIRE(f.start());
    f.run_frames(3);
    f.game.running = false;
    f.manager.frame(0.016f);
    CHECK(f.mod_log("test-lifecycle").back() == "on_game_end frames=3");
}

TEST_CASE("lifecycle: stop unloads with on_unloading, MOD_UNLOADED and MOD_STATS")
{
    ModsFixture f;
    f.install("test-lifecycle");
    REQUIRE(f.start());
    f.run_frames(10);
    f.manager.stop();
    auto log = f.mod_log("test-lifecycle");
    REQUIRE(log.size() >= 2);
    CHECK(log[log.size() - 2] == "on_game_end frames=10"); // the game ends before the mod unloads
    CHECK(log.back() == "on_unloading phase unloading frame_counter=-1"); // GTASAMF_E_PHASE
    CHECK(f.has("MOD_UNLOADED", "id=test-lifecycle"));
    REQUIRE(f.events("MOD_STATS").size() == 1);
    CHECK(f.events("MOD_STATS")[0].message.rfind("id=test-lifecycle frames=10 avg_us=", 0) == 0);
    CHECK(f.has("MOD_STATS", "faults=0"));
    CHECK(f.index_of("MOD_UNLOADED") < f.index_of("MOD_STATS"));
    CHECK_FALSE(f.manager.started());
    f.manager.stop(); // twice is harmless
    CHECK(f.events("MOD_STATS").size() == 1);
}

TEST_CASE("lifecycle: a mod disabled in gtasamf/mods.ini is found but not loaded")
{
    ModsFixture f;
    f.install("test-lifecycle");
    std::ofstream(f.root / "gtasamf" / "mods.ini") << "[mods]\ntest-lifecycle = disabled\n";
    REQUIRE(f.start());
    CHECK(f.has("MOD_FOUND", "id=test-lifecycle"));
    CHECK(f.events("MOD_LOADED").empty());
    CHECK(f.manager.find("test-lifecycle")->state == ModState::Disabled);
    f.run_frames(5);
    CHECK(f.mod_log("test-lifecycle").empty());
    f.manager.stop();
    CHECK(f.events("MOD_STATS").empty());
}
