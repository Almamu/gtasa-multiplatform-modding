// 006 T050-T052: the simple-tier ports of issue #11, pre-built in tests/host/mods/, against the fake
// backend: what each one sets in the game, its settings and its page.
#include "doctest.h"

#include <fstream>
#include <sstream>

#include "mods_fixture.h"

using namespace mods_test;

namespace {

std::vector<std::string> page_lines(ModManager& m, std::string* title = nullptr)
{
    std::vector<std::string> out;
    m.pages().for_each([&](Handle, OwnerId, Page& p) {
        if (title) *title = p.title;
        for (const PageItem& i : p.items) out.push_back(i.text);
    });
    return out;
}

bool any_contains(const std::vector<std::string>& lines, const std::string& s)
{
    for (const std::string& l : lines)
        if (l.find(s) != std::string::npos) return true;
    return false;
}

std::string read_file(const fs::path& p)
{
    std::ifstream in(p);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

} // namespace

TEST_CASE("ExGangWars (C++): every gang but the Families, defensive wars anywhere, blended colours")
{
    ModsFixture f;
    f.install("exgangwars");
    ZoneInfo grove, aztecas;
    grove.owner = 1;
    grove.densities[1] = 30;
    aztecas.owner = 7;
    aztecas.densities[7] = 20;
    f.game.zones = {grove, aztecas, aztecas, ZoneInfo{}};
    REQUIRE(f.start());
    REQUIRE(f.has("MOD_LOADED", "id=exgangwars"));

    GangPolicy want;
    for (int g = 0; g < kGangCount; ++g) want.fightable[static_cast<std::size_t>(g)] = g != 1;
    want.defensive_wars_anywhere = true;
    want.zone_colour_mode = 1;
    CHECK(f.game.policy == want);

    f.run_frames(1);
    f.manager.game_end();
    std::string title;
    auto lines = page_lines(f.manager, &title);
    CHECK(title == "Extended Gang Wars");
    CHECK(any_contains(lines, "Varrio Los Aztecas: wars on"));
    CHECK(any_contains(lines, "Grove Street Families: your gang"));

    REQUIRE(f.manager.set_enabled("exgangwars", false));
    CHECK(f.game.policy == GangPolicy::game_default()); // disabling it restores the game's rules
    // the settings file has every CanFightWith but the Families', as ExGangWars.ini
    const std::string ini = read_file(f.root / "gtasamf" / "mod-data" / "exgangwars" / "settings.ini");
    for (int g = 1; g <= kGangCount; ++g) // all but Gang2: the Families are never fought
        if (g != 2) CHECK_MESSAGE(ini.find("Gang" + std::to_string(g) + ".CanFightWith") != std::string::npos, ini);
    CHECK_FALSE(f.has("MOD_FAULT", "exgangwars"));
}

TEST_CASE("ExGangWars (C++): CanFightWith = 0 leaves a gang out; the page counts zones in a game")
{
    ModsFixture f;
    f.install("exgangwars");
    fs::create_directories(f.root / "gtasamf" / "mod-data" / "exgangwars");
    std::ofstream(f.root / "gtasamf" / "mod-data" / "exgangwars" / "settings.ini")
        << "Gang4.CanFightWith=0\nGang8.CanFightWith=0\n";
    ZoneInfo grove, aztecas;
    grove.owner = 1;
    grove.densities[1] = 30;
    aztecas.owner = 7;
    aztecas.densities[7] = 20;
    f.game.zones = {grove, aztecas, aztecas, ZoneInfo{}};
    REQUIRE(f.start());
    CHECK(f.game.policy.fightable[3] == false); // Rifa
    CHECK(f.game.policy.fightable[7] == false); // Aztecas
    CHECK(f.game.policy.fightable[4] == true);  // Da Nang Boys
    CHECK(f.game.policy.fightable[1] == false); // never the Families

    f.run_frames(2);
    auto lines = page_lines(f.manager);
    CHECK(any_contains(lines, "Your gang holds 1 of the 3 zones gangs hold."));
    CHECK(any_contains(lines, "Varrio Los Aztecas: wars off, 2 zones"));
    CHECK(any_contains(lines, "Ballas: wars on, 0 zones"));
}

TEST_CASE("ExGangWars (C++): without the gangs capability it says so and changes nothing")
{
    ModsFixture f;
    f.install("exgangwars");
    f.game.unavailable.insert(Capability::Gangs);
    REQUIRE(f.start());
    CHECK(f.game.policy == GangPolicy::game_default());
    CHECK(any_contains(page_lines(f.manager), "the game's rules apply"));
    CHECK_FALSE(f.has("MOD_FAULT", "exgangwars"));
}
