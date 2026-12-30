// 006 T019: discovery, load order, the lifecycle events and phases, unloading,
// the MOD_* lines, with the pre-built test-lifecycle mod and the fake backend.
#include "doctest.h"

#include <fstream>

#include "mods_fixture.h"

using namespace mods_test;

TEST_CASE("lifecycle: an empty or missing mods folder starts with found=0") {
  CModsFixture f;
  fs::remove_all(f.m_Root / "mods");
  REQUIRE(f.Start());
  REQUIRE(f.Events("MODS").size() == 1);
  CHECK(f.Has("MODS", "state=available runtime=wamr-2.4.6 api=1.1"));
  CHECK(f.Has("MODS", "dev_mode=off"));
  CHECK(f.Has("MODS", "found=0"));
  REQUIRE(f.Events("MOD_CAPABILITY").size() == 1);
  CHECK(f.Events("MOD_CAPABILITY")[0].m_Message ==
        "player=available script_vars=available stats=available "
        "gangs=available collectibles=available "
        "blips=available notify=available");
}

TEST_CASE(
    "lifecycle: MOD_FOUND, MOD_LOADED and on_loaded in the loading phase") {
  CModsFixture f;
  f.Install("test-lifecycle");
  REQUIRE(f.Start());
  CHECK(f.Has("MODS", "found=1"));
  CHECK(f.Has("MOD_FOUND", "id=test-lifecycle name=\"Lifecycle test\" "
                           "version=1.0 api=1.1 kind=compiled"));
  CHECK(f.Has("MOD_LOADED", "id=test-lifecycle load_ms="));
  CHECK(f.Has("MOD_LOADED", "source=module"));
  CHECK(f.Has("MOD_LOADED", "memory_kib=128"));
  auto log = f.ModLog("test-lifecycle");
  REQUIRE(log.size() >= 2);
  CHECK(log[0] == "on_loaded api_minor=1 api=10001");
  CHECK(log[1] == "phase loading game_time_ms=-1"); // GTASAMF_E_PHASE
  CHECK(f.IndexOf("MOD_FOUND") < f.IndexOf("MOD_LOADED"));
  CHECK(f.IndexOf("MODS") < f.IndexOf("MOD_FOUND"));
}

TEST_CASE(
    "lifecycle: discovery order is by id, rejected folders are reported") {
  CModsFixture f;
  f.Install("test-lifecycle", "test-lifecycle");
  fs::create_directories(f.m_Root / "mods" / "a-broken");
  std::ofstream(f.m_Root / "mods" / "a-broken" / "mod.ini")
      << "[mod]\nid = a-broken\nname = Broken\n";
  f.Install("test-lifecycle", "z-wrong-folder");
  std::ofstream(f.m_Root / "mods" / "stray-file.txt") << "not a mod";
  REQUIRE(f.Start());
  CHECK(f.Has("MODS", "found=3"));
  auto rejected = f.Events("MOD_REJECTED");
  REQUIRE(rejected.size() == 2);
  CHECK(rejected[0].m_Message == "id=a-broken reason=\"no mod.wasm\"");
  CHECK(rejected[1].m_Message ==
        "id=z-wrong-folder reason=\"the folder name (z-wrong-folder) isn't the "
        "mod's id (test-lifecycle)\"");
  REQUIRE(f.m_Manager.Mods().size() == 3);
  CHECK(f.m_Manager.Mods()[0]->m_Folder == "a-broken");
  CHECK(f.m_Manager.Mods()[1]->m_Folder == "test-lifecycle");
  CHECK(f.m_Manager.Mods()[1]->m_State == MOD_STATE_RUNNING);
  CHECK(f.m_Manager.Mods()[2]->m_State == MOD_STATE_FAILED);
}

TEST_CASE("lifecycle: on_game_start on the first frame, on_frame once per "
          "frame, on_game_end") {
  CModsFixture f;
  f.Install("test-lifecycle");
  f.m_Game.m_Position = CVec3{1, 2, 3};
  f.m_Game.m_Status = CPlayerStatus{87.0f, 0, 0, 0};
  REQUIRE(f.Start());
  f.m_Manager.Frame(0.016f); // the front end: no game, no events
  CHECK(f.ModLog("test-lifecycle").size() == 2);

  f.RunFrames(250);
  auto log = f.ModLog("test-lifecycle");
  REQUIRE(log.size() == 5);
  CHECK(log[2] ==
        "on_game_start mid_game=0 running=1 health_status=0 health=87");
  CHECK(log[3] == "on_frame n=100 dt_ms=33");
  CHECK(log[4] == "on_frame n=200 dt_ms=33");
  const CModRecord *pM = f.m_Manager.Find("test-lifecycle");
  CHECK(pM->m_aStats[static_cast<int>(EVENT_FRAME)].m_nCalls == 250);
  CHECK(pM->m_aStats[static_cast<int>(EVENT_GAME_START)].m_nCalls == 1);

  f.m_Manager.GameEnd();
  CHECK(f.ModLog("test-lifecycle").back() == "on_game_end frames=250");
  f.m_Manager.GameEnd(); // once only
  CHECK(f.ModLog("test-lifecycle").size() == 6);

  // a new game (a restart): on_game_start again, frames count from zero
  f.RunFrames(100);
  log = f.ModLog("test-lifecycle");
  CHECK(log[6].rfind("on_game_start mid_game=0", 0) == 0);
  CHECK(log[7] == "on_frame n=100 dt_ms=33");
}

TEST_CASE("lifecycle: the game stopping by itself ends it too") {
  CModsFixture f;
  f.Install("test-lifecycle");
  REQUIRE(f.Start());
  f.RunFrames(3);
  f.m_Game.m_bRunning = false;
  f.m_Manager.Frame(0.016f);
  CHECK(f.ModLog("test-lifecycle").back() == "on_game_end frames=3");
}

TEST_CASE(
    "lifecycle: stop unloads with on_unloading, MOD_UNLOADED and MOD_STATS") {
  CModsFixture f;
  f.Install("test-lifecycle");
  REQUIRE(f.Start());
  f.RunFrames(10);
  f.m_Manager.Stop();
  auto log = f.ModLog("test-lifecycle");
  REQUIRE(log.size() >= 2);
  CHECK(log[log.size() - 2] ==
        "on_game_end frames=10"); // the game ends before the mod unloads
  CHECK(log.back() ==
        "on_unloading phase unloading frame_counter=-1"); // GTASAMF_E_PHASE
  CHECK(f.Has("MOD_UNLOADED", "id=test-lifecycle"));
  REQUIRE(f.Events("MOD_STATS").size() == 1);
  CHECK(f.Events("MOD_STATS")[0].m_Message.rfind(
            "id=test-lifecycle frames=10 avg_us=", 0) == 0);
  CHECK(f.Has("MOD_STATS", "faults=0"));
  CHECK(f.IndexOf("MOD_UNLOADED") < f.IndexOf("MOD_STATS"));
  CHECK_FALSE(f.m_Manager.Started());
  f.m_Manager.Stop(); // twice is harmless
  CHECK(f.Events("MOD_STATS").size() == 1);
}

TEST_CASE(
    "lifecycle: a mod disabled in gtasamf/mods.ini is found but not loaded") {
  CModsFixture f;
  f.Install("test-lifecycle");
  std::ofstream(f.m_Root / "gtasamf" / "mods.ini")
      << "[mods]\ntest-lifecycle = disabled\n";
  REQUIRE(f.Start());
  CHECK(f.Has("MOD_FOUND", "id=test-lifecycle"));
  CHECK(f.Events("MOD_LOADED").empty());
  CHECK(f.m_Manager.Find("test-lifecycle")->m_State == MOD_STATE_DISABLED);
  f.RunFrames(5);
  CHECK(f.ModLog("test-lifecycle").empty());
  f.m_Manager.Stop();
  CHECK(f.Events("MOD_STATS").empty());
}
