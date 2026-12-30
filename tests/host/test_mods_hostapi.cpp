// 006 T041: what the conformance mods don't cover: the limits, capabilities
// turned off, the shared gang policy between mods, textures' rules, and no
// player. Through test-hostapi's scenarios.
#include "doctest.h"

#include <fstream>

#include "mods_fixture.h"

using namespace mods_test;

namespace {

// test-hostapi installed as <id>, with the scenario (and value) in its settings
void add(ModsFixture &f, const std::string &id, const std::string &scenario,
         int value = 0) {
  f.install("test-hostapi", id);
  std::ofstream(f.root / "mods" / id / "mod.ini")
      << "[mod]\nid = " << id << "\nname = " << id << "\n";
  fs::create_directories(f.root / "gtasamf" / "mod-data" / id);
  std::ofstream(f.root / "gtasamf" / "mod-data" / id / "settings.ini")
      << "scenario=" << scenario << "\nvalue=" << value << "\n";
}

std::string said(const ModsFixture &f, const std::string &id,
                 const std::string &what) {
  for (const std::string &l : f.mod_log(id))
    if (l.rfind(what + "=", 0) == 0)
      return l.substr(what.size() + 1);
  return "(not logged)";
}

} // namespace

TEST_CASE("hostapi: per-mod limits (blips 64, textures 32, notifications 8) "
          "and size rules") {
  ModsFixture f;
  add(f, "limits-a", "limits");
  add(f, "limits-b", "limits");
  f.game.position = Vec3{};
  REQUIRE(f.start());
  f.run_frames(1);
  for (const char *id : {"limits-a", "limits-b"}) { // the limits are per mod
    CHECK(said(f, id, "blips") == "64 then=-4");
    CHECK(said(f, id, "textures") == "32 then=-4");
    CHECK(said(f, id, "notifications") == "8 then=-4");
    CHECK(said(f, id, "notify_257") == "-3");
    CHECK(said(f, id, "notify_256_ok_or_limit") ==
          "-4"); // a valid toast, but the queue is full
    CHECK(said(f, id, "notify_10.5s") == "-3");
    CHECK(said(f, id, "page_title_65") == "-3");
    CHECK(said(f, id, "page_title_64") == "0");
    CHECK(said(f, id, "page_items_65") == "-3");
    CHECK(said(f, id, "page_items_64") == "0");
    CHECK(said(f, id, "page_item_text_257") == "-3");
  }
  CHECK(f.game.blips.size() == 128);
  CHECK(f.manager.notifications().size() == 16);
  f.manager.game_end();
  CHECK(f.game.blips.empty()); // blips go with the game
}

TEST_CASE("hostapi: textures: PNG up to 1024 px a side, decoded to RGBA8, "
          "inside assets/ only") {
  ModsFixture f;
  add(f, "tex", "textures");
  REQUIRE(f.start());
  CHECK(said(f, "tex", "max_1024") == "0");
  CHECK(said(f, "tex", "too_wide") == "-3");
  CHECK(said(f, "tex", "not_png") == "-3");
  CHECK(said(f, "tex", "absolute") == "-3");
  int seen = 0;
  f.manager.textures().for_each([&](Handle, OwnerId, Texture &t) {
    ++seen;
    CHECK(t.width == 1024);
    CHECK(t.height == 1024);
    CHECK(t.rgba.size() == 1024u * 1024u * 4u);
    CHECK(t.rgba[2] == 0xff); // blue, RGBA order
    CHECK(t.rgba[3] == 0xff);
  });
  CHECK(seen == 1);
}

TEST_CASE("hostapi: a capability turned off answers GTASAMF_E_UNAVAILABLE, the "
          "rest still works") {
  ModsFixture f;
  add(f, "off", "unavailable");
  f.game.unavailable = {Capability::Player, Capability::Stats,
                        Capability::Gangs, Capability::Notify};
  f.game.position = Vec3{};
  REQUIRE(f.start());
  CHECK(f.has("MOD_CAPABILITY", "player=unavailable script_vars=available "
                                "stats=unavailable gangs=unavailable"));
  f.run_frames(1);
  CHECK(said(f, "off", "capability_player") == "0");
  CHECK(said(f, "off", "player_position") == "-5");
  CHECK(said(f, "off", "stat_get") == "-5");
  CHECK(said(f, "off", "zone_count") == "-5");
  CHECK(said(f, "off", "notify") == "-5");
  CHECK(said(f, "off", "help_message") == "-5");
  CHECK(said(f, "off", "setting_set_i32") ==
        "0"); // the core's own groups are always there
  CHECK(f.game.help_messages.empty());
}

TEST_CASE("hostapi: no player yet is GTASAMF_E_NOT_FOUND, never made-up data") {
  ModsFixture f;
  add(f, "noplayer", "no-player");
  REQUIRE(f.start()); // the fake backend has no player status
  f.run_frames(1);
  CHECK(said(f, "noplayer", "player_health") == "-6");
}

TEST_CASE("hostapi: the gang policy is shared: last call wins, W_OVERRIDDEN, "
          "defaults come back") {
  ModsFixture f;
  add(f, "policy-a", "policy", 1); // Grove fightable
  add(f, "policy-b", "policy",
      0); // Grove not fightable, loaded after a (id order)
  REQUIRE(f.start());
  CHECK(said(f, "policy-a", "set_fightable") == "0");
  CHECK(said(f, "policy-b", "set_fightable") ==
        "1");                              // GTASAMF_W_OVERRIDDEN: a disagreed
  CHECK_FALSE(f.game.policy.fightable[1]); // b's call came last
  CHECK(f.manager.policy()
            .fightable[0]); // untouched fields keep the game's defaults

  REQUIRE(
      f.manager.set_enabled("policy-b", false)); // a's setting is the one left
  CHECK(f.game.policy.fightable[1]);
  REQUIRE(f.manager.set_enabled(
      "policy-a", false)); // no mod sets it: the game's rules again
  CHECK(f.game.policy == GangPolicy::game_default());
}

TEST_CASE("hostapi: two mods agreeing on the policy aren't told they were "
          "overridden") {
  ModsFixture f;
  add(f, "agree-a", "policy", 1);
  add(f, "agree-b", "policy", 1);
  REQUIRE(f.start());
  CHECK(said(f, "agree-a", "set_fightable") == "0");
  CHECK(said(f, "agree-b", "set_fightable") == "0");
  CHECK(f.game.policy.fightable[1]);
}
