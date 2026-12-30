#include "common/mods/gang_wars.h"

#include <algorithm>
#include <cmath>

#include "common/mods/mod_manager.h"
#include "common/mods/mods_session.h"

namespace gtasamf::mods::gang_wars {

using namespace gtasamf::game;

namespace {

const gtasamf_embed_gang_wars *g_access = nullptr;
const CGangPolicy *g_policy_override = nullptr;

// The decompilation's constants (Control/gangwars.h, Peds/PedType.h,
// Core/zones.h, Core/Stats.h).
constexpr int GANGWAR_BALLAS = 0, GANGWAR_FAMILIES = 1, GANGWAR_VAGOS = 2;
constexpr int32_t PEDTYPE_GANG1 = 7, PEDTYPE_GANG10 = 16;
constexpr int32_t GANGWAR_ATTACK_MIN_ENEMY_STRENGTH = 20,
                  GANGWAR_ATTACK_MIN_PLAYER_STRENGTH = 15;
constexpr float GANGWAR_HOME_X = 2500.0f, GANGWAR_HOME_Y = -1666.0f;
constexpr float GANGWAR_ATTACK_ZONE_RANGE = 10.0f,
                GANGWAR_ATTACK_POINT_Z = 10.0f;
constexpr float GANGWAR_ATTACK_MIN_PLAYER_DIST = 60.0f;
constexpr uint32_t GANGWAR_MESSAGE_TIME = 4500;
constexpr int32_t GANGWAR_STRENGTH_PER_FEROCITY = 15,
                  GANGWAR_MAX_STRENGTH_FEROCITY = 2;
constexpr int32_t GANGWAR_SOLE_GANG_STRENGTH_DIVISOR = 3;
constexpr int32_t GW_CLEARINGSTREETS = 1, GW2_INACTIVE = 0;
constexpr int32_t GANGWAR_TELL_ATTACK_PLAYER = 0;
constexpr uint16_t NUMBER_TERRITORIES_HELD = 236,
                   HIGHEST_NUMBER_TERRITORIES_HELD = 237;
constexpr uint8_t RADARMODE_OFF = 0, RADARMODE_ON = 1, RADARMODE_FLASHING = 2;

bool Fightable(int gang) {
  return gang != GANGWAR_FAMILIES && gang >= 0 && gang < GANG_COUNT &&
         Policy().m_Fightable[gang];
}

// the gangs the player can fight, together (the game's: the Ballas and the
// Vagos)
int32_t EnemyStrength(const CZoneInfo &info) {
  int32_t strength = 0;
  for (int gang = 0; gang < GANG_COUNT; ++gang)
    if (Fightable(gang))
      strength += info.aGangStrengths[gang];
  return strength;
}

// the strongest of them, a later gang winning a tie (the game's: the Ballas
// only when stronger than the Vagos); the Ballas when none is fightable
int StrongestEnemy(const CZoneInfo &info) {
  int best = -1, bestStrength = -1;
  for (int gang = 0; gang < GANG_COUNT; ++gang)
    if (Fightable(gang) && info.aGangStrengths[gang] >= bestStrength) {
      best = gang;
      bestStrength = info.aGangStrengths[gang];
    }
  return best < 0 ? GANGWAR_BALLAS : best;
}

CZoneInfo &InfoOf(const CZone &zone) {
  return g_access->ZoneInfoArray[zone.ZoneInfoIndex];
}

} // namespace

void SetAccess(const gtasamf_embed_gang_wars *pAccess) { g_access = pAccess; }
const gtasamf_embed_gang_wars *Access() { return g_access; }

void SetPolicyOverride(const CGangPolicy *pPolicy) {
  g_policy_override = pPolicy;
}

const CGangPolicy &Policy() {
  if (g_policy_override)
    return *g_policy_override;
  static const CGangPolicy kDefault = CGangPolicy::GameDefault();
  CModManager *pM = session::Manager();
  return pM ? pM->Policy() : kDefault;
}

bool Active() { return g_access && Policy() != CGangPolicy::GameDefault(); }

// CGangWars::AddKillToProvocation: killing a fightable gang's members provokes
// a war (the game: the Ballas' and the Vagos' only).
void AddKillToProvocation(int32_t pedType) {
  const gtasamf_embed_gang_wars &g = *g_access;
  if (!(*g.bCanTriggerGangWarWhenOnAMission || !g.IsPlayerOnAMission()))
    return;
  if (pedType < PEDTYPE_GANG1 || pedType > PEDTYPE_GANG10 ||
      !Fightable(pedType - PEDTYPE_GANG1))
    return;
  if (*g.NumSpecificZones) {
    for (int32_t c = 0; c < *g.NumSpecificZones; ++c)
      if (InfoOf(g.NavigationZoneArray[g.aSpecificZones[c]])
              .aGangStrengths[pedType - PEDTYPE_GANG1] > 0) {
        *g.Provocation += 1.0f;
        return;
      }
  } else {
    *g.Provocation += 1.0f;
  }
}

// CGangWars::PickZoneToAttack: a zone of the fightable gangs next to the
// Families' turf away from home (with "defensive wars anywhere", next to any
// zone).
bool PickZoneToAttack() {
  const gtasamf_embed_gang_wars &g = *g_access;
  const bool anywhere = Policy().m_bDefensiveWarsAnywhere;
  const int32_t count = *g.TotalNumberOfNavigationZones;
  g.InitSequence(count);
  for (int32_t zoneIndex = 0; zoneIndex < count; ++zoneIndex) {
    CZone &zoneToTry = g.NavigationZoneArray[g.FindSequenceElement(zoneIndex)];
    if (!zoneToTry.ZoneInfoIndex)
      continue;
    if (EnemyStrength(InfoOf(zoneToTry)) < GANGWAR_ATTACK_MIN_ENEMY_STRENGTH)
      continue;
    for (int32_t playerZone = 0; playerZone < count; ++playerZone) {
      CZone &player = g.NavigationZoneArray[playerZone];
      if (!player.ZoneInfoIndex)
        continue;
      // the game compares the Int16 coordinates as floats
      const bool awayFromHome =
          player.x1 > GANGWAR_HOME_X || player.x2 < GANGWAR_HOME_X ||
          player.y1 > GANGWAR_HOME_Y || player.y2 < GANGWAR_HOME_Y;
      if (!anywhere && !awayFromHome)
        continue;
      if (!anywhere && InfoOf(player).aGangStrengths[GANGWAR_FAMILIES] <=
                           GANGWAR_ATTACK_MIN_PLAYER_STRENGTH)
        continue;
      if (g.Calc2DDistanceBetween2Zones(&zoneToTry, &player) >=
          GANGWAR_ATTACK_ZONE_RANGE)
        continue;
      *g.Gang1 = StrongestEnemy(InfoOf(zoneToTry));
      *g.pZoneInfoToFightOver = &InfoOf(player);
      *g.pZoneToFightOver = &player;
      *g.PointOfAttack =
          CVector{(player.x1 + player.x2) * 0.5f,
                  (player.y1 + player.y2) * 0.5f, GANGWAR_ATTACK_POINT_Z};
      const CVector coors = g.FindPlayerCoors(-1);
      const float dx = g.PointOfAttack->x - coors.x,
                  dy = g.PointOfAttack->y - coors.y;
      if (std::sqrt(dx * dx + dy * dy) > GANGWAR_ATTACK_MIN_PLAYER_DIST)
        return true;
    }
  }
  return false;
}

// CGangWars::StartOffensiveGangWar: the player starts a war in the zone he's
// in, against its strongest gang when that one is fightable (the game: the
// Ballas or the Vagos).
void StartOffensiveGangWar() {
  const gtasamf_embed_gang_wars &g = *g_access;
  *g.CoorsOfPlayerAtStartOfWar = g.FindPlayerCoors(-1);
  *g.pZoneInfoToFightOver =
      g.GetZoneInfo(g.CoorsOfPlayerAtStartOfWar, g.pZoneToFightOver);
  *g.Difficulty = *g.TerritoryUnderControlPercentage;
  CZoneInfo *pInfo = *g.pZoneInfoToFightOver;
  if (!g.CanPlayerStartAGangWarHere(pInfo)) {
    *g.Provocation = 0.0f;
    return;
  }
  int32_t totalEnemyGangStrength = 0, highestGangStrength = 0,
          secondHighestGangStrength = 0;
  for (int gang = 0; gang < GANG_COUNT; ++gang) {
    if (gang == GANGWAR_FAMILIES)
      continue;
    totalEnemyGangStrength += pInfo->aGangStrengths[gang];
    if (pInfo->aGangStrengths[gang] > highestGangStrength) {
      *g.Gang2 = *g.Gang1;
      secondHighestGangStrength = highestGangStrength;
      *g.Gang1 = gang;
      highestGangStrength = pInfo->aGangStrengths[gang];
    } else if (pInfo->aGangStrengths[gang] > secondHighestGangStrength) {
      secondHighestGangStrength = pInfo->aGangStrengths[gang];
      *g.Gang2 = gang;
    }
  }
  *g.Provocation = 0.0f;
  if (!(totalEnemyGangStrength > 0 && Fightable(*g.Gang1) &&
        *g.State2 == GW2_INACTIVE))
    return;
  char *pText = g.text_get("GW_PROV");
  g.AddMessage(pText, GANGWAR_MESSAGE_TIME, 1, 1);
  g.AddToPreviousBriefArray(pText, -1, -1, -1, -1, -1, -1, nullptr);
  *g.TimeStarted = *g.m_snTimeInMilliseconds;
  *g.State = GW_CLEARINGSTREETS;
  g.ClearTheStreets();
  *g.WarFerocity =
      std::min(GANGWAR_MAX_STRENGTH_FEROCITY,
               totalEnemyGangStrength / GANGWAR_STRENGTH_PER_FEROCITY);
  // (here the game tests CStats CITIES_PASSED < 0, which is never true: left
  // out)
  if (*g.bTrainingMission)
    *g.WarFerocity = 0;
  if (highestGangStrength >
      secondHighestGangStrength / GANGWAR_SOLE_GANG_STRENGTH_DIVISOR)
    *g.Gang2 = *g.Gang1;
  g.TellGangMembersTo(GANGWAR_TELL_ATTACK_PLAYER);
  pInfo->RadarMode = RADARMODE_FLASHING;
  pInfo->RadarRed = 255;
  pInfo->RadarGreen = 0;
  pInfo->RadarBlue = 0;
  pInfo->RadarAlpha = 160;
  *g.pDriveByCar = nullptr;
}

// CGangWars::UpdateTerritoryUnderControlPercentage: the zones of the Families
// and of each fightable gang (the game: the Ballas and the Vagos), the share
// the player holds and the three strongest.
void UpdateTerritoryUnderControlPercentage() {
  const gtasamf_embed_gang_wars &g = *g_access;
  int32_t controlledZones[GANG_COUNT] = {};
  int32_t totalZones = 0;
  for (int32_t zoneIndex = 0; zoneIndex < *g.TotalNumberOfNavigationZones;
       ++zoneIndex) {
    const CZone &zone = g.NavigationZoneArray[zoneIndex];
    if (!zone.ZoneInfoIndex)
      continue;
    const CZoneInfo &info = InfoOf(zone);
    const int32_t totalEnemyStrength = EnemyStrength(info);
    const int32_t playerStrength = info.aGangStrengths[GANGWAR_FAMILIES];
    if (!totalEnemyStrength && !playerStrength)
      continue;
    ++totalZones;
    if (totalEnemyStrength > playerStrength)
      ++controlledZones[StrongestEnemy(info)];
    else
      ++controlledZones[GANGWAR_FAMILIES];
  }
  const int32_t playerControlledZones = controlledZones[GANGWAR_FAMILIES];
  g.SetStatValue(NUMBER_TERRITORIES_HELD,
                 static_cast<float>(playerControlledZones));
  g.SetStatValue(HIGHEST_NUMBER_TERRITORIES_HELD,
                 std::max(static_cast<float>(playerControlledZones),
                          g.GetStatValue(HIGHEST_NUMBER_TERRITORIES_HELD)));
  if (totalZones == 0) {
    *g.TerritoryUnderControlPercentage = 0.0f;
    return;
  }
  *g.TerritoryUnderControlPercentage =
      static_cast<float>(playerControlledZones) /
      static_cast<float>(totalZones);

  // the Families, then the fightable gangs in order (the game: Families,
  // Ballas, Vagos), sorted the way the game sorts its three
  int32_t ratings[GANG_COUNT], strength[GANG_COUNT], numRatings = 0;
  ratings[numRatings] = GANGWAR_FAMILIES;
  strength[numRatings++] = playerControlledZones;
  for (int gang = 0; gang < GANG_COUNT; ++gang)
    if (Fightable(gang)) {
      ratings[numRatings] = gang;
      strength[numRatings++] = controlledZones[gang];
    }
  bool bChangeMade = true;
  while (bChangeMade) {
    bChangeMade = false;
    for (int32_t c = 0; c + 1 < numRatings; ++c)
      if (strength[c] < strength[c + 1]) {
        std::swap(ratings[c], ratings[c + 1]);
        std::swap(strength[c], strength[c + 1]);
        bChangeMade = true;
      }
  }
  for (int c = 0; c < 3; ++c) {
    g.GangRatings[c] = c < numRatings ? ratings[c] : GANGWAR_VAGOS;
    g.GangRatingStrength[c] = c < numRatings ? strength[c] : 0;
  }
}

// CTheZones::FillZonesWithGangColours: each zone's radar colour, blended from
// its gangs' strengths: the first three gangs (the game's), or every gang (zone
// colour mode 1, as ExGangWars).
void FillZonesWithGangColours(bool bSwitchOff) {
  const gtasamf_embed_gang_wars &g = *g_access;
  const bool allGangs = Policy().m_nZoneColourMode == 1;
  for (int32_t i = 0; i < *g.TotalNumberOfZoneInfos; ++i) {
    CZoneInfo &info = g.ZoneInfoArray[i];
    int32_t resultR = 0, resultG = 0, resultB = 0, totalGangStrength = 0;
    for (int gang = 0; gang < GANG_COUNT; ++gang) {
      if (!allGangs && gang > 2)
        continue; // the game's: the Ballas, the Families and the Vagos
      totalGangStrength += info.aGangStrengths[gang];
      resultR += info.aGangStrengths[gang] * g.gaGangColoursR[gang];
      resultG += info.aGangStrengths[gang] * g.gaGangColoursG[gang];
      resultB += info.aGangStrengths[gang] * g.gaGangColoursB[gang];
    }
    info.RadarMode = totalGangStrength != 0 && !bSwitchOff &&
                             g.CanPlayerStartAGangWarHere(&info)
                         ? RADARMODE_ON
                         : RADARMODE_OFF;
    int32_t alpha = std::min(120, totalGangStrength * 3);
    if (totalGangStrength)
      alpha = std::max(alpha, 55);
    info.RadarAlpha = static_cast<uint8_t>(alpha);
    totalGangStrength = std::max(totalGangStrength, 1);
    info.RadarRed = static_cast<uint8_t>(resultR / totalGangStrength);
    info.RadarGreen = static_cast<uint8_t>(resultG / totalGangStrength);
    info.RadarBlue = static_cast<uint8_t>(resultB / totalGangStrength);
  }
}

} // namespace gtasamf::mods::gang_wars
