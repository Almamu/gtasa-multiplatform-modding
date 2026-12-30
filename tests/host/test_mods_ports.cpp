// 006 T050-T052: the simple-tier ports of issue #11, pre-built in
// tests/host/mods/, against the fake backend: what each one sets in the game,
// its settings and its page.
#include "doctest.h"

#include <algorithm>
#include <fstream>
#include <sstream>

#include "mods_fixture.h"

using namespace mods_test;

namespace {

std::vector<std::string> page_lines(ModManager &m,
                                    std::string *title = nullptr) {
  std::vector<std::string> out;
  m.pages().for_each([&](Handle, OwnerId, Page &p) {
    if (title)
      *title = p.title;
    for (const PageItem &i : p.items)
      out.push_back(i.text);
  });
  return out;
}

bool any_contains(const std::vector<std::string> &lines, const std::string &s) {
  for (const std::string &l : lines)
    if (l.find(s) != std::string::npos)
      return true;
  return false;
}

std::string read_file(const fs::path &p) {
  std::ifstream in(p);
  std::stringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

} // namespace

TEST_CASE("ExGangWars (C++): every gang but the Families, defensive wars "
          "anywhere, blended colours") {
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
  for (int g = 0; g < kGangCount; ++g)
    want.fightable[static_cast<std::size_t>(g)] = g != 1;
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
  CHECK(f.game.policy ==
        GangPolicy::game_default()); // disabling it restores the game's rules
  // the settings file has every CanFightWith but the Families', as
  // ExGangWars.ini
  const std::string ini = read_file(f.root / "gtasamf" / "mod-data" /
                                    "exgangwars" / "settings.ini");
  for (int g = 1; g <= kGangCount;
       ++g) // all but Gang2: the Families are never fought
    if (g != 2)
      CHECK_MESSAGE(ini.find("Gang" + std::to_string(g) + ".CanFightWith") !=
                        std::string::npos,
                    ini);
  CHECK_FALSE(f.has("MOD_FAULT", "exgangwars"));
}

TEST_CASE("ExGangWars (C++): CanFightWith = 0 leaves a gang out; the page "
          "counts zones in a game") {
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

TEST_CASE("ExGangWars (C++): without the gangs capability it says so and "
          "changes nothing") {
  ModsFixture f;
  f.install("exgangwars");
  f.game.unavailable.insert(Capability::Gangs);
  REQUIRE(f.start());
  CHECK(f.game.policy == GangPolicy::game_default());
  CHECK(any_contains(page_lines(f.manager), "the game's rules apply"));
  CHECK_FALSE(f.has("MOD_FAULT", "exgangwars"));
}

// ---- Collectibles on Radar (Lua, T051)
// --------------------------------------------------------

namespace {

int count_blips(const FakeGameBackend &g, std::uint32_t rgba, bool always) {
  int n = 0;
  for (const auto &[id, b] : g.blips)
    n += b.rgba == rgba && b.always_visible == always;
  return n;
}

void collectibles_world(FakeGameBackend &g) {
  g.position = Vec3{0, 0, 0};
  auto &tags = g.collectibles[static_cast<int>(CollectibleKind::Tag)];
  tags = {Collectible{{10, 0, 0}, false}, Collectible{{20, 0, 0}, true},
          Collectible{{5000, 0, 0}, false}};
  auto &oysters = g.collectibles[static_cast<int>(CollectibleKind::Oyster)];
  oysters = {Collectible{{900, 0, 0}, false},
             Collectible{{600, 0, 0}, false}}; // none in range
  auto &jumps = g.collectibles[static_cast<int>(CollectibleKind::UniqueJump)];
  for (int i = 0; i < 100; ++i)
    jumps.push_back(Collectible{{0, static_cast<float>(i), 0}, false});
}

} // namespace

TEST_CASE("Collectibles on Radar (Lua): blips near the player, the nearest of "
          "a kind out of range, at most 64") {
  ModsFixture f;
  f.install("collectibles-on-radar");
  collectibles_world(f.game);
  REQUIRE(f.start());
  REQUIRE(f.has("MOD_LOADED", "id=collectibles-on-radar"));
  f.run_frames(12); // loading the positions, then a scan (one kind a frame)

  const std::uint32_t tag = 0x55FF55FF, oyster = 0xFFFF99FF, usj = 0xCC99FFFF;
  CHECK(count_blips(f.game, tag, false) ==
        1); // the uncollected tag 10 m away, not the collected one
  CHECK(count_blips(f.game, oyster, true) ==
        1); // none in range: the nearest, always visible
  bool nearest_oyster = false;
  for (const auto &[id, b] : f.game.blips)
    nearest_oyster |= b.rgba == oyster && b.at.x == 600;
  CHECK(nearest_oyster);
  CHECK(f.game.blips.size() <= 64);
  CHECK(count_blips(f.game, usj, false) ==
        64 - 5 - 1); // the room left, nearest first

  // the tag gets sprayed: its blip goes at the next refresh, and the far one
  // becomes the nearest
  f.game.collectibles[static_cast<int>(CollectibleKind::Tag)][0].collected =
      true;
  f.run_frames(45); // a refresh (1 s) and its scan
  CHECK(count_blips(f.game, tag, false) == 0);
  CHECK(count_blips(f.game, tag, true) == 1);

  // the player walks to the oysters: in range now, so no longer forced to the
  // edge
  f.game.position = Vec3{700, 0, 0};
  f.run_frames(45);
  CHECK(count_blips(f.game, oyster, false) == 2);
  CHECK(count_blips(f.game, oyster, true) == 0);

  std::string title;
  auto lines = page_lines(f.manager, &title);
  CHECK(title == "Collectibles on Radar");
  f.run_frames(200); // the page refreshes every 5 s
  lines = page_lines(f.manager);
  CHECK(any_contains(lines, "Tags: 2 of 3 sprayed"));
  CHECK(any_contains(lines, "Unique stunt jumps: 0 of 100 done"));
  CHECK_FALSE(f.has("MOD_FAULT", "collectibles-on-radar"));
  CHECK_FALSE(f.has("MOD_LOG", "lines dropped"));

  f.manager.game_end();
  CHECK(f.game.blips.empty());
}

TEST_CASE("Collectibles on Radar (Lua): the original's settings, written on "
          "first start and honoured") {
  ModsFixture f;
  f.install("collectibles-on-radar");
  const fs::path dir =
      f.root / "gtasamf" / "mod-data" / "collectibles-on-radar";
  fs::create_directories(dir);
  std::ofstream(dir / "settings.ini") << "show_usjs=0\nshow_nearest=0\ncolor_"
                                         "tag=#112233\ncolor_oyster=nonsense\n";
  collectibles_world(f.game);
  REQUIRE(f.start());
  f.run_frames(12); // loading the positions, then a scan (one kind a frame)
  CHECK(count_blips(f.game, 0x112233FF, false) == 1);
  CHECK(count_blips(f.game, 0xCC99FFFF, false) == 0); // jumps off
  CHECK(count_blips(f.game, 0xFFFF99FF, true) == 0);  // no nearest
  CHECK(f.has("MOD_LOG", "color_oyster = nonsense isn't #RRGGBB or #RRGGBBAA"));
  f.manager.stop();
  const std::string ini = read_file(dir / "settings.ini");
  for (const char *k :
       {"show_tags", "show_snapshots", "show_horseshoes", "show_oysters",
        "show_usjs", "show_nearest", "color_tag", "color_snapshot",
        "color_horseshoe", "color_oyster", "color_usj", "range"})
    CHECK_MESSAGE(ini.find(std::string(k) + "=") != std::string::npos, k);
  CHECK(ini.find("color_oyster=#FFFF99") != std::string::npos);
}

// ---- Achievements (JavaScript, T052)
// ----------------------------------------------------------

namespace {

std::vector<std::string> toasts(ModManager &m) {
  std::vector<std::string> out;
  for (const Notification &n : m.notifications())
    out.push_back(n.text);
  return out;
}

// a game has every script global and stat (0 until set); the fake has only what
// a test sets
void every_global_and_stat(FakeGameBackend &g) {
  for (int i = 0; i < 10000; ++i)
    g.globals[i] = 0;
  for (int i = 0; i < 344; ++i)
    g.stats[i] = 0;
}

void achievements_world(FakeGameBackend &g) {
  every_global_and_stat(g);
  g.status = PlayerStatus{100, 0, 500, 0};
  g.globals[448] = 1; // "Big Smoke" done before the game was loaded
}

} // namespace

TEST_CASE("Achievements (JS): done before the game is granted quietly; new "
          "ones notify, show and stay") {
  ModsFixture f;
  f.install("achievements");
  achievements_world(f.game);
  REQUIRE(f.start());
  REQUIRE(f.has("MOD_LOADED", "id=achievements"));
  f.run_frames(30); // the first round of checks, silent
  CHECK(f.has(
      "MOD_LOG",
      "unlocked ACH01 Getting Started (already done when the game started)"));
  CHECK(toasts(f.manager).empty());

  // a stat and a global reach their thresholds while playing
  f.game.stats[21] = 1000;  // maximum weight
  f.game.globals[1487] = 1; // Paramedic
  f.run_frames(40);
  auto t = toasts(f.manager);
  CHECK(std::find(t.begin(), t.end(),
                  "Achievement Unlocked: I'll Have Two Number 9s") != t.end());
  CHECK(std::find(t.begin(), t.end(), "Achievement Unlocked: Saviour") !=
        t.end());
  for (const Notification &n : f.manager.notifications())
    CHECK(n.texture != 0); // with its icon

  // Pay 'n' Spray: the resprays stat rises while wanted
  f.game.status->wanted = 2;
  f.run_frames(40);
  f.game.stats[138] = 1;
  f.game.status->wanted = 0;
  f.run_frames(40);
  CHECK(f.has("MOD_LOG", "unlocked ACH08"));

  // a respray with no wanted level doesn't count twice or wrongly: nothing else
  // unlocked
  CHECK_FALSE(f.has("MOD_LOG", "unlocked ACH30"));
  f.game.status->wanted = 6;
  f.run_frames(40);
  CHECK(f.has("MOD_LOG", "unlocked ACH30 Public Enemy No. 1"));

  std::string title;
  auto lines = page_lines(f.manager, &title);
  CHECK(title == "Achievements");
  CHECK(any_contains(lines, "Unlocked: 5 of 28"));
  CHECK(any_contains(lines, "Saviour: Complete 12 levels of Paramedic."));
  CHECK_FALSE(f.has("MOD_FAULT", "achievements"));
  f.manager.game_end();
  f.manager.stop();

  // the progress is the mod's saved data: a new session starts with the five
  // unlocked
  ModsFixture g2;
  fs::create_directories(g2.root / "gtasamf" / "mod-data");
  fs::copy(f.root / "gtasamf" / "mod-data" / "achievements",
           g2.root / "gtasamf" / "mod-data" / "achievements",
           fs::copy_options::recursive);
  g2.install("achievements");
  g2.game.status = PlayerStatus{100, 0, 0, 0};
  every_global_and_stat(g2.game);
  REQUIRE(g2.start());
  CHECK(any_contains(page_lines(g2.manager), "Unlocked: 5 of 28"));
  g2.run_frames(40);
  CHECK(toasts(g2.manager).empty());
}

TEST_CASE("Achievements (JS): a clean day, Toreno's shortcut, the Wheel of "
          "Fortune, every turf") {
  ModsFixture f;
  f.install("achievements");
  f.game.status = PlayerStatus{100, 0, 0, 0};
  every_global_and_stat(f.game);
  REQUIRE(f.start());
  f.run_frames(30); // the first round of checks, silent

  // 24 game hours (24 minutes of play) with no wanted level or kill; a kill
  // restarts the count
  f.run_frames(2 * 12, 30.0f); // 12 minutes, in 30-second frames
  f.game.stats[121] = 1;
  f.run_frames(2 * 20, 30.0f); // 20 more: not 24 since the kill
  CHECK_FALSE(f.has("MOD_LOG", "unlocked ACH29"));
  f.run_frames(2 * 5, 30.0f);
  CHECK(f.has("MOD_LOG", "unlocked ACH29 Today Was a Good Day"));

  // Toreno: the counter from 4 straight to 24
  f.game.globals[7321] = 4;
  f.run_frames(40);
  f.game.globals[7321] = 24;
  f.run_frames(40);
  CHECK(f.has("MOD_LOG", "unlocked ACH10"));

  // the Wheel of Fortune: $1,500 won in one spin, with a stake and no refund
  f.game.globals[9438] = 100;
  f.game.stats[37] = 1500;
  f.run_frames(40);
  CHECK(f.has("MOD_LOG", "unlocked ACH21 Lucky Spinner"));

  // every turf, every property and a million
  ZoneInfo grove;
  grove.owner = 1;
  grove.densities[1] = 40;
  f.game.zones = {grove, grove, ZoneInfo{}};
  for (int i = 3; i <= 31; ++i)
    f.game.globals[1621 + i] = 1;
  f.game.status->money = 1000000;
  f.run_frames(30 * 6);
  CHECK(f.has("MOD_LOG", "unlocked ACH32"));
  CHECK_FALSE(f.has("MOD_FAULT", "achievements"));
  CHECK_FALSE(f.has("MOD_LOG", "lines dropped"));
}
