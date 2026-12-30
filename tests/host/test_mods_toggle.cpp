// 006 T032: turning mods on and off during play (research R12, spec
// clarification A).
#include "doctest.h"

#include <fstream>

#include "common/mods/storage.h"
#include "mods_fixture.h"

using namespace mods_test;

namespace {

void Strict(CModsFixture &f, const std::string &id) {
  fs::create_directories(f.m_Root / "gtasamf" / "mod-data" / id);
  std::ofstream(f.m_Root / "gtasamf" / "mod-data" / id / "settings.ini")
      << "conformance.strict=1\n";
  f.m_Game.m_Position = CVec3{1, 2, 3};
  f.m_Game.m_Status = CPlayerStatus{100, 0, 0, 0};
  f.m_Game.m_Zones = {CZoneSummary{}, CZoneSummary{}};
}

} // namespace

TEST_CASE("toggle: off during a game unloads the mod and removes all it made") {
  CModsFixture f;
  f.Install("conformance-c");
  Strict(f, "conformance-c");
  REQUIRE(f.Start());
  f.RunFrames(3);
  const OwnerId owner = 0;
  REQUIRE(f.m_Game.m_Blips.size() == 1); // the kept blip
  REQUIRE(f.m_Manager.Pages().Count(owner) == 1);
  REQUIRE(f.m_Manager.Textures().Count(owner) == 1);
  REQUIRE(f.m_Manager.DebugEntries().Count(owner) == 5);
  REQUIRE(f.m_Manager.Notifications().size() == 1);
  REQUIRE(f.m_Game.m_Policy != CGangPolicy::GameDefault());

  REQUIRE(f.m_Manager.SetEnabled("conformance-c", false));
  CHECK(f.Has("MOD_LOG",
              "id=conformance-c DONE conformance-c")); // on_unloading ran
  CHECK(f.Has("MOD_UNLOADED", "id=conformance-c"));
  CHECK(f.Has("MOD_DISABLED", "id=conformance-c by=player"));
  CHECK(f.m_Game.m_Blips.empty());
  CHECK(f.m_Manager.Pages().Count(owner) == 0);
  CHECK(f.m_Manager.Textures().Count(owner) == 0);
  CHECK(f.m_Manager.DebugEntries().Count(owner) == 0);
  CHECK(f.m_Manager.Notifications().empty());
  CHECK(f.m_Game.m_Policy == CGangPolicy::GameDefault());
  CHECK(f.m_Manager.Find("conformance-c")->m_State == MOD_STATE_DISABLED);
  CHECK(LoadEnabled(f.m_Root / "gtasamf" / "mods.ini").at("conformance-c") ==
        false);

  const auto frames = f.m_Manager.Find("conformance-c")
                          ->m_aStats[static_cast<int>(EVENT_FRAME)]
                          .m_nCalls;
  f.RunFrames(3);
  CHECK(f.m_Manager.Find("conformance-c")
            ->m_aStats[static_cast<int>(EVENT_FRAME)]
            .m_nCalls == frames); // no events
  std::string why;
  CHECK_FALSE(f.m_Manager.SetEnabled("conformance-c", false, &why));
  CHECK(why == "already off");
}

TEST_CASE("toggle: on during a game sends on_loaded, then on_game_start(1)") {
  CModsFixture f;
  f.Install("test-lifecycle");
  std::ofstream(f.m_Root / "gtasamf" / "mods.ini")
      << "[mods]\ntest-lifecycle = disabled\n";
  REQUIRE(f.Start());
  f.RunFrames(5);
  CHECK(f.ModLog("test-lifecycle").empty());

  REQUIRE(f.m_Manager.SetEnabled("test-lifecycle", true));
  CHECK(f.Has("MOD_ENABLED", "id=test-lifecycle by=player"));
  CHECK(f.Has("MOD_LOADED", "id=test-lifecycle"));
  auto log = f.ModLog("test-lifecycle");
  REQUIRE(log.size() == 3);
  CHECK(log[0].rfind("on_loaded", 0) == 0);
  CHECK(log[2].rfind("on_game_start mid_game=1 running=1", 0) == 0);
  f.RunFrames(100);
  CHECK(f.ModLog("test-lifecycle").back() == "on_frame n=100 dt_ms=33");
  CHECK(LoadEnabled(f.m_Root / "gtasamf" / "mods.ini").at("test-lifecycle") ==
        true);
  std::string why;
  CHECK_FALSE(f.m_Manager.SetEnabled("test-lifecycle", true, &why));
  CHECK(why == "already on");
}

TEST_CASE("toggle: on in the menu sends on_loaded only; the next game starts "
          "it normally") {
  CModsFixture f;
  f.Install("test-lifecycle");
  REQUIRE(f.Start());
  REQUIRE(f.m_Manager.SetEnabled("test-lifecycle", false));
  REQUIRE(f.m_Manager.SetEnabled("test-lifecycle", true));
  CHECK(f.ModLog("test-lifecycle").size() ==
        5); // loaded twice (2 lines each) + on_unloading
  f.RunFrames(1);
  CHECK(
      f.ModLog("test-lifecycle").back().rfind("on_game_start mid_game=0", 0) ==
      0);
}

TEST_CASE("toggle: the states survive a restart; a new mod is on by default "
          "(FR-009)") {
  CModsFixture f;
  f.Install("test-lifecycle");
  f.Install("conformance-c");
  REQUIRE(f.Start());
  REQUIRE(f.m_Manager.SetEnabled("conformance-c", false));
  f.m_Manager.Stop();

  f.m_Lines.clear();
  f.Install("conformance-cpp"); // new since the last session
  REQUIRE(f.Start());
  CHECK(f.m_Manager.Find("conformance-c")->m_State == MOD_STATE_DISABLED);
  CHECK(f.m_Manager.Find("conformance-cpp")->m_State == MOD_STATE_RUNNING);
  CHECK(f.m_Manager.Find("test-lifecycle")->m_State == MOD_STATE_RUNNING);
  CHECK_FALSE(f.Has("MOD_LOADED", "id=conformance-c "));
}

TEST_CASE("toggle: a mod that failed its checks can't be turned on; unknown "
          "ids are refused") {
  CModsFixture f;
  fs::create_directories(f.m_Root / "mods" / "broken");
  std::ofstream(f.m_Root / "mods" / "broken" / "mod.ini")
      << "[mod]\nid = broken\nname = Broken\n";
  REQUIRE(f.Start());
  std::string why;
  CHECK_FALSE(f.m_Manager.SetEnabled("broken", true, &why));
  CHECK(why == "the mod failed its checks");
  CHECK_FALSE(f.m_Manager.SetEnabled("nope", true, &why));
  CHECK(why == "no such mod");
}

// ---- T034: the Mods window's rows
// -------------------------------------------------------------

#include "common/ui/ui_mods_window.h"

TEST_CASE("Mods window rows: details, kind, state, toggles") {
  CModsFixture f;
  f.Install("test-lifecycle");
  f.Install("conformance-lua");
  fs::create_directories(f.m_Root / "mods" / "broken");
  std::ofstream(f.m_Root / "mods" / "broken" / "mod.ini")
      << "[mod]\nid = broken\nname = Broken\n";
  REQUIRE(f.Start());
  REQUIRE(f.m_Manager.SetEnabled("conformance-lua", false));

  auto rows = gtasamf::ui::ModsRows(f.m_Manager);
  REQUIRE(rows.size() == 3);
  CHECK(rows[0].m_Id == "broken");
  CHECK(rows[0].m_State == "failed: no mod.wasm");
  CHECK_FALSE(rows[0].m_bCanToggle);
  CHECK(rows[1].m_Id == "conformance-lua");
  CHECK(rows[1].m_Name == "Conformance (Lua)");
  CHECK(rows[1].m_Kind == "Lua");
  CHECK(rows[1].m_State == "off");
  CHECK_FALSE(rows[1].m_bOn);
  CHECK(rows[1].m_bCanToggle);
  CHECK(rows[2].m_Name == "Lifecycle test");
  CHECK(rows[2].m_Author == "gtasamf");
  CHECK(rows[2].m_Version == "1.0");
  CHECK(rows[2].m_Kind == "compiled");
  CHECK(rows[2].m_State == "running");
  CHECK(rows[2].m_bOn);
  CHECK_FALSE(rows[2].m_bLoose);
}

#include "common/ui/ui_notifications.h"

TEST_CASE(
    "toasts: three at a time, each timed from when it shows; the rest wait") {
  CModsFixture f;
  f.Install("test-hostapi", "toasty");
  std::ofstream(f.m_Root / "mods" / "toasty" / "mod.ini")
      << "[mod]\nid = toasty\nname = toasty\n";
  fs::create_directories(f.m_Root / "gtasamf" / "mod-data" / "toasty");
  std::ofstream(f.m_Root / "gtasamf" / "mod-data" / "toasty" / "settings.ini")
      << "scenario=limits\n";
  f.m_Game.m_Position = CVec3{};
  REQUIRE(f.Start());
  f.RunFrames(1); // queues 8 two-second toasts
  auto &q = f.m_Manager.Notifications();
  REQUIRE(q.size() == 8);
  gtasamf::ui::UpdateToasts(f.m_Manager);
  int started = 0;
  for (const CNotification &n : q)
    started += n.m_nUntilMs != 0;
  CHECK(started == gtasamf::ui::VISIBLE_TOASTS);
  CHECK(q[0].m_nUntilMs >= f.m_Manager.NowMs() + 1900);
  CHECK(q[3].m_nUntilMs == 0);
}
