// 006 T028a (constitution VI): the conformance mods, pre-built in
// tests/host/mods/, run a whole session against the fake backend's known state
// (mods/conformance-c/known_state.h) and must report PASS for every v1 function
// and event they check. One test per language; Rust, Lua and JavaScript join as
// their tasks land (T024, T025-T028).
#include "doctest.h"

#include <cstring>
#include <fstream>

#include "../../mods/conformance-c/known_state.h"
#include "mods_fixture.h"

using namespace mods_test;

namespace {

void KnownState(CFakeGameBackend &g) {
  g.m_Position = CVec3{KS_POS_X, KS_POS_Y, KS_POS_Z};
  g.m_Status = CPlayerStatus{KS_HEALTH, KS_ARMOUR, KS_MONEY, KS_WANTED};
  g.m_nVehicleModel = KS_VEHICLE;
  g.m_Globals[KS_GLOBAL_I32_INDEX] = KS_GLOBAL_I32;
  float f = KS_GLOBAL_F32;
  int32_t bits;
  std::memcpy(&bits, &f, 4);
  g.m_Globals[KS_GLOBAL_F32_INDEX] = bits;
  g.m_Stats[KS_STAT_ID] = KS_STAT;
  CZoneSummary z0;
  z0.m_fCentreX = KS_ZONE0_X;
  z0.m_fCentreY = KS_ZONE0_Y;
  z0.m_nOwner = KS_ZONE0_OWNER;
  z0.m_Densities[KS_ZONE0_OWNER] = KS_ZONE0_GROVE_DENSITY;
  g.m_Zones = {z0, CZoneSummary{}};
  g.m_aCollectibles[static_cast<int>(COLLECTIBLE_TAG)] = {
      CCollectible{{KS_TAG0_X, 0, 0}, true}, CCollectible{{2, 0, 0}, false}};
}

void RunConformance(const std::string &id) {
  CModsFixture f;
  f.Install(id);
  fs::create_directories(f.m_Root / "gtasamf" / "mod-data" / id);
  std::ofstream(f.m_Root / "gtasamf" / "mod-data" / id / "settings.ini")
      << "conformance.strict=1\n";
  KnownState(f.m_Game);
  REQUIRE(f.Start());
  if (!f.Has("MOD_LOADED", "id=" + id))
    for (const CLine &l : f.m_Lines)
      MESSAGE(l.m_Event << ": " << l.m_Message);
  REQUIRE_MESSAGE(f.Has("MOD_LOADED", "id=" + id), "the mod didn't load");
  f.RunFrames(5);
  f.m_Manager.DebugAction(0, KS_DEBUG_ACTION);
  f.m_Manager.GameEnd();
  f.m_Manager.Stop();

  auto log = f.ModLog(id);
  std::string done;
  for (const char *pEvent : {"on_loaded", "on_game_start", "on_frame",
                             "on_game_end", "on_debug_action", "on_unloading"})
    CHECK_MESSAGE(f.Has("MOD_LOG", "id=" + id + " PASS " + std::string(pEvent) +
                                       " checks="),
                  pEvent);
  for (const std::string &l : log) {
    CHECK_MESSAGE(l.rfind("FAIL ", 0) != 0, l);
    if (l.rfind("DONE ", 0) == 0)
      done = l;
  }
  CHECK_FALSE(f.Has("MOD_FAULT", id));
  if (done.empty())
    for (const CLine &l : f.m_Lines)
      MESSAGE(l.m_Event << ": " << l.m_Message);
  REQUIRE_MESSAGE(!done.empty(),
                  "no DONE line: the mod didn't reach on_unloading");
  CHECK_MESSAGE(done.find(" fail=0") != std::string::npos, done);
  MESSAGE(done);
  CHECK_FALSE(f.Has(
      "MOD_LOG", "lines dropped")); // the mods stay under the log's rate limit
  auto at = done.find(" pass=");
  REQUIRE(at != std::string::npos);
  CHECK(std::stoi(done.substr(at + 6)) > 100);

  // what the mod left in the game, seen from the fake backend and the core
  CHECK(f.m_Game.m_HelpMessages ==
        std::vector<std::string>{"Conformance help"});
  CHECK(f.m_Game.m_Blips.empty()); // the kept blip went with the game's end
  CHECK(
      f.m_Game.m_Policy ==
      CGangPolicy::GameDefault()); // back to the game's rules once the mod left
  CHECK(f.m_Game.m_nPolicyApplied >= 2);
}

} // namespace

TEST_CASE("conformance: C") { RunConformance("conformance-c"); }
TEST_CASE("conformance: C++") { RunConformance("conformance-cpp"); }
TEST_CASE("conformance: Rust") { RunConformance("conformance-rust"); }
TEST_CASE("conformance: Lua") { RunConformance("conformance-lua"); }
TEST_CASE("conformance: JavaScript") { RunConformance("conformance-js"); }
