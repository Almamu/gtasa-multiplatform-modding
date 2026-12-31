// Spec 009: merging data files as modloader does (research R3), and the cache
// (research R4). The fixtures are written here, in the game's formats; no game
// data is copied.
#include "doctest.h"

#include <string>
#include <vector>

#include "common/resources/data_cache.h"
#include "common/resources/data_merge.h"
#include "resources_fixture.h"

using namespace gtasamf::resources;
using resources_test::CScratch;

namespace {

const char *const HANDLING = "; the game's\r\n"
                             "LANDSTAL 1700.0 5008.3 2.5\r\n"
                             "INFERNUS 1400.0 2725.3 1.5\r\n"
                             "! BIKE 0.2 0.5\r\n"
                             ";the end\r\n";

} // namespace

TEST_CASE("data merge: one copy alone isn't merged; the session serves it "
          "whole (FR-003)") {
  // the merge itself, with one copy: the copy's records, the game's removed
  const CDataMergeResult r = CDataMerge::Merge(
      DATA_FORMAT_HANDLING, HANDLING, {"INFERNUS 1500.0 2725.3 1.5\r\n"});
  CHECK(r.m_Text.find("LANDSTAL") == std::string::npos);
  CHECK(r.m_Dropped[0] == 2); // LANDSTAL and the bike line
}

TEST_CASE("data merge: handling.cfg, different records from two copies both "
          "apply; the same record goes to the higher copy") {
  const std::string a = "LANDSTAL 1700.0 5008.3 2.5\r\n"
                        "INFERNUS 1500.0 2725.3 1.5\r\n" // A changes INFERNUS
                        "! BIKE 0.2 0.5\r\n;the end\r\n";
  const std::string b = "LANDSTAL 1900.0 5008.3 2.5\r\n" // B changes LANDSTAL
                        "INFERNUS 1400.0 2725.3 1.5\r\n"
                        "! BIKE 0.2 0.5\r\n;the end\r\n";
  CDataMergeResult r =
      CDataMerge::Merge(DATA_FORMAT_HANDLING, HANDLING, {a, b});
  CHECK(r.m_Text == "; the game's\r\n"
                    "LANDSTAL 1900.0 5008.3 2.5\r\n"
                    "INFERNUS 1500.0 2725.3 1.5\r\n"
                    "! BIKE 0.2 0.5\r\n"
                    ";the end\r\n");
  CHECK(r.m_Conflicts.empty());
  // both change INFERNUS differently: the higher (first) copy wins, reported
  const std::string c = "LANDSTAL 1700.0 5008.3 2.5\r\n"
                        "INFERNUS 1600.0 2725.3 1.5\r\n"
                        "! BIKE 0.2 0.5\r\n";
  r = CDataMerge::Merge(DATA_FORMAT_HANDLING, HANDLING, {a, c});
  CHECK(r.m_Text.find("INFERNUS 1500.0") != std::string::npos);
  REQUIRE(r.m_Conflicts.size() == 1);
  CHECK(r.m_Conflicts[0].m_Record ==
        "infernus"); // keys as compared: lower case
  CHECK(r.m_Conflicts[0].m_nWinner == 0);
}

TEST_CASE("data merge: a record one copy leaves out is removed; formatting "
          "differences aren't changes") {
  const std::string full = "LANDSTAL 1700 5008.3 2.50\r\n" // the same values
                           "INFERNUS 1400.0 2725.3 1.5\r\n"
                           "!   BIKE   0.2  0.5\r\n";
  const std::string partial = "INFERNUS 1400.0 2725.3 1.5\r\n"
                              "! BIKE 0.2 0.5\r\n";
  const CDataMergeResult r =
      CDataMerge::Merge(DATA_FORMAT_HANDLING, HANDLING, {full, partial});
  CHECK(r.m_Text.find("LANDSTAL") == std::string::npos);
  CHECK(r.m_Text.find("INFERNUS 1400.0 2725.3 1.5") != std::string::npos);
  CHECK(r.m_Dropped[0] == 0);
  CHECK(r.m_Dropped[1] == 1);
  CHECK(r.m_Conflicts.empty());
}

TEST_CASE("data merge: .ide by id per section, txdp by dictionary; a full "
          "map's copy keeps no game record") {
  const std::string game = "objs\n"
                           "100, lae_road, lae, 100, 0\n"
                           "101, lae_wall, lae, 100, 0\n"
                           "end\n"
                           "txdp\n"
                           "lae, gen\n"
                           "end\n";
  const std::string modA = "objs\n"
                           "100, lae_road, lae, 100, 0\n"
                           "101, lae_wall, lae, 120, 0\n" // changed
                           "end\n"
                           "txdp\nlae, gen\nend\n";
  const std::string modB = "objs\n"
                           "100, lae_road, lae, 100, 0\n"
                           "101, lae_wall, lae, 100, 0\n"
                           "200, newthing, lae, 50, 0\n" // added
                           "end\n"
                           "txdp\nlae, gen\nnewtxd, gen\nend\n";
  CDataMergeResult r = CDataMerge::Merge(DATA_FORMAT_IDE, game, {modA, modB});
  CHECK(r.m_Text == "objs\n"
                    "100, lae_road, lae, 100, 0\n"
                    "101, lae_wall, lae, 120, 0\n"
                    "200, newthing, lae, 50, 0\n"
                    "end\n"
                    "txdp\n"
                    "lae, gen\n"
                    "newtxd, gen\n"
                    "end\n");
  // a full map's copy: other ids; merged with another copy, the game's ids it
  // lacks are gone (the PS2 set, spec clarification)
  const std::string map = "objs\n5000, ps2_road, ps2, 100, 0\nend\n"
                          "txdp\nend\n";
  r = CDataMerge::Merge(DATA_FORMAT_IDE, game, {map, modA});
  CHECK(r.m_Text.find("lae_road") == std::string::npos);
  CHECK(r.m_Text.find("lae_wall") == std::string::npos);
  CHECK(r.m_Text.find("ps2_road") != std::string::npos);
}

TEST_CASE("data merge: carcols.dat colours by index, cars by name; "
          "object.dat by model") {
  const std::string game = "col\n0,0,0\n245,245,245\nend\n"
                           "car\nlandstal, 4,1, 123,1\nend\n";
  const std::string a = "col\n0,0,0\n245,245,245\n10,20,30\nend\n" // a colour
                        "car\nlandstal, 4,1, 123,1\nend\n";
  const std::string b = "col\n0,0,0\n245,245,245\nend\n"
                        "car\nlandstal, 4,1, 123,1\ninfernus, 1,1\nend\n";
  CDataMergeResult r = CDataMerge::Merge(DATA_FORMAT_CARCOLS, game, {a, b});
  CHECK(r.m_Text == "col\n0,0,0\n245,245,245\n10,20,30\nend\n"
                    "car\nlandstal, 4,1, 123,1\ninfernus, 1,1\nend\n");
  const std::string objGame = "; name, mass\r\nfence1, 100.0\r\nbin1, 20.0\r\n";
  r = CDataMerge::Merge(DATA_FORMAT_OBJECT, objGame,
                        {"fence1, 150.0\r\nbin1, 20.0\r\n",
                         "fence1, 100.0\r\nbin1, 20.0\r\nnewobj, 5.0\r\n"});
  CHECK(r.m_Text ==
        "; name, mass\r\nfence1, 150.0\r\nbin1, 20.0\r\nnewobj, 5.0\r\n");
}

TEST_CASE("data merge: a line it can't read is skipped and reported") {
  const std::string game = "objs\n100, a, b, 100, 0\nend\n";
  const std::string bad = "objs\n100, a, b, 100, 0\nxx, broken\nend\n";
  const CDataMergeResult r =
      CDataMerge::Merge(DATA_FORMAT_IDE, game, {bad, game});
  REQUIRE(r.m_Malformed[0].size() == 1);
  CHECK(r.m_Malformed[0][0] == 3);
  CHECK(r.m_Text == game);
}

TEST_CASE("data merge: modloader's dominance, the less common change wins "
          "over the higher entry's") {
  // A (highest) sets 1500; B and C both set 1600: modloader picks the less
  // common value, A's
  const std::string a = "INFERNUS 1500.0 2725.3 1.5\nLANDSTAL 1700.0 5008.3 "
                        "2.5\n! BIKE 0.2 0.5\n";
  const std::string bc = "INFERNUS 1600.0 2725.3 1.5\nLANDSTAL 1700.0 5008.3 "
                         "2.5\n! BIKE 0.2 0.5\n";
  const CDataMergeResult r =
      CDataMerge::Merge(DATA_FORMAT_HANDLING, HANDLING, {bc, a, bc});
  CHECK(r.m_Text.find("INFERNUS 1500.0") != std::string::npos);
}

TEST_CASE("data cache: a hit for the same inputs; a change rebuilds") {
  CScratch s;
  const auto game = s.Write("game/data/handling.cfg", HANDLING);
  const auto copy = s.Write("p/handling.cfg", "INFERNUS 1500 1 1\n");
  const CDataCache cache(s.m_Root / "cache", "0.6.0");
  const std::vector<std::filesystem::path> inputs{game, copy};
  CHECK_FALSE(cache.Find("handling.cfg", inputs, "game,p"));
  auto stored = cache.Store("handling.cfg", inputs, "game,p", "merged\n");
  REQUIRE(stored);
  CHECK(CScratch::Read(*stored) == "merged\n");
  CHECK(cache.Find("handling.cfg", inputs, "game,p"));
  CHECK_FALSE(cache.Find("handling.cfg", inputs, "game,q")); // the order
  CHECK_FALSE(CDataCache(s.m_Root / "cache", "0.6.1")
                  .Find("handling.cfg", inputs, "game,p")); // the version
  s.Write("p/handling.cfg", "INFERNUS 1600 1 1\n");         // an input
  CHECK_FALSE(cache.Find("handling.cfg", inputs, "game,p"));
  std::filesystem::remove_all(s.m_Root / "cache");
  CHECK_FALSE(cache.Find("handling.cfg", inputs, "game,p")); // safe to delete
}
