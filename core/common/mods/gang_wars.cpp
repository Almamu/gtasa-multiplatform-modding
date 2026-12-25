#include "common/mods/gang_wars.h"

#include <algorithm>
#include <cmath>

#include "common/mods/mod_manager.h"
#include "common/mods/mods_session.h"

namespace gtasamf::mods::gang_wars {

using namespace gtasamf::game;

namespace {

const gtasamf_embed_gang_wars* g_access = nullptr;
const GangPolicy* g_policy_override = nullptr;

// The decompilation's constants (Control/gangwars.h, Peds/PedType.h, Core/zones.h, Core/Stats.h).
constexpr int GANGWAR_BALLAS = 0, GANGWAR_FAMILIES = 1, GANGWAR_VAGOS = 2;
constexpr std::int32_t PEDTYPE_GANG1 = 7, PEDTYPE_GANG10 = 16;
constexpr std::int32_t GANGWAR_ATTACK_MIN_ENEMY_STRENGTH = 20, GANGWAR_ATTACK_MIN_PLAYER_STRENGTH = 15;
constexpr float GANGWAR_HOME_X = 2500.0f, GANGWAR_HOME_Y = -1666.0f;
constexpr float GANGWAR_ATTACK_ZONE_RANGE = 10.0f, GANGWAR_ATTACK_POINT_Z = 10.0f;
constexpr float GANGWAR_ATTACK_MIN_PLAYER_DIST = 60.0f;
constexpr std::uint32_t GANGWAR_MESSAGE_TIME = 4500;
constexpr std::int32_t GANGWAR_STRENGTH_PER_FEROCITY = 15, GANGWAR_MAX_STRENGTH_FEROCITY = 2;
constexpr std::int32_t GANGWAR_SOLE_GANG_STRENGTH_DIVISOR = 3;
constexpr std::int32_t GW_CLEARINGSTREETS = 1, GW2_INACTIVE = 0;
constexpr std::int32_t GANGWAR_TELL_ATTACK_PLAYER = 0;
constexpr std::uint16_t NUMBER_TERRITORIES_HELD = 236, HIGHEST_NUMBER_TERRITORIES_HELD = 237;
constexpr std::uint8_t RADARMODE_OFF = 0, RADARMODE_ON = 1, RADARMODE_FLASHING = 2;

bool fightable(int gang) { return gang != GANGWAR_FAMILIES && gang >= 0 && gang < kGangCount && policy().fightable[gang]; }

// the gangs the player can fight, together (the game's: the Ballas and the Vagos)
std::int32_t enemy_strength(const CZoneInfo& info)
{
    std::int32_t strength = 0;
    for (int gang = 0; gang < kGangCount; ++gang)
        if (fightable(gang)) strength += info.aGangStrengths[gang];
    return strength;
}

// the strongest of them, a later gang winning a tie (the game's: the Ballas only when stronger than
// the Vagos); the Ballas when none is fightable
int strongest_enemy(const CZoneInfo& info)
{
    int best = -1, best_strength = -1;
    for (int gang = 0; gang < kGangCount; ++gang)
        if (fightable(gang) && info.aGangStrengths[gang] >= best_strength) {
            best = gang;
            best_strength = info.aGangStrengths[gang];
        }
    return best < 0 ? GANGWAR_BALLAS : best;
}

CZoneInfo& info_of(const CZone& zone) { return g_access->ZoneInfoArray[zone.ZoneInfoIndex]; }

} // namespace

void set_access(const gtasamf_embed_gang_wars* access) { g_access = access; }
const gtasamf_embed_gang_wars* access() { return g_access; }

void set_policy_override(const GangPolicy* policy) { g_policy_override = policy; }

const GangPolicy& policy()
{
    if (g_policy_override) return *g_policy_override;
    static const GangPolicy kDefault = GangPolicy::game_default();
    ModManager* m = session::manager();
    return m ? m->policy() : kDefault;
}

bool active() { return g_access && policy() != GangPolicy::game_default(); }

// CGangWars::AddKillToProvocation: killing a fightable gang's members provokes a war (the game: the
// Ballas' and the Vagos' only).
void add_kill_to_provocation(std::int32_t PedType)
{
    const gtasamf_embed_gang_wars& g = *g_access;
    if (!(*g.bCanTriggerGangWarWhenOnAMission || !g.IsPlayerOnAMission())) return;
    if (PedType < PEDTYPE_GANG1 || PedType > PEDTYPE_GANG10 || !fightable(PedType - PEDTYPE_GANG1)) return;
    if (*g.NumSpecificZones) {
        for (std::int32_t C = 0; C < *g.NumSpecificZones; ++C)
            if (info_of(g.NavigationZoneArray[g.aSpecificZones[C]]).aGangStrengths[PedType - PEDTYPE_GANG1] > 0) {
                *g.Provocation += 1.0f;
                return;
            }
    } else {
        *g.Provocation += 1.0f;
    }
}

// CGangWars::PickZoneToAttack: a zone of the fightable gangs next to the Families' turf away from home
// (with "defensive wars anywhere", next to any zone).
bool pick_zone_to_attack()
{
    const gtasamf_embed_gang_wars& g = *g_access;
    const bool anywhere = policy().defensive_wars_anywhere;
    const std::int32_t count = *g.TotalNumberOfNavigationZones;
    g.InitSequence(count);
    for (std::int32_t Zone = 0; Zone < count; ++Zone) {
        CZone& ZoneToTry = g.NavigationZoneArray[g.FindSequenceElement(Zone)];
        if (!ZoneToTry.ZoneInfoIndex) continue;
        if (enemy_strength(info_of(ZoneToTry)) < GANGWAR_ATTACK_MIN_ENEMY_STRENGTH) continue;
        for (std::int32_t PlayerZone = 0; PlayerZone < count; ++PlayerZone) {
            CZone& Player = g.NavigationZoneArray[PlayerZone];
            if (!Player.ZoneInfoIndex) continue;
            // the game compares the Int16 coordinates as floats
            const bool away_from_home = Player.x1 > GANGWAR_HOME_X || Player.x2 < GANGWAR_HOME_X ||
                                        Player.y1 > GANGWAR_HOME_Y || Player.y2 < GANGWAR_HOME_Y;
            if (!anywhere && !away_from_home) continue;
            if (!anywhere && info_of(Player).aGangStrengths[GANGWAR_FAMILIES] <= GANGWAR_ATTACK_MIN_PLAYER_STRENGTH)
                continue;
            if (g.Calc2DDistanceBetween2Zones(&ZoneToTry, &Player) >= GANGWAR_ATTACK_ZONE_RANGE) continue;
            *g.Gang1 = strongest_enemy(info_of(ZoneToTry));
            *g.pZoneInfoToFightOver = &info_of(Player);
            *g.pZoneToFightOver = &Player;
            *g.PointOfAttack = CVector{(Player.x1 + Player.x2) * 0.5f, (Player.y1 + Player.y2) * 0.5f,
                                               GANGWAR_ATTACK_POINT_Z};
            const CVector coors = g.FindPlayerCoors(-1);
            const float dx = g.PointOfAttack->x - coors.x, dy = g.PointOfAttack->y - coors.y;
            if (std::sqrt(dx * dx + dy * dy) > GANGWAR_ATTACK_MIN_PLAYER_DIST) return true;
        }
    }
    return false;
}

// CGangWars::StartOffensiveGangWar: the player starts a war in the zone he's in, against its strongest
// gang when that one is fightable (the game: the Ballas or the Vagos).
void start_offensive_gang_war()
{
    const gtasamf_embed_gang_wars& g = *g_access;
    *g.CoorsOfPlayerAtStartOfWar = g.FindPlayerCoors(-1);
    *g.pZoneInfoToFightOver = g.GetZoneInfo(g.CoorsOfPlayerAtStartOfWar, g.pZoneToFightOver);
    *g.Difficulty = *g.TerritoryUnderControlPercentage;
    CZoneInfo* info = *g.pZoneInfoToFightOver;
    if (!g.CanPlayerStartAGangWarHere(info)) {
        *g.Provocation = 0.0f;
        return;
    }
    std::int32_t TotalEnemyGangStrength = 0, HighestGangStrength = 0, SecondHighestGangStrength = 0;
    for (int Gang = 0; Gang < kGangCount; ++Gang) {
        if (Gang == GANGWAR_FAMILIES) continue;
        TotalEnemyGangStrength += info->aGangStrengths[Gang];
        if (info->aGangStrengths[Gang] > HighestGangStrength) {
            *g.Gang2 = *g.Gang1;
            SecondHighestGangStrength = HighestGangStrength;
            *g.Gang1 = Gang;
            HighestGangStrength = info->aGangStrengths[Gang];
        } else if (info->aGangStrengths[Gang] > SecondHighestGangStrength) {
            SecondHighestGangStrength = info->aGangStrengths[Gang];
            *g.Gang2 = Gang;
        }
    }
    *g.Provocation = 0.0f;
    if (!(TotalEnemyGangStrength > 0 && fightable(*g.Gang1) && *g.State2 == GW2_INACTIVE)) return;
    char* text = g.text_get("GW_PROV");
    g.AddMessage(text, GANGWAR_MESSAGE_TIME, 1, 1);
    g.AddToPreviousBriefArray(text, -1, -1, -1, -1, -1, -1, nullptr);
    *g.TimeStarted = *g.m_snTimeInMilliseconds;
    *g.State = GW_CLEARINGSTREETS;
    g.ClearTheStreets();
    *g.WarFerocity = std::min(GANGWAR_MAX_STRENGTH_FEROCITY, TotalEnemyGangStrength / GANGWAR_STRENGTH_PER_FEROCITY);
    // (here the game tests CStats CITIES_PASSED < 0, which is never true: left out)
    if (*g.bTrainingMission) *g.WarFerocity = 0;
    if (HighestGangStrength > SecondHighestGangStrength / GANGWAR_SOLE_GANG_STRENGTH_DIVISOR) *g.Gang2 = *g.Gang1;
    g.TellGangMembersTo(GANGWAR_TELL_ATTACK_PLAYER);
    info->RadarMode = RADARMODE_FLASHING;
    info->RadarRed = 255;
    info->RadarGreen = 0;
    info->RadarBlue = 0;
    info->RadarAlpha = 160;
    *g.pDriveByCar = nullptr;
}

// CGangWars::UpdateTerritoryUnderControlPercentage: the zones of the Families and of each fightable
// gang (the game: the Ballas and the Vagos), the share the player holds and the three strongest.
void update_territory_under_control_percentage()
{
    const gtasamf_embed_gang_wars& g = *g_access;
    std::int32_t ControlledZones[kGangCount] = {};
    std::int32_t TotalZones = 0;
    for (std::int32_t Zone = 0; Zone < *g.TotalNumberOfNavigationZones; ++Zone) {
        const CZone& zone = g.NavigationZoneArray[Zone];
        if (!zone.ZoneInfoIndex) continue;
        const CZoneInfo& info = info_of(zone);
        const std::int32_t TotalEnemyStrength = enemy_strength(info);
        const std::int32_t PlayerStrength = info.aGangStrengths[GANGWAR_FAMILIES];
        if (!TotalEnemyStrength && !PlayerStrength) continue;
        ++TotalZones;
        if (TotalEnemyStrength > PlayerStrength) ++ControlledZones[strongest_enemy(info)];
        else ++ControlledZones[GANGWAR_FAMILIES];
    }
    const std::int32_t PlayerControlledZones = ControlledZones[GANGWAR_FAMILIES];
    g.SetStatValue(NUMBER_TERRITORIES_HELD, static_cast<float>(PlayerControlledZones));
    g.SetStatValue(HIGHEST_NUMBER_TERRITORIES_HELD,
                   std::max(static_cast<float>(PlayerControlledZones), g.GetStatValue(HIGHEST_NUMBER_TERRITORIES_HELD)));
    if (TotalZones == 0) {
        *g.TerritoryUnderControlPercentage = 0.0f;
        return;
    }
    *g.TerritoryUnderControlPercentage = static_cast<float>(PlayerControlledZones) / static_cast<float>(TotalZones);

    // the Families, then the fightable gangs in order (the game: Families, Ballas, Vagos), sorted the way
    // the game sorts its three
    std::int32_t Ratings[kGangCount], Strength[kGangCount], NumRatings = 0;
    Ratings[NumRatings] = GANGWAR_FAMILIES;
    Strength[NumRatings++] = PlayerControlledZones;
    for (int Gang = 0; Gang < kGangCount; ++Gang)
        if (fightable(Gang)) {
            Ratings[NumRatings] = Gang;
            Strength[NumRatings++] = ControlledZones[Gang];
        }
    bool bChangeMade = true;
    while (bChangeMade) {
        bChangeMade = false;
        for (std::int32_t C = 0; C + 1 < NumRatings; ++C)
            if (Strength[C] < Strength[C + 1]) {
                std::swap(Ratings[C], Ratings[C + 1]);
                std::swap(Strength[C], Strength[C + 1]);
                bChangeMade = true;
            }
    }
    for (int C = 0; C < 3; ++C) {
        g.GangRatings[C] = C < NumRatings ? Ratings[C] : GANGWAR_VAGOS;
        g.GangRatingStrength[C] = C < NumRatings ? Strength[C] : 0;
    }
}

// CTheZones::FillZonesWithGangColours: each zone's radar colour, blended from its gangs' strengths:
// the first three gangs (the game's), or every gang (zone colour mode 1, as ExGangWars).
void fill_zones_with_gang_colours(bool bSwitchOff)
{
    const gtasamf_embed_gang_wars& g = *g_access;
    const bool all_gangs = policy().zone_colour_mode == 1;
    for (std::int32_t I = 0; I < *g.TotalNumberOfZoneInfos; ++I) {
        CZoneInfo& info = g.ZoneInfoArray[I];
        std::int32_t ResultR = 0, ResultG = 0, ResultB = 0, TotalGangStrength = 0;
        for (int Gang = 0; Gang < kGangCount; ++Gang) {
            if (!all_gangs && Gang > 2) continue; // the game's: the Ballas, the Families and the Vagos
            TotalGangStrength += info.aGangStrengths[Gang];
            ResultR += info.aGangStrengths[Gang] * g.gaGangColoursR[Gang];
            ResultG += info.aGangStrengths[Gang] * g.gaGangColoursG[Gang];
            ResultB += info.aGangStrengths[Gang] * g.gaGangColoursB[Gang];
        }
        info.RadarMode = TotalGangStrength != 0 && !bSwitchOff && g.CanPlayerStartAGangWarHere(&info) ? RADARMODE_ON
                                                                                                      : RADARMODE_OFF;
        std::int32_t alpha = std::min(120, TotalGangStrength * 3);
        if (TotalGangStrength) alpha = std::max(alpha, 55);
        info.RadarAlpha = static_cast<std::uint8_t>(alpha);
        TotalGangStrength = std::max(TotalGangStrength, 1);
        info.RadarRed = static_cast<std::uint8_t>(ResultR / TotalGangStrength);
        info.RadarGreen = static_cast<std::uint8_t>(ResultG / TotalGangStrength);
        info.RadarBlue = static_cast<std::uint8_t>(ResultB / TotalGangStrength);
    }
}

} // namespace gtasamf::mods::gang_wars
