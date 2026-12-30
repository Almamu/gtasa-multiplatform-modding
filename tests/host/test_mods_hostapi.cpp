// 006 T041: what the conformance mods don't cover: the limits, capabilities
// turned off, the shared gang policy between mods, textures' rules, and no
// player. Through test-hostapi's scenarios.
#include "doctest.h"

#include <fstream>

#include "mods_fixture.h"

using namespace mods_test;

namespace {

// test-hostapi installed as <id>, with the scenario (and value) in its settings
void Add(CModsFixture &f, const std::string &id, const std::string &scenario,
         int value = 0) {
  f.Install("test-hostapi", id);
  std::ofstream(f.m_Root / "mods" / id / "mod.ini")
      << "[mod]\nid = " << id << "\nname = " << id << "\n";
  fs::create_directories(f.m_Root / "gtasamf" / "mod-data" / id);
  std::ofstream(f.m_Root / "gtasamf" / "mod-data" / id / "settings.ini")
      << "scenario=" << scenario << "\nvalue=" << value << "\n";
}

std::string Said(const CModsFixture &f, const std::string &id,
                 const std::string &what) {
  for (const std::string &l : f.ModLog(id))
    if (l.rfind(what + "=", 0) == 0)
      return l.substr(what.size() + 1);
  return "(not logged)";
}

} // namespace

TEST_CASE("hostapi: per-mod limits (blips 64, textures 32, notifications 8) "
          "and size rules") {
  CModsFixture f;
  Add(f, "limits-a", "limits");
  Add(f, "limits-b", "limits");
  f.m_Game.m_Position = CVec3{};
  REQUIRE(f.Start());
  f.RunFrames(1);
  for (const char *pId : {"limits-a", "limits-b"}) { // the limits are per mod
    CHECK(Said(f, pId, "blips") == "64 then=-4");
    CHECK(Said(f, pId, "textures") == "32 then=-4");
    CHECK(Said(f, pId, "notifications") == "8 then=-4");
    CHECK(Said(f, pId, "notify_257") == "-3");
    CHECK(Said(f, pId, "notify_256_ok_or_limit") ==
          "-4"); // a valid toast, but the queue is full
    CHECK(Said(f, pId, "notify_10.5s") == "-3");
    CHECK(Said(f, pId, "page_title_65") == "-3");
    CHECK(Said(f, pId, "page_title_64") == "0");
    CHECK(Said(f, pId, "page_items_65") == "-3");
    CHECK(Said(f, pId, "page_items_64") == "0");
    CHECK(Said(f, pId, "page_item_text_257") == "-3");
  }
  CHECK(f.m_Game.m_Blips.size() == 128);
  CHECK(f.m_Manager.Notifications().size() == 16);
  f.m_Manager.GameEnd();
  CHECK(f.m_Game.m_Blips.empty()); // blips go with the game
}

TEST_CASE("hostapi: textures: PNG up to 1024 px a side, decoded to RGBA8, "
          "inside assets/ only") {
  CModsFixture f;
  Add(f, "tex", "textures");
  REQUIRE(f.Start());
  CHECK(Said(f, "tex", "max_1024") == "0");
  CHECK(Said(f, "tex", "too_wide") == "-3");
  CHECK(Said(f, "tex", "not_png") == "-3");
  CHECK(Said(f, "tex", "absolute") == "-3");
  int seen = 0;
  f.m_Manager.Textures().ForEach([&](Handle, OwnerId, CTexture &t) {
    ++seen;
    CHECK(t.m_nWidth == 1024);
    CHECK(t.m_nHeight == 1024);
    CHECK(t.m_Rgba.size() == 1024u * 1024u * 4u);
    CHECK(t.m_Rgba[2] == 0xff); // blue, RGBA order
    CHECK(t.m_Rgba[3] == 0xff);
  });
  CHECK(seen == 1);
}

TEST_CASE("hostapi: a capability turned off answers GTASAMF_E_UNAVAILABLE, the "
          "rest still works") {
  CModsFixture f;
  Add(f, "off", "unavailable");
  f.m_Game.m_Unavailable = {CAPABILITY_PLAYER, CAPABILITY_STATS,
                            CAPABILITY_GANGS, CAPABILITY_NOTIFY};
  f.m_Game.m_Position = CVec3{};
  REQUIRE(f.Start());
  CHECK(f.Has("MOD_CAPABILITY", "player=unavailable script_vars=available "
                                "stats=unavailable gangs=unavailable"));
  f.RunFrames(1);
  CHECK(Said(f, "off", "capability_player") == "0");
  CHECK(Said(f, "off", "player_position") == "-5");
  CHECK(Said(f, "off", "stat_get") == "-5");
  CHECK(Said(f, "off", "zone_count") == "-5");
  CHECK(Said(f, "off", "notify") == "-5");
  CHECK(Said(f, "off", "help_message") == "-5");
  CHECK(Said(f, "off", "setting_set_i32") ==
        "0"); // the core's own groups are always there
  CHECK(f.m_Game.m_HelpMessages.empty());
}

TEST_CASE("hostapi: no player yet is GTASAMF_E_NOT_FOUND, never made-up data") {
  CModsFixture f;
  Add(f, "noplayer", "no-player");
  REQUIRE(f.Start()); // the fake backend has no player status
  f.RunFrames(1);
  CHECK(Said(f, "noplayer", "player_health") == "-6");
}

TEST_CASE("hostapi: the gang policy is shared: last call wins, W_OVERRIDDEN, "
          "defaults come back") {
  CModsFixture f;
  Add(f, "policy-a", "policy", 1); // Grove fightable
  Add(f, "policy-b", "policy",
      0); // Grove not fightable, loaded after a (id order)
  REQUIRE(f.Start());
  CHECK(Said(f, "policy-a", "set_fightable") == "0");
  CHECK(Said(f, "policy-b", "set_fightable") ==
        "1"); // GTASAMF_W_OVERRIDDEN: a disagreed
  CHECK_FALSE(f.m_Game.m_Policy.m_Fightable[1]); // b's call came last
  CHECK(f.m_Manager.Policy()
            .m_Fightable[0]); // untouched fields keep the game's defaults

  REQUIRE(
      f.m_Manager.SetEnabled("policy-b", false)); // a's setting is the one left
  CHECK(f.m_Game.m_Policy.m_Fightable[1]);
  REQUIRE(f.m_Manager.SetEnabled(
      "policy-a", false)); // no mod sets it: the game's rules again
  CHECK(f.m_Game.m_Policy == CGangPolicy::GameDefault());
}

TEST_CASE("hostapi: two mods agreeing on the policy aren't told they were "
          "overridden") {
  CModsFixture f;
  Add(f, "agree-a", "policy", 1);
  Add(f, "agree-b", "policy", 1);
  REQUIRE(f.Start());
  CHECK(Said(f, "agree-a", "set_fightable") == "0");
  CHECK(Said(f, "agree-b", "set_fightable") == "0");
  CHECK(f.m_Game.m_Policy.m_Fightable[1]);
}
