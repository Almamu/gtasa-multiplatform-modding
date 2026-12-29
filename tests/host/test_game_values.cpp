// 007 T011: the core's game-value lookup over the generated table (api/game-values.tsv).
#include "doctest.h"

#include <string>

#include "common/mods/game_values.h"

namespace gv = gtasamf::game_values;

TEST_CASE("name to value")
{
    CHECK(gv::find("weapon_types", "ak47") == 30);
    CHECK(gv::find("weapon_types", "unarmed") == 0);
    CHECK(gv::find("models", "infernus") == 411);
    CHECK(gv::find("models", "_711_c") == 14668);           // a leading digit gets a `_`
    CHECK(gv::find("weather_regions", "default_") == 0);   // a reserved word gets a `_`
    CHECK(gv::find("stats", "respect_total") == 64);       // the game's stat names have no prefix
    CHECK(gv::find("ped_types", "gang2") == 8);
}

TEST_CASE("unknown sets and entries")
{
    CHECK_FALSE(gv::find("weapon_types", "not_a_weapon").has_value());
    CHECK_FALSE(gv::find("no_such_set", "ak47").has_value());
    CHECK_FALSE(gv::find("weapon_types", "").has_value());
    CHECK_FALSE(gv::find("", "").has_value());
    CHECK_FALSE(gv::find("weapon_types", "AK47").has_value()); // spellings are lower case
    CHECK(gv::has_set("weapon_types"));
    CHECK(gv::has_set("models"));
    CHECK_FALSE(gv::has_set("no_such_set"));
    CHECK_FALSE(gv::has_set("vehicle_colours")); // no entry is in both decompilations yet (#2917)
}

TEST_CASE("listing a set in the game's order")
{
    CHECK(gv::count("weapon_types") == 59);
    auto first = gv::entry_at("weapon_types", 0);
    REQUIRE(first.has_value());
    CHECK(first->name == "unarmed");
    CHECK(first->value == 0);
    auto ak = gv::entry_at("weapon_types", 30);
    REQUIRE(ak.has_value());
    CHECK(ak->name == "ak47");
    CHECK_FALSE(gv::entry_at("weapon_types", 59).has_value());
    CHECK_FALSE(gv::entry_at("no_such_set", 0).has_value());
    CHECK(gv::count("no_such_set") == 0);
    CHECK(gv::count("models") == 14832);
    // every entry of every set is found by its own name (the by-name index covers each set)
    for (const char* set : {"weapon_types", "stats", "models", "radar_sprites", "animations"}) {
        const std::uint32_t n = gv::count(set);
        for (std::uint32_t i = 0; i < n; ++i) {
            auto e = gv::entry_at(set, i);
            REQUIRE(e.has_value());
            CHECK(gv::find(set, e->name) == e->value);
        }
    }
}

TEST_CASE("value to name")
{
    CHECK(gv::name_of("weapon_types", 30) == std::string_view("ak47"));
    CHECK(gv::name_of("models", 411) == std::string_view("infernus"));
    CHECK_FALSE(gv::name_of("weapon_types", 12345).has_value());
    CHECK_FALSE(gv::name_of("no_such_set", 0).has_value());
    // an alias's value names the first entry: stats.first_int_stat is 120, people_killed_by_others's
    CHECK(gv::find("stats", "first_int_stat") == 120);
    CHECK(gv::name_of("stats", 120) == std::string_view("people_killed_by_others"));
}
