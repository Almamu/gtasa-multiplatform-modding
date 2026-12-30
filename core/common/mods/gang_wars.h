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
// PC, and sa_modern keeps PC's layouts (its saves).
struct gtasamf_czone {
  std::uint64_t InfoLabel; // the zone's name, 8 characters
  std::uint64_t TextLabel;
  std::int16_t x1, y1, z1, x2, y2, z2;
  std::uint16_t ZoneInfoIndex;
  std::uint8_t ZoneType;
  std::uint8_t Level;
};
static_assert(sizeof(gtasamf_czone) == 0x20 &&
              offsetof(gtasamf_czone, x1) == 0x10 &&
              offsetof(gtasamf_czone, ZoneInfoIndex) == 0x1c);

struct gtasamf_czone_info {
  std::uint8_t aGangStrengths[10]; // NUM_GANGS
  std::uint8_t DealerStrength;
  std::uint8_t RadarRed;
  std::uint8_t RadarGreen;
  std::uint8_t RadarBlue;
  std::uint8_t RadarAlpha;
  std::uint8_t ZonePopulationType : 5;
  std::uint8_t RadarMode : 2; // RADARMODE_OFF, _ON, _FLASHING
  std::uint8_t bNoCops : 1;
  std::uint8_t ZonePopulationRace : 4;
};
static_assert(sizeof(gtasamf_czone_info) == 0x11 &&
              offsetof(gtasamf_czone_info, RadarRed) == 11);

namespace gtasamf::mods::gang_wars {

// The game's data and functions; nullptr: not available on this build.
void set_access(const gtasamf_embed_gang_wars *access);
const gtasamf_embed_gang_wars *access();

// Whether the five run instead of the game's: a policy that differs from the
// game's rules, set by a running mod (ModManager::policy()), and the access
// table.
bool active();
const GangPolicy &policy();
// Tests: the policy to use instead of the running mods' (nullptr: theirs
// again).
void set_policy_override(const GangPolicy *policy);

void add_kill_to_provocation(std::int32_t ped_type);
bool pick_zone_to_attack();
void start_offensive_gang_war();
void update_territory_under_control_percentage();
void fill_zones_with_gang_colours(bool switch_off);

} // namespace gtasamf::mods::gang_wars
