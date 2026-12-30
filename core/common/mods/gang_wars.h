// The gang-war policy's five game functions (spec 006, research R9;
// constitution VIII): while a mod's policy differs from the game's rules, these
// run instead of the game's CGangWars:: AddKillToProvocation, PickZoneToAttack,
// StartOffensiveGangWar, UpdateTerritoryUnderControlPercentage and
// CTheZones::FillZonesWithGangColours. Reimplemented from the decompilation
// with the policy applied; with the default policy they do what the game does.
// One version for every build: they reach the game only through a
// gtasamf_embed_gang_wars table, filled from the symbols file on retail
// (replace hooks at the five symbols) and passed by the host on sa_modern (the
// five functions start with gtasamf_embed_<function>). Main thread only.
#pragma once

#include "common/mods/game_backend.h"
#include "gtasamf/embed.h"

#include <cstddef>

// The game's CZone and CZoneInfo, PC's layouts (the decompilation's
// Core/zones.h), which embed.h only points to. Both builds keep them: retail is
// PC, and sa_modern keeps PC's layouts (its saves). Their fields keep the
// decompilation's names, so they read as the game's.
// NOLINTBEGIN(readability-identifier-naming)
struct gtasamf_czone {
  uint64_t InfoLabel; // the zone's name, 8 characters
  uint64_t TextLabel;
  int16_t x1, y1, z1, x2, y2, z2;
  uint16_t ZoneInfoIndex;
  uint8_t ZoneType;
  uint8_t Level;
};
static_assert(sizeof(gtasamf_czone) == 0x20 &&
              offsetof(gtasamf_czone, x1) == 0x10 &&
              offsetof(gtasamf_czone, ZoneInfoIndex) == 0x1c);

struct gtasamf_czone_info {
  uint8_t aGangStrengths[10]; // NUM_GANGS
  uint8_t DealerStrength;
  uint8_t RadarRed;
  uint8_t RadarGreen;
  uint8_t RadarBlue;
  uint8_t RadarAlpha;
  uint8_t ZonePopulationType : 5;
  uint8_t RadarMode : 2; // RADARMODE_OFF, _ON, _FLASHING
  uint8_t bNoCops : 1;
  uint8_t ZonePopulationRace : 4;
};
static_assert(sizeof(gtasamf_czone_info) == 0x11 &&
              offsetof(gtasamf_czone_info, RadarRed) == 11);
// NOLINTEND(readability-identifier-naming)

namespace gtasamf::mods::gang_wars {

// The game's data and functions; nullptr: not available on this build.
void SetAccess(const gtasamf_embed_gang_wars *pAccess);
const gtasamf_embed_gang_wars *Access();

// Whether the five run instead of the game's: a policy that differs from the
// game's rules, set by a running mod (ModManager::policy()), and the access
// table.
bool Active();
const CGangPolicy &Policy();
// Tests: the policy to use instead of the running mods' (nullptr: theirs
// again).
void SetPolicyOverride(const CGangPolicy *pPolicy);

void AddKillToProvocation(int32_t pedType);
bool PickZoneToAttack();
void StartOffensiveGangWar();
void UpdateTerritoryUnderControlPercentage();
void FillZonesWithGangColours(bool switchOff);

} // namespace gtasamf::mods::gang_wars
