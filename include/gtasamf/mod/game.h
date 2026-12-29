/* GENERATED from api/game-values.tsv by cmake/GenerateGameValues.cmake. Do not edit. */
/* gtasamf's game values: every set but models (game_models.h).
 * The game's values by set (spec 007): in C GTASAMF_GAME_<SET>_<ENTRY>, in C++
 * gtasamf::game::<set>::<entry>. Compile-time constants: no host call. Each set's entries, for
 * listing, are gtasamf_game_set_<set>[] (C++: gtasamf::game::sets::<set>), in the game's order.
 * From pc-1.0 gtasa-windows-matching revision 93025f02c771154f1a47718ed9fe0b32ca3638f2, android-2.10 gtasa-android-matching revision 6a340339cd3a09f1afb553af98725f4a70607837, ps2 gtasa-ps2-matching revision e00979b80e224e18055b5eef88970ba0a8d8e6d7.
 * Reference: docs/api/game-values.md. */
#ifndef GTASAMF_MOD_GAME_H
#define GTASAMF_MOD_GAME_H

#include <stdint.h>

#ifndef GTASAMF_GAME_ENTRY_DEFINED
#define GTASAMF_GAME_ENTRY_DEFINED
typedef struct gtasamf_game_entry {
    const char* name;
    int32_t value;
} gtasamf_game_entry;

#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L)
#define GTASAMF_GAME_INLINE static inline
#else
#define GTASAMF_GAME_INLINE static
#endif

/* The first name a set gives a value (aliases come after it), or NULL. */
GTASAMF_GAME_INLINE const char* gtasamf_game_name(const gtasamf_game_entry* set, int count, int32_t value)
{
    int i;
    for (i = 0; i < count; ++i)
        if (set[i].value == value) return set[i].name;
    return 0;
}
#endif

/* weapon_types: weapon types, as the game's weapon.dat and its scripts number them */
#define GTASAMF_GAME_WEAPON_TYPES_UNARMED (0) /* WEAPONTYPE_UNARMED */
#define GTASAMF_GAME_WEAPON_TYPES_BRASSKNUCKLE (1) /* WEAPONTYPE_BRASSKNUCKLE */
#define GTASAMF_GAME_WEAPON_TYPES_GOLFCLUB (2) /* WEAPONTYPE_GOLFCLUB */
#define GTASAMF_GAME_WEAPON_TYPES_NIGHTSTICK (3) /* WEAPONTYPE_NIGHTSTICK */
#define GTASAMF_GAME_WEAPON_TYPES_KNIFE (4) /* WEAPONTYPE_KNIFE */
#define GTASAMF_GAME_WEAPON_TYPES_BASEBALLBAT (5) /* WEAPONTYPE_BASEBALLBAT */
#define GTASAMF_GAME_WEAPON_TYPES_SHOVEL (6) /* WEAPONTYPE_SHOVEL */
#define GTASAMF_GAME_WEAPON_TYPES_POOL_CUE (7) /* WEAPONTYPE_POOL_CUE */
#define GTASAMF_GAME_WEAPON_TYPES_KATANA (8) /* WEAPONTYPE_KATANA */
#define GTASAMF_GAME_WEAPON_TYPES_CHAINSAW (9) /* WEAPONTYPE_CHAINSAW */
#define GTASAMF_GAME_WEAPON_TYPES_DILDO1 (10) /* WEAPONTYPE_DILDO1 */
#define GTASAMF_GAME_WEAPON_TYPES_DILDO2 (11) /* WEAPONTYPE_DILDO2 */
#define GTASAMF_GAME_WEAPON_TYPES_VIBE1 (12) /* WEAPONTYPE_VIBE1 */
#define GTASAMF_GAME_WEAPON_TYPES_VIBE2 (13) /* WEAPONTYPE_VIBE2 */
#define GTASAMF_GAME_WEAPON_TYPES_FLOWERS (14) /* WEAPONTYPE_FLOWERS */
#define GTASAMF_GAME_WEAPON_TYPES_CANE (15) /* WEAPONTYPE_CANE */
#define GTASAMF_GAME_WEAPON_TYPES_GRENADE (16) /* WEAPONTYPE_GRENADE */
#define GTASAMF_GAME_WEAPON_TYPES_TEARGAS (17) /* WEAPONTYPE_TEARGAS */
#define GTASAMF_GAME_WEAPON_TYPES_MOLOTOV (18) /* WEAPONTYPE_MOLOTOV */
#define GTASAMF_GAME_WEAPON_TYPES_ROCKET (19) /* WEAPONTYPE_ROCKET */
#define GTASAMF_GAME_WEAPON_TYPES_ROCKET_HS (20) /* WEAPONTYPE_ROCKET_HS */
#define GTASAMF_GAME_WEAPON_TYPES_FREEFALL_BOMB (21) /* WEAPONTYPE_FREEFALL_BOMB */
#define GTASAMF_GAME_WEAPON_TYPES_PISTOL (22) /* WEAPONTYPE_PISTOL */
#define GTASAMF_GAME_WEAPON_TYPES_PISTOL_SILENCED (23) /* WEAPONTYPE_PISTOL_SILENCED */
#define GTASAMF_GAME_WEAPON_TYPES_DESERT_EAGLE (24) /* WEAPONTYPE_DESERT_EAGLE */
#define GTASAMF_GAME_WEAPON_TYPES_SHOTGUN (25) /* WEAPONTYPE_SHOTGUN */
#define GTASAMF_GAME_WEAPON_TYPES_SAWNOFF_SHOTGUN (26) /* WEAPONTYPE_SAWNOFF_SHOTGUN */
#define GTASAMF_GAME_WEAPON_TYPES_SPAS12_SHOTGUN (27) /* WEAPONTYPE_SPAS12_SHOTGUN */
#define GTASAMF_GAME_WEAPON_TYPES_MICRO_UZI (28) /* WEAPONTYPE_MICRO_UZI */
#define GTASAMF_GAME_WEAPON_TYPES_MP5 (29) /* WEAPONTYPE_MP5 */
#define GTASAMF_GAME_WEAPON_TYPES_AK47 (30) /* WEAPONTYPE_AK47 */
#define GTASAMF_GAME_WEAPON_TYPES_M4 (31) /* WEAPONTYPE_M4 */
#define GTASAMF_GAME_WEAPON_TYPES_TEC9 (32) /* WEAPONTYPE_TEC9 */
#define GTASAMF_GAME_WEAPON_TYPES_COUNTRYRIFLE (33) /* WEAPONTYPE_COUNTRYRIFLE */
#define GTASAMF_GAME_WEAPON_TYPES_SNIPERRIFLE (34) /* WEAPONTYPE_SNIPERRIFLE */
#define GTASAMF_GAME_WEAPON_TYPES_ROCKETLAUNCHER (35) /* WEAPONTYPE_ROCKETLAUNCHER */
#define GTASAMF_GAME_WEAPON_TYPES_ROCKETLAUNCHER_HS (36) /* WEAPONTYPE_ROCKETLAUNCHER_HS */
#define GTASAMF_GAME_WEAPON_TYPES_FLAMETHROWER (37) /* WEAPONTYPE_FLAMETHROWER */
#define GTASAMF_GAME_WEAPON_TYPES_MINIGUN (38) /* WEAPONTYPE_MINIGUN */
#define GTASAMF_GAME_WEAPON_TYPES_REMOTE_SATCHEL_CHARGE (39) /* WEAPONTYPE_REMOTE_SATCHEL_CHARGE */
#define GTASAMF_GAME_WEAPON_TYPES_DETONATOR (40) /* WEAPONTYPE_DETONATOR */
#define GTASAMF_GAME_WEAPON_TYPES_SPRAYCAN (41) /* WEAPONTYPE_SPRAYCAN */
#define GTASAMF_GAME_WEAPON_TYPES_EXTINGUISHER (42) /* WEAPONTYPE_EXTINGUISHER */
#define GTASAMF_GAME_WEAPON_TYPES_CAMERA (43) /* WEAPONTYPE_CAMERA */
#define GTASAMF_GAME_WEAPON_TYPES_NIGHTVISION (44) /* WEAPONTYPE_NIGHTVISION */
#define GTASAMF_GAME_WEAPON_TYPES_INFRARED (45) /* WEAPONTYPE_INFRARED */
#define GTASAMF_GAME_WEAPON_TYPES_PARACHUTE (46) /* WEAPONTYPE_PARACHUTE */
#define GTASAMF_GAME_WEAPON_TYPES_LAST_WEAPONTYPE (47) /* WEAPONTYPE_LAST_WEAPONTYPE */
#define GTASAMF_GAME_WEAPON_TYPES_ARMOUR (48) /* WEAPONTYPE_ARMOUR */
#define GTASAMF_GAME_WEAPON_TYPES_RAMMEDBYCAR (49) /* WEAPONTYPE_RAMMEDBYCAR */
#define GTASAMF_GAME_WEAPON_TYPES_RUNOVERBYCAR (50) /* WEAPONTYPE_RUNOVERBYCAR */
#define GTASAMF_GAME_WEAPON_TYPES_EXPLOSION (51) /* WEAPONTYPE_EXPLOSION */
#define GTASAMF_GAME_WEAPON_TYPES_UZI_DRIVEBY (52) /* WEAPONTYPE_UZI_DRIVEBY */
#define GTASAMF_GAME_WEAPON_TYPES_DROWNING (53) /* WEAPONTYPE_DROWNING */
#define GTASAMF_GAME_WEAPON_TYPES_FALL (54) /* WEAPONTYPE_FALL */
#define GTASAMF_GAME_WEAPON_TYPES_UNIDENTIFIED (55) /* WEAPONTYPE_UNIDENTIFIED */
#define GTASAMF_GAME_WEAPON_TYPES_ANYMELEE (56) /* WEAPONTYPE_ANYMELEE */
#define GTASAMF_GAME_WEAPON_TYPES_ANYWEAPON (57) /* WEAPONTYPE_ANYWEAPON */
#define GTASAMF_GAME_WEAPON_TYPES_FLARE (58) /* WEAPONTYPE_FLARE */
#define GTASAMF_GAME_SET_WEAPON_TYPES_COUNT 59
static const gtasamf_game_entry gtasamf_game_set_weapon_types[59] = {
    {"unarmed", 0},
    {"brassknuckle", 1},
    {"golfclub", 2},
    {"nightstick", 3},
    {"knife", 4},
    {"baseballbat", 5},
    {"shovel", 6},
    {"pool_cue", 7},
    {"katana", 8},
    {"chainsaw", 9},
    {"dildo1", 10},
    {"dildo2", 11},
    {"vibe1", 12},
    {"vibe2", 13},
    {"flowers", 14},
    {"cane", 15},
    {"grenade", 16},
    {"teargas", 17},
    {"molotov", 18},
    {"rocket", 19},
    {"rocket_hs", 20},
    {"freefall_bomb", 21},
    {"pistol", 22},
    {"pistol_silenced", 23},
    {"desert_eagle", 24},
    {"shotgun", 25},
    {"sawnoff_shotgun", 26},
    {"spas12_shotgun", 27},
    {"micro_uzi", 28},
    {"mp5", 29},
    {"ak47", 30},
    {"m4", 31},
    {"tec9", 32},
    {"countryrifle", 33},
    {"sniperrifle", 34},
    {"rocketlauncher", 35},
    {"rocketlauncher_hs", 36},
    {"flamethrower", 37},
    {"minigun", 38},
    {"remote_satchel_charge", 39},
    {"detonator", 40},
    {"spraycan", 41},
    {"extinguisher", 42},
    {"camera", 43},
    {"nightvision", 44},
    {"infrared", 45},
    {"parachute", 46},
    {"last_weapontype", 47},
    {"armour", 48},
    {"rammedbycar", 49},
    {"runoverbycar", 50},
    {"explosion", 51},
    {"uzi_driveby", 52},
    {"drowning", 53},
    {"fall", 54},
    {"unidentified", 55},
    {"anymelee", 56},
    {"anyweapon", 57},
    {"flare", 58},
};

/* weapon_slots: the slots a ped carries weapons in */
#define GTASAMF_GAME_WEAPON_SLOTS_UNARMED (0) /* WEAPONSLOT_TYPE_UNARMED */
#define GTASAMF_GAME_WEAPON_SLOTS_MELEE (1) /* WEAPONSLOT_TYPE_MELEE */
#define GTASAMF_GAME_WEAPON_SLOTS_HANDGUN (2) /* WEAPONSLOT_TYPE_HANDGUN */
#define GTASAMF_GAME_WEAPON_SLOTS_SHOTGUN (3) /* WEAPONSLOT_TYPE_SHOTGUN */
#define GTASAMF_GAME_WEAPON_SLOTS_SMG (4) /* WEAPONSLOT_TYPE_SMG */
#define GTASAMF_GAME_WEAPON_SLOTS_RIFLE (5) /* WEAPONSLOT_TYPE_RIFLE */
#define GTASAMF_GAME_WEAPON_SLOTS_SNIPER (6) /* WEAPONSLOT_TYPE_SNIPER */
#define GTASAMF_GAME_WEAPON_SLOTS_HEAVY (7) /* WEAPONSLOT_TYPE_HEAVY */
#define GTASAMF_GAME_WEAPON_SLOTS_THROWN (8) /* WEAPONSLOT_TYPE_THROWN */
#define GTASAMF_GAME_WEAPON_SLOTS_SPECIAL (9) /* WEAPONSLOT_TYPE_SPECIAL */
#define GTASAMF_GAME_WEAPON_SLOTS_GIFT (10) /* WEAPONSLOT_TYPE_GIFT */
#define GTASAMF_GAME_WEAPON_SLOTS_PARACHUTE (11) /* WEAPONSLOT_TYPE_PARACHUTE */
#define GTASAMF_GAME_WEAPON_SLOTS_WEAPONSLOP_TYPE_DETONATOR (12) /* WEAPONSLOP_TYPE_DETONATOR */
#define GTASAMF_GAME_SET_WEAPON_SLOTS_COUNT 13
static const gtasamf_game_entry gtasamf_game_set_weapon_slots[13] = {
    {"unarmed", 0},
    {"melee", 1},
    {"handgun", 2},
    {"shotgun", 3},
    {"smg", 4},
    {"rifle", 5},
    {"sniper", 6},
    {"heavy", 7},
    {"thrown", 8},
    {"special", 9},
    {"gift", 10},
    {"parachute", 11},
    {"weaponslop_type_detonator", 12},
};

/* weapon_skills: weapon skill levels */
#define GTASAMF_GAME_WEAPON_SKILLS_POOR (0) /* WEAPONSKILL_POOR */
#define GTASAMF_GAME_WEAPON_SKILLS_STD (1) /* WEAPONSKILL_STD */
#define GTASAMF_GAME_WEAPON_SKILLS_PRO (2) /* WEAPONSKILL_PRO */
#define GTASAMF_GAME_WEAPON_SKILLS_SPECIAL (3) /* WEAPONSKILL_SPECIAL */
#define GTASAMF_GAME_WEAPON_SKILLS_MAX_NUMBER (4) /* WEAPONSKILL_MAX_NUMBER */
#define GTASAMF_GAME_SET_WEAPON_SKILLS_COUNT 5
static const gtasamf_game_entry gtasamf_game_set_weapon_skills[5] = {
    {"poor", 0},
    {"std", 1},
    {"pro", 2},
    {"special", 3},
    {"max_number", 4},
};

/* fire_types: how a weapon fires */
#define GTASAMF_GAME_FIRE_TYPES_MELEE (0) /* FIRETYPE_MELEE */
#define GTASAMF_GAME_FIRE_TYPES_INSTANT_HIT (1) /* FIRETYPE_INSTANT_HIT */
#define GTASAMF_GAME_FIRE_TYPES_PROJECTILE (2) /* FIRETYPE_PROJECTILE */
#define GTASAMF_GAME_FIRE_TYPES_AREA_EFFECT (3) /* FIRETYPE_AREA_EFFECT */
#define GTASAMF_GAME_FIRE_TYPES_CAMERA (4) /* FIRETYPE_CAMERA */
#define GTASAMF_GAME_FIRE_TYPES_USE_ (5) /* FIRETYPE_USE */
#define GTASAMF_GAME_FIRE_TYPES_LAST_FIRETYPE (6) /* FIRETYPE_LAST_FIRETYPE */
#define GTASAMF_GAME_SET_FIRE_TYPES_COUNT 7
static const gtasamf_game_entry gtasamf_game_set_fire_types[7] = {
    {"melee", 0},
    {"instant_hit", 1},
    {"projectile", 2},
    {"area_effect", 3},
    {"camera", 4},
    {"use_", 5},
    {"last_firetype", 6},
};

/* weapon_states: a weapon's state (ready, firing, reloading...) */
#define GTASAMF_GAME_WEAPON_STATES_READY (0) /* WEAPONSTATE_READY */
#define GTASAMF_GAME_WEAPON_STATES_FIRING (1) /* WEAPONSTATE_FIRING */
#define GTASAMF_GAME_WEAPON_STATES_RELOADING (2) /* WEAPONSTATE_RELOADING */
#define GTASAMF_GAME_WEAPON_STATES_OUT_OF_AMMO (3) /* WEAPONSTATE_OUT_OF_AMMO */
#define GTASAMF_GAME_WEAPON_STATES_MELEE_MADECONTACT (4) /* WEAPONSTATE_MELEE_MADECONTACT */
#define GTASAMF_GAME_SET_WEAPON_STATES_COUNT 5
static const gtasamf_game_entry gtasamf_game_set_weapon_states[5] = {
    {"ready", 0},
    {"firing", 1},
    {"reloading", 2},
    {"out_of_ammo", 3},
    {"melee_madecontact", 4},
};

/* explosion_types: explosion types */
#define GTASAMF_GAME_EXPLOSION_TYPES_GRENADE (0) /* EXP_TYPE_GRENADE */
#define GTASAMF_GAME_EXPLOSION_TYPES_MOLOTOV (1) /* EXP_TYPE_MOLOTOV */
#define GTASAMF_GAME_EXPLOSION_TYPES_ROCKET (2) /* EXP_TYPE_ROCKET */
#define GTASAMF_GAME_EXPLOSION_TYPES_ROCKET_WEAK (3) /* EXP_TYPE_ROCKET_WEAK */
#define GTASAMF_GAME_EXPLOSION_TYPES_CAR (4) /* EXP_TYPE_CAR */
#define GTASAMF_GAME_EXPLOSION_TYPES_CAR_QUICK (5) /* EXP_TYPE_CAR_QUICK */
#define GTASAMF_GAME_EXPLOSION_TYPES_BOAT (6) /* EXP_TYPE_BOAT */
#define GTASAMF_GAME_EXPLOSION_TYPES_HELI (7) /* EXP_TYPE_HELI */
#define GTASAMF_GAME_EXPLOSION_TYPES_MINE (8) /* EXP_TYPE_MINE */
#define GTASAMF_GAME_EXPLOSION_TYPES_OBJECT (9) /* EXP_TYPE_OBJECT */
#define GTASAMF_GAME_EXPLOSION_TYPES_TANK_GRENADE (10) /* EXP_TYPE_TANK_GRENADE */
#define GTASAMF_GAME_EXPLOSION_TYPES_SMALL (11) /* EXP_TYPE_SMALL */
#define GTASAMF_GAME_EXPLOSION_TYPES_TINY (12) /* EXP_TYPE_TINY */
#define GTASAMF_GAME_EXPLOSION_TYPES_EXP_LAST_EXPLOSIONTYPE (13) /* EXP_LAST_EXPLOSIONTYPE */
#define GTASAMF_GAME_SET_EXPLOSION_TYPES_COUNT 14
static const gtasamf_game_entry gtasamf_game_set_explosion_types[14] = {
    {"grenade", 0},
    {"molotov", 1},
    {"rocket", 2},
    {"rocket_weak", 3},
    {"car", 4},
    {"car_quick", 5},
    {"boat", 6},
    {"heli", 7},
    {"mine", 8},
    {"object", 9},
    {"tank_grenade", 10},
    {"small", 11},
    {"tiny", 12},
    {"exp_last_explosiontype", 13},
};

/* ped_types: ped types (the player, civilians, cops, the gangs: gang1 to gang10) */
#define GTASAMF_GAME_PED_TYPES_PLAYER1 (0) /* PEDTYPE_PLAYER1 */
#define GTASAMF_GAME_PED_TYPES_PLAYER2 (1) /* PEDTYPE_PLAYER2 */
#define GTASAMF_GAME_PED_TYPES_PLAYER_NETWORK (2) /* PEDTYPE_PLAYER_NETWORK */
#define GTASAMF_GAME_PED_TYPES_PLAYER_UNUSED (3) /* PEDTYPE_PLAYER_UNUSED */
#define GTASAMF_GAME_PED_TYPES_CIVMALE (4) /* PEDTYPE_CIVMALE */
#define GTASAMF_GAME_PED_TYPES_CIVFEMALE (5) /* PEDTYPE_CIVFEMALE */
#define GTASAMF_GAME_PED_TYPES_COP (6) /* PEDTYPE_COP */
#define GTASAMF_GAME_PED_TYPES_GANG1 (7) /* PEDTYPE_GANG1 */
#define GTASAMF_GAME_PED_TYPES_GANG2 (8) /* PEDTYPE_GANG2 */
#define GTASAMF_GAME_PED_TYPES_GANG3 (9) /* PEDTYPE_GANG3 */
#define GTASAMF_GAME_PED_TYPES_GANG4 (10) /* PEDTYPE_GANG4 */
#define GTASAMF_GAME_PED_TYPES_GANG5 (11) /* PEDTYPE_GANG5 */
#define GTASAMF_GAME_PED_TYPES_GANG6 (12) /* PEDTYPE_GANG6 */
#define GTASAMF_GAME_PED_TYPES_GANG7 (13) /* PEDTYPE_GANG7 */
#define GTASAMF_GAME_PED_TYPES_GANG8 (14) /* PEDTYPE_GANG8 */
#define GTASAMF_GAME_PED_TYPES_GANG9 (15) /* PEDTYPE_GANG9 */
#define GTASAMF_GAME_PED_TYPES_GANG10 (16) /* PEDTYPE_GANG10 */
#define GTASAMF_GAME_PED_TYPES_DEALER (17) /* PEDTYPE_DEALER */
#define GTASAMF_GAME_PED_TYPES_MEDIC (18) /* PEDTYPE_MEDIC */
#define GTASAMF_GAME_PED_TYPES_FIRE (19) /* PEDTYPE_FIRE */
#define GTASAMF_GAME_PED_TYPES_CRIMINAL (20) /* PEDTYPE_CRIMINAL */
#define GTASAMF_GAME_PED_TYPES_BUM (21) /* PEDTYPE_BUM */
#define GTASAMF_GAME_PED_TYPES_PROSTITUTE (22) /* PEDTYPE_PROSTITUTE */
#define GTASAMF_GAME_PED_TYPES_SPECIAL (23) /* PEDTYPE_SPECIAL */
#define GTASAMF_GAME_PED_TYPES_MISSION1 (24) /* PEDTYPE_MISSION1 */
#define GTASAMF_GAME_PED_TYPES_MISSION2 (25) /* PEDTYPE_MISSION2 */
#define GTASAMF_GAME_PED_TYPES_MISSION3 (26) /* PEDTYPE_MISSION3 */
#define GTASAMF_GAME_PED_TYPES_MISSION4 (27) /* PEDTYPE_MISSION4 */
#define GTASAMF_GAME_PED_TYPES_MISSION5 (28) /* PEDTYPE_MISSION5 */
#define GTASAMF_GAME_PED_TYPES_MISSION6 (29) /* PEDTYPE_MISSION6 */
#define GTASAMF_GAME_PED_TYPES_MISSION7 (30) /* PEDTYPE_MISSION7 */
#define GTASAMF_GAME_PED_TYPES_MISSION8 (31) /* PEDTYPE_MISSION8 */
#define GTASAMF_GAME_PED_TYPES_LAST_PEDTYPE (32) /* PEDTYPE_LAST_PEDTYPE */
#define GTASAMF_GAME_SET_PED_TYPES_COUNT 33
static const gtasamf_game_entry gtasamf_game_set_ped_types[33] = {
    {"player1", 0},
    {"player2", 1},
    {"player_network", 2},
    {"player_unused", 3},
    {"civmale", 4},
    {"civfemale", 5},
    {"cop", 6},
    {"gang1", 7},
    {"gang2", 8},
    {"gang3", 9},
    {"gang4", 10},
    {"gang5", 11},
    {"gang6", 12},
    {"gang7", 13},
    {"gang8", 14},
    {"gang9", 15},
    {"gang10", 16},
    {"dealer", 17},
    {"medic", 18},
    {"fire", 19},
    {"criminal", 20},
    {"bum", 21},
    {"prostitute", 22},
    {"special", 23},
    {"mission1", 24},
    {"mission2", 25},
    {"mission3", 26},
    {"mission4", 27},
    {"mission5", 28},
    {"mission6", 29},
    {"mission7", 30},
    {"mission8", 31},
    {"last_pedtype", 32},
};

/* ped_stats: the ped stat sets of pedstats.dat */
#define GTASAMF_GAME_PED_STATS_PLAYER (0) /* PEDSTAT_PLAYER */
#define GTASAMF_GAME_PED_STATS_COP (1) /* PEDSTAT_COP */
#define GTASAMF_GAME_PED_STATS_MEDIC (2) /* PEDSTAT_MEDIC */
#define GTASAMF_GAME_PED_STATS_FIRE (3) /* PEDSTAT_FIRE */
#define GTASAMF_GAME_PED_STATS_GANG1 (4) /* PEDSTAT_GANG1 */
#define GTASAMF_GAME_PED_STATS_GANG2 (5) /* PEDSTAT_GANG2 */
#define GTASAMF_GAME_PED_STATS_GANG3 (6) /* PEDSTAT_GANG3 */
#define GTASAMF_GAME_PED_STATS_GANG4 (7) /* PEDSTAT_GANG4 */
#define GTASAMF_GAME_PED_STATS_GANG5 (8) /* PEDSTAT_GANG5 */
#define GTASAMF_GAME_PED_STATS_GANG6 (9) /* PEDSTAT_GANG6 */
#define GTASAMF_GAME_PED_STATS_GANG7 (10) /* PEDSTAT_GANG7 */
#define GTASAMF_GAME_PED_STATS_GANG8 (11) /* PEDSTAT_GANG8 */
#define GTASAMF_GAME_PED_STATS_GANG9 (12) /* PEDSTAT_GANG9 */
#define GTASAMF_GAME_PED_STATS_GANG10 (13) /* PEDSTAT_GANG10 */
#define GTASAMF_GAME_PED_STATS_STREET_GUY (14) /* PEDSTAT_STREET_GUY */
#define GTASAMF_GAME_PED_STATS_SUIT_GUY (15) /* PEDSTAT_SUIT_GUY */
#define GTASAMF_GAME_PED_STATS_SENSIBLE_GUY (16) /* PEDSTAT_SENSIBLE_GUY */
#define GTASAMF_GAME_PED_STATS_GEEK_GUY (17) /* PEDSTAT_GEEK_GUY */
#define GTASAMF_GAME_PED_STATS_OLD_GUY (18) /* PEDSTAT_OLD_GUY */
#define GTASAMF_GAME_PED_STATS_TOUGH_GUY (19) /* PEDSTAT_TOUGH_GUY */
#define GTASAMF_GAME_PED_STATS_STREET_GIRL (20) /* PEDSTAT_STREET_GIRL */
#define GTASAMF_GAME_PED_STATS_SUIT_GIRL (21) /* PEDSTAT_SUIT_GIRL */
#define GTASAMF_GAME_PED_STATS_SENSIBLE_GIRL (22) /* PEDSTAT_SENSIBLE_GIRL */
#define GTASAMF_GAME_PED_STATS_GEEK_GIRL (23) /* PEDSTAT_GEEK_GIRL */
#define GTASAMF_GAME_PED_STATS_OLD_GIRL (24) /* PEDSTAT_OLD_GIRL */
#define GTASAMF_GAME_PED_STATS_TOUGH_GIRL (25) /* PEDSTAT_TOUGH_GIRL */
#define GTASAMF_GAME_PED_STATS_TRAMP_MALE (26) /* PEDSTAT_TRAMP_MALE */
#define GTASAMF_GAME_PED_STATS_TRAMP_FEMALE (27) /* PEDSTAT_TRAMP_FEMALE */
#define GTASAMF_GAME_PED_STATS_TOURIST (28) /* PEDSTAT_TOURIST */
#define GTASAMF_GAME_PED_STATS_PROSTITUTE (29) /* PEDSTAT_PROSTITUTE */
#define GTASAMF_GAME_PED_STATS_CRIMINAL (30) /* PEDSTAT_CRIMINAL */
#define GTASAMF_GAME_PED_STATS_BUSKER (31) /* PEDSTAT_BUSKER */
#define GTASAMF_GAME_PED_STATS_TAXIDRIVER (32) /* PEDSTAT_TAXIDRIVER */
#define GTASAMF_GAME_PED_STATS_PSYCHO (33) /* PEDSTAT_PSYCHO */
#define GTASAMF_GAME_PED_STATS_STEWARD (34) /* PEDSTAT_STEWARD */
#define GTASAMF_GAME_PED_STATS_SPORTSFAN (35) /* PEDSTAT_SPORTSFAN */
#define GTASAMF_GAME_PED_STATS_SHOPPER (36) /* PEDSTAT_SHOPPER */
#define GTASAMF_GAME_PED_STATS_OLDSHOPPER (37) /* PEDSTAT_OLDSHOPPER */
#define GTASAMF_GAME_PED_STATS_BEACH_GUY (38) /* PEDSTAT_BEACH_GUY */
#define GTASAMF_GAME_PED_STATS_BEACH_GIRL (39) /* PEDSTAT_BEACH_GIRL */
#define GTASAMF_GAME_PED_STATS_SKATER (40) /* PEDSTAT_SKATER */
#define GTASAMF_GAME_PED_STATS_STD_MISSION (41) /* PEDSTAT_STD_MISSION */
#define GTASAMF_GAME_PED_STATS_COWARD (42) /* PEDSTAT_COWARD */
#define GTASAMF_GAME_PED_STATS_NUM (43) /* PEDSTAT_NUM */
#define GTASAMF_GAME_SET_PED_STATS_COUNT 44
static const gtasamf_game_entry gtasamf_game_set_ped_stats[44] = {
    {"player", 0},
    {"cop", 1},
    {"medic", 2},
    {"fire", 3},
    {"gang1", 4},
    {"gang2", 5},
    {"gang3", 6},
    {"gang4", 7},
    {"gang5", 8},
    {"gang6", 9},
    {"gang7", 10},
    {"gang8", 11},
    {"gang9", 12},
    {"gang10", 13},
    {"street_guy", 14},
    {"suit_guy", 15},
    {"sensible_guy", 16},
    {"geek_guy", 17},
    {"old_guy", 18},
    {"tough_guy", 19},
    {"street_girl", 20},
    {"suit_girl", 21},
    {"sensible_girl", 22},
    {"geek_girl", 23},
    {"old_girl", 24},
    {"tough_girl", 25},
    {"tramp_male", 26},
    {"tramp_female", 27},
    {"tourist", 28},
    {"prostitute", 29},
    {"criminal", 30},
    {"busker", 31},
    {"taxidriver", 32},
    {"psycho", 33},
    {"steward", 34},
    {"sportsfan", 35},
    {"shopper", 36},
    {"oldshopper", 37},
    {"beach_guy", 38},
    {"beach_girl", 39},
    {"skater", 40},
    {"std_mission", 41},
    {"coward", 42},
    {"num", 43},
};

/* acquaintances: how one ped type regards another */
#define GTASAMF_GAME_ACQUAINTANCES_RESPECT (0) /* ACQUAINTANCE_TYPE_PED_RESPECT */
#define GTASAMF_GAME_ACQUAINTANCES_LIKE (1) /* ACQUAINTANCE_TYPE_PED_LIKE */
#define GTASAMF_GAME_ACQUAINTANCES_IGNORE (2) /* ACQUAINTANCE_TYPE_PED_IGNORE */
#define GTASAMF_GAME_ACQUAINTANCES_DISLIKE (3) /* ACQUAINTANCE_TYPE_PED_DISLIKE */
#define GTASAMF_GAME_ACQUAINTANCES_HATE (4) /* ACQUAINTANCE_TYPE_PED_HATE */
#define GTASAMF_GAME_ACQUAINTANCES_MAX_NUM_ACQUAINTANCE_TYPES (5) /* MAX_NUM_ACQUAINTANCE_TYPES */
#define GTASAMF_GAME_SET_ACQUAINTANCES_COUNT 6
static const gtasamf_game_entry gtasamf_game_set_acquaintances[6] = {
    {"respect", 0},
    {"like", 1},
    {"ignore", 2},
    {"dislike", 3},
    {"hate", 4},
    {"max_num_acquaintance_types", 5},
};

/* cop_types: kinds of cop */
#define GTASAMF_GAME_COP_TYPES_NORMAL (0) /* COPTYPE_NORMAL */
#define GTASAMF_GAME_COP_TYPES_MOTORCYCLE (1) /* COPTYPE_MOTORCYCLE */
#define GTASAMF_GAME_COP_TYPES_SWAT (2) /* COPTYPE_SWAT */
#define GTASAMF_GAME_COP_TYPES_HELI_SWAT (3) /* COPTYPE_HELI_SWAT */
#define GTASAMF_GAME_COP_TYPES_FBI (4) /* COPTYPE_FBI */
#define GTASAMF_GAME_COP_TYPES_ARMY (5) /* COPTYPE_ARMY */
#define GTASAMF_GAME_COP_TYPES_MIAMIVICE (6) /* COPTYPE_MIAMIVICE */
#define GTASAMF_GAME_COP_TYPES_RURAL (7) /* COPTYPE_RURAL */
#define GTASAMF_GAME_SET_COP_TYPES_COUNT 8
static const gtasamf_game_entry gtasamf_game_set_cop_types[8] = {
    {"normal", 0},
    {"motorcycle", 1},
    {"swat", 2},
    {"heli_swat", 3},
    {"fbi", 4},
    {"army", 5},
    {"miamivice", 6},
    {"rural", 7},
};

/* ped_states: what a ped is doing */
#define GTASAMF_GAME_PED_STATES_NONE (0) /* PED_NONE */
#define GTASAMF_GAME_PED_STATES_IDLE (1) /* PED_IDLE */
#define GTASAMF_GAME_PED_STATES_LOOK_ENTITY (2) /* PED_LOOK_ENTITY */
#define GTASAMF_GAME_PED_STATES_LOOK_HEADING (3) /* PED_LOOK_HEADING */
#define GTASAMF_GAME_PED_STATES_WANDER_RANGE (4) /* PED_WANDER_RANGE */
#define GTASAMF_GAME_PED_STATES_WANDER_PATH (5) /* PED_WANDER_PATH */
#define GTASAMF_GAME_PED_STATES_SEEK_POSITION (6) /* PED_SEEK_POSITION */
#define GTASAMF_GAME_PED_STATES_SEEK_ENTITY (7) /* PED_SEEK_ENTITY */
#define GTASAMF_GAME_PED_STATES_FLEE_POSITION (8) /* PED_FLEE_POSITION */
#define GTASAMF_GAME_PED_STATES_FLEE_ENTITY (9) /* PED_FLEE_ENTITY */
#define GTASAMF_GAME_PED_STATES_PURSUE (10) /* PED_PURSUE */
#define GTASAMF_GAME_PED_STATES_FOLLOW_PATH (11) /* PED_FOLLOW_PATH */
#define GTASAMF_GAME_PED_STATES_SNIPER_MODE (12) /* PED_SNIPER_MODE */
#define GTASAMF_GAME_PED_STATES_ROCKETLAUNCHER_MODE (13) /* PED_ROCKETLAUNCHER_MODE */
#define GTASAMF_GAME_PED_STATES_DUMMY (14) /* PED_DUMMY */
#define GTASAMF_GAME_PED_STATES_PAUSE (15) /* PED_PAUSE */
#define GTASAMF_GAME_PED_STATES_ATTACK (16) /* PED_ATTACK */
#define GTASAMF_GAME_PED_STATES_FIGHT (17) /* PED_FIGHT */
#define GTASAMF_GAME_PED_STATES_FACE_PHONE (18) /* PED_FACE_PHONE */
#define GTASAMF_GAME_PED_STATES_MAKE_PHONECALL (19) /* PED_MAKE_PHONECALL */
#define GTASAMF_GAME_PED_STATES_CHAT (20) /* PED_CHAT */
#define GTASAMF_GAME_PED_STATES_MUG (21) /* PED_MUG */
#define GTASAMF_GAME_PED_STATES_AIMGUN (22) /* PED_AIMGUN */
#define GTASAMF_GAME_PED_STATES_AI_CONTROL (23) /* PED_AI_CONTROL */
#define GTASAMF_GAME_PED_STATES_SEEK_CAR (24) /* PED_SEEK_CAR */
#define GTASAMF_GAME_PED_STATES_SEEK_BOAT_POSITION (25) /* PED_SEEK_BOAT_POSITION */
#define GTASAMF_GAME_PED_STATES_FOLLOW_ROUTE (26) /* PED_FOLLOW_ROUTE */
#define GTASAMF_GAME_PED_STATES_CPR (27) /* PED_CPR */
#define GTASAMF_GAME_PED_STATES_SOLICIT (28) /* PED_SOLICIT */
#define GTASAMF_GAME_PED_STATES_BUY_ICE_CREAM (29) /* PED_BUY_ICE_CREAM */
#define GTASAMF_GAME_PED_STATES_INVESTIGATE_EVENT (30) /* PED_INVESTIGATE_EVENT */
#define GTASAMF_GAME_PED_STATES_EVADE_STEP (31) /* PED_EVADE_STEP */
#define GTASAMF_GAME_PED_STATES_ON_FIRE (32) /* PED_ON_FIRE */
#define GTASAMF_GAME_PED_STATES_SUNBATHE (33) /* PED_SUNBATHE */
#define GTASAMF_GAME_PED_STATES_FLASH (34) /* PED_FLASH */
#define GTASAMF_GAME_PED_STATES_JOG (35) /* PED_JOG */
#define GTASAMF_GAME_PED_STATES_ANSWER_MOBILE (36) /* PED_ANSWER_MOBILE */
#define GTASAMF_GAME_PED_STATES_HANG_OUT (37) /* PED_HANG_OUT */
#define GTASAMF_GAME_PED_STATES_STATES_NO_AI (38) /* PED_STATES_NO_AI */
#define GTASAMF_GAME_PED_STATES_ABSEIL_FROM_HELI (39) /* PED_ABSEIL_FROM_HELI */
#define GTASAMF_GAME_PED_STATES_SIT (40) /* PED_SIT */
#define GTASAMF_GAME_PED_STATES_JUMP (41) /* PED_JUMP */
#define GTASAMF_GAME_PED_STATES_FALL (42) /* PED_FALL */
#define GTASAMF_GAME_PED_STATES_GETUP (43) /* PED_GETUP */
#define GTASAMF_GAME_PED_STATES_STAGGER (44) /* PED_STAGGER */
#define GTASAMF_GAME_PED_STATES_EVADE_DIVE (45) /* PED_EVADE_DIVE */
#define GTASAMF_GAME_PED_STATES_STATES_CAN_SHOOT (46) /* PED_STATES_CAN_SHOOT */
#define GTASAMF_GAME_PED_STATES_ENTER_TRAIN (47) /* PED_ENTER_TRAIN */
#define GTASAMF_GAME_PED_STATES_EXIT_TRAIN (48) /* PED_EXIT_TRAIN */
#define GTASAMF_GAME_PED_STATES_ARREST_PLAYER (49) /* PED_ARREST_PLAYER */
#define GTASAMF_GAME_PED_STATES_DRIVING (50) /* PED_DRIVING */
#define GTASAMF_GAME_PED_STATES_PASSENGER (51) /* PED_PASSENGER */
#define GTASAMF_GAME_PED_STATES_TAXI_PASSENGER (52) /* PED_TAXI_PASSENGER */
#define GTASAMF_GAME_PED_STATES_OPEN_DOOR (53) /* PED_OPEN_DOOR */
#define GTASAMF_GAME_PED_STATES_DIE (54) /* PED_DIE */
#define GTASAMF_GAME_PED_STATES_DEAD (55) /* PED_DEAD */
#define GTASAMF_GAME_PED_STATES_DIE_BY_STEALTH (56) /* PED_DIE_BY_STEALTH */
#define GTASAMF_GAME_PED_STATES_CARJACK (57) /* PED_CARJACK */
#define GTASAMF_GAME_PED_STATES_DRAGGED_FROM_CAR (58) /* PED_DRAGGED_FROM_CAR */
#define GTASAMF_GAME_PED_STATES_ENTER_CAR (59) /* PED_ENTER_CAR */
#define GTASAMF_GAME_PED_STATES_STEAL_CAR (60) /* PED_STEAL_CAR */
#define GTASAMF_GAME_PED_STATES_EXIT_CAR (61) /* PED_EXIT_CAR */
#define GTASAMF_GAME_PED_STATES_HANDS_UP (62) /* PED_HANDS_UP */
#define GTASAMF_GAME_PED_STATES_ARRESTED (63) /* PED_ARRESTED */
#define GTASAMF_GAME_PED_STATES_DEPLOY_STINGER (64) /* PED_DEPLOY_STINGER */
#define GTASAMF_GAME_PED_STATES_NUM_STATES (65) /* PED_NUM_STATES */
#define GTASAMF_GAME_SET_PED_STATES_COUNT 66
static const gtasamf_game_entry gtasamf_game_set_ped_states[66] = {
    {"none", 0},
    {"idle", 1},
    {"look_entity", 2},
    {"look_heading", 3},
    {"wander_range", 4},
    {"wander_path", 5},
    {"seek_position", 6},
    {"seek_entity", 7},
    {"flee_position", 8},
    {"flee_entity", 9},
    {"pursue", 10},
    {"follow_path", 11},
    {"sniper_mode", 12},
    {"rocketlauncher_mode", 13},
    {"dummy", 14},
    {"pause", 15},
    {"attack", 16},
    {"fight", 17},
    {"face_phone", 18},
    {"make_phonecall", 19},
    {"chat", 20},
    {"mug", 21},
    {"aimgun", 22},
    {"ai_control", 23},
    {"seek_car", 24},
    {"seek_boat_position", 25},
    {"follow_route", 26},
    {"cpr", 27},
    {"solicit", 28},
    {"buy_ice_cream", 29},
    {"investigate_event", 30},
    {"evade_step", 31},
    {"on_fire", 32},
    {"sunbathe", 33},
    {"flash", 34},
    {"jog", 35},
    {"answer_mobile", 36},
    {"hang_out", 37},
    {"states_no_ai", 38},
    {"abseil_from_heli", 39},
    {"sit", 40},
    {"jump", 41},
    {"fall", 42},
    {"getup", 43},
    {"stagger", 44},
    {"evade_dive", 45},
    {"states_can_shoot", 46},
    {"enter_train", 47},
    {"exit_train", 48},
    {"arrest_player", 49},
    {"driving", 50},
    {"passenger", 51},
    {"taxi_passenger", 52},
    {"open_door", 53},
    {"die", 54},
    {"dead", 55},
    {"die_by_stealth", 56},
    {"carjack", 57},
    {"dragged_from_car", 58},
    {"enter_car", 59},
    {"steal_car", 60},
    {"exit_car", 61},
    {"hands_up", 62},
    {"arrested", 63},
    {"deploy_stinger", 64},
    {"num_states", 65},
};

/* move_states: how a ped is moving */
#define GTASAMF_GAME_MOVE_STATES_NONE (0) /* PEDMOVE_NONE */
#define GTASAMF_GAME_MOVE_STATES_STILL (1) /* PEDMOVE_STILL */
#define GTASAMF_GAME_MOVE_STATES_TURN_L (2) /* PEDMOVE_TURN_L */
#define GTASAMF_GAME_MOVE_STATES_TURN_R (3) /* PEDMOVE_TURN_R */
#define GTASAMF_GAME_MOVE_STATES_WALK (4) /* PEDMOVE_WALK */
#define GTASAMF_GAME_MOVE_STATES_JOG (5) /* PEDMOVE_JOG */
#define GTASAMF_GAME_MOVE_STATES_RUN (6) /* PEDMOVE_RUN */
#define GTASAMF_GAME_MOVE_STATES_SPRINT (7) /* PEDMOVE_SPRINT */
#define GTASAMF_GAME_SET_MOVE_STATES_COUNT 8
static const gtasamf_game_entry gtasamf_game_set_move_states[8] = {
    {"none", 0},
    {"still", 1},
    {"turn_l", 2},
    {"turn_r", 3},
    {"walk", 4},
    {"jog", 5},
    {"run", 6},
    {"sprint", 7},
};

/* melee_combos: fighting styles and their combos */
#define GTASAMF_GAME_MELEE_COMBOS_IDLE (0) /* MCOMBO_IDLE */
#define GTASAMF_GAME_MELEE_COMBOS_MOVE_ (1) /* MCOMBO_MOVE */
#define GTASAMF_GAME_MELEE_COMBOS_BLOCK (2) /* MCOMBO_BLOCK */
#define GTASAMF_GAME_MELEE_COMBOS_END_ (3) /* MCOMBO_END */
#define GTASAMF_GAME_MELEE_COMBOS_UNARMED_1 (4) /* MCOMBO_UNARMED_1 */
#define GTASAMF_GAME_MELEE_COMBOS_UNARMED_2 (5) /* MCOMBO_UNARMED_2 */
#define GTASAMF_GAME_MELEE_COMBOS_UNARMED_3 (6) /* MCOMBO_UNARMED_3 */
#define GTASAMF_GAME_MELEE_COMBOS_UNARMED_4 (7) /* MCOMBO_UNARMED_4 */
#define GTASAMF_GAME_MELEE_COMBOS_BBALLBAT (8) /* MCOMBO_BBALLBAT */
#define GTASAMF_GAME_MELEE_COMBOS_KNIFE (9) /* MCOMBO_KNIFE */
#define GTASAMF_GAME_MELEE_COMBOS_GOLFCLUB (10) /* MCOMBO_GOLFCLUB */
#define GTASAMF_GAME_MELEE_COMBOS_SWORD (11) /* MCOMBO_SWORD */
#define GTASAMF_GAME_MELEE_COMBOS_CHAINSAW (12) /* MCOMBO_CHAINSAW */
#define GTASAMF_GAME_MELEE_COMBOS_DILDO (13) /* MCOMBO_DILDO */
#define GTASAMF_GAME_MELEE_COMBOS_FLOWERS (14) /* MCOMBO_FLOWERS */
#define GTASAMF_GAME_MELEE_COMBOS_KICK_STD (15) /* MCOMBO_KICK_STD */
#define GTASAMF_GAME_MELEE_COMBOS_PISTOL_WHIP (16) /* MCOMBO_PISTOL_WHIP */
#define GTASAMF_GAME_MELEE_COMBOS_NUM (17) /* MCOMBO_NUM */
#define GTASAMF_GAME_SET_MELEE_COMBOS_COUNT 18
static const gtasamf_game_entry gtasamf_game_set_melee_combos[18] = {
    {"idle", 0},
    {"move_", 1},
    {"block", 2},
    {"end_", 3},
    {"unarmed_1", 4},
    {"unarmed_2", 5},
    {"unarmed_3", 6},
    {"unarmed_4", 7},
    {"bballbat", 8},
    {"knife", 9},
    {"golfclub", 10},
    {"sword", 11},
    {"chainsaw", 12},
    {"dildo", 13},
    {"flowers", 14},
    {"kick_std", 15},
    {"pistol_whip", 16},
    {"num", 17},
};

/* driveby_styles: drive-by styles */
#define GTASAMF_GAME_DRIVEBY_STYLES_FIXED_LHS (0) /* DRIVEBY_FIXED_LHS */
#define GTASAMF_GAME_DRIVEBY_STYLES_FIXED_RHS (1) /* DRIVEBY_FIXED_RHS */
#define GTASAMF_GAME_DRIVEBY_STYLES_START_FROM_LHS (2) /* DRIVEBY_START_FROM_LHS */
#define GTASAMF_GAME_DRIVEBY_STYLES_START_FROM_RHS (3) /* DRIVEBY_START_FROM_RHS */
#define GTASAMF_GAME_DRIVEBY_STYLES_AI_SIDE (4) /* DRIVEBY_AI_SIDE */
#define GTASAMF_GAME_DRIVEBY_STYLES_FIXED_FWD (5) /* DRIVEBY_FIXED_FWD */
#define GTASAMF_GAME_DRIVEBY_STYLES_FIXED_BAK (6) /* DRIVEBY_FIXED_BAK */
#define GTASAMF_GAME_DRIVEBY_STYLES_AI_FWD_BAK (7) /* DRIVEBY_AI_FWD_BAK */
#define GTASAMF_GAME_DRIVEBY_STYLES_AI_ALL_DIRN (8) /* DRIVEBY_AI_ALL_DIRN */
#define GTASAMF_GAME_SET_DRIVEBY_STYLES_COUNT 9
static const gtasamf_game_entry gtasamf_game_set_driveby_styles[9] = {
    {"fixed_lhs", 0},
    {"fixed_rhs", 1},
    {"start_from_lhs", 2},
    {"start_from_rhs", 3},
    {"ai_side", 4},
    {"fixed_fwd", 5},
    {"fixed_bak", 6},
    {"ai_fwd_bak", 7},
    {"ai_all_dirn", 8},
};

/* clothes_models: the player's clothes slots (models) */
#define GTASAMF_GAME_CLOTHES_MODELS_SHIRT (0) /* CLOTHES_SHIRT */
#define GTASAMF_GAME_CLOTHES_MODELS_HEAD (1) /* CLOTHES_HEAD */
#define GTASAMF_GAME_CLOTHES_MODELS_HANDS (2) /* CLOTHES_HANDS */
#define GTASAMF_GAME_CLOTHES_MODELS_TROUSERS (3) /* CLOTHES_TROUSERS */
#define GTASAMF_GAME_CLOTHES_MODELS_SHOES (4) /* CLOTHES_SHOES */
#define GTASAMF_GAME_CLOTHES_MODELS_NECKLACE (5) /* CLOTHES_NECKLACE */
#define GTASAMF_GAME_CLOTHES_MODELS_WATCH (6) /* CLOTHES_WATCH */
#define GTASAMF_GAME_CLOTHES_MODELS_GLASSES (7) /* CLOTHES_GLASSES */
#define GTASAMF_GAME_CLOTHES_MODELS_HAT (8) /* CLOTHES_HAT */
#define GTASAMF_GAME_CLOTHES_MODELS_EXTRA1 (9) /* CLOTHES_EXTRA1 */
#define GTASAMF_GAME_CLOTHES_MODELS_MAX_MODELS (10) /* CLOTHES_MAX_MODELS */
#define GTASAMF_GAME_SET_CLOTHES_MODELS_COUNT 11
static const gtasamf_game_entry gtasamf_game_set_clothes_models[11] = {
    {"shirt", 0},
    {"head", 1},
    {"hands", 2},
    {"trousers", 3},
    {"shoes", 4},
    {"necklace", 5},
    {"watch", 6},
    {"glasses", 7},
    {"hat", 8},
    {"extra1", 9},
    {"max_models", 10},
};

/* clothes_textures: the player's clothes slots (textures) */
#define GTASAMF_GAME_CLOTHES_TEXTURES_SHIRT (0) /* CLOTHES_TEX_SHIRT */
#define GTASAMF_GAME_CLOTHES_TEXTURES_HEAD (1) /* CLOTHES_TEX_HEAD */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TROUSERS (2) /* CLOTHES_TEX_TROUSERS */
#define GTASAMF_GAME_CLOTHES_TEXTURES_SHOES (3) /* CLOTHES_TEX_SHOES */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS1 (4) /* CLOTHES_TEX_TATTOOS1 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS2 (5) /* CLOTHES_TEX_TATTOOS2 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS3 (6) /* CLOTHES_TEX_TATTOOS3 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS4 (7) /* CLOTHES_TEX_TATTOOS4 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS5 (8) /* CLOTHES_TEX_TATTOOS5 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS6 (9) /* CLOTHES_TEX_TATTOOS6 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS7 (10) /* CLOTHES_TEX_TATTOOS7 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS8 (11) /* CLOTHES_TEX_TATTOOS8 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_TATTOOS9 (12) /* CLOTHES_TEX_TATTOOS9 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_NECKLACE (13) /* CLOTHES_TEX_NECKLACE */
#define GTASAMF_GAME_CLOTHES_TEXTURES_WATCH (14) /* CLOTHES_TEX_WATCH */
#define GTASAMF_GAME_CLOTHES_TEXTURES_GLASSES (15) /* CLOTHES_TEX_GLASSES */
#define GTASAMF_GAME_CLOTHES_TEXTURES_HAT (16) /* CLOTHES_TEX_HAT */
#define GTASAMF_GAME_CLOTHES_TEXTURES_EXTRA1 (17) /* CLOTHES_TEX_EXTRA1 */
#define GTASAMF_GAME_CLOTHES_TEXTURES_CLOTHES_MAX_TEXTURES (18) /* CLOTHES_MAX_TEXTURES */
#define GTASAMF_GAME_SET_CLOTHES_TEXTURES_COUNT 19
static const gtasamf_game_entry gtasamf_game_set_clothes_textures[19] = {
    {"shirt", 0},
    {"head", 1},
    {"trousers", 2},
    {"shoes", 3},
    {"tattoos1", 4},
    {"tattoos2", 5},
    {"tattoos3", 6},
    {"tattoos4", 7},
    {"tattoos5", 8},
    {"tattoos6", 9},
    {"tattoos7", 10},
    {"tattoos8", 11},
    {"tattoos9", 12},
    {"necklace", 13},
    {"watch", 14},
    {"glasses", 15},
    {"hat", 16},
    {"extra1", 17},
    {"clothes_max_textures", 18},
};

/* clothes_rules: how clothes replace each other */
#define GTASAMF_GAME_CLOTHES_RULES_CUTSCENE_REPLACE (0) /* CUTSCENE_REPLACE */
#define GTASAMF_GAME_CLOTHES_RULES_CLOTHES_REPLACE (1) /* CLOTHES_REPLACE */
#define GTASAMF_GAME_CLOTHES_RULES_CLOTHES_TEXTURE (2) /* CLOTHES_TEXTURE */
#define GTASAMF_GAME_CLOTHES_RULES_HIDE_CLOTHES (3) /* HIDE_CLOTHES */
#define GTASAMF_GAME_CLOTHES_RULES_IGNORE_REMOVE (4) /* IGNORE_REMOVE */
#define GTASAMF_GAME_CLOTHES_RULES_IGNORE_ADD (5) /* IGNORE_ADD */
#define GTASAMF_GAME_CLOTHES_RULES_EXCLUSIVE_REMOVE (6) /* EXCLUSIVE_REMOVE */
#define GTASAMF_GAME_CLOTHES_RULES_EXCLUSIVE_ADD (7) /* EXCLUSIVE_ADD */
#define GTASAMF_GAME_SET_CLOTHES_RULES_COUNT 8
static const gtasamf_game_entry gtasamf_game_set_clothes_rules[8] = {
    {"cutscene_replace", 0},
    {"clothes_replace", 1},
    {"clothes_texture", 2},
    {"hide_clothes", 3},
    {"ignore_remove", 4},
    {"ignore_add", 5},
    {"exclusive_remove", 6},
    {"exclusive_add", 7},
};

/* ped_pieces: the parts of a ped a hit can land on */
#define GTASAMF_GAME_PED_PIECES_LEG (0) /* PED_COL_SPHERE_LEG */
#define GTASAMF_GAME_PED_PIECES_MID (1) /* PED_COL_SPHERE_MID */
#define GTASAMF_GAME_PED_PIECES_HEAD (2) /* PED_COL_SPHERE_HEAD */
#define GTASAMF_GAME_PED_PIECES_PED_SPHERE_CHEST (3) /* PED_SPHERE_CHEST */
#define GTASAMF_GAME_PED_PIECES_PED_SPHERE_MIDSECTION (4) /* PED_SPHERE_MIDSECTION */
#define GTASAMF_GAME_PED_PIECES_PED_SPHERE_UPPERARM_L (5) /* PED_SPHERE_UPPERARM_L */
#define GTASAMF_GAME_PED_PIECES_PED_SPHERE_UPPERARM_R (6) /* PED_SPHERE_UPPERARM_R */
#define GTASAMF_GAME_PED_PIECES_PED_SPHERE_LEG_L (7) /* PED_SPHERE_LEG_L */
#define GTASAMF_GAME_PED_PIECES_PED_SPHERE_LEG_R (8) /* PED_SPHERE_LEG_R */
#define GTASAMF_GAME_PED_PIECES_PED_SPHERE_HEAD (9) /* PED_SPHERE_HEAD */
#define GTASAMF_GAME_SET_PED_PIECES_COUNT 10
static const gtasamf_game_entry gtasamf_game_set_ped_pieces[10] = {
    {"leg", 0},
    {"mid", 1},
    {"head", 2},
    {"ped_sphere_chest", 3},
    {"ped_sphere_midsection", 4},
    {"ped_sphere_upperarm_l", 5},
    {"ped_sphere_upperarm_r", 6},
    {"ped_sphere_leg_l", 7},
    {"ped_sphere_leg_r", 8},
    {"ped_sphere_head", 9},
};

/* stats: stat IDs (floats from 0, integers from first_int_stat), as the stats menu and scripts number them */
#define GTASAMF_GAME_STATS_PROGRESS_MADE (0) /* PROGRESS_MADE */
#define GTASAMF_GAME_STATS_TOTAL_PROGRESS (1) /* TOTAL_PROGRESS */
#define GTASAMF_GAME_STATS_LONGEST_BASKETBALL (2) /* LONGEST_BASKETBALL */
#define GTASAMF_GAME_STATS_DIST_FOOT (3) /* DIST_FOOT */
#define GTASAMF_GAME_STATS_DIST_CAR (4) /* DIST_CAR */
#define GTASAMF_GAME_STATS_DIST_BIKE (5) /* DIST_BIKE */
#define GTASAMF_GAME_STATS_DIST_BOAT (6) /* DIST_BOAT */
#define GTASAMF_GAME_STATS_DIST_GOLF_CART (7) /* DIST_GOLF_CART */
#define GTASAMF_GAME_STATS_DIST_HELICOPTOR (8) /* DIST_HELICOPTOR */
#define GTASAMF_GAME_STATS_DIST_PLANE (9) /* DIST_PLANE */
#define GTASAMF_GAME_STATS_LONGEST_WHEELIE_DIST (10) /* LONGEST_WHEELIE_DIST */
#define GTASAMF_GAME_STATS_LONGEST_STOPPIE_DIST (11) /* LONGEST_STOPPIE_DIST */
#define GTASAMF_GAME_STATS_LONGEST_2WHEEL_DIST (12) /* LONGEST_2WHEEL_DIST */
#define GTASAMF_GAME_STATS_WEAPON_BUDGET (13) /* WEAPON_BUDGET */
#define GTASAMF_GAME_STATS_FASHION_BUDGET (14) /* FASHION_BUDGET */
#define GTASAMF_GAME_STATS_PROPERTY_BUDGET (15) /* PROPERTY_BUDGET */
#define GTASAMF_GAME_STATS_SPRAYING_BUDGET (16) /* SPRAYING_BUDGET */
#define GTASAMF_GAME_STATS_LONGEST_WHEELIE_TIME (17) /* LONGEST_WHEELIE_TIME */
#define GTASAMF_GAME_STATS_LONGEST_STOPPIE_TIME (18) /* LONGEST_STOPPIE_TIME */
#define GTASAMF_GAME_STATS_LONGEST_2WHEEL_TIME (19) /* LONGEST_2WHEEL_TIME */
#define GTASAMF_GAME_STATS_FOOD_BUDGET (20) /* FOOD_BUDGET */
#define GTASAMF_GAME_STATS_FAT (21) /* FAT */
#define GTASAMF_GAME_STATS_STAMINA (22) /* STAMINA */
#define GTASAMF_GAME_STATS_BODY_MUSCLE (23) /* BODY_MUSCLE */
#define GTASAMF_GAME_STATS_MAX_HEALTH (24) /* MAX_HEALTH */
#define GTASAMF_GAME_STATS_SEX_APPEAL (25) /* SEX_APPEAL */
#define GTASAMF_GAME_STATS_DIST_SWIMMING (26) /* DIST_SWIMMING */
#define GTASAMF_GAME_STATS_DIST_CYCLE (27) /* DIST_CYCLE */
#define GTASAMF_GAME_STATS_DIST_TREADMILL (28) /* DIST_TREADMILL */
#define GTASAMF_GAME_STATS_DIST_EXCERSISE_BIKE (29) /* DIST_EXCERSISE_BIKE */
#define GTASAMF_GAME_STATS_TATTOO_BUDGET (30) /* TATTOO_BUDGET */
#define GTASAMF_GAME_STATS_HAIRDRESSING_BUDGET (31) /* HAIRDRESSING_BUDGET */
#define GTASAMF_GAME_STATS_NOT_USED_FLOAT_6 (32) /* NOT_USED_FLOAT_6 */
#define GTASAMF_GAME_STATS_PROSTITUTE_BUDGET (33) /* PROSTITUTE_BUDGET */
#define GTASAMF_GAME_STATS_NOT_USED_FLOAT_2 (34) /* NOT_USED_FLOAT_2 */
#define GTASAMF_GAME_STATS_MONEY_SPENT_GAMBLING (35) /* MONEY_SPENT_GAMBLING */
#define GTASAMF_GAME_STATS_MONEY_MADE_PIMPING (36) /* MONEY_MADE_PIMPING */
#define GTASAMF_GAME_STATS_MONEY_WON_GAMBLING (37) /* MONEY_WON_GAMBLING */
#define GTASAMF_GAME_STATS_BIGGEST_GAMBLING_WIN (38) /* BIGGEST_GAMBLING_WIN */
#define GTASAMF_GAME_STATS_BIGGEST_GAMBLING_LOSS (39) /* BIGGEST_GAMBLING_LOSS */
#define GTASAMF_GAME_STATS_LARGEST_BURGLARY_SWAG (40) /* LARGEST_BURGLARY_SWAG */
#define GTASAMF_GAME_STATS_MONEY_MADE_BURGLARY (41) /* MONEY_MADE_BURGLARY */
#define GTASAMF_GAME_STATS_NOT_USED_FLOAT_3 (42) /* NOT_USED_FLOAT_3 */
#define GTASAMF_GAME_STATS_NOT_USED_FLOAT_4 (43) /* NOT_USED_FLOAT_4 */
#define GTASAMF_GAME_STATS_LONGEST_TREADMILL_TIME (44) /* LONGEST_TREADMILL_TIME */
#define GTASAMF_GAME_STATS_LONGEST_EXCERSISE_BIKE_TIME (45) /* LONGEST_EXCERSISE_BIKE_TIME */
#define GTASAMF_GAME_STATS_HEAVIEST_WEIGHT_BENCH_PRESS (46) /* HEAVIEST_WEIGHT_BENCH_PRESS */
#define GTASAMF_GAME_STATS_HEAVIEST_WEIGHT_DUMBELLS (47) /* HEAVIEST_WEIGHT_DUMBELLS */
#define GTASAMF_GAME_STATS_BEST_TIME_HOTRING (48) /* BEST_TIME_HOTRING */
#define GTASAMF_GAME_STATS_BEST_TIME_BMX (49) /* BEST_TIME_BMX */
#define GTASAMF_GAME_STATS_NOT_USED_INT_11 (50) /* NOT_USED_INT_11 */
#define GTASAMF_GAME_STATS_LONGEST_CHASE_TIME (51) /* LONGEST_CHASE_TIME */
#define GTASAMF_GAME_STATS_LAST_CHASE_TIME (52) /* LAST_CHASE_TIME */
#define GTASAMF_GAME_STATS_WAGE_BILL (53) /* WAGE_BILL */
#define GTASAMF_GAME_STATS_STRIP_CLUB_BUDGET (54) /* STRIP_CLUB_BUDGET */
#define GTASAMF_GAME_STATS_CAR_MOD_BUDGET (55) /* CAR_MOD_BUDGET */
#define GTASAMF_GAME_STATS_TIME_SPENT_SHOPPING (56) /* TIME_SPENT_SHOPPING */
#define GTASAMF_GAME_STATS_NOT_USED_INT_1 (57) /* NOT_USED_INT_1 */
#define GTASAMF_GAME_STATS_NOT_USED_INT_3 (58) /* NOT_USED_INT_3 */
#define GTASAMF_GAME_STATS_NOT_USED_INT_4 (59) /* NOT_USED_INT_4 */
#define GTASAMF_GAME_STATS_NOT_USED_INT_19 (60) /* NOT_USED_INT_19 */
#define GTASAMF_GAME_STATS_NOT_USED_INT_5 (61) /* NOT_USED_INT_5 */
#define GTASAMF_GAME_STATS_TOTAL_SHOPPING_BUDGET (62) /* TOTAL_SHOPPING_BUDGET */
#define GTASAMF_GAME_STATS_TIME_SPENT_UNDERWATER (63) /* TIME_SPENT_UNDERWATER */
#define GTASAMF_GAME_STATS_RESPECT_TOTAL (64) /* RESPECT_TOTAL */
#define GTASAMF_GAME_STATS_RESPECT_GIRLFRIEND (65) /* RESPECT_GIRLFRIEND */
#define GTASAMF_GAME_STATS_RESPECT_CLOTHES (66) /* RESPECT_CLOTHES */
#define GTASAMF_GAME_STATS_RESPECT_FITNESS (67) /* RESPECT_FITNESS */
#define GTASAMF_GAME_STATS_RESPECT (68) /* RESPECT */
#define GTASAMF_GAME_STATS_WEAPONTYPE_PISTOL_SKILL (69) /* WEAPONTYPE_PISTOL_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_PISTOL_SILENCED_SKILL (70) /* WEAPONTYPE_PISTOL_SILENCED_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_DESERT_EAGLE_SKILL (71) /* WEAPONTYPE_DESERT_EAGLE_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_SHOTGUN_SKILL (72) /* WEAPONTYPE_SHOTGUN_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL (73) /* WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_SPAS12_SHOTGUN_SKILL (74) /* WEAPONTYPE_SPAS12_SHOTGUN_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_MICRO_UZI_SKILL (75) /* WEAPONTYPE_MICRO_UZI_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_MP5_SKILL (76) /* WEAPONTYPE_MP5_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_AK47_SKILL (77) /* WEAPONTYPE_AK47_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_M4_SKILL (78) /* WEAPONTYPE_M4_SKILL */
#define GTASAMF_GAME_STATS_WEAPONTYPE_SNIPERRIFLE_SKILL (79) /* WEAPONTYPE_SNIPERRIFLE_SKILL */
#define GTASAMF_GAME_STATS_SEX_APPEAL_CLOTHES (80) /* SEX_APPEAL_CLOTHES */
#define GTASAMF_GAME_STATS_GAMBLING (81) /* GAMBLING */
#define GTASAMF_GAME_STATS_MAX_FLOAT_STATS (82) /* MAX_FLOAT_STATS */
#define GTASAMF_GAME_STATS_PEOPLE_KILLED_BY_OTHERS (120) /* PEOPLE_KILLED_BY_OTHERS */
#define GTASAMF_GAME_STATS_PEOPLE_KILLED_BY_PLAYER (121) /* PEOPLE_KILLED_BY_PLAYER */
#define GTASAMF_GAME_STATS_CARS_DESTROYED (122) /* CARS_DESTROYED */
#define GTASAMF_GAME_STATS_BOATS_DESTROYED (123) /* BOATS_DESTROYED */
#define GTASAMF_GAME_STATS_HELICOPTORS_DESTROYED (124) /* HELICOPTORS_DESTROYED */
#define GTASAMF_GAME_STATS_PROPERTY_DESTROYED (125) /* PROPERTY_DESTROYED */
#define GTASAMF_GAME_STATS_ROUNDS_FIRED (126) /* ROUNDS_FIRED */
#define GTASAMF_GAME_STATS_EXPLOSIVES_USED (127) /* EXPLOSIVES_USED */
#define GTASAMF_GAME_STATS_BULLETS_HIT (128) /* BULLETS_HIT */
#define GTASAMF_GAME_STATS_TYRES_POPPED (129) /* TYRES_POPPED */
#define GTASAMF_GAME_STATS_HEADS_POPPED (130) /* HEADS_POPPED */
#define GTASAMF_GAME_STATS_WANTED_STARS_ATTAINED (131) /* WANTED_STARS_ATTAINED */
#define GTASAMF_GAME_STATS_WANTED_STARS_EVADED (132) /* WANTED_STARS_EVADED */
#define GTASAMF_GAME_STATS_TIMES_ARRESTED (133) /* TIMES_ARRESTED */
#define GTASAMF_GAME_STATS_DAYS_PASSED (134) /* DAYS_PASSED */
#define GTASAMF_GAME_STATS_TIMES_DIED (135) /* TIMES_DIED */
#define GTASAMF_GAME_STATS_TIMES_SAVED (136) /* TIMES_SAVED */
#define GTASAMF_GAME_STATS_TIMES_CHEATED (137) /* TIMES_CHEATED */
#define GTASAMF_GAME_STATS_SPRAYINGS (138) /* SPRAYINGS */
#define GTASAMF_GAME_STATS_MAX_JUMP_DISTANCE (139) /* MAX_JUMP_DISTANCE */
#define GTASAMF_GAME_STATS_MAX_JUMP_HEIGHT (140) /* MAX_JUMP_HEIGHT */
#define GTASAMF_GAME_STATS_MAX_JUMP_FLIPS (141) /* MAX_JUMP_FLIPS */
#define GTASAMF_GAME_STATS_MAX_JUMP_SPINS (142) /* MAX_JUMP_SPINS */
#define GTASAMF_GAME_STATS_BEST_STUNT (143) /* BEST_STUNT */
#define GTASAMF_GAME_STATS_UNIQUE_JUMPS_FOUND (144) /* UNIQUE_JUMPS_FOUND */
#define GTASAMF_GAME_STATS_UNIQUE_JUMPS_DONE (145) /* UNIQUE_JUMPS_DONE */
#define GTASAMF_GAME_STATS_MISSIONS_ATTEMPTED (146) /* MISSIONS_ATTEMPTED */
#define GTASAMF_GAME_STATS_MISSIONS_PASSED (147) /* MISSIONS_PASSED */
#define GTASAMF_GAME_STATS_TOTAL_MISSIONS (148) /* TOTAL_MISSIONS */
#define GTASAMF_GAME_STATS_TAXI_MONEY_MADE (149) /* TAXI_MONEY_MADE */
#define GTASAMF_GAME_STATS_PASSENGERS_DELIVERED_IN_TAXI (150) /* PASSENGERS_DELIVERED_IN_TAXI */
#define GTASAMF_GAME_STATS_LIVES_SAVED (151) /* LIVES_SAVED */
#define GTASAMF_GAME_STATS_CRIMINALS_CAUGHT (152) /* CRIMINALS_CAUGHT */
#define GTASAMF_GAME_STATS_FIRES_EXTINGUISHED (153) /* FIRES_EXTINGUISHED */
#define GTASAMF_GAME_STATS_PIZZAS_DELIVERED (154) /* PIZZAS_DELIVERED */
#define GTASAMF_GAME_STATS_ASSASSINATIONS (155) /* ASSASSINATIONS */
#define GTASAMF_GAME_STATS_LATEST_DANCE_SCORE (156) /* LATEST_DANCE_SCORE */
#define GTASAMF_GAME_STATS_VIGILANTE_LEVEL (157) /* VIGILANTE_LEVEL */
#define GTASAMF_GAME_STATS_AMBULANCE_LEVEL (158) /* AMBULANCE_LEVEL */
#define GTASAMF_GAME_STATS_FIREFIGHTER_LEVEL (159) /* FIREFIGHTER_LEVEL */
#define GTASAMF_GAME_STATS_DRIVING_SKILL (160) /* DRIVING_SKILL */
#define GTASAMF_GAME_STATS_TRUCK_MISSIONS_PASSED (161) /* TRUCK_MISSIONS_PASSED */
#define GTASAMF_GAME_STATS_TRUCK_MONEY_MADE (162) /* TRUCK_MONEY_MADE */
#define GTASAMF_GAME_STATS_RECRUITED_GANG_MEMBERS_KILLED (163) /* RECRUITED_GANG_MEMBERS_KILLED */
#define GTASAMF_GAME_STATS_ARMOUR (164) /* ARMOUR */
#define GTASAMF_GAME_STATS_ENERGY (165) /* ENERGY */
#define GTASAMF_GAME_STATS_PHOTOS_TAKEN (166) /* PHOTOS_TAKEN */
#define GTASAMF_GAME_STATS_KILL_FRENZIES_ATTEMPTED (167) /* KILL_FRENZIES_ATTEMPTED */
#define GTASAMF_GAME_STATS_KILL_FRENZIES_PASSED (168) /* KILL_FRENZIES_PASSED */
#define GTASAMF_GAME_STATS_FLIGHT_TIME (169) /* FLIGHT_TIME */
#define GTASAMF_GAME_STATS_TIMES_DROWNED (170) /* TIMES_DROWNED */
#define GTASAMF_GAME_STATS_NUM_GIRLS_PIMPED (171) /* NUM_GIRLS_PIMPED */
#define GTASAMF_GAME_STATS_BEST_POSITION_HOTRING (172) /* BEST_POSITION_HOTRING */
#define GTASAMF_GAME_STATS_FLIGHT_TIME_JETPACK (173) /* FLIGHT_TIME_JETPACK */
#define GTASAMF_GAME_STATS_SHOOTING_RANGE_SCORE (174) /* SHOOTING_RANGE_SCORE */
#define GTASAMF_GAME_STATS_VALET_CARS_PARKED (175) /* VALET_CARS_PARKED */
#define GTASAMF_GAME_STATS_KILLS_SINCE_LAST_CHECKPOINT (176) /* KILLS_SINCE_LAST_CHECKPOINT */
#define GTASAMF_GAME_STATS_TOTAL_LEGITIMATE_KILLS (177) /* TOTAL_LEGITIMATE_KILLS */
#define GTASAMF_GAME_STATS_BLOODRING_KILLS (178) /* BLOODRING_KILLS */
#define GTASAMF_GAME_STATS_BLOODRING_TIME (179) /* BLOODRING_TIME */
#define GTASAMF_GAME_STATS_NO_MORE_HURRICANES (180) /* NO_MORE_HURRICANES */
#define GTASAMF_GAME_STATS_CITIES_PASSED (181) /* CITIES_PASSED */
#define GTASAMF_GAME_STATS_POLICE_BRIBES (182) /* POLICE_BRIBES */
#define GTASAMF_GAME_STATS_CARS_STOLEN (183) /* CARS_STOLEN */
#define GTASAMF_GAME_STATS_CURRENT_GIRLFRIENDS (184) /* CURRENT_GIRLFRIENDS */
#define GTASAMF_GAME_STATS_BAD_DATES (185) /* BAD_DATES */
#define GTASAMF_GAME_STATS_GIRLS_DATED (186) /* GIRLS_DATED */
#define GTASAMF_GAME_STATS_TIMES_SCORED_WITH_GIRL (187) /* TIMES_SCORED_WITH_GIRL */
#define GTASAMF_GAME_STATS_DATES (188) /* DATES */
#define GTASAMF_GAME_STATS_GIRLS_DUMPED (189) /* GIRLS_DUMPED */
#define GTASAMF_GAME_STATS_TIMES_VISITED_PROSTITUTE (190) /* TIMES_VISITED_PROSTITUTE */
#define GTASAMF_GAME_STATS_HOUSES_BURGLED (191) /* HOUSES_BURGLED */
#define GTASAMF_GAME_STATS_SAFES_CRACKED (192) /* SAFES_CRACKED */
#define GTASAMF_GAME_STATS_NOT_USED_INT_2 (193) /* NOT_USED_INT_2 */
#define GTASAMF_GAME_STATS_STOLEN_ITEMS_SOLD (194) /* STOLEN_ITEMS_SOLD */
#define GTASAMF_GAME_STATS_EIGHT_BALLS_IN_POOL (195) /* EIGHT_BALLS_IN_POOL */
#define GTASAMF_GAME_STATS_WINS_IN_POOL (196) /* WINS_IN_POOL */
#define GTASAMF_GAME_STATS_LOSSES_IN_POOL (197) /* LOSSES_IN_POOL */
#define GTASAMF_GAME_STATS_VISITS_TO_GYM (198) /* VISITS_TO_GYM */
#define GTASAMF_GAME_STATS_NOT_USED_INT_6 (199) /* NOT_USED_INT_6 */
#define GTASAMF_GAME_STATS_MEALS_EATEN (200) /* MEALS_EATEN */
#define GTASAMF_GAME_STATS_QUARRY_MONEY_MADE (201) /* QUARRY_MONEY_MADE */
#define GTASAMF_GAME_STATS_QUARRY_COMPLETION_TIME (202) /* QUARRY_COMPLETION_TIME */
#define GTASAMF_GAME_STATS_NOT_USED_INT_7 (203) /* NOT_USED_INT_7 */
#define GTASAMF_GAME_STATS_NOT_USED_INT_8 (204) /* NOT_USED_INT_8 */
#define GTASAMF_GAME_STATS_HIGHEST_PED_KILLS_ON_SPREE (205) /* HIGHEST_PED_KILLS_ON_SPREE */
#define GTASAMF_GAME_STATS_HIGHEST_POLICE_KILLS_ON_SPREE (206) /* HIGHEST_POLICE_KILLS_ON_SPREE */
#define GTASAMF_GAME_STATS_HIGHEST_CIV_VEHICLES_DESTROYED_ON_SPREE (207) /* HIGHEST_CIV_VEHICLES_DESTROYED_ON_SPREE */
#define GTASAMF_GAME_STATS_HIGHEST_COP_VEHICLES_DESTROYED_ON_SPREE (208) /* HIGHEST_COP_VEHICLES_DESTROYED_ON_SPREE */
#define GTASAMF_GAME_STATS_HIGHEST_TANKS_DESTROYED_ON_SPREE (209) /* HIGHEST_TANKS_DESTROYED_ON_SPREE */
#define GTASAMF_GAME_STATS_PIMPING_LEVEL (210) /* PIMPING_LEVEL */
#define GTASAMF_GAME_STATS_KICKSTART_BEST_SCORE (211) /* KICKSTART_BEST_SCORE */
#define GTASAMF_GAME_STATS_BEST_LAP_TIME_HOTRING (212) /* BEST_LAP_TIME_HOTRING */
#define GTASAMF_GAME_STATS_VEHICLES_EXPORTED (213) /* VEHICLES_EXPORTED */
#define GTASAMF_GAME_STATS_VEHICLES_IMPORTED (214) /* VEHICLES_IMPORTED */
#define GTASAMF_GAME_STATS_HIGHEST_SCORE_IN_BASKETBALL_CHALLENGE (215) /* HIGHEST_SCORE_IN_BASKETBALL_CHALLENGE */
#define GTASAMF_GAME_STATS_FIRES_STARTED (216) /* FIRES_STARTED */
#define GTASAMF_GAME_STATS_DRUGS_SOLD (217) /* DRUGS_SOLD */
#define GTASAMF_GAME_STATS_DRUGS_BOUGHT (218) /* DRUGS_BOUGHT */
#define GTASAMF_GAME_STATS_BEST_LAP_TIME_DIRTTRACK (219) /* BEST_LAP_TIME_DIRTTRACK */
#define GTASAMF_GAME_STATS_BEST_TIME_DIRTTRACK (220) /* BEST_TIME_DIRTTRACK */
#define GTASAMF_GAME_STATS_BEST_POSITION_DIRTTRACK (221) /* BEST_POSITION_DIRTTRACK */
#define GTASAMF_GAME_STATS_BEST_TIME_NRG (222) /* BEST_TIME_NRG */
#define GTASAMF_GAME_STATS_FLYING_SKILL (223) /* FLYING_SKILL */
#define GTASAMF_GAME_STATS_RESPECT_MISSION (224) /* RESPECT_MISSION */
#define GTASAMF_GAME_STATS_UNDERWATER_BREATH_STAMINA (225) /* UNDERWATER_BREATH_STAMINA */
#define GTASAMF_GAME_STATS_GORE_RATING_LEVEL (226) /* GORE_RATING_LEVEL */
#define GTASAMF_GAME_STATS_SEX_RATING_LEVEL (227) /* SEX_RATING_LEVEL */
#define GTASAMF_GAME_STATS_RESPECT_MISSION_TOTAL (228) /* RESPECT_MISSION_TOTAL */
#define GTASAMF_GAME_STATS_BIKE_SKILL (229) /* BIKE_SKILL */
#define GTASAMF_GAME_STATS_CYCLE_SKILL (230) /* CYCLE_SKILL */
#define GTASAMF_GAME_STATS_SNAPSHOTS_TAKEN (231) /* SNAPSHOTS_TAKEN */
#define GTASAMF_GAME_STATS_TOTAL_SNAPSHOTS (232) /* TOTAL_SNAPSHOTS */
#define GTASAMF_GAME_STATS_LUCK (233) /* LUCK */
#define GTASAMF_GAME_STATS_TERRITORIES_TAKEN_OVER (234) /* TERRITORIES_TAKEN_OVER */
#define GTASAMF_GAME_STATS_TERRITORIES_LOST (235) /* TERRITORIES_LOST */
#define GTASAMF_GAME_STATS_NUMBER_TERRITORIES_HELD (236) /* NUMBER_TERRITORIES_HELD */
#define GTASAMF_GAME_STATS_HIGHEST_NUMBER_TERRITORIES_HELD (237) /* HIGHEST_NUMBER_TERRITORIES_HELD */
#define GTASAMF_GAME_STATS_NUMBER_GANG_MEMBERS_RECRUITED (238) /* NUMBER_GANG_MEMBERS_RECRUITED */
#define GTASAMF_GAME_STATS_NUMBER_ENEMY_GANG_MEMBERS_KILLED (239) /* NUMBER_ENEMY_GANG_MEMBERS_KILLED */
#define GTASAMF_GAME_STATS_NUMBER_FRIENDLY_GANG_MEMBERS_KILLED (240) /* NUMBER_FRIENDLY_GANG_MEMBERS_KILLED */
#define GTASAMF_GAME_STATS_HORSESHOES_COLLECTED (241) /* HORSESHOES_COLLECTED */
#define GTASAMF_GAME_STATS_TOTAL_HORSESHOES (242) /* TOTAL_HORSESHOES */
#define GTASAMF_GAME_STATS_OYSTERS_COLLECTED (243) /* OYSTERS_COLLECTED */
#define GTASAMF_GAME_STATS_TOTAL_OYSTERS (244) /* TOTAL_OYSTERS */
#define GTASAMF_GAME_STATS_CALORIES (245) /* CALORIES */
#define GTASAMF_GAME_STATS_P2_RAMPAGE_BEST_TIME (246) /* P2_RAMPAGE_BEST_TIME */
#define GTASAMF_GAME_STATS_P2_CARS_RAMPAGE_BEST_TIME (247) /* P2_CARS_RAMPAGE_BEST_TIME */
#define GTASAMF_GAME_STATS_P2_PEDS_RAMPAGE_BEST_TIME (248) /* P2_PEDS_RAMPAGE_BEST_TIME */
#define GTASAMF_GAME_STATS_P2_HELI_RAMPAGE_BEST_TIME (249) /* P2_HELI_RAMPAGE_BEST_TIME */
#define GTASAMF_GAME_STATS_P2_BIKE_RAMPAGE_BEST_TIME (250) /* P2_BIKE_RAMPAGE_BEST_TIME */
#define GTASAMF_GAME_STATS_KEEPIE_UPPY_BEST_TIME (251) /* KEEPIE_UPPY_BEST_TIME */
#define GTASAMF_GAME_STATS_GIRLFRIEND_DENISE (252) /* GIRLFRIEND_DENISE */
#define GTASAMF_GAME_STATS_GIRLFRIEND_MICHELLE (253) /* GIRLFRIEND_MICHELLE */
#define GTASAMF_GAME_STATS_GIRLFRIEND_HELENA (254) /* GIRLFRIEND_HELENA */
#define GTASAMF_GAME_STATS_GIRLFRIEND_BARBARA (255) /* GIRLFRIEND_BARBARA */
#define GTASAMF_GAME_STATS_GIRLFRIEND_KATIE (256) /* GIRLFRIEND_KATIE */
#define GTASAMF_GAME_STATS_GIRLFRIEND_MILLIE (257) /* GIRLFRIEND_MILLIE */
#define GTASAMF_GAME_STATS_RACETOUR_0_BEST_POSITION (258) /* RACETOUR_0_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_0_BEST_TIME (259) /* RACETOUR_0_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_1_BEST_POSITION (260) /* RACETOUR_1_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_1_BEST_TIME (261) /* RACETOUR_1_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_2_BEST_POSITION (262) /* RACETOUR_2_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_2_BEST_TIME (263) /* RACETOUR_2_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_3_BEST_POSITION (264) /* RACETOUR_3_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_3_BEST_TIME (265) /* RACETOUR_3_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_4_BEST_POSITION (266) /* RACETOUR_4_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_4_BEST_TIME (267) /* RACETOUR_4_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_5_BEST_POSITION (268) /* RACETOUR_5_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_5_BEST_TIME (269) /* RACETOUR_5_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_6_BEST_POSITION (270) /* RACETOUR_6_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_6_BEST_TIME (271) /* RACETOUR_6_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_7_BEST_POSITION (272) /* RACETOUR_7_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_7_BEST_TIME (273) /* RACETOUR_7_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_8_BEST_POSITION (274) /* RACETOUR_8_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_8_BEST_TIME (275) /* RACETOUR_8_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_9_BEST_POSITION (276) /* RACETOUR_9_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_9_BEST_TIME (277) /* RACETOUR_9_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_10_BEST_POSITION (278) /* RACETOUR_10_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_10_BEST_TIME (279) /* RACETOUR_10_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_11_BEST_POSITION (280) /* RACETOUR_11_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_11_BEST_TIME (281) /* RACETOUR_11_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_12_BEST_POSITION (282) /* RACETOUR_12_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_12_BEST_TIME (283) /* RACETOUR_12_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_13_BEST_POSITION (284) /* RACETOUR_13_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_13_BEST_TIME (285) /* RACETOUR_13_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_14_BEST_POSITION (286) /* RACETOUR_14_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_14_BEST_TIME (287) /* RACETOUR_14_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_15_BEST_POSITION (288) /* RACETOUR_15_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_15_BEST_TIME (289) /* RACETOUR_15_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_16_BEST_POSITION (290) /* RACETOUR_16_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_16_BEST_TIME (291) /* RACETOUR_16_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_17_BEST_POSITION (292) /* RACETOUR_17_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_17_BEST_TIME (293) /* RACETOUR_17_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_18_BEST_POSITION (294) /* RACETOUR_18_BEST_POSITION */
#define GTASAMF_GAME_STATS_RACETOUR_18_BEST_TIME (295) /* RACETOUR_18_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_19_BEST_TIME (296) /* RACETOUR_19_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_20_BEST_TIME (297) /* RACETOUR_20_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_21_BEST_TIME (298) /* RACETOUR_21_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_22_BEST_TIME (299) /* RACETOUR_22_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_23_BEST_TIME (300) /* RACETOUR_23_BEST_TIME */
#define GTASAMF_GAME_STATS_RACETOUR_24_BEST_TIME (301) /* RACETOUR_24_BEST_TIME */
#define GTASAMF_GAME_STATS_PASSED_SWEET2 (302) /* PASSED_SWEET2 */
#define GTASAMF_GAME_STATS_PASSED_STRAP3 (303) /* PASSED_STRAP3 */
#define GTASAMF_GAME_STATS_PASSED_ZERO1 (304) /* PASSED_ZERO1 */
#define GTASAMF_GAME_STATS_PASSED_SYNDICATE_AND_WOOZIE (305) /* PASSED_SYNDICATE_AND_WOOZIE */
#define GTASAMF_GAME_STATS_PASSED_CASINO7 (306) /* PASSED_CASINO7 */
#define GTASAMF_GAME_STATS_PASSED_HEIST8 (307) /* PASSED_HEIST8 */
#define GTASAMF_GAME_STATS_PASSED_MANSION2 (308) /* PASSED_MANSION2 */
#define GTASAMF_GAME_STATS_STARTED_RIOT1 (309) /* STARTED_RIOT1 */
#define GTASAMF_GAME_STATS_PASSED_RYDER2 (310) /* PASSED_RYDER2 */
#define GTASAMF_GAME_STATS_PASSED_FARLIE3 (311) /* PASSED_FARLIE3 */
#define GTASAMF_GAME_STATS_PASSED_HEIST1 (312) /* PASSED_HEIST1 */
#define GTASAMF_GAME_STATS_PASSED_SYNDICATE2 (313) /* PASSED_SYNDICATE2 */
#define GTASAMF_GAME_STATS_PASSED_LAFIN1 (314) /* PASSED_LAFIN1 */
#define GTASAMF_GAME_STATS_PASSED_CAT2 (315) /* PASSED_CAT2 */
#define GTASAMF_GAME_STATS_PASSED_SYNDICATE1 (316) /* PASSED_SYNDICATE1 */
#define GTASAMF_GAME_STATS_PASSED_CASINO4 (317) /* PASSED_CASINO4 */
#define GTASAMF_GAME_STATS_PASSED_CAT1 (318) /* PASSED_CAT1 */
#define GTASAMF_GAME_STATS_PASSED_BCRASH1 (319) /* PASSED_BCRASH1 */
#define GTASAMF_GAME_STATS_PASSED_DESERT1 (320) /* PASSED_DESERT1 */
#define GTASAMF_GAME_STATS_PASSED_GARAGE1 (321) /* PASSED_GARAGE1 */
#define GTASAMF_GAME_STATS_PASSED_BCESAR4 (322) /* PASSED_BCESAR4 */
#define GTASAMF_GAME_STATS_PASSED_LAFIN2 (323) /* PASSED_LAFIN2 */
#define GTASAMF_GAME_STATS_PASSED_GARAGE2 (324) /* PASSED_GARAGE2 */
#define GTASAMF_GAME_STATS_PASSED_DESERT4 (325) /* PASSED_DESERT4 */
#define GTASAMF_GAME_STATS_PASSED_DESERT12 (326) /* PASSED_DESERT12 */
#define GTASAMF_GAME_STATS_PASSED_CASINO3 (327) /* PASSED_CASINO3 */
#define GTASAMF_GAME_STATS_PASSED_CASINO6 (328) /* PASSED_CASINO6 */
#define GTASAMF_GAME_STATS_PASSED_CASINO10 (329) /* PASSED_CASINO10 */
#define GTASAMF_GAME_STATS_PASSED_DESERT3 (330) /* PASSED_DESERT3 */
#define GTASAMF_GAME_STATS_PASSED_DESERT5 (331) /* PASSED_DESERT5 */
#define GTASAMF_GAME_STATS_PASSED_DESERT8 (332) /* PASSED_DESERT8 */
#define GTASAMF_GAME_STATS_PASSED_DESERT10 (333) /* PASSED_DESERT10 */
#define GTASAMF_GAME_STATS_PASSED_MANSION3 (334) /* PASSED_MANSION3 */
#define GTASAMF_GAME_STATS_PASSED_RIOT1 (335) /* PASSED_RIOT1 */
#define GTASAMF_GAME_STATS_PASSED_SCRASH1 (336) /* PASSED_SCRASH1 */
#define GTASAMF_GAME_STATS_PASSED_STRAP4 (337) /* PASSED_STRAP4 */
#define GTASAMF_GAME_STATS_PASSED_TRUTH2 (338) /* PASSED_TRUTH2 */
#define GTASAMF_GAME_STATS_PASSED_VCRASH2 (339) /* PASSED_VCRASH2 */
#define GTASAMF_GAME_STATS_STARTED_BADLANDS (340) /* STARTED_BADLANDS */
#define GTASAMF_GAME_STATS_STARTED_CAT2 (341) /* STARTED_CAT2 */
#define GTASAMF_GAME_STATS_STARTED_CRASH1 (342) /* STARTED_CRASH1 */
#define GTASAMF_GAME_STATS_MAX_INT_FLOAT_STATS (343) /* MAX_INT_FLOAT_STATS */
#define GTASAMF_GAME_STATS_PLAYING_TIME (320) /* PLAYING_TIME, an alias */
#define GTASAMF_GAME_STATS_NOT_USED_BLANK_1 (321) /* NOT_USED_BLANK_1, an alias */
#define GTASAMF_GAME_STATS_NUMBER_TAGS (322) /* NUMBER_TAGS, an alias */
#define GTASAMF_GAME_STATS_LEAST_FAVORITE_GANG (323) /* LEAST_FAVORITE_GANG, an alias */
#define GTASAMF_GAME_STATS_GANG_MEMBERS_WASTED (324) /* GANG_MEMBERS_WASTED, an alias */
#define GTASAMF_GAME_STATS_CRIMINALS_WASTED (325) /* CRIMINALS_WASTED, an alias */
#define GTASAMF_GAME_STATS_MOST_FAVORITE_RADIO_STATION (326) /* MOST_FAVORITE_RADIO_STATION, an alias */
#define GTASAMF_GAME_STATS_LEAST_FAVORITE_RADIO_STATION (327) /* LEAST_FAVORITE_RADIO_STATION, an alias */
#define GTASAMF_GAME_STATS_CURRENT_WEAPON_SKILL (328) /* CURRENT_WEAPON_SKILL, an alias */
#define GTASAMF_GAME_STATS_WEAPON_SKILLS (329) /* WEAPON_SKILLS, an alias */
#define GTASAMF_GAME_STATS_PILOT_RANKING (330) /* PILOT_RANKING, an alias */
#define GTASAMF_GAME_STATS_STRONGEST_GANG_1 (331) /* STRONGEST_GANG_1, an alias */
#define GTASAMF_GAME_STATS_STRONGEST_GANG_2 (332) /* STRONGEST_GANG_2, an alias */
#define GTASAMF_GAME_STATS_STRONGEST_GANG_3 (333) /* STRONGEST_GANG_3, an alias */
#define GTASAMF_GAME_STATS_MONEY_LOST_GAMBLING (334) /* MONEY_LOST_GAMBLING, an alias */
#define GTASAMF_GAME_STATS_HEALTH (335) /* HEALTH, an alias */
#define GTASAMF_GAME_STATS_GANG_MEMBER_COUNT (336) /* GANG_MEMBER_COUNT, an alias */
#define GTASAMF_GAME_STATS_TERRITORY_UNDER_CONTROL (337) /* TERRITORY_UNDER_CONTROL, an alias */
#define GTASAMF_GAME_STATS_MAX_BLANK_STATS (338) /* MAX_BLANK_STATS, an alias */
#define GTASAMF_GAME_STATS_FIRST_INT_STAT (120) /* FIRST_INT_STAT, an alias, an invented name */
#define GTASAMF_GAME_SET_STATS_COUNT 327
static const gtasamf_game_entry gtasamf_game_set_stats[327] = {
    {"progress_made", 0},
    {"total_progress", 1},
    {"longest_basketball", 2},
    {"dist_foot", 3},
    {"dist_car", 4},
    {"dist_bike", 5},
    {"dist_boat", 6},
    {"dist_golf_cart", 7},
    {"dist_helicoptor", 8},
    {"dist_plane", 9},
    {"longest_wheelie_dist", 10},
    {"longest_stoppie_dist", 11},
    {"longest_2wheel_dist", 12},
    {"weapon_budget", 13},
    {"fashion_budget", 14},
    {"property_budget", 15},
    {"spraying_budget", 16},
    {"longest_wheelie_time", 17},
    {"longest_stoppie_time", 18},
    {"longest_2wheel_time", 19},
    {"food_budget", 20},
    {"fat", 21},
    {"stamina", 22},
    {"body_muscle", 23},
    {"max_health", 24},
    {"sex_appeal", 25},
    {"dist_swimming", 26},
    {"dist_cycle", 27},
    {"dist_treadmill", 28},
    {"dist_excersise_bike", 29},
    {"tattoo_budget", 30},
    {"hairdressing_budget", 31},
    {"not_used_float_6", 32},
    {"prostitute_budget", 33},
    {"not_used_float_2", 34},
    {"money_spent_gambling", 35},
    {"money_made_pimping", 36},
    {"money_won_gambling", 37},
    {"biggest_gambling_win", 38},
    {"biggest_gambling_loss", 39},
    {"largest_burglary_swag", 40},
    {"money_made_burglary", 41},
    {"not_used_float_3", 42},
    {"not_used_float_4", 43},
    {"longest_treadmill_time", 44},
    {"longest_excersise_bike_time", 45},
    {"heaviest_weight_bench_press", 46},
    {"heaviest_weight_dumbells", 47},
    {"best_time_hotring", 48},
    {"best_time_bmx", 49},
    {"not_used_int_11", 50},
    {"longest_chase_time", 51},
    {"last_chase_time", 52},
    {"wage_bill", 53},
    {"strip_club_budget", 54},
    {"car_mod_budget", 55},
    {"time_spent_shopping", 56},
    {"not_used_int_1", 57},
    {"not_used_int_3", 58},
    {"not_used_int_4", 59},
    {"not_used_int_19", 60},
    {"not_used_int_5", 61},
    {"total_shopping_budget", 62},
    {"time_spent_underwater", 63},
    {"respect_total", 64},
    {"respect_girlfriend", 65},
    {"respect_clothes", 66},
    {"respect_fitness", 67},
    {"respect", 68},
    {"weapontype_pistol_skill", 69},
    {"weapontype_pistol_silenced_skill", 70},
    {"weapontype_desert_eagle_skill", 71},
    {"weapontype_shotgun_skill", 72},
    {"weapontype_sawnoff_shotgun_skill", 73},
    {"weapontype_spas12_shotgun_skill", 74},
    {"weapontype_micro_uzi_skill", 75},
    {"weapontype_mp5_skill", 76},
    {"weapontype_ak47_skill", 77},
    {"weapontype_m4_skill", 78},
    {"weapontype_sniperrifle_skill", 79},
    {"sex_appeal_clothes", 80},
    {"gambling", 81},
    {"max_float_stats", 82},
    {"people_killed_by_others", 120},
    {"people_killed_by_player", 121},
    {"cars_destroyed", 122},
    {"boats_destroyed", 123},
    {"helicoptors_destroyed", 124},
    {"property_destroyed", 125},
    {"rounds_fired", 126},
    {"explosives_used", 127},
    {"bullets_hit", 128},
    {"tyres_popped", 129},
    {"heads_popped", 130},
    {"wanted_stars_attained", 131},
    {"wanted_stars_evaded", 132},
    {"times_arrested", 133},
    {"days_passed", 134},
    {"times_died", 135},
    {"times_saved", 136},
    {"times_cheated", 137},
    {"sprayings", 138},
    {"max_jump_distance", 139},
    {"max_jump_height", 140},
    {"max_jump_flips", 141},
    {"max_jump_spins", 142},
    {"best_stunt", 143},
    {"unique_jumps_found", 144},
    {"unique_jumps_done", 145},
    {"missions_attempted", 146},
    {"missions_passed", 147},
    {"total_missions", 148},
    {"taxi_money_made", 149},
    {"passengers_delivered_in_taxi", 150},
    {"lives_saved", 151},
    {"criminals_caught", 152},
    {"fires_extinguished", 153},
    {"pizzas_delivered", 154},
    {"assassinations", 155},
    {"latest_dance_score", 156},
    {"vigilante_level", 157},
    {"ambulance_level", 158},
    {"firefighter_level", 159},
    {"driving_skill", 160},
    {"truck_missions_passed", 161},
    {"truck_money_made", 162},
    {"recruited_gang_members_killed", 163},
    {"armour", 164},
    {"energy", 165},
    {"photos_taken", 166},
    {"kill_frenzies_attempted", 167},
    {"kill_frenzies_passed", 168},
    {"flight_time", 169},
    {"times_drowned", 170},
    {"num_girls_pimped", 171},
    {"best_position_hotring", 172},
    {"flight_time_jetpack", 173},
    {"shooting_range_score", 174},
    {"valet_cars_parked", 175},
    {"kills_since_last_checkpoint", 176},
    {"total_legitimate_kills", 177},
    {"bloodring_kills", 178},
    {"bloodring_time", 179},
    {"no_more_hurricanes", 180},
    {"cities_passed", 181},
    {"police_bribes", 182},
    {"cars_stolen", 183},
    {"current_girlfriends", 184},
    {"bad_dates", 185},
    {"girls_dated", 186},
    {"times_scored_with_girl", 187},
    {"dates", 188},
    {"girls_dumped", 189},
    {"times_visited_prostitute", 190},
    {"houses_burgled", 191},
    {"safes_cracked", 192},
    {"not_used_int_2", 193},
    {"stolen_items_sold", 194},
    {"eight_balls_in_pool", 195},
    {"wins_in_pool", 196},
    {"losses_in_pool", 197},
    {"visits_to_gym", 198},
    {"not_used_int_6", 199},
    {"meals_eaten", 200},
    {"quarry_money_made", 201},
    {"quarry_completion_time", 202},
    {"not_used_int_7", 203},
    {"not_used_int_8", 204},
    {"highest_ped_kills_on_spree", 205},
    {"highest_police_kills_on_spree", 206},
    {"highest_civ_vehicles_destroyed_on_spree", 207},
    {"highest_cop_vehicles_destroyed_on_spree", 208},
    {"highest_tanks_destroyed_on_spree", 209},
    {"pimping_level", 210},
    {"kickstart_best_score", 211},
    {"best_lap_time_hotring", 212},
    {"vehicles_exported", 213},
    {"vehicles_imported", 214},
    {"highest_score_in_basketball_challenge", 215},
    {"fires_started", 216},
    {"drugs_sold", 217},
    {"drugs_bought", 218},
    {"best_lap_time_dirttrack", 219},
    {"best_time_dirttrack", 220},
    {"best_position_dirttrack", 221},
    {"best_time_nrg", 222},
    {"flying_skill", 223},
    {"respect_mission", 224},
    {"underwater_breath_stamina", 225},
    {"gore_rating_level", 226},
    {"sex_rating_level", 227},
    {"respect_mission_total", 228},
    {"bike_skill", 229},
    {"cycle_skill", 230},
    {"snapshots_taken", 231},
    {"total_snapshots", 232},
    {"luck", 233},
    {"territories_taken_over", 234},
    {"territories_lost", 235},
    {"number_territories_held", 236},
    {"highest_number_territories_held", 237},
    {"number_gang_members_recruited", 238},
    {"number_enemy_gang_members_killed", 239},
    {"number_friendly_gang_members_killed", 240},
    {"horseshoes_collected", 241},
    {"total_horseshoes", 242},
    {"oysters_collected", 243},
    {"total_oysters", 244},
    {"calories", 245},
    {"p2_rampage_best_time", 246},
    {"p2_cars_rampage_best_time", 247},
    {"p2_peds_rampage_best_time", 248},
    {"p2_heli_rampage_best_time", 249},
    {"p2_bike_rampage_best_time", 250},
    {"keepie_uppy_best_time", 251},
    {"girlfriend_denise", 252},
    {"girlfriend_michelle", 253},
    {"girlfriend_helena", 254},
    {"girlfriend_barbara", 255},
    {"girlfriend_katie", 256},
    {"girlfriend_millie", 257},
    {"racetour_0_best_position", 258},
    {"racetour_0_best_time", 259},
    {"racetour_1_best_position", 260},
    {"racetour_1_best_time", 261},
    {"racetour_2_best_position", 262},
    {"racetour_2_best_time", 263},
    {"racetour_3_best_position", 264},
    {"racetour_3_best_time", 265},
    {"racetour_4_best_position", 266},
    {"racetour_4_best_time", 267},
    {"racetour_5_best_position", 268},
    {"racetour_5_best_time", 269},
    {"racetour_6_best_position", 270},
    {"racetour_6_best_time", 271},
    {"racetour_7_best_position", 272},
    {"racetour_7_best_time", 273},
    {"racetour_8_best_position", 274},
    {"racetour_8_best_time", 275},
    {"racetour_9_best_position", 276},
    {"racetour_9_best_time", 277},
    {"racetour_10_best_position", 278},
    {"racetour_10_best_time", 279},
    {"racetour_11_best_position", 280},
    {"racetour_11_best_time", 281},
    {"racetour_12_best_position", 282},
    {"racetour_12_best_time", 283},
    {"racetour_13_best_position", 284},
    {"racetour_13_best_time", 285},
    {"racetour_14_best_position", 286},
    {"racetour_14_best_time", 287},
    {"racetour_15_best_position", 288},
    {"racetour_15_best_time", 289},
    {"racetour_16_best_position", 290},
    {"racetour_16_best_time", 291},
    {"racetour_17_best_position", 292},
    {"racetour_17_best_time", 293},
    {"racetour_18_best_position", 294},
    {"racetour_18_best_time", 295},
    {"racetour_19_best_time", 296},
    {"racetour_20_best_time", 297},
    {"racetour_21_best_time", 298},
    {"racetour_22_best_time", 299},
    {"racetour_23_best_time", 300},
    {"racetour_24_best_time", 301},
    {"passed_sweet2", 302},
    {"passed_strap3", 303},
    {"passed_zero1", 304},
    {"passed_syndicate_and_woozie", 305},
    {"passed_casino7", 306},
    {"passed_heist8", 307},
    {"passed_mansion2", 308},
    {"started_riot1", 309},
    {"passed_ryder2", 310},
    {"passed_farlie3", 311},
    {"passed_heist1", 312},
    {"passed_syndicate2", 313},
    {"passed_lafin1", 314},
    {"passed_cat2", 315},
    {"passed_syndicate1", 316},
    {"passed_casino4", 317},
    {"passed_cat1", 318},
    {"passed_bcrash1", 319},
    {"passed_desert1", 320},
    {"passed_garage1", 321},
    {"passed_bcesar4", 322},
    {"passed_lafin2", 323},
    {"passed_garage2", 324},
    {"passed_desert4", 325},
    {"passed_desert12", 326},
    {"passed_casino3", 327},
    {"passed_casino6", 328},
    {"passed_casino10", 329},
    {"passed_desert3", 330},
    {"passed_desert5", 331},
    {"passed_desert8", 332},
    {"passed_desert10", 333},
    {"passed_mansion3", 334},
    {"passed_riot1", 335},
    {"passed_scrash1", 336},
    {"passed_strap4", 337},
    {"passed_truth2", 338},
    {"passed_vcrash2", 339},
    {"started_badlands", 340},
    {"started_cat2", 341},
    {"started_crash1", 342},
    {"max_int_float_stats", 343},
    {"playing_time", 320},
    {"not_used_blank_1", 321},
    {"number_tags", 322},
    {"least_favorite_gang", 323},
    {"gang_members_wasted", 324},
    {"criminals_wasted", 325},
    {"most_favorite_radio_station", 326},
    {"least_favorite_radio_station", 327},
    {"current_weapon_skill", 328},
    {"weapon_skills", 329},
    {"pilot_ranking", 330},
    {"strongest_gang_1", 331},
    {"strongest_gang_2", 332},
    {"strongest_gang_3", 333},
    {"money_lost_gambling", 334},
    {"health", 335},
    {"gang_member_count", 336},
    {"territory_under_control", 337},
    {"max_blank_stats", 338},
    {"first_int_stat", 120},
};

/* stat_mod_abilities: the abilities a stat changes (climbing, jumping...) */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_CLIMB_HEIGHT (0) /* STAT_MODIFIER_CLIMB_HEIGHT */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_CLIMB_SPEED (1) /* STAT_MODIFIER_CLIMB_SPEED */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_JUMP_SPEED (2) /* STAT_MODIFIER_JUMP_SPEED */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_FIGHT_SPEED (3) /* STAT_MODIFIER_FIGHT_SPEED */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_FIGHT_DAMAGE (4) /* STAT_MODIFIER_FIGHT_DAMAGE */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_BMX_SPRINT_SPEED (5) /* STAT_MODIFIER_BMX_SPRINT_SPEED */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_BMX_BUNNYHOP (6) /* STAT_MODIFIER_BMX_BUNNYHOP */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_SPRINT_ENERGY (7) /* STAT_MODIFIER_SPRINT_ENERGY */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_BREATH_UNDERWATER (8) /* STAT_MODIFIER_BREATH_UNDERWATER */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_MAX_HEALTH (9) /* STAT_MODIFIER_MAX_HEALTH */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_MAX_HEALTH_LIMIT (10) /* STAT_MODIFIER_MAX_HEALTH_LIMIT */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_BIKE_WHEELIE_MULT (11) /* STAT_MODIFIER_BIKE_WHEELIE_MULT */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_BIKE_BALANCE_FORCE (12) /* STAT_MODIFIER_BIKE_BALANCE_FORCE */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_BIKE_BALANCE_DAMPING (13) /* STAT_MODIFIER_BIKE_BALANCE_DAMPING */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_CAR_INAIR_BALANCE (14) /* STAT_MODIFIER_CAR_INAIR_BALANCE */
#define GTASAMF_GAME_STAT_MOD_ABILITIES_TAKE_DAMAGE_MULT (15) /* STAT_MODIFIER_TAKE_DAMAGE_MULT */
#define GTASAMF_GAME_SET_STAT_MOD_ABILITIES_COUNT 16
static const gtasamf_game_entry gtasamf_game_set_stat_mod_abilities[16] = {
    {"climb_height", 0},
    {"climb_speed", 1},
    {"jump_speed", 2},
    {"fight_speed", 3},
    {"fight_damage", 4},
    {"bmx_sprint_speed", 5},
    {"bmx_bunnyhop", 6},
    {"sprint_energy", 7},
    {"breath_underwater", 8},
    {"max_health", 9},
    {"max_health_limit", 10},
    {"bike_wheelie_mult", 11},
    {"bike_balance_force", 12},
    {"bike_balance_damping", 13},
    {"car_inair_balance", 14},
    {"take_damage_mult", 15},
};

/* stat_messages: the stat-change messages */
#define GTASAMF_GAME_STAT_MESSAGES_INC_CYCLE_STAMINA (0) /* STAT_INC_CYCLE_STAMINA */
#define GTASAMF_GAME_STAT_MESSAGES_INC_SWIM_STAMINA (1) /* STAT_INC_SWIM_STAMINA */
#define GTASAMF_GAME_STAT_MESSAGES_INC_SPRINT_STAMINA (2) /* STAT_INC_SPRINT_STAMINA */
#define GTASAMF_GAME_STAT_MESSAGES_INC_RUNNING (3) /* STAT_INC_RUNNING */
#define GTASAMF_GAME_STAT_MESSAGES_INC_DRIVING_SKILL (4) /* STAT_INC_DRIVING_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_FLYING_SKILL (5) /* STAT_INC_FLYING_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_CYCLE_SKILL (6) /* STAT_INC_CYCLE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_MOTORBIKE_SKILL (7) /* STAT_INC_MOTORBIKE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_BOAT_SKILL (8) /* STAT_INC_BOAT_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_BODY_MUSCLE (9) /* STAT_INC_BODY_MUSCLE */
#define GTASAMF_GAME_STAT_MESSAGES_INC_BREATH_UNDERWATER (10) /* STAT_INC_BREATH_UNDERWATER */
#define GTASAMF_GAME_STAT_MESSAGES_INC_MAX_HEALTH (11) /* STAT_INC_MAX_HEALTH */
#define GTASAMF_GAME_STAT_MESSAGES_INC_PISTOL_SKILL (12) /* STAT_INC_PISTOL_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_PISTOL_SILENCED_SKILL (13) /* STAT_INC_PISTOL_SILENCED_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_DESERT_EAGLE_SKILL (14) /* STAT_INC_DESERT_EAGLE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_SHOTGUN_SKILL (15) /* STAT_INC_SHOTGUN_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_SAWNOFF_SHOTGUN_SKILL (16) /* STAT_INC_SAWNOFF_SHOTGUN_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_SPAS12_SHOTGUN_SKILL (17) /* STAT_INC_SPAS12_SHOTGUN_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_MICRO_UZI_SKILL (18) /* STAT_INC_MICRO_UZI_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_MP5_SKILL (19) /* STAT_INC_MP5_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_AK47_SKILL (20) /* STAT_INC_AK47_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_M4_SKILL (21) /* STAT_INC_M4_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_INC_SNIPERRIFLE_SKILL (22) /* STAT_INC_SNIPERRIFLE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_DEC_FAT (23) /* STAT_DEC_FAT */
#define GTASAMF_GAME_STAT_MESSAGES_DEC_BODY_MUSCLE (24) /* STAT_DEC_BODY_MUSCLE */
#define GTASAMF_GAME_STAT_MESSAGES_DEC_MAX_HEALTH (25) /* STAT_DEC_MAX_HEALTH */
#define GTASAMF_GAME_STAT_MESSAGES_EXERCISE_RATE_CYCLE (26) /* STAT_EXERCISE_RATE_CYCLE */
#define GTASAMF_GAME_STAT_MESSAGES_EXERCISE_RATE_CYCLE_SPRINT (27) /* STAT_EXERCISE_RATE_CYCLE_SPRINT */
#define GTASAMF_GAME_STAT_MESSAGES_EXERCISE_RATE_SWIM (28) /* STAT_EXERCISE_RATE_SWIM */
#define GTASAMF_GAME_STAT_MESSAGES_EXERCISE_RATE_SWIM_SPRINT (29) /* STAT_EXERCISE_RATE_SWIM_SPRINT */
#define GTASAMF_GAME_STAT_MESSAGES_EXERCISE_RATE_SPRINT (30) /* STAT_EXERCISE_RATE_SPRINT */
#define GTASAMF_GAME_STAT_MESSAGES_EXERCISE_RATE_RUN (31) /* STAT_EXERCISE_RATE_RUN */
#define GTASAMF_GAME_STAT_MESSAGES_EXERCISE_RATE_FIGHT (32) /* STAT_EXERCISE_RATE_FIGHT */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_CYCLE_STAMINA (33) /* STAT_TIMELIMIT_CYCLE_STAMINA */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_SWIM_STAMINA (34) /* STAT_TIMELIMIT_SWIM_STAMINA */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_SPRINT_STAMINA (35) /* STAT_TIMELIMIT_SPRINT_STAMINA */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_RUNNING (36) /* STAT_TIMELIMIT_RUNNING */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_DRIVING_SKILL (37) /* STAT_TIMELIMIT_DRIVING_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_FLYING_SKILL (38) /* STAT_TIMELIMIT_FLYING_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_CYCLE_SKILL (39) /* STAT_TIMELIMIT_CYCLE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_MOTORBIKE_SKILL (40) /* STAT_TIMELIMIT_MOTORBIKE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_BOAT_SKILL (41) /* STAT_TIMELIMIT_BOAT_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_FAT_ADJUST (42) /* STAT_TIMELIMIT_FAT_ADJUST */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_FAT_ADJUST_STRENUOUS (43) /* STAT_TIMELIMIT_FAT_ADJUST_STRENUOUS */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_BREATH_UNDERWATER (44) /* STAT_TIMELIMIT_BREATH_UNDERWATER */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_MAX_HEALTH (45) /* STAT_TIMELIMIT_MAX_HEALTH */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_PISTOL_SKILL (46) /* STAT_TIMELIMIT_PISTOL_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_PISTOL_SILENCED_SKILL (47) /* STAT_TIMELIMIT_PISTOL_SILENCED_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_DESERT_EAGLE_SKILL (48) /* STAT_TIMELIMIT_DESERT_EAGLE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_SHOTGUN_SKILL (49) /* STAT_TIMELIMIT_SHOTGUN_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_SAWNOFF_SHOTGUN_SKILL (50) /* STAT_TIMELIMIT_SAWNOFF_SHOTGUN_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_SPAS12_SHOTGUN_SKILL (51) /* STAT_TIMELIMIT_SPAS12_SHOTGUN_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_MICRO_UZI_SKILL (52) /* STAT_TIMELIMIT_MICRO_UZI_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_MP5_SKILL (53) /* STAT_TIMELIMIT_MP5_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_M4_SKILL (54) /* STAT_TIMELIMIT_M4_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_AK47_SKILL (55) /* STAT_TIMELIMIT_AK47_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_SNIPERRIFLE_SKILL (56) /* STAT_TIMELIMIT_SNIPERRIFLE_SKILL */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_DEATH_HEALTH (57) /* STAT_TIMELIMIT_DEATH_HEALTH */
#define GTASAMF_GAME_STAT_MESSAGES_TIMELIMIT_ADD_TO_HEALTH (58) /* STAT_TIMELIMIT_ADD_TO_HEALTH */
#define GTASAMF_GAME_STAT_MESSAGES_MAX_REACTION_STATS (59) /* MAX_REACTION_STATS */
#define GTASAMF_GAME_SET_STAT_MESSAGES_COUNT 60
static const gtasamf_game_entry gtasamf_game_set_stat_messages[60] = {
    {"inc_cycle_stamina", 0},
    {"inc_swim_stamina", 1},
    {"inc_sprint_stamina", 2},
    {"inc_running", 3},
    {"inc_driving_skill", 4},
    {"inc_flying_skill", 5},
    {"inc_cycle_skill", 6},
    {"inc_motorbike_skill", 7},
    {"inc_boat_skill", 8},
    {"inc_body_muscle", 9},
    {"inc_breath_underwater", 10},
    {"inc_max_health", 11},
    {"inc_pistol_skill", 12},
    {"inc_pistol_silenced_skill", 13},
    {"inc_desert_eagle_skill", 14},
    {"inc_shotgun_skill", 15},
    {"inc_sawnoff_shotgun_skill", 16},
    {"inc_spas12_shotgun_skill", 17},
    {"inc_micro_uzi_skill", 18},
    {"inc_mp5_skill", 19},
    {"inc_ak47_skill", 20},
    {"inc_m4_skill", 21},
    {"inc_sniperrifle_skill", 22},
    {"dec_fat", 23},
    {"dec_body_muscle", 24},
    {"dec_max_health", 25},
    {"exercise_rate_cycle", 26},
    {"exercise_rate_cycle_sprint", 27},
    {"exercise_rate_swim", 28},
    {"exercise_rate_swim_sprint", 29},
    {"exercise_rate_sprint", 30},
    {"exercise_rate_run", 31},
    {"exercise_rate_fight", 32},
    {"timelimit_cycle_stamina", 33},
    {"timelimit_swim_stamina", 34},
    {"timelimit_sprint_stamina", 35},
    {"timelimit_running", 36},
    {"timelimit_driving_skill", 37},
    {"timelimit_flying_skill", 38},
    {"timelimit_cycle_skill", 39},
    {"timelimit_motorbike_skill", 40},
    {"timelimit_boat_skill", 41},
    {"timelimit_fat_adjust", 42},
    {"timelimit_fat_adjust_strenuous", 43},
    {"timelimit_breath_underwater", 44},
    {"timelimit_max_health", 45},
    {"timelimit_pistol_skill", 46},
    {"timelimit_pistol_silenced_skill", 47},
    {"timelimit_desert_eagle_skill", 48},
    {"timelimit_shotgun_skill", 49},
    {"timelimit_sawnoff_shotgun_skill", 50},
    {"timelimit_spas12_shotgun_skill", 51},
    {"timelimit_micro_uzi_skill", 52},
    {"timelimit_mp5_skill", 53},
    {"timelimit_m4_skill", 54},
    {"timelimit_ak47_skill", 55},
    {"timelimit_sniperrifle_skill", 56},
    {"timelimit_death_health", 57},
    {"timelimit_add_to_health", 58},
    {"max_reaction_stats", 59},
};

/* radar_sprites: radar icons */
#define GTASAMF_GAME_RADAR_SPRITES_NONE (0) /* RADAR_SPRITE_NONE */
#define GTASAMF_GAME_RADAR_SPRITES_BORDER (1) /* RADAR_SPRITE_BORDER */
#define GTASAMF_GAME_RADAR_SPRITES_CENTRE (2) /* RADAR_SPRITE_CENTRE */
#define GTASAMF_GAME_RADAR_SPRITES_MAP_HERE (3) /* RADAR_SPRITE_MAP_HERE */
#define GTASAMF_GAME_RADAR_SPRITES_NORTH (4) /* RADAR_SPRITE_NORTH */
#define GTASAMF_GAME_RADAR_SPRITES_AIRYARD (5) /* RADAR_SPRITE_AIRYARD */
#define GTASAMF_GAME_RADAR_SPRITES_GUN (6) /* RADAR_SPRITE_GUN */
#define GTASAMF_GAME_RADAR_SPRITES_BARBERS (7) /* RADAR_SPRITE_BARBERS */
#define GTASAMF_GAME_RADAR_SPRITES_BIG_SMOKE (8) /* RADAR_SPRITE_BIG_SMOKE */
#define GTASAMF_GAME_RADAR_SPRITES_BOATYARD (9) /* RADAR_SPRITE_BOATYARD */
#define GTASAMF_GAME_RADAR_SPRITES_BURGERSHOT (10) /* RADAR_SPRITE_BURGERSHOT */
#define GTASAMF_GAME_RADAR_SPRITES_BULLDOZER (11) /* RADAR_SPRITE_BULLDOZER */
#define GTASAMF_GAME_RADAR_SPRITES_CAT_PINK (12) /* RADAR_SPRITE_CAT_PINK */
#define GTASAMF_GAME_RADAR_SPRITES_CESAR (13) /* RADAR_SPRITE_CESAR */
#define GTASAMF_GAME_RADAR_SPRITES_CHICKEN (14) /* RADAR_SPRITE_CHICKEN */
#define GTASAMF_GAME_RADAR_SPRITES_CJ (15) /* RADAR_SPRITE_CJ */
#define GTASAMF_GAME_RADAR_SPRITES_CRASH1 (16) /* RADAR_SPRITE_CRASH1 */
#define GTASAMF_GAME_RADAR_SPRITES_DINER (17) /* RADAR_SPRITE_DINER */
#define GTASAMF_GAME_RADAR_SPRITES_EMMETGUN (18) /* RADAR_SPRITE_EMMETGUN */
#define GTASAMF_GAME_RADAR_SPRITES_ENEMYATTACK (19) /* RADAR_SPRITE_ENEMYATTACK */
#define GTASAMF_GAME_RADAR_SPRITES_FIRE (20) /* RADAR_SPRITE_FIRE */
#define GTASAMF_GAME_RADAR_SPRITES_GIRLFRIEND (21) /* RADAR_SPRITE_GIRLFRIEND */
#define GTASAMF_GAME_RADAR_SPRITES_HOSPITAL (22) /* RADAR_SPRITE_HOSPITAL */
#define GTASAMF_GAME_RADAR_SPRITES_LOCO (23) /* RADAR_SPRITE_LOCO */
#define GTASAMF_GAME_RADAR_SPRITES_MADDOG (24) /* RADAR_SPRITE_MADDOG */
#define GTASAMF_GAME_RADAR_SPRITES_MAFIA (25) /* RADAR_SPRITE_MAFIA */
#define GTASAMF_GAME_RADAR_SPRITES_MCSTRAP (26) /* RADAR_SPRITE_MCSTRAP */
#define GTASAMF_GAME_RADAR_SPRITES_MOD_GARAGE (27) /* RADAR_SPRITE_MOD_GARAGE */
#define GTASAMF_GAME_RADAR_SPRITES_OGLOC (28) /* RADAR_SPRITE_OGLOC */
#define GTASAMF_GAME_RADAR_SPRITES_PIZZA (29) /* RADAR_SPRITE_PIZZA */
#define GTASAMF_GAME_RADAR_SPRITES_POLICE (30) /* RADAR_SPRITE_POLICE */
#define GTASAMF_GAME_RADAR_SPRITES_PROPERTY_GREEN (31) /* RADAR_SPRITE_PROPERTY_GREEN */
#define GTASAMF_GAME_RADAR_SPRITES_PROPERTY_RED (32) /* RADAR_SPRITE_PROPERTY_RED */
#define GTASAMF_GAME_RADAR_SPRITES_RACE (33) /* RADAR_SPRITE_RACE */
#define GTASAMF_GAME_RADAR_SPRITES_RYDER (34) /* RADAR_SPRITE_RYDER */
#define GTASAMF_GAME_RADAR_SPRITES_SAVEHOUSE (35) /* RADAR_SPRITE_SAVEHOUSE */
#define GTASAMF_GAME_RADAR_SPRITES_SCHOOL (36) /* RADAR_SPRITE_SCHOOL */
#define GTASAMF_GAME_RADAR_SPRITES_MYSTERY (37) /* RADAR_SPRITE_MYSTERY */
#define GTASAMF_GAME_RADAR_SPRITES_SWEET (38) /* RADAR_SPRITE_SWEET */
#define GTASAMF_GAME_RADAR_SPRITES_TATTOO (39) /* RADAR_SPRITE_TATTOO */
#define GTASAMF_GAME_RADAR_SPRITES_TRUTH (40) /* RADAR_SPRITE_TRUTH */
#define GTASAMF_GAME_RADAR_SPRITES_WAYPOINT (41) /* RADAR_SPRITE_WAYPOINT */
#define GTASAMF_GAME_RADAR_SPRITES_TORENO_RANCH (42) /* RADAR_SPRITE_TORENO_RANCH */
#define GTASAMF_GAME_RADAR_SPRITES_TRIADS (43) /* RADAR_SPRITE_TRIADS */
#define GTASAMF_GAME_RADAR_SPRITES_TRIADS_CASINO (44) /* RADAR_SPRITE_TRIADS_CASINO */
#define GTASAMF_GAME_RADAR_SPRITES_TSHIRT (45) /* RADAR_SPRITE_TSHIRT */
#define GTASAMF_GAME_RADAR_SPRITES_WOOZIE (46) /* RADAR_SPRITE_WOOZIE */
#define GTASAMF_GAME_RADAR_SPRITES_ZERO (47) /* RADAR_SPRITE_ZERO */
#define GTASAMF_GAME_RADAR_SPRITES_DATE_DISCO (48) /* RADAR_SPRITE_DATE_DISCO */
#define GTASAMF_GAME_RADAR_SPRITES_DATE_DRINK (49) /* RADAR_SPRITE_DATE_DRINK */
#define GTASAMF_GAME_RADAR_SPRITES_DATE_FOOD (50) /* RADAR_SPRITE_DATE_FOOD */
#define GTASAMF_GAME_RADAR_SPRITES_TRUCK (51) /* RADAR_SPRITE_TRUCK */
#define GTASAMF_GAME_RADAR_SPRITES_CASH (52) /* RADAR_SPRITE_CASH */
#define GTASAMF_GAME_RADAR_SPRITES_FLAG (53) /* RADAR_SPRITE_FLAG */
#define GTASAMF_GAME_RADAR_SPRITES_GYM (54) /* RADAR_SPRITE_GYM */
#define GTASAMF_GAME_RADAR_SPRITES_IMPOUND (55) /* RADAR_SPRITE_IMPOUND */
#define GTASAMF_GAME_RADAR_SPRITES_RUNWAY_LIGHT (56) /* RADAR_SPRITE_RUNWAY_LIGHT */
#define GTASAMF_GAME_RADAR_SPRITES_RUNWAY (57) /* RADAR_SPRITE_RUNWAY */
#define GTASAMF_GAME_RADAR_SPRITES_GANG_B (58) /* RADAR_SPRITE_GANG_B */
#define GTASAMF_GAME_RADAR_SPRITES_GANG_P (59) /* RADAR_SPRITE_GANG_P */
#define GTASAMF_GAME_RADAR_SPRITES_GANG_Y (60) /* RADAR_SPRITE_GANG_Y */
#define GTASAMF_GAME_RADAR_SPRITES_GANG_N (61) /* RADAR_SPRITE_GANG_N */
#define GTASAMF_GAME_RADAR_SPRITES_GANG_G (62) /* RADAR_SPRITE_GANG_G */
#define GTASAMF_GAME_RADAR_SPRITES_SPRAY (63) /* RADAR_SPRITE_SPRAY */
#define GTASAMF_GAME_RADAR_SPRITES_MAX_RADAR_SPRITE_BLIPS (64) /* MAX_RADAR_SPRITE_BLIPS */
#define GTASAMF_GAME_SET_RADAR_SPRITES_COUNT 65
static const gtasamf_game_entry gtasamf_game_set_radar_sprites[65] = {
    {"none", 0},
    {"border", 1},
    {"centre", 2},
    {"map_here", 3},
    {"north", 4},
    {"airyard", 5},
    {"gun", 6},
    {"barbers", 7},
    {"big_smoke", 8},
    {"boatyard", 9},
    {"burgershot", 10},
    {"bulldozer", 11},
    {"cat_pink", 12},
    {"cesar", 13},
    {"chicken", 14},
    {"cj", 15},
    {"crash1", 16},
    {"diner", 17},
    {"emmetgun", 18},
    {"enemyattack", 19},
    {"fire", 20},
    {"girlfriend", 21},
    {"hospital", 22},
    {"loco", 23},
    {"maddog", 24},
    {"mafia", 25},
    {"mcstrap", 26},
    {"mod_garage", 27},
    {"ogloc", 28},
    {"pizza", 29},
    {"police", 30},
    {"property_green", 31},
    {"property_red", 32},
    {"race", 33},
    {"ryder", 34},
    {"savehouse", 35},
    {"school", 36},
    {"mystery", 37},
    {"sweet", 38},
    {"tattoo", 39},
    {"truth", 40},
    {"waypoint", 41},
    {"toreno_ranch", 42},
    {"triads", 43},
    {"triads_casino", 44},
    {"tshirt", 45},
    {"woozie", 46},
    {"zero", 47},
    {"date_disco", 48},
    {"date_drink", 49},
    {"date_food", 50},
    {"truck", 51},
    {"cash", 52},
    {"flag", 53},
    {"gym", 54},
    {"impound", 55},
    {"runway_light", 56},
    {"runway", 57},
    {"gang_b", 58},
    {"gang_p", 59},
    {"gang_y", 60},
    {"gang_n", 61},
    {"gang_g", 62},
    {"spray", 63},
    {"max_radar_sprite_blips", 64},
};

/* blip_types: what a radar blip points at */
#define GTASAMF_GAME_BLIP_TYPES_UNUSED (0) /* BLIPTYPE_UNUSED */
#define GTASAMF_GAME_BLIP_TYPES_CAR (1) /* BLIPTYPE_CAR */
#define GTASAMF_GAME_BLIP_TYPES_CHAR_ (2) /* BLIPTYPE_CHAR */
#define GTASAMF_GAME_BLIP_TYPES_OBJECT (3) /* BLIPTYPE_OBJECT */
#define GTASAMF_GAME_BLIP_TYPES_COORDS (4) /* BLIPTYPE_COORDS */
#define GTASAMF_GAME_BLIP_TYPES_CONTACT (5) /* BLIPTYPE_CONTACT */
#define GTASAMF_GAME_BLIP_TYPES_SEARCHLIGHT (6) /* BLIPTYPE_SEARCHLIGHT */
#define GTASAMF_GAME_BLIP_TYPES_PICKUP (7) /* BLIPTYPE_PICKUP */
#define GTASAMF_GAME_BLIP_TYPES_AIRSTRIP (8) /* BLIPTYPE_AIRSTRIP */
#define GTASAMF_GAME_SET_BLIP_TYPES_COUNT 9
static const gtasamf_game_entry gtasamf_game_set_blip_types[9] = {
    {"unused", 0},
    {"car", 1},
    {"char_", 2},
    {"object", 3},
    {"coords", 4},
    {"contact", 5},
    {"searchlight", 6},
    {"pickup", 7},
    {"airstrip", 8},
};

/* blip_displays: where a blip shows (radar, marker, both) */
#define GTASAMF_GAME_BLIP_DISPLAYS_NEITHER (0) /* BLIPDISPLAY_NEITHER */
#define GTASAMF_GAME_BLIP_DISPLAYS_MARKERONLY (1) /* BLIPDISPLAY_MARKERONLY */
#define GTASAMF_GAME_BLIP_DISPLAYS_BLIPONLY (2) /* BLIPDISPLAY_BLIPONLY */
#define GTASAMF_GAME_BLIP_DISPLAYS_BOTH (3) /* BLIPDISPLAY_BOTH */
#define GTASAMF_GAME_SET_BLIP_DISPLAYS_COUNT 4
static const gtasamf_game_entry gtasamf_game_set_blip_displays[4] = {
    {"neither", 0},
    {"markeronly", 1},
    {"bliponly", 2},
    {"both", 3},
};

/* blip_appearances: a coordinate blip's colour scheme */
#define GTASAMF_GAME_BLIP_APPEARANCES_NORMAL (0) /* COORD_BLIP_APPEARANCE_NORMAL */
#define GTASAMF_GAME_BLIP_APPEARANCES_FRIEND_ (1) /* COORD_BLIP_APPEARANCE_FRIEND */
#define GTASAMF_GAME_BLIP_APPEARANCES_ENEMY (2) /* COORD_BLIP_APPEARANCE_ENEMY */
#define GTASAMF_GAME_SET_BLIP_APPEARANCES_COUNT 3
static const gtasamf_game_entry gtasamf_game_set_blip_appearances[3] = {
    {"normal", 0},
    {"friend_", 1},
    {"enemy", 2},
};

/* blip_heights: a blip above, below or level with the player */
#define GTASAMF_GAME_BLIP_HEIGHTS_HEIGHER_THAN_PLAYER (0) /* BLIP_HEIGHER_THAN_PLAYER */
#define GTASAMF_GAME_BLIP_HEIGHTS_LOWER_THAN_PLAYER (1) /* BLIP_LOWER_THAN_PLAYER */
#define GTASAMF_GAME_BLIP_HEIGHTS_LEVEL_TO_PLAYER (2) /* BLIP_LEVEL_TO_PLAYER */
#define GTASAMF_GAME_SET_BLIP_HEIGHTS_COUNT 3
static const gtasamf_game_entry gtasamf_game_set_blip_heights[3] = {
    {"heigher_than_player", 0},
    {"lower_than_player", 1},
    {"level_to_player", 2},
};

/* vehicle_types: kinds of vehicle (car, bike, heli...) */
#define GTASAMF_GAME_VEHICLE_TYPES_NONE (-1) /* VEHICLE_TYPE_NONE */
#define GTASAMF_GAME_VEHICLE_TYPES_CAR (0) /* VEHICLE_TYPE_CAR */
#define GTASAMF_GAME_VEHICLE_TYPES_MONSTERTRUCK (1) /* VEHICLE_TYPE_MONSTERTRUCK */
#define GTASAMF_GAME_VEHICLE_TYPES_QUADBIKE (2) /* VEHICLE_TYPE_QUADBIKE */
#define GTASAMF_GAME_VEHICLE_TYPES_HELI (3) /* VEHICLE_TYPE_HELI */
#define GTASAMF_GAME_VEHICLE_TYPES_PLANE (4) /* VEHICLE_TYPE_PLANE */
#define GTASAMF_GAME_VEHICLE_TYPES_BOAT (5) /* VEHICLE_TYPE_BOAT */
#define GTASAMF_GAME_VEHICLE_TYPES_TRAIN (6) /* VEHICLE_TYPE_TRAIN */
#define GTASAMF_GAME_VEHICLE_TYPES_NOT_USED (7) /* VEHICLE_TYPE_NOT_USED */
#define GTASAMF_GAME_VEHICLE_TYPES_FAKE_PLANE (8) /* VEHICLE_TYPE_FAKE_PLANE */
#define GTASAMF_GAME_VEHICLE_TYPES_BIKE (9) /* VEHICLE_TYPE_BIKE */
#define GTASAMF_GAME_VEHICLE_TYPES_BMX (10) /* VEHICLE_TYPE_BMX */
#define GTASAMF_GAME_VEHICLE_TYPES_TRAILER (11) /* VEHICLE_TYPE_TRAILER */
#define GTASAMF_GAME_SET_VEHICLE_TYPES_COUNT 13
static const gtasamf_game_entry gtasamf_game_set_vehicle_types[13] = {
    {"none", -1},
    {"car", 0},
    {"monstertruck", 1},
    {"quadbike", 2},
    {"heli", 3},
    {"plane", 4},
    {"boat", 5},
    {"train", 6},
    {"not_used", 7},
    {"fake_plane", 8},
    {"bike", 9},
    {"bmx", 10},
    {"trailer", 11},
};

/* vehicle_upgrade_positions: where a vehicle upgrade goes */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_BONNET (0) /* VEH_UPGRADE_BONNET */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_BONNET_LEFT (1) /* VEH_UPGRADE_BONNET_LEFT */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_BONNET_RIGHT (2) /* VEH_UPGRADE_BONNET_RIGHT */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_BONNET_DAMAGED (3) /* VEH_UPGRADE_BONNET_DAMAGED */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_BONNET_LEFT_DAMAGED (4) /* VEH_UPGRADE_BONNET_LEFT_DAMAGED */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_BONNET_RIGHT_DAMAGED (5) /* VEH_UPGRADE_BONNET_RIGHT_DAMAGED */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_SPOILER (6) /* VEH_UPGRADE_SPOILER */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_SPOILER_DAMAGED (7) /* VEH_UPGRADE_SPOILER_DAMAGED */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_WING_LEFT (8) /* VEH_UPGRADE_WING_LEFT */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_WING_RIGHT (9) /* VEH_UPGRADE_WING_RIGHT */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_FRONTBULLBAR (10) /* VEH_UPGRADE_FRONTBULLBAR */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_BACKBULLBAR (11) /* VEH_UPGRADE_BACKBULLBAR */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_FRONTLIGHTS (12) /* VEH_UPGRADE_FRONTLIGHTS */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_FRONTLIGHTS_DAMAGED (13) /* VEH_UPGRADE_FRONTLIGHTS_DAMAGED */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_ROOF (14) /* VEH_UPGRADE_ROOF */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_NITRO (15) /* VEH_UPGRADE_NITRO */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_HYDRAULICS (16) /* VEH_UPGRADE_HYDRAULICS */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_STEREO (17) /* VEH_UPGRADE_STEREO */
#define GTASAMF_GAME_VEHICLE_UPGRADE_POSITIONS_MAX (18) /* VEH_UPGRADE_MAX */
#define GTASAMF_GAME_SET_VEHICLE_UPGRADE_POSITIONS_COUNT 19
static const gtasamf_game_entry gtasamf_game_set_vehicle_upgrade_positions[19] = {
    {"bonnet", 0},
    {"bonnet_left", 1},
    {"bonnet_right", 2},
    {"bonnet_damaged", 3},
    {"bonnet_left_damaged", 4},
    {"bonnet_right_damaged", 5},
    {"spoiler", 6},
    {"spoiler_damaged", 7},
    {"wing_left", 8},
    {"wing_right", 9},
    {"frontbullbar", 10},
    {"backbullbar", 11},
    {"frontlights", 12},
    {"frontlights_damaged", 13},
    {"roof", 14},
    {"nitro", 15},
    {"hydraulics", 16},
    {"stereo", 17},
    {"max", 18},
};

/* vehicle_upgrades: the vehicle upgrade slots scripts use */
#define GTASAMF_GAME_VEHICLE_UPGRADES_BONNET (0) /* VEHICLE_UPGRADE_BONNET */
#define GTASAMF_GAME_VEHICLE_UPGRADES_BONNET_LEFT_RIGHT (1) /* VEHICLE_UPGRADE_BONNET_LEFT_RIGHT */
#define GTASAMF_GAME_VEHICLE_UPGRADES_SPOILER (2) /* VEHICLE_UPGRADE_SPOILER */
#define GTASAMF_GAME_VEHICLE_UPGRADES_WING (3) /* VEHICLE_UPGRADE_WING */
#define GTASAMF_GAME_VEHICLE_UPGRADES_FRONT_BULLBAR (4) /* VEHICLE_UPGRADE_FRONT_BULLBAR */
#define GTASAMF_GAME_VEHICLE_UPGRADES_REAR_BULLBAR (5) /* VEHICLE_UPGRADE_REAR_BULLBAR */
#define GTASAMF_GAME_VEHICLE_UPGRADES_FRONT_LIGHTS (6) /* VEHICLE_UPGRADE_FRONT_LIGHTS */
#define GTASAMF_GAME_VEHICLE_UPGRADES_ROOF (7) /* VEHICLE_UPGRADE_ROOF */
#define GTASAMF_GAME_VEHICLE_UPGRADES_NITRO (8) /* VEHICLE_UPGRADE_NITRO */
#define GTASAMF_GAME_VEHICLE_UPGRADES_HYDRAULICS (9) /* VEHICLE_UPGRADE_HYDRAULICS */
#define GTASAMF_GAME_VEHICLE_UPGRADES_STEREO (10) /* VEHICLE_UPGRADE_STEREO */
#define GTASAMF_GAME_VEHICLE_UPGRADES_VEHICLE_REPLACEMENT_CHASSIS (11) /* VEHICLE_REPLACEMENT_CHASSIS */
#define GTASAMF_GAME_VEHICLE_UPGRADES_VEHICLE_REPLACEMENT_WHEEL (12) /* VEHICLE_REPLACEMENT_WHEEL */
#define GTASAMF_GAME_VEHICLE_UPGRADES_VEHICLE_REPLACEMENT_EXHAUST (13) /* VEHICLE_REPLACEMENT_EXHAUST */
#define GTASAMF_GAME_VEHICLE_UPGRADES_VEHICLE_REPLACEMENT_FRONT_BUMPER (14) /* VEHICLE_REPLACEMENT_FRONT_BUMPER */
#define GTASAMF_GAME_VEHICLE_UPGRADES_VEHICLE_REPLACEMENT_REAR_BUMPER (15) /* VEHICLE_REPLACEMENT_REAR_BUMPER */
#define GTASAMF_GAME_VEHICLE_UPGRADES_VEHICLE_REPLACEMENT_MISC (16) /* VEHICLE_REPLACEMENT_MISC */
#define GTASAMF_GAME_SET_VEHICLE_UPGRADES_COUNT 17
static const gtasamf_game_entry gtasamf_game_set_vehicle_upgrades[17] = {
    {"bonnet", 0},
    {"bonnet_left_right", 1},
    {"spoiler", 2},
    {"wing", 3},
    {"front_bullbar", 4},
    {"rear_bullbar", 5},
    {"front_lights", 6},
    {"roof", 7},
    {"nitro", 8},
    {"hydraulics", 9},
    {"stereo", 10},
    {"vehicle_replacement_chassis", 11},
    {"vehicle_replacement_wheel", 12},
    {"vehicle_replacement_exhaust", 13},
    {"vehicle_replacement_front_bumper", 14},
    {"vehicle_replacement_rear_bumper", 15},
    {"vehicle_replacement_misc", 16},
};

/* handling_ids: handling.cfg's vehicle handling entries */
#define GTASAMF_GAME_HANDLING_IDS_LANDSTAL (0) /* VT_LANDSTAL */
#define GTASAMF_GAME_HANDLING_IDS_BRAVURA (1) /* VT_BRAVURA */
#define GTASAMF_GAME_HANDLING_IDS_BUFFALO (2) /* VT_BUFFALO */
#define GTASAMF_GAME_HANDLING_IDS_LINERUN (3) /* VT_LINERUN */
#define GTASAMF_GAME_HANDLING_IDS_PEREN (4) /* VT_PEREN */
#define GTASAMF_GAME_HANDLING_IDS_SENTINEL (5) /* VT_SENTINEL */
#define GTASAMF_GAME_HANDLING_IDS_DUMPER (6) /* VT_DUMPER */
#define GTASAMF_GAME_HANDLING_IDS_FIRETRUK (7) /* VT_FIRETRUK */
#define GTASAMF_GAME_HANDLING_IDS_TRASH (8) /* VT_TRASH */
#define GTASAMF_GAME_HANDLING_IDS_STRETCH (9) /* VT_STRETCH */
#define GTASAMF_GAME_HANDLING_IDS_MANANA (10) /* VT_MANANA */
#define GTASAMF_GAME_HANDLING_IDS_INFERNUS (11) /* VT_INFERNUS */
#define GTASAMF_GAME_HANDLING_IDS_VOODOO (12) /* VT_VOODOO */
#define GTASAMF_GAME_HANDLING_IDS_PONY (13) /* VT_PONY */
#define GTASAMF_GAME_HANDLING_IDS_MULE (14) /* VT_MULE */
#define GTASAMF_GAME_HANDLING_IDS_CHEETAH (15) /* VT_CHEETAH */
#define GTASAMF_GAME_HANDLING_IDS_AMBULAN (16) /* VT_AMBULAN */
#define GTASAMF_GAME_HANDLING_IDS_MOONBEAM (17) /* VT_MOONBEAM */
#define GTASAMF_GAME_HANDLING_IDS_ESPERANT (18) /* VT_ESPERANT */
#define GTASAMF_GAME_HANDLING_IDS_TAXI (19) /* VT_TAXI */
#define GTASAMF_GAME_HANDLING_IDS_WASHINGTON (20) /* VT_WASHINGTON */
#define GTASAMF_GAME_HANDLING_IDS_BOBCAT (21) /* VT_BOBCAT */
#define GTASAMF_GAME_HANDLING_IDS_MRWHOOP (22) /* VT_MRWHOOP */
#define GTASAMF_GAME_HANDLING_IDS_BFINJECT (23) /* VT_BFINJECT */
#define GTASAMF_GAME_HANDLING_IDS_PREMIER (24) /* VT_PREMIER */
#define GTASAMF_GAME_HANDLING_IDS_ENFORCER (25) /* VT_ENFORCER */
#define GTASAMF_GAME_HANDLING_IDS_SECURICA (26) /* VT_SECURICA */
#define GTASAMF_GAME_HANDLING_IDS_BANSHEE (27) /* VT_BANSHEE */
#define GTASAMF_GAME_HANDLING_IDS_BUS (28) /* VT_BUS */
#define GTASAMF_GAME_HANDLING_IDS_RHINO (29) /* VT_RHINO */
#define GTASAMF_GAME_HANDLING_IDS_BARRACKS (30) /* VT_BARRACKS */
#define GTASAMF_GAME_HANDLING_IDS_HOTKNIFE (31) /* VT_HOTKNIFE */
#define GTASAMF_GAME_HANDLING_IDS_ARTICT1 (32) /* VT_ARTICT1 */
#define GTASAMF_GAME_HANDLING_IDS_PREVION (33) /* VT_PREVION */
#define GTASAMF_GAME_HANDLING_IDS_COACH (34) /* VT_COACH */
#define GTASAMF_GAME_HANDLING_IDS_CABBIE (35) /* VT_CABBIE */
#define GTASAMF_GAME_HANDLING_IDS_STALLION (36) /* VT_STALLION */
#define GTASAMF_GAME_HANDLING_IDS_RUMPO (37) /* VT_RUMPO */
#define GTASAMF_GAME_HANDLING_IDS_RCBANDIT (38) /* VT_RCBANDIT */
#define GTASAMF_GAME_HANDLING_IDS_ROMERO (39) /* VT_ROMERO */
#define GTASAMF_GAME_HANDLING_IDS_PACKER (40) /* VT_PACKER */
#define GTASAMF_GAME_HANDLING_IDS_MONSTER (41) /* VT_MONSTER */
#define GTASAMF_GAME_HANDLING_IDS_ADMIRAL (42) /* VT_ADMIRAL */
#define GTASAMF_GAME_HANDLING_IDS_TRAM (43) /* VT_TRAM */
#define GTASAMF_GAME_HANDLING_IDS_AIRTRAIN (44) /* VT_AIRTRAIN */
#define GTASAMF_GAME_HANDLING_IDS_ARTICT2 (45) /* VT_ARTICT2 */
#define GTASAMF_GAME_HANDLING_IDS_TURISMO (46) /* VT_TURISMO */
#define GTASAMF_GAME_HANDLING_IDS_FLATBED (47) /* VT_FLATBED */
#define GTASAMF_GAME_HANDLING_IDS_YANKEE (48) /* VT_YANKEE */
#define GTASAMF_GAME_HANDLING_IDS_GOLFCART (49) /* VT_GOLFCART */
#define GTASAMF_GAME_HANDLING_IDS_SOLAIR (50) /* VT_SOLAIR */
#define GTASAMF_GAME_HANDLING_IDS_TOPFUN (51) /* VT_TOPFUN */
#define GTASAMF_GAME_HANDLING_IDS_GLENDALE (52) /* VT_GLENDALE */
#define GTASAMF_GAME_HANDLING_IDS_OCEANIC (53) /* VT_OCEANIC */
#define GTASAMF_GAME_HANDLING_IDS_PATRIOT (54) /* VT_PATRIOT */
#define GTASAMF_GAME_HANDLING_IDS_HERMES (55) /* VT_HERMES */
#define GTASAMF_GAME_HANDLING_IDS_SABRE (56) /* VT_SABRE */
#define GTASAMF_GAME_HANDLING_IDS_ZR350 (57) /* VT_ZR350 */
#define GTASAMF_GAME_HANDLING_IDS_WALTON (58) /* VT_WALTON */
#define GTASAMF_GAME_HANDLING_IDS_REGINA (59) /* VT_REGINA */
#define GTASAMF_GAME_HANDLING_IDS_COMET (60) /* VT_COMET */
#define GTASAMF_GAME_HANDLING_IDS_BURRITO (61) /* VT_BURRITO */
#define GTASAMF_GAME_HANDLING_IDS_CAMPER (62) /* VT_CAMPER */
#define GTASAMF_GAME_HANDLING_IDS_BAGGAGE (63) /* VT_BAGGAGE */
#define GTASAMF_GAME_HANDLING_IDS_DOZER (64) /* VT_DOZER */
#define GTASAMF_GAME_HANDLING_IDS_RANCHER (65) /* VT_RANCHER */
#define GTASAMF_GAME_HANDLING_IDS_FBIRANCHER (66) /* VT_FBIRANCHER */
#define GTASAMF_GAME_HANDLING_IDS_VIRGO (67) /* VT_VIRGO */
#define GTASAMF_GAME_HANDLING_IDS_GREENWOOD (68) /* VT_GREENWOOD */
#define GTASAMF_GAME_HANDLING_IDS_HOTRING (69) /* VT_HOTRING */
#define GTASAMF_GAME_HANDLING_IDS_SANDKING (70) /* VT_SANDKING */
#define GTASAMF_GAME_HANDLING_IDS_BLISTAC (71) /* VT_BLISTAC */
#define GTASAMF_GAME_HANDLING_IDS_BOXVILLE (72) /* VT_BOXVILLE */
#define GTASAMF_GAME_HANDLING_IDS_BENSON (73) /* VT_BENSON */
#define GTASAMF_GAME_HANDLING_IDS_MESA (74) /* VT_MESA */
#define GTASAMF_GAME_HANDLING_IDS_BLOODRA (75) /* VT_BLOODRA */
#define GTASAMF_GAME_HANDLING_IDS_BLOODRB (76) /* VT_BLOODRB */
#define GTASAMF_GAME_HANDLING_IDS_SUPERGT (77) /* VT_SUPERGT */
#define GTASAMF_GAME_HANDLING_IDS_ELEGANT (78) /* VT_ELEGANT */
#define GTASAMF_GAME_HANDLING_IDS_JOURNEY (79) /* VT_JOURNEY */
#define GTASAMF_GAME_HANDLING_IDS_PETROL (80) /* VT_PETROL */
#define GTASAMF_GAME_HANDLING_IDS_RDTRAIN (81) /* VT_RDTRAIN */
#define GTASAMF_GAME_HANDLING_IDS_NEBULA (82) /* VT_NEBULA */
#define GTASAMF_GAME_HANDLING_IDS_MAJESTIC (83) /* VT_MAJESTIC */
#define GTASAMF_GAME_HANDLING_IDS_BUCCANEE (84) /* VT_BUCCANEE */
#define GTASAMF_GAME_HANDLING_IDS_CEMENT (85) /* VT_CEMENT */
#define GTASAMF_GAME_HANDLING_IDS_TOWTRUCK (86) /* VT_TOWTRUCK */
#define GTASAMF_GAME_HANDLING_IDS_FORTUNE (87) /* VT_FORTUNE */
#define GTASAMF_GAME_HANDLING_IDS_CADRONA (88) /* VT_CADRONA */
#define GTASAMF_GAME_HANDLING_IDS_FBITRUCK (89) /* VT_FBITRUCK */
#define GTASAMF_GAME_HANDLING_IDS_WILLARD (90) /* VT_WILLARD */
#define GTASAMF_GAME_HANDLING_IDS_FORKLIFT (91) /* VT_FORKLIFT */
#define GTASAMF_GAME_HANDLING_IDS_TRACTOR (92) /* VT_TRACTOR */
#define GTASAMF_GAME_HANDLING_IDS_COMBINE (93) /* VT_COMBINE */
#define GTASAMF_GAME_HANDLING_IDS_FELTZER (94) /* VT_FELTZER */
#define GTASAMF_GAME_HANDLING_IDS_REMINGTON (95) /* VT_REMINGTON */
#define GTASAMF_GAME_HANDLING_IDS_SLAMVAN (96) /* VT_SLAMVAN */
#define GTASAMF_GAME_HANDLING_IDS_BLADE (97) /* VT_BLADE */
#define GTASAMF_GAME_HANDLING_IDS_FREIGHT (98) /* VT_FREIGHT */
#define GTASAMF_GAME_HANDLING_IDS_STREAK (99) /* VT_STREAK */
#define GTASAMF_GAME_HANDLING_IDS_VINCENT (100) /* VT_VINCENT */
#define GTASAMF_GAME_HANDLING_IDS_BULLET (101) /* VT_BULLET */
#define GTASAMF_GAME_HANDLING_IDS_CLOVER (102) /* VT_CLOVER */
#define GTASAMF_GAME_HANDLING_IDS_SADLER (103) /* VT_SADLER */
#define GTASAMF_GAME_HANDLING_IDS_RANGER (104) /* VT_RANGER */
#define GTASAMF_GAME_HANDLING_IDS_HUSTLER (105) /* VT_HUSTLER */
#define GTASAMF_GAME_HANDLING_IDS_INTRUDER (106) /* VT_INTRUDER */
#define GTASAMF_GAME_HANDLING_IDS_PRIMO (107) /* VT_PRIMO */
#define GTASAMF_GAME_HANDLING_IDS_TAMPA (108) /* VT_TAMPA */
#define GTASAMF_GAME_HANDLING_IDS_SUNRISE (109) /* VT_SUNRISE */
#define GTASAMF_GAME_HANDLING_IDS_MERIT (110) /* VT_MERIT */
#define GTASAMF_GAME_HANDLING_IDS_UTILITY (111) /* VT_UTILITY */
#define GTASAMF_GAME_HANDLING_IDS_YOSEMITE (112) /* VT_YOSEMITE */
#define GTASAMF_GAME_HANDLING_IDS_WINDSOR (113) /* VT_WINDSOR */
#define GTASAMF_GAME_HANDLING_IDS_MONSTER_A (114) /* VT_MONSTER_A */
#define GTASAMF_GAME_HANDLING_IDS_MONSTER_B (115) /* VT_MONSTER_B */
#define GTASAMF_GAME_HANDLING_IDS_URANUS (116) /* VT_URANUS */
#define GTASAMF_GAME_HANDLING_IDS_JESTER (117) /* VT_JESTER */
#define GTASAMF_GAME_HANDLING_IDS_SULTAN (118) /* VT_SULTAN */
#define GTASAMF_GAME_HANDLING_IDS_STRATUM (119) /* VT_STRATUM */
#define GTASAMF_GAME_HANDLING_IDS_ELEGY (120) /* VT_ELEGY */
#define GTASAMF_GAME_HANDLING_IDS_TIGER (121) /* VT_TIGER */
#define GTASAMF_GAME_HANDLING_IDS_FLASH (122) /* VT_FLASH */
#define GTASAMF_GAME_HANDLING_IDS_TAHOMA (123) /* VT_TAHOMA */
#define GTASAMF_GAME_HANDLING_IDS_SAVANNA (124) /* VT_SAVANNA */
#define GTASAMF_GAME_HANDLING_IDS_BANDITO (125) /* VT_BANDITO */
#define GTASAMF_GAME_HANDLING_IDS_FREIFLAT (126) /* VT_FREIFLAT */
#define GTASAMF_GAME_HANDLING_IDS_STREAKC (127) /* VT_STREAKC */
#define GTASAMF_GAME_HANDLING_IDS_KART (128) /* VT_KART */
#define GTASAMF_GAME_HANDLING_IDS_MOWER (129) /* VT_MOWER */
#define GTASAMF_GAME_HANDLING_IDS_DUNE (130) /* VT_DUNE */
#define GTASAMF_GAME_HANDLING_IDS_SWEEPER (131) /* VT_SWEEPER */
#define GTASAMF_GAME_HANDLING_IDS_BROADWAY (132) /* VT_BROADWAY */
#define GTASAMF_GAME_HANDLING_IDS_TORNADO (133) /* VT_TORNADO */
#define GTASAMF_GAME_HANDLING_IDS_DFT30 (134) /* VT_DFT30 */
#define GTASAMF_GAME_HANDLING_IDS_HUNTLEY (135) /* VT_HUNTLEY */
#define GTASAMF_GAME_HANDLING_IDS_STAFFORD (136) /* VT_STAFFORD */
#define GTASAMF_GAME_HANDLING_IDS_NEWSVAN (137) /* VT_NEWSVAN */
#define GTASAMF_GAME_HANDLING_IDS_TUG (138) /* VT_TUG */
#define GTASAMF_GAME_HANDLING_IDS_PETROTR (139) /* VT_PETROTR */
#define GTASAMF_GAME_HANDLING_IDS_EMPEROR (140) /* VT_EMPEROR */
#define GTASAMF_GAME_HANDLING_IDS_FLOAT_ (141) /* VT_FLOAT */
#define GTASAMF_GAME_HANDLING_IDS_EUROS (142) /* VT_EUROS */
#define GTASAMF_GAME_HANDLING_IDS_HOTDOG (143) /* VT_HOTDOG */
#define GTASAMF_GAME_HANDLING_IDS_CLUB (144) /* VT_CLUB */
#define GTASAMF_GAME_HANDLING_IDS_ARTICT3 (145) /* VT_ARTICT3 */
#define GTASAMF_GAME_HANDLING_IDS_RCCAM (146) /* VT_RCCAM */
#define GTASAMF_GAME_HANDLING_IDS_POLICE_SF (147) /* VT_POLICE_SF */
#define GTASAMF_GAME_HANDLING_IDS_POLICE_LS (148) /* VT_POLICE_LS */
#define GTASAMF_GAME_HANDLING_IDS_POLICE_VG (149) /* VT_POLICE_VG */
#define GTASAMF_GAME_HANDLING_IDS_POLRANGER (150) /* VT_POLRANGER */
#define GTASAMF_GAME_HANDLING_IDS_PICADOR (151) /* VT_PICADOR */
#define GTASAMF_GAME_HANDLING_IDS_SWATVAN (152) /* VT_SWATVAN */
#define GTASAMF_GAME_HANDLING_IDS_ALPHA (153) /* VT_ALPHA */
#define GTASAMF_GAME_HANDLING_IDS_PHEONIX (154) /* VT_PHEONIX */
#define GTASAMF_GAME_HANDLING_IDS_BAGBOXA (155) /* VT_BAGBOXA */
#define GTASAMF_GAME_HANDLING_IDS_BAGBOXB (156) /* VT_BAGBOXB */
#define GTASAMF_GAME_HANDLING_IDS_TUGSTAIR (157) /* VT_TUGSTAIR */
#define GTASAMF_GAME_HANDLING_IDS_BOXBURG (158) /* VT_BOXBURG */
#define GTASAMF_GAME_HANDLING_IDS_FARMTR1 (159) /* VT_FARMTR1 */
#define GTASAMF_GAME_HANDLING_IDS_UTILTR1 (160) /* VT_UTILTR1 */
#define GTASAMF_GAME_HANDLING_IDS_ROLLER (161) /* VT_ROLLER */
#define GTASAMF_GAME_HANDLING_IDS_BIKE (162) /* VT_BIKE */
#define GTASAMF_GAME_HANDLING_IDS_MOPED (163) /* VT_MOPED */
#define GTASAMF_GAME_HANDLING_IDS_DIRTBIKE (164) /* VT_DIRTBIKE */
#define GTASAMF_GAME_HANDLING_IDS_FCR900 (165) /* VT_FCR900 */
#define GTASAMF_GAME_HANDLING_IDS_NRG500 (166) /* VT_NRG500 */
#define GTASAMF_GAME_HANDLING_IDS_HPV1000 (167) /* VT_HPV1000 */
#define GTASAMF_GAME_HANDLING_IDS_BF400 (168) /* VT_BF400 */
#define GTASAMF_GAME_HANDLING_IDS_WAYFARER (169) /* VT_WAYFARER */
#define GTASAMF_GAME_HANDLING_IDS_QUADBIKE (170) /* VT_QUADBIKE */
#define GTASAMF_GAME_HANDLING_IDS_BMX (171) /* VT_BMX */
#define GTASAMF_GAME_HANDLING_IDS_CHOPPERBIKE (172) /* VT_CHOPPERBIKE */
#define GTASAMF_GAME_HANDLING_IDS_MTB (173) /* VT_MTB */
#define GTASAMF_GAME_HANDLING_IDS_FREEWAY (174) /* VT_FREEWAY */
#define GTASAMF_GAME_HANDLING_IDS_PREDATOR (175) /* VT_PREDATOR */
#define GTASAMF_GAME_HANDLING_IDS_SPEEDER (176) /* VT_SPEEDER */
#define GTASAMF_GAME_HANDLING_IDS_REEFER (177) /* VT_REEFER */
#define GTASAMF_GAME_HANDLING_IDS_RIO (178) /* VT_RIO */
#define GTASAMF_GAME_HANDLING_IDS_SQUALO (179) /* VT_SQUALO */
#define GTASAMF_GAME_HANDLING_IDS_TROPIC (180) /* VT_TROPIC */
#define GTASAMF_GAME_HANDLING_IDS_COASTGUARD (181) /* VT_COASTGUARD */
#define GTASAMF_GAME_HANDLING_IDS_DINGHY (182) /* VT_DINGHY */
#define GTASAMF_GAME_HANDLING_IDS_MARQUIS (183) /* VT_MARQUIS */
#define GTASAMF_GAME_HANDLING_IDS_CUPBOAT (184) /* VT_CUPBOAT */
#define GTASAMF_GAME_HANDLING_IDS_LAUNCH (185) /* VT_LAUNCH */
#define GTASAMF_GAME_HANDLING_IDS_SEAPLANE (186) /* VT_SEAPLANE */
#define GTASAMF_GAME_HANDLING_IDS_VORTEX (187) /* VT_VORTEX */
#define GTASAMF_GAME_HANDLING_IDS_RUSTLER (188) /* VT_RUSTLER */
#define GTASAMF_GAME_HANDLING_IDS_BEAGLE (189) /* VT_BEAGLE */
#define GTASAMF_GAME_HANDLING_IDS_CROPDUST (190) /* VT_CROPDUST */
#define GTASAMF_GAME_HANDLING_IDS_STUNT (191) /* VT_STUNT */
#define GTASAMF_GAME_HANDLING_IDS_SHAMAL (192) /* VT_SHAMAL */
#define GTASAMF_GAME_HANDLING_IDS_HYDRA (193) /* VT_HYDRA */
#define GTASAMF_GAME_HANDLING_IDS_NEVADA (194) /* VT_NEVADA */
#define GTASAMF_GAME_HANDLING_IDS_AT400 (195) /* VT_AT400 */
#define GTASAMF_GAME_HANDLING_IDS_ANDROM (196) /* VT_ANDROM */
#define GTASAMF_GAME_HANDLING_IDS_DODO (197) /* VT_DODO */
#define GTASAMF_GAME_HANDLING_IDS_SPARROW (198) /* VT_SPARROW */
#define GTASAMF_GAME_HANDLING_IDS_SEASPARROW (199) /* VT_SEASPARROW */
#define GTASAMF_GAME_HANDLING_IDS_MAVERICK (200) /* VT_MAVERICK */
#define GTASAMF_GAME_HANDLING_IDS_COASTMAV (201) /* VT_COASTMAV */
#define GTASAMF_GAME_HANDLING_IDS_POLICEMAV (202) /* VT_POLICEMAV */
#define GTASAMF_GAME_HANDLING_IDS_HUNTER (203) /* VT_HUNTER */
#define GTASAMF_GAME_HANDLING_IDS_LEVIATHN (204) /* VT_LEVIATHN */
#define GTASAMF_GAME_HANDLING_IDS_CARGOBOB (205) /* VT_CARGOBOB */
#define GTASAMF_GAME_HANDLING_IDS_RAINDANC (206) /* VT_RAINDANC */
#define GTASAMF_GAME_HANDLING_IDS_RCBARON (207) /* VT_RCBARON */
#define GTASAMF_GAME_HANDLING_IDS_RCGOBLIN (208) /* VT_RCGOBLIN */
#define GTASAMF_GAME_HANDLING_IDS_RCRAIDER (209) /* VT_RCRAIDER */
#define GTASAMF_GAME_HANDLING_IDS_MAX (210) /* VT_MAX */
#define GTASAMF_GAME_SET_HANDLING_IDS_COUNT 211
static const gtasamf_game_entry gtasamf_game_set_handling_ids[211] = {
    {"landstal", 0},
    {"bravura", 1},
    {"buffalo", 2},
    {"linerun", 3},
    {"peren", 4},
    {"sentinel", 5},
    {"dumper", 6},
    {"firetruk", 7},
    {"trash", 8},
    {"stretch", 9},
    {"manana", 10},
    {"infernus", 11},
    {"voodoo", 12},
    {"pony", 13},
    {"mule", 14},
    {"cheetah", 15},
    {"ambulan", 16},
    {"moonbeam", 17},
    {"esperant", 18},
    {"taxi", 19},
    {"washington", 20},
    {"bobcat", 21},
    {"mrwhoop", 22},
    {"bfinject", 23},
    {"premier", 24},
    {"enforcer", 25},
    {"securica", 26},
    {"banshee", 27},
    {"bus", 28},
    {"rhino", 29},
    {"barracks", 30},
    {"hotknife", 31},
    {"artict1", 32},
    {"previon", 33},
    {"coach", 34},
    {"cabbie", 35},
    {"stallion", 36},
    {"rumpo", 37},
    {"rcbandit", 38},
    {"romero", 39},
    {"packer", 40},
    {"monster", 41},
    {"admiral", 42},
    {"tram", 43},
    {"airtrain", 44},
    {"artict2", 45},
    {"turismo", 46},
    {"flatbed", 47},
    {"yankee", 48},
    {"golfcart", 49},
    {"solair", 50},
    {"topfun", 51},
    {"glendale", 52},
    {"oceanic", 53},
    {"patriot", 54},
    {"hermes", 55},
    {"sabre", 56},
    {"zr350", 57},
    {"walton", 58},
    {"regina", 59},
    {"comet", 60},
    {"burrito", 61},
    {"camper", 62},
    {"baggage", 63},
    {"dozer", 64},
    {"rancher", 65},
    {"fbirancher", 66},
    {"virgo", 67},
    {"greenwood", 68},
    {"hotring", 69},
    {"sandking", 70},
    {"blistac", 71},
    {"boxville", 72},
    {"benson", 73},
    {"mesa", 74},
    {"bloodra", 75},
    {"bloodrb", 76},
    {"supergt", 77},
    {"elegant", 78},
    {"journey", 79},
    {"petrol", 80},
    {"rdtrain", 81},
    {"nebula", 82},
    {"majestic", 83},
    {"buccanee", 84},
    {"cement", 85},
    {"towtruck", 86},
    {"fortune", 87},
    {"cadrona", 88},
    {"fbitruck", 89},
    {"willard", 90},
    {"forklift", 91},
    {"tractor", 92},
    {"combine", 93},
    {"feltzer", 94},
    {"remington", 95},
    {"slamvan", 96},
    {"blade", 97},
    {"freight", 98},
    {"streak", 99},
    {"vincent", 100},
    {"bullet", 101},
    {"clover", 102},
    {"sadler", 103},
    {"ranger", 104},
    {"hustler", 105},
    {"intruder", 106},
    {"primo", 107},
    {"tampa", 108},
    {"sunrise", 109},
    {"merit", 110},
    {"utility", 111},
    {"yosemite", 112},
    {"windsor", 113},
    {"monster_a", 114},
    {"monster_b", 115},
    {"uranus", 116},
    {"jester", 117},
    {"sultan", 118},
    {"stratum", 119},
    {"elegy", 120},
    {"tiger", 121},
    {"flash", 122},
    {"tahoma", 123},
    {"savanna", 124},
    {"bandito", 125},
    {"freiflat", 126},
    {"streakc", 127},
    {"kart", 128},
    {"mower", 129},
    {"dune", 130},
    {"sweeper", 131},
    {"broadway", 132},
    {"tornado", 133},
    {"dft30", 134},
    {"huntley", 135},
    {"stafford", 136},
    {"newsvan", 137},
    {"tug", 138},
    {"petrotr", 139},
    {"emperor", 140},
    {"float_", 141},
    {"euros", 142},
    {"hotdog", 143},
    {"club", 144},
    {"artict3", 145},
    {"rccam", 146},
    {"police_sf", 147},
    {"police_ls", 148},
    {"police_vg", 149},
    {"polranger", 150},
    {"picador", 151},
    {"swatvan", 152},
    {"alpha", 153},
    {"pheonix", 154},
    {"bagboxa", 155},
    {"bagboxb", 156},
    {"tugstair", 157},
    {"boxburg", 158},
    {"farmtr1", 159},
    {"utiltr1", 160},
    {"roller", 161},
    {"bike", 162},
    {"moped", 163},
    {"dirtbike", 164},
    {"fcr900", 165},
    {"nrg500", 166},
    {"hpv1000", 167},
    {"bf400", 168},
    {"wayfarer", 169},
    {"quadbike", 170},
    {"bmx", 171},
    {"chopperbike", 172},
    {"mtb", 173},
    {"freeway", 174},
    {"predator", 175},
    {"speeder", 176},
    {"reefer", 177},
    {"rio", 178},
    {"squalo", 179},
    {"tropic", 180},
    {"coastguard", 181},
    {"dinghy", 182},
    {"marquis", 183},
    {"cupboat", 184},
    {"launch", 185},
    {"seaplane", 186},
    {"vortex", 187},
    {"rustler", 188},
    {"beagle", 189},
    {"cropdust", 190},
    {"stunt", 191},
    {"shamal", 192},
    {"hydra", 193},
    {"nevada", 194},
    {"at400", 195},
    {"androm", 196},
    {"dodo", 197},
    {"sparrow", 198},
    {"seasparrow", 199},
    {"maverick", 200},
    {"coastmav", 201},
    {"policemav", 202},
    {"hunter", 203},
    {"leviathn", 204},
    {"cargobob", 205},
    {"raindanc", 206},
    {"rcbaron", 207},
    {"rcgoblin", 208},
    {"rcraider", 209},
    {"max", 210},
};

/* handling_flags: handling.cfg's handling flags (bits) */
#define GTASAMF_GAME_HANDLING_FLAGS__1GEAR_BOOST (1) /* HF_1GEAR_BOOST */
#define GTASAMF_GAME_HANDLING_FLAGS__2GEAR_BOOST (2) /* HF_2GEAR_BOOST */
#define GTASAMF_GAME_HANDLING_FLAGS_NPC_ANTI_ROLL (4) /* HF_NPC_ANTI_ROLL */
#define GTASAMF_GAME_HANDLING_FLAGS_NPC_NEUTRAL_HANDLING (8) /* HF_NPC_NEUTRAL_HANDLING */
#define GTASAMF_GAME_HANDLING_FLAGS_NO_HANDBRAKE (16) /* HF_NO_HANDBRAKE */
#define GTASAMF_GAME_HANDLING_FLAGS_STEER_REARWHEELS (32) /* HF_STEER_REARWHEELS */
#define GTASAMF_GAME_HANDLING_FLAGS_HANDBRAKE_REARWHEELSTEER (64) /* HF_HANDBRAKE_REARWHEELSTEER */
#define GTASAMF_GAME_HANDLING_FLAGS_ALT_STEERING_OPTION (128) /* HF_ALT_STEERING_OPTION */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_F_NARROW_X2 (256) /* HF_WHEEL_F_NARROW_X2 */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_F_NARROW (512) /* HF_WHEEL_F_NARROW */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_F_WIDE (1024) /* HF_WHEEL_F_WIDE */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_F_WIDE_X2 (2048) /* HF_WHEEL_F_WIDE_X2 */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_R_NARROW_X2 (4096) /* HF_WHEEL_R_NARROW_X2 */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_R_NARROW (8192) /* HF_WHEEL_R_NARROW */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_R_WIDE (16384) /* HF_WHEEL_R_WIDE */
#define GTASAMF_GAME_HANDLING_FLAGS_WHEEL_R_WIDE_X2 (32768) /* HF_WHEEL_R_WIDE_X2 */
#define GTASAMF_GAME_HANDLING_FLAGS_HYDRAULICS_GEOMETRY (65536) /* HF_HYDRAULICS_GEOMETRY */
#define GTASAMF_GAME_HANDLING_FLAGS_HYDRAULICS_INSTALLED (131072) /* HF_HYDRAULICS_INSTALLED */
#define GTASAMF_GAME_HANDLING_FLAGS_HYDRAULICS_NOT_AVAILABLE (262144) /* HF_HYDRAULICS_NOT_AVAILABLE */
#define GTASAMF_GAME_HANDLING_FLAGS_NOS_INSTALLED (524288) /* HF_NOS_INSTALLED */
#define GTASAMF_GAME_HANDLING_FLAGS_OFFROAD_ABILITIES (1048576) /* HF_OFFROAD_ABILITIES */
#define GTASAMF_GAME_HANDLING_FLAGS_OFFROAD_ABILITIES_X2 (2097152) /* HF_OFFROAD_ABILITIES_X2 */
#define GTASAMF_GAME_HANDLING_FLAGS_HALOGEN_LIGHTS (4194304) /* HF_HALOGEN_LIGHTS */
#define GTASAMF_GAME_HANDLING_FLAGS_PROCESS_REARWHEEL_1ST (8388608) /* HF_PROCESS_REARWHEEL_1ST */
#define GTASAMF_GAME_HANDLING_FLAGS_USE_TOPSPEED_LIMIT (16777216) /* HF_USE_TOPSPEED_LIMIT */
#define GTASAMF_GAME_HANDLING_FLAGS_LOW_RIDER (33554432) /* HF_LOW_RIDER */
#define GTASAMF_GAME_HANDLING_FLAGS_STREET_RACER (67108864) /* HF_STREET_RACER */
#define GTASAMF_GAME_HANDLING_FLAGS_SWINGING_CHASSIS (268435456) /* HF_SWINGING_CHASSIS */
#define GTASAMF_GAME_HANDLING_FLAGS_LAST_AVAILABLE_FLAG ((-2147483647 - 1)) /* HF_LAST_AVAILABLE_FLAG */
#define GTASAMF_GAME_SET_HANDLING_FLAGS_COUNT 29
static const gtasamf_game_entry gtasamf_game_set_handling_flags[29] = {
    {"_1gear_boost", 1},
    {"_2gear_boost", 2},
    {"npc_anti_roll", 4},
    {"npc_neutral_handling", 8},
    {"no_handbrake", 16},
    {"steer_rearwheels", 32},
    {"handbrake_rearwheelsteer", 64},
    {"alt_steering_option", 128},
    {"wheel_f_narrow_x2", 256},
    {"wheel_f_narrow", 512},
    {"wheel_f_wide", 1024},
    {"wheel_f_wide_x2", 2048},
    {"wheel_r_narrow_x2", 4096},
    {"wheel_r_narrow", 8192},
    {"wheel_r_wide", 16384},
    {"wheel_r_wide_x2", 32768},
    {"hydraulics_geometry", 65536},
    {"hydraulics_installed", 131072},
    {"hydraulics_not_available", 262144},
    {"nos_installed", 524288},
    {"offroad_abilities", 1048576},
    {"offroad_abilities_x2", 2097152},
    {"halogen_lights", 4194304},
    {"process_rearwheel_1st", 8388608},
    {"use_topspeed_limit", 16777216},
    {"low_rider", 33554432},
    {"street_racer", 67108864},
    {"swinging_chassis", 268435456},
    {"last_available_flag", (-2147483647 - 1)},
};

/* vehicle_model_flags: handling.cfg's model flags (bits) */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_VAN (1) /* MF_IS_VAN */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_BUS (2) /* MF_IS_BUS */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_LOW (4) /* MF_IS_LOW */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_BIG (8) /* MF_IS_BIG */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_REVERSE_BONNET (16) /* MF_REVERSE_BONNET */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_HANGING_BOOT (32) /* MF_HANGING_BOOT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_TAILGATE_BOOT (64) /* MF_TAILGATE_BOOT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_NOSWING_BOOT (128) /* MF_NOSWING_BOOT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_NO_DOORS (256) /* MF_NO_DOORS */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_TANDEM_SEATING (512) /* MF_TANDEM_SEATING */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_SIT_IN_BOAT (1024) /* MF_SIT_IN_BOAT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_CONVERTIBLE (2048) /* MF_CONVERTIBLE */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_NO_EXHAUST (4096) /* MF_NO_EXHAUST */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_DOUBLE_EXHAUST (8192) /* MF_DOUBLE_EXHAUST */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_NO_1STPERSON_LOOKBEHIND (16384) /* MF_NO_1STPERSON_LOOKBEHIND */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_FORCE_DOORS_CHECK (32768) /* MF_FORCE_DOORS_CHECK */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_F_NOTILT (65536) /* MF_AXLE_F_NOTILT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_F_SOLID (131072) /* MF_AXLE_F_SOLID */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_F_MCPHERSON (262144) /* MF_AXLE_F_MCPHERSON */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_F_REVERSETILT (524288) /* MF_AXLE_F_REVERSETILT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_R_NOTILT (1048576) /* MF_AXLE_R_NOTILT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_R_SOLID (2097152) /* MF_AXLE_R_SOLID */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_R_MCPHERSON (4194304) /* MF_AXLE_R_MCPHERSON */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_AXLE_R_REVERSETILT (8388608) /* MF_AXLE_R_REVERSETILT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_BIKE (16777216) /* MF_IS_BIKE */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_HELI (33554432) /* MF_IS_HELI */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_PLANE (67108864) /* MF_IS_PLANE */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_BOAT (134217728) /* MF_IS_BOAT */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_NO_PANEL_BOUNCING (268435456) /* MF_NO_PANEL_BOUNCING */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_DOUBLE_REAR_WHEELS (536870912) /* MF_DOUBLE_REAR_WHEELS */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_FORCE_GRND_CLEARANCE (1073741824) /* MF_FORCE_GRND_CLEARANCE */
#define GTASAMF_GAME_VEHICLE_MODEL_FLAGS_IS_HATCHBACK ((-2147483647 - 1)) /* MF_IS_HATCHBACK */
#define GTASAMF_GAME_SET_VEHICLE_MODEL_FLAGS_COUNT 32
static const gtasamf_game_entry gtasamf_game_set_vehicle_model_flags[32] = {
    {"is_van", 1},
    {"is_bus", 2},
    {"is_low", 4},
    {"is_big", 8},
    {"reverse_bonnet", 16},
    {"hanging_boot", 32},
    {"tailgate_boot", 64},
    {"noswing_boot", 128},
    {"no_doors", 256},
    {"tandem_seating", 512},
    {"sit_in_boat", 1024},
    {"convertible", 2048},
    {"no_exhaust", 4096},
    {"double_exhaust", 8192},
    {"no_1stperson_lookbehind", 16384},
    {"force_doors_check", 32768},
    {"axle_f_notilt", 65536},
    {"axle_f_solid", 131072},
    {"axle_f_mcpherson", 262144},
    {"axle_f_reversetilt", 524288},
    {"axle_r_notilt", 1048576},
    {"axle_r_solid", 2097152},
    {"axle_r_mcpherson", 4194304},
    {"axle_r_reversetilt", 8388608},
    {"is_bike", 16777216},
    {"is_heli", 33554432},
    {"is_plane", 67108864},
    {"is_boat", 134217728},
    {"no_panel_bouncing", 268435456},
    {"double_rear_wheels", 536870912},
    {"force_grnd_clearance", 1073741824},
    {"is_hatchback", (-2147483647 - 1)},
};

/* car_lock_states: a vehicle's door lock state */
#define GTASAMF_GAME_CAR_LOCK_STATES_NONE (0) /* CARLOCK_NONE */
#define GTASAMF_GAME_CAR_LOCK_STATES_UNLOCKED (1) /* CARLOCK_UNLOCKED */
#define GTASAMF_GAME_CAR_LOCK_STATES_LOCKED (2) /* CARLOCK_LOCKED */
#define GTASAMF_GAME_CAR_LOCK_STATES_LOCKOUT_PLAYER_ONLY (3) /* CARLOCK_LOCKOUT_PLAYER_ONLY */
#define GTASAMF_GAME_CAR_LOCK_STATES_LOCKED_PLAYER_INSIDE (4) /* CARLOCK_LOCKED_PLAYER_INSIDE */
#define GTASAMF_GAME_CAR_LOCK_STATES_LOCKED_INITIALLY (5) /* CARLOCK_LOCKED_INITIALLY */
#define GTASAMF_GAME_CAR_LOCK_STATES_FORCE_SHUT_DOORS (6) /* CARLOCK_FORCE_SHUT_DOORS */
#define GTASAMF_GAME_CAR_LOCK_STATES_LOCKED_BUT_CAN_BE_DAMAGED (7) /* CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED */
#define GTASAMF_GAME_SET_CAR_LOCK_STATES_COUNT 8
static const gtasamf_game_entry gtasamf_game_set_car_lock_states[8] = {
    {"none", 0},
    {"unlocked", 1},
    {"locked", 2},
    {"lockout_player_only", 3},
    {"locked_player_inside", 4},
    {"locked_initially", 5},
    {"force_shut_doors", 6},
    {"locked_but_can_be_damaged", 7},
};

/* flight_models: flying vehicles' flight models */
#define GTASAMF_GAME_FLIGHT_MODELS_DODO (0) /* FLIGHTMODEL_DODO */
#define GTASAMF_GAME_FLIGHT_MODELS_RCPLANE (1) /* FLIGHTMODEL_RCPLANE */
#define GTASAMF_GAME_FLIGHT_MODELS_RCHELI (2) /* FLIGHTMODEL_RCHELI */
#define GTASAMF_GAME_FLIGHT_MODELS_PLANE (3) /* FLIGHTMODEL_PLANE */
#define GTASAMF_GAME_FLIGHT_MODELS_PLANE_LOWPOWER (4) /* FLIGHTMODEL_PLANE_LOWPOWER */
#define GTASAMF_GAME_FLIGHT_MODELS_PLANE_GLIDER (5) /* FLIGHTMODEL_PLANE_GLIDER */
#define GTASAMF_GAME_FLIGHT_MODELS_HELI (6) /* FLIGHTMODEL_HELI */
#define GTASAMF_GAME_FLIGHT_MODELS_HELI2 (7) /* FLIGHTMODEL_HELI2 */
#define GTASAMF_GAME_FLIGHT_MODELS_AUTOGYRO (8) /* FLIGHTMODEL_AUTOGYRO */
#define GTASAMF_GAME_SET_FLIGHT_MODELS_COUNT 9
static const gtasamf_game_entry gtasamf_game_set_flight_models[9] = {
    {"dodo", 0},
    {"rcplane", 1},
    {"rcheli", 2},
    {"plane", 3},
    {"plane_lowpower", 4},
    {"plane_glider", 5},
    {"heli", 6},
    {"heli2", 7},
    {"autogyro", 8},
};

/* wheel_states: a wheel's damage state */
#define GTASAMF_GAME_WHEEL_STATES_INTACT (0) /* DT_WHEEL_INTACT */
#define GTASAMF_GAME_WHEEL_STATES_BURST (1) /* DT_WHEEL_BURST */
#define GTASAMF_GAME_WHEEL_STATES_MISSING (2) /* DT_WHEEL_MISSING */
#define GTASAMF_GAME_SET_WHEEL_STATES_COUNT 3
static const gtasamf_game_entry gtasamf_game_set_wheel_states[3] = {
    {"intact", 0},
    {"burst", 1},
    {"missing", 2},
};

/* door_states: a door's damage state */
#define GTASAMF_GAME_DOOR_STATES_INTACT (0) /* DT_DOOR_INTACT */
#define GTASAMF_GAME_DOOR_STATES_SWINGING_FREE (1) /* DT_DOOR_SWINGING_FREE */
#define GTASAMF_GAME_DOOR_STATES_BASHED (2) /* DT_DOOR_BASHED */
#define GTASAMF_GAME_DOOR_STATES_BASHED_AND_SWINGING_FREE (3) /* DT_DOOR_BASHED_AND_SWINGING_FREE */
#define GTASAMF_GAME_DOOR_STATES_MISSING (4) /* DT_DOOR_MISSING */
#define GTASAMF_GAME_SET_DOOR_STATES_COUNT 5
static const gtasamf_game_entry gtasamf_game_set_door_states[5] = {
    {"intact", 0},
    {"swinging_free", 1},
    {"bashed", 2},
    {"bashed_and_swinging_free", 3},
    {"missing", 4},
};

/* light_states: a light's damage state */
#define GTASAMF_GAME_LIGHT_STATES_OK (0) /* DT_LIGHT_OK */
#define GTASAMF_GAME_LIGHT_STATES_SMASHED (1) /* DT_LIGHT_SMASHED */
#define GTASAMF_GAME_SET_LIGHT_STATES_COUNT 2
static const gtasamf_game_entry gtasamf_game_set_light_states[2] = {
    {"ok", 0},
    {"smashed", 1},
};

/* panel_states: a panel's damage state */
#define GTASAMF_GAME_PANEL_STATES_INTACT (0) /* DT_PANEL_INTACT */
#define GTASAMF_GAME_PANEL_STATES_BASHED (1) /* DT_PANEL_BASHED */
#define GTASAMF_GAME_PANEL_STATES_BASHED2 (2) /* DT_PANEL_BASHED2 */
#define GTASAMF_GAME_PANEL_STATES_MISSING (3) /* DT_PANEL_MISSING */
#define GTASAMF_GAME_SET_PANEL_STATES_COUNT 4
static const gtasamf_game_entry gtasamf_game_set_panel_states[4] = {
    {"intact", 0},
    {"bashed", 1},
    {"bashed2", 2},
    {"missing", 3},
};

/* wheels: a vehicle's wheels, for its damage */
#define GTASAMF_GAME_WHEELS_FRONT_LEFT_WHEEL (0) /* FRONT_LEFT_WHEEL */
#define GTASAMF_GAME_WHEELS_REAR_LEFT_WHEEL (1) /* REAR_LEFT_WHEEL */
#define GTASAMF_GAME_WHEELS_FRONT_RIGHT_WHEEL (2) /* FRONT_RIGHT_WHEEL */
#define GTASAMF_GAME_WHEELS_REAR_RIGHT_WHEEL (3) /* REAR_RIGHT_WHEEL */
#define GTASAMF_GAME_WHEELS_MAX_WHEELS (4) /* MAX_WHEELS */
#define GTASAMF_GAME_SET_WHEELS_COUNT 5
static const gtasamf_game_entry gtasamf_game_set_wheels[5] = {
    {"front_left_wheel", 0},
    {"rear_left_wheel", 1},
    {"front_right_wheel", 2},
    {"rear_right_wheel", 3},
    {"max_wheels", 4},
};

/* doors: a vehicle's doors, bonnet and boot, for its damage */
#define GTASAMF_GAME_DOORS_BONNET (0) /* BONNET */
#define GTASAMF_GAME_DOORS_BOOT (1) /* BOOT */
#define GTASAMF_GAME_DOORS_FRONT_LEFT_DOOR (2) /* FRONT_LEFT_DOOR */
#define GTASAMF_GAME_DOORS_FRONT_RIGHT_DOOR (3) /* FRONT_RIGHT_DOOR */
#define GTASAMF_GAME_DOORS_REAR_LEFT_DOOR (4) /* REAR_LEFT_DOOR */
#define GTASAMF_GAME_DOORS_REAR_RIGHT_DOOR (5) /* REAR_RIGHT_DOOR */
#define GTASAMF_GAME_DOORS_MAX_DOORS (6) /* MAX_DOORS */
#define GTASAMF_GAME_SET_DOORS_COUNT 7
static const gtasamf_game_entry gtasamf_game_set_doors[7] = {
    {"bonnet", 0},
    {"boot", 1},
    {"front_left_door", 2},
    {"front_right_door", 3},
    {"rear_left_door", 4},
    {"rear_right_door", 5},
    {"max_doors", 6},
};

/* panels: a vehicle's panels, for its damage */
#define GTASAMF_GAME_PANELS_FRONT_LEFT_PANEL (0) /* FRONT_LEFT_PANEL */
#define GTASAMF_GAME_PANELS_FRONT_RIGHT_PANEL (1) /* FRONT_RIGHT_PANEL */
#define GTASAMF_GAME_PANELS_REAR_LEFT_PANEL (2) /* REAR_LEFT_PANEL */
#define GTASAMF_GAME_PANELS_REAR_RIGHT_PANEL (3) /* REAR_RIGHT_PANEL */
#define GTASAMF_GAME_PANELS_WINDSCREEN_PANEL (4) /* WINDSCREEN_PANEL */
#define GTASAMF_GAME_PANELS_FRONT_BUMPER (5) /* FRONT_BUMPER */
#define GTASAMF_GAME_PANELS_REAR_BUMPER (6) /* REAR_BUMPER */
#define GTASAMF_GAME_PANELS_MAX_PANELS (7) /* MAX_PANELS */
#define GTASAMF_GAME_SET_PANELS_COUNT 8
static const gtasamf_game_entry gtasamf_game_set_panels[8] = {
    {"front_left_panel", 0},
    {"front_right_panel", 1},
    {"rear_left_panel", 2},
    {"rear_right_panel", 3},
    {"windscreen_panel", 4},
    {"front_bumper", 5},
    {"rear_bumper", 6},
    {"max_panels", 7},
};

/* lights: a vehicle's lights, for its damage */
#define GTASAMF_GAME_LIGHTS_LEFT_HEADLIGHT (0) /* LEFT_HEADLIGHT */
#define GTASAMF_GAME_LIGHTS_RIGHT_HEADLIGHT (1) /* RIGHT_HEADLIGHT */
#define GTASAMF_GAME_LIGHTS_LEFT_TAIL_LIGHT (2) /* LEFT_TAIL_LIGHT */
#define GTASAMF_GAME_LIGHTS_RIGHT_TAIL_LIGHT (3) /* RIGHT_TAIL_LIGHT */
#define GTASAMF_GAME_LIGHTS_MAX_LIGHTS (4) /* MAX_LIGHTS */
#define GTASAMF_GAME_SET_LIGHTS_COUNT 5
static const gtasamf_game_entry gtasamf_game_set_lights[5] = {
    {"left_headlight", 0},
    {"right_headlight", 1},
    {"left_tail_light", 2},
    {"right_tail_light", 3},
    {"max_lights", 4},
};

/* car_missions: what a car's driver is told to do */
#define GTASAMF_GAME_CAR_MISSIONS_NONE (0) /* MISSION_NONE */
#define GTASAMF_GAME_CAR_MISSIONS_CRUISE (1) /* MISSION_CRUISE */
#define GTASAMF_GAME_CAR_MISSIONS_RAMPLAYER_FARAWAY (2) /* MISSION_RAMPLAYER_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_RAMPLAYER_CLOSE (3) /* MISSION_RAMPLAYER_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_BLOCKPLAYER_FARAWAY (4) /* MISSION_BLOCKPLAYER_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_BLOCKPLAYER_CLOSE (5) /* MISSION_BLOCKPLAYER_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_BLOCKPLAYER_HANDBRAKESTOP (6) /* MISSION_BLOCKPLAYER_HANDBRAKESTOP */
#define GTASAMF_GAME_CAR_MISSIONS_WAITFORDELETION (7) /* MISSION_WAITFORDELETION */
#define GTASAMF_GAME_CAR_MISSIONS_GOTOCOORDINATES (8) /* MISSION_GOTOCOORDINATES */
#define GTASAMF_GAME_CAR_MISSIONS_GOTOCOORDINATES_STRAIGHTLINE (9) /* MISSION_GOTOCOORDINATES_STRAIGHTLINE */
#define GTASAMF_GAME_CAR_MISSIONS_EMERGENCYVEHICLE_STOP (10) /* MISSION_EMERGENCYVEHICLE_STOP */
#define GTASAMF_GAME_CAR_MISSIONS_STOP_FOREVER (11) /* MISSION_STOP_FOREVER */
#define GTASAMF_GAME_CAR_MISSIONS_GOTOCOORDINATES_ACCURATE (12) /* MISSION_GOTOCOORDINATES_ACCURATE */
#define GTASAMF_GAME_CAR_MISSIONS_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE (13) /* MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE */
#define GTASAMF_GAME_CAR_MISSIONS_GOTOCOORDINATES_ASTHECROWSWIMS (14) /* MISSION_GOTOCOORDINATES_ASTHECROWSWIMS */
#define GTASAMF_GAME_CAR_MISSIONS_RAMCAR_FARAWAY (15) /* MISSION_RAMCAR_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_RAMCAR_CLOSE (16) /* MISSION_RAMCAR_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_BLOCKCAR_FARAWAY (17) /* MISSION_BLOCKCAR_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_BLOCKCAR_CLOSE (18) /* MISSION_BLOCKCAR_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_BLOCKCAR_HANDBRAKESTOP (19) /* MISSION_BLOCKCAR_HANDBRAKESTOP */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_FLYTOCOORS (20) /* MISSION_HELI_FLYTOCOORS */
#define GTASAMF_GAME_CAR_MISSIONS_BOAT_ATTACKPLAYER (21) /* MISSION_BOAT_ATTACKPLAYER */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_FLYTOCOORS (22) /* MISSION_PLANE_FLYTOCOORS */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_ATTACK_PLAYER (23) /* MISSION_HELI_ATTACK_PLAYER */
#define GTASAMF_GAME_CAR_MISSIONS_SLOWLY_DRIVE_TOWARDS_PLAYER_1 (24) /* MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1 */
#define GTASAMF_GAME_CAR_MISSIONS_SLOWLY_DRIVE_TOWARDS_PLAYER_2 (25) /* MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2 */
#define GTASAMF_GAME_CAR_MISSIONS_BLOCKPLAYER_FORWARDANDBACK (26) /* MISSION_BLOCKPLAYER_FORWARDANDBACK */
#define GTASAMF_GAME_CAR_MISSIONS_PROTECTION_REAR (27) /* MISSION_PROTECTION_REAR */
#define GTASAMF_GAME_CAR_MISSIONS_PROTECTION_FRONT (28) /* MISSION_PROTECTION_FRONT */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_LEFT (29) /* MISSION_ESCORT_LEFT */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_RIGHT (30) /* MISSION_ESCORT_RIGHT */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_REAR (31) /* MISSION_ESCORT_REAR */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_FRONT (32) /* MISSION_ESCORT_FRONT */
#define GTASAMF_GAME_CAR_MISSIONS_GOTOCOORDINATES_RACING (33) /* MISSION_GOTOCOORDINATES_RACING */
#define GTASAMF_GAME_CAR_MISSIONS_FOLLOW_RECORDED_PATH (34) /* MISSION_FOLLOW_RECORDED_PATH */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_ATTACK_PLAYER (35) /* MISSION_PLANE_ATTACK_PLAYER */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_FLYINDIRECTION (36) /* MISSION_PLANE_FLYINDIRECTION */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_FOLLOW_ENTITY (37) /* MISSION_PLANE_FOLLOW_ENTITY */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_FLYINDIRECTION (38) /* MISSION_HELI_FLYINDIRECTION */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_FOLLOW_ENTITY (39) /* MISSION_HELI_FOLLOW_ENTITY */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_POLICE_BEHAVIOUR (40) /* MISSION_HELI_POLICE_BEHAVIOUR */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_NEWS_BEHAVIOUR (41) /* MISSION_HELI_NEWS_BEHAVIOUR */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_FLY_AWAY_FROM_PLAYER (42) /* MISSION_HELI_FLY_AWAY_FROM_PLAYER */
#define GTASAMF_GAME_CAR_MISSIONS_APPROACHPLAYER_FARAWAY (43) /* MISSION_APPROACHPLAYER_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_APPROACHPLAYER_CLOSE (44) /* MISSION_APPROACHPLAYER_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_PARK_PERPENDICULAR (45) /* MISSION_PARK_PERPENDICULAR */
#define GTASAMF_GAME_CAR_MISSIONS_PARK_PARALLEL (46) /* MISSION_PARK_PARALLEL */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_LAND (47) /* MISSION_HELI_LAND */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_LAND_TOUCHING_DOWN (48) /* MISSION_HELI_LAND_TOUCHING_DOWN */
#define GTASAMF_GAME_CAR_MISSIONS_PARK_PERPENDICULAR_2 (49) /* MISSION_PARK_PERPENDICULAR_2 */
#define GTASAMF_GAME_CAR_MISSIONS_PARK_PARALLEL_2 (50) /* MISSION_PARK_PARALLEL_2 */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_KEEP_ENTITY_IN_VIEW (51) /* MISSION_HELI_KEEP_ENTITY_IN_VIEW */
#define GTASAMF_GAME_CAR_MISSIONS_FOLLOWCAR_FARAWAY (52) /* MISSION_FOLLOWCAR_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_FOLLOWCAR_CLOSE (53) /* MISSION_FOLLOWCAR_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_KILLPED_FARAWAY (54) /* MISSION_KILLPED_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_KILLPED_CLOSE (55) /* MISSION_KILLPED_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_ATTACK_PLAYER_FLY_AWAY (56) /* MISSION_HELI_ATTACK_PLAYER_FLY_AWAY */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_CRASH_AND_BURN (57) /* MISSION_PLANE_CRASH_AND_BURN */
#define GTASAMF_GAME_CAR_MISSIONS_HELI_CRASH_AND_BURN (58) /* MISSION_HELI_CRASH_AND_BURN */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_ATTACK_PLAYER_POLICE (59) /* MISSION_PLANE_ATTACK_PLAYER_POLICE */
#define GTASAMF_GAME_CAR_MISSIONS_DO_DRIVEBY_CLOSE (60) /* MISSION_DO_DRIVEBY_CLOSE */
#define GTASAMF_GAME_CAR_MISSIONS_DO_DRIVEBY_FARAWAY (61) /* MISSION_DO_DRIVEBY_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_DOG_FIGHT_ENTITY (62) /* MISSION_PLANE_DOG_FIGHT_ENTITY */
#define GTASAMF_GAME_CAR_MISSIONS_PLANE_DOG_FIGHT_PLAYER (63) /* MISSION_PLANE_DOG_FIGHT_PLAYER */
#define GTASAMF_GAME_CAR_MISSIONS_BOAT_CIRCLEPLAYER (64) /* MISSION_BOAT_CIRCLEPLAYER */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_LEFT_FARAWAY (65) /* MISSION_ESCORT_LEFT_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_RIGHT_FARAWAY (66) /* MISSION_ESCORT_RIGHT_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_REAR_FARAWAY (67) /* MISSION_ESCORT_REAR_FARAWAY */
#define GTASAMF_GAME_CAR_MISSIONS_ESCORT_FRONT_FARAWAY (68) /* MISSION_ESCORT_FRONT_FARAWAY */
#define GTASAMF_GAME_SET_CAR_MISSIONS_COUNT 69
static const gtasamf_game_entry gtasamf_game_set_car_missions[69] = {
    {"none", 0},
    {"cruise", 1},
    {"ramplayer_faraway", 2},
    {"ramplayer_close", 3},
    {"blockplayer_faraway", 4},
    {"blockplayer_close", 5},
    {"blockplayer_handbrakestop", 6},
    {"waitfordeletion", 7},
    {"gotocoordinates", 8},
    {"gotocoordinates_straightline", 9},
    {"emergencyvehicle_stop", 10},
    {"stop_forever", 11},
    {"gotocoordinates_accurate", 12},
    {"gotocoordinates_straightline_accurate", 13},
    {"gotocoordinates_asthecrowswims", 14},
    {"ramcar_faraway", 15},
    {"ramcar_close", 16},
    {"blockcar_faraway", 17},
    {"blockcar_close", 18},
    {"blockcar_handbrakestop", 19},
    {"heli_flytocoors", 20},
    {"boat_attackplayer", 21},
    {"plane_flytocoors", 22},
    {"heli_attack_player", 23},
    {"slowly_drive_towards_player_1", 24},
    {"slowly_drive_towards_player_2", 25},
    {"blockplayer_forwardandback", 26},
    {"protection_rear", 27},
    {"protection_front", 28},
    {"escort_left", 29},
    {"escort_right", 30},
    {"escort_rear", 31},
    {"escort_front", 32},
    {"gotocoordinates_racing", 33},
    {"follow_recorded_path", 34},
    {"plane_attack_player", 35},
    {"plane_flyindirection", 36},
    {"plane_follow_entity", 37},
    {"heli_flyindirection", 38},
    {"heli_follow_entity", 39},
    {"heli_police_behaviour", 40},
    {"heli_news_behaviour", 41},
    {"heli_fly_away_from_player", 42},
    {"approachplayer_faraway", 43},
    {"approachplayer_close", 44},
    {"park_perpendicular", 45},
    {"park_parallel", 46},
    {"heli_land", 47},
    {"heli_land_touching_down", 48},
    {"park_perpendicular_2", 49},
    {"park_parallel_2", 50},
    {"heli_keep_entity_in_view", 51},
    {"followcar_faraway", 52},
    {"followcar_close", 53},
    {"killped_faraway", 54},
    {"killped_close", 55},
    {"heli_attack_player_fly_away", 56},
    {"plane_crash_and_burn", 57},
    {"heli_crash_and_burn", 58},
    {"plane_attack_player_police", 59},
    {"do_driveby_close", 60},
    {"do_driveby_faraway", 61},
    {"plane_dog_fight_entity", 62},
    {"plane_dog_fight_player", 63},
    {"boat_circleplayer", 64},
    {"escort_left_faraway", 65},
    {"escort_right_faraway", 66},
    {"escort_rear_faraway", 67},
    {"escort_front_faraway", 68},
};

/* driving_modes: how a car's driver drives */
#define GTASAMF_GAME_DRIVING_MODES_STOPFORCARS (0) /* DRIVINGMODE_STOPFORCARS */
#define GTASAMF_GAME_DRIVING_MODES_SLOWDOWNFORCARS (1) /* DRIVINGMODE_SLOWDOWNFORCARS */
#define GTASAMF_GAME_DRIVING_MODES_AVOIDCARS (2) /* DRIVINGMODE_AVOIDCARS */
#define GTASAMF_GAME_DRIVING_MODES_PLOUGHTHROUGH (3) /* DRIVINGMODE_PLOUGHTHROUGH */
#define GTASAMF_GAME_DRIVING_MODES_STOPFORCARS_IGNORELIGHTS (4) /* DRIVINGMODE_STOPFORCARS_IGNORELIGHTS */
#define GTASAMF_GAME_DRIVING_MODES_AVOIDCARS_OBEYLIGHTS (5) /* DRIVINGMODE_AVOIDCARS_OBEYLIGHTS */
#define GTASAMF_GAME_DRIVING_MODES_AVOIDCARS_STOPFORPEDS_OBEYLIGHTS (6) /* DRIVINGMODE_AVOIDCARS_STOPFORPEDS_OBEYLIGHTS */
#define GTASAMF_GAME_SET_DRIVING_MODES_COUNT 7
static const gtasamf_game_entry gtasamf_game_set_driving_modes[7] = {
    {"stopforcars", 0},
    {"slowdownforcars", 1},
    {"avoidcars", 2},
    {"ploughthrough", 3},
    {"stopforcars_ignorelights", 4},
    {"avoidcars_obeylights", 5},
    {"avoidcars_stopforpeds_obeylights", 6},
};

/* temp_actions: a car driver's short actions (wait, reverse, turn...) */
#define GTASAMF_GAME_TEMP_ACTIONS_NONE (0) /* TEMPACT_NONE */
#define GTASAMF_GAME_TEMP_ACTIONS_WAIT (1) /* TEMPACT_WAIT */
#define GTASAMF_GAME_TEMP_ACTIONS_EMPTYTOBEREUSED (2) /* TEMPACT_EMPTYTOBEREUSED */
#define GTASAMF_GAME_TEMP_ACTIONS_REVERSE (3) /* TEMPACT_REVERSE */
#define GTASAMF_GAME_TEMP_ACTIONS_HANDBRAKETURNLEFT (4) /* TEMPACT_HANDBRAKETURNLEFT */
#define GTASAMF_GAME_TEMP_ACTIONS_HANDBRAKETURNRIGHT (5) /* TEMPACT_HANDBRAKETURNRIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_HANDBRAKESTRAIGHT (6) /* TEMPACT_HANDBRAKESTRAIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_TURNLEFT (7) /* TEMPACT_TURNLEFT */
#define GTASAMF_GAME_TEMP_ACTIONS_TURNRIGHT (8) /* TEMPACT_TURNRIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_GOFORWARD (9) /* TEMPACT_GOFORWARD */
#define GTASAMF_GAME_TEMP_ACTIONS_SWIRVELEFT (10) /* TEMPACT_SWIRVELEFT */
#define GTASAMF_GAME_TEMP_ACTIONS_SWIRVERIGHT (11) /* TEMPACT_SWIRVERIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_STUCKINTRAFFIC (12) /* TEMPACT_STUCKINTRAFFIC */
#define GTASAMF_GAME_TEMP_ACTIONS_REVERSE_LEFT (13) /* TEMPACT_REVERSE_LEFT */
#define GTASAMF_GAME_TEMP_ACTIONS_REVERSE_RIGHT (14) /* TEMPACT_REVERSE_RIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_PLANE_FLY_UP (15) /* TEMPACT_PLANE_FLY_UP */
#define GTASAMF_GAME_TEMP_ACTIONS_PLANE_FLY_STRAIGHT (16) /* TEMPACT_PLANE_FLY_STRAIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_PLANE_SHARP_LEFT (17) /* TEMPACT_PLANE_SHARP_LEFT */
#define GTASAMF_GAME_TEMP_ACTIONS_PLANE_SHARP_RIGHT (18) /* TEMPACT_PLANE_SHARP_RIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_HEADON_COLLISION (19) /* TEMPACT_HEADON_COLLISION */
#define GTASAMF_GAME_TEMP_ACTIONS_SWIRVELEFT_STOP (20) /* TEMPACT_SWIRVELEFT_STOP */
#define GTASAMF_GAME_TEMP_ACTIONS_SWIRVERIGHT_STOP (21) /* TEMPACT_SWIRVERIGHT_STOP */
#define GTASAMF_GAME_TEMP_ACTIONS_REVERSE_STRAIGHT (22) /* TEMPACT_REVERSE_STRAIGHT */
#define GTASAMF_GAME_TEMP_ACTIONS_BOOST_USE_STEERING_ANGLE (23) /* TEMPACT_BOOST_USE_STEERING_ANGLE */
#define GTASAMF_GAME_TEMP_ACTIONS_BRAKE (24) /* TEMPACT_BRAKE */
#define GTASAMF_GAME_SET_TEMP_ACTIONS_COUNT 25
static const gtasamf_game_entry gtasamf_game_set_temp_actions[25] = {
    {"none", 0},
    {"wait", 1},
    {"emptytobereused", 2},
    {"reverse", 3},
    {"handbraketurnleft", 4},
    {"handbraketurnright", 5},
    {"handbrakestraight", 6},
    {"turnleft", 7},
    {"turnright", 8},
    {"goforward", 9},
    {"swirveleft", 10},
    {"swirveright", 11},
    {"stuckintraffic", 12},
    {"reverse_left", 13},
    {"reverse_right", 14},
    {"plane_fly_up", 15},
    {"plane_fly_straight", 16},
    {"plane_sharp_left", 17},
    {"plane_sharp_right", 18},
    {"headon_collision", 19},
    {"swirveleft_stop", 20},
    {"swirveright_stop", 21},
    {"reverse_straight", 22},
    {"boost_use_steering_angle", 23},
    {"brake", 24},
};

/* car_nodes: a car model's frames */
#define GTASAMF_GAME_CAR_NODES_NULL_ (0) /* CAR_NULL */
#define GTASAMF_GAME_CAR_NODES_CHASSIS (1) /* CAR_CHASSIS */
#define GTASAMF_GAME_CAR_NODES_WHEEL_RF (2) /* CAR_WHEEL_RF */
#define GTASAMF_GAME_CAR_NODES_WHEEL_RM (3) /* CAR_WHEEL_RM */
#define GTASAMF_GAME_CAR_NODES_WHEEL_RR (4) /* CAR_WHEEL_RR */
#define GTASAMF_GAME_CAR_NODES_WHEEL_LF (5) /* CAR_WHEEL_LF */
#define GTASAMF_GAME_CAR_NODES_WHEEL_LM (6) /* CAR_WHEEL_LM */
#define GTASAMF_GAME_CAR_NODES_WHEEL_LR (7) /* CAR_WHEEL_LR */
#define GTASAMF_GAME_CAR_NODES_DOOR_RF (8) /* CAR_DOOR_RF */
#define GTASAMF_GAME_CAR_NODES_DOOR_RR (9) /* CAR_DOOR_RR */
#define GTASAMF_GAME_CAR_NODES_DOOR_LF (10) /* CAR_DOOR_LF */
#define GTASAMF_GAME_CAR_NODES_DOOR_LR (11) /* CAR_DOOR_LR */
#define GTASAMF_GAME_CAR_NODES_BUMPFRONT (12) /* CAR_BUMPFRONT */
#define GTASAMF_GAME_CAR_NODES_BUMPREAR (13) /* CAR_BUMPREAR */
#define GTASAMF_GAME_CAR_NODES_WING_RF (14) /* CAR_WING_RF */
#define GTASAMF_GAME_CAR_NODES_WING_LF (15) /* CAR_WING_LF */
#define GTASAMF_GAME_CAR_NODES_BONNET (16) /* CAR_BONNET */
#define GTASAMF_GAME_CAR_NODES_BOOT (17) /* CAR_BOOT */
#define GTASAMF_GAME_CAR_NODES_WINDSCREEN (18) /* CAR_WINDSCREEN */
#define GTASAMF_GAME_CAR_NODES_EXHAUST (19) /* CAR_EXHAUST */
#define GTASAMF_GAME_CAR_NODES_MISC_A (20) /* CAR_MISC_A */
#define GTASAMF_GAME_CAR_NODES_MISC_B (21) /* CAR_MISC_B */
#define GTASAMF_GAME_CAR_NODES_MISC_C (22) /* CAR_MISC_C */
#define GTASAMF_GAME_CAR_NODES_MISC_D (23) /* CAR_MISC_D */
#define GTASAMF_GAME_CAR_NODES_MISC_E (24) /* CAR_MISC_E */
#define GTASAMF_GAME_CAR_NODES_MAX_CAR_NODES (25) /* MAX_CAR_NODES */
#define GTASAMF_GAME_SET_CAR_NODES_COUNT 26
static const gtasamf_game_entry gtasamf_game_set_car_nodes[26] = {
    {"null_", 0},
    {"chassis", 1},
    {"wheel_rf", 2},
    {"wheel_rm", 3},
    {"wheel_rr", 4},
    {"wheel_lf", 5},
    {"wheel_lm", 6},
    {"wheel_lr", 7},
    {"door_rf", 8},
    {"door_rr", 9},
    {"door_lf", 10},
    {"door_lr", 11},
    {"bumpfront", 12},
    {"bumprear", 13},
    {"wing_rf", 14},
    {"wing_lf", 15},
    {"bonnet", 16},
    {"boot", 17},
    {"windscreen", 18},
    {"exhaust", 19},
    {"misc_a", 20},
    {"misc_b", 21},
    {"misc_c", 22},
    {"misc_d", 23},
    {"misc_e", 24},
    {"max_car_nodes", 25},
};

/* bike_nodes: a bike model's frames */
#define GTASAMF_GAME_BIKE_NODES_NULL_ (0) /* BIKE_NULL */
#define GTASAMF_GAME_BIKE_NODES_CHASSIS (1) /* BIKE_CHASSIS */
#define GTASAMF_GAME_BIKE_NODES_FORKS (2) /* BIKE_FORKS */
#define GTASAMF_GAME_BIKE_NODES_SWINGARM (3) /* BIKE_SWINGARM */
#define GTASAMF_GAME_BIKE_NODES_WHEEL_F (4) /* BIKE_WHEEL_F */
#define GTASAMF_GAME_BIKE_NODES_WHEEL_R (5) /* BIKE_WHEEL_R */
#define GTASAMF_GAME_BIKE_NODES_MUDGUARD_F (6) /* BIKE_MUDGUARD_F */
#define GTASAMF_GAME_BIKE_NODES_HANDLEBARS (7) /* BIKE_HANDLEBARS */
#define GTASAMF_GAME_BIKE_NODES_MISC_A (8) /* BIKE_MISC_A */
#define GTASAMF_GAME_BIKE_NODES_MISC_B (9) /* BIKE_MISC_B */
#define GTASAMF_GAME_BIKE_NODES_MAX_BIKE_NODES (10) /* MAX_BIKE_NODES */
#define GTASAMF_GAME_SET_BIKE_NODES_COUNT 11
static const gtasamf_game_entry gtasamf_game_set_bike_nodes[11] = {
    {"null_", 0},
    {"chassis", 1},
    {"forks", 2},
    {"swingarm", 3},
    {"wheel_f", 4},
    {"wheel_r", 5},
    {"mudguard_f", 6},
    {"handlebars", 7},
    {"misc_a", 8},
    {"misc_b", 9},
    {"max_bike_nodes", 10},
};

/* plane_nodes: a plane model's frames */
#define GTASAMF_GAME_PLANE_NODES_NULL_ (11) /* PLANE_NULL */
#define GTASAMF_GAME_PLANE_NODES_STATIC_PROP (12) /* PLANE_STATIC_PROP */
#define GTASAMF_GAME_PLANE_NODES_MOVING_PROP (13) /* PLANE_MOVING_PROP */
#define GTASAMF_GAME_PLANE_NODES_STATIC_PROP2 (14) /* PLANE_STATIC_PROP2 */
#define GTASAMF_GAME_PLANE_NODES_MOVING_PROP2 (15) /* PLANE_MOVING_PROP2 */
#define GTASAMF_GAME_PLANE_NODES_RUDDER (16) /* PLANE_RUDDER */
#define GTASAMF_GAME_PLANE_NODES_ELEVATOR_L (17) /* PLANE_ELEVATOR_L */
#define GTASAMF_GAME_PLANE_NODES_ELEVATOR_R (18) /* PLANE_ELEVATOR_R */
#define GTASAMF_GAME_PLANE_NODES_AILERON_L (19) /* PLANE_AILERON_L */
#define GTASAMF_GAME_PLANE_NODES_AILERON_R (20) /* PLANE_AILERON_R */
#define GTASAMF_GAME_PLANE_NODES_GEAR_L (21) /* PLANE_GEAR_L */
#define GTASAMF_GAME_PLANE_NODES_GEAR_R (22) /* PLANE_GEAR_R */
#define GTASAMF_GAME_PLANE_NODES_MISC_A (23) /* PLANE_MISC_A */
#define GTASAMF_GAME_PLANE_NODES_MISC_B (24) /* PLANE_MISC_B */
#define GTASAMF_GAME_PLANE_NODES_MAX_PLANE_NODES (25) /* MAX_PLANE_NODES */
#define GTASAMF_GAME_SET_PLANE_NODES_COUNT 15
static const gtasamf_game_entry gtasamf_game_set_plane_nodes[15] = {
    {"null_", 11},
    {"static_prop", 12},
    {"moving_prop", 13},
    {"static_prop2", 14},
    {"moving_prop2", 15},
    {"rudder", 16},
    {"elevator_l", 17},
    {"elevator_r", 18},
    {"aileron_l", 19},
    {"aileron_r", 20},
    {"gear_l", 21},
    {"gear_r", 22},
    {"misc_a", 23},
    {"misc_b", 24},
    {"max_plane_nodes", 25},
};

/* train_nodes: a train model's frames */
#define GTASAMF_GAME_TRAIN_NODES_NULL_ (0) /* TRAIN_NULL */
#define GTASAMF_GAME_TRAIN_NODES_DOORLHS (1) /* TRAIN_DOORLHS */
#define GTASAMF_GAME_TRAIN_NODES_DOORRHS (2) /* TRAIN_DOORRHS */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_RF1 (3) /* TRAIN_WHEEL_RF1 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_RF2 (4) /* TRAIN_WHEEL_RF2 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_RF3 (5) /* TRAIN_WHEEL_RF3 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_RR1 (6) /* TRAIN_WHEEL_RR1 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_RR2 (7) /* TRAIN_WHEEL_RR2 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_RR3 (8) /* TRAIN_WHEEL_RR3 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_LF1 (9) /* TRAIN_WHEEL_LF1 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_LF2 (10) /* TRAIN_WHEEL_LF2 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_LF3 (11) /* TRAIN_WHEEL_LF3 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_LR1 (12) /* TRAIN_WHEEL_LR1 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_LR2 (13) /* TRAIN_WHEEL_LR2 */
#define GTASAMF_GAME_TRAIN_NODES_WHEEL_LR3 (14) /* TRAIN_WHEEL_LR3 */
#define GTASAMF_GAME_TRAIN_NODES_BOGIE_FRONT (15) /* TRAIN_BOGIE_FRONT */
#define GTASAMF_GAME_TRAIN_NODES_BOGIE_REAR (16) /* TRAIN_BOGIE_REAR */
#define GTASAMF_GAME_TRAIN_NODES_MAX_TRAIN_NODES (17) /* MAX_TRAIN_NODES */
#define GTASAMF_GAME_SET_TRAIN_NODES_COUNT 18
static const gtasamf_game_entry gtasamf_game_set_train_nodes[18] = {
    {"null_", 0},
    {"doorlhs", 1},
    {"doorrhs", 2},
    {"wheel_rf1", 3},
    {"wheel_rf2", 4},
    {"wheel_rf3", 5},
    {"wheel_rr1", 6},
    {"wheel_rr2", 7},
    {"wheel_rr3", 8},
    {"wheel_lf1", 9},
    {"wheel_lf2", 10},
    {"wheel_lf3", 11},
    {"wheel_lr1", 12},
    {"wheel_lr2", 13},
    {"wheel_lr3", 14},
    {"bogie_front", 15},
    {"bogie_rear", 16},
    {"max_train_nodes", 17},
};

/* ped_nodes: a ped model's frames */
#define GTASAMF_GAME_PED_NODES_NULL_ (0) /* PED_NULL */
#define GTASAMF_GAME_PED_NODES_TORSO (1) /* PED_TORSO */
#define GTASAMF_GAME_PED_NODES_HEAD (2) /* PED_HEAD */
#define GTASAMF_GAME_PED_NODES_UPPERARML (3) /* PED_UPPERARML */
#define GTASAMF_GAME_PED_NODES_UPPERARMR (4) /* PED_UPPERARMR */
#define GTASAMF_GAME_PED_NODES_HANDL (5) /* PED_HANDL */
#define GTASAMF_GAME_PED_NODES_HANDR (6) /* PED_HANDR */
#define GTASAMF_GAME_PED_NODES_UPPERLEGL (7) /* PED_UPPERLEGL */
#define GTASAMF_GAME_PED_NODES_UPPERLEGR (8) /* PED_UPPERLEGR */
#define GTASAMF_GAME_PED_NODES_FOOTL (9) /* PED_FOOTL */
#define GTASAMF_GAME_PED_NODES_FOOTR (10) /* PED_FOOTR */
#define GTASAMF_GAME_PED_NODES_KNEER (11) /* PED_KNEER */
#define GTASAMF_GAME_PED_NODES_KNEEL (12) /* PED_KNEEL */
#define GTASAMF_GAME_PED_NODES_LOWERARML (13) /* PED_LOWERARML */
#define GTASAMF_GAME_PED_NODES_LOWERARMR (14) /* PED_LOWERARMR */
#define GTASAMF_GAME_PED_NODES_UPPERCLAVICLEL (15) /* PED_UPPERCLAVICLEL */
#define GTASAMF_GAME_PED_NODES_UPPERCLAVICLER (16) /* PED_UPPERCLAVICLER */
#define GTASAMF_GAME_PED_NODES_NECK (17) /* PED_NECK */
#define GTASAMF_GAME_PED_NODES_JAW (18) /* PED_JAW */
#define GTASAMF_GAME_PED_NODES_MAX_PED_NODES (19) /* MAX_PED_NODES */
#define GTASAMF_GAME_SET_PED_NODES_COUNT 20
static const gtasamf_game_entry gtasamf_game_set_ped_nodes[20] = {
    {"null_", 0},
    {"torso", 1},
    {"head", 2},
    {"upperarml", 3},
    {"upperarmr", 4},
    {"handl", 5},
    {"handr", 6},
    {"upperlegl", 7},
    {"upperlegr", 8},
    {"footl", 9},
    {"footr", 10},
    {"kneer", 11},
    {"kneel", 12},
    {"lowerarml", 13},
    {"lowerarmr", 14},
    {"upperclaviclel", 15},
    {"upperclavicler", 16},
    {"neck", 17},
    {"jaw", 18},
    {"max_ped_nodes", 19},
};

/* weather_types: weather types */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRASUNNY_LA (0) /* WEATHER_EXTRASUNNY_LA */
#define GTASAMF_GAME_WEATHER_TYPES_SUNNY_LA (1) /* WEATHER_SUNNY_LA */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRASUNNY_SMOG_LA (2) /* WEATHER_EXTRASUNNY_SMOG_LA */
#define GTASAMF_GAME_WEATHER_TYPES_SUNNY_SMOG_LA (3) /* WEATHER_SUNNY_SMOG_LA */
#define GTASAMF_GAME_WEATHER_TYPES_CLOUDY_LA (4) /* WEATHER_CLOUDY_LA */
#define GTASAMF_GAME_WEATHER_TYPES_SUNNY_SF (5) /* WEATHER_SUNNY_SF */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRASUNNY_SF (6) /* WEATHER_EXTRASUNNY_SF */
#define GTASAMF_GAME_WEATHER_TYPES_CLOUDY_SF (7) /* WEATHER_CLOUDY_SF */
#define GTASAMF_GAME_WEATHER_TYPES_RAINY_SF (8) /* WEATHER_RAINY_SF */
#define GTASAMF_GAME_WEATHER_TYPES_FOGGY_SF (9) /* WEATHER_FOGGY_SF */
#define GTASAMF_GAME_WEATHER_TYPES_SUNNY_VEGAS (10) /* WEATHER_SUNNY_VEGAS */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRASUNNY_VEGAS (11) /* WEATHER_EXTRASUNNY_VEGAS */
#define GTASAMF_GAME_WEATHER_TYPES_CLOUDY_VEGAS (12) /* WEATHER_CLOUDY_VEGAS */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRASUNNY_COUNTRYSIDE (13) /* WEATHER_EXTRASUNNY_COUNTRYSIDE */
#define GTASAMF_GAME_WEATHER_TYPES_SUNNY_COUNTRYSIDE (14) /* WEATHER_SUNNY_COUNTRYSIDE */
#define GTASAMF_GAME_WEATHER_TYPES_CLOUDY_COUNTRYSIDE (15) /* WEATHER_CLOUDY_COUNTRYSIDE */
#define GTASAMF_GAME_WEATHER_TYPES_RAINY_COUNTRYSIDE (16) /* WEATHER_RAINY_COUNTRYSIDE */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRASUNNY_DESERT (17) /* WEATHER_EXTRASUNNY_DESERT */
#define GTASAMF_GAME_WEATHER_TYPES_SUNNY_DESERT (18) /* WEATHER_SUNNY_DESERT */
#define GTASAMF_GAME_WEATHER_TYPES_SANDSTORM_DESERT (19) /* WEATHER_SANDSTORM_DESERT */
#define GTASAMF_GAME_WEATHER_TYPES_UNDERWATER (20) /* WEATHER_UNDERWATER */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRACOLOURS_1 (21) /* WEATHER_EXTRACOLOURS_1 */
#define GTASAMF_GAME_WEATHER_TYPES_EXTRACOLOURS_2 (22) /* WEATHER_EXTRACOLOURS_2 */
#define GTASAMF_GAME_WEATHER_TYPES_LAST (23) /* WEATHER_LAST */
#define GTASAMF_GAME_SET_WEATHER_TYPES_COUNT 24
static const gtasamf_game_entry gtasamf_game_set_weather_types[24] = {
    {"extrasunny_la", 0},
    {"sunny_la", 1},
    {"extrasunny_smog_la", 2},
    {"sunny_smog_la", 3},
    {"cloudy_la", 4},
    {"sunny_sf", 5},
    {"extrasunny_sf", 6},
    {"cloudy_sf", 7},
    {"rainy_sf", 8},
    {"foggy_sf", 9},
    {"sunny_vegas", 10},
    {"extrasunny_vegas", 11},
    {"cloudy_vegas", 12},
    {"extrasunny_countryside", 13},
    {"sunny_countryside", 14},
    {"cloudy_countryside", 15},
    {"rainy_countryside", 16},
    {"extrasunny_desert", 17},
    {"sunny_desert", 18},
    {"sandstorm_desert", 19},
    {"underwater", 20},
    {"extracolours_1", 21},
    {"extracolours_2", 22},
    {"last", 23},
};

/* weather_regions: the map's weather regions */
#define GTASAMF_GAME_WEATHER_REGIONS_DEFAULT_ (0) /* WEATHERREGION_DEFAULT */
#define GTASAMF_GAME_WEATHER_REGIONS_LA (1) /* WEATHERREGION_LA */
#define GTASAMF_GAME_WEATHER_REGIONS_SF (2) /* WEATHERREGION_SF */
#define GTASAMF_GAME_WEATHER_REGIONS_VEGAS (3) /* WEATHERREGION_VEGAS */
#define GTASAMF_GAME_WEATHER_REGIONS_DESERT (4) /* WEATHERREGION_DESERT */
#define GTASAMF_GAME_SET_WEATHER_REGIONS_COUNT 5
static const gtasamf_game_entry gtasamf_game_set_weather_regions[5] = {
    {"default_", 0},
    {"la", 1},
    {"sf", 2},
    {"vegas", 3},
    {"desert", 4},
};

/* pickup_types: kinds of pickup */
#define GTASAMF_GAME_PICKUP_TYPES_NONE (0) /* PICKUP_NONE */
#define GTASAMF_GAME_PICKUP_TYPES_IN_SHOP (1) /* PICKUP_IN_SHOP */
#define GTASAMF_GAME_PICKUP_TYPES_ON_STREET (2) /* PICKUP_ON_STREET */
#define GTASAMF_GAME_PICKUP_TYPES_ONCE (3) /* PICKUP_ONCE */
#define GTASAMF_GAME_PICKUP_TYPES_ONCE_TIMEOUT (4) /* PICKUP_ONCE_TIMEOUT */
#define GTASAMF_GAME_PICKUP_TYPES_ONCE_TIMEOUT_SLOW (5) /* PICKUP_ONCE_TIMEOUT_SLOW */
#define GTASAMF_GAME_PICKUP_TYPES_COLLECTABLE1 (6) /* PICKUP_COLLECTABLE1 */
#define GTASAMF_GAME_PICKUP_TYPES_IN_SHOP_OUT_OF_STOCK (7) /* PICKUP_IN_SHOP_OUT_OF_STOCK */
#define GTASAMF_GAME_PICKUP_TYPES_MONEY (8) /* PICKUP_MONEY */
#define GTASAMF_GAME_PICKUP_TYPES_MINE_INACTIVE (9) /* PICKUP_MINE_INACTIVE */
#define GTASAMF_GAME_PICKUP_TYPES_MINE_ARMED (10) /* PICKUP_MINE_ARMED */
#define GTASAMF_GAME_PICKUP_TYPES_NAUTICAL_MINE_INACTIVE (11) /* PICKUP_NAUTICAL_MINE_INACTIVE */
#define GTASAMF_GAME_PICKUP_TYPES_NAUTICAL_MINE_ARMED (12) /* PICKUP_NAUTICAL_MINE_ARMED */
#define GTASAMF_GAME_PICKUP_TYPES_FLOATINGPACKAGE (13) /* PICKUP_FLOATINGPACKAGE */
#define GTASAMF_GAME_PICKUP_TYPES_FLOATINGPACKAGE_FLOATING (14) /* PICKUP_FLOATINGPACKAGE_FLOATING */
#define GTASAMF_GAME_PICKUP_TYPES_ON_STREET_SLOW (15) /* PICKUP_ON_STREET_SLOW */
#define GTASAMF_GAME_PICKUP_TYPES_ASSET_REVENUE (16) /* PICKUP_ASSET_REVENUE */
#define GTASAMF_GAME_PICKUP_TYPES_PROPERTY_LOCKED (17) /* PICKUP_PROPERTY_LOCKED */
#define GTASAMF_GAME_PICKUP_TYPES_PROPERTY_FORSALE (18) /* PICKUP_PROPERTY_FORSALE */
#define GTASAMF_GAME_PICKUP_TYPES_MONEY_DOESNTDISAPPEAR (19) /* PICKUP_MONEY_DOESNTDISAPPEAR */
#define GTASAMF_GAME_PICKUP_TYPES_SNAPSHOT (20) /* PICKUP_SNAPSHOT */
#define GTASAMF_GAME_PICKUP_TYPES__2P (21) /* PICKUP_2P */
#define GTASAMF_GAME_PICKUP_TYPES_ONCE_FOR_MISSION (22) /* PICKUP_ONCE_FOR_MISSION */
#define GTASAMF_GAME_SET_PICKUP_TYPES_COUNT 23
static const gtasamf_game_entry gtasamf_game_set_pickup_types[23] = {
    {"none", 0},
    {"in_shop", 1},
    {"on_street", 2},
    {"once", 3},
    {"once_timeout", 4},
    {"once_timeout_slow", 5},
    {"collectable1", 6},
    {"in_shop_out_of_stock", 7},
    {"money", 8},
    {"mine_inactive", 9},
    {"mine_armed", 10},
    {"nautical_mine_inactive", 11},
    {"nautical_mine_armed", 12},
    {"floatingpackage", 13},
    {"floatingpackage_floating", 14},
    {"on_street_slow", 15},
    {"asset_revenue", 16},
    {"property_locked", 17},
    {"property_forsale", 18},
    {"money_doesntdisappear", 19},
    {"snapshot", 20},
    {"_2p", 21},
    {"once_for_mission", 22},
};

/* levels: the map's levels (cities) */
#define GTASAMF_GAME_LEVELS_GENERIC (0) /* LEVEL_GENERIC */
#define GTASAMF_GAME_LEVELS_LOSANGELES (1) /* LEVEL_LOSANGELES */
#define GTASAMF_GAME_LEVELS_SANFRANCISCO (2) /* LEVEL_SANFRANCISCO */
#define GTASAMF_GAME_LEVELS_LASVEGAS (3) /* LEVEL_LASVEGAS */
#define GTASAMF_GAME_LEVELS_MAX_LEVELS (4) /* MAX_LEVELS */
#define GTASAMF_GAME_SET_LEVELS_COUNT 5
static const gtasamf_game_entry gtasamf_game_set_levels[5] = {
    {"generic", 0},
    {"losangeles", 1},
    {"sanfrancisco", 2},
    {"lasvegas", 3},
    {"max_levels", 4},
};

/* areas: the interiors' areas (the main map is 0) */
#define GTASAMF_GAME_AREAS_MAIN_MAP (0) /* AREA_MAIN_MAP */
#define GTASAMF_GAME_AREAS_HOTEL (1) /* AREA_HOTEL */
#define GTASAMF_GAME_AREAS_MANSION (2) /* AREA_MANSION */
#define GTASAMF_GAME_AREAS_BANK (3) /* AREA_BANK */
#define GTASAMF_GAME_AREAS_MALL (4) /* AREA_MALL */
#define GTASAMF_GAME_AREAS_STRIP_CLUB (5) /* AREA_STRIP_CLUB */
#define GTASAMF_GAME_AREAS_LAWYERS (6) /* AREA_LAWYERS */
#define GTASAMF_GAME_AREAS_COFFEE_SHOP (7) /* AREA_COFFEE_SHOP */
#define GTASAMF_GAME_AREAS_CONCERT_HALL (8) /* AREA_CONCERT_HALL */
#define GTASAMF_GAME_AREAS_STUDIO (9) /* AREA_STUDIO */
#define GTASAMF_GAME_AREAS_RIFLE_RANGE (10) /* AREA_RIFLE_RANGE */
#define GTASAMF_GAME_AREAS_BIKER_BAR (11) /* AREA_BIKER_BAR */
#define GTASAMF_GAME_AREAS_POLICE_STATION (12) /* AREA_POLICE_STATION */
#define GTASAMF_GAME_AREAS_EVERYWHERE (13) /* AREA_EVERYWHERE */
#define GTASAMF_GAME_AREAS_DIRT (14) /* AREA_DIRT */
#define GTASAMF_GAME_AREAS_BLOOD (15) /* AREA_BLOOD */
#define GTASAMF_GAME_AREAS_OVALRING (16) /* AREA_OVALRING */
#define GTASAMF_GAME_AREAS_MALIBU_CLUB (17) /* AREA_MALIBU_CLUB */
#define GTASAMF_GAME_AREAS_PRINT_WORKS (18) /* AREA_PRINT_WORKS */
#define GTASAMF_GAME_AREAS_MAX_VISIBLE_AREAS (19) /* MAX_VISIBLE_AREAS */
#define GTASAMF_GAME_SET_AREAS_COUNT 20
static const gtasamf_game_entry gtasamf_game_set_areas[20] = {
    {"main_map", 0},
    {"hotel", 1},
    {"mansion", 2},
    {"bank", 3},
    {"mall", 4},
    {"strip_club", 5},
    {"lawyers", 6},
    {"coffee_shop", 7},
    {"concert_hall", 8},
    {"studio", 9},
    {"rifle_range", 10},
    {"biker_bar", 11},
    {"police_station", 12},
    {"everywhere", 13},
    {"dirt", 14},
    {"blood", 15},
    {"ovalring", 16},
    {"malibu_club", 17},
    {"print_works", 18},
    {"max_visible_areas", 19},
};

/* zone_types: kinds of map zone */
#define GTASAMF_GAME_ZONE_TYPES_NAVIGATION (0) /* ZONE_NAVIGATION */
#define GTASAMF_GAME_ZONE_TYPES_LOCAL_NAVIGATION (1) /* ZONE_LOCAL_NAVIGATION */
#define GTASAMF_GAME_ZONE_TYPES_INFORMATION (2) /* ZONE_INFORMATION */
#define GTASAMF_GAME_ZONE_TYPES_MAP (3) /* ZONE_MAP */
#define GTASAMF_GAME_SET_ZONE_TYPES_COUNT 4
static const gtasamf_game_entry gtasamf_game_set_zone_types[4] = {
    {"navigation", 0},
    {"local_navigation", 1},
    {"information", 2},
    {"map", 3},
};

/* pop_races: ped races for the population */
#define GTASAMF_GAME_POP_RACES_NONE (0) /* POPRACE_NONE */
#define GTASAMF_GAME_POP_RACES_B (1) /* POPRACE_B */
#define GTASAMF_GAME_POP_RACES_W (2) /* POPRACE_W */
#define GTASAMF_GAME_POP_RACES_WB (3) /* POPRACE_WB */
#define GTASAMF_GAME_POP_RACES_O (4) /* POPRACE_O */
#define GTASAMF_GAME_POP_RACES_OB (5) /* POPRACE_OB */
#define GTASAMF_GAME_POP_RACES_OW (6) /* POPRACE_OW */
#define GTASAMF_GAME_POP_RACES_OWB (7) /* POPRACE_OWB */
#define GTASAMF_GAME_POP_RACES_H (8) /* POPRACE_H */
#define GTASAMF_GAME_POP_RACES_HB (9) /* POPRACE_HB */
#define GTASAMF_GAME_POP_RACES_HW (10) /* POPRACE_HW */
#define GTASAMF_GAME_POP_RACES_HWB (11) /* POPRACE_HWB */
#define GTASAMF_GAME_POP_RACES_HO (12) /* POPRACE_HO */
#define GTASAMF_GAME_POP_RACES_HOB (13) /* POPRACE_HOB */
#define GTASAMF_GAME_POP_RACES_HOW (14) /* POPRACE_HOW */
#define GTASAMF_GAME_POP_RACES_HOWB (15) /* POPRACE_HOWB */
#define GTASAMF_GAME_SET_POP_RACES_COUNT 16
static const gtasamf_game_entry gtasamf_game_set_pop_races[16] = {
    {"none", 0},
    {"b", 1},
    {"w", 2},
    {"wb", 3},
    {"o", 4},
    {"ob", 5},
    {"ow", 6},
    {"owb", 7},
    {"h", 8},
    {"hb", 9},
    {"hw", 10},
    {"hwb", 11},
    {"ho", 12},
    {"hob", 13},
    {"how", 14},
    {"howb", 15},
};

/* pop_zones: population zone types */
#define GTASAMF_GAME_POP_ZONES_BUSINESS (0) /* POPCYCLE_ZONE_BUSINESS */
#define GTASAMF_GAME_POP_ZONES_DESERT (1) /* POPCYCLE_ZONE_DESERT */
#define GTASAMF_GAME_POP_ZONES_ENTERTAINMENT (2) /* POPCYCLE_ZONE_ENTERTAINMENT */
#define GTASAMF_GAME_POP_ZONES_COUNTRYSIDE (3) /* POPCYCLE_ZONE_COUNTRYSIDE */
#define GTASAMF_GAME_POP_ZONES_RESIDENTIAL_RICH (4) /* POPCYCLE_ZONE_RESIDENTIAL_RICH */
#define GTASAMF_GAME_POP_ZONES_RESIDENTIAL_AVERAGE (5) /* POPCYCLE_ZONE_RESIDENTIAL_AVERAGE */
#define GTASAMF_GAME_POP_ZONES_RESIDENTIAL_POOR (6) /* POPCYCLE_ZONE_RESIDENTIAL_POOR */
#define GTASAMF_GAME_POP_ZONES_GANGLAND (7) /* POPCYCLE_ZONE_GANGLAND */
#define GTASAMF_GAME_POP_ZONES_BEACH (8) /* POPCYCLE_ZONE_BEACH */
#define GTASAMF_GAME_POP_ZONES_SHOPPING (9) /* POPCYCLE_ZONE_SHOPPING */
#define GTASAMF_GAME_POP_ZONES_PARK (10) /* POPCYCLE_ZONE_PARK */
#define GTASAMF_GAME_POP_ZONES_INDUSTRY (11) /* POPCYCLE_ZONE_INDUSTRY */
#define GTASAMF_GAME_POP_ZONES_ENTERTAINMENT_BUSY (12) /* POPCYCLE_ZONE_ENTERTAINMENT_BUSY */
#define GTASAMF_GAME_POP_ZONES_SHOPPING_BUSY (13) /* POPCYCLE_ZONE_SHOPPING_BUSY */
#define GTASAMF_GAME_POP_ZONES_SHOPPING_POSH (14) /* POPCYCLE_ZONE_SHOPPING_POSH */
#define GTASAMF_GAME_POP_ZONES_RESIDENTIAL_RICH_SECLUDED (15) /* POPCYCLE_ZONE_RESIDENTIAL_RICH_SECLUDED */
#define GTASAMF_GAME_POP_ZONES_AIRPORT (16) /* POPCYCLE_ZONE_AIRPORT */
#define GTASAMF_GAME_POP_ZONES_GOLF_CLUB (17) /* POPCYCLE_ZONE_GOLF_CLUB */
#define GTASAMF_GAME_POP_ZONES_OUT_OF_TOWN_FACTORY (18) /* POPCYCLE_ZONE_OUT_OF_TOWN_FACTORY */
#define GTASAMF_GAME_POP_ZONES_AIRPORT_RUNWAY (19) /* POPCYCLE_ZONE_AIRPORT_RUNWAY */
#define GTASAMF_GAME_POP_ZONES_POPCYCLE_ZONETYPES (20) /* POPCYCLE_ZONETYPES */
#define GTASAMF_GAME_SET_POP_ZONES_COUNT 21
static const gtasamf_game_entry gtasamf_game_set_pop_zones[21] = {
    {"business", 0},
    {"desert", 1},
    {"entertainment", 2},
    {"countryside", 3},
    {"residential_rich", 4},
    {"residential_average", 5},
    {"residential_poor", 6},
    {"gangland", 7},
    {"beach", 8},
    {"shopping", 9},
    {"park", 10},
    {"industry", 11},
    {"entertainment_busy", 12},
    {"shopping_busy", 13},
    {"shopping_posh", 14},
    {"residential_rich_secluded", 15},
    {"airport", 16},
    {"golf_club", 17},
    {"out_of_town_factory", 18},
    {"airport_runway", 19},
    {"popcycle_zonetypes", 20},
};

/* pop_groups: population groups */
#define GTASAMF_GAME_POP_GROUPS_WORKERS (0) /* POPCYCLE_GROUP_WORKERS */
#define GTASAMF_GAME_POP_GROUPS_BUSINESS (1) /* POPCYCLE_GROUP_BUSINESS */
#define GTASAMF_GAME_POP_GROUPS_CLUBBERS (2) /* POPCYCLE_GROUP_CLUBBERS */
#define GTASAMF_GAME_POP_GROUPS_FARMERS (3) /* POPCYCLE_GROUP_FARMERS */
#define GTASAMF_GAME_POP_GROUPS_BEACHFOLK (4) /* POPCYCLE_GROUP_BEACHFOLK */
#define GTASAMF_GAME_POP_GROUPS_PARKFOLK (5) /* POPCYCLE_GROUP_PARKFOLK */
#define GTASAMF_GAME_POP_GROUPS_CASUAL_RICH (6) /* POPCYCLE_GROUP_CASUAL_RICH */
#define GTASAMF_GAME_POP_GROUPS_CASUAL_AVERAGE (7) /* POPCYCLE_GROUP_CASUAL_AVERAGE */
#define GTASAMF_GAME_POP_GROUPS_CASUAL_POOR (8) /* POPCYCLE_GROUP_CASUAL_POOR */
#define GTASAMF_GAME_POP_GROUPS_PROSTITUTES (9) /* POPCYCLE_GROUP_PROSTITUTES */
#define GTASAMF_GAME_POP_GROUPS_CRIMINALS (10) /* POPCYCLE_GROUP_CRIMINALS */
#define GTASAMF_GAME_POP_GROUPS_GOLFERS (11) /* POPCYCLE_GROUP_GOLFERS */
#define GTASAMF_GAME_POP_GROUPS_SERVANTS (12) /* POPCYCLE_GROUP_SERVANTS */
#define GTASAMF_GAME_POP_GROUPS_AIRCREW (13) /* POPCYCLE_GROUP_AIRCREW */
#define GTASAMF_GAME_POP_GROUPS_ENTERTAINERS (14) /* POPCYCLE_GROUP_ENTERTAINERS */
#define GTASAMF_GAME_POP_GROUPS_OUT_OF_TOWN_FACTORY_WORKERS (15) /* POPCYCLE_GROUP_OUT_OF_TOWN_FACTORY_WORKERS */
#define GTASAMF_GAME_POP_GROUPS_DESERT_FOLK (16) /* POPCYCLE_GROUP_DESERT_FOLK */
#define GTASAMF_GAME_POP_GROUPS_AIRCREW_RUNWAY (17) /* POPCYCLE_GROUP_AIRCREW_RUNWAY */
#define GTASAMF_GAME_POP_GROUPS_POPCYCLE_TYPEGROUPS (18) /* POPCYCLE_TYPEGROUPS */
#define GTASAMF_GAME_SET_POP_GROUPS_COUNT 19
static const gtasamf_game_entry gtasamf_game_set_pop_groups[19] = {
    {"workers", 0},
    {"business", 1},
    {"clubbers", 2},
    {"farmers", 3},
    {"beachfolk", 4},
    {"parkfolk", 5},
    {"casual_rich", 6},
    {"casual_average", 7},
    {"casual_poor", 8},
    {"prostitutes", 9},
    {"criminals", 10},
    {"golfers", 11},
    {"servants", 12},
    {"aircrew", 13},
    {"entertainers", 14},
    {"out_of_town_factory_workers", 15},
    {"desert_folk", 16},
    {"aircrew_runway", 17},
    {"popcycle_typegroups", 18},
};

/* interior_types: kinds of interior */
#define GTASAMF_GAME_INTERIOR_TYPES_SHOP (0) /* IT_SHOP */
#define GTASAMF_GAME_INTERIOR_TYPES_OFFICE (1) /* IT_OFFICE */
#define GTASAMF_GAME_INTERIOR_TYPES_LOUNGE (2) /* IT_LOUNGE */
#define GTASAMF_GAME_INTERIOR_TYPES_BEDROOM (3) /* IT_BEDROOM */
#define GTASAMF_GAME_INTERIOR_TYPES_KITCHEN (4) /* IT_KITCHEN */
#define GTASAMF_GAME_INTERIOR_TYPES_BATHROOM (5) /* IT_BATHROOM */
#define GTASAMF_GAME_INTERIOR_TYPES_OFFLICENSE (6) /* IT_OFFLICENSE */
#define GTASAMF_GAME_INTERIOR_TYPES_HOTELROOM (7) /* IT_HOTELROOM */
#define GTASAMF_GAME_INTERIOR_TYPES_MISC (8) /* IT_MISC */
#define GTASAMF_GAME_INTERIOR_TYPES_MAX_NUM_INTERIOR_TYPES (9) /* MAX_NUM_INTERIOR_TYPES */
#define GTASAMF_GAME_INTERIOR_TYPES_TESTROOM (99) /* IT_TESTROOM */
#define GTASAMF_GAME_SET_INTERIOR_TYPES_COUNT 11
static const gtasamf_game_entry gtasamf_game_set_interior_types[11] = {
    {"shop", 0},
    {"office", 1},
    {"lounge", 2},
    {"bedroom", 3},
    {"kitchen", 4},
    {"bathroom", 5},
    {"offlicense", 6},
    {"hotelroom", 7},
    {"misc", 8},
    {"max_num_interior_types", 9},
    {"testroom", 99},
};

/* crime_types: crimes the police respond to */
#define GTASAMF_GAME_CRIME_TYPES_NONE (0) /* CRIME_NONE */
#define GTASAMF_GAME_CRIME_TYPES_POSSESSION_GUN (1) /* CRIME_POSSESSION_GUN */
#define GTASAMF_GAME_CRIME_TYPES_HIT_PED (2) /* CRIME_HIT_PED */
#define GTASAMF_GAME_CRIME_TYPES_HIT_COP (3) /* CRIME_HIT_COP */
#define GTASAMF_GAME_CRIME_TYPES_SHOOT_PED (4) /* CRIME_SHOOT_PED */
#define GTASAMF_GAME_CRIME_TYPES_SHOOT_COP (5) /* CRIME_SHOOT_COP */
#define GTASAMF_GAME_CRIME_TYPES_STEAL_CAR (6) /* CRIME_STEAL_CAR */
#define GTASAMF_GAME_CRIME_TYPES_RUN_REDLIGHT (7) /* CRIME_RUN_REDLIGHT */
#define GTASAMF_GAME_CRIME_TYPES_RECKLESS_DRIVING (8) /* CRIME_RECKLESS_DRIVING */
#define GTASAMF_GAME_CRIME_TYPES_SPEEDING (9) /* CRIME_SPEEDING */
#define GTASAMF_GAME_CRIME_TYPES_RUNOVER_PED (10) /* CRIME_RUNOVER_PED */
#define GTASAMF_GAME_CRIME_TYPES_RUNOVER_COP (11) /* CRIME_RUNOVER_COP */
#define GTASAMF_GAME_CRIME_TYPES_DESTROY_HELI (12) /* CRIME_DESTROY_HELI */
#define GTASAMF_GAME_CRIME_TYPES_PED_SET_ON_FIRE (13) /* CRIME_PED_SET_ON_FIRE */
#define GTASAMF_GAME_CRIME_TYPES_COP_SET_ON_FIRE (14) /* CRIME_COP_SET_ON_FIRE */
#define GTASAMF_GAME_CRIME_TYPES_CAR_SET_ON_FIRE (15) /* CRIME_CAR_SET_ON_FIRE */
#define GTASAMF_GAME_CRIME_TYPES_DESTROY_PLANE (16) /* CRIME_DESTROY_PLANE */
#define GTASAMF_GAME_CRIME_TYPES_CAUSE_EXPLOSION (17) /* CRIME_CAUSE_EXPLOSION */
#define GTASAMF_GAME_CRIME_TYPES_STAB_PED (18) /* CRIME_STAB_PED */
#define GTASAMF_GAME_CRIME_TYPES_STAB_COP (19) /* CRIME_STAB_COP */
#define GTASAMF_GAME_CRIME_TYPES_DESTROY_VEHICLE (20) /* CRIME_DESTROY_VEHICLE */
#define GTASAMF_GAME_CRIME_TYPES_DAMAGE_TO_PROPERTY (21) /* CRIME_DAMAGE_TO_PROPERTY */
#define GTASAMF_GAME_CRIME_TYPES_TARGET_COP (22) /* CRIME_TARGET_COP */
#define GTASAMF_GAME_CRIME_TYPES_MAX_CRIMES (23) /* MAX_CRIMES */
#define GTASAMF_GAME_SET_CRIME_TYPES_COUNT 24
static const gtasamf_game_entry gtasamf_game_set_crime_types[24] = {
    {"none", 0},
    {"possession_gun", 1},
    {"hit_ped", 2},
    {"hit_cop", 3},
    {"shoot_ped", 4},
    {"shoot_cop", 5},
    {"steal_car", 6},
    {"run_redlight", 7},
    {"reckless_driving", 8},
    {"speeding", 9},
    {"runover_ped", 10},
    {"runover_cop", 11},
    {"destroy_heli", 12},
    {"ped_set_on_fire", 13},
    {"cop_set_on_fire", 14},
    {"car_set_on_fire", 15},
    {"destroy_plane", 16},
    {"cause_explosion", 17},
    {"stab_ped", 18},
    {"stab_cop", 19},
    {"destroy_vehicle", 20},
    {"damage_to_property", 21},
    {"target_cop", 22},
    {"max_crimes", 23},
};

/* wanted_levels: wanted levels */
#define GTASAMF_GAME_WANTED_LEVELS_CLEAN (0) /* WANTED_CLEAN */
#define GTASAMF_GAME_WANTED_LEVELS_LEVEL1 (1) /* WANTED_LEVEL1 */
#define GTASAMF_GAME_WANTED_LEVELS_LEVEL2 (2) /* WANTED_LEVEL2 */
#define GTASAMF_GAME_WANTED_LEVELS_LEVEL3 (3) /* WANTED_LEVEL3 */
#define GTASAMF_GAME_WANTED_LEVELS_LEVEL4 (4) /* WANTED_LEVEL4 */
#define GTASAMF_GAME_WANTED_LEVELS_LEVEL5 (5) /* WANTED_LEVEL5 */
#define GTASAMF_GAME_WANTED_LEVELS_LEVEL6 (6) /* WANTED_LEVEL6 */
#define GTASAMF_GAME_SET_WANTED_LEVELS_COUNT 7
static const gtasamf_game_entry gtasamf_game_set_wanted_levels[7] = {
    {"clean", 0},
    {"level1", 1},
    {"level2", 2},
    {"level3", 3},
    {"level4", 4},
    {"level5", 5},
    {"level6", 6},
};

/* radio_stations: radio stations */
#define GTASAMF_GAME_RADIO_STATIONS_POLICE_BAND (0) /* RS_POLICE_BAND */
#define GTASAMF_GAME_RADIO_STATIONS_CLASSIC_HIP_HOP (1) /* RS_CLASSIC_HIP_HOP */
#define GTASAMF_GAME_RADIO_STATIONS_COUNTRY (2) /* RS_COUNTRY */
#define GTASAMF_GAME_RADIO_STATIONS_CLASSIC_ROCK (3) /* RS_CLASSIC_ROCK */
#define GTASAMF_GAME_RADIO_STATIONS_DISCO_FUNK_SOUL (4) /* RS_DISCO_FUNK_SOUL */
#define GTASAMF_GAME_RADIO_STATIONS_HOUSE_CLASSICS (5) /* RS_HOUSE_CLASSICS */
#define GTASAMF_GAME_RADIO_STATIONS_MODERN_HIP_HOP (6) /* RS_MODERN_HIP_HOP */
#define GTASAMF_GAME_RADIO_STATIONS_MODERN_ROCK (7) /* RS_MODERN_ROCK */
#define GTASAMF_GAME_RADIO_STATIONS_NEW_JACK_SWING (8) /* RS_NEW_JACK_SWING */
#define GTASAMF_GAME_RADIO_STATIONS_REGGAE (9) /* RS_REGGAE */
#define GTASAMF_GAME_RADIO_STATIONS_RARE_GROOVE (10) /* RS_RARE_GROOVE */
#define GTASAMF_GAME_RADIO_STATIONS_TALK (11) /* RS_TALK */
#define GTASAMF_GAME_RADIO_STATIONS_MP3 (12) /* RS_MP3 */
#define GTASAMF_GAME_RADIO_STATIONS_OFF (13) /* RS_OFF */
#define GTASAMF_GAME_RADIO_STATIONS_NUM_RADIO_STATIONS (14) /* NUM_RADIO_STATIONS */
#define GTASAMF_GAME_SET_RADIO_STATIONS_COUNT 15
static const gtasamf_game_entry gtasamf_game_set_radio_stations[15] = {
    {"police_band", 0},
    {"classic_hip_hop", 1},
    {"country", 2},
    {"classic_rock", 3},
    {"disco_funk_soul", 4},
    {"house_classics", 5},
    {"modern_hip_hop", 6},
    {"modern_rock", 7},
    {"new_jack_swing", 8},
    {"reggae", 9},
    {"rare_groove", 10},
    {"talk", 11},
    {"mp3", 12},
    {"off", 13},
    {"num_radio_stations", 14},
};

/* garage_types: kinds of garage */
#define GTASAMF_GAME_GARAGE_TYPES_NONE (0) /* GARAGE_NONE */
#define GTASAMF_GAME_GARAGE_TYPES_MISSION (1) /* GARAGE_MISSION */
#define GTASAMF_GAME_GARAGE_TYPES_BOMBSHOP1 (2) /* GARAGE_BOMBSHOP1 */
#define GTASAMF_GAME_GARAGE_TYPES_BOMBSHOP2 (3) /* GARAGE_BOMBSHOP2 */
#define GTASAMF_GAME_GARAGE_TYPES_BOMBSHOP3 (4) /* GARAGE_BOMBSHOP3 */
#define GTASAMF_GAME_GARAGE_TYPES_RESPRAY (5) /* GARAGE_RESPRAY */
#define GTASAMF_GAME_GARAGE_TYPES_COLLECTORSITEMS (6) /* GARAGE_COLLECTORSITEMS */
#define GTASAMF_GAME_GARAGE_TYPES_COLLECTSPECIFICCARS (7) /* GARAGE_COLLECTSPECIFICCARS */
#define GTASAMF_GAME_GARAGE_TYPES_COLLECTCARS_1 (8) /* GARAGE_COLLECTCARS_1 */
#define GTASAMF_GAME_GARAGE_TYPES_COLLECTCARS_2 (9) /* GARAGE_COLLECTCARS_2 */
#define GTASAMF_GAME_GARAGE_TYPES_COLLECTCARS_3 (10) /* GARAGE_COLLECTCARS_3 */
#define GTASAMF_GAME_GARAGE_TYPES_FORCARTOCOMEOUTOF (11) /* GARAGE_FORCARTOCOMEOUTOF */
#define GTASAMF_GAME_GARAGE_TYPES__60SECONDS (12) /* GARAGE_60SECONDS */
#define GTASAMF_GAME_GARAGE_TYPES_CRUSHER (13) /* GARAGE_CRUSHER */
#define GTASAMF_GAME_GARAGE_TYPES_MISSION_KEEPCAR (14) /* GARAGE_MISSION_KEEPCAR */
#define GTASAMF_GAME_GARAGE_TYPES_FOR_SCRIPT_TO_OPEN (15) /* GARAGE_FOR_SCRIPT_TO_OPEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_ONE (16) /* GARAGE_HIDEOUT_ONE */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_TWO (17) /* GARAGE_HIDEOUT_TWO */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_THREE (18) /* GARAGE_HIDEOUT_THREE */
#define GTASAMF_GAME_GARAGE_TYPES_FOR_SCRIPT_TO_OPEN_AND_CLOSE (19) /* GARAGE_FOR_SCRIPT_TO_OPEN_AND_CLOSE */
#define GTASAMF_GAME_GARAGE_TYPES_KEEPS_OPENING_FOR_SPECIFIC_CAR (20) /* GARAGE_KEEPS_OPENING_FOR_SPECIFIC_CAR */
#define GTASAMF_GAME_GARAGE_TYPES_MISSION_KEEPCAR_REMAINCLOSED (21) /* GARAGE_MISSION_KEEPCAR_REMAINCLOSED */
#define GTASAMF_GAME_GARAGE_TYPES_COLLECTCARS_4 (22) /* GARAGE_COLLECTCARS_4 */
#define GTASAMF_GAME_GARAGE_TYPES_FOR_SCRIPT_TO_OPEN_CLOSE_FOR_SPECIFIED_CAR (23) /* GARAGE_FOR_SCRIPT_TO_OPEN_CLOSE_FOR_SPECIFIED_CAR */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_FOUR (24) /* GARAGE_HIDEOUT_FOUR */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_FIVE (25) /* GARAGE_HIDEOUT_FIVE */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_SIX (26) /* GARAGE_HIDEOUT_SIX */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_SEVEN (27) /* GARAGE_HIDEOUT_SEVEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_EIGHT (28) /* GARAGE_HIDEOUT_EIGHT */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_NINE (29) /* GARAGE_HIDEOUT_NINE */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_TEN (30) /* GARAGE_HIDEOUT_TEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_ELEVEN (31) /* GARAGE_HIDEOUT_ELEVEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_TWELVE (32) /* GARAGE_HIDEOUT_TWELVE */
#define GTASAMF_GAME_GARAGE_TYPES_POLICE_IMPOUND_LA (33) /* GARAGE_POLICE_IMPOUND_LA */
#define GTASAMF_GAME_GARAGE_TYPES_POLICE_IMPOUND_SF (34) /* GARAGE_POLICE_IMPOUND_SF */
#define GTASAMF_GAME_GARAGE_TYPES_POLICE_IMPOUND_LV (35) /* GARAGE_POLICE_IMPOUND_LV */
#define GTASAMF_GAME_GARAGE_TYPES_OPEN_FOR_LOW_RIDERS (36) /* GARAGE_OPEN_FOR_LOW_RIDERS */
#define GTASAMF_GAME_GARAGE_TYPES_OPEN_FOR_STREET_RACERS (37) /* GARAGE_OPEN_FOR_STREET_RACERS */
#define GTASAMF_GAME_GARAGE_TYPES_OPEN_FOR_NORMAL_CARS (38) /* GARAGE_OPEN_FOR_NORMAL_CARS */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_THIRTEEN (39) /* GARAGE_HIDEOUT_THIRTEEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_FOURTEEN (40) /* GARAGE_HIDEOUT_FOURTEEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_FIFTEEN (41) /* GARAGE_HIDEOUT_FIFTEEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_SIXTEEN (42) /* GARAGE_HIDEOUT_SIXTEEN */
#define GTASAMF_GAME_GARAGE_TYPES_CLOSE_WHEN_EMPTY (43) /* GARAGE_CLOSE_WHEN_EMPTY */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_SEVENTEEN (44) /* GARAGE_HIDEOUT_SEVENTEEN */
#define GTASAMF_GAME_GARAGE_TYPES_HIDEOUT_EIGHTEEN (45) /* GARAGE_HIDEOUT_EIGHTEEN */
#define GTASAMF_GAME_GARAGE_TYPES_MAX_NUM_GARAGES (50) /* MAX_NUM_GARAGES, an invented name */
#define GTASAMF_GAME_SET_GARAGE_TYPES_COUNT 47
static const gtasamf_game_entry gtasamf_game_set_garage_types[47] = {
    {"none", 0},
    {"mission", 1},
    {"bombshop1", 2},
    {"bombshop2", 3},
    {"bombshop3", 4},
    {"respray", 5},
    {"collectorsitems", 6},
    {"collectspecificcars", 7},
    {"collectcars_1", 8},
    {"collectcars_2", 9},
    {"collectcars_3", 10},
    {"forcartocomeoutof", 11},
    {"_60seconds", 12},
    {"crusher", 13},
    {"mission_keepcar", 14},
    {"for_script_to_open", 15},
    {"hideout_one", 16},
    {"hideout_two", 17},
    {"hideout_three", 18},
    {"for_script_to_open_and_close", 19},
    {"keeps_opening_for_specific_car", 20},
    {"mission_keepcar_remainclosed", 21},
    {"collectcars_4", 22},
    {"for_script_to_open_close_for_specified_car", 23},
    {"hideout_four", 24},
    {"hideout_five", 25},
    {"hideout_six", 26},
    {"hideout_seven", 27},
    {"hideout_eight", 28},
    {"hideout_nine", 29},
    {"hideout_ten", 30},
    {"hideout_eleven", 31},
    {"hideout_twelve", 32},
    {"police_impound_la", 33},
    {"police_impound_sf", 34},
    {"police_impound_lv", 35},
    {"open_for_low_riders", 36},
    {"open_for_street_racers", 37},
    {"open_for_normal_cars", 38},
    {"hideout_thirteen", 39},
    {"hideout_fourteen", 40},
    {"hideout_fifteen", 41},
    {"hideout_sixteen", 42},
    {"close_when_empty", 43},
    {"hideout_seventeen", 44},
    {"hideout_eighteen", 45},
    {"max_num_garages", 50},
};

/* surface_types: surface types (surface.dat) */
#define GTASAMF_GAME_SURFACE_TYPES_DEFAULT_ (0) /* SURFACE_TYPE_DEFAULT */
#define GTASAMF_GAME_SURFACE_TYPES_TARMAC (1) /* SURFACE_TYPE_TARMAC */
#define GTASAMF_GAME_SURFACE_TYPES_TARMAC_FUCKED (2) /* SURFACE_TYPE_TARMAC_FUCKED */
#define GTASAMF_GAME_SURFACE_TYPES_TARMAC_REALLYFUCKED (3) /* SURFACE_TYPE_TARMAC_REALLYFUCKED */
#define GTASAMF_GAME_SURFACE_TYPES_PAVEMENT (4) /* SURFACE_TYPE_PAVEMENT */
#define GTASAMF_GAME_SURFACE_TYPES_PAVEMENT_FUCKED (5) /* SURFACE_TYPE_PAVEMENT_FUCKED */
#define GTASAMF_GAME_SURFACE_TYPES_GRAVEL (6) /* SURFACE_TYPE_GRAVEL */
#define GTASAMF_GAME_SURFACE_TYPES_FUCKED_CONCRETE (7) /* SURFACE_TYPE_FUCKED_CONCRETE */
#define GTASAMF_GAME_SURFACE_TYPES_PAINTED_GROUND (8) /* SURFACE_TYPE_PAINTED_GROUND */
#define GTASAMF_GAME_SURFACE_TYPES_GRASS_SHORT_LUSH (9) /* SURFACE_TYPE_GRASS_SHORT_LUSH */
#define GTASAMF_GAME_SURFACE_TYPES_GRASS_MEDIUM_LUSH (10) /* SURFACE_TYPE_GRASS_MEDIUM_LUSH */
#define GTASAMF_GAME_SURFACE_TYPES_GRASS_LONG_LUSH (11) /* SURFACE_TYPE_GRASS_LONG_LUSH */
#define GTASAMF_GAME_SURFACE_TYPES_GRASS_SHORT_DRY (12) /* SURFACE_TYPE_GRASS_SHORT_DRY */
#define GTASAMF_GAME_SURFACE_TYPES_GRASS_MEDIUM_DRY (13) /* SURFACE_TYPE_GRASS_MEDIUM_DRY */
#define GTASAMF_GAME_SURFACE_TYPES_GRASS_LONG_DRY (14) /* SURFACE_TYPE_GRASS_LONG_DRY */
#define GTASAMF_GAME_SURFACE_TYPES_GOLFGRASS_ROUGH (15) /* SURFACE_TYPE_GOLFGRASS_ROUGH */
#define GTASAMF_GAME_SURFACE_TYPES_GOLFGRASS_SMOOTH (16) /* SURFACE_TYPE_GOLFGRASS_SMOOTH */
#define GTASAMF_GAME_SURFACE_TYPES_STEEP_SLIDYGRASS (17) /* SURFACE_TYPE_STEEP_SLIDYGRASS */
#define GTASAMF_GAME_SURFACE_TYPES_STEEP_CLIFF (18) /* SURFACE_TYPE_STEEP_CLIFF */
#define GTASAMF_GAME_SURFACE_TYPES_FLOWERBED (19) /* SURFACE_TYPE_FLOWERBED */
#define GTASAMF_GAME_SURFACE_TYPES_MEADOW (20) /* SURFACE_TYPE_MEADOW */
#define GTASAMF_GAME_SURFACE_TYPES_WASTEGROUND (21) /* SURFACE_TYPE_WASTEGROUND */
#define GTASAMF_GAME_SURFACE_TYPES_WOODLANDGROUND (22) /* SURFACE_TYPE_WOODLANDGROUND */
#define GTASAMF_GAME_SURFACE_TYPES_VEGETATION (23) /* SURFACE_TYPE_VEGETATION */
#define GTASAMF_GAME_SURFACE_TYPES_MUD_WET (24) /* SURFACE_TYPE_MUD_WET */
#define GTASAMF_GAME_SURFACE_TYPES_MUD_DRY (25) /* SURFACE_TYPE_MUD_DRY */
#define GTASAMF_GAME_SURFACE_TYPES_DIRT (26) /* SURFACE_TYPE_DIRT */
#define GTASAMF_GAME_SURFACE_TYPES_DIRTTRACK (27) /* SURFACE_TYPE_DIRTTRACK */
#define GTASAMF_GAME_SURFACE_TYPES_SAND_DEEP (28) /* SURFACE_TYPE_SAND_DEEP */
#define GTASAMF_GAME_SURFACE_TYPES_SAND_MEDIUM (29) /* SURFACE_TYPE_SAND_MEDIUM */
#define GTASAMF_GAME_SURFACE_TYPES_SAND_COMPACT (30) /* SURFACE_TYPE_SAND_COMPACT */
#define GTASAMF_GAME_SURFACE_TYPES_SAND_ARID (31) /* SURFACE_TYPE_SAND_ARID */
#define GTASAMF_GAME_SURFACE_TYPES_SAND_MORE (32) /* SURFACE_TYPE_SAND_MORE */
#define GTASAMF_GAME_SURFACE_TYPES_SAND_BEACH (33) /* SURFACE_TYPE_SAND_BEACH */
#define GTASAMF_GAME_SURFACE_TYPES_CONCRETE_BEACH (34) /* SURFACE_TYPE_CONCRETE_BEACH */
#define GTASAMF_GAME_SURFACE_TYPES_ROCK_DRY (35) /* SURFACE_TYPE_ROCK_DRY */
#define GTASAMF_GAME_SURFACE_TYPES_ROCK_WET (36) /* SURFACE_TYPE_ROCK_WET */
#define GTASAMF_GAME_SURFACE_TYPES_ROCK_CLIFF (37) /* SURFACE_TYPE_ROCK_CLIFF */
#define GTASAMF_GAME_SURFACE_TYPES_WATER_RIVERBED (38) /* SURFACE_TYPE_WATER_RIVERBED */
#define GTASAMF_GAME_SURFACE_TYPES_WATER_SHALLOW (39) /* SURFACE_TYPE_WATER_SHALLOW */
#define GTASAMF_GAME_SURFACE_TYPES_CORNFIELD (40) /* SURFACE_TYPE_CORNFIELD */
#define GTASAMF_GAME_SURFACE_TYPES_HEDGE (41) /* SURFACE_TYPE_HEDGE */
#define GTASAMF_GAME_SURFACE_TYPES_WOOD_CRATES (42) /* SURFACE_TYPE_WOOD_CRATES */
#define GTASAMF_GAME_SURFACE_TYPES_WOOD_SOLID (43) /* SURFACE_TYPE_WOOD_SOLID */
#define GTASAMF_GAME_SURFACE_TYPES_WOOD_THIN (44) /* SURFACE_TYPE_WOOD_THIN */
#define GTASAMF_GAME_SURFACE_TYPES_GLASS (45) /* SURFACE_TYPE_GLASS */
#define GTASAMF_GAME_SURFACE_TYPES_GLASS_WINDOWS_LARGE (46) /* SURFACE_TYPE_GLASS_WINDOWS_LARGE */
#define GTASAMF_GAME_SURFACE_TYPES_GLASS_WINDOWS_SMALL (47) /* SURFACE_TYPE_GLASS_WINDOWS_SMALL */
#define GTASAMF_GAME_SURFACE_TYPES_EMPTY1 (48) /* SURFACE_TYPE_EMPTY1 */
#define GTASAMF_GAME_SURFACE_TYPES_EMPTY2 (49) /* SURFACE_TYPE_EMPTY2 */
#define GTASAMF_GAME_SURFACE_TYPES_GARAGE_DOOR (50) /* SURFACE_TYPE_GARAGE_DOOR */
#define GTASAMF_GAME_SURFACE_TYPES_THICK_METAL_PLATE (51) /* SURFACE_TYPE_THICK_METAL_PLATE */
#define GTASAMF_GAME_SURFACE_TYPES_SCAFFOLD_POLE (52) /* SURFACE_TYPE_SCAFFOLD_POLE */
#define GTASAMF_GAME_SURFACE_TYPES_LAMP_POST (53) /* SURFACE_TYPE_LAMP_POST */
#define GTASAMF_GAME_SURFACE_TYPES_METAL_GATE (54) /* SURFACE_TYPE_METAL_GATE */
#define GTASAMF_GAME_SURFACE_TYPES_METAL_CHAIN_FENCE (55) /* SURFACE_TYPE_METAL_CHAIN_FENCE */
#define GTASAMF_GAME_SURFACE_TYPES_GIRDER (56) /* SURFACE_TYPE_GIRDER */
#define GTASAMF_GAME_SURFACE_TYPES_FIRE_HYDRANT (57) /* SURFACE_TYPE_FIRE_HYDRANT */
#define GTASAMF_GAME_SURFACE_TYPES_CONTAINER (58) /* SURFACE_TYPE_CONTAINER */
#define GTASAMF_GAME_SURFACE_TYPES_NEWS_VENDOR (59) /* SURFACE_TYPE_NEWS_VENDOR */
#define GTASAMF_GAME_SURFACE_TYPES_WHEELBASE (60) /* SURFACE_TYPE_WHEELBASE */
#define GTASAMF_GAME_SURFACE_TYPES_CARDBOARDBOX (61) /* SURFACE_TYPE_CARDBOARDBOX */
#define GTASAMF_GAME_SURFACE_TYPES_PED (62) /* SURFACE_TYPE_PED */
#define GTASAMF_GAME_SURFACE_TYPES_CAR (63) /* SURFACE_TYPE_CAR */
#define GTASAMF_GAME_SURFACE_TYPES_CAR_PANEL (64) /* SURFACE_TYPE_CAR_PANEL */
#define GTASAMF_GAME_SURFACE_TYPES_CAR_MOVINGCOMPONENT (65) /* SURFACE_TYPE_CAR_MOVINGCOMPONENT */
#define GTASAMF_GAME_SURFACE_TYPES_TRANSPARENT_CLOTH (66) /* SURFACE_TYPE_TRANSPARENT_CLOTH */
#define GTASAMF_GAME_SURFACE_TYPES_RUBBER (67) /* SURFACE_TYPE_RUBBER */
#define GTASAMF_GAME_SURFACE_TYPES_PLASTIC (68) /* SURFACE_TYPE_PLASTIC */
#define GTASAMF_GAME_SURFACE_TYPES_TRANSPARENT_STONE (69) /* SURFACE_TYPE_TRANSPARENT_STONE */
#define GTASAMF_GAME_SURFACE_TYPES_WOOD_BENCH (70) /* SURFACE_TYPE_WOOD_BENCH */
#define GTASAMF_GAME_SURFACE_TYPES_CARPET (71) /* SURFACE_TYPE_CARPET */
#define GTASAMF_GAME_SURFACE_TYPES_FLOORBOARD (72) /* SURFACE_TYPE_FLOORBOARD */
#define GTASAMF_GAME_SURFACE_TYPES_STAIRSWOOD (73) /* SURFACE_TYPE_STAIRSWOOD */
#define GTASAMF_GAME_SURFACE_TYPES_P_SAND (74) /* SURFACE_TYPE_P_SAND */
#define GTASAMF_GAME_SURFACE_TYPES_P_SAND_DENSE (75) /* SURFACE_TYPE_P_SAND_DENSE */
#define GTASAMF_GAME_SURFACE_TYPES_P_SAND_ARID (76) /* SURFACE_TYPE_P_SAND_ARID */
#define GTASAMF_GAME_SURFACE_TYPES_P_SAND_COMPACT (77) /* SURFACE_TYPE_P_SAND_COMPACT */
#define GTASAMF_GAME_SURFACE_TYPES_P_SAND_ROCKY (78) /* SURFACE_TYPE_P_SAND_ROCKY */
#define GTASAMF_GAME_SURFACE_TYPES_P_SANDBEACH (79) /* SURFACE_TYPE_P_SANDBEACH */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASS_SHORT (80) /* SURFACE_TYPE_P_GRASS_SHORT */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASS_MEADOW (81) /* SURFACE_TYPE_P_GRASS_MEADOW */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASS_DRY (82) /* SURFACE_TYPE_P_GRASS_DRY */
#define GTASAMF_GAME_SURFACE_TYPES_P_WOODLAND (83) /* SURFACE_TYPE_P_WOODLAND */
#define GTASAMF_GAME_SURFACE_TYPES_P_WOODDENSE (84) /* SURFACE_TYPE_P_WOODDENSE */
#define GTASAMF_GAME_SURFACE_TYPES_P_ROADSIDE (85) /* SURFACE_TYPE_P_ROADSIDE */
#define GTASAMF_GAME_SURFACE_TYPES_P_ROADSIDEDES (86) /* SURFACE_TYPE_P_ROADSIDEDES */
#define GTASAMF_GAME_SURFACE_TYPES_P_FLOWERBED (87) /* SURFACE_TYPE_P_FLOWERBED */
#define GTASAMF_GAME_SURFACE_TYPES_P_WASTEGROUND (88) /* SURFACE_TYPE_P_WASTEGROUND */
#define GTASAMF_GAME_SURFACE_TYPES_P_CONCRETE (89) /* SURFACE_TYPE_P_CONCRETE */
#define GTASAMF_GAME_SURFACE_TYPES_P_OFFICEDESK (90) /* SURFACE_TYPE_P_OFFICEDESK */
#define GTASAMF_GAME_SURFACE_TYPES_P_711SHELF1 (91) /* SURFACE_TYPE_P_711SHELF1 */
#define GTASAMF_GAME_SURFACE_TYPES_P_711SHELF2 (92) /* SURFACE_TYPE_P_711SHELF2 */
#define GTASAMF_GAME_SURFACE_TYPES_P_711SHELF3 (93) /* SURFACE_TYPE_P_711SHELF3 */
#define GTASAMF_GAME_SURFACE_TYPES_P_RESTUARANTTABLE (94) /* SURFACE_TYPE_P_RESTUARANTTABLE */
#define GTASAMF_GAME_SURFACE_TYPES_P_BARTABLE (95) /* SURFACE_TYPE_P_BARTABLE */
#define GTASAMF_GAME_SURFACE_TYPES_P_UNDERWATERLUSH (96) /* SURFACE_TYPE_P_UNDERWATERLUSH */
#define GTASAMF_GAME_SURFACE_TYPES_P_UNDERWATERBARREN (97) /* SURFACE_TYPE_P_UNDERWATERBARREN */
#define GTASAMF_GAME_SURFACE_TYPES_P_UNDERWATERCORAL (98) /* SURFACE_TYPE_P_UNDERWATERCORAL */
#define GTASAMF_GAME_SURFACE_TYPES_P_UNDERWATERDEEP (99) /* SURFACE_TYPE_P_UNDERWATERDEEP */
#define GTASAMF_GAME_SURFACE_TYPES_P_RIVERBED (100) /* SURFACE_TYPE_P_RIVERBED */
#define GTASAMF_GAME_SURFACE_TYPES_P_RUBBLE (101) /* SURFACE_TYPE_P_RUBBLE */
#define GTASAMF_GAME_SURFACE_TYPES_P_BEDROOMFLOOR (102) /* SURFACE_TYPE_P_BEDROOMFLOOR */
#define GTASAMF_GAME_SURFACE_TYPES_P_KIRCHENFLOOR (103) /* SURFACE_TYPE_P_KIRCHENFLOOR */
#define GTASAMF_GAME_SURFACE_TYPES_P_LIVINGRMFLOOR (104) /* SURFACE_TYPE_P_LIVINGRMFLOOR */
#define GTASAMF_GAME_SURFACE_TYPES_P_CORRIDORFLOOR (105) /* SURFACE_TYPE_P_CORRIDORFLOOR */
#define GTASAMF_GAME_SURFACE_TYPES_P_711FLOOR (106) /* SURFACE_TYPE_P_711FLOOR */
#define GTASAMF_GAME_SURFACE_TYPES_P_FASTFOODFLOOR (107) /* SURFACE_TYPE_P_FASTFOODFLOOR */
#define GTASAMF_GAME_SURFACE_TYPES_P_SKANKYFLOOR (108) /* SURFACE_TYPE_P_SKANKYFLOOR */
#define GTASAMF_GAME_SURFACE_TYPES_P_MOUNTAIN (109) /* SURFACE_TYPE_P_MOUNTAIN */
#define GTASAMF_GAME_SURFACE_TYPES_P_MARSH (110) /* SURFACE_TYPE_P_MARSH */
#define GTASAMF_GAME_SURFACE_TYPES_P_BUSHY (111) /* SURFACE_TYPE_P_BUSHY */
#define GTASAMF_GAME_SURFACE_TYPES_P_BUSHYMIX (112) /* SURFACE_TYPE_P_BUSHYMIX */
#define GTASAMF_GAME_SURFACE_TYPES_P_BUSHYDRY (113) /* SURFACE_TYPE_P_BUSHYDRY */
#define GTASAMF_GAME_SURFACE_TYPES_P_BUSHYMID (114) /* SURFACE_TYPE_P_BUSHYMID */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSWEEFLOWERS (115) /* SURFACE_TYPE_P_GRASSWEEFLOWERS */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSDRYTALL (116) /* SURFACE_TYPE_P_GRASSDRYTALL */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSLUSHTALL (117) /* SURFACE_TYPE_P_GRASSLUSHTALL */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSGRNMIX (118) /* SURFACE_TYPE_P_GRASSGRNMIX */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSBRNMIX (119) /* SURFACE_TYPE_P_GRASSBRNMIX */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSLOW (120) /* SURFACE_TYPE_P_GRASSLOW */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSROCKY (121) /* SURFACE_TYPE_P_GRASSROCKY */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSSMALLTREES (122) /* SURFACE_TYPE_P_GRASSSMALLTREES */
#define GTASAMF_GAME_SURFACE_TYPES_P_DIRTROCKY (123) /* SURFACE_TYPE_P_DIRTROCKY */
#define GTASAMF_GAME_SURFACE_TYPES_P_DIRTWEEDS (124) /* SURFACE_TYPE_P_DIRTWEEDS */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSWEEDS (125) /* SURFACE_TYPE_P_GRASSWEEDS */
#define GTASAMF_GAME_SURFACE_TYPES_P_RIVEREDGE (126) /* SURFACE_TYPE_P_RIVEREDGE */
#define GTASAMF_GAME_SURFACE_TYPES_P_POOLSIDE (127) /* SURFACE_TYPE_P_POOLSIDE */
#define GTASAMF_GAME_SURFACE_TYPES_P_FORESTSTUMPS (128) /* SURFACE_TYPE_P_FORESTSTUMPS */
#define GTASAMF_GAME_SURFACE_TYPES_P_FORESTSTICKS (129) /* SURFACE_TYPE_P_FORESTSTICKS */
#define GTASAMF_GAME_SURFACE_TYPES_P_FORRESTLEAVES (130) /* SURFACE_TYPE_P_FORRESTLEAVES */
#define GTASAMF_GAME_SURFACE_TYPES_P_DESERTROCKS (131) /* SURFACE_TYPE_P_DESERTROCKS */
#define GTASAMF_GAME_SURFACE_TYPES_P_FORRESTDRY (132) /* SURFACE_TYPE_P_FORRESTDRY */
#define GTASAMF_GAME_SURFACE_TYPES_P_SPARSEFLOWERS (133) /* SURFACE_TYPE_P_SPARSEFLOWERS */
#define GTASAMF_GAME_SURFACE_TYPES_P_BUILDINGSITE (134) /* SURFACE_TYPE_P_BUILDINGSITE */
#define GTASAMF_GAME_SURFACE_TYPES_P_DOCKLANDS (135) /* SURFACE_TYPE_P_DOCKLANDS */
#define GTASAMF_GAME_SURFACE_TYPES_P_INDUSTRIAL (136) /* SURFACE_TYPE_P_INDUSTRIAL */
#define GTASAMF_GAME_SURFACE_TYPES_P_INDUSTJETTY (137) /* SURFACE_TYPE_P_INDUSTJETTY */
#define GTASAMF_GAME_SURFACE_TYPES_P_CONCRETELITTER (138) /* SURFACE_TYPE_P_CONCRETELITTER */
#define GTASAMF_GAME_SURFACE_TYPES_P_ALLEYRUBISH (139) /* SURFACE_TYPE_P_ALLEYRUBISH */
#define GTASAMF_GAME_SURFACE_TYPES_P_JUNKYARDPILES (140) /* SURFACE_TYPE_P_JUNKYARDPILES */
#define GTASAMF_GAME_SURFACE_TYPES_P_JUNKYARDGRND (141) /* SURFACE_TYPE_P_JUNKYARDGRND */
#define GTASAMF_GAME_SURFACE_TYPES_P_DUMP (142) /* SURFACE_TYPE_P_DUMP */
#define GTASAMF_GAME_SURFACE_TYPES_P_CACTUSDENSE (143) /* SURFACE_TYPE_P_CACTUSDENSE */
#define GTASAMF_GAME_SURFACE_TYPES_P_AIRPORTGRND (144) /* SURFACE_TYPE_P_AIRPORTGRND */
#define GTASAMF_GAME_SURFACE_TYPES_P_CORNFIELD (145) /* SURFACE_TYPE_P_CORNFIELD */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSLIGHT (146) /* SURFACE_TYPE_P_GRASSLIGHT */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSLIGHTER (147) /* SURFACE_TYPE_P_GRASSLIGHTER */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSLIGHTER2 (148) /* SURFACE_TYPE_P_GRASSLIGHTER2 */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSMID1 (149) /* SURFACE_TYPE_P_GRASSMID1 */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSMID2 (150) /* SURFACE_TYPE_P_GRASSMID2 */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSDARK (151) /* SURFACE_TYPE_P_GRASSDARK */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSDARK2 (152) /* SURFACE_TYPE_P_GRASSDARK2 */
#define GTASAMF_GAME_SURFACE_TYPES_P_GRASSDIRTMIX (153) /* SURFACE_TYPE_P_GRASSDIRTMIX */
#define GTASAMF_GAME_SURFACE_TYPES_P_RIVERBEDSTONE (154) /* SURFACE_TYPE_P_RIVERBEDSTONE */
#define GTASAMF_GAME_SURFACE_TYPES_P_RIVERBEDSHALLOW (155) /* SURFACE_TYPE_P_RIVERBEDSHALLOW */
#define GTASAMF_GAME_SURFACE_TYPES_P_RIVERBEDWEEDS (156) /* SURFACE_TYPE_P_RIVERBEDWEEDS */
#define GTASAMF_GAME_SURFACE_TYPES_P_SEAWEED (157) /* SURFACE_TYPE_P_SEAWEED */
#define GTASAMF_GAME_SURFACE_TYPES_DOOR (158) /* SURFACE_TYPE_DOOR */
#define GTASAMF_GAME_SURFACE_TYPES_PLASTICBARRIER (159) /* SURFACE_TYPE_PLASTICBARRIER */
#define GTASAMF_GAME_SURFACE_TYPES_PARKGRASS (160) /* SURFACE_TYPE_PARKGRASS */
#define GTASAMF_GAME_SURFACE_TYPES_STAIRSSTONE (161) /* SURFACE_TYPE_STAIRSSTONE */
#define GTASAMF_GAME_SURFACE_TYPES_STAIRSMETAL (162) /* SURFACE_TYPE_STAIRSMETAL */
#define GTASAMF_GAME_SURFACE_TYPES_STAIRSCARPET (163) /* SURFACE_TYPE_STAIRSCARPET */
#define GTASAMF_GAME_SURFACE_TYPES_FLOORMETAL (164) /* SURFACE_TYPE_FLOORMETAL */
#define GTASAMF_GAME_SURFACE_TYPES_FLOORCONCRETE (165) /* SURFACE_TYPE_FLOORCONCRETE */
#define GTASAMF_GAME_SURFACE_TYPES_BIN_BAG (166) /* SURFACE_TYPE_BIN_BAG */
#define GTASAMF_GAME_SURFACE_TYPES_THIN_METAL_SHEET (167) /* SURFACE_TYPE_THIN_METAL_SHEET */
#define GTASAMF_GAME_SURFACE_TYPES_METAL_BARREL (168) /* SURFACE_TYPE_METAL_BARREL */
#define GTASAMF_GAME_SURFACE_TYPES_PLASTIC_CONE (169) /* SURFACE_TYPE_PLASTIC_CONE */
#define GTASAMF_GAME_SURFACE_TYPES_PLASTIC_DUMPSTER (170) /* SURFACE_TYPE_PLASTIC_DUMPSTER */
#define GTASAMF_GAME_SURFACE_TYPES_METAL_DUMPSTER (171) /* SURFACE_TYPE_METAL_DUMPSTER */
#define GTASAMF_GAME_SURFACE_TYPES_WOOD_PICKET_FENCE (172) /* SURFACE_TYPE_WOOD_PICKET_FENCE */
#define GTASAMF_GAME_SURFACE_TYPES_WOOD_SLATTED_FENCE (173) /* SURFACE_TYPE_WOOD_SLATTED_FENCE */
#define GTASAMF_GAME_SURFACE_TYPES_WOOD_RANCH_FENCE (174) /* SURFACE_TYPE_WOOD_RANCH_FENCE */
#define GTASAMF_GAME_SURFACE_TYPES_UNBREAKABLE_GLASS (175) /* SURFACE_TYPE_UNBREAKABLE_GLASS */
#define GTASAMF_GAME_SURFACE_TYPES_HAY_BALE (176) /* SURFACE_TYPE_HAY_BALE */
#define GTASAMF_GAME_SURFACE_TYPES_GORE (177) /* SURFACE_TYPE_GORE */
#define GTASAMF_GAME_SURFACE_TYPES_RAILTRACK (178) /* SURFACE_TYPE_RAILTRACK */
#define GTASAMF_GAME_SURFACE_TYPES_NUM_SURFACE_TYPES (179) /* NUM_SURFACE_TYPES */
#define GTASAMF_GAME_SET_SURFACE_TYPES_COUNT 180
static const gtasamf_game_entry gtasamf_game_set_surface_types[180] = {
    {"default_", 0},
    {"tarmac", 1},
    {"tarmac_fucked", 2},
    {"tarmac_reallyfucked", 3},
    {"pavement", 4},
    {"pavement_fucked", 5},
    {"gravel", 6},
    {"fucked_concrete", 7},
    {"painted_ground", 8},
    {"grass_short_lush", 9},
    {"grass_medium_lush", 10},
    {"grass_long_lush", 11},
    {"grass_short_dry", 12},
    {"grass_medium_dry", 13},
    {"grass_long_dry", 14},
    {"golfgrass_rough", 15},
    {"golfgrass_smooth", 16},
    {"steep_slidygrass", 17},
    {"steep_cliff", 18},
    {"flowerbed", 19},
    {"meadow", 20},
    {"wasteground", 21},
    {"woodlandground", 22},
    {"vegetation", 23},
    {"mud_wet", 24},
    {"mud_dry", 25},
    {"dirt", 26},
    {"dirttrack", 27},
    {"sand_deep", 28},
    {"sand_medium", 29},
    {"sand_compact", 30},
    {"sand_arid", 31},
    {"sand_more", 32},
    {"sand_beach", 33},
    {"concrete_beach", 34},
    {"rock_dry", 35},
    {"rock_wet", 36},
    {"rock_cliff", 37},
    {"water_riverbed", 38},
    {"water_shallow", 39},
    {"cornfield", 40},
    {"hedge", 41},
    {"wood_crates", 42},
    {"wood_solid", 43},
    {"wood_thin", 44},
    {"glass", 45},
    {"glass_windows_large", 46},
    {"glass_windows_small", 47},
    {"empty1", 48},
    {"empty2", 49},
    {"garage_door", 50},
    {"thick_metal_plate", 51},
    {"scaffold_pole", 52},
    {"lamp_post", 53},
    {"metal_gate", 54},
    {"metal_chain_fence", 55},
    {"girder", 56},
    {"fire_hydrant", 57},
    {"container", 58},
    {"news_vendor", 59},
    {"wheelbase", 60},
    {"cardboardbox", 61},
    {"ped", 62},
    {"car", 63},
    {"car_panel", 64},
    {"car_movingcomponent", 65},
    {"transparent_cloth", 66},
    {"rubber", 67},
    {"plastic", 68},
    {"transparent_stone", 69},
    {"wood_bench", 70},
    {"carpet", 71},
    {"floorboard", 72},
    {"stairswood", 73},
    {"p_sand", 74},
    {"p_sand_dense", 75},
    {"p_sand_arid", 76},
    {"p_sand_compact", 77},
    {"p_sand_rocky", 78},
    {"p_sandbeach", 79},
    {"p_grass_short", 80},
    {"p_grass_meadow", 81},
    {"p_grass_dry", 82},
    {"p_woodland", 83},
    {"p_wooddense", 84},
    {"p_roadside", 85},
    {"p_roadsidedes", 86},
    {"p_flowerbed", 87},
    {"p_wasteground", 88},
    {"p_concrete", 89},
    {"p_officedesk", 90},
    {"p_711shelf1", 91},
    {"p_711shelf2", 92},
    {"p_711shelf3", 93},
    {"p_restuaranttable", 94},
    {"p_bartable", 95},
    {"p_underwaterlush", 96},
    {"p_underwaterbarren", 97},
    {"p_underwatercoral", 98},
    {"p_underwaterdeep", 99},
    {"p_riverbed", 100},
    {"p_rubble", 101},
    {"p_bedroomfloor", 102},
    {"p_kirchenfloor", 103},
    {"p_livingrmfloor", 104},
    {"p_corridorfloor", 105},
    {"p_711floor", 106},
    {"p_fastfoodfloor", 107},
    {"p_skankyfloor", 108},
    {"p_mountain", 109},
    {"p_marsh", 110},
    {"p_bushy", 111},
    {"p_bushymix", 112},
    {"p_bushydry", 113},
    {"p_bushymid", 114},
    {"p_grassweeflowers", 115},
    {"p_grassdrytall", 116},
    {"p_grasslushtall", 117},
    {"p_grassgrnmix", 118},
    {"p_grassbrnmix", 119},
    {"p_grasslow", 120},
    {"p_grassrocky", 121},
    {"p_grasssmalltrees", 122},
    {"p_dirtrocky", 123},
    {"p_dirtweeds", 124},
    {"p_grassweeds", 125},
    {"p_riveredge", 126},
    {"p_poolside", 127},
    {"p_foreststumps", 128},
    {"p_foreststicks", 129},
    {"p_forrestleaves", 130},
    {"p_desertrocks", 131},
    {"p_forrestdry", 132},
    {"p_sparseflowers", 133},
    {"p_buildingsite", 134},
    {"p_docklands", 135},
    {"p_industrial", 136},
    {"p_industjetty", 137},
    {"p_concretelitter", 138},
    {"p_alleyrubish", 139},
    {"p_junkyardpiles", 140},
    {"p_junkyardgrnd", 141},
    {"p_dump", 142},
    {"p_cactusdense", 143},
    {"p_airportgrnd", 144},
    {"p_cornfield", 145},
    {"p_grasslight", 146},
    {"p_grasslighter", 147},
    {"p_grasslighter2", 148},
    {"p_grassmid1", 149},
    {"p_grassmid2", 150},
    {"p_grassdark", 151},
    {"p_grassdark2", 152},
    {"p_grassdirtmix", 153},
    {"p_riverbedstone", 154},
    {"p_riverbedshallow", 155},
    {"p_riverbedweeds", 156},
    {"p_seaweed", 157},
    {"door", 158},
    {"plasticbarrier", 159},
    {"parkgrass", 160},
    {"stairsstone", 161},
    {"stairsmetal", 162},
    {"stairscarpet", 163},
    {"floormetal", 164},
    {"floorconcrete", 165},
    {"bin_bag", 166},
    {"thin_metal_sheet", 167},
    {"metal_barrel", 168},
    {"plastic_cone", 169},
    {"plastic_dumpster", 170},
    {"metal_dumpster", 171},
    {"wood_picket_fence", 172},
    {"wood_slatted_fence", 173},
    {"wood_ranch_fence", 174},
    {"unbreakable_glass", 175},
    {"hay_bale", 176},
    {"gore", 177},
    {"railtrack", 178},
    {"num_surface_types", 179},
};

/* camera_modes: camera modes */
#define GTASAMF_GAME_CAMERA_MODES_NONE (0) /* MODE_NONE */
#define GTASAMF_GAME_CAMERA_MODES_TOPDOWN (1) /* MODE_TOPDOWN */
#define GTASAMF_GAME_CAMERA_MODES_GTACLASSIC (2) /* MODE_GTACLASSIC */
#define GTASAMF_GAME_CAMERA_MODES_BEHINDCAR (3) /* MODE_BEHINDCAR */
#define GTASAMF_GAME_CAMERA_MODES_FOLLOWPED (4) /* MODE_FOLLOWPED */
#define GTASAMF_GAME_CAMERA_MODES_AIMING (5) /* MODE_AIMING */
#define GTASAMF_GAME_CAMERA_MODES_DEBUG (6) /* MODE_DEBUG */
#define GTASAMF_GAME_CAMERA_MODES_SNIPER (7) /* MODE_SNIPER */
#define GTASAMF_GAME_CAMERA_MODES_ROCKETLAUNCHER (8) /* MODE_ROCKETLAUNCHER */
#define GTASAMF_GAME_CAMERA_MODES_MODELVIEW (9) /* MODE_MODELVIEW */
#define GTASAMF_GAME_CAMERA_MODES_BILL (10) /* MODE_BILL */
#define GTASAMF_GAME_CAMERA_MODES_SYPHON (11) /* MODE_SYPHON */
#define GTASAMF_GAME_CAMERA_MODES_CIRCLE (12) /* MODE_CIRCLE */
#define GTASAMF_GAME_CAMERA_MODES_CHEESYZOOM (13) /* MODE_CHEESYZOOM */
#define GTASAMF_GAME_CAMERA_MODES_WHEELCAM (14) /* MODE_WHEELCAM */
#define GTASAMF_GAME_CAMERA_MODES_FIXED (15) /* MODE_FIXED */
#define GTASAMF_GAME_CAMERA_MODES__1STPERSON (16) /* MODE_1STPERSON */
#define GTASAMF_GAME_CAMERA_MODES_FLYBY (17) /* MODE_FLYBY */
#define GTASAMF_GAME_CAMERA_MODES_CAM_ON_A_STRING (18) /* MODE_CAM_ON_A_STRING */
#define GTASAMF_GAME_CAMERA_MODES_REACTION (19) /* MODE_REACTION */
#define GTASAMF_GAME_CAMERA_MODES_FOLLOW_PED_WITH_BIND (20) /* MODE_FOLLOW_PED_WITH_BIND */
#define GTASAMF_GAME_CAMERA_MODES_CHRIS (21) /* MODE_CHRIS */
#define GTASAMF_GAME_CAMERA_MODES_BEHINDBOAT (22) /* MODE_BEHINDBOAT */
#define GTASAMF_GAME_CAMERA_MODES_PLAYER_FALLEN_WATER (23) /* MODE_PLAYER_FALLEN_WATER */
#define GTASAMF_GAME_CAMERA_MODES_CAM_ON_TRAIN_ROOF (24) /* MODE_CAM_ON_TRAIN_ROOF */
#define GTASAMF_GAME_CAMERA_MODES_CAM_RUNNING_SIDE_TRAIN (25) /* MODE_CAM_RUNNING_SIDE_TRAIN */
#define GTASAMF_GAME_CAMERA_MODES_BLOOD_ON_THE_TRACKS (26) /* MODE_BLOOD_ON_THE_TRACKS */
#define GTASAMF_GAME_CAMERA_MODES_IM_THE_PASSENGER_WOOWOO (27) /* MODE_IM_THE_PASSENGER_WOOWOO */
#define GTASAMF_GAME_CAMERA_MODES_SYPHON_CRIM_IN_FRONT (28) /* MODE_SYPHON_CRIM_IN_FRONT */
#define GTASAMF_GAME_CAMERA_MODES_PED_DEAD_BABY (29) /* MODE_PED_DEAD_BABY */
#define GTASAMF_GAME_CAMERA_MODES_PILLOWS_PAPS (30) /* MODE_PILLOWS_PAPS */
#define GTASAMF_GAME_CAMERA_MODES_LOOK_AT_CARS (31) /* MODE_LOOK_AT_CARS */
#define GTASAMF_GAME_CAMERA_MODES_ARRESTCAM_ONE (32) /* MODE_ARRESTCAM_ONE */
#define GTASAMF_GAME_CAMERA_MODES_ARRESTCAM_TWO (33) /* MODE_ARRESTCAM_TWO */
#define GTASAMF_GAME_CAMERA_MODES_M16_1STPERSON (34) /* MODE_M16_1STPERSON */
#define GTASAMF_GAME_CAMERA_MODES_SPECIAL_FIXED_FOR_SYPHON (35) /* MODE_SPECIAL_FIXED_FOR_SYPHON */
#define GTASAMF_GAME_CAMERA_MODES_FIGHT_CAM (36) /* MODE_FIGHT_CAM */
#define GTASAMF_GAME_CAMERA_MODES_TOP_DOWN_PED (37) /* MODE_TOP_DOWN_PED */
#define GTASAMF_GAME_CAMERA_MODES_LIGHTHOUSE (38) /* MODE_LIGHTHOUSE */
#define GTASAMF_GAME_CAMERA_MODES_SNIPER_RUNABOUT (39) /* MODE_SNIPER_RUNABOUT */
#define GTASAMF_GAME_CAMERA_MODES_ROCKETLAUNCHER_RUNABOUT (40) /* MODE_ROCKETLAUNCHER_RUNABOUT */
#define GTASAMF_GAME_CAMERA_MODES__1STPERSON_RUNABOUT (41) /* MODE_1STPERSON_RUNABOUT */
#define GTASAMF_GAME_CAMERA_MODES_M16_1STPERSON_RUNABOUT (42) /* MODE_M16_1STPERSON_RUNABOUT */
#define GTASAMF_GAME_CAMERA_MODES_FIGHT_CAM_RUNABOUT (43) /* MODE_FIGHT_CAM_RUNABOUT */
#define GTASAMF_GAME_CAMERA_MODES_EDITOR (44) /* MODE_EDITOR */
#define GTASAMF_GAME_CAMERA_MODES_HELICANNON_1STPERSON (45) /* MODE_HELICANNON_1STPERSON */
#define GTASAMF_GAME_CAMERA_MODES_CAMERA (46) /* MODE_CAMERA */
#define GTASAMF_GAME_CAMERA_MODES_ATTACHCAM (47) /* MODE_ATTACHCAM */
#define GTASAMF_GAME_CAMERA_MODES_TWOPLAYER (48) /* MODE_TWOPLAYER */
#define GTASAMF_GAME_CAMERA_MODES_TWOPLAYER_IN_CAR_AND_SHOOTING (49) /* MODE_TWOPLAYER_IN_CAR_AND_SHOOTING */
#define GTASAMF_GAME_CAMERA_MODES_TWOPLAYER_SEPARATE_CARS (50) /* MODE_TWOPLAYER_SEPARATE_CARS */
#define GTASAMF_GAME_CAMERA_MODES_ROCKETLAUNCHER_HS (51) /* MODE_ROCKETLAUNCHER_HS */
#define GTASAMF_GAME_CAMERA_MODES_ROCKETLAUNCHER_RUNABOUT_HS (52) /* MODE_ROCKETLAUNCHER_RUNABOUT_HS */
#define GTASAMF_GAME_CAMERA_MODES_AIMWEAPON (53) /* MODE_AIMWEAPON */
#define GTASAMF_GAME_CAMERA_MODES_TWOPLAYER_SEPARATE_CARS_TOPDOWN (54) /* MODE_TWOPLAYER_SEPARATE_CARS_TOPDOWN */
#define GTASAMF_GAME_CAMERA_MODES_AIMWEAPON_FROMCAR (55) /* MODE_AIMWEAPON_FROMCAR */
#define GTASAMF_GAME_CAMERA_MODES_DW_HELI_CHASE (56) /* MODE_DW_HELI_CHASE */
#define GTASAMF_GAME_CAMERA_MODES_DW_CAM_MAN (57) /* MODE_DW_CAM_MAN */
#define GTASAMF_GAME_CAMERA_MODES_DW_BIRDY (58) /* MODE_DW_BIRDY */
#define GTASAMF_GAME_CAMERA_MODES_DW_PLANE_SPOTTER (59) /* MODE_DW_PLANE_SPOTTER */
#define GTASAMF_GAME_CAMERA_MODES_DW_DOG_FIGHT (60) /* MODE_DW_DOG_FIGHT */
#define GTASAMF_GAME_CAMERA_MODES_DW_FISH (61) /* MODE_DW_FISH */
#define GTASAMF_GAME_CAMERA_MODES_DW_PLANECAM1 (62) /* MODE_DW_PLANECAM1 */
#define GTASAMF_GAME_CAMERA_MODES_DW_PLANECAM2 (63) /* MODE_DW_PLANECAM2 */
#define GTASAMF_GAME_CAMERA_MODES_DW_PLANECAM3 (64) /* MODE_DW_PLANECAM3 */
#define GTASAMF_GAME_CAMERA_MODES_AIMWEAPON_ATTACHED (65) /* MODE_AIMWEAPON_ATTACHED */
#define GTASAMF_GAME_SET_CAMERA_MODES_COUNT 66
static const gtasamf_game_entry gtasamf_game_set_camera_modes[66] = {
    {"none", 0},
    {"topdown", 1},
    {"gtaclassic", 2},
    {"behindcar", 3},
    {"followped", 4},
    {"aiming", 5},
    {"debug", 6},
    {"sniper", 7},
    {"rocketlauncher", 8},
    {"modelview", 9},
    {"bill", 10},
    {"syphon", 11},
    {"circle", 12},
    {"cheesyzoom", 13},
    {"wheelcam", 14},
    {"fixed", 15},
    {"_1stperson", 16},
    {"flyby", 17},
    {"cam_on_a_string", 18},
    {"reaction", 19},
    {"follow_ped_with_bind", 20},
    {"chris", 21},
    {"behindboat", 22},
    {"player_fallen_water", 23},
    {"cam_on_train_roof", 24},
    {"cam_running_side_train", 25},
    {"blood_on_the_tracks", 26},
    {"im_the_passenger_woowoo", 27},
    {"syphon_crim_in_front", 28},
    {"ped_dead_baby", 29},
    {"pillows_paps", 30},
    {"look_at_cars", 31},
    {"arrestcam_one", 32},
    {"arrestcam_two", 33},
    {"m16_1stperson", 34},
    {"special_fixed_for_syphon", 35},
    {"fight_cam", 36},
    {"top_down_ped", 37},
    {"lighthouse", 38},
    {"sniper_runabout", 39},
    {"rocketlauncher_runabout", 40},
    {"_1stperson_runabout", 41},
    {"m16_1stperson_runabout", 42},
    {"fight_cam_runabout", 43},
    {"editor", 44},
    {"helicannon_1stperson", 45},
    {"camera", 46},
    {"attachcam", 47},
    {"twoplayer", 48},
    {"twoplayer_in_car_and_shooting", 49},
    {"twoplayer_separate_cars", 50},
    {"rocketlauncher_hs", 51},
    {"rocketlauncher_runabout_hs", 52},
    {"aimweapon", 53},
    {"twoplayer_separate_cars_topdown", 54},
    {"aimweapon_fromcar", 55},
    {"dw_heli_chase", 56},
    {"dw_cam_man", 57},
    {"dw_birdy", 58},
    {"dw_plane_spotter", 59},
    {"dw_dog_fight", 60},
    {"dw_fish", 61},
    {"dw_planecam1", 62},
    {"dw_planecam2", 63},
    {"dw_planecam3", 64},
    {"aimweapon_attached", 65},
};

/* marker_types: 3D marker shapes */
#define GTASAMF_GAME_MARKER_TYPES_ARROW (0) /* MARKER3D_ARROW */
#define GTASAMF_GAME_MARKER_TYPES_CYLINDER2 (1) /* MARKER3D_CYLINDER2 */
#define GTASAMF_GAME_MARKER_TYPES_TUBE (2) /* MARKER3D_TUBE */
#define GTASAMF_GAME_MARKER_TYPES_ARROW2 (3) /* MARKER3D_ARROW2 */
#define GTASAMF_GAME_MARKER_TYPES_TORUS (4) /* MARKER3D_TORUS */
#define GTASAMF_GAME_MARKER_TYPES_CONE (5) /* MARKER3D_CONE */
#define GTASAMF_GAME_MARKER_TYPES_CONE_NO_COLLISION (6) /* MARKER3D_CONE_NO_COLLISION */
#define GTASAMF_GAME_MARKER_TYPES_NUM (7) /* MARKER3D_NUM */
#define GTASAMF_GAME_SET_MARKER_TYPES_COUNT 8
static const gtasamf_game_entry gtasamf_game_set_marker_types[8] = {
    {"arrow", 0},
    {"cylinder2", 1},
    {"tube", 2},
    {"arrow2", 3},
    {"torus", 4},
    {"cone", 5},
    {"cone_no_collision", 6},
    {"num", 7},
};

/* checkpoint_types: checkpoint shapes */
#define GTASAMF_GAME_CHECKPOINT_TYPES_TUBE (0) /* CHECKPOINT_TUBE */
#define GTASAMF_GAME_CHECKPOINT_TYPES_ENDTUBE (1) /* CHECKPOINT_ENDTUBE */
#define GTASAMF_GAME_CHECKPOINT_TYPES_EMPTYTUBE (2) /* CHECKPOINT_EMPTYTUBE */
#define GTASAMF_GAME_CHECKPOINT_TYPES_TORUS (3) /* CHECKPOINT_TORUS */
#define GTASAMF_GAME_CHECKPOINT_TYPES_TORUS_NOFADE (4) /* CHECKPOINT_TORUS_NOFADE */
#define GTASAMF_GAME_CHECKPOINT_TYPES_TORUSROT (5) /* CHECKPOINT_TORUSROT */
#define GTASAMF_GAME_CHECKPOINT_TYPES_TORUSTHROUGH (6) /* CHECKPOINT_TORUSTHROUGH */
#define GTASAMF_GAME_CHECKPOINT_TYPES_TORUS_UPDOWN (7) /* CHECKPOINT_TORUS_UPDOWN */
#define GTASAMF_GAME_CHECKPOINT_TYPES_TORUS_DOWN (8) /* CHECKPOINT_TORUS_DOWN */
#define GTASAMF_GAME_CHECKPOINT_TYPES_NUM (9) /* CHECKPOINT_NUM */
#define GTASAMF_GAME_SET_CHECKPOINT_TYPES_COUNT 10
static const gtasamf_game_entry gtasamf_game_set_checkpoint_types[10] = {
    {"tube", 0},
    {"endtube", 1},
    {"emptytube", 2},
    {"torus", 3},
    {"torus_nofade", 4},
    {"torusrot", 5},
    {"torusthrough", 6},
    {"torus_updown", 7},
    {"torus_down", 8},
    {"num", 9},
};

/* corona_types: corona shapes */
#define GTASAMF_GAME_CORONA_TYPES_SHINYSTAR (0) /* CORONATYPE_SHINYSTAR */
#define GTASAMF_GAME_CORONA_TYPES_HEADLIGHT (1) /* CORONATYPE_HEADLIGHT */
#define GTASAMF_GAME_CORONA_TYPES_MOON (2) /* CORONATYPE_MOON */
#define GTASAMF_GAME_CORONA_TYPES_REFLECTION (3) /* CORONATYPE_REFLECTION */
#define GTASAMF_GAME_CORONA_TYPES_HEADLIGHTLINE (4) /* CORONATYPE_HEADLIGHTLINE */
#define GTASAMF_GAME_CORONA_TYPES_HEX (5) /* CORONATYPE_HEX */
#define GTASAMF_GAME_CORONA_TYPES_CIRCLE (6) /* CORONATYPE_CIRCLE */
#define GTASAMF_GAME_CORONA_TYPES_RING (7) /* CORONATYPE_RING */
#define GTASAMF_GAME_CORONA_TYPES_STREAK (8) /* CORONATYPE_STREAK */
#define GTASAMF_GAME_CORONA_TYPES_TORUS (9) /* CORONATYPE_TORUS */
#define GTASAMF_GAME_CORONA_TYPES_NONE (10) /* CORONATYPE_NONE */
#define GTASAMF_GAME_SET_CORONA_TYPES_COUNT 11
static const gtasamf_game_entry gtasamf_game_set_corona_types[11] = {
    {"shinystar", 0},
    {"headlight", 1},
    {"moon", 2},
    {"reflection", 3},
    {"headlightline", 4},
    {"hex", 5},
    {"circle", 6},
    {"ring", 7},
    {"streak", 8},
    {"torus", 9},
    {"none", 10},
};

/* font_styles: text font styles */
#define GTASAMF_GAME_FONT_STYLES_BANK (0) /* FO_FONT_STYLE_BANK */
#define GTASAMF_GAME_FONT_STYLES_STANDARD (1) /* FO_FONT_STYLE_STANDARD */
#define GTASAMF_GAME_FONT_STYLES_SPACEAGE (2) /* FO_FONT_STYLE_SPACEAGE */
#define GTASAMF_GAME_FONT_STYLES_HEADING (3) /* FO_FONT_STYLE_HEADING */
#define GTASAMF_GAME_FONT_STYLES_JAPAN_BANK (4) /* FO_FONT_STYLE_JAPAN_BANK */
#define GTASAMF_GAME_FONT_STYLES_HEADING_JAPAN (5) /* FO_FONT_STYLE_HEADING_JAPAN */
#define GTASAMF_GAME_FONT_STYLES_STANDARD_JAPAN (6) /* FO_FONT_STYLE_STANDARD_JAPAN */
#define GTASAMF_GAME_FONT_STYLES_JAPAN (2) /* FO_FONT_STYLE_JAPAN, an alias */
#define GTASAMF_GAME_SET_FONT_STYLES_COUNT 8
static const gtasamf_game_entry gtasamf_game_set_font_styles[8] = {
    {"bank", 0},
    {"standard", 1},
    {"spaceage", 2},
    {"heading", 3},
    {"japan_bank", 4},
    {"heading_japan", 5},
    {"standard_japan", 6},
    {"japan", 2},
};

/* font_alignments: text alignments */
#define GTASAMF_GAME_FONT_ALIGNMENTS_CENTRE (0) /* FO_CENTRE */
#define GTASAMF_GAME_FONT_ALIGNMENTS_LEFT (1) /* FO_LEFT */
#define GTASAMF_GAME_FONT_ALIGNMENTS_RIGHT (2) /* FO_RIGHT */
#define GTASAMF_GAME_SET_FONT_ALIGNMENTS_COUNT 3
static const gtasamf_game_entry gtasamf_game_set_font_alignments[3] = {
    {"centre", 0},
    {"left", 1},
    {"right", 2},
};

/* entity_types: kinds of entity */
#define GTASAMF_GAME_ENTITY_TYPES_NOTHING (0) /* ENTITY_TYPE_NOTHING */
#define GTASAMF_GAME_ENTITY_TYPES_BUILDING (1) /* ENTITY_TYPE_BUILDING */
#define GTASAMF_GAME_ENTITY_TYPES_VEHICLE (2) /* ENTITY_TYPE_VEHICLE */
#define GTASAMF_GAME_ENTITY_TYPES_PED (3) /* ENTITY_TYPE_PED */
#define GTASAMF_GAME_ENTITY_TYPES_OBJECT (4) /* ENTITY_TYPE_OBJECT */
#define GTASAMF_GAME_ENTITY_TYPES_DUMMY (5) /* ENTITY_TYPE_DUMMY */
#define GTASAMF_GAME_ENTITY_TYPES_NOTINPOOLS (6) /* ENTITY_TYPE_NOTINPOOLS */
#define GTASAMF_GAME_SET_ENTITY_TYPES_COUNT 7
static const gtasamf_game_entry gtasamf_game_set_entity_types[7] = {
    {"nothing", 0},
    {"building", 1},
    {"vehicle", 2},
    {"ped", 3},
    {"object", 4},
    {"dummy", 5},
    {"notinpools", 6},
};

/* entity_statuses: an entity's status (player, physics, abandoned...) */
#define GTASAMF_GAME_ENTITY_STATUSES_PLAYER (0) /* STATUS_PLAYER */
#define GTASAMF_GAME_ENTITY_STATUSES_PLAYER_PLAYBACKFROMBUFFER (1) /* STATUS_PLAYER_PLAYBACKFROMBUFFER */
#define GTASAMF_GAME_ENTITY_STATUSES_SIMPLE (2) /* STATUS_SIMPLE */
#define GTASAMF_GAME_ENTITY_STATUSES_PHYSICS (3) /* STATUS_PHYSICS */
#define GTASAMF_GAME_ENTITY_STATUSES_ABANDONED (4) /* STATUS_ABANDONED */
#define GTASAMF_GAME_ENTITY_STATUSES_WRECKED (5) /* STATUS_WRECKED */
#define GTASAMF_GAME_ENTITY_STATUSES_TRAIN_MOVING (6) /* STATUS_TRAIN_MOVING */
#define GTASAMF_GAME_ENTITY_STATUSES_TRAIN_NOT_MOVING (7) /* STATUS_TRAIN_NOT_MOVING */
#define GTASAMF_GAME_ENTITY_STATUSES_PLAYER_REMOTE (8) /* STATUS_PLAYER_REMOTE */
#define GTASAMF_GAME_ENTITY_STATUSES_PLAYER_DISABLED (9) /* STATUS_PLAYER_DISABLED */
#define GTASAMF_GAME_ENTITY_STATUSES_TRAILER (10) /* STATUS_TRAILER */
#define GTASAMF_GAME_ENTITY_STATUSES_SIMPLE_TRAILER (11) /* STATUS_SIMPLE_TRAILER */
#define GTASAMF_GAME_ENTITY_STATUSES_GHOST (12) /* STATUS_GHOST */
#define GTASAMF_GAME_SET_ENTITY_STATUSES_COUNT 13
static const gtasamf_game_entry gtasamf_game_set_entity_statuses[13] = {
    {"player", 0},
    {"player_playbackfrombuffer", 1},
    {"simple", 2},
    {"physics", 3},
    {"abandoned", 4},
    {"wrecked", 5},
    {"train_moving", 6},
    {"train_not_moving", 7},
    {"player_remote", 8},
    {"player_disabled", 9},
    {"trailer", 10},
    {"simple_trailer", 11},
    {"ghost", 12},
};

/* model_info_types: kinds of model */
#define GTASAMF_GAME_MODEL_INFO_TYPES_NONE (0) /* MI_TYPE_NONE */
#define GTASAMF_GAME_MODEL_INFO_TYPES_ATOMIC (1) /* MI_TYPE_ATOMIC */
#define GTASAMF_GAME_MODEL_INFO_TYPES_MLO (2) /* MI_TYPE_MLO */
#define GTASAMF_GAME_MODEL_INFO_TYPES_TIME (3) /* MI_TYPE_TIME */
#define GTASAMF_GAME_MODEL_INFO_TYPES_WEAPON (4) /* MI_TYPE_WEAPON */
#define GTASAMF_GAME_MODEL_INFO_TYPES_CLUMP (5) /* MI_TYPE_CLUMP */
#define GTASAMF_GAME_MODEL_INFO_TYPES_VEHICLE (6) /* MI_TYPE_VEHICLE */
#define GTASAMF_GAME_MODEL_INFO_TYPES_PED (7) /* MI_TYPE_PED */
#define GTASAMF_GAME_MODEL_INFO_TYPES_LOD (8) /* MI_TYPE_LOD */
#define GTASAMF_GAME_MODEL_INFO_TYPES_XTRACOMPS (9) /* MI_TYPE_XTRACOMPS */
#define GTASAMF_GAME_SET_MODEL_INFO_TYPES_COUNT 10
static const gtasamf_game_entry gtasamf_game_set_model_info_types[10] = {
    {"none", 0},
    {"atomic", 1},
    {"mlo", 2},
    {"time", 3},
    {"weapon", 4},
    {"clump", 5},
    {"vehicle", 6},
    {"ped", 7},
    {"lod", 8},
    {"xtracomps", 9},
};

/* animations: animation IDs */
#define GTASAMF_GAME_ANIMATIONS_STD_WALK (0) /* ANIM_STD_WALK */
#define GTASAMF_GAME_ANIMATIONS_STD_RUN (1) /* ANIM_STD_RUN */
#define GTASAMF_GAME_ANIMATIONS_STD_RUNFAST (2) /* ANIM_STD_RUNFAST */
#define GTASAMF_GAME_ANIMATIONS_STD_IDLE (3) /* ANIM_STD_IDLE */
#define GTASAMF_GAME_ANIMATIONS_STD_ROADCROSS (4) /* ANIM_STD_ROADCROSS */
#define GTASAMF_GAME_ANIMATIONS_STD_STARTWALK (5) /* ANIM_STD_STARTWALK */
#define GTASAMF_GAME_ANIMATIONS_STD_RUNSTOP1 (6) /* ANIM_STD_RUNSTOP1 */
#define GTASAMF_GAME_ANIMATIONS_STD_RUNSTOP2 (7) /* ANIM_STD_RUNSTOP2 */
#define GTASAMF_GAME_ANIMATIONS_STD_IDLE_CAM (8) /* ANIM_STD_IDLE_CAM */
#define GTASAMF_GAME_ANIMATIONS_STD_IDLE_HBHB (9) /* ANIM_STD_IDLE_HBHB */
#define GTASAMF_GAME_ANIMATIONS_STD_IDLE_TIRED (10) /* ANIM_STD_IDLE_TIRED */
#define GTASAMF_GAME_ANIMATIONS_STD_IDLE_BIGGUN (11) /* ANIM_STD_IDLE_BIGGUN */
#define GTASAMF_GAME_ANIMATIONS_STD_CHAT (12) /* ANIM_STD_CHAT */
#define GTASAMF_GAME_ANIMATIONS_STD_HAILTAXI (13) /* ANIM_STD_HAILTAXI */
#define GTASAMF_GAME_ANIMATIONS_STD_IDLE_SWIM (14) /* ANIM_STD_IDLE_SWIM */
#define GTASAMF_GAME_ANIMATIONS_STD_KO_FRONT (15) /* ANIM_STD_KO_FRONT */
#define GTASAMF_GAME_ANIMATIONS_STD_KO_LEFT (16) /* ANIM_STD_KO_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_KO_BACK (17) /* ANIM_STD_KO_BACK */
#define GTASAMF_GAME_ANIMATIONS_STD_KO_RIGHT (18) /* ANIM_STD_KO_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_KO_SHOT_FACE (19) /* ANIM_STD_KO_SHOT_FACE */
#define GTASAMF_GAME_ANIMATIONS_STD_KO_SHOT_STOMACH (20) /* ANIM_STD_KO_SHOT_STOMACH */
#define GTASAMF_GAME_ANIMATIONS_STD_CHOKING_GAS (21) /* ANIM_STD_CHOKING_GAS */
#define GTASAMF_GAME_ANIMATIONS_STD_SPINFORWARD_LEFT (22) /* ANIM_STD_SPINFORWARD_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_SPINFORWARD_RIGHT (23) /* ANIM_STD_SPINFORWARD_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIGHIMPACT_FRONT (24) /* ANIM_STD_HIGHIMPACT_FRONT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIGHIMPACT_LEFT (25) /* ANIM_STD_HIGHIMPACT_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIGHIMPACT_BACK (26) /* ANIM_STD_HIGHIMPACT_BACK */
#define GTASAMF_GAME_ANIMATIONS_STD_HIGHIMPACT_RIGHT (27) /* ANIM_STD_HIGHIMPACT_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_HITBYGUN_FRONT (28) /* ANIM_STD_HITBYGUN_FRONT */
#define GTASAMF_GAME_ANIMATIONS_STD_HITBYGUN_LEFT (29) /* ANIM_STD_HITBYGUN_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_HITBYGUN_BACK (30) /* ANIM_STD_HITBYGUN_BACK */
#define GTASAMF_GAME_ANIMATIONS_STD_HITBYGUN_RIGHT (31) /* ANIM_STD_HITBYGUN_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_FRONT (32) /* ANIM_STD_HIT_FRONT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_LEFT (33) /* ANIM_STD_HIT_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_BACK (34) /* ANIM_STD_HIT_BACK */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_RIGHT (35) /* ANIM_STD_HIT_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_FLOOR (36) /* ANIM_STD_HIT_FLOOR */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_WALK (37) /* ANIM_STD_HIT_WALK */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_WALL (38) /* ANIM_STD_HIT_WALL */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_FLOOR_FRONT (39) /* ANIM_STD_HIT_FLOOR_FRONT */
#define GTASAMF_GAME_ANIMATIONS_STD_HIT_BEHIND (40) /* ANIM_STD_HIT_BEHIND */
#define GTASAMF_GAME_ANIMATIONS_STD_MELEE_FWD (41) /* ANIM_STD_MELEE_FWD */
#define GTASAMF_GAME_ANIMATIONS_STD_MELEE_LEFT (42) /* ANIM_STD_MELEE_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_MELEE_BACK (43) /* ANIM_STD_MELEE_BACK */
#define GTASAMF_GAME_ANIMATIONS_STD_MELEE_RIGHT (44) /* ANIM_STD_MELEE_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_FIGHT_SHUFFLE_F (45) /* ANIM_STD_FIGHT_SHUFFLE_F */
#define GTASAMF_GAME_ANIMATIONS_STD_FIGHT_SHUFFLE_B (46) /* ANIM_STD_FIGHT_SHUFFLE_B */
#define GTASAMF_GAME_ANIMATIONS_STD_FIGHT_2IDLE (47) /* ANIM_STD_FIGHT_2IDLE */
#define GTASAMF_GAME_ANIMATIONS_STD_DETONATE (48) /* ANIM_STD_DETONATE */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_STANCE (49) /* ANIM_STD_WEAPON_STANCE */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_FWD (50) /* ANIM_STD_WEAPON_FWD */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_LEFT (51) /* ANIM_STD_WEAPON_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_BACK (52) /* ANIM_STD_WEAPON_BACK */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_RIGHT (53) /* ANIM_STD_WEAPON_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_2IDLE (54) /* ANIM_STD_WEAPON_2IDLE */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_CROUCH (55) /* ANIM_STD_WEAPON_CROUCH */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_CROUCH_FWD (56) /* ANIM_STD_WEAPON_CROUCH_FWD */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_CROUCH_LEFT (57) /* ANIM_STD_WEAPON_CROUCH_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_CROUCH_BACK (58) /* ANIM_STD_WEAPON_CROUCH_BACK */
#define GTASAMF_GAME_ANIMATIONS_STD_WEAPON_CROUCH_RIGHT (59) /* ANIM_STD_WEAPON_CROUCH_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT (60) /* ANIM_STD_CAR_SIT */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT_LO (61) /* ANIM_STD_CAR_SIT_LO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT_BAD (62) /* ANIM_STD_CAR_SIT_BAD */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT_PRO (63) /* ANIM_STD_CAR_SIT_PRO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT_P (64) /* ANIM_STD_CAR_SIT_P */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT_P_LO (65) /* ANIM_STD_CAR_SIT_P_LO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT (66) /* ANIM_STD_CAR_DRIVE_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT (67) /* ANIM_STD_CAR_DRIVE_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_LO (68) /* ANIM_STD_CAR_DRIVE_LEFT_LO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_LO (69) /* ANIM_STD_CAR_DRIVE_RIGHT_LO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_BAD (70) /* ANIM_STD_CAR_DRIVE_LEFT_BAD */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_BAD (71) /* ANIM_STD_CAR_DRIVE_RIGHT_BAD */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_PRO (72) /* ANIM_STD_CAR_DRIVE_LEFT_PRO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_PRO (73) /* ANIM_STD_CAR_DRIVE_RIGHT_PRO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVEBY_LEFT (74) /* ANIM_STD_CAR_DRIVEBY_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVEBY_RIGHT (75) /* ANIM_STD_CAR_DRIVEBY_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVEBY_LEFT_LO (76) /* ANIM_STD_CAR_DRIVEBY_LEFT_LO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVEBY_RIGHT_LO (77) /* ANIM_STD_CAR_DRIVEBY_RIGHT_LO */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_LOOKBEHIND (78) /* ANIM_STD_CAR_LOOKBEHIND */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_LOOKBEHIND_BAD (79) /* ANIM_STD_CAR_LOOKBEHIND_BAD */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_LOOKBEHIND_PRO (80) /* ANIM_STD_CAR_LOOKBEHIND_PRO */
#define GTASAMF_GAME_ANIMATIONS_STD_BOAT_DRIVE (81) /* ANIM_STD_BOAT_DRIVE */
#define GTASAMF_GAME_ANIMATIONS_STD_BOAT_DRIVE_LEFT (82) /* ANIM_STD_BOAT_DRIVE_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_BOAT_DRIVE_RIGHT (83) /* ANIM_STD_BOAT_DRIVE_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_BOAT_LOOKBEHIND (84) /* ANIM_STD_BOAT_LOOKBEHIND */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_SLOW (85) /* ANIM_STD_CAR_DRIVE_LEFT_SLOW */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_SLOW (86) /* ANIM_STD_CAR_DRIVE_RIGHT_SLOW */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_BAD_SLOW (87) /* ANIM_STD_CAR_DRIVE_LEFT_BAD_SLOW */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_BAD_SLOW (88) /* ANIM_STD_CAR_DRIVE_RIGHT_BAD_SLOW */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_PRO_SLOW (89) /* ANIM_STD_CAR_DRIVE_LEFT_PRO_SLOW */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_PRO_SLOW (90) /* ANIM_STD_CAR_DRIVE_RIGHT_PRO_SLOW */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT_TRUCK (91) /* ANIM_STD_CAR_SIT_TRUCK */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_TRUCK (92) /* ANIM_STD_CAR_DRIVE_LEFT_TRUCK */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_TRUCK (93) /* ANIM_STD_CAR_DRIVE_RIGHT_TRUCK */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_LOOKBEHIND_TRUCK (94) /* ANIM_STD_CAR_LOOKBEHIND_TRUCK */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SIT_KART (95) /* ANIM_STD_CAR_SIT_KART */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_LEFT_KART (96) /* ANIM_STD_CAR_DRIVE_LEFT_KART */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_DRIVE_RIGHT_KART (97) /* ANIM_STD_CAR_DRIVE_RIGHT_KART */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_LOOKBEHIND_KART (98) /* ANIM_STD_CAR_LOOKBEHIND_KART */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_PICKUP_LHS (99) /* ANIM_STD_BIKE_PICKUP_LHS */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_PICKUP_RHS (100) /* ANIM_STD_BIKE_PICKUP_RHS */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_PULLUP_LHS (101) /* ANIM_STD_BIKE_PULLUP_LHS */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_PULLUP_RHS (102) /* ANIM_STD_BIKE_PULLUP_RHS */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_ELBOW_LHS (103) /* ANIM_STD_BIKE_ELBOW_LHS */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_ELBOW_RHS (104) /* ANIM_STD_BIKE_ELBOW_RHS */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_FALLOFF (105) /* ANIM_STD_BIKE_FALLOFF */
#define GTASAMF_GAME_ANIMATIONS_STD_BIKE_FALLBACK (106) /* ANIM_STD_BIKE_FALLBACK */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_HOOKERTALK (107) /* ANIM_STD_CAR_HOOKERTALK */
#define GTASAMF_GAME_ANIMATIONS_STD_CRAWLOUT_LHS (108) /* ANIM_STD_CRAWLOUT_LHS */
#define GTASAMF_GAME_ANIMATIONS_STD_CRAWLOUT_RHS (109) /* ANIM_STD_CRAWLOUT_RHS */
#define GTASAMF_GAME_ANIMATIONS_STD_ROLLOUT_LHS (110) /* ANIM_STD_ROLLOUT_LHS */
#define GTASAMF_GAME_ANIMATIONS_STD_ROLLOUT_RHS (111) /* ANIM_STD_ROLLOUT_RHS */
#define GTASAMF_GAME_ANIMATIONS_STD_GET_UP (112) /* ANIM_STD_GET_UP */
#define GTASAMF_GAME_ANIMATIONS_STD_GET_UP_LEFT (113) /* ANIM_STD_GET_UP_LEFT */
#define GTASAMF_GAME_ANIMATIONS_STD_GET_UP_RIGHT (114) /* ANIM_STD_GET_UP_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_STD_GET_UP_FRONT (115) /* ANIM_STD_GET_UP_FRONT */
#define GTASAMF_GAME_ANIMATIONS_STD_JUMP_LAUNCH (116) /* ANIM_STD_JUMP_LAUNCH */
#define GTASAMF_GAME_ANIMATIONS_STD_JUMP_LAUNCH_R (117) /* ANIM_STD_JUMP_LAUNCH_R */
#define GTASAMF_GAME_ANIMATIONS_STD_JUMP_GLIDE (118) /* ANIM_STD_JUMP_GLIDE */
#define GTASAMF_GAME_ANIMATIONS_STD_JUMP_LAND (119) /* ANIM_STD_JUMP_LAND */
#define GTASAMF_GAME_ANIMATIONS_STD_FALL (120) /* ANIM_STD_FALL */
#define GTASAMF_GAME_ANIMATIONS_STD_FALL_GLIDE (121) /* ANIM_STD_FALL_GLIDE */
#define GTASAMF_GAME_ANIMATIONS_STD_FALL_LAND (122) /* ANIM_STD_FALL_LAND */
#define GTASAMF_GAME_ANIMATIONS_STD_FALL_COLLAPSE (123) /* ANIM_STD_FALL_COLLAPSE */
#define GTASAMF_GAME_ANIMATIONS_STD_FALL_ONBACK (124) /* ANIM_STD_FALL_ONBACK */
#define GTASAMF_GAME_ANIMATIONS_STD_FALL_ONFRONT (125) /* ANIM_STD_FALL_ONFRONT */
#define GTASAMF_GAME_ANIMATIONS_STD_EVADE_STEP (126) /* ANIM_STD_EVADE_STEP */
#define GTASAMF_GAME_ANIMATIONS_STD_EVADE_DIVE (127) /* ANIM_STD_EVADE_DIVE */
#define GTASAMF_GAME_ANIMATIONS_STD_CLIMB_GRAB (128) /* ANIM_STD_CLIMB_GRAB */
#define GTASAMF_GAME_ANIMATIONS_STD_CLIMB_IDLE (129) /* ANIM_STD_CLIMB_IDLE */
#define GTASAMF_GAME_ANIMATIONS_STD_CLIMB_PULLUP (130) /* ANIM_STD_CLIMB_PULLUP */
#define GTASAMF_GAME_ANIMATIONS_STD_CLIMB_STANDUP (131) /* ANIM_STD_CLIMB_STANDUP */
#define GTASAMF_GAME_ANIMATIONS_STD_CLIMB_STANDFINISH (132) /* ANIM_STD_CLIMB_STANDFINISH */
#define GTASAMF_GAME_ANIMATIONS_STD_CLIMB_VAULTOVER (133) /* ANIM_STD_CLIMB_VAULTOVER */
#define GTASAMF_GAME_ANIMATIONS_STD_CLIMB_VAULTFINISH (134) /* ANIM_STD_CLIMB_VAULTFINISH */
#define GTASAMF_GAME_ANIMATIONS_STD_XPRESS_SCRATCH (135) /* ANIM_STD_XPRESS_SCRATCH */
#define GTASAMF_GAME_ANIMATIONS_STD_TURN180 (136) /* ANIM_STD_TURN180 */
#define GTASAMF_GAME_ANIMATIONS_STD_TURN_L (137) /* ANIM_STD_TURN_L */
#define GTASAMF_GAME_ANIMATIONS_STD_TURN_R (138) /* ANIM_STD_TURN_R */
#define GTASAMF_GAME_ANIMATIONS_STD_ARREST (139) /* ANIM_STD_ARREST */
#define GTASAMF_GAME_ANIMATIONS_STD_DROWN (140) /* ANIM_STD_DROWN */
#define GTASAMF_GAME_ANIMATIONS_STD_DUCK_COWER (141) /* ANIM_STD_DUCK_COWER */
#define GTASAMF_GAME_ANIMATIONS_STD_HANDSUP (142) /* ANIM_STD_HANDSUP */
#define GTASAMF_GAME_ANIMATIONS_STD_HANDSCOWER (143) /* ANIM_STD_HANDSCOWER */
#define GTASAMF_GAME_ANIMATIONS_STD_PARTIAL_FUCKU (144) /* ANIM_STD_PARTIAL_FUCKU */
#define GTASAMF_GAME_ANIMATIONS_STD_PHONE_IN (145) /* ANIM_STD_PHONE_IN */
#define GTASAMF_GAME_ANIMATIONS_STD_PHONE_OUT (146) /* ANIM_STD_PHONE_OUT */
#define GTASAMF_GAME_ANIMATIONS_STD_PHONE_TALK (147) /* ANIM_STD_PHONE_TALK */
#define GTASAMF_GAME_ANIMATIONS_STD_SEAT_DOWN (148) /* ANIM_STD_SEAT_DOWN */
#define GTASAMF_GAME_ANIMATIONS_STD_SEAT_UP (149) /* ANIM_STD_SEAT_UP */
#define GTASAMF_GAME_ANIMATIONS_STD_SEAT_IDLE (150) /* ANIM_STD_SEAT_IDLE */
#define GTASAMF_GAME_ANIMATIONS_STD_ATM (151) /* ANIM_STD_ATM */
#define GTASAMF_GAME_ANIMATIONS_STD_ABSEIL (152) /* ANIM_STD_ABSEIL */
#define GTASAMF_GAME_ANIMATIONS_STD_OPENDOOR (153) /* ANIM_STD_OPENDOOR */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_SURPRISEPANIC (154) /* ANIM_STD_FACIAL_SURPRISEPANIC */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_SURPRISEMILD (155) /* ANIM_STD_FACIAL_SURPRISEMILD */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_CURIOSITY (156) /* ANIM_STD_FACIAL_CURIOSITY */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_ANGER (157) /* ANIM_STD_FACIAL_ANGER */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_HAPPINESS (158) /* ANIM_STD_FACIAL_HAPPINESS */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_SADNESS (159) /* ANIM_STD_FACIAL_SADNESS */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_TALKING (160) /* ANIM_STD_FACIAL_TALKING */
#define GTASAMF_GAME_ANIMATIONS_STD_FACIAL_CHEWING (161) /* ANIM_STD_FACIAL_CHEWING */
#define GTASAMF_GAME_ANIMATIONS_DRIVE_RELAXED_TAP_L (162) /* ANIM_DRIVE_RELAXED_TAP_L */
#define GTASAMF_GAME_ANIMATIONS_DRIVE_RELAXED_TAP_R (163) /* ANIM_DRIVE_RELAXED_TAP_R */
#define GTASAMF_GAME_ANIMATIONS_STD_SHOVE (164) /* ANIM_STD_SHOVE */
#define GTASAMF_GAME_ANIMATIONS_STD_LOOK (165) /* ANIM_STD_LOOK */
#define GTASAMF_GAME_ANIMATIONS_STD_ENDCHAT1 (166) /* ANIM_STD_ENDCHAT1 */
#define GTASAMF_GAME_ANIMATIONS_STD_ENDCHAT2 (167) /* ANIM_STD_ENDCHAT2 */
#define GTASAMF_GAME_ANIMATIONS_STD_ENDCHAT3 (168) /* ANIM_STD_ENDCHAT3 */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SMOKING (169) /* ANIM_STD_CAR_SMOKING */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_SMOKING_PASS (170) /* ANIM_STD_CAR_SMOKING_PASS */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_ARML_B (171) /* ANIM_STD_DAM_ARML_B */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_ARML_F (172) /* ANIM_STD_DAM_ARML_F */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_ARML_L (173) /* ANIM_STD_DAM_ARML_L */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_ARMR_B (174) /* ANIM_STD_DAM_ARMR_B */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_ARMR_F (175) /* ANIM_STD_DAM_ARMR_F */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_ARMR_R (176) /* ANIM_STD_DAM_ARMR_R */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_LEGL_B (177) /* ANIM_STD_DAM_LEGL_B */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_LEGL_F (178) /* ANIM_STD_DAM_LEGL_F */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_LEGL_L (179) /* ANIM_STD_DAM_LEGL_L */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_LEGR_B (180) /* ANIM_STD_DAM_LEGR_B */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_LEGR_F (181) /* ANIM_STD_DAM_LEGR_F */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_LEGR_R (182) /* ANIM_STD_DAM_LEGR_R */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_STOMACH_B (183) /* ANIM_STD_DAM_STOMACH_B */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_STOMACH_F (184) /* ANIM_STD_DAM_STOMACH_F */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_STOMACH_L (185) /* ANIM_STD_DAM_STOMACH_L */
#define GTASAMF_GAME_ANIMATIONS_STD_DAM_STOMACH_R (186) /* ANIM_STD_DAM_STOMACH_R */
#define GTASAMF_GAME_ANIMATIONS_STD_DEAD_IN_CAR_LHS (187) /* ANIM_STD_DEAD_IN_CAR_LHS */
#define GTASAMF_GAME_ANIMATIONS_STD_DEAD_IN_CAR_RHS (188) /* ANIM_STD_DEAD_IN_CAR_RHS */
#define GTASAMF_GAME_ANIMATIONS_STD_CAR_RADIO (189) /* ANIM_STD_CAR_RADIO */
#define GTASAMF_GAME_ANIMATIONS_STD_GANG_WEAPON_IDLE (190) /* ANIM_STD_GANG_WEAPON_IDLE */
#define GTASAMF_GAME_ANIMATIONS_STD_NUM (191) /* ANIM_STD_NUM */
#define GTASAMF_GAME_ANIMATIONS_DOOR_OPENLEFT (192) /* ANIM_DOOR_OPENLEFT */
#define GTASAMF_GAME_ANIMATIONS_DOOR_OPENRIGHT (193) /* ANIM_DOOR_OPENRIGHT */
#define GTASAMF_GAME_ANIMATIONS_BIKE_RIDE (194) /* ANIM_BIKE_RIDE */
#define GTASAMF_GAME_ANIMATIONS_BIKE_READY (195) /* ANIM_BIKE_READY */
#define GTASAMF_GAME_ANIMATIONS_BIKE_LEFT (196) /* ANIM_BIKE_LEFT */
#define GTASAMF_GAME_ANIMATIONS_BIKE_RIGHT (197) /* ANIM_BIKE_RIGHT */
#define GTASAMF_GAME_ANIMATIONS_BIKE_LEANB (198) /* ANIM_BIKE_LEANB */
#define GTASAMF_GAME_ANIMATIONS_BIKE_LEANF (199) /* ANIM_BIKE_LEANF */
#define GTASAMF_GAME_ANIMATIONS_BIKE_WALKBACK (200) /* ANIM_BIKE_WALKBACK */
#define GTASAMF_GAME_ANIMATIONS_BIKE_HIT (201) /* ANIM_BIKE_HIT */
#define GTASAMF_GAME_ANIMATIONS_BIKE_DRIVEBY_LHS (202) /* ANIM_BIKE_DRIVEBY_LHS */
#define GTASAMF_GAME_ANIMATIONS_BIKE_DRIVEBY_RHS (203) /* ANIM_BIKE_DRIVEBY_RHS */
#define GTASAMF_GAME_ANIMATIONS_BIKE_DRIVEBY_FORWARD (204) /* ANIM_BIKE_DRIVEBY_FORWARD */
#define GTASAMF_GAME_ANIMATIONS_BIKE_RIDE_P (205) /* ANIM_BIKE_RIDE_P */
#define GTASAMF_GAME_ANIMATIONS_BIKE_BUNNYHOP (206) /* ANIM_BIKE_BUNNYHOP */
#define GTASAMF_GAME_ANIMATIONS_BIKE_PEDAL (207) /* ANIM_BIKE_PEDAL */
#define GTASAMF_GAME_ANIMATIONS_BIKE_SPRINT (208) /* ANIM_BIKE_SPRINT */
#define GTASAMF_GAME_ANIMATIONS_ATTACK_1 (209) /* ANIM_ATTACK_1 */
#define GTASAMF_GAME_ANIMATIONS_ATTACK_2 (210) /* ANIM_ATTACK_2 */
#define GTASAMF_GAME_ANIMATIONS_ATTACK_EXTRA1 (211) /* ANIM_ATTACK_EXTRA1 */
#define GTASAMF_GAME_ANIMATIONS_ATTACK_EXTRA2 (212) /* ANIM_ATTACK_EXTRA2 */
#define GTASAMF_GAME_ANIMATIONS_ATTACK_3 (213) /* ANIM_ATTACK_3 */
#define GTASAMF_GAME_ANIMATIONS_MELEE_ATTACK_1 (214) /* ANIM_MELEE_ATTACK_1 */
#define GTASAMF_GAME_ANIMATIONS_MELEE_ATTACK_2 (215) /* ANIM_MELEE_ATTACK_2 */
#define GTASAMF_GAME_ANIMATIONS_MELEE_ATTACK_3 (216) /* ANIM_MELEE_ATTACK_3 */
#define GTASAMF_GAME_ANIMATIONS_MELEE_GROUND (217) /* ANIM_MELEE_GROUND */
#define GTASAMF_GAME_ANIMATIONS_MELEE_RUNNING (218) /* ANIM_MELEE_RUNNING */
#define GTASAMF_GAME_ANIMATIONS_MELEE_HIT_1 (219) /* ANIM_MELEE_HIT_1 */
#define GTASAMF_GAME_ANIMATIONS_MELEE_HIT_2 (220) /* ANIM_MELEE_HIT_2 */
#define GTASAMF_GAME_ANIMATIONS_MELEE_HIT_3 (221) /* ANIM_MELEE_HIT_3 */
#define GTASAMF_GAME_ANIMATIONS_MELEE_BLOCK (222) /* ANIM_MELEE_BLOCK */
#define GTASAMF_GAME_ANIMATIONS_MELEE_IDLE (223) /* ANIM_MELEE_IDLE */
#define GTASAMF_GAME_ANIMATIONS_WEAPON_ATTACK (224) /* ANIM_WEAPON_ATTACK */
#define GTASAMF_GAME_ANIMATIONS_WEAPON_ATTACK_CROUCH (225) /* ANIM_WEAPON_ATTACK_CROUCH */
#define GTASAMF_GAME_ANIMATIONS_WEAPON_RELOAD (226) /* ANIM_WEAPON_RELOAD */
#define GTASAMF_GAME_ANIMATIONS_WEAPON_RELOAD_CROUCH (227) /* ANIM_WEAPON_RELOAD_CROUCH */
#define GTASAMF_GAME_ANIMATIONS_WEAPON_THROW_START (228) /* ANIM_WEAPON_THROW_START */
#define GTASAMF_GAME_ANIMATIONS_WEAPON_THROW_LO (229) /* ANIM_WEAPON_THROW_LO */
#define GTASAMF_GAME_ANIMATIONS_WEAPON_THROW_HI (230) /* ANIM_WEAPON_THROW_HI */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_WINDOW_LHS (231) /* ANIM_GANGDB_WINDOW_LHS */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_ROOF_LHS (232) /* ANIM_GANGDB_ROOF_LHS */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_FWD_LHS (233) /* ANIM_GANGDB_FWD_LHS */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_BAK_LHS (234) /* ANIM_GANGDB_BAK_LHS */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_WINDOW_RHS (235) /* ANIM_GANGDB_WINDOW_RHS */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_ROOF_RHS (236) /* ANIM_GANGDB_ROOF_RHS */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_FWD_RHS (237) /* ANIM_GANGDB_FWD_RHS */
#define GTASAMF_GAME_ANIMATIONS_GANGDB_BAK_RHS (238) /* ANIM_GANGDB_BAK_RHS */
#define GTASAMF_GAME_ANIMATIONS_BEACH_LIE_MALE_1 (239) /* ANIM_BEACH_LIE_MALE_1 */
#define GTASAMF_GAME_ANIMATIONS_BEACH_LIE_MALE_2 (240) /* ANIM_BEACH_LIE_MALE_2 */
#define GTASAMF_GAME_ANIMATIONS_BEACH_LIE_FEMALE_1 (241) /* ANIM_BEACH_LIE_FEMALE_1 */
#define GTASAMF_GAME_ANIMATIONS_BEACH_LIE_FEMALE_2 (242) /* ANIM_BEACH_LIE_FEMALE_2 */
#define GTASAMF_GAME_ANIMATIONS_BEACH_LIE_FEMALE_3 (243) /* ANIM_BEACH_LIE_FEMALE_3 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_DOWN_MALE_1 (244) /* ANIM_SUNBATHE_DOWN_MALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_DOWN_MALE_2 (245) /* ANIM_SUNBATHE_DOWN_MALE_2 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_DOWN_FEMALE_1 (246) /* ANIM_SUNBATHE_DOWN_FEMALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_DOWN_FEMALE_2 (247) /* ANIM_SUNBATHE_DOWN_FEMALE_2 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_DOWN_FEMALE_3 (248) /* ANIM_SUNBATHE_DOWN_FEMALE_3 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_UP_MALE_1 (249) /* ANIM_SUNBATHE_UP_MALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_UP_MALE_2 (250) /* ANIM_SUNBATHE_UP_MALE_2 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_UP_FEMALE_1 (251) /* ANIM_SUNBATHE_UP_FEMALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_UP_FEMALE_2 (252) /* ANIM_SUNBATHE_UP_FEMALE_2 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_UP_FEMALE_3 (253) /* ANIM_SUNBATHE_UP_FEMALE_3 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_IDLEA_MALE_1 (254) /* ANIM_SUNBATHE_IDLEA_MALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_IDLEB_MALE_1 (255) /* ANIM_SUNBATHE_IDLEB_MALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_IDLEC_MALE_1 (256) /* ANIM_SUNBATHE_IDLEC_MALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_IDLEA_FEMALE_1 (257) /* ANIM_SUNBATHE_IDLEA_FEMALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_IDLEB_FEMALE_1 (258) /* ANIM_SUNBATHE_IDLEB_FEMALE_1 */
#define GTASAMF_GAME_ANIMATIONS_SUNBATHE_IDLEC_FEMALE_1 (259) /* ANIM_SUNBATHE_IDLEC_FEMALE_1 */
#define GTASAMF_GAME_ANIMATIONS_MEDIC_CPR (260) /* ANIM_MEDIC_CPR */
#define GTASAMF_GAME_ANIMATIONS_PLAYER_IDLE1 (261) /* ANIM_PLAYER_IDLE1 */
#define GTASAMF_GAME_ANIMATIONS_PLAYER_IDLE2 (262) /* ANIM_PLAYER_IDLE2 */
#define GTASAMF_GAME_ANIMATIONS_PLAYER_IDLE3 (263) /* ANIM_PLAYER_IDLE3 */
#define GTASAMF_GAME_ANIMATIONS_PLAYER_IDLE4 (264) /* ANIM_PLAYER_IDLE4 */
#define GTASAMF_GAME_ANIMATIONS_RIOT_ANGRY (265) /* ANIM_RIOT_ANGRY */
#define GTASAMF_GAME_ANIMATIONS_RIOT_ANGRY_B (266) /* ANIM_RIOT_ANGRY_B */
#define GTASAMF_GAME_ANIMATIONS_RIOT_CHANT (267) /* ANIM_RIOT_CHANT */
#define GTASAMF_GAME_ANIMATIONS_RIOT_PUNCHES (268) /* ANIM_RIOT_PUNCHES */
#define GTASAMF_GAME_ANIMATIONS_RIOT_SHOUT (269) /* ANIM_RIOT_SHOUT */
#define GTASAMF_GAME_ANIMATIONS_RIOT_CHALLENGE (270) /* ANIM_RIOT_CHALLENGE */
#define GTASAMF_GAME_ANIMATIONS_RIOT_FUCKYOU (271) /* ANIM_RIOT_FUCKYOU */
#define GTASAMF_GAME_ANIMATIONS_STRIP_A (272) /* ANIM_STRIP_A */
#define GTASAMF_GAME_ANIMATIONS_STRIP_B (273) /* ANIM_STRIP_B */
#define GTASAMF_GAME_ANIMATIONS_STRIP_C (274) /* ANIM_STRIP_C */
#define GTASAMF_GAME_ANIMATIONS_STRIP_D (275) /* ANIM_STRIP_D */
#define GTASAMF_GAME_ANIMATIONS_STRIP_E (276) /* ANIM_STRIP_E */
#define GTASAMF_GAME_ANIMATIONS_STRIP_F (277) /* ANIM_STRIP_F */
#define GTASAMF_GAME_ANIMATIONS_STRIP_G (278) /* ANIM_STRIP_G */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_A (279) /* ANIM_GANG_TALK_A */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_B (280) /* ANIM_GANG_TALK_B */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_C (281) /* ANIM_GANG_TALK_C */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_D (282) /* ANIM_GANG_TALK_D */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_E (283) /* ANIM_GANG_TALK_E */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_F (284) /* ANIM_GANG_TALK_F */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_G (285) /* ANIM_GANG_TALK_G */
#define GTASAMF_GAME_ANIMATIONS_GANG_TALK_H (286) /* ANIM_GANG_TALK_H */
#define GTASAMF_GAME_ANIMATIONS_GANG_DRUGS_DEAL (287) /* ANIM_GANG_DRUGS_DEAL */
#define GTASAMF_GAME_ANIMATIONS_GANG_DRUGS_BUY (288) /* ANIM_GANG_DRUGS_BUY */
#define GTASAMF_GAME_ANIMATIONS_GANG_GREET_A (289) /* ANIM_GANG_GREET_A */
#define GTASAMF_GAME_ANIMATIONS_GANG_GREET_B (290) /* ANIM_GANG_GREET_B */
#define GTASAMF_GAME_ANIMATIONS_GANG_GREET_CA (291) /* ANIM_GANG_GREET_CA */
#define GTASAMF_GAME_ANIMATIONS_GANG_GREET_CB (292) /* ANIM_GANG_GREET_CB */
#define GTASAMF_GAME_ANIMATIONS_GANG_GREET_D (293) /* ANIM_GANG_GREET_D */
#define GTASAMF_GAME_ANIMATIONS_GANG_GREET_E (294) /* ANIM_GANG_GREET_E */
#define GTASAMF_GAME_ANIMATIONS_GANG_GREET_F (295) /* ANIM_GANG_GREET_F */
#define GTASAMF_GAME_ANIMATIONS_GANG_SHAKE_CAR (296) /* ANIM_GANG_SHAKE_CAR */
#define GTASAMF_GAME_ANIMATIONS_GANG_BARGE_CAR (297) /* ANIM_GANG_BARGE_CAR */
#define GTASAMF_GAME_ANIMATIONS_GANG_KICK_CAR (298) /* ANIM_GANG_KICK_CAR */
#define GTASAMF_GAME_ANIMATIONS_GANG_DRINK (299) /* ANIM_GANG_DRINK */
#define GTASAMF_GAME_ANIMATIONS_GANG_SMOKE (300) /* ANIM_GANG_SMOKE */
#define GTASAMF_GAME_ANIMATIONS_GANG_DRINK_FAT (301) /* ANIM_GANG_DRINK_FAT */
#define GTASAMF_GAME_ANIMATIONS_GANG_SMOKE_FAT (302) /* ANIM_GANG_SMOKE_FAT */
#define GTASAMF_GAME_ANIMATIONS_GANG_CARLEAN_IN (303) /* ANIM_GANG_CARLEAN_IN */
#define GTASAMF_GAME_ANIMATIONS_GANG_CARLEAN_LOOP (304) /* ANIM_GANG_CARLEAN_LOOP */
#define GTASAMF_GAME_ANIMATIONS_GANG_CARLEAN_OUT (305) /* ANIM_GANG_CARLEAN_OUT */
#define GTASAMF_GAME_ANIMATIONS_GANG_JOIN_YES (306) /* ANIM_GANG_JOIN_YES */
#define GTASAMF_GAME_ANIMATIONS_GANG_JOIN_NO (307) /* ANIM_GANG_JOIN_NO */
#define GTASAMF_GAME_ANIMATIONS_ATTR_SEATSTEP_DOWN (308) /* ANIM_ATTR_SEATSTEP_DOWN */
#define GTASAMF_GAME_ANIMATIONS_ATTR_SEATSTEP_UP (309) /* ANIM_ATTR_SEATSTEP_UP */
#define GTASAMF_GAME_ANIMATIONS_ATTR_SEATSTEP_IDLE (310) /* ANIM_ATTR_SEATSTEP_IDLE */
#define GTASAMF_GAME_ANIMATIONS_SWIM_BREAST (311) /* ANIM_SWIM_BREAST */
#define GTASAMF_GAME_ANIMATIONS_SWIM_CRAWL (312) /* ANIM_SWIM_CRAWL */
#define GTASAMF_GAME_ANIMATIONS_SWIM_DIVE (313) /* ANIM_SWIM_DIVE */
#define GTASAMF_GAME_ANIMATIONS_SWIM_UWATER (314) /* ANIM_SWIM_UWATER */
#define GTASAMF_GAME_ANIMATIONS_SWIM_UWATER_IDLE (315) /* ANIM_SWIM_UWATER_IDLE */
#define GTASAMF_GAME_ANIMATIONS_SWIM_JUMP (316) /* ANIM_SWIM_JUMP */
#define GTASAMF_GAME_ANIMATIONS_CARRY_PICKUP (317) /* ANIM_CARRY_PICKUP */
#define GTASAMF_GAME_ANIMATIONS_CARRY_HOLD (318) /* ANIM_CARRY_HOLD */
#define GTASAMF_GAME_ANIMATIONS_CARRY_PUTDOWN (319) /* ANIM_CARRY_PUTDOWN */
#define GTASAMF_GAME_ANIMATIONS_HANDSIGNAL1 (320) /* ANIM_HANDSIGNAL1 */
#define GTASAMF_GAME_ANIMATIONS_HANDSIGNAL2 (321) /* ANIM_HANDSIGNAL2 */
#define GTASAMF_GAME_ANIMATIONS_HANDSIGNAL3 (322) /* ANIM_HANDSIGNAL3 */
#define GTASAMF_GAME_ANIMATIONS_HANDSIGNAL4 (323) /* ANIM_HANDSIGNAL4 */
#define GTASAMF_GAME_ANIMATIONS_HANDSIGNAL5 (324) /* ANIM_HANDSIGNAL5 */
#define GTASAMF_GAME_ANIMATIONS_INT_SHOP_SHELF (325) /* ANIM_INT_SHOP_SHELF */
#define GTASAMF_GAME_ANIMATIONS_INT_SHOP_PAY (326) /* ANIM_INT_SHOP_PAY */
#define GTASAMF_GAME_ANIMATIONS_INT_SHOP_SERVE (327) /* ANIM_INT_SHOP_SERVE */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_IN (328) /* ANIM_INT_OFFICE_DESK_IN */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_OUT (329) /* ANIM_INT_OFFICE_DESK_OUT */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_IDLELOOP (330) /* ANIM_INT_OFFICE_DESK_IDLELOOP */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_TYPELOOP (331) /* ANIM_INT_OFFICE_DESK_TYPELOOP */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_BOREDLOOP (332) /* ANIM_INT_OFFICE_DESK_BOREDLOOP */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_CRASH (333) /* ANIM_INT_OFFICE_DESK_CRASH */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_DRINK (334) /* ANIM_INT_OFFICE_DESK_DRINK */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_READ (335) /* ANIM_INT_OFFICE_DESK_READ */
#define GTASAMF_GAME_ANIMATIONS_INT_OFFICE_DESK_WATCH (336) /* ANIM_INT_OFFICE_DESK_WATCH */
#define GTASAMF_GAME_ANIMATIONS_INT_BEDRM_BED_IN_L (337) /* ANIM_INT_BEDRM_BED_IN_L */
#define GTASAMF_GAME_ANIMATIONS_INT_BEDRM_BED_LOOP_L (338) /* ANIM_INT_BEDRM_BED_LOOP_L */
#define GTASAMF_GAME_ANIMATIONS_INT_BEDRM_BED_OUT_L (339) /* ANIM_INT_BEDRM_BED_OUT_L */
#define GTASAMF_GAME_ANIMATIONS_INT_BEDRM_BED_IN_R (340) /* ANIM_INT_BEDRM_BED_IN_R */
#define GTASAMF_GAME_ANIMATIONS_INT_BEDRM_BED_LOOP_R (341) /* ANIM_INT_BEDRM_BED_LOOP_R */
#define GTASAMF_GAME_ANIMATIONS_INT_BEDRM_BED_OUT_R (342) /* ANIM_INT_BEDRM_BED_OUT_R */
#define GTASAMF_GAME_ANIMATIONS_INT_LOUNGE_CHAIR_IN (343) /* ANIM_INT_LOUNGE_CHAIR_IN */
#define GTASAMF_GAME_ANIMATIONS_INT_LOUNGE_CHAIR_OUT (344) /* ANIM_INT_LOUNGE_CHAIR_OUT */
#define GTASAMF_GAME_ANIMATIONS_INT_LOUNGE_CHAIR_LOOP (345) /* ANIM_INT_LOUNGE_CHAIR_LOOP */
#define GTASAMF_GAME_ANIMATIONS_INT_KITCHEN_SINK (346) /* ANIM_INT_KITCHEN_SINK */
#define GTASAMF_GAME_ANIMATIONS_STEALTH_READY (347) /* ANIM_STEALTH_READY */
#define GTASAMF_GAME_ANIMATIONS_STEALTH_ATTACK (348) /* ANIM_STEALTH_ATTACK */
#define GTASAMF_GAME_ANIMATIONS_STEALTH_HIT_PART1 (349) /* ANIM_STEALTH_HIT_PART1 */
#define GTASAMF_GAME_ANIMATIONS_STEALTH_HIT_PART2 (350) /* ANIM_STEALTH_HIT_PART2 */
#define GTASAMF_GAME_ANIMATIONS_VEH_ALIGN_LHS (351) /* ANIM_VEH_ALIGN_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_ALIGN_RHS (352) /* ANIM_VEH_ALIGN_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_ALIGNHI_LHS (353) /* ANIM_VEH_ALIGNHI_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_ALIGNHI_RHS (354) /* ANIM_VEH_ALIGNHI_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_OPEN_OUTSIDE_FRONT_LHS (355) /* ANIM_VEH_OPEN_OUTSIDE_FRONT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_OPEN_OUTSIDE_FRONT_RHS (356) /* ANIM_VEH_OPEN_OUTSIDE_FRONT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_OPEN_OUTSIDE_REAR_LHS (357) /* ANIM_VEH_OPEN_OUTSIDE_REAR_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_OPEN_OUTSIDE_REAR_RHS (358) /* ANIM_VEH_OPEN_OUTSIDE_REAR_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETIN_FRONT_LHS (359) /* ANIM_VEH_GETIN_FRONT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETIN_FRONT_RHS (360) /* ANIM_VEH_GETIN_FRONT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETIN_REAR_LHS (361) /* ANIM_VEH_GETIN_REAR_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETIN_REAR_RHS (362) /* ANIM_VEH_GETIN_REAR_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETIN_WINDOW (363) /* ANIM_VEH_GETIN_WINDOW */
#define GTASAMF_GAME_ANIMATIONS_VEH_PULLOUT_LHS (364) /* ANIM_VEH_PULLOUT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_PULLOUT_RHS (365) /* ANIM_VEH_PULLOUT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_PULLOUT_WINDOW (366) /* ANIM_VEH_PULLOUT_WINDOW */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_INSIDE_FRONT_LHS (367) /* ANIM_VEH_CLOSE_INSIDE_FRONT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_INSIDE_FRONT_RHS (368) /* ANIM_VEH_CLOSE_INSIDE_FRONT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_INSIDE_REAR_LHS (369) /* ANIM_VEH_CLOSE_INSIDE_REAR_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_INSIDE_REAR_RHS (370) /* ANIM_VEH_CLOSE_INSIDE_REAR_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_SHUFFLE_LHS (371) /* ANIM_VEH_SHUFFLE_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_SHUFFLE_RHS (372) /* ANIM_VEH_SHUFFLE_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETOUT_FRONT_LHS (373) /* ANIM_VEH_GETOUT_FRONT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETOUT_FRONT_RHS (374) /* ANIM_VEH_GETOUT_FRONT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETOUT_REAR_LHS (375) /* ANIM_VEH_GETOUT_REAR_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETOUT_REAR_RHS (376) /* ANIM_VEH_GETOUT_REAR_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_GETOUT_WINDOW (377) /* ANIM_VEH_GETOUT_WINDOW */
#define GTASAMF_GAME_ANIMATIONS_VEH_JACKED_LHS (378) /* ANIM_VEH_JACKED_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_JACKED_RHS (379) /* ANIM_VEH_JACKED_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_OUTSIDE_FRONT_LHS (380) /* ANIM_VEH_CLOSE_OUTSIDE_FRONT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_OUTSIDE_FRONT_RHS (381) /* ANIM_VEH_CLOSE_OUTSIDE_FRONT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_OUTSIDE_REAR_LHS (382) /* ANIM_VEH_CLOSE_OUTSIDE_REAR_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_OUTSIDE_REAR_RHS (383) /* ANIM_VEH_CLOSE_OUTSIDE_REAR_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_JUMPOUT_LHS (384) /* ANIM_VEH_JUMPOUT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_JUMPOUT_RHS (385) /* ANIM_VEH_JUMPOUT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_CLOSE_DOOR_ROLLING (386) /* ANIM_VEH_CLOSE_DOOR_ROLLING */
#define GTASAMF_GAME_ANIMATIONS_VEH_FALL_OUT_LHS (387) /* ANIM_VEH_FALL_OUT_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_FALL_OUT_RHS (388) /* ANIM_VEH_FALL_OUT_RHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_OPEN_OUTSIDE_LOCKED_LHS (389) /* ANIM_VEH_OPEN_OUTSIDE_LOCKED_LHS */
#define GTASAMF_GAME_ANIMATIONS_VEH_OPEN_OUTSIDE_LOCKED_RHS (390) /* ANIM_VEH_OPEN_OUTSIDE_LOCKED_RHS */
#define GTASAMF_GAME_SET_ANIMATIONS_COUNT 391
static const gtasamf_game_entry gtasamf_game_set_animations[391] = {
    {"std_walk", 0},
    {"std_run", 1},
    {"std_runfast", 2},
    {"std_idle", 3},
    {"std_roadcross", 4},
    {"std_startwalk", 5},
    {"std_runstop1", 6},
    {"std_runstop2", 7},
    {"std_idle_cam", 8},
    {"std_idle_hbhb", 9},
    {"std_idle_tired", 10},
    {"std_idle_biggun", 11},
    {"std_chat", 12},
    {"std_hailtaxi", 13},
    {"std_idle_swim", 14},
    {"std_ko_front", 15},
    {"std_ko_left", 16},
    {"std_ko_back", 17},
    {"std_ko_right", 18},
    {"std_ko_shot_face", 19},
    {"std_ko_shot_stomach", 20},
    {"std_choking_gas", 21},
    {"std_spinforward_left", 22},
    {"std_spinforward_right", 23},
    {"std_highimpact_front", 24},
    {"std_highimpact_left", 25},
    {"std_highimpact_back", 26},
    {"std_highimpact_right", 27},
    {"std_hitbygun_front", 28},
    {"std_hitbygun_left", 29},
    {"std_hitbygun_back", 30},
    {"std_hitbygun_right", 31},
    {"std_hit_front", 32},
    {"std_hit_left", 33},
    {"std_hit_back", 34},
    {"std_hit_right", 35},
    {"std_hit_floor", 36},
    {"std_hit_walk", 37},
    {"std_hit_wall", 38},
    {"std_hit_floor_front", 39},
    {"std_hit_behind", 40},
    {"std_melee_fwd", 41},
    {"std_melee_left", 42},
    {"std_melee_back", 43},
    {"std_melee_right", 44},
    {"std_fight_shuffle_f", 45},
    {"std_fight_shuffle_b", 46},
    {"std_fight_2idle", 47},
    {"std_detonate", 48},
    {"std_weapon_stance", 49},
    {"std_weapon_fwd", 50},
    {"std_weapon_left", 51},
    {"std_weapon_back", 52},
    {"std_weapon_right", 53},
    {"std_weapon_2idle", 54},
    {"std_weapon_crouch", 55},
    {"std_weapon_crouch_fwd", 56},
    {"std_weapon_crouch_left", 57},
    {"std_weapon_crouch_back", 58},
    {"std_weapon_crouch_right", 59},
    {"std_car_sit", 60},
    {"std_car_sit_lo", 61},
    {"std_car_sit_bad", 62},
    {"std_car_sit_pro", 63},
    {"std_car_sit_p", 64},
    {"std_car_sit_p_lo", 65},
    {"std_car_drive_left", 66},
    {"std_car_drive_right", 67},
    {"std_car_drive_left_lo", 68},
    {"std_car_drive_right_lo", 69},
    {"std_car_drive_left_bad", 70},
    {"std_car_drive_right_bad", 71},
    {"std_car_drive_left_pro", 72},
    {"std_car_drive_right_pro", 73},
    {"std_car_driveby_left", 74},
    {"std_car_driveby_right", 75},
    {"std_car_driveby_left_lo", 76},
    {"std_car_driveby_right_lo", 77},
    {"std_car_lookbehind", 78},
    {"std_car_lookbehind_bad", 79},
    {"std_car_lookbehind_pro", 80},
    {"std_boat_drive", 81},
    {"std_boat_drive_left", 82},
    {"std_boat_drive_right", 83},
    {"std_boat_lookbehind", 84},
    {"std_car_drive_left_slow", 85},
    {"std_car_drive_right_slow", 86},
    {"std_car_drive_left_bad_slow", 87},
    {"std_car_drive_right_bad_slow", 88},
    {"std_car_drive_left_pro_slow", 89},
    {"std_car_drive_right_pro_slow", 90},
    {"std_car_sit_truck", 91},
    {"std_car_drive_left_truck", 92},
    {"std_car_drive_right_truck", 93},
    {"std_car_lookbehind_truck", 94},
    {"std_car_sit_kart", 95},
    {"std_car_drive_left_kart", 96},
    {"std_car_drive_right_kart", 97},
    {"std_car_lookbehind_kart", 98},
    {"std_bike_pickup_lhs", 99},
    {"std_bike_pickup_rhs", 100},
    {"std_bike_pullup_lhs", 101},
    {"std_bike_pullup_rhs", 102},
    {"std_bike_elbow_lhs", 103},
    {"std_bike_elbow_rhs", 104},
    {"std_bike_falloff", 105},
    {"std_bike_fallback", 106},
    {"std_car_hookertalk", 107},
    {"std_crawlout_lhs", 108},
    {"std_crawlout_rhs", 109},
    {"std_rollout_lhs", 110},
    {"std_rollout_rhs", 111},
    {"std_get_up", 112},
    {"std_get_up_left", 113},
    {"std_get_up_right", 114},
    {"std_get_up_front", 115},
    {"std_jump_launch", 116},
    {"std_jump_launch_r", 117},
    {"std_jump_glide", 118},
    {"std_jump_land", 119},
    {"std_fall", 120},
    {"std_fall_glide", 121},
    {"std_fall_land", 122},
    {"std_fall_collapse", 123},
    {"std_fall_onback", 124},
    {"std_fall_onfront", 125},
    {"std_evade_step", 126},
    {"std_evade_dive", 127},
    {"std_climb_grab", 128},
    {"std_climb_idle", 129},
    {"std_climb_pullup", 130},
    {"std_climb_standup", 131},
    {"std_climb_standfinish", 132},
    {"std_climb_vaultover", 133},
    {"std_climb_vaultfinish", 134},
    {"std_xpress_scratch", 135},
    {"std_turn180", 136},
    {"std_turn_l", 137},
    {"std_turn_r", 138},
    {"std_arrest", 139},
    {"std_drown", 140},
    {"std_duck_cower", 141},
    {"std_handsup", 142},
    {"std_handscower", 143},
    {"std_partial_fucku", 144},
    {"std_phone_in", 145},
    {"std_phone_out", 146},
    {"std_phone_talk", 147},
    {"std_seat_down", 148},
    {"std_seat_up", 149},
    {"std_seat_idle", 150},
    {"std_atm", 151},
    {"std_abseil", 152},
    {"std_opendoor", 153},
    {"std_facial_surprisepanic", 154},
    {"std_facial_surprisemild", 155},
    {"std_facial_curiosity", 156},
    {"std_facial_anger", 157},
    {"std_facial_happiness", 158},
    {"std_facial_sadness", 159},
    {"std_facial_talking", 160},
    {"std_facial_chewing", 161},
    {"drive_relaxed_tap_l", 162},
    {"drive_relaxed_tap_r", 163},
    {"std_shove", 164},
    {"std_look", 165},
    {"std_endchat1", 166},
    {"std_endchat2", 167},
    {"std_endchat3", 168},
    {"std_car_smoking", 169},
    {"std_car_smoking_pass", 170},
    {"std_dam_arml_b", 171},
    {"std_dam_arml_f", 172},
    {"std_dam_arml_l", 173},
    {"std_dam_armr_b", 174},
    {"std_dam_armr_f", 175},
    {"std_dam_armr_r", 176},
    {"std_dam_legl_b", 177},
    {"std_dam_legl_f", 178},
    {"std_dam_legl_l", 179},
    {"std_dam_legr_b", 180},
    {"std_dam_legr_f", 181},
    {"std_dam_legr_r", 182},
    {"std_dam_stomach_b", 183},
    {"std_dam_stomach_f", 184},
    {"std_dam_stomach_l", 185},
    {"std_dam_stomach_r", 186},
    {"std_dead_in_car_lhs", 187},
    {"std_dead_in_car_rhs", 188},
    {"std_car_radio", 189},
    {"std_gang_weapon_idle", 190},
    {"std_num", 191},
    {"door_openleft", 192},
    {"door_openright", 193},
    {"bike_ride", 194},
    {"bike_ready", 195},
    {"bike_left", 196},
    {"bike_right", 197},
    {"bike_leanb", 198},
    {"bike_leanf", 199},
    {"bike_walkback", 200},
    {"bike_hit", 201},
    {"bike_driveby_lhs", 202},
    {"bike_driveby_rhs", 203},
    {"bike_driveby_forward", 204},
    {"bike_ride_p", 205},
    {"bike_bunnyhop", 206},
    {"bike_pedal", 207},
    {"bike_sprint", 208},
    {"attack_1", 209},
    {"attack_2", 210},
    {"attack_extra1", 211},
    {"attack_extra2", 212},
    {"attack_3", 213},
    {"melee_attack_1", 214},
    {"melee_attack_2", 215},
    {"melee_attack_3", 216},
    {"melee_ground", 217},
    {"melee_running", 218},
    {"melee_hit_1", 219},
    {"melee_hit_2", 220},
    {"melee_hit_3", 221},
    {"melee_block", 222},
    {"melee_idle", 223},
    {"weapon_attack", 224},
    {"weapon_attack_crouch", 225},
    {"weapon_reload", 226},
    {"weapon_reload_crouch", 227},
    {"weapon_throw_start", 228},
    {"weapon_throw_lo", 229},
    {"weapon_throw_hi", 230},
    {"gangdb_window_lhs", 231},
    {"gangdb_roof_lhs", 232},
    {"gangdb_fwd_lhs", 233},
    {"gangdb_bak_lhs", 234},
    {"gangdb_window_rhs", 235},
    {"gangdb_roof_rhs", 236},
    {"gangdb_fwd_rhs", 237},
    {"gangdb_bak_rhs", 238},
    {"beach_lie_male_1", 239},
    {"beach_lie_male_2", 240},
    {"beach_lie_female_1", 241},
    {"beach_lie_female_2", 242},
    {"beach_lie_female_3", 243},
    {"sunbathe_down_male_1", 244},
    {"sunbathe_down_male_2", 245},
    {"sunbathe_down_female_1", 246},
    {"sunbathe_down_female_2", 247},
    {"sunbathe_down_female_3", 248},
    {"sunbathe_up_male_1", 249},
    {"sunbathe_up_male_2", 250},
    {"sunbathe_up_female_1", 251},
    {"sunbathe_up_female_2", 252},
    {"sunbathe_up_female_3", 253},
    {"sunbathe_idlea_male_1", 254},
    {"sunbathe_idleb_male_1", 255},
    {"sunbathe_idlec_male_1", 256},
    {"sunbathe_idlea_female_1", 257},
    {"sunbathe_idleb_female_1", 258},
    {"sunbathe_idlec_female_1", 259},
    {"medic_cpr", 260},
    {"player_idle1", 261},
    {"player_idle2", 262},
    {"player_idle3", 263},
    {"player_idle4", 264},
    {"riot_angry", 265},
    {"riot_angry_b", 266},
    {"riot_chant", 267},
    {"riot_punches", 268},
    {"riot_shout", 269},
    {"riot_challenge", 270},
    {"riot_fuckyou", 271},
    {"strip_a", 272},
    {"strip_b", 273},
    {"strip_c", 274},
    {"strip_d", 275},
    {"strip_e", 276},
    {"strip_f", 277},
    {"strip_g", 278},
    {"gang_talk_a", 279},
    {"gang_talk_b", 280},
    {"gang_talk_c", 281},
    {"gang_talk_d", 282},
    {"gang_talk_e", 283},
    {"gang_talk_f", 284},
    {"gang_talk_g", 285},
    {"gang_talk_h", 286},
    {"gang_drugs_deal", 287},
    {"gang_drugs_buy", 288},
    {"gang_greet_a", 289},
    {"gang_greet_b", 290},
    {"gang_greet_ca", 291},
    {"gang_greet_cb", 292},
    {"gang_greet_d", 293},
    {"gang_greet_e", 294},
    {"gang_greet_f", 295},
    {"gang_shake_car", 296},
    {"gang_barge_car", 297},
    {"gang_kick_car", 298},
    {"gang_drink", 299},
    {"gang_smoke", 300},
    {"gang_drink_fat", 301},
    {"gang_smoke_fat", 302},
    {"gang_carlean_in", 303},
    {"gang_carlean_loop", 304},
    {"gang_carlean_out", 305},
    {"gang_join_yes", 306},
    {"gang_join_no", 307},
    {"attr_seatstep_down", 308},
    {"attr_seatstep_up", 309},
    {"attr_seatstep_idle", 310},
    {"swim_breast", 311},
    {"swim_crawl", 312},
    {"swim_dive", 313},
    {"swim_uwater", 314},
    {"swim_uwater_idle", 315},
    {"swim_jump", 316},
    {"carry_pickup", 317},
    {"carry_hold", 318},
    {"carry_putdown", 319},
    {"handsignal1", 320},
    {"handsignal2", 321},
    {"handsignal3", 322},
    {"handsignal4", 323},
    {"handsignal5", 324},
    {"int_shop_shelf", 325},
    {"int_shop_pay", 326},
    {"int_shop_serve", 327},
    {"int_office_desk_in", 328},
    {"int_office_desk_out", 329},
    {"int_office_desk_idleloop", 330},
    {"int_office_desk_typeloop", 331},
    {"int_office_desk_boredloop", 332},
    {"int_office_desk_crash", 333},
    {"int_office_desk_drink", 334},
    {"int_office_desk_read", 335},
    {"int_office_desk_watch", 336},
    {"int_bedrm_bed_in_l", 337},
    {"int_bedrm_bed_loop_l", 338},
    {"int_bedrm_bed_out_l", 339},
    {"int_bedrm_bed_in_r", 340},
    {"int_bedrm_bed_loop_r", 341},
    {"int_bedrm_bed_out_r", 342},
    {"int_lounge_chair_in", 343},
    {"int_lounge_chair_out", 344},
    {"int_lounge_chair_loop", 345},
    {"int_kitchen_sink", 346},
    {"stealth_ready", 347},
    {"stealth_attack", 348},
    {"stealth_hit_part1", 349},
    {"stealth_hit_part2", 350},
    {"veh_align_lhs", 351},
    {"veh_align_rhs", 352},
    {"veh_alignhi_lhs", 353},
    {"veh_alignhi_rhs", 354},
    {"veh_open_outside_front_lhs", 355},
    {"veh_open_outside_front_rhs", 356},
    {"veh_open_outside_rear_lhs", 357},
    {"veh_open_outside_rear_rhs", 358},
    {"veh_getin_front_lhs", 359},
    {"veh_getin_front_rhs", 360},
    {"veh_getin_rear_lhs", 361},
    {"veh_getin_rear_rhs", 362},
    {"veh_getin_window", 363},
    {"veh_pullout_lhs", 364},
    {"veh_pullout_rhs", 365},
    {"veh_pullout_window", 366},
    {"veh_close_inside_front_lhs", 367},
    {"veh_close_inside_front_rhs", 368},
    {"veh_close_inside_rear_lhs", 369},
    {"veh_close_inside_rear_rhs", 370},
    {"veh_shuffle_lhs", 371},
    {"veh_shuffle_rhs", 372},
    {"veh_getout_front_lhs", 373},
    {"veh_getout_front_rhs", 374},
    {"veh_getout_rear_lhs", 375},
    {"veh_getout_rear_rhs", 376},
    {"veh_getout_window", 377},
    {"veh_jacked_lhs", 378},
    {"veh_jacked_rhs", 379},
    {"veh_close_outside_front_lhs", 380},
    {"veh_close_outside_front_rhs", 381},
    {"veh_close_outside_rear_lhs", 382},
    {"veh_close_outside_rear_rhs", 383},
    {"veh_jumpout_lhs", 384},
    {"veh_jumpout_rhs", 385},
    {"veh_close_door_rolling", 386},
    {"veh_fall_out_lhs", 387},
    {"veh_fall_out_rhs", 388},
    {"veh_open_outside_locked_lhs", 389},
    {"veh_open_outside_locked_rhs", 390},
};

/* anim_groups: animation groups */
#define GTASAMF_GAME_ANIM_GROUPS_STD_PED (0) /* ANIM_STD_PED */
#define GTASAMF_GAME_ANIM_GROUPS_STD_DOOR (1) /* ANIM_STD_DOOR */
#define GTASAMF_GAME_ANIM_GROUPS_BIKE_PED (2) /* ANIM_BIKE_PED */
#define GTASAMF_GAME_ANIM_GROUPS_BIKEV_PED (3) /* ANIM_BIKEV_PED */
#define GTASAMF_GAME_ANIM_GROUPS_BIKEH_PED (4) /* ANIM_BIKEH_PED */
#define GTASAMF_GAME_ANIM_GROUPS_BIKED_PED (5) /* ANIM_BIKED_PED */
#define GTASAMF_GAME_ANIM_GROUPS_BIKEW_PED (6) /* ANIM_BIKEW_PED */
#define GTASAMF_GAME_ANIM_GROUPS_BMX_PED (7) /* ANIM_BMX_PED */
#define GTASAMF_GAME_ANIM_GROUPS_MTB_PED (8) /* ANIM_MTB_PED */
#define GTASAMF_GAME_ANIM_GROUPS_CHOPPA_PED (9) /* ANIM_CHOPPA_PED */
#define GTASAMF_GAME_ANIM_GROUPS_QUAD_PED (10) /* ANIM_QUAD_PED */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_PYTHON (11) /* ANIM_ATTACK_PYTHON */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_PYTHON_POOR (12) /* ANIM_ATTACK_PYTHON_POOR */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_COLT45 (13) /* ANIM_ATTACK_COLT45 */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_COLT45_COP (14) /* ANIM_ATTACK_COLT45_COP */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_COLT45_PRO (15) /* ANIM_ATTACK_COLT45_PRO */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_SAWNOFF (16) /* ANIM_ATTACK_SAWNOFF */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_SAWNOFF_PRO (17) /* ANIM_ATTACK_SAWNOFF_PRO */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_SILENCED (18) /* ANIM_ATTACK_SILENCED */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_SHOTGUN (19) /* ANIM_ATTACK_SHOTGUN */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_SHOTGUN_POOR (20) /* ANIM_ATTACK_SHOTGUN_POOR */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_BUDDYSGUN (21) /* ANIM_ATTACK_BUDDYSGUN */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_BUDDY_POOR (22) /* ANIM_ATTACK_BUDDY_POOR */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_UZI (23) /* ANIM_ATTACK_UZI */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_UZI_POOR (24) /* ANIM_ATTACK_UZI_POOR */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_RIFLE (25) /* ANIM_ATTACK_RIFLE */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_RIFLE_POOR (26) /* ANIM_ATTACK_RIFLE_POOR */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_SNIPER (27) /* ANIM_ATTACK_SNIPER */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_GRENADE (28) /* ANIM_ATTACK_GRENADE */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_FLAME (29) /* ANIM_ATTACK_FLAME */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_ROCKET (30) /* ANIM_ATTACK_ROCKET */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_SPRAYCAN (31) /* ANIM_ATTACK_SPRAYCAN */
#define GTASAMF_GAME_ANIM_GROUPS_ATTACK_GOGGLES (32) /* ANIM_ATTACK_GOGGLES */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_UNARMED_1 (33) /* ANIM_MELEE_UNARMED_1 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_UNARMED_2 (34) /* ANIM_MELEE_UNARMED_2 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_UNARMED_3 (35) /* ANIM_MELEE_UNARMED_3 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_UNARMED_4 (36) /* ANIM_MELEE_UNARMED_4 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_BBBAT_1 (37) /* ANIM_MELEE_BBBAT_1 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_GOLFCLUB_1 (38) /* ANIM_MELEE_GOLFCLUB_1 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_KNIFE_1 (39) /* ANIM_MELEE_KNIFE_1 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_SWORD_1 (40) /* ANIM_MELEE_SWORD_1 */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_DILDO (41) /* ANIM_MELEE_DILDO */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_FLOWERS (42) /* ANIM_MELEE_FLOWERS */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_CHAINSAW (43) /* ANIM_MELEE_CHAINSAW */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_KICK_STD (44) /* ANIM_MELEE_KICK_STD */
#define GTASAMF_GAME_ANIM_GROUPS_MELEE_PISTOLWHIP (45) /* ANIM_MELEE_PISTOLWHIP */
#define GTASAMF_GAME_ANIM_GROUPS_MEDIC_PED (46) /* ANIM_MEDIC_PED */
#define GTASAMF_GAME_ANIM_GROUPS_BEACH_PED (47) /* ANIM_BEACH_PED */
#define GTASAMF_GAME_ANIM_GROUPS_SUNBATHE_PED (48) /* ANIM_SUNBATHE_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_IDLES_PED (49) /* ANIM_PLAYER_IDLES_PED */
#define GTASAMF_GAME_ANIM_GROUPS_RIOT_PED (50) /* ANIM_RIOT_PED */
#define GTASAMF_GAME_ANIM_GROUPS_STRIPPER_PED (51) /* ANIM_STRIPPER_PED */
#define GTASAMF_GAME_ANIM_GROUPS_GANG_PED (52) /* ANIM_GANG_PED */
#define GTASAMF_GAME_ANIM_GROUPS_ATTR_PED (53) /* ANIM_ATTR_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_PED (54) /* ANIM_PLAYER_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_FAT_PED (55) /* ANIM_PLAYER_FAT_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_MUSCLE_PED (56) /* ANIM_PLAYER_MUSCLE_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_ROCKET_PED (57) /* ANIM_PLAYER_ROCKET_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_FAT_ROCKET_PED (58) /* ANIM_PLAYER_FAT_ROCKET_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_MUSCLE_ROCKET_PED (59) /* ANIM_PLAYER_MUSCLE_ROCKET_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_2ARMED_PED (60) /* ANIM_PLAYER_2ARMED_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_FAT_2ARMED_PED (61) /* ANIM_PLAYER_FAT_2ARMED_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_MUSCLE_2ARMED_PED (62) /* ANIM_PLAYER_MUSCLE_2ARMED_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_BBBAT_PED (63) /* ANIM_PLAYER_BBBAT_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_FAT_BBBAT_PED (64) /* ANIM_PLAYER_FAT_BBBAT_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_MUSCLE_BBBAT_PED (65) /* ANIM_PLAYER_MUSCLE_BBBAT_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_CHAINSAW_PED (66) /* ANIM_PLAYER_CHAINSAW_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_FAT_CHAINSAW_PED (67) /* ANIM_PLAYER_FAT_CHAINSAW_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_MUSCLE_CHAINSAW_PED (68) /* ANIM_PLAYER_MUSCLE_CHAINSAW_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_SNEAK_PED (69) /* ANIM_PLAYER_SNEAK_PED */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_JETPACK_PED (70) /* ANIM_PLAYER_JETPACK_PED */
#define GTASAMF_GAME_ANIM_GROUPS_SWIM_PED (71) /* ANIM_SWIM_PED */
#define GTASAMF_GAME_ANIM_GROUPS_GANG_DRIVEBY (72) /* ANIM_GANG_DRIVEBY */
#define GTASAMF_GAME_ANIM_GROUPS_BIKE_DRIVEBY (73) /* ANIM_BIKE_DRIVEBY */
#define GTASAMF_GAME_ANIM_GROUPS_COP_DRIVEBY (74) /* ANIM_COP_DRIVEBY */
#define GTASAMF_GAME_ANIM_GROUPS_QUAD_DRIVEBY (75) /* ANIM_QUAD_DRIVEBY */
#define GTASAMF_GAME_ANIM_GROUPS_PLAYER_FAT_TIRED_PED (76) /* ANIM_PLAYER_FAT_TIRED_PED */
#define GTASAMF_GAME_ANIM_GROUPS_HANDSIGNAL_PED (77) /* ANIM_HANDSIGNAL_PED */
#define GTASAMF_GAME_ANIM_GROUPS_HANDSIGNAL_PEDL (78) /* ANIM_HANDSIGNAL_PEDL */
#define GTASAMF_GAME_ANIM_GROUPS_HANDSIGNAL_LHAND (79) /* ANIM_HANDSIGNAL_LHAND */
#define GTASAMF_GAME_ANIM_GROUPS_HANDSIGNAL_RHAND (80) /* ANIM_HANDSIGNAL_RHAND */
#define GTASAMF_GAME_ANIM_GROUPS_CARRY_BOX (81) /* ANIM_CARRY_BOX */
#define GTASAMF_GAME_ANIM_GROUPS_CARRY_BOX_05 (82) /* ANIM_CARRY_BOX_05 */
#define GTASAMF_GAME_ANIM_GROUPS_CARRY_BOX_105 (83) /* ANIM_CARRY_BOX_105 */
#define GTASAMF_GAME_ANIM_GROUPS_INT_HOUSE_PED (84) /* ANIM_INT_HOUSE_PED */
#define GTASAMF_GAME_ANIM_GROUPS_INT_OFFICE_PED (85) /* ANIM_INT_OFFICE_PED */
#define GTASAMF_GAME_ANIM_GROUPS_INT_SHOP_PED (86) /* ANIM_INT_SHOP_PED */
#define GTASAMF_GAME_ANIM_GROUPS_STEALTH_KNIFE (87) /* ANIM_STEALTH_KNIFE */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_STD (88) /* ANIM_VEH_STD */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_LOW (89) /* ANIM_VEH_LOW */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_TRK (90) /* ANIM_VEH_TRK */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKESTD (91) /* ANIM_VEH_BIKESTD */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKESPORT (92) /* ANIM_VEH_BIKESPORT */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKEVESPA (93) /* ANIM_VEH_BIKEVESPA */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKEHARLEY (94) /* ANIM_VEH_BIKEHARLEY */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKEDIRT (95) /* ANIM_VEH_BIKEDIRT */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKEWAYF (96) /* ANIM_VEH_BIKEWAYF */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKEBMX (97) /* ANIM_VEH_BIKEBMX */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKEMTB (98) /* ANIM_VEH_BIKEMTB */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKECHOPPA (99) /* ANIM_VEH_BIKECHOPPA */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BIKEQUAD (100) /* ANIM_VEH_BIKEQUAD */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_VAN (101) /* ANIM_VEH_VAN */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_RUSTLER (102) /* ANIM_VEH_RUSTLER */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_COACH (103) /* ANIM_VEH_COACH */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BUS (104) /* ANIM_VEH_BUS */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_DOZER (105) /* ANIM_VEH_DOZER */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_KART (106) /* ANIM_VEH_KART */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_CONVERTIBLE (107) /* ANIM_VEH_CONVERTIBLE */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_MTRUCK (108) /* ANIM_VEH_MTRUCK */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_TRAINCARRIAGE (109) /* ANIM_VEH_TRAINCARRIAGE */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_STD_HIGH (110) /* ANIM_VEH_STD_HIGH */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_STD_VORTEX (111) /* ANIM_VEH_STD_VORTEX */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_TANK (112) /* ANIM_VEH_TANK */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_BFINJ (113) /* ANIM_VEH_BFINJ */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_LEAR (114) /* ANIM_VEH_LEAR */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_HARRIER (115) /* ANIM_VEH_HARRIER */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_STD_UPRIGHT (116) /* ANIM_VEH_STD_UPRIGHT */
#define GTASAMF_GAME_ANIM_GROUPS_VEH_NEVADA (117) /* ANIM_VEH_NEVADA */
#define GTASAMF_GAME_ANIM_GROUPS_NUM_ASSOCGROUPS (118) /* ANIM_NUM_ASSOCGROUPS */
#define GTASAMF_GAME_SET_ANIM_GROUPS_COUNT 119
static const gtasamf_game_entry gtasamf_game_set_anim_groups[119] = {
    {"std_ped", 0},
    {"std_door", 1},
    {"bike_ped", 2},
    {"bikev_ped", 3},
    {"bikeh_ped", 4},
    {"biked_ped", 5},
    {"bikew_ped", 6},
    {"bmx_ped", 7},
    {"mtb_ped", 8},
    {"choppa_ped", 9},
    {"quad_ped", 10},
    {"attack_python", 11},
    {"attack_python_poor", 12},
    {"attack_colt45", 13},
    {"attack_colt45_cop", 14},
    {"attack_colt45_pro", 15},
    {"attack_sawnoff", 16},
    {"attack_sawnoff_pro", 17},
    {"attack_silenced", 18},
    {"attack_shotgun", 19},
    {"attack_shotgun_poor", 20},
    {"attack_buddysgun", 21},
    {"attack_buddy_poor", 22},
    {"attack_uzi", 23},
    {"attack_uzi_poor", 24},
    {"attack_rifle", 25},
    {"attack_rifle_poor", 26},
    {"attack_sniper", 27},
    {"attack_grenade", 28},
    {"attack_flame", 29},
    {"attack_rocket", 30},
    {"attack_spraycan", 31},
    {"attack_goggles", 32},
    {"melee_unarmed_1", 33},
    {"melee_unarmed_2", 34},
    {"melee_unarmed_3", 35},
    {"melee_unarmed_4", 36},
    {"melee_bbbat_1", 37},
    {"melee_golfclub_1", 38},
    {"melee_knife_1", 39},
    {"melee_sword_1", 40},
    {"melee_dildo", 41},
    {"melee_flowers", 42},
    {"melee_chainsaw", 43},
    {"melee_kick_std", 44},
    {"melee_pistolwhip", 45},
    {"medic_ped", 46},
    {"beach_ped", 47},
    {"sunbathe_ped", 48},
    {"player_idles_ped", 49},
    {"riot_ped", 50},
    {"stripper_ped", 51},
    {"gang_ped", 52},
    {"attr_ped", 53},
    {"player_ped", 54},
    {"player_fat_ped", 55},
    {"player_muscle_ped", 56},
    {"player_rocket_ped", 57},
    {"player_fat_rocket_ped", 58},
    {"player_muscle_rocket_ped", 59},
    {"player_2armed_ped", 60},
    {"player_fat_2armed_ped", 61},
    {"player_muscle_2armed_ped", 62},
    {"player_bbbat_ped", 63},
    {"player_fat_bbbat_ped", 64},
    {"player_muscle_bbbat_ped", 65},
    {"player_chainsaw_ped", 66},
    {"player_fat_chainsaw_ped", 67},
    {"player_muscle_chainsaw_ped", 68},
    {"player_sneak_ped", 69},
    {"player_jetpack_ped", 70},
    {"swim_ped", 71},
    {"gang_driveby", 72},
    {"bike_driveby", 73},
    {"cop_driveby", 74},
    {"quad_driveby", 75},
    {"player_fat_tired_ped", 76},
    {"handsignal_ped", 77},
    {"handsignal_pedl", 78},
    {"handsignal_lhand", 79},
    {"handsignal_rhand", 80},
    {"carry_box", 81},
    {"carry_box_05", 82},
    {"carry_box_105", 83},
    {"int_house_ped", 84},
    {"int_office_ped", 85},
    {"int_shop_ped", 86},
    {"stealth_knife", 87},
    {"veh_std", 88},
    {"veh_low", 89},
    {"veh_trk", 90},
    {"veh_bikestd", 91},
    {"veh_bikesport", 92},
    {"veh_bikevespa", 93},
    {"veh_bikeharley", 94},
    {"veh_bikedirt", 95},
    {"veh_bikewayf", 96},
    {"veh_bikebmx", 97},
    {"veh_bikemtb", 98},
    {"veh_bikechoppa", 99},
    {"veh_bikequad", 100},
    {"veh_van", 101},
    {"veh_rustler", 102},
    {"veh_coach", 103},
    {"veh_bus", 104},
    {"veh_dozer", 105},
    {"veh_kart", 106},
    {"veh_convertible", 107},
    {"veh_mtruck", 108},
    {"veh_traincarriage", 109},
    {"veh_std_high", 110},
    {"veh_std_vortex", 111},
    {"veh_tank", 112},
    {"veh_bfinj", 113},
    {"veh_lear", 114},
    {"veh_harrier", 115},
    {"veh_std_upright", 116},
    {"veh_nevada", 117},
    {"num_assocgroups", 118},
};

#ifdef __cplusplus
#ifndef GTASAMF_GAME_CPP_DEFINED
#define GTASAMF_GAME_CPP_DEFINED
namespace gtasamf::game {
using entry = ::gtasamf_game_entry;
/// The first name a set gives a value, or nullptr.
template <decltype(sizeof(0)) N>
constexpr const char* name(const entry (&set)[N], int32_t value)
{
    for (const entry& e : set)
        if (e.value == value) return e.name;
    return nullptr;
}
} // namespace gtasamf::game
#endif

/// weapon types, as the game's weapon.dat and its scripts number them
namespace gtasamf::game::weapon_types {
inline constexpr int32_t unarmed = 0; ///< WEAPONTYPE_UNARMED
inline constexpr int32_t brassknuckle = 1; ///< WEAPONTYPE_BRASSKNUCKLE
inline constexpr int32_t golfclub = 2; ///< WEAPONTYPE_GOLFCLUB
inline constexpr int32_t nightstick = 3; ///< WEAPONTYPE_NIGHTSTICK
inline constexpr int32_t knife = 4; ///< WEAPONTYPE_KNIFE
inline constexpr int32_t baseballbat = 5; ///< WEAPONTYPE_BASEBALLBAT
inline constexpr int32_t shovel = 6; ///< WEAPONTYPE_SHOVEL
inline constexpr int32_t pool_cue = 7; ///< WEAPONTYPE_POOL_CUE
inline constexpr int32_t katana = 8; ///< WEAPONTYPE_KATANA
inline constexpr int32_t chainsaw = 9; ///< WEAPONTYPE_CHAINSAW
inline constexpr int32_t dildo1 = 10; ///< WEAPONTYPE_DILDO1
inline constexpr int32_t dildo2 = 11; ///< WEAPONTYPE_DILDO2
inline constexpr int32_t vibe1 = 12; ///< WEAPONTYPE_VIBE1
inline constexpr int32_t vibe2 = 13; ///< WEAPONTYPE_VIBE2
inline constexpr int32_t flowers = 14; ///< WEAPONTYPE_FLOWERS
inline constexpr int32_t cane = 15; ///< WEAPONTYPE_CANE
inline constexpr int32_t grenade = 16; ///< WEAPONTYPE_GRENADE
inline constexpr int32_t teargas = 17; ///< WEAPONTYPE_TEARGAS
inline constexpr int32_t molotov = 18; ///< WEAPONTYPE_MOLOTOV
inline constexpr int32_t rocket = 19; ///< WEAPONTYPE_ROCKET
inline constexpr int32_t rocket_hs = 20; ///< WEAPONTYPE_ROCKET_HS
inline constexpr int32_t freefall_bomb = 21; ///< WEAPONTYPE_FREEFALL_BOMB
inline constexpr int32_t pistol = 22; ///< WEAPONTYPE_PISTOL
inline constexpr int32_t pistol_silenced = 23; ///< WEAPONTYPE_PISTOL_SILENCED
inline constexpr int32_t desert_eagle = 24; ///< WEAPONTYPE_DESERT_EAGLE
inline constexpr int32_t shotgun = 25; ///< WEAPONTYPE_SHOTGUN
inline constexpr int32_t sawnoff_shotgun = 26; ///< WEAPONTYPE_SAWNOFF_SHOTGUN
inline constexpr int32_t spas12_shotgun = 27; ///< WEAPONTYPE_SPAS12_SHOTGUN
inline constexpr int32_t micro_uzi = 28; ///< WEAPONTYPE_MICRO_UZI
inline constexpr int32_t mp5 = 29; ///< WEAPONTYPE_MP5
inline constexpr int32_t ak47 = 30; ///< WEAPONTYPE_AK47
inline constexpr int32_t m4 = 31; ///< WEAPONTYPE_M4
inline constexpr int32_t tec9 = 32; ///< WEAPONTYPE_TEC9
inline constexpr int32_t countryrifle = 33; ///< WEAPONTYPE_COUNTRYRIFLE
inline constexpr int32_t sniperrifle = 34; ///< WEAPONTYPE_SNIPERRIFLE
inline constexpr int32_t rocketlauncher = 35; ///< WEAPONTYPE_ROCKETLAUNCHER
inline constexpr int32_t rocketlauncher_hs = 36; ///< WEAPONTYPE_ROCKETLAUNCHER_HS
inline constexpr int32_t flamethrower = 37; ///< WEAPONTYPE_FLAMETHROWER
inline constexpr int32_t minigun = 38; ///< WEAPONTYPE_MINIGUN
inline constexpr int32_t remote_satchel_charge = 39; ///< WEAPONTYPE_REMOTE_SATCHEL_CHARGE
inline constexpr int32_t detonator = 40; ///< WEAPONTYPE_DETONATOR
inline constexpr int32_t spraycan = 41; ///< WEAPONTYPE_SPRAYCAN
inline constexpr int32_t extinguisher = 42; ///< WEAPONTYPE_EXTINGUISHER
inline constexpr int32_t camera = 43; ///< WEAPONTYPE_CAMERA
inline constexpr int32_t nightvision = 44; ///< WEAPONTYPE_NIGHTVISION
inline constexpr int32_t infrared = 45; ///< WEAPONTYPE_INFRARED
inline constexpr int32_t parachute = 46; ///< WEAPONTYPE_PARACHUTE
inline constexpr int32_t last_weapontype = 47; ///< WEAPONTYPE_LAST_WEAPONTYPE
inline constexpr int32_t armour = 48; ///< WEAPONTYPE_ARMOUR
inline constexpr int32_t rammedbycar = 49; ///< WEAPONTYPE_RAMMEDBYCAR
inline constexpr int32_t runoverbycar = 50; ///< WEAPONTYPE_RUNOVERBYCAR
inline constexpr int32_t explosion = 51; ///< WEAPONTYPE_EXPLOSION
inline constexpr int32_t uzi_driveby = 52; ///< WEAPONTYPE_UZI_DRIVEBY
inline constexpr int32_t drowning = 53; ///< WEAPONTYPE_DROWNING
inline constexpr int32_t fall = 54; ///< WEAPONTYPE_FALL
inline constexpr int32_t unidentified = 55; ///< WEAPONTYPE_UNIDENTIFIED
inline constexpr int32_t anymelee = 56; ///< WEAPONTYPE_ANYMELEE
inline constexpr int32_t anyweapon = 57; ///< WEAPONTYPE_ANYWEAPON
inline constexpr int32_t flare = 58; ///< WEAPONTYPE_FLARE
} // namespace gtasamf::game::weapon_types
namespace gtasamf::game::sets {
inline constexpr const entry (&weapon_types)[59] = ::gtasamf_game_set_weapon_types;
}

/// the slots a ped carries weapons in
namespace gtasamf::game::weapon_slots {
inline constexpr int32_t unarmed = 0; ///< WEAPONSLOT_TYPE_UNARMED
inline constexpr int32_t melee = 1; ///< WEAPONSLOT_TYPE_MELEE
inline constexpr int32_t handgun = 2; ///< WEAPONSLOT_TYPE_HANDGUN
inline constexpr int32_t shotgun = 3; ///< WEAPONSLOT_TYPE_SHOTGUN
inline constexpr int32_t smg = 4; ///< WEAPONSLOT_TYPE_SMG
inline constexpr int32_t rifle = 5; ///< WEAPONSLOT_TYPE_RIFLE
inline constexpr int32_t sniper = 6; ///< WEAPONSLOT_TYPE_SNIPER
inline constexpr int32_t heavy = 7; ///< WEAPONSLOT_TYPE_HEAVY
inline constexpr int32_t thrown = 8; ///< WEAPONSLOT_TYPE_THROWN
inline constexpr int32_t special = 9; ///< WEAPONSLOT_TYPE_SPECIAL
inline constexpr int32_t gift = 10; ///< WEAPONSLOT_TYPE_GIFT
inline constexpr int32_t parachute = 11; ///< WEAPONSLOT_TYPE_PARACHUTE
inline constexpr int32_t weaponslop_type_detonator = 12; ///< WEAPONSLOP_TYPE_DETONATOR
} // namespace gtasamf::game::weapon_slots
namespace gtasamf::game::sets {
inline constexpr const entry (&weapon_slots)[13] = ::gtasamf_game_set_weapon_slots;
}

/// weapon skill levels
namespace gtasamf::game::weapon_skills {
inline constexpr int32_t poor = 0; ///< WEAPONSKILL_POOR
inline constexpr int32_t std = 1; ///< WEAPONSKILL_STD
inline constexpr int32_t pro = 2; ///< WEAPONSKILL_PRO
inline constexpr int32_t special = 3; ///< WEAPONSKILL_SPECIAL
inline constexpr int32_t max_number = 4; ///< WEAPONSKILL_MAX_NUMBER
} // namespace gtasamf::game::weapon_skills
namespace gtasamf::game::sets {
inline constexpr const entry (&weapon_skills)[5] = ::gtasamf_game_set_weapon_skills;
}

/// how a weapon fires
namespace gtasamf::game::fire_types {
inline constexpr int32_t melee = 0; ///< FIRETYPE_MELEE
inline constexpr int32_t instant_hit = 1; ///< FIRETYPE_INSTANT_HIT
inline constexpr int32_t projectile = 2; ///< FIRETYPE_PROJECTILE
inline constexpr int32_t area_effect = 3; ///< FIRETYPE_AREA_EFFECT
inline constexpr int32_t camera = 4; ///< FIRETYPE_CAMERA
inline constexpr int32_t use_ = 5; ///< FIRETYPE_USE
inline constexpr int32_t last_firetype = 6; ///< FIRETYPE_LAST_FIRETYPE
} // namespace gtasamf::game::fire_types
namespace gtasamf::game::sets {
inline constexpr const entry (&fire_types)[7] = ::gtasamf_game_set_fire_types;
}

/// a weapon's state (ready, firing, reloading...)
namespace gtasamf::game::weapon_states {
inline constexpr int32_t ready = 0; ///< WEAPONSTATE_READY
inline constexpr int32_t firing = 1; ///< WEAPONSTATE_FIRING
inline constexpr int32_t reloading = 2; ///< WEAPONSTATE_RELOADING
inline constexpr int32_t out_of_ammo = 3; ///< WEAPONSTATE_OUT_OF_AMMO
inline constexpr int32_t melee_madecontact = 4; ///< WEAPONSTATE_MELEE_MADECONTACT
} // namespace gtasamf::game::weapon_states
namespace gtasamf::game::sets {
inline constexpr const entry (&weapon_states)[5] = ::gtasamf_game_set_weapon_states;
}

/// explosion types
namespace gtasamf::game::explosion_types {
inline constexpr int32_t grenade = 0; ///< EXP_TYPE_GRENADE
inline constexpr int32_t molotov = 1; ///< EXP_TYPE_MOLOTOV
inline constexpr int32_t rocket = 2; ///< EXP_TYPE_ROCKET
inline constexpr int32_t rocket_weak = 3; ///< EXP_TYPE_ROCKET_WEAK
inline constexpr int32_t car = 4; ///< EXP_TYPE_CAR
inline constexpr int32_t car_quick = 5; ///< EXP_TYPE_CAR_QUICK
inline constexpr int32_t boat = 6; ///< EXP_TYPE_BOAT
inline constexpr int32_t heli = 7; ///< EXP_TYPE_HELI
inline constexpr int32_t mine = 8; ///< EXP_TYPE_MINE
inline constexpr int32_t object = 9; ///< EXP_TYPE_OBJECT
inline constexpr int32_t tank_grenade = 10; ///< EXP_TYPE_TANK_GRENADE
inline constexpr int32_t small = 11; ///< EXP_TYPE_SMALL
inline constexpr int32_t tiny = 12; ///< EXP_TYPE_TINY
inline constexpr int32_t exp_last_explosiontype = 13; ///< EXP_LAST_EXPLOSIONTYPE
} // namespace gtasamf::game::explosion_types
namespace gtasamf::game::sets {
inline constexpr const entry (&explosion_types)[14] = ::gtasamf_game_set_explosion_types;
}

/// ped types (the player, civilians, cops, the gangs: gang1 to gang10)
namespace gtasamf::game::ped_types {
inline constexpr int32_t player1 = 0; ///< PEDTYPE_PLAYER1
inline constexpr int32_t player2 = 1; ///< PEDTYPE_PLAYER2
inline constexpr int32_t player_network = 2; ///< PEDTYPE_PLAYER_NETWORK
inline constexpr int32_t player_unused = 3; ///< PEDTYPE_PLAYER_UNUSED
inline constexpr int32_t civmale = 4; ///< PEDTYPE_CIVMALE
inline constexpr int32_t civfemale = 5; ///< PEDTYPE_CIVFEMALE
inline constexpr int32_t cop = 6; ///< PEDTYPE_COP
inline constexpr int32_t gang1 = 7; ///< PEDTYPE_GANG1
inline constexpr int32_t gang2 = 8; ///< PEDTYPE_GANG2
inline constexpr int32_t gang3 = 9; ///< PEDTYPE_GANG3
inline constexpr int32_t gang4 = 10; ///< PEDTYPE_GANG4
inline constexpr int32_t gang5 = 11; ///< PEDTYPE_GANG5
inline constexpr int32_t gang6 = 12; ///< PEDTYPE_GANG6
inline constexpr int32_t gang7 = 13; ///< PEDTYPE_GANG7
inline constexpr int32_t gang8 = 14; ///< PEDTYPE_GANG8
inline constexpr int32_t gang9 = 15; ///< PEDTYPE_GANG9
inline constexpr int32_t gang10 = 16; ///< PEDTYPE_GANG10
inline constexpr int32_t dealer = 17; ///< PEDTYPE_DEALER
inline constexpr int32_t medic = 18; ///< PEDTYPE_MEDIC
inline constexpr int32_t fire = 19; ///< PEDTYPE_FIRE
inline constexpr int32_t criminal = 20; ///< PEDTYPE_CRIMINAL
inline constexpr int32_t bum = 21; ///< PEDTYPE_BUM
inline constexpr int32_t prostitute = 22; ///< PEDTYPE_PROSTITUTE
inline constexpr int32_t special = 23; ///< PEDTYPE_SPECIAL
inline constexpr int32_t mission1 = 24; ///< PEDTYPE_MISSION1
inline constexpr int32_t mission2 = 25; ///< PEDTYPE_MISSION2
inline constexpr int32_t mission3 = 26; ///< PEDTYPE_MISSION3
inline constexpr int32_t mission4 = 27; ///< PEDTYPE_MISSION4
inline constexpr int32_t mission5 = 28; ///< PEDTYPE_MISSION5
inline constexpr int32_t mission6 = 29; ///< PEDTYPE_MISSION6
inline constexpr int32_t mission7 = 30; ///< PEDTYPE_MISSION7
inline constexpr int32_t mission8 = 31; ///< PEDTYPE_MISSION8
inline constexpr int32_t last_pedtype = 32; ///< PEDTYPE_LAST_PEDTYPE
} // namespace gtasamf::game::ped_types
namespace gtasamf::game::sets {
inline constexpr const entry (&ped_types)[33] = ::gtasamf_game_set_ped_types;
}

/// the ped stat sets of pedstats.dat
namespace gtasamf::game::ped_stats {
inline constexpr int32_t player = 0; ///< PEDSTAT_PLAYER
inline constexpr int32_t cop = 1; ///< PEDSTAT_COP
inline constexpr int32_t medic = 2; ///< PEDSTAT_MEDIC
inline constexpr int32_t fire = 3; ///< PEDSTAT_FIRE
inline constexpr int32_t gang1 = 4; ///< PEDSTAT_GANG1
inline constexpr int32_t gang2 = 5; ///< PEDSTAT_GANG2
inline constexpr int32_t gang3 = 6; ///< PEDSTAT_GANG3
inline constexpr int32_t gang4 = 7; ///< PEDSTAT_GANG4
inline constexpr int32_t gang5 = 8; ///< PEDSTAT_GANG5
inline constexpr int32_t gang6 = 9; ///< PEDSTAT_GANG6
inline constexpr int32_t gang7 = 10; ///< PEDSTAT_GANG7
inline constexpr int32_t gang8 = 11; ///< PEDSTAT_GANG8
inline constexpr int32_t gang9 = 12; ///< PEDSTAT_GANG9
inline constexpr int32_t gang10 = 13; ///< PEDSTAT_GANG10
inline constexpr int32_t street_guy = 14; ///< PEDSTAT_STREET_GUY
inline constexpr int32_t suit_guy = 15; ///< PEDSTAT_SUIT_GUY
inline constexpr int32_t sensible_guy = 16; ///< PEDSTAT_SENSIBLE_GUY
inline constexpr int32_t geek_guy = 17; ///< PEDSTAT_GEEK_GUY
inline constexpr int32_t old_guy = 18; ///< PEDSTAT_OLD_GUY
inline constexpr int32_t tough_guy = 19; ///< PEDSTAT_TOUGH_GUY
inline constexpr int32_t street_girl = 20; ///< PEDSTAT_STREET_GIRL
inline constexpr int32_t suit_girl = 21; ///< PEDSTAT_SUIT_GIRL
inline constexpr int32_t sensible_girl = 22; ///< PEDSTAT_SENSIBLE_GIRL
inline constexpr int32_t geek_girl = 23; ///< PEDSTAT_GEEK_GIRL
inline constexpr int32_t old_girl = 24; ///< PEDSTAT_OLD_GIRL
inline constexpr int32_t tough_girl = 25; ///< PEDSTAT_TOUGH_GIRL
inline constexpr int32_t tramp_male = 26; ///< PEDSTAT_TRAMP_MALE
inline constexpr int32_t tramp_female = 27; ///< PEDSTAT_TRAMP_FEMALE
inline constexpr int32_t tourist = 28; ///< PEDSTAT_TOURIST
inline constexpr int32_t prostitute = 29; ///< PEDSTAT_PROSTITUTE
inline constexpr int32_t criminal = 30; ///< PEDSTAT_CRIMINAL
inline constexpr int32_t busker = 31; ///< PEDSTAT_BUSKER
inline constexpr int32_t taxidriver = 32; ///< PEDSTAT_TAXIDRIVER
inline constexpr int32_t psycho = 33; ///< PEDSTAT_PSYCHO
inline constexpr int32_t steward = 34; ///< PEDSTAT_STEWARD
inline constexpr int32_t sportsfan = 35; ///< PEDSTAT_SPORTSFAN
inline constexpr int32_t shopper = 36; ///< PEDSTAT_SHOPPER
inline constexpr int32_t oldshopper = 37; ///< PEDSTAT_OLDSHOPPER
inline constexpr int32_t beach_guy = 38; ///< PEDSTAT_BEACH_GUY
inline constexpr int32_t beach_girl = 39; ///< PEDSTAT_BEACH_GIRL
inline constexpr int32_t skater = 40; ///< PEDSTAT_SKATER
inline constexpr int32_t std_mission = 41; ///< PEDSTAT_STD_MISSION
inline constexpr int32_t coward = 42; ///< PEDSTAT_COWARD
inline constexpr int32_t num = 43; ///< PEDSTAT_NUM
} // namespace gtasamf::game::ped_stats
namespace gtasamf::game::sets {
inline constexpr const entry (&ped_stats)[44] = ::gtasamf_game_set_ped_stats;
}

/// how one ped type regards another
namespace gtasamf::game::acquaintances {
inline constexpr int32_t respect = 0; ///< ACQUAINTANCE_TYPE_PED_RESPECT
inline constexpr int32_t like = 1; ///< ACQUAINTANCE_TYPE_PED_LIKE
inline constexpr int32_t ignore = 2; ///< ACQUAINTANCE_TYPE_PED_IGNORE
inline constexpr int32_t dislike = 3; ///< ACQUAINTANCE_TYPE_PED_DISLIKE
inline constexpr int32_t hate = 4; ///< ACQUAINTANCE_TYPE_PED_HATE
inline constexpr int32_t max_num_acquaintance_types = 5; ///< MAX_NUM_ACQUAINTANCE_TYPES
} // namespace gtasamf::game::acquaintances
namespace gtasamf::game::sets {
inline constexpr const entry (&acquaintances)[6] = ::gtasamf_game_set_acquaintances;
}

/// kinds of cop
namespace gtasamf::game::cop_types {
inline constexpr int32_t normal = 0; ///< COPTYPE_NORMAL
inline constexpr int32_t motorcycle = 1; ///< COPTYPE_MOTORCYCLE
inline constexpr int32_t swat = 2; ///< COPTYPE_SWAT
inline constexpr int32_t heli_swat = 3; ///< COPTYPE_HELI_SWAT
inline constexpr int32_t fbi = 4; ///< COPTYPE_FBI
inline constexpr int32_t army = 5; ///< COPTYPE_ARMY
inline constexpr int32_t miamivice = 6; ///< COPTYPE_MIAMIVICE
inline constexpr int32_t rural = 7; ///< COPTYPE_RURAL
} // namespace gtasamf::game::cop_types
namespace gtasamf::game::sets {
inline constexpr const entry (&cop_types)[8] = ::gtasamf_game_set_cop_types;
}

/// what a ped is doing
namespace gtasamf::game::ped_states {
inline constexpr int32_t none = 0; ///< PED_NONE
inline constexpr int32_t idle = 1; ///< PED_IDLE
inline constexpr int32_t look_entity = 2; ///< PED_LOOK_ENTITY
inline constexpr int32_t look_heading = 3; ///< PED_LOOK_HEADING
inline constexpr int32_t wander_range = 4; ///< PED_WANDER_RANGE
inline constexpr int32_t wander_path = 5; ///< PED_WANDER_PATH
inline constexpr int32_t seek_position = 6; ///< PED_SEEK_POSITION
inline constexpr int32_t seek_entity = 7; ///< PED_SEEK_ENTITY
inline constexpr int32_t flee_position = 8; ///< PED_FLEE_POSITION
inline constexpr int32_t flee_entity = 9; ///< PED_FLEE_ENTITY
inline constexpr int32_t pursue = 10; ///< PED_PURSUE
inline constexpr int32_t follow_path = 11; ///< PED_FOLLOW_PATH
inline constexpr int32_t sniper_mode = 12; ///< PED_SNIPER_MODE
inline constexpr int32_t rocketlauncher_mode = 13; ///< PED_ROCKETLAUNCHER_MODE
inline constexpr int32_t dummy = 14; ///< PED_DUMMY
inline constexpr int32_t pause = 15; ///< PED_PAUSE
inline constexpr int32_t attack = 16; ///< PED_ATTACK
inline constexpr int32_t fight = 17; ///< PED_FIGHT
inline constexpr int32_t face_phone = 18; ///< PED_FACE_PHONE
inline constexpr int32_t make_phonecall = 19; ///< PED_MAKE_PHONECALL
inline constexpr int32_t chat = 20; ///< PED_CHAT
inline constexpr int32_t mug = 21; ///< PED_MUG
inline constexpr int32_t aimgun = 22; ///< PED_AIMGUN
inline constexpr int32_t ai_control = 23; ///< PED_AI_CONTROL
inline constexpr int32_t seek_car = 24; ///< PED_SEEK_CAR
inline constexpr int32_t seek_boat_position = 25; ///< PED_SEEK_BOAT_POSITION
inline constexpr int32_t follow_route = 26; ///< PED_FOLLOW_ROUTE
inline constexpr int32_t cpr = 27; ///< PED_CPR
inline constexpr int32_t solicit = 28; ///< PED_SOLICIT
inline constexpr int32_t buy_ice_cream = 29; ///< PED_BUY_ICE_CREAM
inline constexpr int32_t investigate_event = 30; ///< PED_INVESTIGATE_EVENT
inline constexpr int32_t evade_step = 31; ///< PED_EVADE_STEP
inline constexpr int32_t on_fire = 32; ///< PED_ON_FIRE
inline constexpr int32_t sunbathe = 33; ///< PED_SUNBATHE
inline constexpr int32_t flash = 34; ///< PED_FLASH
inline constexpr int32_t jog = 35; ///< PED_JOG
inline constexpr int32_t answer_mobile = 36; ///< PED_ANSWER_MOBILE
inline constexpr int32_t hang_out = 37; ///< PED_HANG_OUT
inline constexpr int32_t states_no_ai = 38; ///< PED_STATES_NO_AI
inline constexpr int32_t abseil_from_heli = 39; ///< PED_ABSEIL_FROM_HELI
inline constexpr int32_t sit = 40; ///< PED_SIT
inline constexpr int32_t jump = 41; ///< PED_JUMP
inline constexpr int32_t fall = 42; ///< PED_FALL
inline constexpr int32_t getup = 43; ///< PED_GETUP
inline constexpr int32_t stagger = 44; ///< PED_STAGGER
inline constexpr int32_t evade_dive = 45; ///< PED_EVADE_DIVE
inline constexpr int32_t states_can_shoot = 46; ///< PED_STATES_CAN_SHOOT
inline constexpr int32_t enter_train = 47; ///< PED_ENTER_TRAIN
inline constexpr int32_t exit_train = 48; ///< PED_EXIT_TRAIN
inline constexpr int32_t arrest_player = 49; ///< PED_ARREST_PLAYER
inline constexpr int32_t driving = 50; ///< PED_DRIVING
inline constexpr int32_t passenger = 51; ///< PED_PASSENGER
inline constexpr int32_t taxi_passenger = 52; ///< PED_TAXI_PASSENGER
inline constexpr int32_t open_door = 53; ///< PED_OPEN_DOOR
inline constexpr int32_t die = 54; ///< PED_DIE
inline constexpr int32_t dead = 55; ///< PED_DEAD
inline constexpr int32_t die_by_stealth = 56; ///< PED_DIE_BY_STEALTH
inline constexpr int32_t carjack = 57; ///< PED_CARJACK
inline constexpr int32_t dragged_from_car = 58; ///< PED_DRAGGED_FROM_CAR
inline constexpr int32_t enter_car = 59; ///< PED_ENTER_CAR
inline constexpr int32_t steal_car = 60; ///< PED_STEAL_CAR
inline constexpr int32_t exit_car = 61; ///< PED_EXIT_CAR
inline constexpr int32_t hands_up = 62; ///< PED_HANDS_UP
inline constexpr int32_t arrested = 63; ///< PED_ARRESTED
inline constexpr int32_t deploy_stinger = 64; ///< PED_DEPLOY_STINGER
inline constexpr int32_t num_states = 65; ///< PED_NUM_STATES
} // namespace gtasamf::game::ped_states
namespace gtasamf::game::sets {
inline constexpr const entry (&ped_states)[66] = ::gtasamf_game_set_ped_states;
}

/// how a ped is moving
namespace gtasamf::game::move_states {
inline constexpr int32_t none = 0; ///< PEDMOVE_NONE
inline constexpr int32_t still = 1; ///< PEDMOVE_STILL
inline constexpr int32_t turn_l = 2; ///< PEDMOVE_TURN_L
inline constexpr int32_t turn_r = 3; ///< PEDMOVE_TURN_R
inline constexpr int32_t walk = 4; ///< PEDMOVE_WALK
inline constexpr int32_t jog = 5; ///< PEDMOVE_JOG
inline constexpr int32_t run = 6; ///< PEDMOVE_RUN
inline constexpr int32_t sprint = 7; ///< PEDMOVE_SPRINT
} // namespace gtasamf::game::move_states
namespace gtasamf::game::sets {
inline constexpr const entry (&move_states)[8] = ::gtasamf_game_set_move_states;
}

/// fighting styles and their combos
namespace gtasamf::game::melee_combos {
inline constexpr int32_t idle = 0; ///< MCOMBO_IDLE
inline constexpr int32_t move_ = 1; ///< MCOMBO_MOVE
inline constexpr int32_t block = 2; ///< MCOMBO_BLOCK
inline constexpr int32_t end_ = 3; ///< MCOMBO_END
inline constexpr int32_t unarmed_1 = 4; ///< MCOMBO_UNARMED_1
inline constexpr int32_t unarmed_2 = 5; ///< MCOMBO_UNARMED_2
inline constexpr int32_t unarmed_3 = 6; ///< MCOMBO_UNARMED_3
inline constexpr int32_t unarmed_4 = 7; ///< MCOMBO_UNARMED_4
inline constexpr int32_t bballbat = 8; ///< MCOMBO_BBALLBAT
inline constexpr int32_t knife = 9; ///< MCOMBO_KNIFE
inline constexpr int32_t golfclub = 10; ///< MCOMBO_GOLFCLUB
inline constexpr int32_t sword = 11; ///< MCOMBO_SWORD
inline constexpr int32_t chainsaw = 12; ///< MCOMBO_CHAINSAW
inline constexpr int32_t dildo = 13; ///< MCOMBO_DILDO
inline constexpr int32_t flowers = 14; ///< MCOMBO_FLOWERS
inline constexpr int32_t kick_std = 15; ///< MCOMBO_KICK_STD
inline constexpr int32_t pistol_whip = 16; ///< MCOMBO_PISTOL_WHIP
inline constexpr int32_t num = 17; ///< MCOMBO_NUM
} // namespace gtasamf::game::melee_combos
namespace gtasamf::game::sets {
inline constexpr const entry (&melee_combos)[18] = ::gtasamf_game_set_melee_combos;
}

/// drive-by styles
namespace gtasamf::game::driveby_styles {
inline constexpr int32_t fixed_lhs = 0; ///< DRIVEBY_FIXED_LHS
inline constexpr int32_t fixed_rhs = 1; ///< DRIVEBY_FIXED_RHS
inline constexpr int32_t start_from_lhs = 2; ///< DRIVEBY_START_FROM_LHS
inline constexpr int32_t start_from_rhs = 3; ///< DRIVEBY_START_FROM_RHS
inline constexpr int32_t ai_side = 4; ///< DRIVEBY_AI_SIDE
inline constexpr int32_t fixed_fwd = 5; ///< DRIVEBY_FIXED_FWD
inline constexpr int32_t fixed_bak = 6; ///< DRIVEBY_FIXED_BAK
inline constexpr int32_t ai_fwd_bak = 7; ///< DRIVEBY_AI_FWD_BAK
inline constexpr int32_t ai_all_dirn = 8; ///< DRIVEBY_AI_ALL_DIRN
} // namespace gtasamf::game::driveby_styles
namespace gtasamf::game::sets {
inline constexpr const entry (&driveby_styles)[9] = ::gtasamf_game_set_driveby_styles;
}

/// the player's clothes slots (models)
namespace gtasamf::game::clothes_models {
inline constexpr int32_t shirt = 0; ///< CLOTHES_SHIRT
inline constexpr int32_t head = 1; ///< CLOTHES_HEAD
inline constexpr int32_t hands = 2; ///< CLOTHES_HANDS
inline constexpr int32_t trousers = 3; ///< CLOTHES_TROUSERS
inline constexpr int32_t shoes = 4; ///< CLOTHES_SHOES
inline constexpr int32_t necklace = 5; ///< CLOTHES_NECKLACE
inline constexpr int32_t watch = 6; ///< CLOTHES_WATCH
inline constexpr int32_t glasses = 7; ///< CLOTHES_GLASSES
inline constexpr int32_t hat = 8; ///< CLOTHES_HAT
inline constexpr int32_t extra1 = 9; ///< CLOTHES_EXTRA1
inline constexpr int32_t max_models = 10; ///< CLOTHES_MAX_MODELS
} // namespace gtasamf::game::clothes_models
namespace gtasamf::game::sets {
inline constexpr const entry (&clothes_models)[11] = ::gtasamf_game_set_clothes_models;
}

/// the player's clothes slots (textures)
namespace gtasamf::game::clothes_textures {
inline constexpr int32_t shirt = 0; ///< CLOTHES_TEX_SHIRT
inline constexpr int32_t head = 1; ///< CLOTHES_TEX_HEAD
inline constexpr int32_t trousers = 2; ///< CLOTHES_TEX_TROUSERS
inline constexpr int32_t shoes = 3; ///< CLOTHES_TEX_SHOES
inline constexpr int32_t tattoos1 = 4; ///< CLOTHES_TEX_TATTOOS1
inline constexpr int32_t tattoos2 = 5; ///< CLOTHES_TEX_TATTOOS2
inline constexpr int32_t tattoos3 = 6; ///< CLOTHES_TEX_TATTOOS3
inline constexpr int32_t tattoos4 = 7; ///< CLOTHES_TEX_TATTOOS4
inline constexpr int32_t tattoos5 = 8; ///< CLOTHES_TEX_TATTOOS5
inline constexpr int32_t tattoos6 = 9; ///< CLOTHES_TEX_TATTOOS6
inline constexpr int32_t tattoos7 = 10; ///< CLOTHES_TEX_TATTOOS7
inline constexpr int32_t tattoos8 = 11; ///< CLOTHES_TEX_TATTOOS8
inline constexpr int32_t tattoos9 = 12; ///< CLOTHES_TEX_TATTOOS9
inline constexpr int32_t necklace = 13; ///< CLOTHES_TEX_NECKLACE
inline constexpr int32_t watch = 14; ///< CLOTHES_TEX_WATCH
inline constexpr int32_t glasses = 15; ///< CLOTHES_TEX_GLASSES
inline constexpr int32_t hat = 16; ///< CLOTHES_TEX_HAT
inline constexpr int32_t extra1 = 17; ///< CLOTHES_TEX_EXTRA1
inline constexpr int32_t clothes_max_textures = 18; ///< CLOTHES_MAX_TEXTURES
} // namespace gtasamf::game::clothes_textures
namespace gtasamf::game::sets {
inline constexpr const entry (&clothes_textures)[19] = ::gtasamf_game_set_clothes_textures;
}

/// how clothes replace each other
namespace gtasamf::game::clothes_rules {
inline constexpr int32_t cutscene_replace = 0; ///< CUTSCENE_REPLACE
inline constexpr int32_t clothes_replace = 1; ///< CLOTHES_REPLACE
inline constexpr int32_t clothes_texture = 2; ///< CLOTHES_TEXTURE
inline constexpr int32_t hide_clothes = 3; ///< HIDE_CLOTHES
inline constexpr int32_t ignore_remove = 4; ///< IGNORE_REMOVE
inline constexpr int32_t ignore_add = 5; ///< IGNORE_ADD
inline constexpr int32_t exclusive_remove = 6; ///< EXCLUSIVE_REMOVE
inline constexpr int32_t exclusive_add = 7; ///< EXCLUSIVE_ADD
} // namespace gtasamf::game::clothes_rules
namespace gtasamf::game::sets {
inline constexpr const entry (&clothes_rules)[8] = ::gtasamf_game_set_clothes_rules;
}

/// the parts of a ped a hit can land on
namespace gtasamf::game::ped_pieces {
inline constexpr int32_t leg = 0; ///< PED_COL_SPHERE_LEG
inline constexpr int32_t mid = 1; ///< PED_COL_SPHERE_MID
inline constexpr int32_t head = 2; ///< PED_COL_SPHERE_HEAD
inline constexpr int32_t ped_sphere_chest = 3; ///< PED_SPHERE_CHEST
inline constexpr int32_t ped_sphere_midsection = 4; ///< PED_SPHERE_MIDSECTION
inline constexpr int32_t ped_sphere_upperarm_l = 5; ///< PED_SPHERE_UPPERARM_L
inline constexpr int32_t ped_sphere_upperarm_r = 6; ///< PED_SPHERE_UPPERARM_R
inline constexpr int32_t ped_sphere_leg_l = 7; ///< PED_SPHERE_LEG_L
inline constexpr int32_t ped_sphere_leg_r = 8; ///< PED_SPHERE_LEG_R
inline constexpr int32_t ped_sphere_head = 9; ///< PED_SPHERE_HEAD
} // namespace gtasamf::game::ped_pieces
namespace gtasamf::game::sets {
inline constexpr const entry (&ped_pieces)[10] = ::gtasamf_game_set_ped_pieces;
}

/// stat IDs (floats from 0, integers from first_int_stat), as the stats menu and scripts number them
namespace gtasamf::game::stats {
inline constexpr int32_t progress_made = 0; ///< PROGRESS_MADE
inline constexpr int32_t total_progress = 1; ///< TOTAL_PROGRESS
inline constexpr int32_t longest_basketball = 2; ///< LONGEST_BASKETBALL
inline constexpr int32_t dist_foot = 3; ///< DIST_FOOT
inline constexpr int32_t dist_car = 4; ///< DIST_CAR
inline constexpr int32_t dist_bike = 5; ///< DIST_BIKE
inline constexpr int32_t dist_boat = 6; ///< DIST_BOAT
inline constexpr int32_t dist_golf_cart = 7; ///< DIST_GOLF_CART
inline constexpr int32_t dist_helicoptor = 8; ///< DIST_HELICOPTOR
inline constexpr int32_t dist_plane = 9; ///< DIST_PLANE
inline constexpr int32_t longest_wheelie_dist = 10; ///< LONGEST_WHEELIE_DIST
inline constexpr int32_t longest_stoppie_dist = 11; ///< LONGEST_STOPPIE_DIST
inline constexpr int32_t longest_2wheel_dist = 12; ///< LONGEST_2WHEEL_DIST
inline constexpr int32_t weapon_budget = 13; ///< WEAPON_BUDGET
inline constexpr int32_t fashion_budget = 14; ///< FASHION_BUDGET
inline constexpr int32_t property_budget = 15; ///< PROPERTY_BUDGET
inline constexpr int32_t spraying_budget = 16; ///< SPRAYING_BUDGET
inline constexpr int32_t longest_wheelie_time = 17; ///< LONGEST_WHEELIE_TIME
inline constexpr int32_t longest_stoppie_time = 18; ///< LONGEST_STOPPIE_TIME
inline constexpr int32_t longest_2wheel_time = 19; ///< LONGEST_2WHEEL_TIME
inline constexpr int32_t food_budget = 20; ///< FOOD_BUDGET
inline constexpr int32_t fat = 21; ///< FAT
inline constexpr int32_t stamina = 22; ///< STAMINA
inline constexpr int32_t body_muscle = 23; ///< BODY_MUSCLE
inline constexpr int32_t max_health = 24; ///< MAX_HEALTH
inline constexpr int32_t sex_appeal = 25; ///< SEX_APPEAL
inline constexpr int32_t dist_swimming = 26; ///< DIST_SWIMMING
inline constexpr int32_t dist_cycle = 27; ///< DIST_CYCLE
inline constexpr int32_t dist_treadmill = 28; ///< DIST_TREADMILL
inline constexpr int32_t dist_excersise_bike = 29; ///< DIST_EXCERSISE_BIKE
inline constexpr int32_t tattoo_budget = 30; ///< TATTOO_BUDGET
inline constexpr int32_t hairdressing_budget = 31; ///< HAIRDRESSING_BUDGET
inline constexpr int32_t not_used_float_6 = 32; ///< NOT_USED_FLOAT_6
inline constexpr int32_t prostitute_budget = 33; ///< PROSTITUTE_BUDGET
inline constexpr int32_t not_used_float_2 = 34; ///< NOT_USED_FLOAT_2
inline constexpr int32_t money_spent_gambling = 35; ///< MONEY_SPENT_GAMBLING
inline constexpr int32_t money_made_pimping = 36; ///< MONEY_MADE_PIMPING
inline constexpr int32_t money_won_gambling = 37; ///< MONEY_WON_GAMBLING
inline constexpr int32_t biggest_gambling_win = 38; ///< BIGGEST_GAMBLING_WIN
inline constexpr int32_t biggest_gambling_loss = 39; ///< BIGGEST_GAMBLING_LOSS
inline constexpr int32_t largest_burglary_swag = 40; ///< LARGEST_BURGLARY_SWAG
inline constexpr int32_t money_made_burglary = 41; ///< MONEY_MADE_BURGLARY
inline constexpr int32_t not_used_float_3 = 42; ///< NOT_USED_FLOAT_3
inline constexpr int32_t not_used_float_4 = 43; ///< NOT_USED_FLOAT_4
inline constexpr int32_t longest_treadmill_time = 44; ///< LONGEST_TREADMILL_TIME
inline constexpr int32_t longest_excersise_bike_time = 45; ///< LONGEST_EXCERSISE_BIKE_TIME
inline constexpr int32_t heaviest_weight_bench_press = 46; ///< HEAVIEST_WEIGHT_BENCH_PRESS
inline constexpr int32_t heaviest_weight_dumbells = 47; ///< HEAVIEST_WEIGHT_DUMBELLS
inline constexpr int32_t best_time_hotring = 48; ///< BEST_TIME_HOTRING
inline constexpr int32_t best_time_bmx = 49; ///< BEST_TIME_BMX
inline constexpr int32_t not_used_int_11 = 50; ///< NOT_USED_INT_11
inline constexpr int32_t longest_chase_time = 51; ///< LONGEST_CHASE_TIME
inline constexpr int32_t last_chase_time = 52; ///< LAST_CHASE_TIME
inline constexpr int32_t wage_bill = 53; ///< WAGE_BILL
inline constexpr int32_t strip_club_budget = 54; ///< STRIP_CLUB_BUDGET
inline constexpr int32_t car_mod_budget = 55; ///< CAR_MOD_BUDGET
inline constexpr int32_t time_spent_shopping = 56; ///< TIME_SPENT_SHOPPING
inline constexpr int32_t not_used_int_1 = 57; ///< NOT_USED_INT_1
inline constexpr int32_t not_used_int_3 = 58; ///< NOT_USED_INT_3
inline constexpr int32_t not_used_int_4 = 59; ///< NOT_USED_INT_4
inline constexpr int32_t not_used_int_19 = 60; ///< NOT_USED_INT_19
inline constexpr int32_t not_used_int_5 = 61; ///< NOT_USED_INT_5
inline constexpr int32_t total_shopping_budget = 62; ///< TOTAL_SHOPPING_BUDGET
inline constexpr int32_t time_spent_underwater = 63; ///< TIME_SPENT_UNDERWATER
inline constexpr int32_t respect_total = 64; ///< RESPECT_TOTAL
inline constexpr int32_t respect_girlfriend = 65; ///< RESPECT_GIRLFRIEND
inline constexpr int32_t respect_clothes = 66; ///< RESPECT_CLOTHES
inline constexpr int32_t respect_fitness = 67; ///< RESPECT_FITNESS
inline constexpr int32_t respect = 68; ///< RESPECT
inline constexpr int32_t weapontype_pistol_skill = 69; ///< WEAPONTYPE_PISTOL_SKILL
inline constexpr int32_t weapontype_pistol_silenced_skill = 70; ///< WEAPONTYPE_PISTOL_SILENCED_SKILL
inline constexpr int32_t weapontype_desert_eagle_skill = 71; ///< WEAPONTYPE_DESERT_EAGLE_SKILL
inline constexpr int32_t weapontype_shotgun_skill = 72; ///< WEAPONTYPE_SHOTGUN_SKILL
inline constexpr int32_t weapontype_sawnoff_shotgun_skill = 73; ///< WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL
inline constexpr int32_t weapontype_spas12_shotgun_skill = 74; ///< WEAPONTYPE_SPAS12_SHOTGUN_SKILL
inline constexpr int32_t weapontype_micro_uzi_skill = 75; ///< WEAPONTYPE_MICRO_UZI_SKILL
inline constexpr int32_t weapontype_mp5_skill = 76; ///< WEAPONTYPE_MP5_SKILL
inline constexpr int32_t weapontype_ak47_skill = 77; ///< WEAPONTYPE_AK47_SKILL
inline constexpr int32_t weapontype_m4_skill = 78; ///< WEAPONTYPE_M4_SKILL
inline constexpr int32_t weapontype_sniperrifle_skill = 79; ///< WEAPONTYPE_SNIPERRIFLE_SKILL
inline constexpr int32_t sex_appeal_clothes = 80; ///< SEX_APPEAL_CLOTHES
inline constexpr int32_t gambling = 81; ///< GAMBLING
inline constexpr int32_t max_float_stats = 82; ///< MAX_FLOAT_STATS
inline constexpr int32_t people_killed_by_others = 120; ///< PEOPLE_KILLED_BY_OTHERS
inline constexpr int32_t people_killed_by_player = 121; ///< PEOPLE_KILLED_BY_PLAYER
inline constexpr int32_t cars_destroyed = 122; ///< CARS_DESTROYED
inline constexpr int32_t boats_destroyed = 123; ///< BOATS_DESTROYED
inline constexpr int32_t helicoptors_destroyed = 124; ///< HELICOPTORS_DESTROYED
inline constexpr int32_t property_destroyed = 125; ///< PROPERTY_DESTROYED
inline constexpr int32_t rounds_fired = 126; ///< ROUNDS_FIRED
inline constexpr int32_t explosives_used = 127; ///< EXPLOSIVES_USED
inline constexpr int32_t bullets_hit = 128; ///< BULLETS_HIT
inline constexpr int32_t tyres_popped = 129; ///< TYRES_POPPED
inline constexpr int32_t heads_popped = 130; ///< HEADS_POPPED
inline constexpr int32_t wanted_stars_attained = 131; ///< WANTED_STARS_ATTAINED
inline constexpr int32_t wanted_stars_evaded = 132; ///< WANTED_STARS_EVADED
inline constexpr int32_t times_arrested = 133; ///< TIMES_ARRESTED
inline constexpr int32_t days_passed = 134; ///< DAYS_PASSED
inline constexpr int32_t times_died = 135; ///< TIMES_DIED
inline constexpr int32_t times_saved = 136; ///< TIMES_SAVED
inline constexpr int32_t times_cheated = 137; ///< TIMES_CHEATED
inline constexpr int32_t sprayings = 138; ///< SPRAYINGS
inline constexpr int32_t max_jump_distance = 139; ///< MAX_JUMP_DISTANCE
inline constexpr int32_t max_jump_height = 140; ///< MAX_JUMP_HEIGHT
inline constexpr int32_t max_jump_flips = 141; ///< MAX_JUMP_FLIPS
inline constexpr int32_t max_jump_spins = 142; ///< MAX_JUMP_SPINS
inline constexpr int32_t best_stunt = 143; ///< BEST_STUNT
inline constexpr int32_t unique_jumps_found = 144; ///< UNIQUE_JUMPS_FOUND
inline constexpr int32_t unique_jumps_done = 145; ///< UNIQUE_JUMPS_DONE
inline constexpr int32_t missions_attempted = 146; ///< MISSIONS_ATTEMPTED
inline constexpr int32_t missions_passed = 147; ///< MISSIONS_PASSED
inline constexpr int32_t total_missions = 148; ///< TOTAL_MISSIONS
inline constexpr int32_t taxi_money_made = 149; ///< TAXI_MONEY_MADE
inline constexpr int32_t passengers_delivered_in_taxi = 150; ///< PASSENGERS_DELIVERED_IN_TAXI
inline constexpr int32_t lives_saved = 151; ///< LIVES_SAVED
inline constexpr int32_t criminals_caught = 152; ///< CRIMINALS_CAUGHT
inline constexpr int32_t fires_extinguished = 153; ///< FIRES_EXTINGUISHED
inline constexpr int32_t pizzas_delivered = 154; ///< PIZZAS_DELIVERED
inline constexpr int32_t assassinations = 155; ///< ASSASSINATIONS
inline constexpr int32_t latest_dance_score = 156; ///< LATEST_DANCE_SCORE
inline constexpr int32_t vigilante_level = 157; ///< VIGILANTE_LEVEL
inline constexpr int32_t ambulance_level = 158; ///< AMBULANCE_LEVEL
inline constexpr int32_t firefighter_level = 159; ///< FIREFIGHTER_LEVEL
inline constexpr int32_t driving_skill = 160; ///< DRIVING_SKILL
inline constexpr int32_t truck_missions_passed = 161; ///< TRUCK_MISSIONS_PASSED
inline constexpr int32_t truck_money_made = 162; ///< TRUCK_MONEY_MADE
inline constexpr int32_t recruited_gang_members_killed = 163; ///< RECRUITED_GANG_MEMBERS_KILLED
inline constexpr int32_t armour = 164; ///< ARMOUR
inline constexpr int32_t energy = 165; ///< ENERGY
inline constexpr int32_t photos_taken = 166; ///< PHOTOS_TAKEN
inline constexpr int32_t kill_frenzies_attempted = 167; ///< KILL_FRENZIES_ATTEMPTED
inline constexpr int32_t kill_frenzies_passed = 168; ///< KILL_FRENZIES_PASSED
inline constexpr int32_t flight_time = 169; ///< FLIGHT_TIME
inline constexpr int32_t times_drowned = 170; ///< TIMES_DROWNED
inline constexpr int32_t num_girls_pimped = 171; ///< NUM_GIRLS_PIMPED
inline constexpr int32_t best_position_hotring = 172; ///< BEST_POSITION_HOTRING
inline constexpr int32_t flight_time_jetpack = 173; ///< FLIGHT_TIME_JETPACK
inline constexpr int32_t shooting_range_score = 174; ///< SHOOTING_RANGE_SCORE
inline constexpr int32_t valet_cars_parked = 175; ///< VALET_CARS_PARKED
inline constexpr int32_t kills_since_last_checkpoint = 176; ///< KILLS_SINCE_LAST_CHECKPOINT
inline constexpr int32_t total_legitimate_kills = 177; ///< TOTAL_LEGITIMATE_KILLS
inline constexpr int32_t bloodring_kills = 178; ///< BLOODRING_KILLS
inline constexpr int32_t bloodring_time = 179; ///< BLOODRING_TIME
inline constexpr int32_t no_more_hurricanes = 180; ///< NO_MORE_HURRICANES
inline constexpr int32_t cities_passed = 181; ///< CITIES_PASSED
inline constexpr int32_t police_bribes = 182; ///< POLICE_BRIBES
inline constexpr int32_t cars_stolen = 183; ///< CARS_STOLEN
inline constexpr int32_t current_girlfriends = 184; ///< CURRENT_GIRLFRIENDS
inline constexpr int32_t bad_dates = 185; ///< BAD_DATES
inline constexpr int32_t girls_dated = 186; ///< GIRLS_DATED
inline constexpr int32_t times_scored_with_girl = 187; ///< TIMES_SCORED_WITH_GIRL
inline constexpr int32_t dates = 188; ///< DATES
inline constexpr int32_t girls_dumped = 189; ///< GIRLS_DUMPED
inline constexpr int32_t times_visited_prostitute = 190; ///< TIMES_VISITED_PROSTITUTE
inline constexpr int32_t houses_burgled = 191; ///< HOUSES_BURGLED
inline constexpr int32_t safes_cracked = 192; ///< SAFES_CRACKED
inline constexpr int32_t not_used_int_2 = 193; ///< NOT_USED_INT_2
inline constexpr int32_t stolen_items_sold = 194; ///< STOLEN_ITEMS_SOLD
inline constexpr int32_t eight_balls_in_pool = 195; ///< EIGHT_BALLS_IN_POOL
inline constexpr int32_t wins_in_pool = 196; ///< WINS_IN_POOL
inline constexpr int32_t losses_in_pool = 197; ///< LOSSES_IN_POOL
inline constexpr int32_t visits_to_gym = 198; ///< VISITS_TO_GYM
inline constexpr int32_t not_used_int_6 = 199; ///< NOT_USED_INT_6
inline constexpr int32_t meals_eaten = 200; ///< MEALS_EATEN
inline constexpr int32_t quarry_money_made = 201; ///< QUARRY_MONEY_MADE
inline constexpr int32_t quarry_completion_time = 202; ///< QUARRY_COMPLETION_TIME
inline constexpr int32_t not_used_int_7 = 203; ///< NOT_USED_INT_7
inline constexpr int32_t not_used_int_8 = 204; ///< NOT_USED_INT_8
inline constexpr int32_t highest_ped_kills_on_spree = 205; ///< HIGHEST_PED_KILLS_ON_SPREE
inline constexpr int32_t highest_police_kills_on_spree = 206; ///< HIGHEST_POLICE_KILLS_ON_SPREE
inline constexpr int32_t highest_civ_vehicles_destroyed_on_spree = 207; ///< HIGHEST_CIV_VEHICLES_DESTROYED_ON_SPREE
inline constexpr int32_t highest_cop_vehicles_destroyed_on_spree = 208; ///< HIGHEST_COP_VEHICLES_DESTROYED_ON_SPREE
inline constexpr int32_t highest_tanks_destroyed_on_spree = 209; ///< HIGHEST_TANKS_DESTROYED_ON_SPREE
inline constexpr int32_t pimping_level = 210; ///< PIMPING_LEVEL
inline constexpr int32_t kickstart_best_score = 211; ///< KICKSTART_BEST_SCORE
inline constexpr int32_t best_lap_time_hotring = 212; ///< BEST_LAP_TIME_HOTRING
inline constexpr int32_t vehicles_exported = 213; ///< VEHICLES_EXPORTED
inline constexpr int32_t vehicles_imported = 214; ///< VEHICLES_IMPORTED
inline constexpr int32_t highest_score_in_basketball_challenge = 215; ///< HIGHEST_SCORE_IN_BASKETBALL_CHALLENGE
inline constexpr int32_t fires_started = 216; ///< FIRES_STARTED
inline constexpr int32_t drugs_sold = 217; ///< DRUGS_SOLD
inline constexpr int32_t drugs_bought = 218; ///< DRUGS_BOUGHT
inline constexpr int32_t best_lap_time_dirttrack = 219; ///< BEST_LAP_TIME_DIRTTRACK
inline constexpr int32_t best_time_dirttrack = 220; ///< BEST_TIME_DIRTTRACK
inline constexpr int32_t best_position_dirttrack = 221; ///< BEST_POSITION_DIRTTRACK
inline constexpr int32_t best_time_nrg = 222; ///< BEST_TIME_NRG
inline constexpr int32_t flying_skill = 223; ///< FLYING_SKILL
inline constexpr int32_t respect_mission = 224; ///< RESPECT_MISSION
inline constexpr int32_t underwater_breath_stamina = 225; ///< UNDERWATER_BREATH_STAMINA
inline constexpr int32_t gore_rating_level = 226; ///< GORE_RATING_LEVEL
inline constexpr int32_t sex_rating_level = 227; ///< SEX_RATING_LEVEL
inline constexpr int32_t respect_mission_total = 228; ///< RESPECT_MISSION_TOTAL
inline constexpr int32_t bike_skill = 229; ///< BIKE_SKILL
inline constexpr int32_t cycle_skill = 230; ///< CYCLE_SKILL
inline constexpr int32_t snapshots_taken = 231; ///< SNAPSHOTS_TAKEN
inline constexpr int32_t total_snapshots = 232; ///< TOTAL_SNAPSHOTS
inline constexpr int32_t luck = 233; ///< LUCK
inline constexpr int32_t territories_taken_over = 234; ///< TERRITORIES_TAKEN_OVER
inline constexpr int32_t territories_lost = 235; ///< TERRITORIES_LOST
inline constexpr int32_t number_territories_held = 236; ///< NUMBER_TERRITORIES_HELD
inline constexpr int32_t highest_number_territories_held = 237; ///< HIGHEST_NUMBER_TERRITORIES_HELD
inline constexpr int32_t number_gang_members_recruited = 238; ///< NUMBER_GANG_MEMBERS_RECRUITED
inline constexpr int32_t number_enemy_gang_members_killed = 239; ///< NUMBER_ENEMY_GANG_MEMBERS_KILLED
inline constexpr int32_t number_friendly_gang_members_killed = 240; ///< NUMBER_FRIENDLY_GANG_MEMBERS_KILLED
inline constexpr int32_t horseshoes_collected = 241; ///< HORSESHOES_COLLECTED
inline constexpr int32_t total_horseshoes = 242; ///< TOTAL_HORSESHOES
inline constexpr int32_t oysters_collected = 243; ///< OYSTERS_COLLECTED
inline constexpr int32_t total_oysters = 244; ///< TOTAL_OYSTERS
inline constexpr int32_t calories = 245; ///< CALORIES
inline constexpr int32_t p2_rampage_best_time = 246; ///< P2_RAMPAGE_BEST_TIME
inline constexpr int32_t p2_cars_rampage_best_time = 247; ///< P2_CARS_RAMPAGE_BEST_TIME
inline constexpr int32_t p2_peds_rampage_best_time = 248; ///< P2_PEDS_RAMPAGE_BEST_TIME
inline constexpr int32_t p2_heli_rampage_best_time = 249; ///< P2_HELI_RAMPAGE_BEST_TIME
inline constexpr int32_t p2_bike_rampage_best_time = 250; ///< P2_BIKE_RAMPAGE_BEST_TIME
inline constexpr int32_t keepie_uppy_best_time = 251; ///< KEEPIE_UPPY_BEST_TIME
inline constexpr int32_t girlfriend_denise = 252; ///< GIRLFRIEND_DENISE
inline constexpr int32_t girlfriend_michelle = 253; ///< GIRLFRIEND_MICHELLE
inline constexpr int32_t girlfriend_helena = 254; ///< GIRLFRIEND_HELENA
inline constexpr int32_t girlfriend_barbara = 255; ///< GIRLFRIEND_BARBARA
inline constexpr int32_t girlfriend_katie = 256; ///< GIRLFRIEND_KATIE
inline constexpr int32_t girlfriend_millie = 257; ///< GIRLFRIEND_MILLIE
inline constexpr int32_t racetour_0_best_position = 258; ///< RACETOUR_0_BEST_POSITION
inline constexpr int32_t racetour_0_best_time = 259; ///< RACETOUR_0_BEST_TIME
inline constexpr int32_t racetour_1_best_position = 260; ///< RACETOUR_1_BEST_POSITION
inline constexpr int32_t racetour_1_best_time = 261; ///< RACETOUR_1_BEST_TIME
inline constexpr int32_t racetour_2_best_position = 262; ///< RACETOUR_2_BEST_POSITION
inline constexpr int32_t racetour_2_best_time = 263; ///< RACETOUR_2_BEST_TIME
inline constexpr int32_t racetour_3_best_position = 264; ///< RACETOUR_3_BEST_POSITION
inline constexpr int32_t racetour_3_best_time = 265; ///< RACETOUR_3_BEST_TIME
inline constexpr int32_t racetour_4_best_position = 266; ///< RACETOUR_4_BEST_POSITION
inline constexpr int32_t racetour_4_best_time = 267; ///< RACETOUR_4_BEST_TIME
inline constexpr int32_t racetour_5_best_position = 268; ///< RACETOUR_5_BEST_POSITION
inline constexpr int32_t racetour_5_best_time = 269; ///< RACETOUR_5_BEST_TIME
inline constexpr int32_t racetour_6_best_position = 270; ///< RACETOUR_6_BEST_POSITION
inline constexpr int32_t racetour_6_best_time = 271; ///< RACETOUR_6_BEST_TIME
inline constexpr int32_t racetour_7_best_position = 272; ///< RACETOUR_7_BEST_POSITION
inline constexpr int32_t racetour_7_best_time = 273; ///< RACETOUR_7_BEST_TIME
inline constexpr int32_t racetour_8_best_position = 274; ///< RACETOUR_8_BEST_POSITION
inline constexpr int32_t racetour_8_best_time = 275; ///< RACETOUR_8_BEST_TIME
inline constexpr int32_t racetour_9_best_position = 276; ///< RACETOUR_9_BEST_POSITION
inline constexpr int32_t racetour_9_best_time = 277; ///< RACETOUR_9_BEST_TIME
inline constexpr int32_t racetour_10_best_position = 278; ///< RACETOUR_10_BEST_POSITION
inline constexpr int32_t racetour_10_best_time = 279; ///< RACETOUR_10_BEST_TIME
inline constexpr int32_t racetour_11_best_position = 280; ///< RACETOUR_11_BEST_POSITION
inline constexpr int32_t racetour_11_best_time = 281; ///< RACETOUR_11_BEST_TIME
inline constexpr int32_t racetour_12_best_position = 282; ///< RACETOUR_12_BEST_POSITION
inline constexpr int32_t racetour_12_best_time = 283; ///< RACETOUR_12_BEST_TIME
inline constexpr int32_t racetour_13_best_position = 284; ///< RACETOUR_13_BEST_POSITION
inline constexpr int32_t racetour_13_best_time = 285; ///< RACETOUR_13_BEST_TIME
inline constexpr int32_t racetour_14_best_position = 286; ///< RACETOUR_14_BEST_POSITION
inline constexpr int32_t racetour_14_best_time = 287; ///< RACETOUR_14_BEST_TIME
inline constexpr int32_t racetour_15_best_position = 288; ///< RACETOUR_15_BEST_POSITION
inline constexpr int32_t racetour_15_best_time = 289; ///< RACETOUR_15_BEST_TIME
inline constexpr int32_t racetour_16_best_position = 290; ///< RACETOUR_16_BEST_POSITION
inline constexpr int32_t racetour_16_best_time = 291; ///< RACETOUR_16_BEST_TIME
inline constexpr int32_t racetour_17_best_position = 292; ///< RACETOUR_17_BEST_POSITION
inline constexpr int32_t racetour_17_best_time = 293; ///< RACETOUR_17_BEST_TIME
inline constexpr int32_t racetour_18_best_position = 294; ///< RACETOUR_18_BEST_POSITION
inline constexpr int32_t racetour_18_best_time = 295; ///< RACETOUR_18_BEST_TIME
inline constexpr int32_t racetour_19_best_time = 296; ///< RACETOUR_19_BEST_TIME
inline constexpr int32_t racetour_20_best_time = 297; ///< RACETOUR_20_BEST_TIME
inline constexpr int32_t racetour_21_best_time = 298; ///< RACETOUR_21_BEST_TIME
inline constexpr int32_t racetour_22_best_time = 299; ///< RACETOUR_22_BEST_TIME
inline constexpr int32_t racetour_23_best_time = 300; ///< RACETOUR_23_BEST_TIME
inline constexpr int32_t racetour_24_best_time = 301; ///< RACETOUR_24_BEST_TIME
inline constexpr int32_t passed_sweet2 = 302; ///< PASSED_SWEET2
inline constexpr int32_t passed_strap3 = 303; ///< PASSED_STRAP3
inline constexpr int32_t passed_zero1 = 304; ///< PASSED_ZERO1
inline constexpr int32_t passed_syndicate_and_woozie = 305; ///< PASSED_SYNDICATE_AND_WOOZIE
inline constexpr int32_t passed_casino7 = 306; ///< PASSED_CASINO7
inline constexpr int32_t passed_heist8 = 307; ///< PASSED_HEIST8
inline constexpr int32_t passed_mansion2 = 308; ///< PASSED_MANSION2
inline constexpr int32_t started_riot1 = 309; ///< STARTED_RIOT1
inline constexpr int32_t passed_ryder2 = 310; ///< PASSED_RYDER2
inline constexpr int32_t passed_farlie3 = 311; ///< PASSED_FARLIE3
inline constexpr int32_t passed_heist1 = 312; ///< PASSED_HEIST1
inline constexpr int32_t passed_syndicate2 = 313; ///< PASSED_SYNDICATE2
inline constexpr int32_t passed_lafin1 = 314; ///< PASSED_LAFIN1
inline constexpr int32_t passed_cat2 = 315; ///< PASSED_CAT2
inline constexpr int32_t passed_syndicate1 = 316; ///< PASSED_SYNDICATE1
inline constexpr int32_t passed_casino4 = 317; ///< PASSED_CASINO4
inline constexpr int32_t passed_cat1 = 318; ///< PASSED_CAT1
inline constexpr int32_t passed_bcrash1 = 319; ///< PASSED_BCRASH1
inline constexpr int32_t passed_desert1 = 320; ///< PASSED_DESERT1
inline constexpr int32_t passed_garage1 = 321; ///< PASSED_GARAGE1
inline constexpr int32_t passed_bcesar4 = 322; ///< PASSED_BCESAR4
inline constexpr int32_t passed_lafin2 = 323; ///< PASSED_LAFIN2
inline constexpr int32_t passed_garage2 = 324; ///< PASSED_GARAGE2
inline constexpr int32_t passed_desert4 = 325; ///< PASSED_DESERT4
inline constexpr int32_t passed_desert12 = 326; ///< PASSED_DESERT12
inline constexpr int32_t passed_casino3 = 327; ///< PASSED_CASINO3
inline constexpr int32_t passed_casino6 = 328; ///< PASSED_CASINO6
inline constexpr int32_t passed_casino10 = 329; ///< PASSED_CASINO10
inline constexpr int32_t passed_desert3 = 330; ///< PASSED_DESERT3
inline constexpr int32_t passed_desert5 = 331; ///< PASSED_DESERT5
inline constexpr int32_t passed_desert8 = 332; ///< PASSED_DESERT8
inline constexpr int32_t passed_desert10 = 333; ///< PASSED_DESERT10
inline constexpr int32_t passed_mansion3 = 334; ///< PASSED_MANSION3
inline constexpr int32_t passed_riot1 = 335; ///< PASSED_RIOT1
inline constexpr int32_t passed_scrash1 = 336; ///< PASSED_SCRASH1
inline constexpr int32_t passed_strap4 = 337; ///< PASSED_STRAP4
inline constexpr int32_t passed_truth2 = 338; ///< PASSED_TRUTH2
inline constexpr int32_t passed_vcrash2 = 339; ///< PASSED_VCRASH2
inline constexpr int32_t started_badlands = 340; ///< STARTED_BADLANDS
inline constexpr int32_t started_cat2 = 341; ///< STARTED_CAT2
inline constexpr int32_t started_crash1 = 342; ///< STARTED_CRASH1
inline constexpr int32_t max_int_float_stats = 343; ///< MAX_INT_FLOAT_STATS
inline constexpr int32_t playing_time = 320; ///< PLAYING_TIME, an alias
inline constexpr int32_t not_used_blank_1 = 321; ///< NOT_USED_BLANK_1, an alias
inline constexpr int32_t number_tags = 322; ///< NUMBER_TAGS, an alias
inline constexpr int32_t least_favorite_gang = 323; ///< LEAST_FAVORITE_GANG, an alias
inline constexpr int32_t gang_members_wasted = 324; ///< GANG_MEMBERS_WASTED, an alias
inline constexpr int32_t criminals_wasted = 325; ///< CRIMINALS_WASTED, an alias
inline constexpr int32_t most_favorite_radio_station = 326; ///< MOST_FAVORITE_RADIO_STATION, an alias
inline constexpr int32_t least_favorite_radio_station = 327; ///< LEAST_FAVORITE_RADIO_STATION, an alias
inline constexpr int32_t current_weapon_skill = 328; ///< CURRENT_WEAPON_SKILL, an alias
inline constexpr int32_t weapon_skills = 329; ///< WEAPON_SKILLS, an alias
inline constexpr int32_t pilot_ranking = 330; ///< PILOT_RANKING, an alias
inline constexpr int32_t strongest_gang_1 = 331; ///< STRONGEST_GANG_1, an alias
inline constexpr int32_t strongest_gang_2 = 332; ///< STRONGEST_GANG_2, an alias
inline constexpr int32_t strongest_gang_3 = 333; ///< STRONGEST_GANG_3, an alias
inline constexpr int32_t money_lost_gambling = 334; ///< MONEY_LOST_GAMBLING, an alias
inline constexpr int32_t health = 335; ///< HEALTH, an alias
inline constexpr int32_t gang_member_count = 336; ///< GANG_MEMBER_COUNT, an alias
inline constexpr int32_t territory_under_control = 337; ///< TERRITORY_UNDER_CONTROL, an alias
inline constexpr int32_t max_blank_stats = 338; ///< MAX_BLANK_STATS, an alias
inline constexpr int32_t first_int_stat = 120; ///< FIRST_INT_STAT, an alias, an invented name
} // namespace gtasamf::game::stats
namespace gtasamf::game::sets {
inline constexpr const entry (&stats)[327] = ::gtasamf_game_set_stats;
}

/// the abilities a stat changes (climbing, jumping...)
namespace gtasamf::game::stat_mod_abilities {
inline constexpr int32_t climb_height = 0; ///< STAT_MODIFIER_CLIMB_HEIGHT
inline constexpr int32_t climb_speed = 1; ///< STAT_MODIFIER_CLIMB_SPEED
inline constexpr int32_t jump_speed = 2; ///< STAT_MODIFIER_JUMP_SPEED
inline constexpr int32_t fight_speed = 3; ///< STAT_MODIFIER_FIGHT_SPEED
inline constexpr int32_t fight_damage = 4; ///< STAT_MODIFIER_FIGHT_DAMAGE
inline constexpr int32_t bmx_sprint_speed = 5; ///< STAT_MODIFIER_BMX_SPRINT_SPEED
inline constexpr int32_t bmx_bunnyhop = 6; ///< STAT_MODIFIER_BMX_BUNNYHOP
inline constexpr int32_t sprint_energy = 7; ///< STAT_MODIFIER_SPRINT_ENERGY
inline constexpr int32_t breath_underwater = 8; ///< STAT_MODIFIER_BREATH_UNDERWATER
inline constexpr int32_t max_health = 9; ///< STAT_MODIFIER_MAX_HEALTH
inline constexpr int32_t max_health_limit = 10; ///< STAT_MODIFIER_MAX_HEALTH_LIMIT
inline constexpr int32_t bike_wheelie_mult = 11; ///< STAT_MODIFIER_BIKE_WHEELIE_MULT
inline constexpr int32_t bike_balance_force = 12; ///< STAT_MODIFIER_BIKE_BALANCE_FORCE
inline constexpr int32_t bike_balance_damping = 13; ///< STAT_MODIFIER_BIKE_BALANCE_DAMPING
inline constexpr int32_t car_inair_balance = 14; ///< STAT_MODIFIER_CAR_INAIR_BALANCE
inline constexpr int32_t take_damage_mult = 15; ///< STAT_MODIFIER_TAKE_DAMAGE_MULT
} // namespace gtasamf::game::stat_mod_abilities
namespace gtasamf::game::sets {
inline constexpr const entry (&stat_mod_abilities)[16] = ::gtasamf_game_set_stat_mod_abilities;
}

/// the stat-change messages
namespace gtasamf::game::stat_messages {
inline constexpr int32_t inc_cycle_stamina = 0; ///< STAT_INC_CYCLE_STAMINA
inline constexpr int32_t inc_swim_stamina = 1; ///< STAT_INC_SWIM_STAMINA
inline constexpr int32_t inc_sprint_stamina = 2; ///< STAT_INC_SPRINT_STAMINA
inline constexpr int32_t inc_running = 3; ///< STAT_INC_RUNNING
inline constexpr int32_t inc_driving_skill = 4; ///< STAT_INC_DRIVING_SKILL
inline constexpr int32_t inc_flying_skill = 5; ///< STAT_INC_FLYING_SKILL
inline constexpr int32_t inc_cycle_skill = 6; ///< STAT_INC_CYCLE_SKILL
inline constexpr int32_t inc_motorbike_skill = 7; ///< STAT_INC_MOTORBIKE_SKILL
inline constexpr int32_t inc_boat_skill = 8; ///< STAT_INC_BOAT_SKILL
inline constexpr int32_t inc_body_muscle = 9; ///< STAT_INC_BODY_MUSCLE
inline constexpr int32_t inc_breath_underwater = 10; ///< STAT_INC_BREATH_UNDERWATER
inline constexpr int32_t inc_max_health = 11; ///< STAT_INC_MAX_HEALTH
inline constexpr int32_t inc_pistol_skill = 12; ///< STAT_INC_PISTOL_SKILL
inline constexpr int32_t inc_pistol_silenced_skill = 13; ///< STAT_INC_PISTOL_SILENCED_SKILL
inline constexpr int32_t inc_desert_eagle_skill = 14; ///< STAT_INC_DESERT_EAGLE_SKILL
inline constexpr int32_t inc_shotgun_skill = 15; ///< STAT_INC_SHOTGUN_SKILL
inline constexpr int32_t inc_sawnoff_shotgun_skill = 16; ///< STAT_INC_SAWNOFF_SHOTGUN_SKILL
inline constexpr int32_t inc_spas12_shotgun_skill = 17; ///< STAT_INC_SPAS12_SHOTGUN_SKILL
inline constexpr int32_t inc_micro_uzi_skill = 18; ///< STAT_INC_MICRO_UZI_SKILL
inline constexpr int32_t inc_mp5_skill = 19; ///< STAT_INC_MP5_SKILL
inline constexpr int32_t inc_ak47_skill = 20; ///< STAT_INC_AK47_SKILL
inline constexpr int32_t inc_m4_skill = 21; ///< STAT_INC_M4_SKILL
inline constexpr int32_t inc_sniperrifle_skill = 22; ///< STAT_INC_SNIPERRIFLE_SKILL
inline constexpr int32_t dec_fat = 23; ///< STAT_DEC_FAT
inline constexpr int32_t dec_body_muscle = 24; ///< STAT_DEC_BODY_MUSCLE
inline constexpr int32_t dec_max_health = 25; ///< STAT_DEC_MAX_HEALTH
inline constexpr int32_t exercise_rate_cycle = 26; ///< STAT_EXERCISE_RATE_CYCLE
inline constexpr int32_t exercise_rate_cycle_sprint = 27; ///< STAT_EXERCISE_RATE_CYCLE_SPRINT
inline constexpr int32_t exercise_rate_swim = 28; ///< STAT_EXERCISE_RATE_SWIM
inline constexpr int32_t exercise_rate_swim_sprint = 29; ///< STAT_EXERCISE_RATE_SWIM_SPRINT
inline constexpr int32_t exercise_rate_sprint = 30; ///< STAT_EXERCISE_RATE_SPRINT
inline constexpr int32_t exercise_rate_run = 31; ///< STAT_EXERCISE_RATE_RUN
inline constexpr int32_t exercise_rate_fight = 32; ///< STAT_EXERCISE_RATE_FIGHT
inline constexpr int32_t timelimit_cycle_stamina = 33; ///< STAT_TIMELIMIT_CYCLE_STAMINA
inline constexpr int32_t timelimit_swim_stamina = 34; ///< STAT_TIMELIMIT_SWIM_STAMINA
inline constexpr int32_t timelimit_sprint_stamina = 35; ///< STAT_TIMELIMIT_SPRINT_STAMINA
inline constexpr int32_t timelimit_running = 36; ///< STAT_TIMELIMIT_RUNNING
inline constexpr int32_t timelimit_driving_skill = 37; ///< STAT_TIMELIMIT_DRIVING_SKILL
inline constexpr int32_t timelimit_flying_skill = 38; ///< STAT_TIMELIMIT_FLYING_SKILL
inline constexpr int32_t timelimit_cycle_skill = 39; ///< STAT_TIMELIMIT_CYCLE_SKILL
inline constexpr int32_t timelimit_motorbike_skill = 40; ///< STAT_TIMELIMIT_MOTORBIKE_SKILL
inline constexpr int32_t timelimit_boat_skill = 41; ///< STAT_TIMELIMIT_BOAT_SKILL
inline constexpr int32_t timelimit_fat_adjust = 42; ///< STAT_TIMELIMIT_FAT_ADJUST
inline constexpr int32_t timelimit_fat_adjust_strenuous = 43; ///< STAT_TIMELIMIT_FAT_ADJUST_STRENUOUS
inline constexpr int32_t timelimit_breath_underwater = 44; ///< STAT_TIMELIMIT_BREATH_UNDERWATER
inline constexpr int32_t timelimit_max_health = 45; ///< STAT_TIMELIMIT_MAX_HEALTH
inline constexpr int32_t timelimit_pistol_skill = 46; ///< STAT_TIMELIMIT_PISTOL_SKILL
inline constexpr int32_t timelimit_pistol_silenced_skill = 47; ///< STAT_TIMELIMIT_PISTOL_SILENCED_SKILL
inline constexpr int32_t timelimit_desert_eagle_skill = 48; ///< STAT_TIMELIMIT_DESERT_EAGLE_SKILL
inline constexpr int32_t timelimit_shotgun_skill = 49; ///< STAT_TIMELIMIT_SHOTGUN_SKILL
inline constexpr int32_t timelimit_sawnoff_shotgun_skill = 50; ///< STAT_TIMELIMIT_SAWNOFF_SHOTGUN_SKILL
inline constexpr int32_t timelimit_spas12_shotgun_skill = 51; ///< STAT_TIMELIMIT_SPAS12_SHOTGUN_SKILL
inline constexpr int32_t timelimit_micro_uzi_skill = 52; ///< STAT_TIMELIMIT_MICRO_UZI_SKILL
inline constexpr int32_t timelimit_mp5_skill = 53; ///< STAT_TIMELIMIT_MP5_SKILL
inline constexpr int32_t timelimit_m4_skill = 54; ///< STAT_TIMELIMIT_M4_SKILL
inline constexpr int32_t timelimit_ak47_skill = 55; ///< STAT_TIMELIMIT_AK47_SKILL
inline constexpr int32_t timelimit_sniperrifle_skill = 56; ///< STAT_TIMELIMIT_SNIPERRIFLE_SKILL
inline constexpr int32_t timelimit_death_health = 57; ///< STAT_TIMELIMIT_DEATH_HEALTH
inline constexpr int32_t timelimit_add_to_health = 58; ///< STAT_TIMELIMIT_ADD_TO_HEALTH
inline constexpr int32_t max_reaction_stats = 59; ///< MAX_REACTION_STATS
} // namespace gtasamf::game::stat_messages
namespace gtasamf::game::sets {
inline constexpr const entry (&stat_messages)[60] = ::gtasamf_game_set_stat_messages;
}

/// radar icons
namespace gtasamf::game::radar_sprites {
inline constexpr int32_t none = 0; ///< RADAR_SPRITE_NONE
inline constexpr int32_t border = 1; ///< RADAR_SPRITE_BORDER
inline constexpr int32_t centre = 2; ///< RADAR_SPRITE_CENTRE
inline constexpr int32_t map_here = 3; ///< RADAR_SPRITE_MAP_HERE
inline constexpr int32_t north = 4; ///< RADAR_SPRITE_NORTH
inline constexpr int32_t airyard = 5; ///< RADAR_SPRITE_AIRYARD
inline constexpr int32_t gun = 6; ///< RADAR_SPRITE_GUN
inline constexpr int32_t barbers = 7; ///< RADAR_SPRITE_BARBERS
inline constexpr int32_t big_smoke = 8; ///< RADAR_SPRITE_BIG_SMOKE
inline constexpr int32_t boatyard = 9; ///< RADAR_SPRITE_BOATYARD
inline constexpr int32_t burgershot = 10; ///< RADAR_SPRITE_BURGERSHOT
inline constexpr int32_t bulldozer = 11; ///< RADAR_SPRITE_BULLDOZER
inline constexpr int32_t cat_pink = 12; ///< RADAR_SPRITE_CAT_PINK
inline constexpr int32_t cesar = 13; ///< RADAR_SPRITE_CESAR
inline constexpr int32_t chicken = 14; ///< RADAR_SPRITE_CHICKEN
inline constexpr int32_t cj = 15; ///< RADAR_SPRITE_CJ
inline constexpr int32_t crash1 = 16; ///< RADAR_SPRITE_CRASH1
inline constexpr int32_t diner = 17; ///< RADAR_SPRITE_DINER
inline constexpr int32_t emmetgun = 18; ///< RADAR_SPRITE_EMMETGUN
inline constexpr int32_t enemyattack = 19; ///< RADAR_SPRITE_ENEMYATTACK
inline constexpr int32_t fire = 20; ///< RADAR_SPRITE_FIRE
inline constexpr int32_t girlfriend = 21; ///< RADAR_SPRITE_GIRLFRIEND
inline constexpr int32_t hospital = 22; ///< RADAR_SPRITE_HOSPITAL
inline constexpr int32_t loco = 23; ///< RADAR_SPRITE_LOCO
inline constexpr int32_t maddog = 24; ///< RADAR_SPRITE_MADDOG
inline constexpr int32_t mafia = 25; ///< RADAR_SPRITE_MAFIA
inline constexpr int32_t mcstrap = 26; ///< RADAR_SPRITE_MCSTRAP
inline constexpr int32_t mod_garage = 27; ///< RADAR_SPRITE_MOD_GARAGE
inline constexpr int32_t ogloc = 28; ///< RADAR_SPRITE_OGLOC
inline constexpr int32_t pizza = 29; ///< RADAR_SPRITE_PIZZA
inline constexpr int32_t police = 30; ///< RADAR_SPRITE_POLICE
inline constexpr int32_t property_green = 31; ///< RADAR_SPRITE_PROPERTY_GREEN
inline constexpr int32_t property_red = 32; ///< RADAR_SPRITE_PROPERTY_RED
inline constexpr int32_t race = 33; ///< RADAR_SPRITE_RACE
inline constexpr int32_t ryder = 34; ///< RADAR_SPRITE_RYDER
inline constexpr int32_t savehouse = 35; ///< RADAR_SPRITE_SAVEHOUSE
inline constexpr int32_t school = 36; ///< RADAR_SPRITE_SCHOOL
inline constexpr int32_t mystery = 37; ///< RADAR_SPRITE_MYSTERY
inline constexpr int32_t sweet = 38; ///< RADAR_SPRITE_SWEET
inline constexpr int32_t tattoo = 39; ///< RADAR_SPRITE_TATTOO
inline constexpr int32_t truth = 40; ///< RADAR_SPRITE_TRUTH
inline constexpr int32_t waypoint = 41; ///< RADAR_SPRITE_WAYPOINT
inline constexpr int32_t toreno_ranch = 42; ///< RADAR_SPRITE_TORENO_RANCH
inline constexpr int32_t triads = 43; ///< RADAR_SPRITE_TRIADS
inline constexpr int32_t triads_casino = 44; ///< RADAR_SPRITE_TRIADS_CASINO
inline constexpr int32_t tshirt = 45; ///< RADAR_SPRITE_TSHIRT
inline constexpr int32_t woozie = 46; ///< RADAR_SPRITE_WOOZIE
inline constexpr int32_t zero = 47; ///< RADAR_SPRITE_ZERO
inline constexpr int32_t date_disco = 48; ///< RADAR_SPRITE_DATE_DISCO
inline constexpr int32_t date_drink = 49; ///< RADAR_SPRITE_DATE_DRINK
inline constexpr int32_t date_food = 50; ///< RADAR_SPRITE_DATE_FOOD
inline constexpr int32_t truck = 51; ///< RADAR_SPRITE_TRUCK
inline constexpr int32_t cash = 52; ///< RADAR_SPRITE_CASH
inline constexpr int32_t flag = 53; ///< RADAR_SPRITE_FLAG
inline constexpr int32_t gym = 54; ///< RADAR_SPRITE_GYM
inline constexpr int32_t impound = 55; ///< RADAR_SPRITE_IMPOUND
inline constexpr int32_t runway_light = 56; ///< RADAR_SPRITE_RUNWAY_LIGHT
inline constexpr int32_t runway = 57; ///< RADAR_SPRITE_RUNWAY
inline constexpr int32_t gang_b = 58; ///< RADAR_SPRITE_GANG_B
inline constexpr int32_t gang_p = 59; ///< RADAR_SPRITE_GANG_P
inline constexpr int32_t gang_y = 60; ///< RADAR_SPRITE_GANG_Y
inline constexpr int32_t gang_n = 61; ///< RADAR_SPRITE_GANG_N
inline constexpr int32_t gang_g = 62; ///< RADAR_SPRITE_GANG_G
inline constexpr int32_t spray = 63; ///< RADAR_SPRITE_SPRAY
inline constexpr int32_t max_radar_sprite_blips = 64; ///< MAX_RADAR_SPRITE_BLIPS
} // namespace gtasamf::game::radar_sprites
namespace gtasamf::game::sets {
inline constexpr const entry (&radar_sprites)[65] = ::gtasamf_game_set_radar_sprites;
}

/// what a radar blip points at
namespace gtasamf::game::blip_types {
inline constexpr int32_t unused = 0; ///< BLIPTYPE_UNUSED
inline constexpr int32_t car = 1; ///< BLIPTYPE_CAR
inline constexpr int32_t char_ = 2; ///< BLIPTYPE_CHAR
inline constexpr int32_t object = 3; ///< BLIPTYPE_OBJECT
inline constexpr int32_t coords = 4; ///< BLIPTYPE_COORDS
inline constexpr int32_t contact = 5; ///< BLIPTYPE_CONTACT
inline constexpr int32_t searchlight = 6; ///< BLIPTYPE_SEARCHLIGHT
inline constexpr int32_t pickup = 7; ///< BLIPTYPE_PICKUP
inline constexpr int32_t airstrip = 8; ///< BLIPTYPE_AIRSTRIP
} // namespace gtasamf::game::blip_types
namespace gtasamf::game::sets {
inline constexpr const entry (&blip_types)[9] = ::gtasamf_game_set_blip_types;
}

/// where a blip shows (radar, marker, both)
namespace gtasamf::game::blip_displays {
inline constexpr int32_t neither = 0; ///< BLIPDISPLAY_NEITHER
inline constexpr int32_t markeronly = 1; ///< BLIPDISPLAY_MARKERONLY
inline constexpr int32_t bliponly = 2; ///< BLIPDISPLAY_BLIPONLY
inline constexpr int32_t both = 3; ///< BLIPDISPLAY_BOTH
} // namespace gtasamf::game::blip_displays
namespace gtasamf::game::sets {
inline constexpr const entry (&blip_displays)[4] = ::gtasamf_game_set_blip_displays;
}

/// a coordinate blip's colour scheme
namespace gtasamf::game::blip_appearances {
inline constexpr int32_t normal = 0; ///< COORD_BLIP_APPEARANCE_NORMAL
inline constexpr int32_t friend_ = 1; ///< COORD_BLIP_APPEARANCE_FRIEND
inline constexpr int32_t enemy = 2; ///< COORD_BLIP_APPEARANCE_ENEMY
} // namespace gtasamf::game::blip_appearances
namespace gtasamf::game::sets {
inline constexpr const entry (&blip_appearances)[3] = ::gtasamf_game_set_blip_appearances;
}

/// a blip above, below or level with the player
namespace gtasamf::game::blip_heights {
inline constexpr int32_t heigher_than_player = 0; ///< BLIP_HEIGHER_THAN_PLAYER
inline constexpr int32_t lower_than_player = 1; ///< BLIP_LOWER_THAN_PLAYER
inline constexpr int32_t level_to_player = 2; ///< BLIP_LEVEL_TO_PLAYER
} // namespace gtasamf::game::blip_heights
namespace gtasamf::game::sets {
inline constexpr const entry (&blip_heights)[3] = ::gtasamf_game_set_blip_heights;
}

/// kinds of vehicle (car, bike, heli...)
namespace gtasamf::game::vehicle_types {
inline constexpr int32_t none = -1; ///< VEHICLE_TYPE_NONE
inline constexpr int32_t car = 0; ///< VEHICLE_TYPE_CAR
inline constexpr int32_t monstertruck = 1; ///< VEHICLE_TYPE_MONSTERTRUCK
inline constexpr int32_t quadbike = 2; ///< VEHICLE_TYPE_QUADBIKE
inline constexpr int32_t heli = 3; ///< VEHICLE_TYPE_HELI
inline constexpr int32_t plane = 4; ///< VEHICLE_TYPE_PLANE
inline constexpr int32_t boat = 5; ///< VEHICLE_TYPE_BOAT
inline constexpr int32_t train = 6; ///< VEHICLE_TYPE_TRAIN
inline constexpr int32_t not_used = 7; ///< VEHICLE_TYPE_NOT_USED
inline constexpr int32_t fake_plane = 8; ///< VEHICLE_TYPE_FAKE_PLANE
inline constexpr int32_t bike = 9; ///< VEHICLE_TYPE_BIKE
inline constexpr int32_t bmx = 10; ///< VEHICLE_TYPE_BMX
inline constexpr int32_t trailer = 11; ///< VEHICLE_TYPE_TRAILER
} // namespace gtasamf::game::vehicle_types
namespace gtasamf::game::sets {
inline constexpr const entry (&vehicle_types)[13] = ::gtasamf_game_set_vehicle_types;
}

/// where a vehicle upgrade goes
namespace gtasamf::game::vehicle_upgrade_positions {
inline constexpr int32_t bonnet = 0; ///< VEH_UPGRADE_BONNET
inline constexpr int32_t bonnet_left = 1; ///< VEH_UPGRADE_BONNET_LEFT
inline constexpr int32_t bonnet_right = 2; ///< VEH_UPGRADE_BONNET_RIGHT
inline constexpr int32_t bonnet_damaged = 3; ///< VEH_UPGRADE_BONNET_DAMAGED
inline constexpr int32_t bonnet_left_damaged = 4; ///< VEH_UPGRADE_BONNET_LEFT_DAMAGED
inline constexpr int32_t bonnet_right_damaged = 5; ///< VEH_UPGRADE_BONNET_RIGHT_DAMAGED
inline constexpr int32_t spoiler = 6; ///< VEH_UPGRADE_SPOILER
inline constexpr int32_t spoiler_damaged = 7; ///< VEH_UPGRADE_SPOILER_DAMAGED
inline constexpr int32_t wing_left = 8; ///< VEH_UPGRADE_WING_LEFT
inline constexpr int32_t wing_right = 9; ///< VEH_UPGRADE_WING_RIGHT
inline constexpr int32_t frontbullbar = 10; ///< VEH_UPGRADE_FRONTBULLBAR
inline constexpr int32_t backbullbar = 11; ///< VEH_UPGRADE_BACKBULLBAR
inline constexpr int32_t frontlights = 12; ///< VEH_UPGRADE_FRONTLIGHTS
inline constexpr int32_t frontlights_damaged = 13; ///< VEH_UPGRADE_FRONTLIGHTS_DAMAGED
inline constexpr int32_t roof = 14; ///< VEH_UPGRADE_ROOF
inline constexpr int32_t nitro = 15; ///< VEH_UPGRADE_NITRO
inline constexpr int32_t hydraulics = 16; ///< VEH_UPGRADE_HYDRAULICS
inline constexpr int32_t stereo = 17; ///< VEH_UPGRADE_STEREO
inline constexpr int32_t max = 18; ///< VEH_UPGRADE_MAX
} // namespace gtasamf::game::vehicle_upgrade_positions
namespace gtasamf::game::sets {
inline constexpr const entry (&vehicle_upgrade_positions)[19] = ::gtasamf_game_set_vehicle_upgrade_positions;
}

/// the vehicle upgrade slots scripts use
namespace gtasamf::game::vehicle_upgrades {
inline constexpr int32_t bonnet = 0; ///< VEHICLE_UPGRADE_BONNET
inline constexpr int32_t bonnet_left_right = 1; ///< VEHICLE_UPGRADE_BONNET_LEFT_RIGHT
inline constexpr int32_t spoiler = 2; ///< VEHICLE_UPGRADE_SPOILER
inline constexpr int32_t wing = 3; ///< VEHICLE_UPGRADE_WING
inline constexpr int32_t front_bullbar = 4; ///< VEHICLE_UPGRADE_FRONT_BULLBAR
inline constexpr int32_t rear_bullbar = 5; ///< VEHICLE_UPGRADE_REAR_BULLBAR
inline constexpr int32_t front_lights = 6; ///< VEHICLE_UPGRADE_FRONT_LIGHTS
inline constexpr int32_t roof = 7; ///< VEHICLE_UPGRADE_ROOF
inline constexpr int32_t nitro = 8; ///< VEHICLE_UPGRADE_NITRO
inline constexpr int32_t hydraulics = 9; ///< VEHICLE_UPGRADE_HYDRAULICS
inline constexpr int32_t stereo = 10; ///< VEHICLE_UPGRADE_STEREO
inline constexpr int32_t vehicle_replacement_chassis = 11; ///< VEHICLE_REPLACEMENT_CHASSIS
inline constexpr int32_t vehicle_replacement_wheel = 12; ///< VEHICLE_REPLACEMENT_WHEEL
inline constexpr int32_t vehicle_replacement_exhaust = 13; ///< VEHICLE_REPLACEMENT_EXHAUST
inline constexpr int32_t vehicle_replacement_front_bumper = 14; ///< VEHICLE_REPLACEMENT_FRONT_BUMPER
inline constexpr int32_t vehicle_replacement_rear_bumper = 15; ///< VEHICLE_REPLACEMENT_REAR_BUMPER
inline constexpr int32_t vehicle_replacement_misc = 16; ///< VEHICLE_REPLACEMENT_MISC
} // namespace gtasamf::game::vehicle_upgrades
namespace gtasamf::game::sets {
inline constexpr const entry (&vehicle_upgrades)[17] = ::gtasamf_game_set_vehicle_upgrades;
}

/// handling.cfg's vehicle handling entries
namespace gtasamf::game::handling_ids {
inline constexpr int32_t landstal = 0; ///< VT_LANDSTAL
inline constexpr int32_t bravura = 1; ///< VT_BRAVURA
inline constexpr int32_t buffalo = 2; ///< VT_BUFFALO
inline constexpr int32_t linerun = 3; ///< VT_LINERUN
inline constexpr int32_t peren = 4; ///< VT_PEREN
inline constexpr int32_t sentinel = 5; ///< VT_SENTINEL
inline constexpr int32_t dumper = 6; ///< VT_DUMPER
inline constexpr int32_t firetruk = 7; ///< VT_FIRETRUK
inline constexpr int32_t trash = 8; ///< VT_TRASH
inline constexpr int32_t stretch = 9; ///< VT_STRETCH
inline constexpr int32_t manana = 10; ///< VT_MANANA
inline constexpr int32_t infernus = 11; ///< VT_INFERNUS
inline constexpr int32_t voodoo = 12; ///< VT_VOODOO
inline constexpr int32_t pony = 13; ///< VT_PONY
inline constexpr int32_t mule = 14; ///< VT_MULE
inline constexpr int32_t cheetah = 15; ///< VT_CHEETAH
inline constexpr int32_t ambulan = 16; ///< VT_AMBULAN
inline constexpr int32_t moonbeam = 17; ///< VT_MOONBEAM
inline constexpr int32_t esperant = 18; ///< VT_ESPERANT
inline constexpr int32_t taxi = 19; ///< VT_TAXI
inline constexpr int32_t washington = 20; ///< VT_WASHINGTON
inline constexpr int32_t bobcat = 21; ///< VT_BOBCAT
inline constexpr int32_t mrwhoop = 22; ///< VT_MRWHOOP
inline constexpr int32_t bfinject = 23; ///< VT_BFINJECT
inline constexpr int32_t premier = 24; ///< VT_PREMIER
inline constexpr int32_t enforcer = 25; ///< VT_ENFORCER
inline constexpr int32_t securica = 26; ///< VT_SECURICA
inline constexpr int32_t banshee = 27; ///< VT_BANSHEE
inline constexpr int32_t bus = 28; ///< VT_BUS
inline constexpr int32_t rhino = 29; ///< VT_RHINO
inline constexpr int32_t barracks = 30; ///< VT_BARRACKS
inline constexpr int32_t hotknife = 31; ///< VT_HOTKNIFE
inline constexpr int32_t artict1 = 32; ///< VT_ARTICT1
inline constexpr int32_t previon = 33; ///< VT_PREVION
inline constexpr int32_t coach = 34; ///< VT_COACH
inline constexpr int32_t cabbie = 35; ///< VT_CABBIE
inline constexpr int32_t stallion = 36; ///< VT_STALLION
inline constexpr int32_t rumpo = 37; ///< VT_RUMPO
inline constexpr int32_t rcbandit = 38; ///< VT_RCBANDIT
inline constexpr int32_t romero = 39; ///< VT_ROMERO
inline constexpr int32_t packer = 40; ///< VT_PACKER
inline constexpr int32_t monster = 41; ///< VT_MONSTER
inline constexpr int32_t admiral = 42; ///< VT_ADMIRAL
inline constexpr int32_t tram = 43; ///< VT_TRAM
inline constexpr int32_t airtrain = 44; ///< VT_AIRTRAIN
inline constexpr int32_t artict2 = 45; ///< VT_ARTICT2
inline constexpr int32_t turismo = 46; ///< VT_TURISMO
inline constexpr int32_t flatbed = 47; ///< VT_FLATBED
inline constexpr int32_t yankee = 48; ///< VT_YANKEE
inline constexpr int32_t golfcart = 49; ///< VT_GOLFCART
inline constexpr int32_t solair = 50; ///< VT_SOLAIR
inline constexpr int32_t topfun = 51; ///< VT_TOPFUN
inline constexpr int32_t glendale = 52; ///< VT_GLENDALE
inline constexpr int32_t oceanic = 53; ///< VT_OCEANIC
inline constexpr int32_t patriot = 54; ///< VT_PATRIOT
inline constexpr int32_t hermes = 55; ///< VT_HERMES
inline constexpr int32_t sabre = 56; ///< VT_SABRE
inline constexpr int32_t zr350 = 57; ///< VT_ZR350
inline constexpr int32_t walton = 58; ///< VT_WALTON
inline constexpr int32_t regina = 59; ///< VT_REGINA
inline constexpr int32_t comet = 60; ///< VT_COMET
inline constexpr int32_t burrito = 61; ///< VT_BURRITO
inline constexpr int32_t camper = 62; ///< VT_CAMPER
inline constexpr int32_t baggage = 63; ///< VT_BAGGAGE
inline constexpr int32_t dozer = 64; ///< VT_DOZER
inline constexpr int32_t rancher = 65; ///< VT_RANCHER
inline constexpr int32_t fbirancher = 66; ///< VT_FBIRANCHER
inline constexpr int32_t virgo = 67; ///< VT_VIRGO
inline constexpr int32_t greenwood = 68; ///< VT_GREENWOOD
inline constexpr int32_t hotring = 69; ///< VT_HOTRING
inline constexpr int32_t sandking = 70; ///< VT_SANDKING
inline constexpr int32_t blistac = 71; ///< VT_BLISTAC
inline constexpr int32_t boxville = 72; ///< VT_BOXVILLE
inline constexpr int32_t benson = 73; ///< VT_BENSON
inline constexpr int32_t mesa = 74; ///< VT_MESA
inline constexpr int32_t bloodra = 75; ///< VT_BLOODRA
inline constexpr int32_t bloodrb = 76; ///< VT_BLOODRB
inline constexpr int32_t supergt = 77; ///< VT_SUPERGT
inline constexpr int32_t elegant = 78; ///< VT_ELEGANT
inline constexpr int32_t journey = 79; ///< VT_JOURNEY
inline constexpr int32_t petrol = 80; ///< VT_PETROL
inline constexpr int32_t rdtrain = 81; ///< VT_RDTRAIN
inline constexpr int32_t nebula = 82; ///< VT_NEBULA
inline constexpr int32_t majestic = 83; ///< VT_MAJESTIC
inline constexpr int32_t buccanee = 84; ///< VT_BUCCANEE
inline constexpr int32_t cement = 85; ///< VT_CEMENT
inline constexpr int32_t towtruck = 86; ///< VT_TOWTRUCK
inline constexpr int32_t fortune = 87; ///< VT_FORTUNE
inline constexpr int32_t cadrona = 88; ///< VT_CADRONA
inline constexpr int32_t fbitruck = 89; ///< VT_FBITRUCK
inline constexpr int32_t willard = 90; ///< VT_WILLARD
inline constexpr int32_t forklift = 91; ///< VT_FORKLIFT
inline constexpr int32_t tractor = 92; ///< VT_TRACTOR
inline constexpr int32_t combine = 93; ///< VT_COMBINE
inline constexpr int32_t feltzer = 94; ///< VT_FELTZER
inline constexpr int32_t remington = 95; ///< VT_REMINGTON
inline constexpr int32_t slamvan = 96; ///< VT_SLAMVAN
inline constexpr int32_t blade = 97; ///< VT_BLADE
inline constexpr int32_t freight = 98; ///< VT_FREIGHT
inline constexpr int32_t streak = 99; ///< VT_STREAK
inline constexpr int32_t vincent = 100; ///< VT_VINCENT
inline constexpr int32_t bullet = 101; ///< VT_BULLET
inline constexpr int32_t clover = 102; ///< VT_CLOVER
inline constexpr int32_t sadler = 103; ///< VT_SADLER
inline constexpr int32_t ranger = 104; ///< VT_RANGER
inline constexpr int32_t hustler = 105; ///< VT_HUSTLER
inline constexpr int32_t intruder = 106; ///< VT_INTRUDER
inline constexpr int32_t primo = 107; ///< VT_PRIMO
inline constexpr int32_t tampa = 108; ///< VT_TAMPA
inline constexpr int32_t sunrise = 109; ///< VT_SUNRISE
inline constexpr int32_t merit = 110; ///< VT_MERIT
inline constexpr int32_t utility = 111; ///< VT_UTILITY
inline constexpr int32_t yosemite = 112; ///< VT_YOSEMITE
inline constexpr int32_t windsor = 113; ///< VT_WINDSOR
inline constexpr int32_t monster_a = 114; ///< VT_MONSTER_A
inline constexpr int32_t monster_b = 115; ///< VT_MONSTER_B
inline constexpr int32_t uranus = 116; ///< VT_URANUS
inline constexpr int32_t jester = 117; ///< VT_JESTER
inline constexpr int32_t sultan = 118; ///< VT_SULTAN
inline constexpr int32_t stratum = 119; ///< VT_STRATUM
inline constexpr int32_t elegy = 120; ///< VT_ELEGY
inline constexpr int32_t tiger = 121; ///< VT_TIGER
inline constexpr int32_t flash = 122; ///< VT_FLASH
inline constexpr int32_t tahoma = 123; ///< VT_TAHOMA
inline constexpr int32_t savanna = 124; ///< VT_SAVANNA
inline constexpr int32_t bandito = 125; ///< VT_BANDITO
inline constexpr int32_t freiflat = 126; ///< VT_FREIFLAT
inline constexpr int32_t streakc = 127; ///< VT_STREAKC
inline constexpr int32_t kart = 128; ///< VT_KART
inline constexpr int32_t mower = 129; ///< VT_MOWER
inline constexpr int32_t dune = 130; ///< VT_DUNE
inline constexpr int32_t sweeper = 131; ///< VT_SWEEPER
inline constexpr int32_t broadway = 132; ///< VT_BROADWAY
inline constexpr int32_t tornado = 133; ///< VT_TORNADO
inline constexpr int32_t dft30 = 134; ///< VT_DFT30
inline constexpr int32_t huntley = 135; ///< VT_HUNTLEY
inline constexpr int32_t stafford = 136; ///< VT_STAFFORD
inline constexpr int32_t newsvan = 137; ///< VT_NEWSVAN
inline constexpr int32_t tug = 138; ///< VT_TUG
inline constexpr int32_t petrotr = 139; ///< VT_PETROTR
inline constexpr int32_t emperor = 140; ///< VT_EMPEROR
inline constexpr int32_t float_ = 141; ///< VT_FLOAT
inline constexpr int32_t euros = 142; ///< VT_EUROS
inline constexpr int32_t hotdog = 143; ///< VT_HOTDOG
inline constexpr int32_t club = 144; ///< VT_CLUB
inline constexpr int32_t artict3 = 145; ///< VT_ARTICT3
inline constexpr int32_t rccam = 146; ///< VT_RCCAM
inline constexpr int32_t police_sf = 147; ///< VT_POLICE_SF
inline constexpr int32_t police_ls = 148; ///< VT_POLICE_LS
inline constexpr int32_t police_vg = 149; ///< VT_POLICE_VG
inline constexpr int32_t polranger = 150; ///< VT_POLRANGER
inline constexpr int32_t picador = 151; ///< VT_PICADOR
inline constexpr int32_t swatvan = 152; ///< VT_SWATVAN
inline constexpr int32_t alpha = 153; ///< VT_ALPHA
inline constexpr int32_t pheonix = 154; ///< VT_PHEONIX
inline constexpr int32_t bagboxa = 155; ///< VT_BAGBOXA
inline constexpr int32_t bagboxb = 156; ///< VT_BAGBOXB
inline constexpr int32_t tugstair = 157; ///< VT_TUGSTAIR
inline constexpr int32_t boxburg = 158; ///< VT_BOXBURG
inline constexpr int32_t farmtr1 = 159; ///< VT_FARMTR1
inline constexpr int32_t utiltr1 = 160; ///< VT_UTILTR1
inline constexpr int32_t roller = 161; ///< VT_ROLLER
inline constexpr int32_t bike = 162; ///< VT_BIKE
inline constexpr int32_t moped = 163; ///< VT_MOPED
inline constexpr int32_t dirtbike = 164; ///< VT_DIRTBIKE
inline constexpr int32_t fcr900 = 165; ///< VT_FCR900
inline constexpr int32_t nrg500 = 166; ///< VT_NRG500
inline constexpr int32_t hpv1000 = 167; ///< VT_HPV1000
inline constexpr int32_t bf400 = 168; ///< VT_BF400
inline constexpr int32_t wayfarer = 169; ///< VT_WAYFARER
inline constexpr int32_t quadbike = 170; ///< VT_QUADBIKE
inline constexpr int32_t bmx = 171; ///< VT_BMX
inline constexpr int32_t chopperbike = 172; ///< VT_CHOPPERBIKE
inline constexpr int32_t mtb = 173; ///< VT_MTB
inline constexpr int32_t freeway = 174; ///< VT_FREEWAY
inline constexpr int32_t predator = 175; ///< VT_PREDATOR
inline constexpr int32_t speeder = 176; ///< VT_SPEEDER
inline constexpr int32_t reefer = 177; ///< VT_REEFER
inline constexpr int32_t rio = 178; ///< VT_RIO
inline constexpr int32_t squalo = 179; ///< VT_SQUALO
inline constexpr int32_t tropic = 180; ///< VT_TROPIC
inline constexpr int32_t coastguard = 181; ///< VT_COASTGUARD
inline constexpr int32_t dinghy = 182; ///< VT_DINGHY
inline constexpr int32_t marquis = 183; ///< VT_MARQUIS
inline constexpr int32_t cupboat = 184; ///< VT_CUPBOAT
inline constexpr int32_t launch = 185; ///< VT_LAUNCH
inline constexpr int32_t seaplane = 186; ///< VT_SEAPLANE
inline constexpr int32_t vortex = 187; ///< VT_VORTEX
inline constexpr int32_t rustler = 188; ///< VT_RUSTLER
inline constexpr int32_t beagle = 189; ///< VT_BEAGLE
inline constexpr int32_t cropdust = 190; ///< VT_CROPDUST
inline constexpr int32_t stunt = 191; ///< VT_STUNT
inline constexpr int32_t shamal = 192; ///< VT_SHAMAL
inline constexpr int32_t hydra = 193; ///< VT_HYDRA
inline constexpr int32_t nevada = 194; ///< VT_NEVADA
inline constexpr int32_t at400 = 195; ///< VT_AT400
inline constexpr int32_t androm = 196; ///< VT_ANDROM
inline constexpr int32_t dodo = 197; ///< VT_DODO
inline constexpr int32_t sparrow = 198; ///< VT_SPARROW
inline constexpr int32_t seasparrow = 199; ///< VT_SEASPARROW
inline constexpr int32_t maverick = 200; ///< VT_MAVERICK
inline constexpr int32_t coastmav = 201; ///< VT_COASTMAV
inline constexpr int32_t policemav = 202; ///< VT_POLICEMAV
inline constexpr int32_t hunter = 203; ///< VT_HUNTER
inline constexpr int32_t leviathn = 204; ///< VT_LEVIATHN
inline constexpr int32_t cargobob = 205; ///< VT_CARGOBOB
inline constexpr int32_t raindanc = 206; ///< VT_RAINDANC
inline constexpr int32_t rcbaron = 207; ///< VT_RCBARON
inline constexpr int32_t rcgoblin = 208; ///< VT_RCGOBLIN
inline constexpr int32_t rcraider = 209; ///< VT_RCRAIDER
inline constexpr int32_t max = 210; ///< VT_MAX
} // namespace gtasamf::game::handling_ids
namespace gtasamf::game::sets {
inline constexpr const entry (&handling_ids)[211] = ::gtasamf_game_set_handling_ids;
}

/// handling.cfg's handling flags (bits)
namespace gtasamf::game::handling_flags {
inline constexpr int32_t _1gear_boost = 1; ///< HF_1GEAR_BOOST
inline constexpr int32_t _2gear_boost = 2; ///< HF_2GEAR_BOOST
inline constexpr int32_t npc_anti_roll = 4; ///< HF_NPC_ANTI_ROLL
inline constexpr int32_t npc_neutral_handling = 8; ///< HF_NPC_NEUTRAL_HANDLING
inline constexpr int32_t no_handbrake = 16; ///< HF_NO_HANDBRAKE
inline constexpr int32_t steer_rearwheels = 32; ///< HF_STEER_REARWHEELS
inline constexpr int32_t handbrake_rearwheelsteer = 64; ///< HF_HANDBRAKE_REARWHEELSTEER
inline constexpr int32_t alt_steering_option = 128; ///< HF_ALT_STEERING_OPTION
inline constexpr int32_t wheel_f_narrow_x2 = 256; ///< HF_WHEEL_F_NARROW_X2
inline constexpr int32_t wheel_f_narrow = 512; ///< HF_WHEEL_F_NARROW
inline constexpr int32_t wheel_f_wide = 1024; ///< HF_WHEEL_F_WIDE
inline constexpr int32_t wheel_f_wide_x2 = 2048; ///< HF_WHEEL_F_WIDE_X2
inline constexpr int32_t wheel_r_narrow_x2 = 4096; ///< HF_WHEEL_R_NARROW_X2
inline constexpr int32_t wheel_r_narrow = 8192; ///< HF_WHEEL_R_NARROW
inline constexpr int32_t wheel_r_wide = 16384; ///< HF_WHEEL_R_WIDE
inline constexpr int32_t wheel_r_wide_x2 = 32768; ///< HF_WHEEL_R_WIDE_X2
inline constexpr int32_t hydraulics_geometry = 65536; ///< HF_HYDRAULICS_GEOMETRY
inline constexpr int32_t hydraulics_installed = 131072; ///< HF_HYDRAULICS_INSTALLED
inline constexpr int32_t hydraulics_not_available = 262144; ///< HF_HYDRAULICS_NOT_AVAILABLE
inline constexpr int32_t nos_installed = 524288; ///< HF_NOS_INSTALLED
inline constexpr int32_t offroad_abilities = 1048576; ///< HF_OFFROAD_ABILITIES
inline constexpr int32_t offroad_abilities_x2 = 2097152; ///< HF_OFFROAD_ABILITIES_X2
inline constexpr int32_t halogen_lights = 4194304; ///< HF_HALOGEN_LIGHTS
inline constexpr int32_t process_rearwheel_1st = 8388608; ///< HF_PROCESS_REARWHEEL_1ST
inline constexpr int32_t use_topspeed_limit = 16777216; ///< HF_USE_TOPSPEED_LIMIT
inline constexpr int32_t low_rider = 33554432; ///< HF_LOW_RIDER
inline constexpr int32_t street_racer = 67108864; ///< HF_STREET_RACER
inline constexpr int32_t swinging_chassis = 268435456; ///< HF_SWINGING_CHASSIS
inline constexpr int32_t last_available_flag = (-2147483647 - 1); ///< HF_LAST_AVAILABLE_FLAG
} // namespace gtasamf::game::handling_flags
namespace gtasamf::game::sets {
inline constexpr const entry (&handling_flags)[29] = ::gtasamf_game_set_handling_flags;
}

/// handling.cfg's model flags (bits)
namespace gtasamf::game::vehicle_model_flags {
inline constexpr int32_t is_van = 1; ///< MF_IS_VAN
inline constexpr int32_t is_bus = 2; ///< MF_IS_BUS
inline constexpr int32_t is_low = 4; ///< MF_IS_LOW
inline constexpr int32_t is_big = 8; ///< MF_IS_BIG
inline constexpr int32_t reverse_bonnet = 16; ///< MF_REVERSE_BONNET
inline constexpr int32_t hanging_boot = 32; ///< MF_HANGING_BOOT
inline constexpr int32_t tailgate_boot = 64; ///< MF_TAILGATE_BOOT
inline constexpr int32_t noswing_boot = 128; ///< MF_NOSWING_BOOT
inline constexpr int32_t no_doors = 256; ///< MF_NO_DOORS
inline constexpr int32_t tandem_seating = 512; ///< MF_TANDEM_SEATING
inline constexpr int32_t sit_in_boat = 1024; ///< MF_SIT_IN_BOAT
inline constexpr int32_t convertible = 2048; ///< MF_CONVERTIBLE
inline constexpr int32_t no_exhaust = 4096; ///< MF_NO_EXHAUST
inline constexpr int32_t double_exhaust = 8192; ///< MF_DOUBLE_EXHAUST
inline constexpr int32_t no_1stperson_lookbehind = 16384; ///< MF_NO_1STPERSON_LOOKBEHIND
inline constexpr int32_t force_doors_check = 32768; ///< MF_FORCE_DOORS_CHECK
inline constexpr int32_t axle_f_notilt = 65536; ///< MF_AXLE_F_NOTILT
inline constexpr int32_t axle_f_solid = 131072; ///< MF_AXLE_F_SOLID
inline constexpr int32_t axle_f_mcpherson = 262144; ///< MF_AXLE_F_MCPHERSON
inline constexpr int32_t axle_f_reversetilt = 524288; ///< MF_AXLE_F_REVERSETILT
inline constexpr int32_t axle_r_notilt = 1048576; ///< MF_AXLE_R_NOTILT
inline constexpr int32_t axle_r_solid = 2097152; ///< MF_AXLE_R_SOLID
inline constexpr int32_t axle_r_mcpherson = 4194304; ///< MF_AXLE_R_MCPHERSON
inline constexpr int32_t axle_r_reversetilt = 8388608; ///< MF_AXLE_R_REVERSETILT
inline constexpr int32_t is_bike = 16777216; ///< MF_IS_BIKE
inline constexpr int32_t is_heli = 33554432; ///< MF_IS_HELI
inline constexpr int32_t is_plane = 67108864; ///< MF_IS_PLANE
inline constexpr int32_t is_boat = 134217728; ///< MF_IS_BOAT
inline constexpr int32_t no_panel_bouncing = 268435456; ///< MF_NO_PANEL_BOUNCING
inline constexpr int32_t double_rear_wheels = 536870912; ///< MF_DOUBLE_REAR_WHEELS
inline constexpr int32_t force_grnd_clearance = 1073741824; ///< MF_FORCE_GRND_CLEARANCE
inline constexpr int32_t is_hatchback = (-2147483647 - 1); ///< MF_IS_HATCHBACK
} // namespace gtasamf::game::vehicle_model_flags
namespace gtasamf::game::sets {
inline constexpr const entry (&vehicle_model_flags)[32] = ::gtasamf_game_set_vehicle_model_flags;
}

/// a vehicle's door lock state
namespace gtasamf::game::car_lock_states {
inline constexpr int32_t none = 0; ///< CARLOCK_NONE
inline constexpr int32_t unlocked = 1; ///< CARLOCK_UNLOCKED
inline constexpr int32_t locked = 2; ///< CARLOCK_LOCKED
inline constexpr int32_t lockout_player_only = 3; ///< CARLOCK_LOCKOUT_PLAYER_ONLY
inline constexpr int32_t locked_player_inside = 4; ///< CARLOCK_LOCKED_PLAYER_INSIDE
inline constexpr int32_t locked_initially = 5; ///< CARLOCK_LOCKED_INITIALLY
inline constexpr int32_t force_shut_doors = 6; ///< CARLOCK_FORCE_SHUT_DOORS
inline constexpr int32_t locked_but_can_be_damaged = 7; ///< CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED
} // namespace gtasamf::game::car_lock_states
namespace gtasamf::game::sets {
inline constexpr const entry (&car_lock_states)[8] = ::gtasamf_game_set_car_lock_states;
}

/// flying vehicles' flight models
namespace gtasamf::game::flight_models {
inline constexpr int32_t dodo = 0; ///< FLIGHTMODEL_DODO
inline constexpr int32_t rcplane = 1; ///< FLIGHTMODEL_RCPLANE
inline constexpr int32_t rcheli = 2; ///< FLIGHTMODEL_RCHELI
inline constexpr int32_t plane = 3; ///< FLIGHTMODEL_PLANE
inline constexpr int32_t plane_lowpower = 4; ///< FLIGHTMODEL_PLANE_LOWPOWER
inline constexpr int32_t plane_glider = 5; ///< FLIGHTMODEL_PLANE_GLIDER
inline constexpr int32_t heli = 6; ///< FLIGHTMODEL_HELI
inline constexpr int32_t heli2 = 7; ///< FLIGHTMODEL_HELI2
inline constexpr int32_t autogyro = 8; ///< FLIGHTMODEL_AUTOGYRO
} // namespace gtasamf::game::flight_models
namespace gtasamf::game::sets {
inline constexpr const entry (&flight_models)[9] = ::gtasamf_game_set_flight_models;
}

/// a wheel's damage state
namespace gtasamf::game::wheel_states {
inline constexpr int32_t intact = 0; ///< DT_WHEEL_INTACT
inline constexpr int32_t burst = 1; ///< DT_WHEEL_BURST
inline constexpr int32_t missing = 2; ///< DT_WHEEL_MISSING
} // namespace gtasamf::game::wheel_states
namespace gtasamf::game::sets {
inline constexpr const entry (&wheel_states)[3] = ::gtasamf_game_set_wheel_states;
}

/// a door's damage state
namespace gtasamf::game::door_states {
inline constexpr int32_t intact = 0; ///< DT_DOOR_INTACT
inline constexpr int32_t swinging_free = 1; ///< DT_DOOR_SWINGING_FREE
inline constexpr int32_t bashed = 2; ///< DT_DOOR_BASHED
inline constexpr int32_t bashed_and_swinging_free = 3; ///< DT_DOOR_BASHED_AND_SWINGING_FREE
inline constexpr int32_t missing = 4; ///< DT_DOOR_MISSING
} // namespace gtasamf::game::door_states
namespace gtasamf::game::sets {
inline constexpr const entry (&door_states)[5] = ::gtasamf_game_set_door_states;
}

/// a light's damage state
namespace gtasamf::game::light_states {
inline constexpr int32_t ok = 0; ///< DT_LIGHT_OK
inline constexpr int32_t smashed = 1; ///< DT_LIGHT_SMASHED
} // namespace gtasamf::game::light_states
namespace gtasamf::game::sets {
inline constexpr const entry (&light_states)[2] = ::gtasamf_game_set_light_states;
}

/// a panel's damage state
namespace gtasamf::game::panel_states {
inline constexpr int32_t intact = 0; ///< DT_PANEL_INTACT
inline constexpr int32_t bashed = 1; ///< DT_PANEL_BASHED
inline constexpr int32_t bashed2 = 2; ///< DT_PANEL_BASHED2
inline constexpr int32_t missing = 3; ///< DT_PANEL_MISSING
} // namespace gtasamf::game::panel_states
namespace gtasamf::game::sets {
inline constexpr const entry (&panel_states)[4] = ::gtasamf_game_set_panel_states;
}

/// a vehicle's wheels, for its damage
namespace gtasamf::game::wheels {
inline constexpr int32_t front_left_wheel = 0; ///< FRONT_LEFT_WHEEL
inline constexpr int32_t rear_left_wheel = 1; ///< REAR_LEFT_WHEEL
inline constexpr int32_t front_right_wheel = 2; ///< FRONT_RIGHT_WHEEL
inline constexpr int32_t rear_right_wheel = 3; ///< REAR_RIGHT_WHEEL
inline constexpr int32_t max_wheels = 4; ///< MAX_WHEELS
} // namespace gtasamf::game::wheels
namespace gtasamf::game::sets {
inline constexpr const entry (&wheels)[5] = ::gtasamf_game_set_wheels;
}

/// a vehicle's doors, bonnet and boot, for its damage
namespace gtasamf::game::doors {
inline constexpr int32_t bonnet = 0; ///< BONNET
inline constexpr int32_t boot = 1; ///< BOOT
inline constexpr int32_t front_left_door = 2; ///< FRONT_LEFT_DOOR
inline constexpr int32_t front_right_door = 3; ///< FRONT_RIGHT_DOOR
inline constexpr int32_t rear_left_door = 4; ///< REAR_LEFT_DOOR
inline constexpr int32_t rear_right_door = 5; ///< REAR_RIGHT_DOOR
inline constexpr int32_t max_doors = 6; ///< MAX_DOORS
} // namespace gtasamf::game::doors
namespace gtasamf::game::sets {
inline constexpr const entry (&doors)[7] = ::gtasamf_game_set_doors;
}

/// a vehicle's panels, for its damage
namespace gtasamf::game::panels {
inline constexpr int32_t front_left_panel = 0; ///< FRONT_LEFT_PANEL
inline constexpr int32_t front_right_panel = 1; ///< FRONT_RIGHT_PANEL
inline constexpr int32_t rear_left_panel = 2; ///< REAR_LEFT_PANEL
inline constexpr int32_t rear_right_panel = 3; ///< REAR_RIGHT_PANEL
inline constexpr int32_t windscreen_panel = 4; ///< WINDSCREEN_PANEL
inline constexpr int32_t front_bumper = 5; ///< FRONT_BUMPER
inline constexpr int32_t rear_bumper = 6; ///< REAR_BUMPER
inline constexpr int32_t max_panels = 7; ///< MAX_PANELS
} // namespace gtasamf::game::panels
namespace gtasamf::game::sets {
inline constexpr const entry (&panels)[8] = ::gtasamf_game_set_panels;
}

/// a vehicle's lights, for its damage
namespace gtasamf::game::lights {
inline constexpr int32_t left_headlight = 0; ///< LEFT_HEADLIGHT
inline constexpr int32_t right_headlight = 1; ///< RIGHT_HEADLIGHT
inline constexpr int32_t left_tail_light = 2; ///< LEFT_TAIL_LIGHT
inline constexpr int32_t right_tail_light = 3; ///< RIGHT_TAIL_LIGHT
inline constexpr int32_t max_lights = 4; ///< MAX_LIGHTS
} // namespace gtasamf::game::lights
namespace gtasamf::game::sets {
inline constexpr const entry (&lights)[5] = ::gtasamf_game_set_lights;
}

/// what a car's driver is told to do
namespace gtasamf::game::car_missions {
inline constexpr int32_t none = 0; ///< MISSION_NONE
inline constexpr int32_t cruise = 1; ///< MISSION_CRUISE
inline constexpr int32_t ramplayer_faraway = 2; ///< MISSION_RAMPLAYER_FARAWAY
inline constexpr int32_t ramplayer_close = 3; ///< MISSION_RAMPLAYER_CLOSE
inline constexpr int32_t blockplayer_faraway = 4; ///< MISSION_BLOCKPLAYER_FARAWAY
inline constexpr int32_t blockplayer_close = 5; ///< MISSION_BLOCKPLAYER_CLOSE
inline constexpr int32_t blockplayer_handbrakestop = 6; ///< MISSION_BLOCKPLAYER_HANDBRAKESTOP
inline constexpr int32_t waitfordeletion = 7; ///< MISSION_WAITFORDELETION
inline constexpr int32_t gotocoordinates = 8; ///< MISSION_GOTOCOORDINATES
inline constexpr int32_t gotocoordinates_straightline = 9; ///< MISSION_GOTOCOORDINATES_STRAIGHTLINE
inline constexpr int32_t emergencyvehicle_stop = 10; ///< MISSION_EMERGENCYVEHICLE_STOP
inline constexpr int32_t stop_forever = 11; ///< MISSION_STOP_FOREVER
inline constexpr int32_t gotocoordinates_accurate = 12; ///< MISSION_GOTOCOORDINATES_ACCURATE
inline constexpr int32_t gotocoordinates_straightline_accurate = 13; ///< MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE
inline constexpr int32_t gotocoordinates_asthecrowswims = 14; ///< MISSION_GOTOCOORDINATES_ASTHECROWSWIMS
inline constexpr int32_t ramcar_faraway = 15; ///< MISSION_RAMCAR_FARAWAY
inline constexpr int32_t ramcar_close = 16; ///< MISSION_RAMCAR_CLOSE
inline constexpr int32_t blockcar_faraway = 17; ///< MISSION_BLOCKCAR_FARAWAY
inline constexpr int32_t blockcar_close = 18; ///< MISSION_BLOCKCAR_CLOSE
inline constexpr int32_t blockcar_handbrakestop = 19; ///< MISSION_BLOCKCAR_HANDBRAKESTOP
inline constexpr int32_t heli_flytocoors = 20; ///< MISSION_HELI_FLYTOCOORS
inline constexpr int32_t boat_attackplayer = 21; ///< MISSION_BOAT_ATTACKPLAYER
inline constexpr int32_t plane_flytocoors = 22; ///< MISSION_PLANE_FLYTOCOORS
inline constexpr int32_t heli_attack_player = 23; ///< MISSION_HELI_ATTACK_PLAYER
inline constexpr int32_t slowly_drive_towards_player_1 = 24; ///< MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1
inline constexpr int32_t slowly_drive_towards_player_2 = 25; ///< MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2
inline constexpr int32_t blockplayer_forwardandback = 26; ///< MISSION_BLOCKPLAYER_FORWARDANDBACK
inline constexpr int32_t protection_rear = 27; ///< MISSION_PROTECTION_REAR
inline constexpr int32_t protection_front = 28; ///< MISSION_PROTECTION_FRONT
inline constexpr int32_t escort_left = 29; ///< MISSION_ESCORT_LEFT
inline constexpr int32_t escort_right = 30; ///< MISSION_ESCORT_RIGHT
inline constexpr int32_t escort_rear = 31; ///< MISSION_ESCORT_REAR
inline constexpr int32_t escort_front = 32; ///< MISSION_ESCORT_FRONT
inline constexpr int32_t gotocoordinates_racing = 33; ///< MISSION_GOTOCOORDINATES_RACING
inline constexpr int32_t follow_recorded_path = 34; ///< MISSION_FOLLOW_RECORDED_PATH
inline constexpr int32_t plane_attack_player = 35; ///< MISSION_PLANE_ATTACK_PLAYER
inline constexpr int32_t plane_flyindirection = 36; ///< MISSION_PLANE_FLYINDIRECTION
inline constexpr int32_t plane_follow_entity = 37; ///< MISSION_PLANE_FOLLOW_ENTITY
inline constexpr int32_t heli_flyindirection = 38; ///< MISSION_HELI_FLYINDIRECTION
inline constexpr int32_t heli_follow_entity = 39; ///< MISSION_HELI_FOLLOW_ENTITY
inline constexpr int32_t heli_police_behaviour = 40; ///< MISSION_HELI_POLICE_BEHAVIOUR
inline constexpr int32_t heli_news_behaviour = 41; ///< MISSION_HELI_NEWS_BEHAVIOUR
inline constexpr int32_t heli_fly_away_from_player = 42; ///< MISSION_HELI_FLY_AWAY_FROM_PLAYER
inline constexpr int32_t approachplayer_faraway = 43; ///< MISSION_APPROACHPLAYER_FARAWAY
inline constexpr int32_t approachplayer_close = 44; ///< MISSION_APPROACHPLAYER_CLOSE
inline constexpr int32_t park_perpendicular = 45; ///< MISSION_PARK_PERPENDICULAR
inline constexpr int32_t park_parallel = 46; ///< MISSION_PARK_PARALLEL
inline constexpr int32_t heli_land = 47; ///< MISSION_HELI_LAND
inline constexpr int32_t heli_land_touching_down = 48; ///< MISSION_HELI_LAND_TOUCHING_DOWN
inline constexpr int32_t park_perpendicular_2 = 49; ///< MISSION_PARK_PERPENDICULAR_2
inline constexpr int32_t park_parallel_2 = 50; ///< MISSION_PARK_PARALLEL_2
inline constexpr int32_t heli_keep_entity_in_view = 51; ///< MISSION_HELI_KEEP_ENTITY_IN_VIEW
inline constexpr int32_t followcar_faraway = 52; ///< MISSION_FOLLOWCAR_FARAWAY
inline constexpr int32_t followcar_close = 53; ///< MISSION_FOLLOWCAR_CLOSE
inline constexpr int32_t killped_faraway = 54; ///< MISSION_KILLPED_FARAWAY
inline constexpr int32_t killped_close = 55; ///< MISSION_KILLPED_CLOSE
inline constexpr int32_t heli_attack_player_fly_away = 56; ///< MISSION_HELI_ATTACK_PLAYER_FLY_AWAY
inline constexpr int32_t plane_crash_and_burn = 57; ///< MISSION_PLANE_CRASH_AND_BURN
inline constexpr int32_t heli_crash_and_burn = 58; ///< MISSION_HELI_CRASH_AND_BURN
inline constexpr int32_t plane_attack_player_police = 59; ///< MISSION_PLANE_ATTACK_PLAYER_POLICE
inline constexpr int32_t do_driveby_close = 60; ///< MISSION_DO_DRIVEBY_CLOSE
inline constexpr int32_t do_driveby_faraway = 61; ///< MISSION_DO_DRIVEBY_FARAWAY
inline constexpr int32_t plane_dog_fight_entity = 62; ///< MISSION_PLANE_DOG_FIGHT_ENTITY
inline constexpr int32_t plane_dog_fight_player = 63; ///< MISSION_PLANE_DOG_FIGHT_PLAYER
inline constexpr int32_t boat_circleplayer = 64; ///< MISSION_BOAT_CIRCLEPLAYER
inline constexpr int32_t escort_left_faraway = 65; ///< MISSION_ESCORT_LEFT_FARAWAY
inline constexpr int32_t escort_right_faraway = 66; ///< MISSION_ESCORT_RIGHT_FARAWAY
inline constexpr int32_t escort_rear_faraway = 67; ///< MISSION_ESCORT_REAR_FARAWAY
inline constexpr int32_t escort_front_faraway = 68; ///< MISSION_ESCORT_FRONT_FARAWAY
} // namespace gtasamf::game::car_missions
namespace gtasamf::game::sets {
inline constexpr const entry (&car_missions)[69] = ::gtasamf_game_set_car_missions;
}

/// how a car's driver drives
namespace gtasamf::game::driving_modes {
inline constexpr int32_t stopforcars = 0; ///< DRIVINGMODE_STOPFORCARS
inline constexpr int32_t slowdownforcars = 1; ///< DRIVINGMODE_SLOWDOWNFORCARS
inline constexpr int32_t avoidcars = 2; ///< DRIVINGMODE_AVOIDCARS
inline constexpr int32_t ploughthrough = 3; ///< DRIVINGMODE_PLOUGHTHROUGH
inline constexpr int32_t stopforcars_ignorelights = 4; ///< DRIVINGMODE_STOPFORCARS_IGNORELIGHTS
inline constexpr int32_t avoidcars_obeylights = 5; ///< DRIVINGMODE_AVOIDCARS_OBEYLIGHTS
inline constexpr int32_t avoidcars_stopforpeds_obeylights = 6; ///< DRIVINGMODE_AVOIDCARS_STOPFORPEDS_OBEYLIGHTS
} // namespace gtasamf::game::driving_modes
namespace gtasamf::game::sets {
inline constexpr const entry (&driving_modes)[7] = ::gtasamf_game_set_driving_modes;
}

/// a car driver's short actions (wait, reverse, turn...)
namespace gtasamf::game::temp_actions {
inline constexpr int32_t none = 0; ///< TEMPACT_NONE
inline constexpr int32_t wait = 1; ///< TEMPACT_WAIT
inline constexpr int32_t emptytobereused = 2; ///< TEMPACT_EMPTYTOBEREUSED
inline constexpr int32_t reverse = 3; ///< TEMPACT_REVERSE
inline constexpr int32_t handbraketurnleft = 4; ///< TEMPACT_HANDBRAKETURNLEFT
inline constexpr int32_t handbraketurnright = 5; ///< TEMPACT_HANDBRAKETURNRIGHT
inline constexpr int32_t handbrakestraight = 6; ///< TEMPACT_HANDBRAKESTRAIGHT
inline constexpr int32_t turnleft = 7; ///< TEMPACT_TURNLEFT
inline constexpr int32_t turnright = 8; ///< TEMPACT_TURNRIGHT
inline constexpr int32_t goforward = 9; ///< TEMPACT_GOFORWARD
inline constexpr int32_t swirveleft = 10; ///< TEMPACT_SWIRVELEFT
inline constexpr int32_t swirveright = 11; ///< TEMPACT_SWIRVERIGHT
inline constexpr int32_t stuckintraffic = 12; ///< TEMPACT_STUCKINTRAFFIC
inline constexpr int32_t reverse_left = 13; ///< TEMPACT_REVERSE_LEFT
inline constexpr int32_t reverse_right = 14; ///< TEMPACT_REVERSE_RIGHT
inline constexpr int32_t plane_fly_up = 15; ///< TEMPACT_PLANE_FLY_UP
inline constexpr int32_t plane_fly_straight = 16; ///< TEMPACT_PLANE_FLY_STRAIGHT
inline constexpr int32_t plane_sharp_left = 17; ///< TEMPACT_PLANE_SHARP_LEFT
inline constexpr int32_t plane_sharp_right = 18; ///< TEMPACT_PLANE_SHARP_RIGHT
inline constexpr int32_t headon_collision = 19; ///< TEMPACT_HEADON_COLLISION
inline constexpr int32_t swirveleft_stop = 20; ///< TEMPACT_SWIRVELEFT_STOP
inline constexpr int32_t swirveright_stop = 21; ///< TEMPACT_SWIRVERIGHT_STOP
inline constexpr int32_t reverse_straight = 22; ///< TEMPACT_REVERSE_STRAIGHT
inline constexpr int32_t boost_use_steering_angle = 23; ///< TEMPACT_BOOST_USE_STEERING_ANGLE
inline constexpr int32_t brake = 24; ///< TEMPACT_BRAKE
} // namespace gtasamf::game::temp_actions
namespace gtasamf::game::sets {
inline constexpr const entry (&temp_actions)[25] = ::gtasamf_game_set_temp_actions;
}

/// a car model's frames
namespace gtasamf::game::car_nodes {
inline constexpr int32_t null_ = 0; ///< CAR_NULL
inline constexpr int32_t chassis = 1; ///< CAR_CHASSIS
inline constexpr int32_t wheel_rf = 2; ///< CAR_WHEEL_RF
inline constexpr int32_t wheel_rm = 3; ///< CAR_WHEEL_RM
inline constexpr int32_t wheel_rr = 4; ///< CAR_WHEEL_RR
inline constexpr int32_t wheel_lf = 5; ///< CAR_WHEEL_LF
inline constexpr int32_t wheel_lm = 6; ///< CAR_WHEEL_LM
inline constexpr int32_t wheel_lr = 7; ///< CAR_WHEEL_LR
inline constexpr int32_t door_rf = 8; ///< CAR_DOOR_RF
inline constexpr int32_t door_rr = 9; ///< CAR_DOOR_RR
inline constexpr int32_t door_lf = 10; ///< CAR_DOOR_LF
inline constexpr int32_t door_lr = 11; ///< CAR_DOOR_LR
inline constexpr int32_t bumpfront = 12; ///< CAR_BUMPFRONT
inline constexpr int32_t bumprear = 13; ///< CAR_BUMPREAR
inline constexpr int32_t wing_rf = 14; ///< CAR_WING_RF
inline constexpr int32_t wing_lf = 15; ///< CAR_WING_LF
inline constexpr int32_t bonnet = 16; ///< CAR_BONNET
inline constexpr int32_t boot = 17; ///< CAR_BOOT
inline constexpr int32_t windscreen = 18; ///< CAR_WINDSCREEN
inline constexpr int32_t exhaust = 19; ///< CAR_EXHAUST
inline constexpr int32_t misc_a = 20; ///< CAR_MISC_A
inline constexpr int32_t misc_b = 21; ///< CAR_MISC_B
inline constexpr int32_t misc_c = 22; ///< CAR_MISC_C
inline constexpr int32_t misc_d = 23; ///< CAR_MISC_D
inline constexpr int32_t misc_e = 24; ///< CAR_MISC_E
inline constexpr int32_t max_car_nodes = 25; ///< MAX_CAR_NODES
} // namespace gtasamf::game::car_nodes
namespace gtasamf::game::sets {
inline constexpr const entry (&car_nodes)[26] = ::gtasamf_game_set_car_nodes;
}

/// a bike model's frames
namespace gtasamf::game::bike_nodes {
inline constexpr int32_t null_ = 0; ///< BIKE_NULL
inline constexpr int32_t chassis = 1; ///< BIKE_CHASSIS
inline constexpr int32_t forks = 2; ///< BIKE_FORKS
inline constexpr int32_t swingarm = 3; ///< BIKE_SWINGARM
inline constexpr int32_t wheel_f = 4; ///< BIKE_WHEEL_F
inline constexpr int32_t wheel_r = 5; ///< BIKE_WHEEL_R
inline constexpr int32_t mudguard_f = 6; ///< BIKE_MUDGUARD_F
inline constexpr int32_t handlebars = 7; ///< BIKE_HANDLEBARS
inline constexpr int32_t misc_a = 8; ///< BIKE_MISC_A
inline constexpr int32_t misc_b = 9; ///< BIKE_MISC_B
inline constexpr int32_t max_bike_nodes = 10; ///< MAX_BIKE_NODES
} // namespace gtasamf::game::bike_nodes
namespace gtasamf::game::sets {
inline constexpr const entry (&bike_nodes)[11] = ::gtasamf_game_set_bike_nodes;
}

/// a plane model's frames
namespace gtasamf::game::plane_nodes {
inline constexpr int32_t null_ = 11; ///< PLANE_NULL
inline constexpr int32_t static_prop = 12; ///< PLANE_STATIC_PROP
inline constexpr int32_t moving_prop = 13; ///< PLANE_MOVING_PROP
inline constexpr int32_t static_prop2 = 14; ///< PLANE_STATIC_PROP2
inline constexpr int32_t moving_prop2 = 15; ///< PLANE_MOVING_PROP2
inline constexpr int32_t rudder = 16; ///< PLANE_RUDDER
inline constexpr int32_t elevator_l = 17; ///< PLANE_ELEVATOR_L
inline constexpr int32_t elevator_r = 18; ///< PLANE_ELEVATOR_R
inline constexpr int32_t aileron_l = 19; ///< PLANE_AILERON_L
inline constexpr int32_t aileron_r = 20; ///< PLANE_AILERON_R
inline constexpr int32_t gear_l = 21; ///< PLANE_GEAR_L
inline constexpr int32_t gear_r = 22; ///< PLANE_GEAR_R
inline constexpr int32_t misc_a = 23; ///< PLANE_MISC_A
inline constexpr int32_t misc_b = 24; ///< PLANE_MISC_B
inline constexpr int32_t max_plane_nodes = 25; ///< MAX_PLANE_NODES
} // namespace gtasamf::game::plane_nodes
namespace gtasamf::game::sets {
inline constexpr const entry (&plane_nodes)[15] = ::gtasamf_game_set_plane_nodes;
}

/// a train model's frames
namespace gtasamf::game::train_nodes {
inline constexpr int32_t null_ = 0; ///< TRAIN_NULL
inline constexpr int32_t doorlhs = 1; ///< TRAIN_DOORLHS
inline constexpr int32_t doorrhs = 2; ///< TRAIN_DOORRHS
inline constexpr int32_t wheel_rf1 = 3; ///< TRAIN_WHEEL_RF1
inline constexpr int32_t wheel_rf2 = 4; ///< TRAIN_WHEEL_RF2
inline constexpr int32_t wheel_rf3 = 5; ///< TRAIN_WHEEL_RF3
inline constexpr int32_t wheel_rr1 = 6; ///< TRAIN_WHEEL_RR1
inline constexpr int32_t wheel_rr2 = 7; ///< TRAIN_WHEEL_RR2
inline constexpr int32_t wheel_rr3 = 8; ///< TRAIN_WHEEL_RR3
inline constexpr int32_t wheel_lf1 = 9; ///< TRAIN_WHEEL_LF1
inline constexpr int32_t wheel_lf2 = 10; ///< TRAIN_WHEEL_LF2
inline constexpr int32_t wheel_lf3 = 11; ///< TRAIN_WHEEL_LF3
inline constexpr int32_t wheel_lr1 = 12; ///< TRAIN_WHEEL_LR1
inline constexpr int32_t wheel_lr2 = 13; ///< TRAIN_WHEEL_LR2
inline constexpr int32_t wheel_lr3 = 14; ///< TRAIN_WHEEL_LR3
inline constexpr int32_t bogie_front = 15; ///< TRAIN_BOGIE_FRONT
inline constexpr int32_t bogie_rear = 16; ///< TRAIN_BOGIE_REAR
inline constexpr int32_t max_train_nodes = 17; ///< MAX_TRAIN_NODES
} // namespace gtasamf::game::train_nodes
namespace gtasamf::game::sets {
inline constexpr const entry (&train_nodes)[18] = ::gtasamf_game_set_train_nodes;
}

/// a ped model's frames
namespace gtasamf::game::ped_nodes {
inline constexpr int32_t null_ = 0; ///< PED_NULL
inline constexpr int32_t torso = 1; ///< PED_TORSO
inline constexpr int32_t head = 2; ///< PED_HEAD
inline constexpr int32_t upperarml = 3; ///< PED_UPPERARML
inline constexpr int32_t upperarmr = 4; ///< PED_UPPERARMR
inline constexpr int32_t handl = 5; ///< PED_HANDL
inline constexpr int32_t handr = 6; ///< PED_HANDR
inline constexpr int32_t upperlegl = 7; ///< PED_UPPERLEGL
inline constexpr int32_t upperlegr = 8; ///< PED_UPPERLEGR
inline constexpr int32_t footl = 9; ///< PED_FOOTL
inline constexpr int32_t footr = 10; ///< PED_FOOTR
inline constexpr int32_t kneer = 11; ///< PED_KNEER
inline constexpr int32_t kneel = 12; ///< PED_KNEEL
inline constexpr int32_t lowerarml = 13; ///< PED_LOWERARML
inline constexpr int32_t lowerarmr = 14; ///< PED_LOWERARMR
inline constexpr int32_t upperclaviclel = 15; ///< PED_UPPERCLAVICLEL
inline constexpr int32_t upperclavicler = 16; ///< PED_UPPERCLAVICLER
inline constexpr int32_t neck = 17; ///< PED_NECK
inline constexpr int32_t jaw = 18; ///< PED_JAW
inline constexpr int32_t max_ped_nodes = 19; ///< MAX_PED_NODES
} // namespace gtasamf::game::ped_nodes
namespace gtasamf::game::sets {
inline constexpr const entry (&ped_nodes)[20] = ::gtasamf_game_set_ped_nodes;
}

/// weather types
namespace gtasamf::game::weather_types {
inline constexpr int32_t extrasunny_la = 0; ///< WEATHER_EXTRASUNNY_LA
inline constexpr int32_t sunny_la = 1; ///< WEATHER_SUNNY_LA
inline constexpr int32_t extrasunny_smog_la = 2; ///< WEATHER_EXTRASUNNY_SMOG_LA
inline constexpr int32_t sunny_smog_la = 3; ///< WEATHER_SUNNY_SMOG_LA
inline constexpr int32_t cloudy_la = 4; ///< WEATHER_CLOUDY_LA
inline constexpr int32_t sunny_sf = 5; ///< WEATHER_SUNNY_SF
inline constexpr int32_t extrasunny_sf = 6; ///< WEATHER_EXTRASUNNY_SF
inline constexpr int32_t cloudy_sf = 7; ///< WEATHER_CLOUDY_SF
inline constexpr int32_t rainy_sf = 8; ///< WEATHER_RAINY_SF
inline constexpr int32_t foggy_sf = 9; ///< WEATHER_FOGGY_SF
inline constexpr int32_t sunny_vegas = 10; ///< WEATHER_SUNNY_VEGAS
inline constexpr int32_t extrasunny_vegas = 11; ///< WEATHER_EXTRASUNNY_VEGAS
inline constexpr int32_t cloudy_vegas = 12; ///< WEATHER_CLOUDY_VEGAS
inline constexpr int32_t extrasunny_countryside = 13; ///< WEATHER_EXTRASUNNY_COUNTRYSIDE
inline constexpr int32_t sunny_countryside = 14; ///< WEATHER_SUNNY_COUNTRYSIDE
inline constexpr int32_t cloudy_countryside = 15; ///< WEATHER_CLOUDY_COUNTRYSIDE
inline constexpr int32_t rainy_countryside = 16; ///< WEATHER_RAINY_COUNTRYSIDE
inline constexpr int32_t extrasunny_desert = 17; ///< WEATHER_EXTRASUNNY_DESERT
inline constexpr int32_t sunny_desert = 18; ///< WEATHER_SUNNY_DESERT
inline constexpr int32_t sandstorm_desert = 19; ///< WEATHER_SANDSTORM_DESERT
inline constexpr int32_t underwater = 20; ///< WEATHER_UNDERWATER
inline constexpr int32_t extracolours_1 = 21; ///< WEATHER_EXTRACOLOURS_1
inline constexpr int32_t extracolours_2 = 22; ///< WEATHER_EXTRACOLOURS_2
inline constexpr int32_t last = 23; ///< WEATHER_LAST
} // namespace gtasamf::game::weather_types
namespace gtasamf::game::sets {
inline constexpr const entry (&weather_types)[24] = ::gtasamf_game_set_weather_types;
}

/// the map's weather regions
namespace gtasamf::game::weather_regions {
inline constexpr int32_t default_ = 0; ///< WEATHERREGION_DEFAULT
inline constexpr int32_t la = 1; ///< WEATHERREGION_LA
inline constexpr int32_t sf = 2; ///< WEATHERREGION_SF
inline constexpr int32_t vegas = 3; ///< WEATHERREGION_VEGAS
inline constexpr int32_t desert = 4; ///< WEATHERREGION_DESERT
} // namespace gtasamf::game::weather_regions
namespace gtasamf::game::sets {
inline constexpr const entry (&weather_regions)[5] = ::gtasamf_game_set_weather_regions;
}

/// kinds of pickup
namespace gtasamf::game::pickup_types {
inline constexpr int32_t none = 0; ///< PICKUP_NONE
inline constexpr int32_t in_shop = 1; ///< PICKUP_IN_SHOP
inline constexpr int32_t on_street = 2; ///< PICKUP_ON_STREET
inline constexpr int32_t once = 3; ///< PICKUP_ONCE
inline constexpr int32_t once_timeout = 4; ///< PICKUP_ONCE_TIMEOUT
inline constexpr int32_t once_timeout_slow = 5; ///< PICKUP_ONCE_TIMEOUT_SLOW
inline constexpr int32_t collectable1 = 6; ///< PICKUP_COLLECTABLE1
inline constexpr int32_t in_shop_out_of_stock = 7; ///< PICKUP_IN_SHOP_OUT_OF_STOCK
inline constexpr int32_t money = 8; ///< PICKUP_MONEY
inline constexpr int32_t mine_inactive = 9; ///< PICKUP_MINE_INACTIVE
inline constexpr int32_t mine_armed = 10; ///< PICKUP_MINE_ARMED
inline constexpr int32_t nautical_mine_inactive = 11; ///< PICKUP_NAUTICAL_MINE_INACTIVE
inline constexpr int32_t nautical_mine_armed = 12; ///< PICKUP_NAUTICAL_MINE_ARMED
inline constexpr int32_t floatingpackage = 13; ///< PICKUP_FLOATINGPACKAGE
inline constexpr int32_t floatingpackage_floating = 14; ///< PICKUP_FLOATINGPACKAGE_FLOATING
inline constexpr int32_t on_street_slow = 15; ///< PICKUP_ON_STREET_SLOW
inline constexpr int32_t asset_revenue = 16; ///< PICKUP_ASSET_REVENUE
inline constexpr int32_t property_locked = 17; ///< PICKUP_PROPERTY_LOCKED
inline constexpr int32_t property_forsale = 18; ///< PICKUP_PROPERTY_FORSALE
inline constexpr int32_t money_doesntdisappear = 19; ///< PICKUP_MONEY_DOESNTDISAPPEAR
inline constexpr int32_t snapshot = 20; ///< PICKUP_SNAPSHOT
inline constexpr int32_t _2p = 21; ///< PICKUP_2P
inline constexpr int32_t once_for_mission = 22; ///< PICKUP_ONCE_FOR_MISSION
} // namespace gtasamf::game::pickup_types
namespace gtasamf::game::sets {
inline constexpr const entry (&pickup_types)[23] = ::gtasamf_game_set_pickup_types;
}

/// the map's levels (cities)
namespace gtasamf::game::levels {
inline constexpr int32_t generic = 0; ///< LEVEL_GENERIC
inline constexpr int32_t losangeles = 1; ///< LEVEL_LOSANGELES
inline constexpr int32_t sanfrancisco = 2; ///< LEVEL_SANFRANCISCO
inline constexpr int32_t lasvegas = 3; ///< LEVEL_LASVEGAS
inline constexpr int32_t max_levels = 4; ///< MAX_LEVELS
} // namespace gtasamf::game::levels
namespace gtasamf::game::sets {
inline constexpr const entry (&levels)[5] = ::gtasamf_game_set_levels;
}

/// the interiors' areas (the main map is 0)
namespace gtasamf::game::areas {
inline constexpr int32_t main_map = 0; ///< AREA_MAIN_MAP
inline constexpr int32_t hotel = 1; ///< AREA_HOTEL
inline constexpr int32_t mansion = 2; ///< AREA_MANSION
inline constexpr int32_t bank = 3; ///< AREA_BANK
inline constexpr int32_t mall = 4; ///< AREA_MALL
inline constexpr int32_t strip_club = 5; ///< AREA_STRIP_CLUB
inline constexpr int32_t lawyers = 6; ///< AREA_LAWYERS
inline constexpr int32_t coffee_shop = 7; ///< AREA_COFFEE_SHOP
inline constexpr int32_t concert_hall = 8; ///< AREA_CONCERT_HALL
inline constexpr int32_t studio = 9; ///< AREA_STUDIO
inline constexpr int32_t rifle_range = 10; ///< AREA_RIFLE_RANGE
inline constexpr int32_t biker_bar = 11; ///< AREA_BIKER_BAR
inline constexpr int32_t police_station = 12; ///< AREA_POLICE_STATION
inline constexpr int32_t everywhere = 13; ///< AREA_EVERYWHERE
inline constexpr int32_t dirt = 14; ///< AREA_DIRT
inline constexpr int32_t blood = 15; ///< AREA_BLOOD
inline constexpr int32_t ovalring = 16; ///< AREA_OVALRING
inline constexpr int32_t malibu_club = 17; ///< AREA_MALIBU_CLUB
inline constexpr int32_t print_works = 18; ///< AREA_PRINT_WORKS
inline constexpr int32_t max_visible_areas = 19; ///< MAX_VISIBLE_AREAS
} // namespace gtasamf::game::areas
namespace gtasamf::game::sets {
inline constexpr const entry (&areas)[20] = ::gtasamf_game_set_areas;
}

/// kinds of map zone
namespace gtasamf::game::zone_types {
inline constexpr int32_t navigation = 0; ///< ZONE_NAVIGATION
inline constexpr int32_t local_navigation = 1; ///< ZONE_LOCAL_NAVIGATION
inline constexpr int32_t information = 2; ///< ZONE_INFORMATION
inline constexpr int32_t map = 3; ///< ZONE_MAP
} // namespace gtasamf::game::zone_types
namespace gtasamf::game::sets {
inline constexpr const entry (&zone_types)[4] = ::gtasamf_game_set_zone_types;
}

/// ped races for the population
namespace gtasamf::game::pop_races {
inline constexpr int32_t none = 0; ///< POPRACE_NONE
inline constexpr int32_t b = 1; ///< POPRACE_B
inline constexpr int32_t w = 2; ///< POPRACE_W
inline constexpr int32_t wb = 3; ///< POPRACE_WB
inline constexpr int32_t o = 4; ///< POPRACE_O
inline constexpr int32_t ob = 5; ///< POPRACE_OB
inline constexpr int32_t ow = 6; ///< POPRACE_OW
inline constexpr int32_t owb = 7; ///< POPRACE_OWB
inline constexpr int32_t h = 8; ///< POPRACE_H
inline constexpr int32_t hb = 9; ///< POPRACE_HB
inline constexpr int32_t hw = 10; ///< POPRACE_HW
inline constexpr int32_t hwb = 11; ///< POPRACE_HWB
inline constexpr int32_t ho = 12; ///< POPRACE_HO
inline constexpr int32_t hob = 13; ///< POPRACE_HOB
inline constexpr int32_t how = 14; ///< POPRACE_HOW
inline constexpr int32_t howb = 15; ///< POPRACE_HOWB
} // namespace gtasamf::game::pop_races
namespace gtasamf::game::sets {
inline constexpr const entry (&pop_races)[16] = ::gtasamf_game_set_pop_races;
}

/// population zone types
namespace gtasamf::game::pop_zones {
inline constexpr int32_t business = 0; ///< POPCYCLE_ZONE_BUSINESS
inline constexpr int32_t desert = 1; ///< POPCYCLE_ZONE_DESERT
inline constexpr int32_t entertainment = 2; ///< POPCYCLE_ZONE_ENTERTAINMENT
inline constexpr int32_t countryside = 3; ///< POPCYCLE_ZONE_COUNTRYSIDE
inline constexpr int32_t residential_rich = 4; ///< POPCYCLE_ZONE_RESIDENTIAL_RICH
inline constexpr int32_t residential_average = 5; ///< POPCYCLE_ZONE_RESIDENTIAL_AVERAGE
inline constexpr int32_t residential_poor = 6; ///< POPCYCLE_ZONE_RESIDENTIAL_POOR
inline constexpr int32_t gangland = 7; ///< POPCYCLE_ZONE_GANGLAND
inline constexpr int32_t beach = 8; ///< POPCYCLE_ZONE_BEACH
inline constexpr int32_t shopping = 9; ///< POPCYCLE_ZONE_SHOPPING
inline constexpr int32_t park = 10; ///< POPCYCLE_ZONE_PARK
inline constexpr int32_t industry = 11; ///< POPCYCLE_ZONE_INDUSTRY
inline constexpr int32_t entertainment_busy = 12; ///< POPCYCLE_ZONE_ENTERTAINMENT_BUSY
inline constexpr int32_t shopping_busy = 13; ///< POPCYCLE_ZONE_SHOPPING_BUSY
inline constexpr int32_t shopping_posh = 14; ///< POPCYCLE_ZONE_SHOPPING_POSH
inline constexpr int32_t residential_rich_secluded = 15; ///< POPCYCLE_ZONE_RESIDENTIAL_RICH_SECLUDED
inline constexpr int32_t airport = 16; ///< POPCYCLE_ZONE_AIRPORT
inline constexpr int32_t golf_club = 17; ///< POPCYCLE_ZONE_GOLF_CLUB
inline constexpr int32_t out_of_town_factory = 18; ///< POPCYCLE_ZONE_OUT_OF_TOWN_FACTORY
inline constexpr int32_t airport_runway = 19; ///< POPCYCLE_ZONE_AIRPORT_RUNWAY
inline constexpr int32_t popcycle_zonetypes = 20; ///< POPCYCLE_ZONETYPES
} // namespace gtasamf::game::pop_zones
namespace gtasamf::game::sets {
inline constexpr const entry (&pop_zones)[21] = ::gtasamf_game_set_pop_zones;
}

/// population groups
namespace gtasamf::game::pop_groups {
inline constexpr int32_t workers = 0; ///< POPCYCLE_GROUP_WORKERS
inline constexpr int32_t business = 1; ///< POPCYCLE_GROUP_BUSINESS
inline constexpr int32_t clubbers = 2; ///< POPCYCLE_GROUP_CLUBBERS
inline constexpr int32_t farmers = 3; ///< POPCYCLE_GROUP_FARMERS
inline constexpr int32_t beachfolk = 4; ///< POPCYCLE_GROUP_BEACHFOLK
inline constexpr int32_t parkfolk = 5; ///< POPCYCLE_GROUP_PARKFOLK
inline constexpr int32_t casual_rich = 6; ///< POPCYCLE_GROUP_CASUAL_RICH
inline constexpr int32_t casual_average = 7; ///< POPCYCLE_GROUP_CASUAL_AVERAGE
inline constexpr int32_t casual_poor = 8; ///< POPCYCLE_GROUP_CASUAL_POOR
inline constexpr int32_t prostitutes = 9; ///< POPCYCLE_GROUP_PROSTITUTES
inline constexpr int32_t criminals = 10; ///< POPCYCLE_GROUP_CRIMINALS
inline constexpr int32_t golfers = 11; ///< POPCYCLE_GROUP_GOLFERS
inline constexpr int32_t servants = 12; ///< POPCYCLE_GROUP_SERVANTS
inline constexpr int32_t aircrew = 13; ///< POPCYCLE_GROUP_AIRCREW
inline constexpr int32_t entertainers = 14; ///< POPCYCLE_GROUP_ENTERTAINERS
inline constexpr int32_t out_of_town_factory_workers = 15; ///< POPCYCLE_GROUP_OUT_OF_TOWN_FACTORY_WORKERS
inline constexpr int32_t desert_folk = 16; ///< POPCYCLE_GROUP_DESERT_FOLK
inline constexpr int32_t aircrew_runway = 17; ///< POPCYCLE_GROUP_AIRCREW_RUNWAY
inline constexpr int32_t popcycle_typegroups = 18; ///< POPCYCLE_TYPEGROUPS
} // namespace gtasamf::game::pop_groups
namespace gtasamf::game::sets {
inline constexpr const entry (&pop_groups)[19] = ::gtasamf_game_set_pop_groups;
}

/// kinds of interior
namespace gtasamf::game::interior_types {
inline constexpr int32_t shop = 0; ///< IT_SHOP
inline constexpr int32_t office = 1; ///< IT_OFFICE
inline constexpr int32_t lounge = 2; ///< IT_LOUNGE
inline constexpr int32_t bedroom = 3; ///< IT_BEDROOM
inline constexpr int32_t kitchen = 4; ///< IT_KITCHEN
inline constexpr int32_t bathroom = 5; ///< IT_BATHROOM
inline constexpr int32_t offlicense = 6; ///< IT_OFFLICENSE
inline constexpr int32_t hotelroom = 7; ///< IT_HOTELROOM
inline constexpr int32_t misc = 8; ///< IT_MISC
inline constexpr int32_t max_num_interior_types = 9; ///< MAX_NUM_INTERIOR_TYPES
inline constexpr int32_t testroom = 99; ///< IT_TESTROOM
} // namespace gtasamf::game::interior_types
namespace gtasamf::game::sets {
inline constexpr const entry (&interior_types)[11] = ::gtasamf_game_set_interior_types;
}

/// crimes the police respond to
namespace gtasamf::game::crime_types {
inline constexpr int32_t none = 0; ///< CRIME_NONE
inline constexpr int32_t possession_gun = 1; ///< CRIME_POSSESSION_GUN
inline constexpr int32_t hit_ped = 2; ///< CRIME_HIT_PED
inline constexpr int32_t hit_cop = 3; ///< CRIME_HIT_COP
inline constexpr int32_t shoot_ped = 4; ///< CRIME_SHOOT_PED
inline constexpr int32_t shoot_cop = 5; ///< CRIME_SHOOT_COP
inline constexpr int32_t steal_car = 6; ///< CRIME_STEAL_CAR
inline constexpr int32_t run_redlight = 7; ///< CRIME_RUN_REDLIGHT
inline constexpr int32_t reckless_driving = 8; ///< CRIME_RECKLESS_DRIVING
inline constexpr int32_t speeding = 9; ///< CRIME_SPEEDING
inline constexpr int32_t runover_ped = 10; ///< CRIME_RUNOVER_PED
inline constexpr int32_t runover_cop = 11; ///< CRIME_RUNOVER_COP
inline constexpr int32_t destroy_heli = 12; ///< CRIME_DESTROY_HELI
inline constexpr int32_t ped_set_on_fire = 13; ///< CRIME_PED_SET_ON_FIRE
inline constexpr int32_t cop_set_on_fire = 14; ///< CRIME_COP_SET_ON_FIRE
inline constexpr int32_t car_set_on_fire = 15; ///< CRIME_CAR_SET_ON_FIRE
inline constexpr int32_t destroy_plane = 16; ///< CRIME_DESTROY_PLANE
inline constexpr int32_t cause_explosion = 17; ///< CRIME_CAUSE_EXPLOSION
inline constexpr int32_t stab_ped = 18; ///< CRIME_STAB_PED
inline constexpr int32_t stab_cop = 19; ///< CRIME_STAB_COP
inline constexpr int32_t destroy_vehicle = 20; ///< CRIME_DESTROY_VEHICLE
inline constexpr int32_t damage_to_property = 21; ///< CRIME_DAMAGE_TO_PROPERTY
inline constexpr int32_t target_cop = 22; ///< CRIME_TARGET_COP
inline constexpr int32_t max_crimes = 23; ///< MAX_CRIMES
} // namespace gtasamf::game::crime_types
namespace gtasamf::game::sets {
inline constexpr const entry (&crime_types)[24] = ::gtasamf_game_set_crime_types;
}

/// wanted levels
namespace gtasamf::game::wanted_levels {
inline constexpr int32_t clean = 0; ///< WANTED_CLEAN
inline constexpr int32_t level1 = 1; ///< WANTED_LEVEL1
inline constexpr int32_t level2 = 2; ///< WANTED_LEVEL2
inline constexpr int32_t level3 = 3; ///< WANTED_LEVEL3
inline constexpr int32_t level4 = 4; ///< WANTED_LEVEL4
inline constexpr int32_t level5 = 5; ///< WANTED_LEVEL5
inline constexpr int32_t level6 = 6; ///< WANTED_LEVEL6
} // namespace gtasamf::game::wanted_levels
namespace gtasamf::game::sets {
inline constexpr const entry (&wanted_levels)[7] = ::gtasamf_game_set_wanted_levels;
}

/// radio stations
namespace gtasamf::game::radio_stations {
inline constexpr int32_t police_band = 0; ///< RS_POLICE_BAND
inline constexpr int32_t classic_hip_hop = 1; ///< RS_CLASSIC_HIP_HOP
inline constexpr int32_t country = 2; ///< RS_COUNTRY
inline constexpr int32_t classic_rock = 3; ///< RS_CLASSIC_ROCK
inline constexpr int32_t disco_funk_soul = 4; ///< RS_DISCO_FUNK_SOUL
inline constexpr int32_t house_classics = 5; ///< RS_HOUSE_CLASSICS
inline constexpr int32_t modern_hip_hop = 6; ///< RS_MODERN_HIP_HOP
inline constexpr int32_t modern_rock = 7; ///< RS_MODERN_ROCK
inline constexpr int32_t new_jack_swing = 8; ///< RS_NEW_JACK_SWING
inline constexpr int32_t reggae = 9; ///< RS_REGGAE
inline constexpr int32_t rare_groove = 10; ///< RS_RARE_GROOVE
inline constexpr int32_t talk = 11; ///< RS_TALK
inline constexpr int32_t mp3 = 12; ///< RS_MP3
inline constexpr int32_t off = 13; ///< RS_OFF
inline constexpr int32_t num_radio_stations = 14; ///< NUM_RADIO_STATIONS
} // namespace gtasamf::game::radio_stations
namespace gtasamf::game::sets {
inline constexpr const entry (&radio_stations)[15] = ::gtasamf_game_set_radio_stations;
}

/// kinds of garage
namespace gtasamf::game::garage_types {
inline constexpr int32_t none = 0; ///< GARAGE_NONE
inline constexpr int32_t mission = 1; ///< GARAGE_MISSION
inline constexpr int32_t bombshop1 = 2; ///< GARAGE_BOMBSHOP1
inline constexpr int32_t bombshop2 = 3; ///< GARAGE_BOMBSHOP2
inline constexpr int32_t bombshop3 = 4; ///< GARAGE_BOMBSHOP3
inline constexpr int32_t respray = 5; ///< GARAGE_RESPRAY
inline constexpr int32_t collectorsitems = 6; ///< GARAGE_COLLECTORSITEMS
inline constexpr int32_t collectspecificcars = 7; ///< GARAGE_COLLECTSPECIFICCARS
inline constexpr int32_t collectcars_1 = 8; ///< GARAGE_COLLECTCARS_1
inline constexpr int32_t collectcars_2 = 9; ///< GARAGE_COLLECTCARS_2
inline constexpr int32_t collectcars_3 = 10; ///< GARAGE_COLLECTCARS_3
inline constexpr int32_t forcartocomeoutof = 11; ///< GARAGE_FORCARTOCOMEOUTOF
inline constexpr int32_t _60seconds = 12; ///< GARAGE_60SECONDS
inline constexpr int32_t crusher = 13; ///< GARAGE_CRUSHER
inline constexpr int32_t mission_keepcar = 14; ///< GARAGE_MISSION_KEEPCAR
inline constexpr int32_t for_script_to_open = 15; ///< GARAGE_FOR_SCRIPT_TO_OPEN
inline constexpr int32_t hideout_one = 16; ///< GARAGE_HIDEOUT_ONE
inline constexpr int32_t hideout_two = 17; ///< GARAGE_HIDEOUT_TWO
inline constexpr int32_t hideout_three = 18; ///< GARAGE_HIDEOUT_THREE
inline constexpr int32_t for_script_to_open_and_close = 19; ///< GARAGE_FOR_SCRIPT_TO_OPEN_AND_CLOSE
inline constexpr int32_t keeps_opening_for_specific_car = 20; ///< GARAGE_KEEPS_OPENING_FOR_SPECIFIC_CAR
inline constexpr int32_t mission_keepcar_remainclosed = 21; ///< GARAGE_MISSION_KEEPCAR_REMAINCLOSED
inline constexpr int32_t collectcars_4 = 22; ///< GARAGE_COLLECTCARS_4
inline constexpr int32_t for_script_to_open_close_for_specified_car = 23; ///< GARAGE_FOR_SCRIPT_TO_OPEN_CLOSE_FOR_SPECIFIED_CAR
inline constexpr int32_t hideout_four = 24; ///< GARAGE_HIDEOUT_FOUR
inline constexpr int32_t hideout_five = 25; ///< GARAGE_HIDEOUT_FIVE
inline constexpr int32_t hideout_six = 26; ///< GARAGE_HIDEOUT_SIX
inline constexpr int32_t hideout_seven = 27; ///< GARAGE_HIDEOUT_SEVEN
inline constexpr int32_t hideout_eight = 28; ///< GARAGE_HIDEOUT_EIGHT
inline constexpr int32_t hideout_nine = 29; ///< GARAGE_HIDEOUT_NINE
inline constexpr int32_t hideout_ten = 30; ///< GARAGE_HIDEOUT_TEN
inline constexpr int32_t hideout_eleven = 31; ///< GARAGE_HIDEOUT_ELEVEN
inline constexpr int32_t hideout_twelve = 32; ///< GARAGE_HIDEOUT_TWELVE
inline constexpr int32_t police_impound_la = 33; ///< GARAGE_POLICE_IMPOUND_LA
inline constexpr int32_t police_impound_sf = 34; ///< GARAGE_POLICE_IMPOUND_SF
inline constexpr int32_t police_impound_lv = 35; ///< GARAGE_POLICE_IMPOUND_LV
inline constexpr int32_t open_for_low_riders = 36; ///< GARAGE_OPEN_FOR_LOW_RIDERS
inline constexpr int32_t open_for_street_racers = 37; ///< GARAGE_OPEN_FOR_STREET_RACERS
inline constexpr int32_t open_for_normal_cars = 38; ///< GARAGE_OPEN_FOR_NORMAL_CARS
inline constexpr int32_t hideout_thirteen = 39; ///< GARAGE_HIDEOUT_THIRTEEN
inline constexpr int32_t hideout_fourteen = 40; ///< GARAGE_HIDEOUT_FOURTEEN
inline constexpr int32_t hideout_fifteen = 41; ///< GARAGE_HIDEOUT_FIFTEEN
inline constexpr int32_t hideout_sixteen = 42; ///< GARAGE_HIDEOUT_SIXTEEN
inline constexpr int32_t close_when_empty = 43; ///< GARAGE_CLOSE_WHEN_EMPTY
inline constexpr int32_t hideout_seventeen = 44; ///< GARAGE_HIDEOUT_SEVENTEEN
inline constexpr int32_t hideout_eighteen = 45; ///< GARAGE_HIDEOUT_EIGHTEEN
inline constexpr int32_t max_num_garages = 50; ///< MAX_NUM_GARAGES, an invented name
} // namespace gtasamf::game::garage_types
namespace gtasamf::game::sets {
inline constexpr const entry (&garage_types)[47] = ::gtasamf_game_set_garage_types;
}

/// surface types (surface.dat)
namespace gtasamf::game::surface_types {
inline constexpr int32_t default_ = 0; ///< SURFACE_TYPE_DEFAULT
inline constexpr int32_t tarmac = 1; ///< SURFACE_TYPE_TARMAC
inline constexpr int32_t tarmac_fucked = 2; ///< SURFACE_TYPE_TARMAC_FUCKED
inline constexpr int32_t tarmac_reallyfucked = 3; ///< SURFACE_TYPE_TARMAC_REALLYFUCKED
inline constexpr int32_t pavement = 4; ///< SURFACE_TYPE_PAVEMENT
inline constexpr int32_t pavement_fucked = 5; ///< SURFACE_TYPE_PAVEMENT_FUCKED
inline constexpr int32_t gravel = 6; ///< SURFACE_TYPE_GRAVEL
inline constexpr int32_t fucked_concrete = 7; ///< SURFACE_TYPE_FUCKED_CONCRETE
inline constexpr int32_t painted_ground = 8; ///< SURFACE_TYPE_PAINTED_GROUND
inline constexpr int32_t grass_short_lush = 9; ///< SURFACE_TYPE_GRASS_SHORT_LUSH
inline constexpr int32_t grass_medium_lush = 10; ///< SURFACE_TYPE_GRASS_MEDIUM_LUSH
inline constexpr int32_t grass_long_lush = 11; ///< SURFACE_TYPE_GRASS_LONG_LUSH
inline constexpr int32_t grass_short_dry = 12; ///< SURFACE_TYPE_GRASS_SHORT_DRY
inline constexpr int32_t grass_medium_dry = 13; ///< SURFACE_TYPE_GRASS_MEDIUM_DRY
inline constexpr int32_t grass_long_dry = 14; ///< SURFACE_TYPE_GRASS_LONG_DRY
inline constexpr int32_t golfgrass_rough = 15; ///< SURFACE_TYPE_GOLFGRASS_ROUGH
inline constexpr int32_t golfgrass_smooth = 16; ///< SURFACE_TYPE_GOLFGRASS_SMOOTH
inline constexpr int32_t steep_slidygrass = 17; ///< SURFACE_TYPE_STEEP_SLIDYGRASS
inline constexpr int32_t steep_cliff = 18; ///< SURFACE_TYPE_STEEP_CLIFF
inline constexpr int32_t flowerbed = 19; ///< SURFACE_TYPE_FLOWERBED
inline constexpr int32_t meadow = 20; ///< SURFACE_TYPE_MEADOW
inline constexpr int32_t wasteground = 21; ///< SURFACE_TYPE_WASTEGROUND
inline constexpr int32_t woodlandground = 22; ///< SURFACE_TYPE_WOODLANDGROUND
inline constexpr int32_t vegetation = 23; ///< SURFACE_TYPE_VEGETATION
inline constexpr int32_t mud_wet = 24; ///< SURFACE_TYPE_MUD_WET
inline constexpr int32_t mud_dry = 25; ///< SURFACE_TYPE_MUD_DRY
inline constexpr int32_t dirt = 26; ///< SURFACE_TYPE_DIRT
inline constexpr int32_t dirttrack = 27; ///< SURFACE_TYPE_DIRTTRACK
inline constexpr int32_t sand_deep = 28; ///< SURFACE_TYPE_SAND_DEEP
inline constexpr int32_t sand_medium = 29; ///< SURFACE_TYPE_SAND_MEDIUM
inline constexpr int32_t sand_compact = 30; ///< SURFACE_TYPE_SAND_COMPACT
inline constexpr int32_t sand_arid = 31; ///< SURFACE_TYPE_SAND_ARID
inline constexpr int32_t sand_more = 32; ///< SURFACE_TYPE_SAND_MORE
inline constexpr int32_t sand_beach = 33; ///< SURFACE_TYPE_SAND_BEACH
inline constexpr int32_t concrete_beach = 34; ///< SURFACE_TYPE_CONCRETE_BEACH
inline constexpr int32_t rock_dry = 35; ///< SURFACE_TYPE_ROCK_DRY
inline constexpr int32_t rock_wet = 36; ///< SURFACE_TYPE_ROCK_WET
inline constexpr int32_t rock_cliff = 37; ///< SURFACE_TYPE_ROCK_CLIFF
inline constexpr int32_t water_riverbed = 38; ///< SURFACE_TYPE_WATER_RIVERBED
inline constexpr int32_t water_shallow = 39; ///< SURFACE_TYPE_WATER_SHALLOW
inline constexpr int32_t cornfield = 40; ///< SURFACE_TYPE_CORNFIELD
inline constexpr int32_t hedge = 41; ///< SURFACE_TYPE_HEDGE
inline constexpr int32_t wood_crates = 42; ///< SURFACE_TYPE_WOOD_CRATES
inline constexpr int32_t wood_solid = 43; ///< SURFACE_TYPE_WOOD_SOLID
inline constexpr int32_t wood_thin = 44; ///< SURFACE_TYPE_WOOD_THIN
inline constexpr int32_t glass = 45; ///< SURFACE_TYPE_GLASS
inline constexpr int32_t glass_windows_large = 46; ///< SURFACE_TYPE_GLASS_WINDOWS_LARGE
inline constexpr int32_t glass_windows_small = 47; ///< SURFACE_TYPE_GLASS_WINDOWS_SMALL
inline constexpr int32_t empty1 = 48; ///< SURFACE_TYPE_EMPTY1
inline constexpr int32_t empty2 = 49; ///< SURFACE_TYPE_EMPTY2
inline constexpr int32_t garage_door = 50; ///< SURFACE_TYPE_GARAGE_DOOR
inline constexpr int32_t thick_metal_plate = 51; ///< SURFACE_TYPE_THICK_METAL_PLATE
inline constexpr int32_t scaffold_pole = 52; ///< SURFACE_TYPE_SCAFFOLD_POLE
inline constexpr int32_t lamp_post = 53; ///< SURFACE_TYPE_LAMP_POST
inline constexpr int32_t metal_gate = 54; ///< SURFACE_TYPE_METAL_GATE
inline constexpr int32_t metal_chain_fence = 55; ///< SURFACE_TYPE_METAL_CHAIN_FENCE
inline constexpr int32_t girder = 56; ///< SURFACE_TYPE_GIRDER
inline constexpr int32_t fire_hydrant = 57; ///< SURFACE_TYPE_FIRE_HYDRANT
inline constexpr int32_t container = 58; ///< SURFACE_TYPE_CONTAINER
inline constexpr int32_t news_vendor = 59; ///< SURFACE_TYPE_NEWS_VENDOR
inline constexpr int32_t wheelbase = 60; ///< SURFACE_TYPE_WHEELBASE
inline constexpr int32_t cardboardbox = 61; ///< SURFACE_TYPE_CARDBOARDBOX
inline constexpr int32_t ped = 62; ///< SURFACE_TYPE_PED
inline constexpr int32_t car = 63; ///< SURFACE_TYPE_CAR
inline constexpr int32_t car_panel = 64; ///< SURFACE_TYPE_CAR_PANEL
inline constexpr int32_t car_movingcomponent = 65; ///< SURFACE_TYPE_CAR_MOVINGCOMPONENT
inline constexpr int32_t transparent_cloth = 66; ///< SURFACE_TYPE_TRANSPARENT_CLOTH
inline constexpr int32_t rubber = 67; ///< SURFACE_TYPE_RUBBER
inline constexpr int32_t plastic = 68; ///< SURFACE_TYPE_PLASTIC
inline constexpr int32_t transparent_stone = 69; ///< SURFACE_TYPE_TRANSPARENT_STONE
inline constexpr int32_t wood_bench = 70; ///< SURFACE_TYPE_WOOD_BENCH
inline constexpr int32_t carpet = 71; ///< SURFACE_TYPE_CARPET
inline constexpr int32_t floorboard = 72; ///< SURFACE_TYPE_FLOORBOARD
inline constexpr int32_t stairswood = 73; ///< SURFACE_TYPE_STAIRSWOOD
inline constexpr int32_t p_sand = 74; ///< SURFACE_TYPE_P_SAND
inline constexpr int32_t p_sand_dense = 75; ///< SURFACE_TYPE_P_SAND_DENSE
inline constexpr int32_t p_sand_arid = 76; ///< SURFACE_TYPE_P_SAND_ARID
inline constexpr int32_t p_sand_compact = 77; ///< SURFACE_TYPE_P_SAND_COMPACT
inline constexpr int32_t p_sand_rocky = 78; ///< SURFACE_TYPE_P_SAND_ROCKY
inline constexpr int32_t p_sandbeach = 79; ///< SURFACE_TYPE_P_SANDBEACH
inline constexpr int32_t p_grass_short = 80; ///< SURFACE_TYPE_P_GRASS_SHORT
inline constexpr int32_t p_grass_meadow = 81; ///< SURFACE_TYPE_P_GRASS_MEADOW
inline constexpr int32_t p_grass_dry = 82; ///< SURFACE_TYPE_P_GRASS_DRY
inline constexpr int32_t p_woodland = 83; ///< SURFACE_TYPE_P_WOODLAND
inline constexpr int32_t p_wooddense = 84; ///< SURFACE_TYPE_P_WOODDENSE
inline constexpr int32_t p_roadside = 85; ///< SURFACE_TYPE_P_ROADSIDE
inline constexpr int32_t p_roadsidedes = 86; ///< SURFACE_TYPE_P_ROADSIDEDES
inline constexpr int32_t p_flowerbed = 87; ///< SURFACE_TYPE_P_FLOWERBED
inline constexpr int32_t p_wasteground = 88; ///< SURFACE_TYPE_P_WASTEGROUND
inline constexpr int32_t p_concrete = 89; ///< SURFACE_TYPE_P_CONCRETE
inline constexpr int32_t p_officedesk = 90; ///< SURFACE_TYPE_P_OFFICEDESK
inline constexpr int32_t p_711shelf1 = 91; ///< SURFACE_TYPE_P_711SHELF1
inline constexpr int32_t p_711shelf2 = 92; ///< SURFACE_TYPE_P_711SHELF2
inline constexpr int32_t p_711shelf3 = 93; ///< SURFACE_TYPE_P_711SHELF3
inline constexpr int32_t p_restuaranttable = 94; ///< SURFACE_TYPE_P_RESTUARANTTABLE
inline constexpr int32_t p_bartable = 95; ///< SURFACE_TYPE_P_BARTABLE
inline constexpr int32_t p_underwaterlush = 96; ///< SURFACE_TYPE_P_UNDERWATERLUSH
inline constexpr int32_t p_underwaterbarren = 97; ///< SURFACE_TYPE_P_UNDERWATERBARREN
inline constexpr int32_t p_underwatercoral = 98; ///< SURFACE_TYPE_P_UNDERWATERCORAL
inline constexpr int32_t p_underwaterdeep = 99; ///< SURFACE_TYPE_P_UNDERWATERDEEP
inline constexpr int32_t p_riverbed = 100; ///< SURFACE_TYPE_P_RIVERBED
inline constexpr int32_t p_rubble = 101; ///< SURFACE_TYPE_P_RUBBLE
inline constexpr int32_t p_bedroomfloor = 102; ///< SURFACE_TYPE_P_BEDROOMFLOOR
inline constexpr int32_t p_kirchenfloor = 103; ///< SURFACE_TYPE_P_KIRCHENFLOOR
inline constexpr int32_t p_livingrmfloor = 104; ///< SURFACE_TYPE_P_LIVINGRMFLOOR
inline constexpr int32_t p_corridorfloor = 105; ///< SURFACE_TYPE_P_CORRIDORFLOOR
inline constexpr int32_t p_711floor = 106; ///< SURFACE_TYPE_P_711FLOOR
inline constexpr int32_t p_fastfoodfloor = 107; ///< SURFACE_TYPE_P_FASTFOODFLOOR
inline constexpr int32_t p_skankyfloor = 108; ///< SURFACE_TYPE_P_SKANKYFLOOR
inline constexpr int32_t p_mountain = 109; ///< SURFACE_TYPE_P_MOUNTAIN
inline constexpr int32_t p_marsh = 110; ///< SURFACE_TYPE_P_MARSH
inline constexpr int32_t p_bushy = 111; ///< SURFACE_TYPE_P_BUSHY
inline constexpr int32_t p_bushymix = 112; ///< SURFACE_TYPE_P_BUSHYMIX
inline constexpr int32_t p_bushydry = 113; ///< SURFACE_TYPE_P_BUSHYDRY
inline constexpr int32_t p_bushymid = 114; ///< SURFACE_TYPE_P_BUSHYMID
inline constexpr int32_t p_grassweeflowers = 115; ///< SURFACE_TYPE_P_GRASSWEEFLOWERS
inline constexpr int32_t p_grassdrytall = 116; ///< SURFACE_TYPE_P_GRASSDRYTALL
inline constexpr int32_t p_grasslushtall = 117; ///< SURFACE_TYPE_P_GRASSLUSHTALL
inline constexpr int32_t p_grassgrnmix = 118; ///< SURFACE_TYPE_P_GRASSGRNMIX
inline constexpr int32_t p_grassbrnmix = 119; ///< SURFACE_TYPE_P_GRASSBRNMIX
inline constexpr int32_t p_grasslow = 120; ///< SURFACE_TYPE_P_GRASSLOW
inline constexpr int32_t p_grassrocky = 121; ///< SURFACE_TYPE_P_GRASSROCKY
inline constexpr int32_t p_grasssmalltrees = 122; ///< SURFACE_TYPE_P_GRASSSMALLTREES
inline constexpr int32_t p_dirtrocky = 123; ///< SURFACE_TYPE_P_DIRTROCKY
inline constexpr int32_t p_dirtweeds = 124; ///< SURFACE_TYPE_P_DIRTWEEDS
inline constexpr int32_t p_grassweeds = 125; ///< SURFACE_TYPE_P_GRASSWEEDS
inline constexpr int32_t p_riveredge = 126; ///< SURFACE_TYPE_P_RIVEREDGE
inline constexpr int32_t p_poolside = 127; ///< SURFACE_TYPE_P_POOLSIDE
inline constexpr int32_t p_foreststumps = 128; ///< SURFACE_TYPE_P_FORESTSTUMPS
inline constexpr int32_t p_foreststicks = 129; ///< SURFACE_TYPE_P_FORESTSTICKS
inline constexpr int32_t p_forrestleaves = 130; ///< SURFACE_TYPE_P_FORRESTLEAVES
inline constexpr int32_t p_desertrocks = 131; ///< SURFACE_TYPE_P_DESERTROCKS
inline constexpr int32_t p_forrestdry = 132; ///< SURFACE_TYPE_P_FORRESTDRY
inline constexpr int32_t p_sparseflowers = 133; ///< SURFACE_TYPE_P_SPARSEFLOWERS
inline constexpr int32_t p_buildingsite = 134; ///< SURFACE_TYPE_P_BUILDINGSITE
inline constexpr int32_t p_docklands = 135; ///< SURFACE_TYPE_P_DOCKLANDS
inline constexpr int32_t p_industrial = 136; ///< SURFACE_TYPE_P_INDUSTRIAL
inline constexpr int32_t p_industjetty = 137; ///< SURFACE_TYPE_P_INDUSTJETTY
inline constexpr int32_t p_concretelitter = 138; ///< SURFACE_TYPE_P_CONCRETELITTER
inline constexpr int32_t p_alleyrubish = 139; ///< SURFACE_TYPE_P_ALLEYRUBISH
inline constexpr int32_t p_junkyardpiles = 140; ///< SURFACE_TYPE_P_JUNKYARDPILES
inline constexpr int32_t p_junkyardgrnd = 141; ///< SURFACE_TYPE_P_JUNKYARDGRND
inline constexpr int32_t p_dump = 142; ///< SURFACE_TYPE_P_DUMP
inline constexpr int32_t p_cactusdense = 143; ///< SURFACE_TYPE_P_CACTUSDENSE
inline constexpr int32_t p_airportgrnd = 144; ///< SURFACE_TYPE_P_AIRPORTGRND
inline constexpr int32_t p_cornfield = 145; ///< SURFACE_TYPE_P_CORNFIELD
inline constexpr int32_t p_grasslight = 146; ///< SURFACE_TYPE_P_GRASSLIGHT
inline constexpr int32_t p_grasslighter = 147; ///< SURFACE_TYPE_P_GRASSLIGHTER
inline constexpr int32_t p_grasslighter2 = 148; ///< SURFACE_TYPE_P_GRASSLIGHTER2
inline constexpr int32_t p_grassmid1 = 149; ///< SURFACE_TYPE_P_GRASSMID1
inline constexpr int32_t p_grassmid2 = 150; ///< SURFACE_TYPE_P_GRASSMID2
inline constexpr int32_t p_grassdark = 151; ///< SURFACE_TYPE_P_GRASSDARK
inline constexpr int32_t p_grassdark2 = 152; ///< SURFACE_TYPE_P_GRASSDARK2
inline constexpr int32_t p_grassdirtmix = 153; ///< SURFACE_TYPE_P_GRASSDIRTMIX
inline constexpr int32_t p_riverbedstone = 154; ///< SURFACE_TYPE_P_RIVERBEDSTONE
inline constexpr int32_t p_riverbedshallow = 155; ///< SURFACE_TYPE_P_RIVERBEDSHALLOW
inline constexpr int32_t p_riverbedweeds = 156; ///< SURFACE_TYPE_P_RIVERBEDWEEDS
inline constexpr int32_t p_seaweed = 157; ///< SURFACE_TYPE_P_SEAWEED
inline constexpr int32_t door = 158; ///< SURFACE_TYPE_DOOR
inline constexpr int32_t plasticbarrier = 159; ///< SURFACE_TYPE_PLASTICBARRIER
inline constexpr int32_t parkgrass = 160; ///< SURFACE_TYPE_PARKGRASS
inline constexpr int32_t stairsstone = 161; ///< SURFACE_TYPE_STAIRSSTONE
inline constexpr int32_t stairsmetal = 162; ///< SURFACE_TYPE_STAIRSMETAL
inline constexpr int32_t stairscarpet = 163; ///< SURFACE_TYPE_STAIRSCARPET
inline constexpr int32_t floormetal = 164; ///< SURFACE_TYPE_FLOORMETAL
inline constexpr int32_t floorconcrete = 165; ///< SURFACE_TYPE_FLOORCONCRETE
inline constexpr int32_t bin_bag = 166; ///< SURFACE_TYPE_BIN_BAG
inline constexpr int32_t thin_metal_sheet = 167; ///< SURFACE_TYPE_THIN_METAL_SHEET
inline constexpr int32_t metal_barrel = 168; ///< SURFACE_TYPE_METAL_BARREL
inline constexpr int32_t plastic_cone = 169; ///< SURFACE_TYPE_PLASTIC_CONE
inline constexpr int32_t plastic_dumpster = 170; ///< SURFACE_TYPE_PLASTIC_DUMPSTER
inline constexpr int32_t metal_dumpster = 171; ///< SURFACE_TYPE_METAL_DUMPSTER
inline constexpr int32_t wood_picket_fence = 172; ///< SURFACE_TYPE_WOOD_PICKET_FENCE
inline constexpr int32_t wood_slatted_fence = 173; ///< SURFACE_TYPE_WOOD_SLATTED_FENCE
inline constexpr int32_t wood_ranch_fence = 174; ///< SURFACE_TYPE_WOOD_RANCH_FENCE
inline constexpr int32_t unbreakable_glass = 175; ///< SURFACE_TYPE_UNBREAKABLE_GLASS
inline constexpr int32_t hay_bale = 176; ///< SURFACE_TYPE_HAY_BALE
inline constexpr int32_t gore = 177; ///< SURFACE_TYPE_GORE
inline constexpr int32_t railtrack = 178; ///< SURFACE_TYPE_RAILTRACK
inline constexpr int32_t num_surface_types = 179; ///< NUM_SURFACE_TYPES
} // namespace gtasamf::game::surface_types
namespace gtasamf::game::sets {
inline constexpr const entry (&surface_types)[180] = ::gtasamf_game_set_surface_types;
}

/// camera modes
namespace gtasamf::game::camera_modes {
inline constexpr int32_t none = 0; ///< MODE_NONE
inline constexpr int32_t topdown = 1; ///< MODE_TOPDOWN
inline constexpr int32_t gtaclassic = 2; ///< MODE_GTACLASSIC
inline constexpr int32_t behindcar = 3; ///< MODE_BEHINDCAR
inline constexpr int32_t followped = 4; ///< MODE_FOLLOWPED
inline constexpr int32_t aiming = 5; ///< MODE_AIMING
inline constexpr int32_t debug = 6; ///< MODE_DEBUG
inline constexpr int32_t sniper = 7; ///< MODE_SNIPER
inline constexpr int32_t rocketlauncher = 8; ///< MODE_ROCKETLAUNCHER
inline constexpr int32_t modelview = 9; ///< MODE_MODELVIEW
inline constexpr int32_t bill = 10; ///< MODE_BILL
inline constexpr int32_t syphon = 11; ///< MODE_SYPHON
inline constexpr int32_t circle = 12; ///< MODE_CIRCLE
inline constexpr int32_t cheesyzoom = 13; ///< MODE_CHEESYZOOM
inline constexpr int32_t wheelcam = 14; ///< MODE_WHEELCAM
inline constexpr int32_t fixed = 15; ///< MODE_FIXED
inline constexpr int32_t _1stperson = 16; ///< MODE_1STPERSON
inline constexpr int32_t flyby = 17; ///< MODE_FLYBY
inline constexpr int32_t cam_on_a_string = 18; ///< MODE_CAM_ON_A_STRING
inline constexpr int32_t reaction = 19; ///< MODE_REACTION
inline constexpr int32_t follow_ped_with_bind = 20; ///< MODE_FOLLOW_PED_WITH_BIND
inline constexpr int32_t chris = 21; ///< MODE_CHRIS
inline constexpr int32_t behindboat = 22; ///< MODE_BEHINDBOAT
inline constexpr int32_t player_fallen_water = 23; ///< MODE_PLAYER_FALLEN_WATER
inline constexpr int32_t cam_on_train_roof = 24; ///< MODE_CAM_ON_TRAIN_ROOF
inline constexpr int32_t cam_running_side_train = 25; ///< MODE_CAM_RUNNING_SIDE_TRAIN
inline constexpr int32_t blood_on_the_tracks = 26; ///< MODE_BLOOD_ON_THE_TRACKS
inline constexpr int32_t im_the_passenger_woowoo = 27; ///< MODE_IM_THE_PASSENGER_WOOWOO
inline constexpr int32_t syphon_crim_in_front = 28; ///< MODE_SYPHON_CRIM_IN_FRONT
inline constexpr int32_t ped_dead_baby = 29; ///< MODE_PED_DEAD_BABY
inline constexpr int32_t pillows_paps = 30; ///< MODE_PILLOWS_PAPS
inline constexpr int32_t look_at_cars = 31; ///< MODE_LOOK_AT_CARS
inline constexpr int32_t arrestcam_one = 32; ///< MODE_ARRESTCAM_ONE
inline constexpr int32_t arrestcam_two = 33; ///< MODE_ARRESTCAM_TWO
inline constexpr int32_t m16_1stperson = 34; ///< MODE_M16_1STPERSON
inline constexpr int32_t special_fixed_for_syphon = 35; ///< MODE_SPECIAL_FIXED_FOR_SYPHON
inline constexpr int32_t fight_cam = 36; ///< MODE_FIGHT_CAM
inline constexpr int32_t top_down_ped = 37; ///< MODE_TOP_DOWN_PED
inline constexpr int32_t lighthouse = 38; ///< MODE_LIGHTHOUSE
inline constexpr int32_t sniper_runabout = 39; ///< MODE_SNIPER_RUNABOUT
inline constexpr int32_t rocketlauncher_runabout = 40; ///< MODE_ROCKETLAUNCHER_RUNABOUT
inline constexpr int32_t _1stperson_runabout = 41; ///< MODE_1STPERSON_RUNABOUT
inline constexpr int32_t m16_1stperson_runabout = 42; ///< MODE_M16_1STPERSON_RUNABOUT
inline constexpr int32_t fight_cam_runabout = 43; ///< MODE_FIGHT_CAM_RUNABOUT
inline constexpr int32_t editor = 44; ///< MODE_EDITOR
inline constexpr int32_t helicannon_1stperson = 45; ///< MODE_HELICANNON_1STPERSON
inline constexpr int32_t camera = 46; ///< MODE_CAMERA
inline constexpr int32_t attachcam = 47; ///< MODE_ATTACHCAM
inline constexpr int32_t twoplayer = 48; ///< MODE_TWOPLAYER
inline constexpr int32_t twoplayer_in_car_and_shooting = 49; ///< MODE_TWOPLAYER_IN_CAR_AND_SHOOTING
inline constexpr int32_t twoplayer_separate_cars = 50; ///< MODE_TWOPLAYER_SEPARATE_CARS
inline constexpr int32_t rocketlauncher_hs = 51; ///< MODE_ROCKETLAUNCHER_HS
inline constexpr int32_t rocketlauncher_runabout_hs = 52; ///< MODE_ROCKETLAUNCHER_RUNABOUT_HS
inline constexpr int32_t aimweapon = 53; ///< MODE_AIMWEAPON
inline constexpr int32_t twoplayer_separate_cars_topdown = 54; ///< MODE_TWOPLAYER_SEPARATE_CARS_TOPDOWN
inline constexpr int32_t aimweapon_fromcar = 55; ///< MODE_AIMWEAPON_FROMCAR
inline constexpr int32_t dw_heli_chase = 56; ///< MODE_DW_HELI_CHASE
inline constexpr int32_t dw_cam_man = 57; ///< MODE_DW_CAM_MAN
inline constexpr int32_t dw_birdy = 58; ///< MODE_DW_BIRDY
inline constexpr int32_t dw_plane_spotter = 59; ///< MODE_DW_PLANE_SPOTTER
inline constexpr int32_t dw_dog_fight = 60; ///< MODE_DW_DOG_FIGHT
inline constexpr int32_t dw_fish = 61; ///< MODE_DW_FISH
inline constexpr int32_t dw_planecam1 = 62; ///< MODE_DW_PLANECAM1
inline constexpr int32_t dw_planecam2 = 63; ///< MODE_DW_PLANECAM2
inline constexpr int32_t dw_planecam3 = 64; ///< MODE_DW_PLANECAM3
inline constexpr int32_t aimweapon_attached = 65; ///< MODE_AIMWEAPON_ATTACHED
} // namespace gtasamf::game::camera_modes
namespace gtasamf::game::sets {
inline constexpr const entry (&camera_modes)[66] = ::gtasamf_game_set_camera_modes;
}

/// 3D marker shapes
namespace gtasamf::game::marker_types {
inline constexpr int32_t arrow = 0; ///< MARKER3D_ARROW
inline constexpr int32_t cylinder2 = 1; ///< MARKER3D_CYLINDER2
inline constexpr int32_t tube = 2; ///< MARKER3D_TUBE
inline constexpr int32_t arrow2 = 3; ///< MARKER3D_ARROW2
inline constexpr int32_t torus = 4; ///< MARKER3D_TORUS
inline constexpr int32_t cone = 5; ///< MARKER3D_CONE
inline constexpr int32_t cone_no_collision = 6; ///< MARKER3D_CONE_NO_COLLISION
inline constexpr int32_t num = 7; ///< MARKER3D_NUM
} // namespace gtasamf::game::marker_types
namespace gtasamf::game::sets {
inline constexpr const entry (&marker_types)[8] = ::gtasamf_game_set_marker_types;
}

/// checkpoint shapes
namespace gtasamf::game::checkpoint_types {
inline constexpr int32_t tube = 0; ///< CHECKPOINT_TUBE
inline constexpr int32_t endtube = 1; ///< CHECKPOINT_ENDTUBE
inline constexpr int32_t emptytube = 2; ///< CHECKPOINT_EMPTYTUBE
inline constexpr int32_t torus = 3; ///< CHECKPOINT_TORUS
inline constexpr int32_t torus_nofade = 4; ///< CHECKPOINT_TORUS_NOFADE
inline constexpr int32_t torusrot = 5; ///< CHECKPOINT_TORUSROT
inline constexpr int32_t torusthrough = 6; ///< CHECKPOINT_TORUSTHROUGH
inline constexpr int32_t torus_updown = 7; ///< CHECKPOINT_TORUS_UPDOWN
inline constexpr int32_t torus_down = 8; ///< CHECKPOINT_TORUS_DOWN
inline constexpr int32_t num = 9; ///< CHECKPOINT_NUM
} // namespace gtasamf::game::checkpoint_types
namespace gtasamf::game::sets {
inline constexpr const entry (&checkpoint_types)[10] = ::gtasamf_game_set_checkpoint_types;
}

/// corona shapes
namespace gtasamf::game::corona_types {
inline constexpr int32_t shinystar = 0; ///< CORONATYPE_SHINYSTAR
inline constexpr int32_t headlight = 1; ///< CORONATYPE_HEADLIGHT
inline constexpr int32_t moon = 2; ///< CORONATYPE_MOON
inline constexpr int32_t reflection = 3; ///< CORONATYPE_REFLECTION
inline constexpr int32_t headlightline = 4; ///< CORONATYPE_HEADLIGHTLINE
inline constexpr int32_t hex = 5; ///< CORONATYPE_HEX
inline constexpr int32_t circle = 6; ///< CORONATYPE_CIRCLE
inline constexpr int32_t ring = 7; ///< CORONATYPE_RING
inline constexpr int32_t streak = 8; ///< CORONATYPE_STREAK
inline constexpr int32_t torus = 9; ///< CORONATYPE_TORUS
inline constexpr int32_t none = 10; ///< CORONATYPE_NONE
} // namespace gtasamf::game::corona_types
namespace gtasamf::game::sets {
inline constexpr const entry (&corona_types)[11] = ::gtasamf_game_set_corona_types;
}

/// text font styles
namespace gtasamf::game::font_styles {
inline constexpr int32_t bank = 0; ///< FO_FONT_STYLE_BANK
inline constexpr int32_t standard = 1; ///< FO_FONT_STYLE_STANDARD
inline constexpr int32_t spaceage = 2; ///< FO_FONT_STYLE_SPACEAGE
inline constexpr int32_t heading = 3; ///< FO_FONT_STYLE_HEADING
inline constexpr int32_t japan_bank = 4; ///< FO_FONT_STYLE_JAPAN_BANK
inline constexpr int32_t heading_japan = 5; ///< FO_FONT_STYLE_HEADING_JAPAN
inline constexpr int32_t standard_japan = 6; ///< FO_FONT_STYLE_STANDARD_JAPAN
inline constexpr int32_t japan = 2; ///< FO_FONT_STYLE_JAPAN, an alias
} // namespace gtasamf::game::font_styles
namespace gtasamf::game::sets {
inline constexpr const entry (&font_styles)[8] = ::gtasamf_game_set_font_styles;
}

/// text alignments
namespace gtasamf::game::font_alignments {
inline constexpr int32_t centre = 0; ///< FO_CENTRE
inline constexpr int32_t left = 1; ///< FO_LEFT
inline constexpr int32_t right = 2; ///< FO_RIGHT
} // namespace gtasamf::game::font_alignments
namespace gtasamf::game::sets {
inline constexpr const entry (&font_alignments)[3] = ::gtasamf_game_set_font_alignments;
}

/// kinds of entity
namespace gtasamf::game::entity_types {
inline constexpr int32_t nothing = 0; ///< ENTITY_TYPE_NOTHING
inline constexpr int32_t building = 1; ///< ENTITY_TYPE_BUILDING
inline constexpr int32_t vehicle = 2; ///< ENTITY_TYPE_VEHICLE
inline constexpr int32_t ped = 3; ///< ENTITY_TYPE_PED
inline constexpr int32_t object = 4; ///< ENTITY_TYPE_OBJECT
inline constexpr int32_t dummy = 5; ///< ENTITY_TYPE_DUMMY
inline constexpr int32_t notinpools = 6; ///< ENTITY_TYPE_NOTINPOOLS
} // namespace gtasamf::game::entity_types
namespace gtasamf::game::sets {
inline constexpr const entry (&entity_types)[7] = ::gtasamf_game_set_entity_types;
}

/// an entity's status (player, physics, abandoned...)
namespace gtasamf::game::entity_statuses {
inline constexpr int32_t player = 0; ///< STATUS_PLAYER
inline constexpr int32_t player_playbackfrombuffer = 1; ///< STATUS_PLAYER_PLAYBACKFROMBUFFER
inline constexpr int32_t simple = 2; ///< STATUS_SIMPLE
inline constexpr int32_t physics = 3; ///< STATUS_PHYSICS
inline constexpr int32_t abandoned = 4; ///< STATUS_ABANDONED
inline constexpr int32_t wrecked = 5; ///< STATUS_WRECKED
inline constexpr int32_t train_moving = 6; ///< STATUS_TRAIN_MOVING
inline constexpr int32_t train_not_moving = 7; ///< STATUS_TRAIN_NOT_MOVING
inline constexpr int32_t player_remote = 8; ///< STATUS_PLAYER_REMOTE
inline constexpr int32_t player_disabled = 9; ///< STATUS_PLAYER_DISABLED
inline constexpr int32_t trailer = 10; ///< STATUS_TRAILER
inline constexpr int32_t simple_trailer = 11; ///< STATUS_SIMPLE_TRAILER
inline constexpr int32_t ghost = 12; ///< STATUS_GHOST
} // namespace gtasamf::game::entity_statuses
namespace gtasamf::game::sets {
inline constexpr const entry (&entity_statuses)[13] = ::gtasamf_game_set_entity_statuses;
}

/// kinds of model
namespace gtasamf::game::model_info_types {
inline constexpr int32_t none = 0; ///< MI_TYPE_NONE
inline constexpr int32_t atomic = 1; ///< MI_TYPE_ATOMIC
inline constexpr int32_t mlo = 2; ///< MI_TYPE_MLO
inline constexpr int32_t time = 3; ///< MI_TYPE_TIME
inline constexpr int32_t weapon = 4; ///< MI_TYPE_WEAPON
inline constexpr int32_t clump = 5; ///< MI_TYPE_CLUMP
inline constexpr int32_t vehicle = 6; ///< MI_TYPE_VEHICLE
inline constexpr int32_t ped = 7; ///< MI_TYPE_PED
inline constexpr int32_t lod = 8; ///< MI_TYPE_LOD
inline constexpr int32_t xtracomps = 9; ///< MI_TYPE_XTRACOMPS
} // namespace gtasamf::game::model_info_types
namespace gtasamf::game::sets {
inline constexpr const entry (&model_info_types)[10] = ::gtasamf_game_set_model_info_types;
}

/// animation IDs
namespace gtasamf::game::animations {
inline constexpr int32_t std_walk = 0; ///< ANIM_STD_WALK
inline constexpr int32_t std_run = 1; ///< ANIM_STD_RUN
inline constexpr int32_t std_runfast = 2; ///< ANIM_STD_RUNFAST
inline constexpr int32_t std_idle = 3; ///< ANIM_STD_IDLE
inline constexpr int32_t std_roadcross = 4; ///< ANIM_STD_ROADCROSS
inline constexpr int32_t std_startwalk = 5; ///< ANIM_STD_STARTWALK
inline constexpr int32_t std_runstop1 = 6; ///< ANIM_STD_RUNSTOP1
inline constexpr int32_t std_runstop2 = 7; ///< ANIM_STD_RUNSTOP2
inline constexpr int32_t std_idle_cam = 8; ///< ANIM_STD_IDLE_CAM
inline constexpr int32_t std_idle_hbhb = 9; ///< ANIM_STD_IDLE_HBHB
inline constexpr int32_t std_idle_tired = 10; ///< ANIM_STD_IDLE_TIRED
inline constexpr int32_t std_idle_biggun = 11; ///< ANIM_STD_IDLE_BIGGUN
inline constexpr int32_t std_chat = 12; ///< ANIM_STD_CHAT
inline constexpr int32_t std_hailtaxi = 13; ///< ANIM_STD_HAILTAXI
inline constexpr int32_t std_idle_swim = 14; ///< ANIM_STD_IDLE_SWIM
inline constexpr int32_t std_ko_front = 15; ///< ANIM_STD_KO_FRONT
inline constexpr int32_t std_ko_left = 16; ///< ANIM_STD_KO_LEFT
inline constexpr int32_t std_ko_back = 17; ///< ANIM_STD_KO_BACK
inline constexpr int32_t std_ko_right = 18; ///< ANIM_STD_KO_RIGHT
inline constexpr int32_t std_ko_shot_face = 19; ///< ANIM_STD_KO_SHOT_FACE
inline constexpr int32_t std_ko_shot_stomach = 20; ///< ANIM_STD_KO_SHOT_STOMACH
inline constexpr int32_t std_choking_gas = 21; ///< ANIM_STD_CHOKING_GAS
inline constexpr int32_t std_spinforward_left = 22; ///< ANIM_STD_SPINFORWARD_LEFT
inline constexpr int32_t std_spinforward_right = 23; ///< ANIM_STD_SPINFORWARD_RIGHT
inline constexpr int32_t std_highimpact_front = 24; ///< ANIM_STD_HIGHIMPACT_FRONT
inline constexpr int32_t std_highimpact_left = 25; ///< ANIM_STD_HIGHIMPACT_LEFT
inline constexpr int32_t std_highimpact_back = 26; ///< ANIM_STD_HIGHIMPACT_BACK
inline constexpr int32_t std_highimpact_right = 27; ///< ANIM_STD_HIGHIMPACT_RIGHT
inline constexpr int32_t std_hitbygun_front = 28; ///< ANIM_STD_HITBYGUN_FRONT
inline constexpr int32_t std_hitbygun_left = 29; ///< ANIM_STD_HITBYGUN_LEFT
inline constexpr int32_t std_hitbygun_back = 30; ///< ANIM_STD_HITBYGUN_BACK
inline constexpr int32_t std_hitbygun_right = 31; ///< ANIM_STD_HITBYGUN_RIGHT
inline constexpr int32_t std_hit_front = 32; ///< ANIM_STD_HIT_FRONT
inline constexpr int32_t std_hit_left = 33; ///< ANIM_STD_HIT_LEFT
inline constexpr int32_t std_hit_back = 34; ///< ANIM_STD_HIT_BACK
inline constexpr int32_t std_hit_right = 35; ///< ANIM_STD_HIT_RIGHT
inline constexpr int32_t std_hit_floor = 36; ///< ANIM_STD_HIT_FLOOR
inline constexpr int32_t std_hit_walk = 37; ///< ANIM_STD_HIT_WALK
inline constexpr int32_t std_hit_wall = 38; ///< ANIM_STD_HIT_WALL
inline constexpr int32_t std_hit_floor_front = 39; ///< ANIM_STD_HIT_FLOOR_FRONT
inline constexpr int32_t std_hit_behind = 40; ///< ANIM_STD_HIT_BEHIND
inline constexpr int32_t std_melee_fwd = 41; ///< ANIM_STD_MELEE_FWD
inline constexpr int32_t std_melee_left = 42; ///< ANIM_STD_MELEE_LEFT
inline constexpr int32_t std_melee_back = 43; ///< ANIM_STD_MELEE_BACK
inline constexpr int32_t std_melee_right = 44; ///< ANIM_STD_MELEE_RIGHT
inline constexpr int32_t std_fight_shuffle_f = 45; ///< ANIM_STD_FIGHT_SHUFFLE_F
inline constexpr int32_t std_fight_shuffle_b = 46; ///< ANIM_STD_FIGHT_SHUFFLE_B
inline constexpr int32_t std_fight_2idle = 47; ///< ANIM_STD_FIGHT_2IDLE
inline constexpr int32_t std_detonate = 48; ///< ANIM_STD_DETONATE
inline constexpr int32_t std_weapon_stance = 49; ///< ANIM_STD_WEAPON_STANCE
inline constexpr int32_t std_weapon_fwd = 50; ///< ANIM_STD_WEAPON_FWD
inline constexpr int32_t std_weapon_left = 51; ///< ANIM_STD_WEAPON_LEFT
inline constexpr int32_t std_weapon_back = 52; ///< ANIM_STD_WEAPON_BACK
inline constexpr int32_t std_weapon_right = 53; ///< ANIM_STD_WEAPON_RIGHT
inline constexpr int32_t std_weapon_2idle = 54; ///< ANIM_STD_WEAPON_2IDLE
inline constexpr int32_t std_weapon_crouch = 55; ///< ANIM_STD_WEAPON_CROUCH
inline constexpr int32_t std_weapon_crouch_fwd = 56; ///< ANIM_STD_WEAPON_CROUCH_FWD
inline constexpr int32_t std_weapon_crouch_left = 57; ///< ANIM_STD_WEAPON_CROUCH_LEFT
inline constexpr int32_t std_weapon_crouch_back = 58; ///< ANIM_STD_WEAPON_CROUCH_BACK
inline constexpr int32_t std_weapon_crouch_right = 59; ///< ANIM_STD_WEAPON_CROUCH_RIGHT
inline constexpr int32_t std_car_sit = 60; ///< ANIM_STD_CAR_SIT
inline constexpr int32_t std_car_sit_lo = 61; ///< ANIM_STD_CAR_SIT_LO
inline constexpr int32_t std_car_sit_bad = 62; ///< ANIM_STD_CAR_SIT_BAD
inline constexpr int32_t std_car_sit_pro = 63; ///< ANIM_STD_CAR_SIT_PRO
inline constexpr int32_t std_car_sit_p = 64; ///< ANIM_STD_CAR_SIT_P
inline constexpr int32_t std_car_sit_p_lo = 65; ///< ANIM_STD_CAR_SIT_P_LO
inline constexpr int32_t std_car_drive_left = 66; ///< ANIM_STD_CAR_DRIVE_LEFT
inline constexpr int32_t std_car_drive_right = 67; ///< ANIM_STD_CAR_DRIVE_RIGHT
inline constexpr int32_t std_car_drive_left_lo = 68; ///< ANIM_STD_CAR_DRIVE_LEFT_LO
inline constexpr int32_t std_car_drive_right_lo = 69; ///< ANIM_STD_CAR_DRIVE_RIGHT_LO
inline constexpr int32_t std_car_drive_left_bad = 70; ///< ANIM_STD_CAR_DRIVE_LEFT_BAD
inline constexpr int32_t std_car_drive_right_bad = 71; ///< ANIM_STD_CAR_DRIVE_RIGHT_BAD
inline constexpr int32_t std_car_drive_left_pro = 72; ///< ANIM_STD_CAR_DRIVE_LEFT_PRO
inline constexpr int32_t std_car_drive_right_pro = 73; ///< ANIM_STD_CAR_DRIVE_RIGHT_PRO
inline constexpr int32_t std_car_driveby_left = 74; ///< ANIM_STD_CAR_DRIVEBY_LEFT
inline constexpr int32_t std_car_driveby_right = 75; ///< ANIM_STD_CAR_DRIVEBY_RIGHT
inline constexpr int32_t std_car_driveby_left_lo = 76; ///< ANIM_STD_CAR_DRIVEBY_LEFT_LO
inline constexpr int32_t std_car_driveby_right_lo = 77; ///< ANIM_STD_CAR_DRIVEBY_RIGHT_LO
inline constexpr int32_t std_car_lookbehind = 78; ///< ANIM_STD_CAR_LOOKBEHIND
inline constexpr int32_t std_car_lookbehind_bad = 79; ///< ANIM_STD_CAR_LOOKBEHIND_BAD
inline constexpr int32_t std_car_lookbehind_pro = 80; ///< ANIM_STD_CAR_LOOKBEHIND_PRO
inline constexpr int32_t std_boat_drive = 81; ///< ANIM_STD_BOAT_DRIVE
inline constexpr int32_t std_boat_drive_left = 82; ///< ANIM_STD_BOAT_DRIVE_LEFT
inline constexpr int32_t std_boat_drive_right = 83; ///< ANIM_STD_BOAT_DRIVE_RIGHT
inline constexpr int32_t std_boat_lookbehind = 84; ///< ANIM_STD_BOAT_LOOKBEHIND
inline constexpr int32_t std_car_drive_left_slow = 85; ///< ANIM_STD_CAR_DRIVE_LEFT_SLOW
inline constexpr int32_t std_car_drive_right_slow = 86; ///< ANIM_STD_CAR_DRIVE_RIGHT_SLOW
inline constexpr int32_t std_car_drive_left_bad_slow = 87; ///< ANIM_STD_CAR_DRIVE_LEFT_BAD_SLOW
inline constexpr int32_t std_car_drive_right_bad_slow = 88; ///< ANIM_STD_CAR_DRIVE_RIGHT_BAD_SLOW
inline constexpr int32_t std_car_drive_left_pro_slow = 89; ///< ANIM_STD_CAR_DRIVE_LEFT_PRO_SLOW
inline constexpr int32_t std_car_drive_right_pro_slow = 90; ///< ANIM_STD_CAR_DRIVE_RIGHT_PRO_SLOW
inline constexpr int32_t std_car_sit_truck = 91; ///< ANIM_STD_CAR_SIT_TRUCK
inline constexpr int32_t std_car_drive_left_truck = 92; ///< ANIM_STD_CAR_DRIVE_LEFT_TRUCK
inline constexpr int32_t std_car_drive_right_truck = 93; ///< ANIM_STD_CAR_DRIVE_RIGHT_TRUCK
inline constexpr int32_t std_car_lookbehind_truck = 94; ///< ANIM_STD_CAR_LOOKBEHIND_TRUCK
inline constexpr int32_t std_car_sit_kart = 95; ///< ANIM_STD_CAR_SIT_KART
inline constexpr int32_t std_car_drive_left_kart = 96; ///< ANIM_STD_CAR_DRIVE_LEFT_KART
inline constexpr int32_t std_car_drive_right_kart = 97; ///< ANIM_STD_CAR_DRIVE_RIGHT_KART
inline constexpr int32_t std_car_lookbehind_kart = 98; ///< ANIM_STD_CAR_LOOKBEHIND_KART
inline constexpr int32_t std_bike_pickup_lhs = 99; ///< ANIM_STD_BIKE_PICKUP_LHS
inline constexpr int32_t std_bike_pickup_rhs = 100; ///< ANIM_STD_BIKE_PICKUP_RHS
inline constexpr int32_t std_bike_pullup_lhs = 101; ///< ANIM_STD_BIKE_PULLUP_LHS
inline constexpr int32_t std_bike_pullup_rhs = 102; ///< ANIM_STD_BIKE_PULLUP_RHS
inline constexpr int32_t std_bike_elbow_lhs = 103; ///< ANIM_STD_BIKE_ELBOW_LHS
inline constexpr int32_t std_bike_elbow_rhs = 104; ///< ANIM_STD_BIKE_ELBOW_RHS
inline constexpr int32_t std_bike_falloff = 105; ///< ANIM_STD_BIKE_FALLOFF
inline constexpr int32_t std_bike_fallback = 106; ///< ANIM_STD_BIKE_FALLBACK
inline constexpr int32_t std_car_hookertalk = 107; ///< ANIM_STD_CAR_HOOKERTALK
inline constexpr int32_t std_crawlout_lhs = 108; ///< ANIM_STD_CRAWLOUT_LHS
inline constexpr int32_t std_crawlout_rhs = 109; ///< ANIM_STD_CRAWLOUT_RHS
inline constexpr int32_t std_rollout_lhs = 110; ///< ANIM_STD_ROLLOUT_LHS
inline constexpr int32_t std_rollout_rhs = 111; ///< ANIM_STD_ROLLOUT_RHS
inline constexpr int32_t std_get_up = 112; ///< ANIM_STD_GET_UP
inline constexpr int32_t std_get_up_left = 113; ///< ANIM_STD_GET_UP_LEFT
inline constexpr int32_t std_get_up_right = 114; ///< ANIM_STD_GET_UP_RIGHT
inline constexpr int32_t std_get_up_front = 115; ///< ANIM_STD_GET_UP_FRONT
inline constexpr int32_t std_jump_launch = 116; ///< ANIM_STD_JUMP_LAUNCH
inline constexpr int32_t std_jump_launch_r = 117; ///< ANIM_STD_JUMP_LAUNCH_R
inline constexpr int32_t std_jump_glide = 118; ///< ANIM_STD_JUMP_GLIDE
inline constexpr int32_t std_jump_land = 119; ///< ANIM_STD_JUMP_LAND
inline constexpr int32_t std_fall = 120; ///< ANIM_STD_FALL
inline constexpr int32_t std_fall_glide = 121; ///< ANIM_STD_FALL_GLIDE
inline constexpr int32_t std_fall_land = 122; ///< ANIM_STD_FALL_LAND
inline constexpr int32_t std_fall_collapse = 123; ///< ANIM_STD_FALL_COLLAPSE
inline constexpr int32_t std_fall_onback = 124; ///< ANIM_STD_FALL_ONBACK
inline constexpr int32_t std_fall_onfront = 125; ///< ANIM_STD_FALL_ONFRONT
inline constexpr int32_t std_evade_step = 126; ///< ANIM_STD_EVADE_STEP
inline constexpr int32_t std_evade_dive = 127; ///< ANIM_STD_EVADE_DIVE
inline constexpr int32_t std_climb_grab = 128; ///< ANIM_STD_CLIMB_GRAB
inline constexpr int32_t std_climb_idle = 129; ///< ANIM_STD_CLIMB_IDLE
inline constexpr int32_t std_climb_pullup = 130; ///< ANIM_STD_CLIMB_PULLUP
inline constexpr int32_t std_climb_standup = 131; ///< ANIM_STD_CLIMB_STANDUP
inline constexpr int32_t std_climb_standfinish = 132; ///< ANIM_STD_CLIMB_STANDFINISH
inline constexpr int32_t std_climb_vaultover = 133; ///< ANIM_STD_CLIMB_VAULTOVER
inline constexpr int32_t std_climb_vaultfinish = 134; ///< ANIM_STD_CLIMB_VAULTFINISH
inline constexpr int32_t std_xpress_scratch = 135; ///< ANIM_STD_XPRESS_SCRATCH
inline constexpr int32_t std_turn180 = 136; ///< ANIM_STD_TURN180
inline constexpr int32_t std_turn_l = 137; ///< ANIM_STD_TURN_L
inline constexpr int32_t std_turn_r = 138; ///< ANIM_STD_TURN_R
inline constexpr int32_t std_arrest = 139; ///< ANIM_STD_ARREST
inline constexpr int32_t std_drown = 140; ///< ANIM_STD_DROWN
inline constexpr int32_t std_duck_cower = 141; ///< ANIM_STD_DUCK_COWER
inline constexpr int32_t std_handsup = 142; ///< ANIM_STD_HANDSUP
inline constexpr int32_t std_handscower = 143; ///< ANIM_STD_HANDSCOWER
inline constexpr int32_t std_partial_fucku = 144; ///< ANIM_STD_PARTIAL_FUCKU
inline constexpr int32_t std_phone_in = 145; ///< ANIM_STD_PHONE_IN
inline constexpr int32_t std_phone_out = 146; ///< ANIM_STD_PHONE_OUT
inline constexpr int32_t std_phone_talk = 147; ///< ANIM_STD_PHONE_TALK
inline constexpr int32_t std_seat_down = 148; ///< ANIM_STD_SEAT_DOWN
inline constexpr int32_t std_seat_up = 149; ///< ANIM_STD_SEAT_UP
inline constexpr int32_t std_seat_idle = 150; ///< ANIM_STD_SEAT_IDLE
inline constexpr int32_t std_atm = 151; ///< ANIM_STD_ATM
inline constexpr int32_t std_abseil = 152; ///< ANIM_STD_ABSEIL
inline constexpr int32_t std_opendoor = 153; ///< ANIM_STD_OPENDOOR
inline constexpr int32_t std_facial_surprisepanic = 154; ///< ANIM_STD_FACIAL_SURPRISEPANIC
inline constexpr int32_t std_facial_surprisemild = 155; ///< ANIM_STD_FACIAL_SURPRISEMILD
inline constexpr int32_t std_facial_curiosity = 156; ///< ANIM_STD_FACIAL_CURIOSITY
inline constexpr int32_t std_facial_anger = 157; ///< ANIM_STD_FACIAL_ANGER
inline constexpr int32_t std_facial_happiness = 158; ///< ANIM_STD_FACIAL_HAPPINESS
inline constexpr int32_t std_facial_sadness = 159; ///< ANIM_STD_FACIAL_SADNESS
inline constexpr int32_t std_facial_talking = 160; ///< ANIM_STD_FACIAL_TALKING
inline constexpr int32_t std_facial_chewing = 161; ///< ANIM_STD_FACIAL_CHEWING
inline constexpr int32_t drive_relaxed_tap_l = 162; ///< ANIM_DRIVE_RELAXED_TAP_L
inline constexpr int32_t drive_relaxed_tap_r = 163; ///< ANIM_DRIVE_RELAXED_TAP_R
inline constexpr int32_t std_shove = 164; ///< ANIM_STD_SHOVE
inline constexpr int32_t std_look = 165; ///< ANIM_STD_LOOK
inline constexpr int32_t std_endchat1 = 166; ///< ANIM_STD_ENDCHAT1
inline constexpr int32_t std_endchat2 = 167; ///< ANIM_STD_ENDCHAT2
inline constexpr int32_t std_endchat3 = 168; ///< ANIM_STD_ENDCHAT3
inline constexpr int32_t std_car_smoking = 169; ///< ANIM_STD_CAR_SMOKING
inline constexpr int32_t std_car_smoking_pass = 170; ///< ANIM_STD_CAR_SMOKING_PASS
inline constexpr int32_t std_dam_arml_b = 171; ///< ANIM_STD_DAM_ARML_B
inline constexpr int32_t std_dam_arml_f = 172; ///< ANIM_STD_DAM_ARML_F
inline constexpr int32_t std_dam_arml_l = 173; ///< ANIM_STD_DAM_ARML_L
inline constexpr int32_t std_dam_armr_b = 174; ///< ANIM_STD_DAM_ARMR_B
inline constexpr int32_t std_dam_armr_f = 175; ///< ANIM_STD_DAM_ARMR_F
inline constexpr int32_t std_dam_armr_r = 176; ///< ANIM_STD_DAM_ARMR_R
inline constexpr int32_t std_dam_legl_b = 177; ///< ANIM_STD_DAM_LEGL_B
inline constexpr int32_t std_dam_legl_f = 178; ///< ANIM_STD_DAM_LEGL_F
inline constexpr int32_t std_dam_legl_l = 179; ///< ANIM_STD_DAM_LEGL_L
inline constexpr int32_t std_dam_legr_b = 180; ///< ANIM_STD_DAM_LEGR_B
inline constexpr int32_t std_dam_legr_f = 181; ///< ANIM_STD_DAM_LEGR_F
inline constexpr int32_t std_dam_legr_r = 182; ///< ANIM_STD_DAM_LEGR_R
inline constexpr int32_t std_dam_stomach_b = 183; ///< ANIM_STD_DAM_STOMACH_B
inline constexpr int32_t std_dam_stomach_f = 184; ///< ANIM_STD_DAM_STOMACH_F
inline constexpr int32_t std_dam_stomach_l = 185; ///< ANIM_STD_DAM_STOMACH_L
inline constexpr int32_t std_dam_stomach_r = 186; ///< ANIM_STD_DAM_STOMACH_R
inline constexpr int32_t std_dead_in_car_lhs = 187; ///< ANIM_STD_DEAD_IN_CAR_LHS
inline constexpr int32_t std_dead_in_car_rhs = 188; ///< ANIM_STD_DEAD_IN_CAR_RHS
inline constexpr int32_t std_car_radio = 189; ///< ANIM_STD_CAR_RADIO
inline constexpr int32_t std_gang_weapon_idle = 190; ///< ANIM_STD_GANG_WEAPON_IDLE
inline constexpr int32_t std_num = 191; ///< ANIM_STD_NUM
inline constexpr int32_t door_openleft = 192; ///< ANIM_DOOR_OPENLEFT
inline constexpr int32_t door_openright = 193; ///< ANIM_DOOR_OPENRIGHT
inline constexpr int32_t bike_ride = 194; ///< ANIM_BIKE_RIDE
inline constexpr int32_t bike_ready = 195; ///< ANIM_BIKE_READY
inline constexpr int32_t bike_left = 196; ///< ANIM_BIKE_LEFT
inline constexpr int32_t bike_right = 197; ///< ANIM_BIKE_RIGHT
inline constexpr int32_t bike_leanb = 198; ///< ANIM_BIKE_LEANB
inline constexpr int32_t bike_leanf = 199; ///< ANIM_BIKE_LEANF
inline constexpr int32_t bike_walkback = 200; ///< ANIM_BIKE_WALKBACK
inline constexpr int32_t bike_hit = 201; ///< ANIM_BIKE_HIT
inline constexpr int32_t bike_driveby_lhs = 202; ///< ANIM_BIKE_DRIVEBY_LHS
inline constexpr int32_t bike_driveby_rhs = 203; ///< ANIM_BIKE_DRIVEBY_RHS
inline constexpr int32_t bike_driveby_forward = 204; ///< ANIM_BIKE_DRIVEBY_FORWARD
inline constexpr int32_t bike_ride_p = 205; ///< ANIM_BIKE_RIDE_P
inline constexpr int32_t bike_bunnyhop = 206; ///< ANIM_BIKE_BUNNYHOP
inline constexpr int32_t bike_pedal = 207; ///< ANIM_BIKE_PEDAL
inline constexpr int32_t bike_sprint = 208; ///< ANIM_BIKE_SPRINT
inline constexpr int32_t attack_1 = 209; ///< ANIM_ATTACK_1
inline constexpr int32_t attack_2 = 210; ///< ANIM_ATTACK_2
inline constexpr int32_t attack_extra1 = 211; ///< ANIM_ATTACK_EXTRA1
inline constexpr int32_t attack_extra2 = 212; ///< ANIM_ATTACK_EXTRA2
inline constexpr int32_t attack_3 = 213; ///< ANIM_ATTACK_3
inline constexpr int32_t melee_attack_1 = 214; ///< ANIM_MELEE_ATTACK_1
inline constexpr int32_t melee_attack_2 = 215; ///< ANIM_MELEE_ATTACK_2
inline constexpr int32_t melee_attack_3 = 216; ///< ANIM_MELEE_ATTACK_3
inline constexpr int32_t melee_ground = 217; ///< ANIM_MELEE_GROUND
inline constexpr int32_t melee_running = 218; ///< ANIM_MELEE_RUNNING
inline constexpr int32_t melee_hit_1 = 219; ///< ANIM_MELEE_HIT_1
inline constexpr int32_t melee_hit_2 = 220; ///< ANIM_MELEE_HIT_2
inline constexpr int32_t melee_hit_3 = 221; ///< ANIM_MELEE_HIT_3
inline constexpr int32_t melee_block = 222; ///< ANIM_MELEE_BLOCK
inline constexpr int32_t melee_idle = 223; ///< ANIM_MELEE_IDLE
inline constexpr int32_t weapon_attack = 224; ///< ANIM_WEAPON_ATTACK
inline constexpr int32_t weapon_attack_crouch = 225; ///< ANIM_WEAPON_ATTACK_CROUCH
inline constexpr int32_t weapon_reload = 226; ///< ANIM_WEAPON_RELOAD
inline constexpr int32_t weapon_reload_crouch = 227; ///< ANIM_WEAPON_RELOAD_CROUCH
inline constexpr int32_t weapon_throw_start = 228; ///< ANIM_WEAPON_THROW_START
inline constexpr int32_t weapon_throw_lo = 229; ///< ANIM_WEAPON_THROW_LO
inline constexpr int32_t weapon_throw_hi = 230; ///< ANIM_WEAPON_THROW_HI
inline constexpr int32_t gangdb_window_lhs = 231; ///< ANIM_GANGDB_WINDOW_LHS
inline constexpr int32_t gangdb_roof_lhs = 232; ///< ANIM_GANGDB_ROOF_LHS
inline constexpr int32_t gangdb_fwd_lhs = 233; ///< ANIM_GANGDB_FWD_LHS
inline constexpr int32_t gangdb_bak_lhs = 234; ///< ANIM_GANGDB_BAK_LHS
inline constexpr int32_t gangdb_window_rhs = 235; ///< ANIM_GANGDB_WINDOW_RHS
inline constexpr int32_t gangdb_roof_rhs = 236; ///< ANIM_GANGDB_ROOF_RHS
inline constexpr int32_t gangdb_fwd_rhs = 237; ///< ANIM_GANGDB_FWD_RHS
inline constexpr int32_t gangdb_bak_rhs = 238; ///< ANIM_GANGDB_BAK_RHS
inline constexpr int32_t beach_lie_male_1 = 239; ///< ANIM_BEACH_LIE_MALE_1
inline constexpr int32_t beach_lie_male_2 = 240; ///< ANIM_BEACH_LIE_MALE_2
inline constexpr int32_t beach_lie_female_1 = 241; ///< ANIM_BEACH_LIE_FEMALE_1
inline constexpr int32_t beach_lie_female_2 = 242; ///< ANIM_BEACH_LIE_FEMALE_2
inline constexpr int32_t beach_lie_female_3 = 243; ///< ANIM_BEACH_LIE_FEMALE_3
inline constexpr int32_t sunbathe_down_male_1 = 244; ///< ANIM_SUNBATHE_DOWN_MALE_1
inline constexpr int32_t sunbathe_down_male_2 = 245; ///< ANIM_SUNBATHE_DOWN_MALE_2
inline constexpr int32_t sunbathe_down_female_1 = 246; ///< ANIM_SUNBATHE_DOWN_FEMALE_1
inline constexpr int32_t sunbathe_down_female_2 = 247; ///< ANIM_SUNBATHE_DOWN_FEMALE_2
inline constexpr int32_t sunbathe_down_female_3 = 248; ///< ANIM_SUNBATHE_DOWN_FEMALE_3
inline constexpr int32_t sunbathe_up_male_1 = 249; ///< ANIM_SUNBATHE_UP_MALE_1
inline constexpr int32_t sunbathe_up_male_2 = 250; ///< ANIM_SUNBATHE_UP_MALE_2
inline constexpr int32_t sunbathe_up_female_1 = 251; ///< ANIM_SUNBATHE_UP_FEMALE_1
inline constexpr int32_t sunbathe_up_female_2 = 252; ///< ANIM_SUNBATHE_UP_FEMALE_2
inline constexpr int32_t sunbathe_up_female_3 = 253; ///< ANIM_SUNBATHE_UP_FEMALE_3
inline constexpr int32_t sunbathe_idlea_male_1 = 254; ///< ANIM_SUNBATHE_IDLEA_MALE_1
inline constexpr int32_t sunbathe_idleb_male_1 = 255; ///< ANIM_SUNBATHE_IDLEB_MALE_1
inline constexpr int32_t sunbathe_idlec_male_1 = 256; ///< ANIM_SUNBATHE_IDLEC_MALE_1
inline constexpr int32_t sunbathe_idlea_female_1 = 257; ///< ANIM_SUNBATHE_IDLEA_FEMALE_1
inline constexpr int32_t sunbathe_idleb_female_1 = 258; ///< ANIM_SUNBATHE_IDLEB_FEMALE_1
inline constexpr int32_t sunbathe_idlec_female_1 = 259; ///< ANIM_SUNBATHE_IDLEC_FEMALE_1
inline constexpr int32_t medic_cpr = 260; ///< ANIM_MEDIC_CPR
inline constexpr int32_t player_idle1 = 261; ///< ANIM_PLAYER_IDLE1
inline constexpr int32_t player_idle2 = 262; ///< ANIM_PLAYER_IDLE2
inline constexpr int32_t player_idle3 = 263; ///< ANIM_PLAYER_IDLE3
inline constexpr int32_t player_idle4 = 264; ///< ANIM_PLAYER_IDLE4
inline constexpr int32_t riot_angry = 265; ///< ANIM_RIOT_ANGRY
inline constexpr int32_t riot_angry_b = 266; ///< ANIM_RIOT_ANGRY_B
inline constexpr int32_t riot_chant = 267; ///< ANIM_RIOT_CHANT
inline constexpr int32_t riot_punches = 268; ///< ANIM_RIOT_PUNCHES
inline constexpr int32_t riot_shout = 269; ///< ANIM_RIOT_SHOUT
inline constexpr int32_t riot_challenge = 270; ///< ANIM_RIOT_CHALLENGE
inline constexpr int32_t riot_fuckyou = 271; ///< ANIM_RIOT_FUCKYOU
inline constexpr int32_t strip_a = 272; ///< ANIM_STRIP_A
inline constexpr int32_t strip_b = 273; ///< ANIM_STRIP_B
inline constexpr int32_t strip_c = 274; ///< ANIM_STRIP_C
inline constexpr int32_t strip_d = 275; ///< ANIM_STRIP_D
inline constexpr int32_t strip_e = 276; ///< ANIM_STRIP_E
inline constexpr int32_t strip_f = 277; ///< ANIM_STRIP_F
inline constexpr int32_t strip_g = 278; ///< ANIM_STRIP_G
inline constexpr int32_t gang_talk_a = 279; ///< ANIM_GANG_TALK_A
inline constexpr int32_t gang_talk_b = 280; ///< ANIM_GANG_TALK_B
inline constexpr int32_t gang_talk_c = 281; ///< ANIM_GANG_TALK_C
inline constexpr int32_t gang_talk_d = 282; ///< ANIM_GANG_TALK_D
inline constexpr int32_t gang_talk_e = 283; ///< ANIM_GANG_TALK_E
inline constexpr int32_t gang_talk_f = 284; ///< ANIM_GANG_TALK_F
inline constexpr int32_t gang_talk_g = 285; ///< ANIM_GANG_TALK_G
inline constexpr int32_t gang_talk_h = 286; ///< ANIM_GANG_TALK_H
inline constexpr int32_t gang_drugs_deal = 287; ///< ANIM_GANG_DRUGS_DEAL
inline constexpr int32_t gang_drugs_buy = 288; ///< ANIM_GANG_DRUGS_BUY
inline constexpr int32_t gang_greet_a = 289; ///< ANIM_GANG_GREET_A
inline constexpr int32_t gang_greet_b = 290; ///< ANIM_GANG_GREET_B
inline constexpr int32_t gang_greet_ca = 291; ///< ANIM_GANG_GREET_CA
inline constexpr int32_t gang_greet_cb = 292; ///< ANIM_GANG_GREET_CB
inline constexpr int32_t gang_greet_d = 293; ///< ANIM_GANG_GREET_D
inline constexpr int32_t gang_greet_e = 294; ///< ANIM_GANG_GREET_E
inline constexpr int32_t gang_greet_f = 295; ///< ANIM_GANG_GREET_F
inline constexpr int32_t gang_shake_car = 296; ///< ANIM_GANG_SHAKE_CAR
inline constexpr int32_t gang_barge_car = 297; ///< ANIM_GANG_BARGE_CAR
inline constexpr int32_t gang_kick_car = 298; ///< ANIM_GANG_KICK_CAR
inline constexpr int32_t gang_drink = 299; ///< ANIM_GANG_DRINK
inline constexpr int32_t gang_smoke = 300; ///< ANIM_GANG_SMOKE
inline constexpr int32_t gang_drink_fat = 301; ///< ANIM_GANG_DRINK_FAT
inline constexpr int32_t gang_smoke_fat = 302; ///< ANIM_GANG_SMOKE_FAT
inline constexpr int32_t gang_carlean_in = 303; ///< ANIM_GANG_CARLEAN_IN
inline constexpr int32_t gang_carlean_loop = 304; ///< ANIM_GANG_CARLEAN_LOOP
inline constexpr int32_t gang_carlean_out = 305; ///< ANIM_GANG_CARLEAN_OUT
inline constexpr int32_t gang_join_yes = 306; ///< ANIM_GANG_JOIN_YES
inline constexpr int32_t gang_join_no = 307; ///< ANIM_GANG_JOIN_NO
inline constexpr int32_t attr_seatstep_down = 308; ///< ANIM_ATTR_SEATSTEP_DOWN
inline constexpr int32_t attr_seatstep_up = 309; ///< ANIM_ATTR_SEATSTEP_UP
inline constexpr int32_t attr_seatstep_idle = 310; ///< ANIM_ATTR_SEATSTEP_IDLE
inline constexpr int32_t swim_breast = 311; ///< ANIM_SWIM_BREAST
inline constexpr int32_t swim_crawl = 312; ///< ANIM_SWIM_CRAWL
inline constexpr int32_t swim_dive = 313; ///< ANIM_SWIM_DIVE
inline constexpr int32_t swim_uwater = 314; ///< ANIM_SWIM_UWATER
inline constexpr int32_t swim_uwater_idle = 315; ///< ANIM_SWIM_UWATER_IDLE
inline constexpr int32_t swim_jump = 316; ///< ANIM_SWIM_JUMP
inline constexpr int32_t carry_pickup = 317; ///< ANIM_CARRY_PICKUP
inline constexpr int32_t carry_hold = 318; ///< ANIM_CARRY_HOLD
inline constexpr int32_t carry_putdown = 319; ///< ANIM_CARRY_PUTDOWN
inline constexpr int32_t handsignal1 = 320; ///< ANIM_HANDSIGNAL1
inline constexpr int32_t handsignal2 = 321; ///< ANIM_HANDSIGNAL2
inline constexpr int32_t handsignal3 = 322; ///< ANIM_HANDSIGNAL3
inline constexpr int32_t handsignal4 = 323; ///< ANIM_HANDSIGNAL4
inline constexpr int32_t handsignal5 = 324; ///< ANIM_HANDSIGNAL5
inline constexpr int32_t int_shop_shelf = 325; ///< ANIM_INT_SHOP_SHELF
inline constexpr int32_t int_shop_pay = 326; ///< ANIM_INT_SHOP_PAY
inline constexpr int32_t int_shop_serve = 327; ///< ANIM_INT_SHOP_SERVE
inline constexpr int32_t int_office_desk_in = 328; ///< ANIM_INT_OFFICE_DESK_IN
inline constexpr int32_t int_office_desk_out = 329; ///< ANIM_INT_OFFICE_DESK_OUT
inline constexpr int32_t int_office_desk_idleloop = 330; ///< ANIM_INT_OFFICE_DESK_IDLELOOP
inline constexpr int32_t int_office_desk_typeloop = 331; ///< ANIM_INT_OFFICE_DESK_TYPELOOP
inline constexpr int32_t int_office_desk_boredloop = 332; ///< ANIM_INT_OFFICE_DESK_BOREDLOOP
inline constexpr int32_t int_office_desk_crash = 333; ///< ANIM_INT_OFFICE_DESK_CRASH
inline constexpr int32_t int_office_desk_drink = 334; ///< ANIM_INT_OFFICE_DESK_DRINK
inline constexpr int32_t int_office_desk_read = 335; ///< ANIM_INT_OFFICE_DESK_READ
inline constexpr int32_t int_office_desk_watch = 336; ///< ANIM_INT_OFFICE_DESK_WATCH
inline constexpr int32_t int_bedrm_bed_in_l = 337; ///< ANIM_INT_BEDRM_BED_IN_L
inline constexpr int32_t int_bedrm_bed_loop_l = 338; ///< ANIM_INT_BEDRM_BED_LOOP_L
inline constexpr int32_t int_bedrm_bed_out_l = 339; ///< ANIM_INT_BEDRM_BED_OUT_L
inline constexpr int32_t int_bedrm_bed_in_r = 340; ///< ANIM_INT_BEDRM_BED_IN_R
inline constexpr int32_t int_bedrm_bed_loop_r = 341; ///< ANIM_INT_BEDRM_BED_LOOP_R
inline constexpr int32_t int_bedrm_bed_out_r = 342; ///< ANIM_INT_BEDRM_BED_OUT_R
inline constexpr int32_t int_lounge_chair_in = 343; ///< ANIM_INT_LOUNGE_CHAIR_IN
inline constexpr int32_t int_lounge_chair_out = 344; ///< ANIM_INT_LOUNGE_CHAIR_OUT
inline constexpr int32_t int_lounge_chair_loop = 345; ///< ANIM_INT_LOUNGE_CHAIR_LOOP
inline constexpr int32_t int_kitchen_sink = 346; ///< ANIM_INT_KITCHEN_SINK
inline constexpr int32_t stealth_ready = 347; ///< ANIM_STEALTH_READY
inline constexpr int32_t stealth_attack = 348; ///< ANIM_STEALTH_ATTACK
inline constexpr int32_t stealth_hit_part1 = 349; ///< ANIM_STEALTH_HIT_PART1
inline constexpr int32_t stealth_hit_part2 = 350; ///< ANIM_STEALTH_HIT_PART2
inline constexpr int32_t veh_align_lhs = 351; ///< ANIM_VEH_ALIGN_LHS
inline constexpr int32_t veh_align_rhs = 352; ///< ANIM_VEH_ALIGN_RHS
inline constexpr int32_t veh_alignhi_lhs = 353; ///< ANIM_VEH_ALIGNHI_LHS
inline constexpr int32_t veh_alignhi_rhs = 354; ///< ANIM_VEH_ALIGNHI_RHS
inline constexpr int32_t veh_open_outside_front_lhs = 355; ///< ANIM_VEH_OPEN_OUTSIDE_FRONT_LHS
inline constexpr int32_t veh_open_outside_front_rhs = 356; ///< ANIM_VEH_OPEN_OUTSIDE_FRONT_RHS
inline constexpr int32_t veh_open_outside_rear_lhs = 357; ///< ANIM_VEH_OPEN_OUTSIDE_REAR_LHS
inline constexpr int32_t veh_open_outside_rear_rhs = 358; ///< ANIM_VEH_OPEN_OUTSIDE_REAR_RHS
inline constexpr int32_t veh_getin_front_lhs = 359; ///< ANIM_VEH_GETIN_FRONT_LHS
inline constexpr int32_t veh_getin_front_rhs = 360; ///< ANIM_VEH_GETIN_FRONT_RHS
inline constexpr int32_t veh_getin_rear_lhs = 361; ///< ANIM_VEH_GETIN_REAR_LHS
inline constexpr int32_t veh_getin_rear_rhs = 362; ///< ANIM_VEH_GETIN_REAR_RHS
inline constexpr int32_t veh_getin_window = 363; ///< ANIM_VEH_GETIN_WINDOW
inline constexpr int32_t veh_pullout_lhs = 364; ///< ANIM_VEH_PULLOUT_LHS
inline constexpr int32_t veh_pullout_rhs = 365; ///< ANIM_VEH_PULLOUT_RHS
inline constexpr int32_t veh_pullout_window = 366; ///< ANIM_VEH_PULLOUT_WINDOW
inline constexpr int32_t veh_close_inside_front_lhs = 367; ///< ANIM_VEH_CLOSE_INSIDE_FRONT_LHS
inline constexpr int32_t veh_close_inside_front_rhs = 368; ///< ANIM_VEH_CLOSE_INSIDE_FRONT_RHS
inline constexpr int32_t veh_close_inside_rear_lhs = 369; ///< ANIM_VEH_CLOSE_INSIDE_REAR_LHS
inline constexpr int32_t veh_close_inside_rear_rhs = 370; ///< ANIM_VEH_CLOSE_INSIDE_REAR_RHS
inline constexpr int32_t veh_shuffle_lhs = 371; ///< ANIM_VEH_SHUFFLE_LHS
inline constexpr int32_t veh_shuffle_rhs = 372; ///< ANIM_VEH_SHUFFLE_RHS
inline constexpr int32_t veh_getout_front_lhs = 373; ///< ANIM_VEH_GETOUT_FRONT_LHS
inline constexpr int32_t veh_getout_front_rhs = 374; ///< ANIM_VEH_GETOUT_FRONT_RHS
inline constexpr int32_t veh_getout_rear_lhs = 375; ///< ANIM_VEH_GETOUT_REAR_LHS
inline constexpr int32_t veh_getout_rear_rhs = 376; ///< ANIM_VEH_GETOUT_REAR_RHS
inline constexpr int32_t veh_getout_window = 377; ///< ANIM_VEH_GETOUT_WINDOW
inline constexpr int32_t veh_jacked_lhs = 378; ///< ANIM_VEH_JACKED_LHS
inline constexpr int32_t veh_jacked_rhs = 379; ///< ANIM_VEH_JACKED_RHS
inline constexpr int32_t veh_close_outside_front_lhs = 380; ///< ANIM_VEH_CLOSE_OUTSIDE_FRONT_LHS
inline constexpr int32_t veh_close_outside_front_rhs = 381; ///< ANIM_VEH_CLOSE_OUTSIDE_FRONT_RHS
inline constexpr int32_t veh_close_outside_rear_lhs = 382; ///< ANIM_VEH_CLOSE_OUTSIDE_REAR_LHS
inline constexpr int32_t veh_close_outside_rear_rhs = 383; ///< ANIM_VEH_CLOSE_OUTSIDE_REAR_RHS
inline constexpr int32_t veh_jumpout_lhs = 384; ///< ANIM_VEH_JUMPOUT_LHS
inline constexpr int32_t veh_jumpout_rhs = 385; ///< ANIM_VEH_JUMPOUT_RHS
inline constexpr int32_t veh_close_door_rolling = 386; ///< ANIM_VEH_CLOSE_DOOR_ROLLING
inline constexpr int32_t veh_fall_out_lhs = 387; ///< ANIM_VEH_FALL_OUT_LHS
inline constexpr int32_t veh_fall_out_rhs = 388; ///< ANIM_VEH_FALL_OUT_RHS
inline constexpr int32_t veh_open_outside_locked_lhs = 389; ///< ANIM_VEH_OPEN_OUTSIDE_LOCKED_LHS
inline constexpr int32_t veh_open_outside_locked_rhs = 390; ///< ANIM_VEH_OPEN_OUTSIDE_LOCKED_RHS
} // namespace gtasamf::game::animations
namespace gtasamf::game::sets {
inline constexpr const entry (&animations)[391] = ::gtasamf_game_set_animations;
}

/// animation groups
namespace gtasamf::game::anim_groups {
inline constexpr int32_t std_ped = 0; ///< ANIM_STD_PED
inline constexpr int32_t std_door = 1; ///< ANIM_STD_DOOR
inline constexpr int32_t bike_ped = 2; ///< ANIM_BIKE_PED
inline constexpr int32_t bikev_ped = 3; ///< ANIM_BIKEV_PED
inline constexpr int32_t bikeh_ped = 4; ///< ANIM_BIKEH_PED
inline constexpr int32_t biked_ped = 5; ///< ANIM_BIKED_PED
inline constexpr int32_t bikew_ped = 6; ///< ANIM_BIKEW_PED
inline constexpr int32_t bmx_ped = 7; ///< ANIM_BMX_PED
inline constexpr int32_t mtb_ped = 8; ///< ANIM_MTB_PED
inline constexpr int32_t choppa_ped = 9; ///< ANIM_CHOPPA_PED
inline constexpr int32_t quad_ped = 10; ///< ANIM_QUAD_PED
inline constexpr int32_t attack_python = 11; ///< ANIM_ATTACK_PYTHON
inline constexpr int32_t attack_python_poor = 12; ///< ANIM_ATTACK_PYTHON_POOR
inline constexpr int32_t attack_colt45 = 13; ///< ANIM_ATTACK_COLT45
inline constexpr int32_t attack_colt45_cop = 14; ///< ANIM_ATTACK_COLT45_COP
inline constexpr int32_t attack_colt45_pro = 15; ///< ANIM_ATTACK_COLT45_PRO
inline constexpr int32_t attack_sawnoff = 16; ///< ANIM_ATTACK_SAWNOFF
inline constexpr int32_t attack_sawnoff_pro = 17; ///< ANIM_ATTACK_SAWNOFF_PRO
inline constexpr int32_t attack_silenced = 18; ///< ANIM_ATTACK_SILENCED
inline constexpr int32_t attack_shotgun = 19; ///< ANIM_ATTACK_SHOTGUN
inline constexpr int32_t attack_shotgun_poor = 20; ///< ANIM_ATTACK_SHOTGUN_POOR
inline constexpr int32_t attack_buddysgun = 21; ///< ANIM_ATTACK_BUDDYSGUN
inline constexpr int32_t attack_buddy_poor = 22; ///< ANIM_ATTACK_BUDDY_POOR
inline constexpr int32_t attack_uzi = 23; ///< ANIM_ATTACK_UZI
inline constexpr int32_t attack_uzi_poor = 24; ///< ANIM_ATTACK_UZI_POOR
inline constexpr int32_t attack_rifle = 25; ///< ANIM_ATTACK_RIFLE
inline constexpr int32_t attack_rifle_poor = 26; ///< ANIM_ATTACK_RIFLE_POOR
inline constexpr int32_t attack_sniper = 27; ///< ANIM_ATTACK_SNIPER
inline constexpr int32_t attack_grenade = 28; ///< ANIM_ATTACK_GRENADE
inline constexpr int32_t attack_flame = 29; ///< ANIM_ATTACK_FLAME
inline constexpr int32_t attack_rocket = 30; ///< ANIM_ATTACK_ROCKET
inline constexpr int32_t attack_spraycan = 31; ///< ANIM_ATTACK_SPRAYCAN
inline constexpr int32_t attack_goggles = 32; ///< ANIM_ATTACK_GOGGLES
inline constexpr int32_t melee_unarmed_1 = 33; ///< ANIM_MELEE_UNARMED_1
inline constexpr int32_t melee_unarmed_2 = 34; ///< ANIM_MELEE_UNARMED_2
inline constexpr int32_t melee_unarmed_3 = 35; ///< ANIM_MELEE_UNARMED_3
inline constexpr int32_t melee_unarmed_4 = 36; ///< ANIM_MELEE_UNARMED_4
inline constexpr int32_t melee_bbbat_1 = 37; ///< ANIM_MELEE_BBBAT_1
inline constexpr int32_t melee_golfclub_1 = 38; ///< ANIM_MELEE_GOLFCLUB_1
inline constexpr int32_t melee_knife_1 = 39; ///< ANIM_MELEE_KNIFE_1
inline constexpr int32_t melee_sword_1 = 40; ///< ANIM_MELEE_SWORD_1
inline constexpr int32_t melee_dildo = 41; ///< ANIM_MELEE_DILDO
inline constexpr int32_t melee_flowers = 42; ///< ANIM_MELEE_FLOWERS
inline constexpr int32_t melee_chainsaw = 43; ///< ANIM_MELEE_CHAINSAW
inline constexpr int32_t melee_kick_std = 44; ///< ANIM_MELEE_KICK_STD
inline constexpr int32_t melee_pistolwhip = 45; ///< ANIM_MELEE_PISTOLWHIP
inline constexpr int32_t medic_ped = 46; ///< ANIM_MEDIC_PED
inline constexpr int32_t beach_ped = 47; ///< ANIM_BEACH_PED
inline constexpr int32_t sunbathe_ped = 48; ///< ANIM_SUNBATHE_PED
inline constexpr int32_t player_idles_ped = 49; ///< ANIM_PLAYER_IDLES_PED
inline constexpr int32_t riot_ped = 50; ///< ANIM_RIOT_PED
inline constexpr int32_t stripper_ped = 51; ///< ANIM_STRIPPER_PED
inline constexpr int32_t gang_ped = 52; ///< ANIM_GANG_PED
inline constexpr int32_t attr_ped = 53; ///< ANIM_ATTR_PED
inline constexpr int32_t player_ped = 54; ///< ANIM_PLAYER_PED
inline constexpr int32_t player_fat_ped = 55; ///< ANIM_PLAYER_FAT_PED
inline constexpr int32_t player_muscle_ped = 56; ///< ANIM_PLAYER_MUSCLE_PED
inline constexpr int32_t player_rocket_ped = 57; ///< ANIM_PLAYER_ROCKET_PED
inline constexpr int32_t player_fat_rocket_ped = 58; ///< ANIM_PLAYER_FAT_ROCKET_PED
inline constexpr int32_t player_muscle_rocket_ped = 59; ///< ANIM_PLAYER_MUSCLE_ROCKET_PED
inline constexpr int32_t player_2armed_ped = 60; ///< ANIM_PLAYER_2ARMED_PED
inline constexpr int32_t player_fat_2armed_ped = 61; ///< ANIM_PLAYER_FAT_2ARMED_PED
inline constexpr int32_t player_muscle_2armed_ped = 62; ///< ANIM_PLAYER_MUSCLE_2ARMED_PED
inline constexpr int32_t player_bbbat_ped = 63; ///< ANIM_PLAYER_BBBAT_PED
inline constexpr int32_t player_fat_bbbat_ped = 64; ///< ANIM_PLAYER_FAT_BBBAT_PED
inline constexpr int32_t player_muscle_bbbat_ped = 65; ///< ANIM_PLAYER_MUSCLE_BBBAT_PED
inline constexpr int32_t player_chainsaw_ped = 66; ///< ANIM_PLAYER_CHAINSAW_PED
inline constexpr int32_t player_fat_chainsaw_ped = 67; ///< ANIM_PLAYER_FAT_CHAINSAW_PED
inline constexpr int32_t player_muscle_chainsaw_ped = 68; ///< ANIM_PLAYER_MUSCLE_CHAINSAW_PED
inline constexpr int32_t player_sneak_ped = 69; ///< ANIM_PLAYER_SNEAK_PED
inline constexpr int32_t player_jetpack_ped = 70; ///< ANIM_PLAYER_JETPACK_PED
inline constexpr int32_t swim_ped = 71; ///< ANIM_SWIM_PED
inline constexpr int32_t gang_driveby = 72; ///< ANIM_GANG_DRIVEBY
inline constexpr int32_t bike_driveby = 73; ///< ANIM_BIKE_DRIVEBY
inline constexpr int32_t cop_driveby = 74; ///< ANIM_COP_DRIVEBY
inline constexpr int32_t quad_driveby = 75; ///< ANIM_QUAD_DRIVEBY
inline constexpr int32_t player_fat_tired_ped = 76; ///< ANIM_PLAYER_FAT_TIRED_PED
inline constexpr int32_t handsignal_ped = 77; ///< ANIM_HANDSIGNAL_PED
inline constexpr int32_t handsignal_pedl = 78; ///< ANIM_HANDSIGNAL_PEDL
inline constexpr int32_t handsignal_lhand = 79; ///< ANIM_HANDSIGNAL_LHAND
inline constexpr int32_t handsignal_rhand = 80; ///< ANIM_HANDSIGNAL_RHAND
inline constexpr int32_t carry_box = 81; ///< ANIM_CARRY_BOX
inline constexpr int32_t carry_box_05 = 82; ///< ANIM_CARRY_BOX_05
inline constexpr int32_t carry_box_105 = 83; ///< ANIM_CARRY_BOX_105
inline constexpr int32_t int_house_ped = 84; ///< ANIM_INT_HOUSE_PED
inline constexpr int32_t int_office_ped = 85; ///< ANIM_INT_OFFICE_PED
inline constexpr int32_t int_shop_ped = 86; ///< ANIM_INT_SHOP_PED
inline constexpr int32_t stealth_knife = 87; ///< ANIM_STEALTH_KNIFE
inline constexpr int32_t veh_std = 88; ///< ANIM_VEH_STD
inline constexpr int32_t veh_low = 89; ///< ANIM_VEH_LOW
inline constexpr int32_t veh_trk = 90; ///< ANIM_VEH_TRK
inline constexpr int32_t veh_bikestd = 91; ///< ANIM_VEH_BIKESTD
inline constexpr int32_t veh_bikesport = 92; ///< ANIM_VEH_BIKESPORT
inline constexpr int32_t veh_bikevespa = 93; ///< ANIM_VEH_BIKEVESPA
inline constexpr int32_t veh_bikeharley = 94; ///< ANIM_VEH_BIKEHARLEY
inline constexpr int32_t veh_bikedirt = 95; ///< ANIM_VEH_BIKEDIRT
inline constexpr int32_t veh_bikewayf = 96; ///< ANIM_VEH_BIKEWAYF
inline constexpr int32_t veh_bikebmx = 97; ///< ANIM_VEH_BIKEBMX
inline constexpr int32_t veh_bikemtb = 98; ///< ANIM_VEH_BIKEMTB
inline constexpr int32_t veh_bikechoppa = 99; ///< ANIM_VEH_BIKECHOPPA
inline constexpr int32_t veh_bikequad = 100; ///< ANIM_VEH_BIKEQUAD
inline constexpr int32_t veh_van = 101; ///< ANIM_VEH_VAN
inline constexpr int32_t veh_rustler = 102; ///< ANIM_VEH_RUSTLER
inline constexpr int32_t veh_coach = 103; ///< ANIM_VEH_COACH
inline constexpr int32_t veh_bus = 104; ///< ANIM_VEH_BUS
inline constexpr int32_t veh_dozer = 105; ///< ANIM_VEH_DOZER
inline constexpr int32_t veh_kart = 106; ///< ANIM_VEH_KART
inline constexpr int32_t veh_convertible = 107; ///< ANIM_VEH_CONVERTIBLE
inline constexpr int32_t veh_mtruck = 108; ///< ANIM_VEH_MTRUCK
inline constexpr int32_t veh_traincarriage = 109; ///< ANIM_VEH_TRAINCARRIAGE
inline constexpr int32_t veh_std_high = 110; ///< ANIM_VEH_STD_HIGH
inline constexpr int32_t veh_std_vortex = 111; ///< ANIM_VEH_STD_VORTEX
inline constexpr int32_t veh_tank = 112; ///< ANIM_VEH_TANK
inline constexpr int32_t veh_bfinj = 113; ///< ANIM_VEH_BFINJ
inline constexpr int32_t veh_lear = 114; ///< ANIM_VEH_LEAR
inline constexpr int32_t veh_harrier = 115; ///< ANIM_VEH_HARRIER
inline constexpr int32_t veh_std_upright = 116; ///< ANIM_VEH_STD_UPRIGHT
inline constexpr int32_t veh_nevada = 117; ///< ANIM_VEH_NEVADA
inline constexpr int32_t num_assocgroups = 118; ///< ANIM_NUM_ASSOCGROUPS
} // namespace gtasamf::game::anim_groups
namespace gtasamf::game::sets {
inline constexpr const entry (&anim_groups)[119] = ::gtasamf_game_set_anim_groups;
}

#endif /* __cplusplus */

#endif /* GTASAMF_MOD_GAME_H */
