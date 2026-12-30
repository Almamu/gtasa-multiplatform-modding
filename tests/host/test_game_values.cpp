// 007 T011: the core's game-value lookup over the generated table
// (api/game-values.tsv).
#include "doctest.h"

#include <string>

#include "common/mods/game_values.h"

namespace gv = gtasamf::game_values;

TEST_CASE("name to value") {
  CHECK(gv::Find("weapon_types", "ak47") == 30);
  CHECK(gv::Find("weapon_types", "unarmed") == 0);
  CHECK(gv::Find("models", "infernus") == 411);
  CHECK(gv::Find("models", "_711_c") == 14668); // a leading digit gets a `_`
  CHECK(gv::Find("weather_regions", "default_") ==
        0); // a reserved word gets a `_`
  CHECK(gv::Find("stats", "respect_total") ==
        64); // the game's stat names have no prefix
  CHECK(gv::Find("ped_types", "gang2") == 8);
}

TEST_CASE("unknown sets and entries") {
  CHECK_FALSE(gv::Find("weapon_types", "not_a_weapon").has_value());
  CHECK_FALSE(gv::Find("no_such_set", "ak47").has_value());
  CHECK_FALSE(gv::Find("weapon_types", "").has_value());
  CHECK_FALSE(gv::Find("", "").has_value());
  CHECK_FALSE(
      gv::Find("weapon_types", "AK47").has_value()); // spellings are lower case
  CHECK(gv::HasSet("weapon_types"));
  CHECK(gv::HasSet("models"));
  CHECK_FALSE(gv::HasSet("no_such_set"));
  CHECK_FALSE(gv::HasSet(
      "vehicle_colours")); // no entry is in both decompilations yet (#2917)
}

TEST_CASE("listing a set in the game's order") {
  CHECK(gv::Count("weapon_types") == 59);
  auto first = gv::EntryAt("weapon_types", 0);
  REQUIRE(first.has_value());
  CHECK(first->m_Name == "unarmed");
  CHECK(first->m_nValue == 0);
  auto ak = gv::EntryAt("weapon_types", 30);
  REQUIRE(ak.has_value());
  CHECK(ak->m_Name == "ak47");
  CHECK_FALSE(gv::EntryAt("weapon_types", 59).has_value());
  CHECK_FALSE(gv::EntryAt("no_such_set", 0).has_value());
  CHECK(gv::Count("no_such_set") == 0);
  CHECK(gv::Count("models") == 14832);
  // every entry of every set is found by its own name (the by-name index covers
  // each set)
  for (const char *pSet :
       {"weapon_types", "stats", "models", "radar_sprites", "animations"}) {
    const uint32_t n = gv::Count(pSet);
    for (uint32_t i = 0; i < n; ++i) {
      auto e = gv::EntryAt(pSet, i);
      REQUIRE(e.has_value());
      CHECK(gv::Find(pSet, e->m_Name) == e->m_nValue);
    }
  }
}

TEST_CASE("value to name") {
  CHECK(gv::NameOf("weapon_types", 30) == std::string_view("ak47"));
  CHECK(gv::NameOf("models", 411) == std::string_view("infernus"));
  CHECK_FALSE(gv::NameOf("weapon_types", 12345).has_value());
  CHECK_FALSE(gv::NameOf("no_such_set", 0).has_value());
  // an alias's value names the first entry: stats.first_int_stat is 120,
  // people_killed_by_others's
  CHECK(gv::Find("stats", "first_int_stat") == 120);
  CHECK(gv::NameOf("stats", 120) ==
        std::string_view("people_killed_by_others"));
}
