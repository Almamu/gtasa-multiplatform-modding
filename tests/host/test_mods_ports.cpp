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

std::vector<std::string> PageLines(CModManager &m,
                                   std::string *pTitle = nullptr) {
  std::vector<std::string> out;
  m.Pages().ForEach([&](Handle, OwnerId, CPage &p) {
    if (pTitle)
      *pTitle = p.m_Title;
    for (const CPageItem &i : p.m_Items)
      out.push_back(i.m_Text);
  });
  return out;
}

bool AnyContains(const std::vector<std::string> &lines, const std::string &s) {
  for (const std::string &l : lines)
    if (l.find(s) != std::string::npos)
      return true;
  return false;
}

std::string ReadFile(const fs::path &p) {
  std::ifstream in(p);
  std::stringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

} // namespace

TEST_CASE("ExGangWars (C++): every gang but the Families, defensive wars "
          "anywhere, blended colours") {
  CModsFixture f;
  f.Install("exgangwars");
  CZoneSummary grove, aztecas;
  grove.m_nOwner = 1;
  grove.m_Densities[1] = 30;
  aztecas.m_nOwner = 7;
  aztecas.m_Densities[7] = 20;
  f.m_Game.m_Zones = {grove, aztecas, aztecas, CZoneSummary{}};
  REQUIRE(f.Start());
  REQUIRE(f.Has("MOD_LOADED", "id=exgangwars"));

  CGangPolicy want;
  for (int g = 0; g < GANG_COUNT; ++g)
    want.m_Fightable[static_cast<size_t>(g)] = g != 1;
  want.m_bDefensiveWarsAnywhere = true;
  want.m_nZoneColourMode = 1;
  CHECK(f.m_Game.m_Policy == want);

  f.RunFrames(1);
  f.m_Manager.GameEnd();
  std::string title;
  auto lines = PageLines(f.m_Manager, &title);
  CHECK(title == "Extended Gang Wars");
  CHECK(AnyContains(lines, "Varrio Los Aztecas: wars on"));
  CHECK(AnyContains(lines, "Grove Street Families: your gang"));

  REQUIRE(f.m_Manager.SetEnabled("exgangwars", false));
  CHECK(f.m_Game.m_Policy ==
        CGangPolicy::GameDefault()); // disabling it restores the game's rules
  // the settings file has every CanFightWith but the Families', as
  // ExGangWars.ini
  const std::string ini = ReadFile(f.m_Root / "gtasamf" / "mod-data" /
                                   "exgangwars" / "settings.ini");
  for (int g = 1; g <= GANG_COUNT;
       ++g) // all but Gang2: the Families are never fought
    if (g != 2)
      CHECK_MESSAGE(ini.find("Gang" + std::to_string(g) + ".CanFightWith") !=
                        std::string::npos,
                    ini);
  CHECK_FALSE(f.Has("MOD_FAULT", "exgangwars"));
}

TEST_CASE("ExGangWars (C++): CanFightWith = 0 leaves a gang out; the page "
          "counts zones in a game") {
  CModsFixture f;
  f.Install("exgangwars");
  fs::create_directories(f.m_Root / "gtasamf" / "mod-data" / "exgangwars");
  std::ofstream(f.m_Root / "gtasamf" / "mod-data" / "exgangwars" /
                "settings.ini")
      << "Gang4.CanFightWith=0\nGang8.CanFightWith=0\n";
  CZoneSummary grove, aztecas;
  grove.m_nOwner = 1;
  grove.m_Densities[1] = 30;
  aztecas.m_nOwner = 7;
  aztecas.m_Densities[7] = 20;
  f.m_Game.m_Zones = {grove, aztecas, aztecas, CZoneSummary{}};
  REQUIRE(f.Start());
  CHECK(f.m_Game.m_Policy.m_Fightable[3] == false); // Rifa
  CHECK(f.m_Game.m_Policy.m_Fightable[7] == false); // Aztecas
  CHECK(f.m_Game.m_Policy.m_Fightable[4] == true);  // Da Nang Boys
  CHECK(f.m_Game.m_Policy.m_Fightable[1] == false); // never the Families

  f.RunFrames(2);
  auto lines = PageLines(f.m_Manager);
  CHECK(AnyContains(lines, "Your gang holds 1 of the 3 zones gangs hold."));
  CHECK(AnyContains(lines, "Varrio Los Aztecas: wars off, 2 zones"));
  CHECK(AnyContains(lines, "Ballas: wars on, 0 zones"));
}

TEST_CASE("ExGangWars (C++): without the gangs capability it says so and "
          "changes nothing") {
  CModsFixture f;
  f.Install("exgangwars");
  f.m_Game.m_Unavailable.insert(CAPABILITY_GANGS);
  REQUIRE(f.Start());
  CHECK(f.m_Game.m_Policy == CGangPolicy::GameDefault());
  CHECK(AnyContains(PageLines(f.m_Manager), "the game's rules apply"));
  CHECK_FALSE(f.Has("MOD_FAULT", "exgangwars"));
}

// ---- Collectibles on Radar (Lua, T051)
// --------------------------------------------------------

namespace {

int CountBlips(const CFakeGameBackend &g, uint32_t rgba, bool always) {
  int n = 0;
  for (const auto &[id, b] : g.m_Blips)
    n += b.m_nRgba == rgba && b.m_bAlwaysVisible == always;
  return n;
}

void CollectiblesWorld(CFakeGameBackend &g) {
  g.m_Position = CVec3{0, 0, 0};
  auto &tags = g.m_aCollectibles[static_cast<int>(COLLECTIBLE_TAG)];
  tags = {CCollectible{{10, 0, 0}, false}, CCollectible{{20, 0, 0}, true},
          CCollectible{{5000, 0, 0}, false}};
  auto &oysters = g.m_aCollectibles[static_cast<int>(COLLECTIBLE_OYSTER)];
  oysters = {CCollectible{{900, 0, 0}, false},
             CCollectible{{600, 0, 0}, false}}; // none in range
  auto &jumps = g.m_aCollectibles[static_cast<int>(COLLECTIBLE_UNIQUE_JUMP)];
  for (int i = 0; i < 100; ++i)
    jumps.push_back(CCollectible{{0, static_cast<float>(i), 0}, false});
}

} // namespace

TEST_CASE("Collectibles on Radar (Lua): blips near the player, the nearest of "
          "a kind out of range, at most 64") {
  CModsFixture f;
  f.Install("collectibles-on-radar");
  CollectiblesWorld(f.m_Game);
  REQUIRE(f.Start());
  REQUIRE(f.Has("MOD_LOADED", "id=collectibles-on-radar"));
  f.RunFrames(12); // loading the positions, then a scan (one kind a frame)

  const uint32_t tag = 0x55FF55FF, oyster = 0xFFFF99FF, usj = 0xCC99FFFF;
  CHECK(CountBlips(f.m_Game, tag, false) ==
        1); // the uncollected tag 10 m away, not the collected one
  CHECK(CountBlips(f.m_Game, oyster, true) ==
        1); // none in range: the nearest, always visible
  bool nearestOyster = false;
  for (const auto &[id, b] : f.m_Game.m_Blips)
    nearestOyster |= b.m_nRgba == oyster && b.m_At.m_fX == 600;
  CHECK(nearestOyster);
  CHECK(f.m_Game.m_Blips.size() <= 64);
  CHECK(CountBlips(f.m_Game, usj, false) ==
        64 - 5 - 1); // the room left, nearest first

  // the tag gets sprayed: its blip goes at the next refresh, and the far one
  // becomes the nearest
  f.m_Game.m_aCollectibles[static_cast<int>(COLLECTIBLE_TAG)][0].m_bCollected =
      true;
  f.RunFrames(45); // a refresh (1 s) and its scan
  CHECK(CountBlips(f.m_Game, tag, false) == 0);
  CHECK(CountBlips(f.m_Game, tag, true) == 1);

  // the player walks to the oysters: in range now, so no longer forced to the
  // edge
  f.m_Game.m_Position = CVec3{700, 0, 0};
  f.RunFrames(45);
  CHECK(CountBlips(f.m_Game, oyster, false) == 2);
  CHECK(CountBlips(f.m_Game, oyster, true) == 0);

  std::string title;
  auto lines = PageLines(f.m_Manager, &title);
  CHECK(title == "Collectibles on Radar");
  f.RunFrames(200); // the page refreshes every 5 s
  lines = PageLines(f.m_Manager);
  CHECK(AnyContains(lines, "Tags: 2 of 3 sprayed"));
  CHECK(AnyContains(lines, "Unique stunt jumps: 0 of 100 done"));
  CHECK_FALSE(f.Has("MOD_FAULT", "collectibles-on-radar"));
  CHECK_FALSE(f.Has("MOD_LOG", "lines dropped"));

  f.m_Manager.GameEnd();
  CHECK(f.m_Game.m_Blips.empty());
}

TEST_CASE("Collectibles on Radar (Lua): the original's settings, written on "
          "first start and honoured") {
  CModsFixture f;
  f.Install("collectibles-on-radar");
  const fs::path dir =
      f.m_Root / "gtasamf" / "mod-data" / "collectibles-on-radar";
  fs::create_directories(dir);
  std::ofstream(dir / "settings.ini") << "show_usjs=0\nshow_nearest=0\ncolor_"
                                         "tag=#112233\ncolor_oyster=nonsense\n";
  CollectiblesWorld(f.m_Game);
  REQUIRE(f.Start());
  f.RunFrames(12); // loading the positions, then a scan (one kind a frame)
  CHECK(CountBlips(f.m_Game, 0x112233FF, false) == 1);
  CHECK(CountBlips(f.m_Game, 0xCC99FFFF, false) == 0); // jumps off
  CHECK(CountBlips(f.m_Game, 0xFFFF99FF, true) == 0);  // no nearest
  CHECK(f.Has("MOD_LOG", "color_oyster = nonsense isn't #RRGGBB or #RRGGBBAA"));
  f.m_Manager.Stop();
  const std::string ini = ReadFile(dir / "settings.ini");
  for (const char *pK :
       {"show_tags", "show_snapshots", "show_horseshoes", "show_oysters",
        "show_usjs", "show_nearest", "color_tag", "color_snapshot",
        "color_horseshoe", "color_oyster", "color_usj", "range"})
    CHECK_MESSAGE(ini.find(std::string(pK) + "=") != std::string::npos, pK);
  CHECK(ini.find("color_oyster=#FFFF99") != std::string::npos);
}

// ---- Achievements (JavaScript, T052)
// ----------------------------------------------------------

namespace {

std::vector<std::string> Toasts(CModManager &m) {
  std::vector<std::string> out;
  for (const CNotification &n : m.Notifications())
    out.push_back(n.m_Text);
  return out;
}

// a game has every script global and stat (0 until set); the fake has only what
// a test sets
void EveryGlobalAndStat(CFakeGameBackend &g) {
  for (int i = 0; i < 10000; ++i)
    g.m_Globals[i] = 0;
  for (int i = 0; i < 344; ++i)
    g.m_Stats[i] = 0;
}

void AchievementsWorld(CFakeGameBackend &g) {
  EveryGlobalAndStat(g);
  g.m_Status = CPlayerStatus{100, 0, 500, 0};
  g.m_Globals[448] = 1; // "Big Smoke" done before the game was loaded
}

} // namespace

TEST_CASE("Achievements (JS): done before the game is granted quietly; new "
          "ones notify, show and stay") {
  CModsFixture f;
  f.Install("achievements");
  AchievementsWorld(f.m_Game);
  REQUIRE(f.Start());
  REQUIRE(f.Has("MOD_LOADED", "id=achievements"));
  f.RunFrames(30); // the first round of checks, silent
  CHECK(f.Has(
      "MOD_LOG",
      "unlocked ACH01 Getting Started (already done when the game started)"));
  CHECK(Toasts(f.m_Manager).empty());

  // a stat and a global reach their thresholds while playing
  f.m_Game.m_Stats[21] = 1000;  // maximum weight
  f.m_Game.m_Globals[1487] = 1; // Paramedic
  f.RunFrames(40);
  auto t = Toasts(f.m_Manager);
  CHECK(std::find(t.begin(), t.end(),
                  "Achievement Unlocked: I'll Have Two Number 9s") != t.end());
  CHECK(std::find(t.begin(), t.end(), "Achievement Unlocked: Saviour") !=
        t.end());
  for (const CNotification &n : f.m_Manager.Notifications())
    CHECK(n.m_Texture != 0); // with its icon

  // Pay 'n' Spray: the resprays stat rises while wanted
  f.m_Game.m_Status->m_nWanted = 2;
  f.RunFrames(40);
  f.m_Game.m_Stats[138] = 1;
  f.m_Game.m_Status->m_nWanted = 0;
  f.RunFrames(40);
  CHECK(f.Has("MOD_LOG", "unlocked ACH08"));

  // a respray with no wanted level doesn't count twice or wrongly: nothing else
  // unlocked
  CHECK_FALSE(f.Has("MOD_LOG", "unlocked ACH30"));
  f.m_Game.m_Status->m_nWanted = 6;
  f.RunFrames(40);
  CHECK(f.Has("MOD_LOG", "unlocked ACH30 Public Enemy No. 1"));

  std::string title;
  auto lines = PageLines(f.m_Manager, &title);
  CHECK(title == "Achievements");
  CHECK(AnyContains(lines, "Unlocked: 5 of 28"));
  CHECK(AnyContains(lines, "Saviour: Complete 12 levels of Paramedic."));
  CHECK_FALSE(f.Has("MOD_FAULT", "achievements"));
  f.m_Manager.GameEnd();
  f.m_Manager.Stop();

  // the progress is the mod's saved data: a new session starts with the five
  // unlocked
  CModsFixture g2;
  fs::create_directories(g2.m_Root / "gtasamf" / "mod-data");
  fs::copy(f.m_Root / "gtasamf" / "mod-data" / "achievements",
           g2.m_Root / "gtasamf" / "mod-data" / "achievements",
           fs::copy_options::recursive);
  g2.Install("achievements");
  g2.m_Game.m_Status = CPlayerStatus{100, 0, 0, 0};
  EveryGlobalAndStat(g2.m_Game);
  REQUIRE(g2.Start());
  CHECK(AnyContains(PageLines(g2.m_Manager), "Unlocked: 5 of 28"));
  g2.RunFrames(40);
  CHECK(Toasts(g2.m_Manager).empty());
}

TEST_CASE("Achievements (JS): a clean day, Toreno's shortcut, the Wheel of "
          "Fortune, every turf") {
  CModsFixture f;
  f.Install("achievements");
  f.m_Game.m_Status = CPlayerStatus{100, 0, 0, 0};
  EveryGlobalAndStat(f.m_Game);
  REQUIRE(f.Start());
  f.RunFrames(30); // the first round of checks, silent

  // 24 game hours (24 minutes of play) with no wanted level or kill; a kill
  // restarts the count
  f.RunFrames(2 * 12, 30.0f); // 12 minutes, in 30-second frames
  f.m_Game.m_Stats[121] = 1;
  f.RunFrames(2 * 20, 30.0f); // 20 more: not 24 since the kill
  CHECK_FALSE(f.Has("MOD_LOG", "unlocked ACH29"));
  f.RunFrames(2 * 5, 30.0f);
  CHECK(f.Has("MOD_LOG", "unlocked ACH29 Today Was a Good Day"));

  // Toreno: the counter from 4 straight to 24
  f.m_Game.m_Globals[7321] = 4;
  f.RunFrames(40);
  f.m_Game.m_Globals[7321] = 24;
  f.RunFrames(40);
  CHECK(f.Has("MOD_LOG", "unlocked ACH10"));

  // the Wheel of Fortune: $1,500 won in one spin, with a stake and no refund
  f.m_Game.m_Globals[9438] = 100;
  f.m_Game.m_Stats[37] = 1500;
  f.RunFrames(40);
  CHECK(f.Has("MOD_LOG", "unlocked ACH21 Lucky Spinner"));

  // every turf, every property and a million
  CZoneSummary grove;
  grove.m_nOwner = 1;
  grove.m_Densities[1] = 40;
  f.m_Game.m_Zones = {grove, grove, CZoneSummary{}};
  for (int i = 3; i <= 31; ++i)
    f.m_Game.m_Globals[1621 + i] = 1;
  f.m_Game.m_Status->m_nMoney = 1000000;
  f.RunFrames(30 * 6);
  CHECK(f.Has("MOD_LOG", "unlocked ACH32"));
  CHECK_FALSE(f.Has("MOD_FAULT", "achievements"));
  CHECK_FALSE(f.Has("MOD_LOG", "lines dropped"));
}
