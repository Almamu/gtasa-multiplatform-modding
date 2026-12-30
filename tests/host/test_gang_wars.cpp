// 006 T045: the core's gang-war functions (common/mods/gang_wars) against the
// game's own, with the game's policy: on random worlds, AddKillToProvocation,
// PickZoneToAttack, UpdateTerritoryUnderControlPercentage and
// FillZonesWithGangColours leave exactly what the decompilation's versions
// (copied below, Control/gangwars.cpp and Core/zones.cpp) leave. Then what each
// part of a mod's policy changes.
#include "doctest.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>
#include <map>
#include <random>
#include <vector>

#include "common/mods/gang_wars.h"

using namespace gtasamf::game;
namespace gw = gtasamf::mods::gang_wars;
using gtasamf::mods::CGangPolicy;

namespace {

// --- a world, behind a gtasamf_embed_gang_wars ---
constexpr int ZONES = 24, INFOS = 12;
struct CWorld {
  CZone m_aZones[ZONES];
  CZoneInfo m_aInfos[INFOS];
  gtasamf_u16 m_ZoneCount = ZONES, m_InfoCount = INFOS;
  Bool8 m_CanTrigger = 0, m_OnMission = 0, m_Training = 0;
  float m_fProvocation = 0, m_fDifficulty = 0, m_fTerritory = 0;
  gtasamf_i32 m_NumSpecific = 0, m_aSpecific[6] = {}, m_Gang1 = -1,
              m_Gang2 = -1, m_State = 0, m_State2 = 0, m_Ferocity = 0;
  gtasamf_i32 m_aRatings[3] = {-1, -1, -1}, m_aRatingStrength[3] = {-1, -1, -1};
  CZoneInfo *m_pInfoToFight = nullptr;
  CZone *m_pZoneToFight = nullptr;
  CVector m_PointOfAttack{}, m_CoorsAtStart{}, m_Player{};
  gtasamf_u32 m_TimeStarted = 0, m_TimeMs = 0;
  CAutomobile *m_pDriveByCar = nullptr;
  gtasamf_u8 m_aColourR[10], m_aColourG[10], m_aColourB[10];
  bool m_aCanStart[INFOS];
  std::vector<int> m_Sequence;
  std::map<int, float> m_Stats;
};
CWorld g_world;

gtasamf_bool8 OnMission() { return g_world.m_OnMission; }
void InitSequence(gtasamf_i32 n) {
  // CCarCtrl's is random: a fixed shuffle per world here
  g_world.m_Sequence.resize(static_cast<size_t>(n));
  for (int i = 0; i < n; ++i)
    g_world.m_Sequence[static_cast<size_t>(i)] = (i * 7 + 3) % n;
}
gtasamf_i32 Sequence(gtasamf_i32 e) {
  return g_world.m_Sequence[static_cast<size_t>(e)];
}
float Distance(CZone *pA, CZone *pB) {
  const float ax = (pA->x1 + pA->x2) * 0.5f, ay = (pA->y1 + pA->y2) * 0.5f;
  const float bx = (pB->x1 + pB->x2) * 0.5f, by = (pB->y1 + pB->y2) * 0.5f;
  return std::sqrt((ax - bx) * (ax - bx) + (ay - by) * (ay - by)) / 40.0f;
}
CVector PlayerCoors(gtasamf_i32) { return g_world.m_Player; }
CZoneInfo *ZoneInfoAt(const CVector *, CZone **pZ) {
  *pZ = &g_world.m_aZones[3];
  return &g_world.m_aInfos[g_world.m_aZones[3].ZoneInfoIndex];
}
gtasamf_bool8 CanStart(CZoneInfo *pInfo) {
  return g_world.m_aCanStart[pInfo - g_world.m_aInfos];
}
float GetStat(gtasamf_u16 id) { return g_world.m_Stats[id]; }
void SetStat(gtasamf_u16 id, float v) { g_world.m_Stats[id] = v; }
char g_text[] = "text";
char *TextGet(const char *) { return g_text; }
void AddMessage(char *, gtasamf_u32, gtasamf_u16, gtasamf_bool8) {}
void AddBrief(char *, gtasamf_i32, gtasamf_i32, gtasamf_i32, gtasamf_i32,
              gtasamf_i32, gtasamf_i32, char *) {}
void ClearStreets() {}
void TellGang(gtasamf_i32) {}

gtasamf_embed_gang_wars Table() {
  CWorld &w = g_world;
  gtasamf_embed_gang_wars t;
  std::memset(&t, 0, sizeof t);
  t.struct_size = sizeof t;
  t.NavigationZoneArray = w.m_aZones;
  t.TotalNumberOfNavigationZones = &w.m_ZoneCount;
  t.ZoneInfoArray = w.m_aInfos;
  t.TotalNumberOfZoneInfos = &w.m_InfoCount;
  t.bCanTriggerGangWarWhenOnAMission = &w.m_CanTrigger;
  t.Provocation = &w.m_fProvocation;
  t.NumSpecificZones = &w.m_NumSpecific;
  t.aSpecificZones = w.m_aSpecific;
  t.Gang1 = &w.m_Gang1;
  t.Gang2 = &w.m_Gang2;
  t.pZoneInfoToFightOver = &w.m_pInfoToFight;
  t.pZoneToFightOver = &w.m_pZoneToFight;
  t.PointOfAttack = &w.m_PointOfAttack;
  t.CoorsOfPlayerAtStartOfWar = &w.m_CoorsAtStart;
  t.Difficulty = &w.m_fDifficulty;
  t.TerritoryUnderControlPercentage = &w.m_fTerritory;
  t.State = &w.m_State;
  t.State2 = &w.m_State2;
  t.TimeStarted = &w.m_TimeStarted;
  t.WarFerocity = &w.m_Ferocity;
  t.bTrainingMission = &w.m_Training;
  t.pDriveByCar = &w.m_pDriveByCar;
  t.GangRatings = w.m_aRatings;
  t.GangRatingStrength = w.m_aRatingStrength;
  t.gaGangColoursR = w.m_aColourR;
  t.gaGangColoursG = w.m_aColourG;
  t.gaGangColoursB = w.m_aColourB;
  t.m_snTimeInMilliseconds = &w.m_TimeMs;
  t.IsPlayerOnAMission = &OnMission;
  t.InitSequence = &InitSequence;
  t.FindSequenceElement = &Sequence;
  t.Calc2DDistanceBetween2Zones = &Distance;
  t.FindPlayerCoors = &PlayerCoors;
  t.GetZoneInfo = &ZoneInfoAt;
  t.CanPlayerStartAGangWarHere = &CanStart;
  t.GetStatValue = &GetStat;
  t.SetStatValue = &SetStat;
  t.text_get = &TextGet;
  t.AddMessage = &AddMessage;
  t.AddToPreviousBriefArray = &AddBrief;
  t.ClearTheStreets = &ClearStreets;
  t.TellGangMembersTo = &TellGang;
  return t;
}

void RandomWorld(std::mt19937 &rng) {
  CWorld &w = g_world;
  w = CWorld{};
  auto r = [&](int lo, int hi) {
    return std::uniform_int_distribution<int>(lo, hi)(rng);
  };
  for (CZone &z : w.m_aZones) {
    z = CZone{};
    // around the Families' home (2500, -1666), so the home test both passes and
    // fails
    z.x1 = static_cast<int16_t>(r(1800, 3000));
    z.x2 = static_cast<int16_t>(z.x1 + r(50, 700));
    z.y1 = static_cast<int16_t>(r(-2300, -1300));
    z.y2 = static_cast<int16_t>(z.y1 + r(50, 700));
    z.ZoneInfoIndex = static_cast<uint16_t>(r(0, 3) == 0 ? 0 : r(1, INFOS - 1));
  }
  for (int i = 0; i < INFOS; ++i) {
    CZoneInfo &info = w.m_aInfos[i];
    std::memset(&info, 0, sizeof info);
    for (auto &s : info.aGangStrengths)
      s = static_cast<uint8_t>(r(0, 2) == 0 ? 0 : r(0, 40));
    info.ZonePopulationType = static_cast<uint8_t>(r(0, 31));
    info.bNoCops = static_cast<uint8_t>(r(0, 1));
    w.m_aCanStart[i] = r(0, 3) != 0;
  }
  for (int g = 0; g < 10; ++g) {
    w.m_aColourR[g] = static_cast<uint8_t>(r(0, 255));
    w.m_aColourG[g] = static_cast<uint8_t>(r(0, 255));
    w.m_aColourB[g] = static_cast<uint8_t>(r(0, 255));
  }
  w.m_Player = CVector{static_cast<float>(r(1800, 3500)),
                       static_cast<float>(r(-2300, -1000)), 10.0f};
  w.m_CanTrigger = static_cast<Bool8>(r(0, 1));
  w.m_OnMission = static_cast<Bool8>(r(0, 1));
  w.m_NumSpecific = r(0, 2) == 0 ? r(1, 6) : 0;
  for (auto &s : w.m_aSpecific)
    s = r(0, ZONES - 1);
  w.m_Stats[237] = static_cast<float>(r(0, 20));
}

// --- the game's own, from the decompilation (PEDTYPE_GANG1 7, PEDTYPE_GANG3 9;
// Ballas 0, Families 1, Vagos 2), over the same world ---
void GameAddKillToProvocation(gtasamf_i32 pedType) {
  CWorld &w = g_world;
  if (w.m_CanTrigger || !OnMission()) {
    if (pedType == 7 || pedType == 9) {
      if (w.m_NumSpecific) {
        for (gtasamf_i32 c = 0; c < w.m_NumSpecific; c++)
          if (w.m_aInfos[w.m_aZones[w.m_aSpecific[c]].ZoneInfoIndex]
                  .aGangStrengths[pedType - 7] > 0) {
            w.m_fProvocation += 1.0f;
            return;
          }
      } else {
        w.m_fProvocation += 1.0f;
      }
    }
  }
}

bool GamePickZoneToAttack() {
  CWorld &w = g_world;
  InitSequence(w.m_ZoneCount);
  for (int zone = 0; zone < w.m_ZoneCount; zone++) {
    int zoneToTry = Sequence(zone);
    if (!w.m_aZones[zoneToTry].ZoneInfoIndex)
      continue;
    unsigned infoZoneToTry = w.m_aZones[zoneToTry].ZoneInfoIndex;
    int totalEnemyStrength = w.m_aInfos[infoZoneToTry].aGangStrengths[0] +
                             w.m_aInfos[infoZoneToTry].aGangStrengths[2];
    if (totalEnemyStrength < 20)
      continue;
    for (int playerZone = 0; playerZone < w.m_ZoneCount; playerZone++) {
      if (!w.m_aZones[playerZone].ZoneInfoIndex)
        continue;
      if (w.m_aZones[playerZone].x1 > 2500.0f ||
          w.m_aZones[playerZone].x2 < 2500.0f ||
          w.m_aZones[playerZone].y1 > -1666.0f ||
          w.m_aZones[playerZone].y2 < -1666.0f) {
        unsigned playerInfoZoneToTry = w.m_aZones[playerZone].ZoneInfoIndex;
        if (w.m_aInfos[playerInfoZoneToTry].aGangStrengths[1] > 15) {
          if (Distance(&w.m_aZones[zoneToTry], &w.m_aZones[playerZone]) <
              10.0f) {
            if (w.m_aInfos[infoZoneToTry].aGangStrengths[0] >
                w.m_aInfos[infoZoneToTry].aGangStrengths[2])
              w.m_Gang1 = 0;
            else
              w.m_Gang1 = 2;
            w.m_pInfoToFight = &w.m_aInfos[playerInfoZoneToTry];
            w.m_pZoneToFight = &w.m_aZones[playerZone];
            w.m_PointOfAttack = CVector{
                (w.m_pZoneToFight->x1 + w.m_pZoneToFight->x2) * 0.5f,
                (w.m_pZoneToFight->y1 + w.m_pZoneToFight->y2) * 0.5f, 10.0f};
            const float dx = w.m_PointOfAttack.x - w.m_Player.x,
                        dy = w.m_PointOfAttack.y - w.m_Player.y;
            if (std::sqrt(dx * dx + dy * dy) > 60.0f)
              return true;
          }
        }
      }
    }
  }
  return false;
}

void GameUpdateTerritoryUnderControlPercentage() {
  CWorld &w = g_world;
  int playerControlledZones = 0, enemy1ControlledZones = 0,
      enemy2ControlledZones = 0;
  for (int zone = 0; zone < w.m_ZoneCount; zone++) {
    if (!w.m_aZones[zone].ZoneInfoIndex)
      continue;
    const CZoneInfo &info = w.m_aInfos[w.m_aZones[zone].ZoneInfoIndex];
    int totalEnemyStrength = info.aGangStrengths[0] + info.aGangStrengths[2];
    int playerStrength = info.aGangStrengths[1];
    if (totalEnemyStrength || playerStrength) {
      if (totalEnemyStrength > playerStrength) {
        if (info.aGangStrengths[0] > info.aGangStrengths[2])
          enemy1ControlledZones++;
        else
          enemy2ControlledZones++;
      } else {
        playerControlledZones++;
      }
    }
  }
  SetStat(236, static_cast<float>(playerControlledZones));
  SetStat(237,
          std::max(static_cast<float>(playerControlledZones), GetStat(237)));
  if (enemy1ControlledZones + enemy2ControlledZones + playerControlledZones ==
      0) {
    w.m_fTerritory = 0.0f;
    return;
  }
  w.m_fTerritory =
      static_cast<float>(playerControlledZones) /
      static_cast<float>(enemy1ControlledZones + enemy2ControlledZones +
                         playerControlledZones);
  w.m_aRatings[0] = 1;
  w.m_aRatingStrength[0] = playerControlledZones;
  w.m_aRatings[1] = 0;
  w.m_aRatingStrength[1] = enemy1ControlledZones;
  w.m_aRatings[2] = 2;
  w.m_aRatingStrength[2] = enemy2ControlledZones;
  bool bChangeMade = true;
  while (bChangeMade) {
    bChangeMade = false;
    for (int c = 0; c < 2; c++)
      if (w.m_aRatingStrength[c] < w.m_aRatingStrength[c + 1]) {
        std::swap(w.m_aRatings[c], w.m_aRatings[c + 1]);
        std::swap(w.m_aRatingStrength[c], w.m_aRatingStrength[c + 1]);
        bChangeMade = true;
      }
  }
}

void GameFillZonesWithGangColours(bool bSwitchOff) {
  CWorld &w = g_world;
  for (int i = 0; i < w.m_InfoCount; i++) {
    int resultR = 0, resultG = 0, resultB = 0, totalGangStrength = 0;
    for (int gang = 0; gang < 10; gang++)
      if (gang == 0 || gang == 1 || gang == 2) {
        int strengthOfThisGang = w.m_aInfos[i].aGangStrengths[gang];
        totalGangStrength += strengthOfThisGang;
        resultR += strengthOfThisGang * w.m_aColourR[gang];
        resultG += strengthOfThisGang * w.m_aColourG[gang];
        resultB += strengthOfThisGang * w.m_aColourB[gang];
      }
    if (totalGangStrength != 0 && !bSwitchOff && CanStart(&w.m_aInfos[i]))
      w.m_aInfos[i].RadarMode = 1;
    else
      w.m_aInfos[i].RadarMode = 0;
    w.m_aInfos[i].RadarAlpha =
        static_cast<uint8_t>(std::min(120, totalGangStrength * 3));
    if (totalGangStrength)
      w.m_aInfos[i].RadarAlpha =
          std::max<uint8_t>(w.m_aInfos[i].RadarAlpha, 55);
    totalGangStrength = std::max(totalGangStrength, 1);
    w.m_aInfos[i].RadarRed = static_cast<uint8_t>(resultR / totalGangStrength);
    w.m_aInfos[i].RadarGreen =
        static_cast<uint8_t>(resultG / totalGangStrength);
    w.m_aInfos[i].RadarBlue = static_cast<uint8_t>(resultB / totalGangStrength);
  }
}

// what the five leave behind, comparable (pointers as indices)
struct COutcome {
  float m_fProvocation, m_fTerritory, m_aPoint[3];
  gtasamf_i32 m_Gang1, m_aRatings[3], m_aStrength[3];
  long m_nInfoToFight, m_nZoneToFight;
  std::map<int, float> m_Stats;
  std::vector<uint8_t> m_Infos;
  bool m_bPicked;
  bool operator==(const COutcome &o) const {
    return m_fProvocation == o.m_fProvocation &&
           m_fTerritory == o.m_fTerritory &&
           std::equal(std::begin(m_aPoint), std::end(m_aPoint),
                      std::begin(o.m_aPoint)) &&
           m_Gang1 == o.m_Gang1 &&
           std::memcmp(m_aRatings, o.m_aRatings, sizeof m_aRatings) == 0 &&
           std::memcmp(m_aStrength, o.m_aStrength, sizeof m_aStrength) == 0 &&
           m_nInfoToFight == o.m_nInfoToFight &&
           m_nZoneToFight == o.m_nZoneToFight && m_Stats == o.m_Stats &&
           m_Infos == o.m_Infos && m_bPicked == o.m_bPicked;
  }
};
COutcome Outcome(bool picked) {
  const CWorld &w = g_world;
  COutcome o{};
  o.m_fProvocation = w.m_fProvocation;
  o.m_fTerritory = w.m_fTerritory;
  o.m_aPoint[0] = w.m_PointOfAttack.x;
  o.m_aPoint[1] = w.m_PointOfAttack.y;
  o.m_aPoint[2] = w.m_PointOfAttack.z;
  o.m_Gang1 = w.m_Gang1;
  std::memcpy(o.m_aRatings, w.m_aRatings, sizeof o.m_aRatings);
  std::memcpy(o.m_aStrength, w.m_aRatingStrength, sizeof o.m_aStrength);
  o.m_nInfoToFight =
      w.m_pInfoToFight ? static_cast<long>(w.m_pInfoToFight - w.m_aInfos) : -1;
  o.m_nZoneToFight =
      w.m_pZoneToFight ? static_cast<long>(w.m_pZoneToFight - w.m_aZones) : -1;
  o.m_Stats = w.m_Stats;
  const auto *pBytes = reinterpret_cast<const uint8_t *>(w.m_aInfos);
  o.m_Infos.assign(pBytes, pBytes + sizeof w.m_aInfos);
  o.m_bPicked = picked;
  return o;
}

struct CAccess {
  gtasamf_embed_gang_wars m_T = Table();
  CAccess() { gw::SetAccess(&m_T); }
  ~CAccess() {
    gw::SetAccess(nullptr);
    gw::SetPolicyOverride(nullptr);
  }
};

} // namespace

TEST_CASE("gang wars: with the game's policy, the five do what the game's do") {
  CAccess a;
  const CGangPolicy game = CGangPolicy::GameDefault();
  gw::SetPolicyOverride(&game);
  for (unsigned seed = 1; seed <= 300; ++seed) {
    CAPTURE(seed);
    std::mt19937 rng(seed);
    RandomWorld(rng);
    const CWorld start = g_world;
    const int pedType =
        static_cast<int>(seed % 12) + 5; // around PEDTYPE_GANG1..10
    const bool switchOff = seed % 5 == 0;

    GameAddKillToProvocation(pedType);
    const bool gamePicked = GamePickZoneToAttack();
    GameUpdateTerritoryUnderControlPercentage();
    GameFillZonesWithGangColours(switchOff);
    const COutcome expected = Outcome(gamePicked);

    g_world = start;
    gw::AddKillToProvocation(pedType);
    const bool picked = gw::PickZoneToAttack();
    gw::UpdateTerritoryUnderControlPercentage();
    gw::FillZonesWithGangColours(switchOff);
    CHECK(Outcome(picked) == expected);
  }
}

TEST_CASE(
    "gang wars: active only with a policy that differs and the game's table") {
  const CGangPolicy game = CGangPolicy::GameDefault();
  CGangPolicy other = game;
  other.m_nZoneColourMode = 1;
  gw::SetPolicyOverride(&other);
  CHECK_FALSE(gw::Active()); // no table
  {
    CAccess a;
    gw::SetPolicyOverride(&game);
    CHECK_FALSE(gw::Active());
    gw::SetPolicyOverride(&other);
    CHECK(gw::Active());
  }
}

TEST_CASE("gang wars: what a mod's policy changes") {
  CAccess a;
  std::mt19937 rng(7);
  RandomWorld(rng);
  CWorld &w = g_world;
  w.m_CanTrigger = 1;
  w.m_NumSpecific = 0;
  CGangPolicy p = CGangPolicy::GameDefault();

  SUBCASE("a fightable gang's kills provoke; the Families' never") {
    p.m_Fightable[7] = true; // the Aztecas
    p.m_Fightable[1] = true; // Grove: ignored
    gw::SetPolicyOverride(&p);
    gw::AddKillToProvocation(7 + 7);
    CHECK(w.m_fProvocation == 1.0f);
    gw::AddKillToProvocation(7 + 1);
    CHECK(w.m_fProvocation == 1.0f);
    gw::AddKillToProvocation(7 + 3); // the Rifa, not fightable
    CHECK(w.m_fProvocation == 1.0f);
  }
  SUBCASE("the Ballas not fightable: their kills don't provoke") {
    p.m_Fightable[0] = false;
    gw::SetPolicyOverride(&p);
    gw::AddKillToProvocation(7);
    CHECK(w.m_fProvocation == 0.0f);
  }
  SUBCASE("zone colour mode 1 blends every gang") {
    for (CZoneInfo &info : w.m_aInfos)
      std::memset(info.aGangStrengths, 0, sizeof info.aGangStrengths);
    w.m_aInfos[0].aGangStrengths[7] = 10; // only the Aztecas
    w.m_aCanStart[0] = true;
    gw::SetPolicyOverride(&p);
    gw::FillZonesWithGangColours(false);
    CHECK(w.m_aInfos[0].RadarAlpha ==
          0); // the game's: the Aztecas don't colour the map
    CHECK(int(w.m_aInfos[0].RadarMode) == 0);
    p.m_nZoneColourMode = 1;
    gw::FillZonesWithGangColours(false);
    CHECK(w.m_aInfos[0].RadarRed == w.m_aColourR[7]);
    CHECK(w.m_aInfos[0].RadarGreen == w.m_aColourG[7]);
    CHECK(w.m_aInfos[0].RadarBlue == w.m_aColourB[7]);
    CHECK(w.m_aInfos[0].RadarAlpha == 55); // 10 * 3, at least 55
    CHECK(int(w.m_aInfos[0].RadarMode) == 1);
  }
  SUBCASE("a fightable gang's zones count as theirs, the strongest of them "
          "winning") {
    for (CZone &z : w.m_aZones)
      z.ZoneInfoIndex = 1;
    std::memset(w.m_aInfos[1].aGangStrengths, 0,
                sizeof w.m_aInfos[1].aGangStrengths);
    w.m_aInfos[1].aGangStrengths[1] = 10; // the Families
    w.m_aInfos[1].aGangStrengths[7] = 15; // the Aztecas, stronger
    gw::SetPolicyOverride(&p);
    gw::UpdateTerritoryUnderControlPercentage();
    CHECK(w.m_fTerritory == 1.0f); // the game's: the Aztecas don't hold zones
    p.m_Fightable[7] = true;
    gw::UpdateTerritoryUnderControlPercentage();
    CHECK(w.m_fTerritory == 0.0f);
    CHECK(w.m_aRatings[0] == 7);
    CHECK(w.m_aRatingStrength[0] == ZONES);
    CHECK(w.m_Stats[236] == 0.0f);
  }
  SUBCASE("defensive wars anywhere: the zone at the Families' home can be "
          "attacked") {
    for (CZone &z : w.m_aZones) {
      // every zone around the home point, the Families weak
      z.x1 = 2400;
      z.x2 = 2600;
      z.y1 = -1700;
      z.y2 = -1600;
      z.ZoneInfoIndex = 1;
    }
    std::memset(w.m_aInfos[1].aGangStrengths, 0,
                sizeof w.m_aInfos[1].aGangStrengths);
    w.m_aInfos[1].aGangStrengths[0] = 30;
    w.m_Player = CVector{0, 0, 0};
    gw::SetPolicyOverride(&p);
    CHECK_FALSE(gw::PickZoneToAttack());
    p.m_bDefensiveWarsAnywhere = true;
    CHECK(gw::PickZoneToAttack());
    CHECK(w.m_Gang1 == 0);
  }
}
