// GENERATED from api/game-values.tsv by cmake/GenerateGameValues.cmake. Do not edit.
//! The game's values by set (spec 007): `gtasamf::game::<set>::<entry>`, compile-time
//! constants (no host call); `gtasamf::game::sets::<set>` lists a set in the game's order and
//! `gtasamf::game::name(set, value)` names a value. From pc-1.0 gtasa-windows-matching revision 93025f02c771154f1a47718ed9fe0b32ca3638f2, android-2.10 gtasa-android-matching revision 6a340339cd3a09f1afb553af98725f4a70607837, ps2 gtasa-ps2-matching revision e00979b80e224e18055b5eef88970ba0a8d8e6d7.
//! Reference: docs/api/game-values.md.
#![allow(non_upper_case_globals)]

/// The model IDs, in a module of their own (game_models.rs).
#[path = "game_models.rs"]
pub mod models;

/// The first name a set gives a value (aliases come after it), or `None`.
pub fn name(set: &[(&'static str, i32)], value: i32) -> Option<&'static str> {
    set.iter().find(|e| e.1 == value).map(|e| e.0)
}

/// weapon types, as the game's weapon.dat and its scripts number them
pub mod weapon_types {
    /// WEAPONTYPE_UNARMED
    pub const unarmed: i32 = 0;
    /// WEAPONTYPE_BRASSKNUCKLE
    pub const brassknuckle: i32 = 1;
    /// WEAPONTYPE_GOLFCLUB
    pub const golfclub: i32 = 2;
    /// WEAPONTYPE_NIGHTSTICK
    pub const nightstick: i32 = 3;
    /// WEAPONTYPE_KNIFE
    pub const knife: i32 = 4;
    /// WEAPONTYPE_BASEBALLBAT
    pub const baseballbat: i32 = 5;
    /// WEAPONTYPE_SHOVEL
    pub const shovel: i32 = 6;
    /// WEAPONTYPE_POOL_CUE
    pub const pool_cue: i32 = 7;
    /// WEAPONTYPE_KATANA
    pub const katana: i32 = 8;
    /// WEAPONTYPE_CHAINSAW
    pub const chainsaw: i32 = 9;
    /// WEAPONTYPE_DILDO1
    pub const dildo1: i32 = 10;
    /// WEAPONTYPE_DILDO2
    pub const dildo2: i32 = 11;
    /// WEAPONTYPE_VIBE1
    pub const vibe1: i32 = 12;
    /// WEAPONTYPE_VIBE2
    pub const vibe2: i32 = 13;
    /// WEAPONTYPE_FLOWERS
    pub const flowers: i32 = 14;
    /// WEAPONTYPE_CANE
    pub const cane: i32 = 15;
    /// WEAPONTYPE_GRENADE
    pub const grenade: i32 = 16;
    /// WEAPONTYPE_TEARGAS
    pub const teargas: i32 = 17;
    /// WEAPONTYPE_MOLOTOV
    pub const molotov: i32 = 18;
    /// WEAPONTYPE_ROCKET
    pub const rocket: i32 = 19;
    /// WEAPONTYPE_ROCKET_HS
    pub const rocket_hs: i32 = 20;
    /// WEAPONTYPE_FREEFALL_BOMB
    pub const freefall_bomb: i32 = 21;
    /// WEAPONTYPE_PISTOL
    pub const pistol: i32 = 22;
    /// WEAPONTYPE_PISTOL_SILENCED
    pub const pistol_silenced: i32 = 23;
    /// WEAPONTYPE_DESERT_EAGLE
    pub const desert_eagle: i32 = 24;
    /// WEAPONTYPE_SHOTGUN
    pub const shotgun: i32 = 25;
    /// WEAPONTYPE_SAWNOFF_SHOTGUN
    pub const sawnoff_shotgun: i32 = 26;
    /// WEAPONTYPE_SPAS12_SHOTGUN
    pub const spas12_shotgun: i32 = 27;
    /// WEAPONTYPE_MICRO_UZI
    pub const micro_uzi: i32 = 28;
    /// WEAPONTYPE_MP5
    pub const mp5: i32 = 29;
    /// WEAPONTYPE_AK47
    pub const ak47: i32 = 30;
    /// WEAPONTYPE_M4
    pub const m4: i32 = 31;
    /// WEAPONTYPE_TEC9
    pub const tec9: i32 = 32;
    /// WEAPONTYPE_COUNTRYRIFLE
    pub const countryrifle: i32 = 33;
    /// WEAPONTYPE_SNIPERRIFLE
    pub const sniperrifle: i32 = 34;
    /// WEAPONTYPE_ROCKETLAUNCHER
    pub const rocketlauncher: i32 = 35;
    /// WEAPONTYPE_ROCKETLAUNCHER_HS
    pub const rocketlauncher_hs: i32 = 36;
    /// WEAPONTYPE_FLAMETHROWER
    pub const flamethrower: i32 = 37;
    /// WEAPONTYPE_MINIGUN
    pub const minigun: i32 = 38;
    /// WEAPONTYPE_REMOTE_SATCHEL_CHARGE
    pub const remote_satchel_charge: i32 = 39;
    /// WEAPONTYPE_DETONATOR
    pub const detonator: i32 = 40;
    /// WEAPONTYPE_SPRAYCAN
    pub const spraycan: i32 = 41;
    /// WEAPONTYPE_EXTINGUISHER
    pub const extinguisher: i32 = 42;
    /// WEAPONTYPE_CAMERA
    pub const camera: i32 = 43;
    /// WEAPONTYPE_NIGHTVISION
    pub const nightvision: i32 = 44;
    /// WEAPONTYPE_INFRARED
    pub const infrared: i32 = 45;
    /// WEAPONTYPE_PARACHUTE
    pub const parachute: i32 = 46;
    /// WEAPONTYPE_LAST_WEAPONTYPE
    pub const last_weapontype: i32 = 47;
    /// WEAPONTYPE_ARMOUR
    pub const armour: i32 = 48;
    /// WEAPONTYPE_RAMMEDBYCAR
    pub const rammedbycar: i32 = 49;
    /// WEAPONTYPE_RUNOVERBYCAR
    pub const runoverbycar: i32 = 50;
    /// WEAPONTYPE_EXPLOSION
    pub const explosion: i32 = 51;
    /// WEAPONTYPE_UZI_DRIVEBY
    pub const uzi_driveby: i32 = 52;
    /// WEAPONTYPE_DROWNING
    pub const drowning: i32 = 53;
    /// WEAPONTYPE_FALL
    pub const fall: i32 = 54;
    /// WEAPONTYPE_UNIDENTIFIED
    pub const unidentified: i32 = 55;
    /// WEAPONTYPE_ANYMELEE
    pub const anymelee: i32 = 56;
    /// WEAPONTYPE_ANYWEAPON
    pub const anyweapon: i32 = 57;
    /// WEAPONTYPE_FLARE
    pub const flare: i32 = 58;
}

/// the slots a ped carries weapons in
pub mod weapon_slots {
    /// WEAPONSLOT_TYPE_UNARMED
    pub const unarmed: i32 = 0;
    /// WEAPONSLOT_TYPE_MELEE
    pub const melee: i32 = 1;
    /// WEAPONSLOT_TYPE_HANDGUN
    pub const handgun: i32 = 2;
    /// WEAPONSLOT_TYPE_SHOTGUN
    pub const shotgun: i32 = 3;
    /// WEAPONSLOT_TYPE_SMG
    pub const smg: i32 = 4;
    /// WEAPONSLOT_TYPE_RIFLE
    pub const rifle: i32 = 5;
    /// WEAPONSLOT_TYPE_SNIPER
    pub const sniper: i32 = 6;
    /// WEAPONSLOT_TYPE_HEAVY
    pub const heavy: i32 = 7;
    /// WEAPONSLOT_TYPE_THROWN
    pub const thrown: i32 = 8;
    /// WEAPONSLOT_TYPE_SPECIAL
    pub const special: i32 = 9;
    /// WEAPONSLOT_TYPE_GIFT
    pub const gift: i32 = 10;
    /// WEAPONSLOT_TYPE_PARACHUTE
    pub const parachute: i32 = 11;
    /// WEAPONSLOP_TYPE_DETONATOR
    pub const weaponslop_type_detonator: i32 = 12;
}

/// weapon skill levels
pub mod weapon_skills {
    /// WEAPONSKILL_POOR
    pub const poor: i32 = 0;
    /// WEAPONSKILL_STD
    pub const std: i32 = 1;
    /// WEAPONSKILL_PRO
    pub const pro: i32 = 2;
    /// WEAPONSKILL_SPECIAL
    pub const special: i32 = 3;
    /// WEAPONSKILL_MAX_NUMBER
    pub const max_number: i32 = 4;
}

/// how a weapon fires
pub mod fire_types {
    /// FIRETYPE_MELEE
    pub const melee: i32 = 0;
    /// FIRETYPE_INSTANT_HIT
    pub const instant_hit: i32 = 1;
    /// FIRETYPE_PROJECTILE
    pub const projectile: i32 = 2;
    /// FIRETYPE_AREA_EFFECT
    pub const area_effect: i32 = 3;
    /// FIRETYPE_CAMERA
    pub const camera: i32 = 4;
    /// FIRETYPE_USE
    pub const use_: i32 = 5;
    /// FIRETYPE_LAST_FIRETYPE
    pub const last_firetype: i32 = 6;
}

/// a weapon's state (ready, firing, reloading...)
pub mod weapon_states {
    /// WEAPONSTATE_READY
    pub const ready: i32 = 0;
    /// WEAPONSTATE_FIRING
    pub const firing: i32 = 1;
    /// WEAPONSTATE_RELOADING
    pub const reloading: i32 = 2;
    /// WEAPONSTATE_OUT_OF_AMMO
    pub const out_of_ammo: i32 = 3;
    /// WEAPONSTATE_MELEE_MADECONTACT
    pub const melee_madecontact: i32 = 4;
}

/// explosion types
pub mod explosion_types {
    /// EXP_TYPE_GRENADE
    pub const grenade: i32 = 0;
    /// EXP_TYPE_MOLOTOV
    pub const molotov: i32 = 1;
    /// EXP_TYPE_ROCKET
    pub const rocket: i32 = 2;
    /// EXP_TYPE_ROCKET_WEAK
    pub const rocket_weak: i32 = 3;
    /// EXP_TYPE_CAR
    pub const car: i32 = 4;
    /// EXP_TYPE_CAR_QUICK
    pub const car_quick: i32 = 5;
    /// EXP_TYPE_BOAT
    pub const boat: i32 = 6;
    /// EXP_TYPE_HELI
    pub const heli: i32 = 7;
    /// EXP_TYPE_MINE
    pub const mine: i32 = 8;
    /// EXP_TYPE_OBJECT
    pub const object: i32 = 9;
    /// EXP_TYPE_TANK_GRENADE
    pub const tank_grenade: i32 = 10;
    /// EXP_TYPE_SMALL
    pub const small: i32 = 11;
    /// EXP_TYPE_TINY
    pub const tiny: i32 = 12;
    /// EXP_LAST_EXPLOSIONTYPE
    pub const exp_last_explosiontype: i32 = 13;
}

/// ped types (the player, civilians, cops, the gangs: gang1 to gang10)
pub mod ped_types {
    /// PEDTYPE_PLAYER1
    pub const player1: i32 = 0;
    /// PEDTYPE_PLAYER2
    pub const player2: i32 = 1;
    /// PEDTYPE_PLAYER_NETWORK
    pub const player_network: i32 = 2;
    /// PEDTYPE_PLAYER_UNUSED
    pub const player_unused: i32 = 3;
    /// PEDTYPE_CIVMALE
    pub const civmale: i32 = 4;
    /// PEDTYPE_CIVFEMALE
    pub const civfemale: i32 = 5;
    /// PEDTYPE_COP
    pub const cop: i32 = 6;
    /// PEDTYPE_GANG1
    pub const gang1: i32 = 7;
    /// PEDTYPE_GANG2
    pub const gang2: i32 = 8;
    /// PEDTYPE_GANG3
    pub const gang3: i32 = 9;
    /// PEDTYPE_GANG4
    pub const gang4: i32 = 10;
    /// PEDTYPE_GANG5
    pub const gang5: i32 = 11;
    /// PEDTYPE_GANG6
    pub const gang6: i32 = 12;
    /// PEDTYPE_GANG7
    pub const gang7: i32 = 13;
    /// PEDTYPE_GANG8
    pub const gang8: i32 = 14;
    /// PEDTYPE_GANG9
    pub const gang9: i32 = 15;
    /// PEDTYPE_GANG10
    pub const gang10: i32 = 16;
    /// PEDTYPE_DEALER
    pub const dealer: i32 = 17;
    /// PEDTYPE_MEDIC
    pub const medic: i32 = 18;
    /// PEDTYPE_FIRE
    pub const fire: i32 = 19;
    /// PEDTYPE_CRIMINAL
    pub const criminal: i32 = 20;
    /// PEDTYPE_BUM
    pub const bum: i32 = 21;
    /// PEDTYPE_PROSTITUTE
    pub const prostitute: i32 = 22;
    /// PEDTYPE_SPECIAL
    pub const special: i32 = 23;
    /// PEDTYPE_MISSION1
    pub const mission1: i32 = 24;
    /// PEDTYPE_MISSION2
    pub const mission2: i32 = 25;
    /// PEDTYPE_MISSION3
    pub const mission3: i32 = 26;
    /// PEDTYPE_MISSION4
    pub const mission4: i32 = 27;
    /// PEDTYPE_MISSION5
    pub const mission5: i32 = 28;
    /// PEDTYPE_MISSION6
    pub const mission6: i32 = 29;
    /// PEDTYPE_MISSION7
    pub const mission7: i32 = 30;
    /// PEDTYPE_MISSION8
    pub const mission8: i32 = 31;
    /// PEDTYPE_LAST_PEDTYPE
    pub const last_pedtype: i32 = 32;
}

/// the ped stat sets of pedstats.dat
pub mod ped_stats {
    /// PEDSTAT_PLAYER
    pub const player: i32 = 0;
    /// PEDSTAT_COP
    pub const cop: i32 = 1;
    /// PEDSTAT_MEDIC
    pub const medic: i32 = 2;
    /// PEDSTAT_FIRE
    pub const fire: i32 = 3;
    /// PEDSTAT_GANG1
    pub const gang1: i32 = 4;
    /// PEDSTAT_GANG2
    pub const gang2: i32 = 5;
    /// PEDSTAT_GANG3
    pub const gang3: i32 = 6;
    /// PEDSTAT_GANG4
    pub const gang4: i32 = 7;
    /// PEDSTAT_GANG5
    pub const gang5: i32 = 8;
    /// PEDSTAT_GANG6
    pub const gang6: i32 = 9;
    /// PEDSTAT_GANG7
    pub const gang7: i32 = 10;
    /// PEDSTAT_GANG8
    pub const gang8: i32 = 11;
    /// PEDSTAT_GANG9
    pub const gang9: i32 = 12;
    /// PEDSTAT_GANG10
    pub const gang10: i32 = 13;
    /// PEDSTAT_STREET_GUY
    pub const street_guy: i32 = 14;
    /// PEDSTAT_SUIT_GUY
    pub const suit_guy: i32 = 15;
    /// PEDSTAT_SENSIBLE_GUY
    pub const sensible_guy: i32 = 16;
    /// PEDSTAT_GEEK_GUY
    pub const geek_guy: i32 = 17;
    /// PEDSTAT_OLD_GUY
    pub const old_guy: i32 = 18;
    /// PEDSTAT_TOUGH_GUY
    pub const tough_guy: i32 = 19;
    /// PEDSTAT_STREET_GIRL
    pub const street_girl: i32 = 20;
    /// PEDSTAT_SUIT_GIRL
    pub const suit_girl: i32 = 21;
    /// PEDSTAT_SENSIBLE_GIRL
    pub const sensible_girl: i32 = 22;
    /// PEDSTAT_GEEK_GIRL
    pub const geek_girl: i32 = 23;
    /// PEDSTAT_OLD_GIRL
    pub const old_girl: i32 = 24;
    /// PEDSTAT_TOUGH_GIRL
    pub const tough_girl: i32 = 25;
    /// PEDSTAT_TRAMP_MALE
    pub const tramp_male: i32 = 26;
    /// PEDSTAT_TRAMP_FEMALE
    pub const tramp_female: i32 = 27;
    /// PEDSTAT_TOURIST
    pub const tourist: i32 = 28;
    /// PEDSTAT_PROSTITUTE
    pub const prostitute: i32 = 29;
    /// PEDSTAT_CRIMINAL
    pub const criminal: i32 = 30;
    /// PEDSTAT_BUSKER
    pub const busker: i32 = 31;
    /// PEDSTAT_TAXIDRIVER
    pub const taxidriver: i32 = 32;
    /// PEDSTAT_PSYCHO
    pub const psycho: i32 = 33;
    /// PEDSTAT_STEWARD
    pub const steward: i32 = 34;
    /// PEDSTAT_SPORTSFAN
    pub const sportsfan: i32 = 35;
    /// PEDSTAT_SHOPPER
    pub const shopper: i32 = 36;
    /// PEDSTAT_OLDSHOPPER
    pub const oldshopper: i32 = 37;
    /// PEDSTAT_BEACH_GUY
    pub const beach_guy: i32 = 38;
    /// PEDSTAT_BEACH_GIRL
    pub const beach_girl: i32 = 39;
    /// PEDSTAT_SKATER
    pub const skater: i32 = 40;
    /// PEDSTAT_STD_MISSION
    pub const std_mission: i32 = 41;
    /// PEDSTAT_COWARD
    pub const coward: i32 = 42;
    /// PEDSTAT_NUM
    pub const num: i32 = 43;
}

/// how one ped type regards another
pub mod acquaintances {
    /// ACQUAINTANCE_TYPE_PED_RESPECT
    pub const respect: i32 = 0;
    /// ACQUAINTANCE_TYPE_PED_LIKE
    pub const like: i32 = 1;
    /// ACQUAINTANCE_TYPE_PED_IGNORE
    pub const ignore: i32 = 2;
    /// ACQUAINTANCE_TYPE_PED_DISLIKE
    pub const dislike: i32 = 3;
    /// ACQUAINTANCE_TYPE_PED_HATE
    pub const hate: i32 = 4;
    /// MAX_NUM_ACQUAINTANCE_TYPES
    pub const max_num_acquaintance_types: i32 = 5;
}

/// kinds of cop
pub mod cop_types {
    /// COPTYPE_NORMAL
    pub const normal: i32 = 0;
    /// COPTYPE_MOTORCYCLE
    pub const motorcycle: i32 = 1;
    /// COPTYPE_SWAT
    pub const swat: i32 = 2;
    /// COPTYPE_HELI_SWAT
    pub const heli_swat: i32 = 3;
    /// COPTYPE_FBI
    pub const fbi: i32 = 4;
    /// COPTYPE_ARMY
    pub const army: i32 = 5;
    /// COPTYPE_MIAMIVICE
    pub const miamivice: i32 = 6;
    /// COPTYPE_RURAL
    pub const rural: i32 = 7;
}

/// what a ped is doing
pub mod ped_states {
    /// PED_NONE
    pub const none: i32 = 0;
    /// PED_IDLE
    pub const idle: i32 = 1;
    /// PED_LOOK_ENTITY
    pub const look_entity: i32 = 2;
    /// PED_LOOK_HEADING
    pub const look_heading: i32 = 3;
    /// PED_WANDER_RANGE
    pub const wander_range: i32 = 4;
    /// PED_WANDER_PATH
    pub const wander_path: i32 = 5;
    /// PED_SEEK_POSITION
    pub const seek_position: i32 = 6;
    /// PED_SEEK_ENTITY
    pub const seek_entity: i32 = 7;
    /// PED_FLEE_POSITION
    pub const flee_position: i32 = 8;
    /// PED_FLEE_ENTITY
    pub const flee_entity: i32 = 9;
    /// PED_PURSUE
    pub const pursue: i32 = 10;
    /// PED_FOLLOW_PATH
    pub const follow_path: i32 = 11;
    /// PED_SNIPER_MODE
    pub const sniper_mode: i32 = 12;
    /// PED_ROCKETLAUNCHER_MODE
    pub const rocketlauncher_mode: i32 = 13;
    /// PED_DUMMY
    pub const dummy: i32 = 14;
    /// PED_PAUSE
    pub const pause: i32 = 15;
    /// PED_ATTACK
    pub const attack: i32 = 16;
    /// PED_FIGHT
    pub const fight: i32 = 17;
    /// PED_FACE_PHONE
    pub const face_phone: i32 = 18;
    /// PED_MAKE_PHONECALL
    pub const make_phonecall: i32 = 19;
    /// PED_CHAT
    pub const chat: i32 = 20;
    /// PED_MUG
    pub const mug: i32 = 21;
    /// PED_AIMGUN
    pub const aimgun: i32 = 22;
    /// PED_AI_CONTROL
    pub const ai_control: i32 = 23;
    /// PED_SEEK_CAR
    pub const seek_car: i32 = 24;
    /// PED_SEEK_BOAT_POSITION
    pub const seek_boat_position: i32 = 25;
    /// PED_FOLLOW_ROUTE
    pub const follow_route: i32 = 26;
    /// PED_CPR
    pub const cpr: i32 = 27;
    /// PED_SOLICIT
    pub const solicit: i32 = 28;
    /// PED_BUY_ICE_CREAM
    pub const buy_ice_cream: i32 = 29;
    /// PED_INVESTIGATE_EVENT
    pub const investigate_event: i32 = 30;
    /// PED_EVADE_STEP
    pub const evade_step: i32 = 31;
    /// PED_ON_FIRE
    pub const on_fire: i32 = 32;
    /// PED_SUNBATHE
    pub const sunbathe: i32 = 33;
    /// PED_FLASH
    pub const flash: i32 = 34;
    /// PED_JOG
    pub const jog: i32 = 35;
    /// PED_ANSWER_MOBILE
    pub const answer_mobile: i32 = 36;
    /// PED_HANG_OUT
    pub const hang_out: i32 = 37;
    /// PED_STATES_NO_AI
    pub const states_no_ai: i32 = 38;
    /// PED_ABSEIL_FROM_HELI
    pub const abseil_from_heli: i32 = 39;
    /// PED_SIT
    pub const sit: i32 = 40;
    /// PED_JUMP
    pub const jump: i32 = 41;
    /// PED_FALL
    pub const fall: i32 = 42;
    /// PED_GETUP
    pub const getup: i32 = 43;
    /// PED_STAGGER
    pub const stagger: i32 = 44;
    /// PED_EVADE_DIVE
    pub const evade_dive: i32 = 45;
    /// PED_STATES_CAN_SHOOT
    pub const states_can_shoot: i32 = 46;
    /// PED_ENTER_TRAIN
    pub const enter_train: i32 = 47;
    /// PED_EXIT_TRAIN
    pub const exit_train: i32 = 48;
    /// PED_ARREST_PLAYER
    pub const arrest_player: i32 = 49;
    /// PED_DRIVING
    pub const driving: i32 = 50;
    /// PED_PASSENGER
    pub const passenger: i32 = 51;
    /// PED_TAXI_PASSENGER
    pub const taxi_passenger: i32 = 52;
    /// PED_OPEN_DOOR
    pub const open_door: i32 = 53;
    /// PED_DIE
    pub const die: i32 = 54;
    /// PED_DEAD
    pub const dead: i32 = 55;
    /// PED_DIE_BY_STEALTH
    pub const die_by_stealth: i32 = 56;
    /// PED_CARJACK
    pub const carjack: i32 = 57;
    /// PED_DRAGGED_FROM_CAR
    pub const dragged_from_car: i32 = 58;
    /// PED_ENTER_CAR
    pub const enter_car: i32 = 59;
    /// PED_STEAL_CAR
    pub const steal_car: i32 = 60;
    /// PED_EXIT_CAR
    pub const exit_car: i32 = 61;
    /// PED_HANDS_UP
    pub const hands_up: i32 = 62;
    /// PED_ARRESTED
    pub const arrested: i32 = 63;
    /// PED_DEPLOY_STINGER
    pub const deploy_stinger: i32 = 64;
    /// PED_NUM_STATES
    pub const num_states: i32 = 65;
}

/// how a ped is moving
pub mod move_states {
    /// PEDMOVE_NONE
    pub const none: i32 = 0;
    /// PEDMOVE_STILL
    pub const still: i32 = 1;
    /// PEDMOVE_TURN_L
    pub const turn_l: i32 = 2;
    /// PEDMOVE_TURN_R
    pub const turn_r: i32 = 3;
    /// PEDMOVE_WALK
    pub const walk: i32 = 4;
    /// PEDMOVE_JOG
    pub const jog: i32 = 5;
    /// PEDMOVE_RUN
    pub const run: i32 = 6;
    /// PEDMOVE_SPRINT
    pub const sprint: i32 = 7;
}

/// fighting styles and their combos
pub mod melee_combos {
    /// MCOMBO_IDLE
    pub const idle: i32 = 0;
    /// MCOMBO_MOVE
    pub const move_: i32 = 1;
    /// MCOMBO_BLOCK
    pub const block: i32 = 2;
    /// MCOMBO_END
    pub const end_: i32 = 3;
    /// MCOMBO_UNARMED_1
    pub const unarmed_1: i32 = 4;
    /// MCOMBO_UNARMED_2
    pub const unarmed_2: i32 = 5;
    /// MCOMBO_UNARMED_3
    pub const unarmed_3: i32 = 6;
    /// MCOMBO_UNARMED_4
    pub const unarmed_4: i32 = 7;
    /// MCOMBO_BBALLBAT
    pub const bballbat: i32 = 8;
    /// MCOMBO_KNIFE
    pub const knife: i32 = 9;
    /// MCOMBO_GOLFCLUB
    pub const golfclub: i32 = 10;
    /// MCOMBO_SWORD
    pub const sword: i32 = 11;
    /// MCOMBO_CHAINSAW
    pub const chainsaw: i32 = 12;
    /// MCOMBO_DILDO
    pub const dildo: i32 = 13;
    /// MCOMBO_FLOWERS
    pub const flowers: i32 = 14;
    /// MCOMBO_KICK_STD
    pub const kick_std: i32 = 15;
    /// MCOMBO_PISTOL_WHIP
    pub const pistol_whip: i32 = 16;
    /// MCOMBO_NUM
    pub const num: i32 = 17;
}

/// drive-by styles
pub mod driveby_styles {
    /// DRIVEBY_FIXED_LHS
    pub const fixed_lhs: i32 = 0;
    /// DRIVEBY_FIXED_RHS
    pub const fixed_rhs: i32 = 1;
    /// DRIVEBY_START_FROM_LHS
    pub const start_from_lhs: i32 = 2;
    /// DRIVEBY_START_FROM_RHS
    pub const start_from_rhs: i32 = 3;
    /// DRIVEBY_AI_SIDE
    pub const ai_side: i32 = 4;
    /// DRIVEBY_FIXED_FWD
    pub const fixed_fwd: i32 = 5;
    /// DRIVEBY_FIXED_BAK
    pub const fixed_bak: i32 = 6;
    /// DRIVEBY_AI_FWD_BAK
    pub const ai_fwd_bak: i32 = 7;
    /// DRIVEBY_AI_ALL_DIRN
    pub const ai_all_dirn: i32 = 8;
}

/// the player's clothes slots (models)
pub mod clothes_models {
    /// CLOTHES_SHIRT
    pub const shirt: i32 = 0;
    /// CLOTHES_HEAD
    pub const head: i32 = 1;
    /// CLOTHES_HANDS
    pub const hands: i32 = 2;
    /// CLOTHES_TROUSERS
    pub const trousers: i32 = 3;
    /// CLOTHES_SHOES
    pub const shoes: i32 = 4;
    /// CLOTHES_NECKLACE
    pub const necklace: i32 = 5;
    /// CLOTHES_WATCH
    pub const watch: i32 = 6;
    /// CLOTHES_GLASSES
    pub const glasses: i32 = 7;
    /// CLOTHES_HAT
    pub const hat: i32 = 8;
    /// CLOTHES_EXTRA1
    pub const extra1: i32 = 9;
    /// CLOTHES_MAX_MODELS
    pub const max_models: i32 = 10;
}

/// the player's clothes slots (textures)
pub mod clothes_textures {
    /// CLOTHES_TEX_SHIRT
    pub const shirt: i32 = 0;
    /// CLOTHES_TEX_HEAD
    pub const head: i32 = 1;
    /// CLOTHES_TEX_TROUSERS
    pub const trousers: i32 = 2;
    /// CLOTHES_TEX_SHOES
    pub const shoes: i32 = 3;
    /// CLOTHES_TEX_TATTOOS1
    pub const tattoos1: i32 = 4;
    /// CLOTHES_TEX_TATTOOS2
    pub const tattoos2: i32 = 5;
    /// CLOTHES_TEX_TATTOOS3
    pub const tattoos3: i32 = 6;
    /// CLOTHES_TEX_TATTOOS4
    pub const tattoos4: i32 = 7;
    /// CLOTHES_TEX_TATTOOS5
    pub const tattoos5: i32 = 8;
    /// CLOTHES_TEX_TATTOOS6
    pub const tattoos6: i32 = 9;
    /// CLOTHES_TEX_TATTOOS7
    pub const tattoos7: i32 = 10;
    /// CLOTHES_TEX_TATTOOS8
    pub const tattoos8: i32 = 11;
    /// CLOTHES_TEX_TATTOOS9
    pub const tattoos9: i32 = 12;
    /// CLOTHES_TEX_NECKLACE
    pub const necklace: i32 = 13;
    /// CLOTHES_TEX_WATCH
    pub const watch: i32 = 14;
    /// CLOTHES_TEX_GLASSES
    pub const glasses: i32 = 15;
    /// CLOTHES_TEX_HAT
    pub const hat: i32 = 16;
    /// CLOTHES_TEX_EXTRA1
    pub const extra1: i32 = 17;
    /// CLOTHES_MAX_TEXTURES
    pub const clothes_max_textures: i32 = 18;
}

/// how clothes replace each other
pub mod clothes_rules {
    /// CUTSCENE_REPLACE
    pub const cutscene_replace: i32 = 0;
    /// CLOTHES_REPLACE
    pub const clothes_replace: i32 = 1;
    /// CLOTHES_TEXTURE
    pub const clothes_texture: i32 = 2;
    /// HIDE_CLOTHES
    pub const hide_clothes: i32 = 3;
    /// IGNORE_REMOVE
    pub const ignore_remove: i32 = 4;
    /// IGNORE_ADD
    pub const ignore_add: i32 = 5;
    /// EXCLUSIVE_REMOVE
    pub const exclusive_remove: i32 = 6;
    /// EXCLUSIVE_ADD
    pub const exclusive_add: i32 = 7;
}

/// the parts of a ped a hit can land on
pub mod ped_pieces {
    /// PED_COL_SPHERE_LEG
    pub const leg: i32 = 0;
    /// PED_COL_SPHERE_MID
    pub const mid: i32 = 1;
    /// PED_COL_SPHERE_HEAD
    pub const head: i32 = 2;
    /// PED_SPHERE_CHEST
    pub const ped_sphere_chest: i32 = 3;
    /// PED_SPHERE_MIDSECTION
    pub const ped_sphere_midsection: i32 = 4;
    /// PED_SPHERE_UPPERARM_L
    pub const ped_sphere_upperarm_l: i32 = 5;
    /// PED_SPHERE_UPPERARM_R
    pub const ped_sphere_upperarm_r: i32 = 6;
    /// PED_SPHERE_LEG_L
    pub const ped_sphere_leg_l: i32 = 7;
    /// PED_SPHERE_LEG_R
    pub const ped_sphere_leg_r: i32 = 8;
    /// PED_SPHERE_HEAD
    pub const ped_sphere_head: i32 = 9;
}

/// stat IDs (floats from 0, integers from first_int_stat), as the stats menu and scripts number them
pub mod stats {
    /// PROGRESS_MADE
    pub const progress_made: i32 = 0;
    /// TOTAL_PROGRESS
    pub const total_progress: i32 = 1;
    /// LONGEST_BASKETBALL
    pub const longest_basketball: i32 = 2;
    /// DIST_FOOT
    pub const dist_foot: i32 = 3;
    /// DIST_CAR
    pub const dist_car: i32 = 4;
    /// DIST_BIKE
    pub const dist_bike: i32 = 5;
    /// DIST_BOAT
    pub const dist_boat: i32 = 6;
    /// DIST_GOLF_CART
    pub const dist_golf_cart: i32 = 7;
    /// DIST_HELICOPTOR
    pub const dist_helicoptor: i32 = 8;
    /// DIST_PLANE
    pub const dist_plane: i32 = 9;
    /// LONGEST_WHEELIE_DIST
    pub const longest_wheelie_dist: i32 = 10;
    /// LONGEST_STOPPIE_DIST
    pub const longest_stoppie_dist: i32 = 11;
    /// LONGEST_2WHEEL_DIST
    pub const longest_2wheel_dist: i32 = 12;
    /// WEAPON_BUDGET
    pub const weapon_budget: i32 = 13;
    /// FASHION_BUDGET
    pub const fashion_budget: i32 = 14;
    /// PROPERTY_BUDGET
    pub const property_budget: i32 = 15;
    /// SPRAYING_BUDGET
    pub const spraying_budget: i32 = 16;
    /// LONGEST_WHEELIE_TIME
    pub const longest_wheelie_time: i32 = 17;
    /// LONGEST_STOPPIE_TIME
    pub const longest_stoppie_time: i32 = 18;
    /// LONGEST_2WHEEL_TIME
    pub const longest_2wheel_time: i32 = 19;
    /// FOOD_BUDGET
    pub const food_budget: i32 = 20;
    /// FAT
    pub const fat: i32 = 21;
    /// STAMINA
    pub const stamina: i32 = 22;
    /// BODY_MUSCLE
    pub const body_muscle: i32 = 23;
    /// MAX_HEALTH
    pub const max_health: i32 = 24;
    /// SEX_APPEAL
    pub const sex_appeal: i32 = 25;
    /// DIST_SWIMMING
    pub const dist_swimming: i32 = 26;
    /// DIST_CYCLE
    pub const dist_cycle: i32 = 27;
    /// DIST_TREADMILL
    pub const dist_treadmill: i32 = 28;
    /// DIST_EXCERSISE_BIKE
    pub const dist_excersise_bike: i32 = 29;
    /// TATTOO_BUDGET
    pub const tattoo_budget: i32 = 30;
    /// HAIRDRESSING_BUDGET
    pub const hairdressing_budget: i32 = 31;
    /// NOT_USED_FLOAT_6
    pub const not_used_float_6: i32 = 32;
    /// PROSTITUTE_BUDGET
    pub const prostitute_budget: i32 = 33;
    /// NOT_USED_FLOAT_2
    pub const not_used_float_2: i32 = 34;
    /// MONEY_SPENT_GAMBLING
    pub const money_spent_gambling: i32 = 35;
    /// MONEY_MADE_PIMPING
    pub const money_made_pimping: i32 = 36;
    /// MONEY_WON_GAMBLING
    pub const money_won_gambling: i32 = 37;
    /// BIGGEST_GAMBLING_WIN
    pub const biggest_gambling_win: i32 = 38;
    /// BIGGEST_GAMBLING_LOSS
    pub const biggest_gambling_loss: i32 = 39;
    /// LARGEST_BURGLARY_SWAG
    pub const largest_burglary_swag: i32 = 40;
    /// MONEY_MADE_BURGLARY
    pub const money_made_burglary: i32 = 41;
    /// NOT_USED_FLOAT_3
    pub const not_used_float_3: i32 = 42;
    /// NOT_USED_FLOAT_4
    pub const not_used_float_4: i32 = 43;
    /// LONGEST_TREADMILL_TIME
    pub const longest_treadmill_time: i32 = 44;
    /// LONGEST_EXCERSISE_BIKE_TIME
    pub const longest_excersise_bike_time: i32 = 45;
    /// HEAVIEST_WEIGHT_BENCH_PRESS
    pub const heaviest_weight_bench_press: i32 = 46;
    /// HEAVIEST_WEIGHT_DUMBELLS
    pub const heaviest_weight_dumbells: i32 = 47;
    /// BEST_TIME_HOTRING
    pub const best_time_hotring: i32 = 48;
    /// BEST_TIME_BMX
    pub const best_time_bmx: i32 = 49;
    /// NOT_USED_INT_11
    pub const not_used_int_11: i32 = 50;
    /// LONGEST_CHASE_TIME
    pub const longest_chase_time: i32 = 51;
    /// LAST_CHASE_TIME
    pub const last_chase_time: i32 = 52;
    /// WAGE_BILL
    pub const wage_bill: i32 = 53;
    /// STRIP_CLUB_BUDGET
    pub const strip_club_budget: i32 = 54;
    /// CAR_MOD_BUDGET
    pub const car_mod_budget: i32 = 55;
    /// TIME_SPENT_SHOPPING
    pub const time_spent_shopping: i32 = 56;
    /// NOT_USED_INT_1
    pub const not_used_int_1: i32 = 57;
    /// NOT_USED_INT_3
    pub const not_used_int_3: i32 = 58;
    /// NOT_USED_INT_4
    pub const not_used_int_4: i32 = 59;
    /// NOT_USED_INT_19
    pub const not_used_int_19: i32 = 60;
    /// NOT_USED_INT_5
    pub const not_used_int_5: i32 = 61;
    /// TOTAL_SHOPPING_BUDGET
    pub const total_shopping_budget: i32 = 62;
    /// TIME_SPENT_UNDERWATER
    pub const time_spent_underwater: i32 = 63;
    /// RESPECT_TOTAL
    pub const respect_total: i32 = 64;
    /// RESPECT_GIRLFRIEND
    pub const respect_girlfriend: i32 = 65;
    /// RESPECT_CLOTHES
    pub const respect_clothes: i32 = 66;
    /// RESPECT_FITNESS
    pub const respect_fitness: i32 = 67;
    /// RESPECT
    pub const respect: i32 = 68;
    /// WEAPONTYPE_PISTOL_SKILL
    pub const weapontype_pistol_skill: i32 = 69;
    /// WEAPONTYPE_PISTOL_SILENCED_SKILL
    pub const weapontype_pistol_silenced_skill: i32 = 70;
    /// WEAPONTYPE_DESERT_EAGLE_SKILL
    pub const weapontype_desert_eagle_skill: i32 = 71;
    /// WEAPONTYPE_SHOTGUN_SKILL
    pub const weapontype_shotgun_skill: i32 = 72;
    /// WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL
    pub const weapontype_sawnoff_shotgun_skill: i32 = 73;
    /// WEAPONTYPE_SPAS12_SHOTGUN_SKILL
    pub const weapontype_spas12_shotgun_skill: i32 = 74;
    /// WEAPONTYPE_MICRO_UZI_SKILL
    pub const weapontype_micro_uzi_skill: i32 = 75;
    /// WEAPONTYPE_MP5_SKILL
    pub const weapontype_mp5_skill: i32 = 76;
    /// WEAPONTYPE_AK47_SKILL
    pub const weapontype_ak47_skill: i32 = 77;
    /// WEAPONTYPE_M4_SKILL
    pub const weapontype_m4_skill: i32 = 78;
    /// WEAPONTYPE_SNIPERRIFLE_SKILL
    pub const weapontype_sniperrifle_skill: i32 = 79;
    /// SEX_APPEAL_CLOTHES
    pub const sex_appeal_clothes: i32 = 80;
    /// GAMBLING
    pub const gambling: i32 = 81;
    /// MAX_FLOAT_STATS
    pub const max_float_stats: i32 = 82;
    /// PEOPLE_KILLED_BY_OTHERS
    pub const people_killed_by_others: i32 = 120;
    /// PEOPLE_KILLED_BY_PLAYER
    pub const people_killed_by_player: i32 = 121;
    /// CARS_DESTROYED
    pub const cars_destroyed: i32 = 122;
    /// BOATS_DESTROYED
    pub const boats_destroyed: i32 = 123;
    /// HELICOPTORS_DESTROYED
    pub const helicoptors_destroyed: i32 = 124;
    /// PROPERTY_DESTROYED
    pub const property_destroyed: i32 = 125;
    /// ROUNDS_FIRED
    pub const rounds_fired: i32 = 126;
    /// EXPLOSIVES_USED
    pub const explosives_used: i32 = 127;
    /// BULLETS_HIT
    pub const bullets_hit: i32 = 128;
    /// TYRES_POPPED
    pub const tyres_popped: i32 = 129;
    /// HEADS_POPPED
    pub const heads_popped: i32 = 130;
    /// WANTED_STARS_ATTAINED
    pub const wanted_stars_attained: i32 = 131;
    /// WANTED_STARS_EVADED
    pub const wanted_stars_evaded: i32 = 132;
    /// TIMES_ARRESTED
    pub const times_arrested: i32 = 133;
    /// DAYS_PASSED
    pub const days_passed: i32 = 134;
    /// TIMES_DIED
    pub const times_died: i32 = 135;
    /// TIMES_SAVED
    pub const times_saved: i32 = 136;
    /// TIMES_CHEATED
    pub const times_cheated: i32 = 137;
    /// SPRAYINGS
    pub const sprayings: i32 = 138;
    /// MAX_JUMP_DISTANCE
    pub const max_jump_distance: i32 = 139;
    /// MAX_JUMP_HEIGHT
    pub const max_jump_height: i32 = 140;
    /// MAX_JUMP_FLIPS
    pub const max_jump_flips: i32 = 141;
    /// MAX_JUMP_SPINS
    pub const max_jump_spins: i32 = 142;
    /// BEST_STUNT
    pub const best_stunt: i32 = 143;
    /// UNIQUE_JUMPS_FOUND
    pub const unique_jumps_found: i32 = 144;
    /// UNIQUE_JUMPS_DONE
    pub const unique_jumps_done: i32 = 145;
    /// MISSIONS_ATTEMPTED
    pub const missions_attempted: i32 = 146;
    /// MISSIONS_PASSED
    pub const missions_passed: i32 = 147;
    /// TOTAL_MISSIONS
    pub const total_missions: i32 = 148;
    /// TAXI_MONEY_MADE
    pub const taxi_money_made: i32 = 149;
    /// PASSENGERS_DELIVERED_IN_TAXI
    pub const passengers_delivered_in_taxi: i32 = 150;
    /// LIVES_SAVED
    pub const lives_saved: i32 = 151;
    /// CRIMINALS_CAUGHT
    pub const criminals_caught: i32 = 152;
    /// FIRES_EXTINGUISHED
    pub const fires_extinguished: i32 = 153;
    /// PIZZAS_DELIVERED
    pub const pizzas_delivered: i32 = 154;
    /// ASSASSINATIONS
    pub const assassinations: i32 = 155;
    /// LATEST_DANCE_SCORE
    pub const latest_dance_score: i32 = 156;
    /// VIGILANTE_LEVEL
    pub const vigilante_level: i32 = 157;
    /// AMBULANCE_LEVEL
    pub const ambulance_level: i32 = 158;
    /// FIREFIGHTER_LEVEL
    pub const firefighter_level: i32 = 159;
    /// DRIVING_SKILL
    pub const driving_skill: i32 = 160;
    /// TRUCK_MISSIONS_PASSED
    pub const truck_missions_passed: i32 = 161;
    /// TRUCK_MONEY_MADE
    pub const truck_money_made: i32 = 162;
    /// RECRUITED_GANG_MEMBERS_KILLED
    pub const recruited_gang_members_killed: i32 = 163;
    /// ARMOUR
    pub const armour: i32 = 164;
    /// ENERGY
    pub const energy: i32 = 165;
    /// PHOTOS_TAKEN
    pub const photos_taken: i32 = 166;
    /// KILL_FRENZIES_ATTEMPTED
    pub const kill_frenzies_attempted: i32 = 167;
    /// KILL_FRENZIES_PASSED
    pub const kill_frenzies_passed: i32 = 168;
    /// FLIGHT_TIME
    pub const flight_time: i32 = 169;
    /// TIMES_DROWNED
    pub const times_drowned: i32 = 170;
    /// NUM_GIRLS_PIMPED
    pub const num_girls_pimped: i32 = 171;
    /// BEST_POSITION_HOTRING
    pub const best_position_hotring: i32 = 172;
    /// FLIGHT_TIME_JETPACK
    pub const flight_time_jetpack: i32 = 173;
    /// SHOOTING_RANGE_SCORE
    pub const shooting_range_score: i32 = 174;
    /// VALET_CARS_PARKED
    pub const valet_cars_parked: i32 = 175;
    /// KILLS_SINCE_LAST_CHECKPOINT
    pub const kills_since_last_checkpoint: i32 = 176;
    /// TOTAL_LEGITIMATE_KILLS
    pub const total_legitimate_kills: i32 = 177;
    /// BLOODRING_KILLS
    pub const bloodring_kills: i32 = 178;
    /// BLOODRING_TIME
    pub const bloodring_time: i32 = 179;
    /// NO_MORE_HURRICANES
    pub const no_more_hurricanes: i32 = 180;
    /// CITIES_PASSED
    pub const cities_passed: i32 = 181;
    /// POLICE_BRIBES
    pub const police_bribes: i32 = 182;
    /// CARS_STOLEN
    pub const cars_stolen: i32 = 183;
    /// CURRENT_GIRLFRIENDS
    pub const current_girlfriends: i32 = 184;
    /// BAD_DATES
    pub const bad_dates: i32 = 185;
    /// GIRLS_DATED
    pub const girls_dated: i32 = 186;
    /// TIMES_SCORED_WITH_GIRL
    pub const times_scored_with_girl: i32 = 187;
    /// DATES
    pub const dates: i32 = 188;
    /// GIRLS_DUMPED
    pub const girls_dumped: i32 = 189;
    /// TIMES_VISITED_PROSTITUTE
    pub const times_visited_prostitute: i32 = 190;
    /// HOUSES_BURGLED
    pub const houses_burgled: i32 = 191;
    /// SAFES_CRACKED
    pub const safes_cracked: i32 = 192;
    /// NOT_USED_INT_2
    pub const not_used_int_2: i32 = 193;
    /// STOLEN_ITEMS_SOLD
    pub const stolen_items_sold: i32 = 194;
    /// EIGHT_BALLS_IN_POOL
    pub const eight_balls_in_pool: i32 = 195;
    /// WINS_IN_POOL
    pub const wins_in_pool: i32 = 196;
    /// LOSSES_IN_POOL
    pub const losses_in_pool: i32 = 197;
    /// VISITS_TO_GYM
    pub const visits_to_gym: i32 = 198;
    /// NOT_USED_INT_6
    pub const not_used_int_6: i32 = 199;
    /// MEALS_EATEN
    pub const meals_eaten: i32 = 200;
    /// QUARRY_MONEY_MADE
    pub const quarry_money_made: i32 = 201;
    /// QUARRY_COMPLETION_TIME
    pub const quarry_completion_time: i32 = 202;
    /// NOT_USED_INT_7
    pub const not_used_int_7: i32 = 203;
    /// NOT_USED_INT_8
    pub const not_used_int_8: i32 = 204;
    /// HIGHEST_PED_KILLS_ON_SPREE
    pub const highest_ped_kills_on_spree: i32 = 205;
    /// HIGHEST_POLICE_KILLS_ON_SPREE
    pub const highest_police_kills_on_spree: i32 = 206;
    /// HIGHEST_CIV_VEHICLES_DESTROYED_ON_SPREE
    pub const highest_civ_vehicles_destroyed_on_spree: i32 = 207;
    /// HIGHEST_COP_VEHICLES_DESTROYED_ON_SPREE
    pub const highest_cop_vehicles_destroyed_on_spree: i32 = 208;
    /// HIGHEST_TANKS_DESTROYED_ON_SPREE
    pub const highest_tanks_destroyed_on_spree: i32 = 209;
    /// PIMPING_LEVEL
    pub const pimping_level: i32 = 210;
    /// KICKSTART_BEST_SCORE
    pub const kickstart_best_score: i32 = 211;
    /// BEST_LAP_TIME_HOTRING
    pub const best_lap_time_hotring: i32 = 212;
    /// VEHICLES_EXPORTED
    pub const vehicles_exported: i32 = 213;
    /// VEHICLES_IMPORTED
    pub const vehicles_imported: i32 = 214;
    /// HIGHEST_SCORE_IN_BASKETBALL_CHALLENGE
    pub const highest_score_in_basketball_challenge: i32 = 215;
    /// FIRES_STARTED
    pub const fires_started: i32 = 216;
    /// DRUGS_SOLD
    pub const drugs_sold: i32 = 217;
    /// DRUGS_BOUGHT
    pub const drugs_bought: i32 = 218;
    /// BEST_LAP_TIME_DIRTTRACK
    pub const best_lap_time_dirttrack: i32 = 219;
    /// BEST_TIME_DIRTTRACK
    pub const best_time_dirttrack: i32 = 220;
    /// BEST_POSITION_DIRTTRACK
    pub const best_position_dirttrack: i32 = 221;
    /// BEST_TIME_NRG
    pub const best_time_nrg: i32 = 222;
    /// FLYING_SKILL
    pub const flying_skill: i32 = 223;
    /// RESPECT_MISSION
    pub const respect_mission: i32 = 224;
    /// UNDERWATER_BREATH_STAMINA
    pub const underwater_breath_stamina: i32 = 225;
    /// GORE_RATING_LEVEL
    pub const gore_rating_level: i32 = 226;
    /// SEX_RATING_LEVEL
    pub const sex_rating_level: i32 = 227;
    /// RESPECT_MISSION_TOTAL
    pub const respect_mission_total: i32 = 228;
    /// BIKE_SKILL
    pub const bike_skill: i32 = 229;
    /// CYCLE_SKILL
    pub const cycle_skill: i32 = 230;
    /// SNAPSHOTS_TAKEN
    pub const snapshots_taken: i32 = 231;
    /// TOTAL_SNAPSHOTS
    pub const total_snapshots: i32 = 232;
    /// LUCK
    pub const luck: i32 = 233;
    /// TERRITORIES_TAKEN_OVER
    pub const territories_taken_over: i32 = 234;
    /// TERRITORIES_LOST
    pub const territories_lost: i32 = 235;
    /// NUMBER_TERRITORIES_HELD
    pub const number_territories_held: i32 = 236;
    /// HIGHEST_NUMBER_TERRITORIES_HELD
    pub const highest_number_territories_held: i32 = 237;
    /// NUMBER_GANG_MEMBERS_RECRUITED
    pub const number_gang_members_recruited: i32 = 238;
    /// NUMBER_ENEMY_GANG_MEMBERS_KILLED
    pub const number_enemy_gang_members_killed: i32 = 239;
    /// NUMBER_FRIENDLY_GANG_MEMBERS_KILLED
    pub const number_friendly_gang_members_killed: i32 = 240;
    /// HORSESHOES_COLLECTED
    pub const horseshoes_collected: i32 = 241;
    /// TOTAL_HORSESHOES
    pub const total_horseshoes: i32 = 242;
    /// OYSTERS_COLLECTED
    pub const oysters_collected: i32 = 243;
    /// TOTAL_OYSTERS
    pub const total_oysters: i32 = 244;
    /// CALORIES
    pub const calories: i32 = 245;
    /// P2_RAMPAGE_BEST_TIME
    pub const p2_rampage_best_time: i32 = 246;
    /// P2_CARS_RAMPAGE_BEST_TIME
    pub const p2_cars_rampage_best_time: i32 = 247;
    /// P2_PEDS_RAMPAGE_BEST_TIME
    pub const p2_peds_rampage_best_time: i32 = 248;
    /// P2_HELI_RAMPAGE_BEST_TIME
    pub const p2_heli_rampage_best_time: i32 = 249;
    /// P2_BIKE_RAMPAGE_BEST_TIME
    pub const p2_bike_rampage_best_time: i32 = 250;
    /// KEEPIE_UPPY_BEST_TIME
    pub const keepie_uppy_best_time: i32 = 251;
    /// GIRLFRIEND_DENISE
    pub const girlfriend_denise: i32 = 252;
    /// GIRLFRIEND_MICHELLE
    pub const girlfriend_michelle: i32 = 253;
    /// GIRLFRIEND_HELENA
    pub const girlfriend_helena: i32 = 254;
    /// GIRLFRIEND_BARBARA
    pub const girlfriend_barbara: i32 = 255;
    /// GIRLFRIEND_KATIE
    pub const girlfriend_katie: i32 = 256;
    /// GIRLFRIEND_MILLIE
    pub const girlfriend_millie: i32 = 257;
    /// RACETOUR_0_BEST_POSITION
    pub const racetour_0_best_position: i32 = 258;
    /// RACETOUR_0_BEST_TIME
    pub const racetour_0_best_time: i32 = 259;
    /// RACETOUR_1_BEST_POSITION
    pub const racetour_1_best_position: i32 = 260;
    /// RACETOUR_1_BEST_TIME
    pub const racetour_1_best_time: i32 = 261;
    /// RACETOUR_2_BEST_POSITION
    pub const racetour_2_best_position: i32 = 262;
    /// RACETOUR_2_BEST_TIME
    pub const racetour_2_best_time: i32 = 263;
    /// RACETOUR_3_BEST_POSITION
    pub const racetour_3_best_position: i32 = 264;
    /// RACETOUR_3_BEST_TIME
    pub const racetour_3_best_time: i32 = 265;
    /// RACETOUR_4_BEST_POSITION
    pub const racetour_4_best_position: i32 = 266;
    /// RACETOUR_4_BEST_TIME
    pub const racetour_4_best_time: i32 = 267;
    /// RACETOUR_5_BEST_POSITION
    pub const racetour_5_best_position: i32 = 268;
    /// RACETOUR_5_BEST_TIME
    pub const racetour_5_best_time: i32 = 269;
    /// RACETOUR_6_BEST_POSITION
    pub const racetour_6_best_position: i32 = 270;
    /// RACETOUR_6_BEST_TIME
    pub const racetour_6_best_time: i32 = 271;
    /// RACETOUR_7_BEST_POSITION
    pub const racetour_7_best_position: i32 = 272;
    /// RACETOUR_7_BEST_TIME
    pub const racetour_7_best_time: i32 = 273;
    /// RACETOUR_8_BEST_POSITION
    pub const racetour_8_best_position: i32 = 274;
    /// RACETOUR_8_BEST_TIME
    pub const racetour_8_best_time: i32 = 275;
    /// RACETOUR_9_BEST_POSITION
    pub const racetour_9_best_position: i32 = 276;
    /// RACETOUR_9_BEST_TIME
    pub const racetour_9_best_time: i32 = 277;
    /// RACETOUR_10_BEST_POSITION
    pub const racetour_10_best_position: i32 = 278;
    /// RACETOUR_10_BEST_TIME
    pub const racetour_10_best_time: i32 = 279;
    /// RACETOUR_11_BEST_POSITION
    pub const racetour_11_best_position: i32 = 280;
    /// RACETOUR_11_BEST_TIME
    pub const racetour_11_best_time: i32 = 281;
    /// RACETOUR_12_BEST_POSITION
    pub const racetour_12_best_position: i32 = 282;
    /// RACETOUR_12_BEST_TIME
    pub const racetour_12_best_time: i32 = 283;
    /// RACETOUR_13_BEST_POSITION
    pub const racetour_13_best_position: i32 = 284;
    /// RACETOUR_13_BEST_TIME
    pub const racetour_13_best_time: i32 = 285;
    /// RACETOUR_14_BEST_POSITION
    pub const racetour_14_best_position: i32 = 286;
    /// RACETOUR_14_BEST_TIME
    pub const racetour_14_best_time: i32 = 287;
    /// RACETOUR_15_BEST_POSITION
    pub const racetour_15_best_position: i32 = 288;
    /// RACETOUR_15_BEST_TIME
    pub const racetour_15_best_time: i32 = 289;
    /// RACETOUR_16_BEST_POSITION
    pub const racetour_16_best_position: i32 = 290;
    /// RACETOUR_16_BEST_TIME
    pub const racetour_16_best_time: i32 = 291;
    /// RACETOUR_17_BEST_POSITION
    pub const racetour_17_best_position: i32 = 292;
    /// RACETOUR_17_BEST_TIME
    pub const racetour_17_best_time: i32 = 293;
    /// RACETOUR_18_BEST_POSITION
    pub const racetour_18_best_position: i32 = 294;
    /// RACETOUR_18_BEST_TIME
    pub const racetour_18_best_time: i32 = 295;
    /// RACETOUR_19_BEST_TIME
    pub const racetour_19_best_time: i32 = 296;
    /// RACETOUR_20_BEST_TIME
    pub const racetour_20_best_time: i32 = 297;
    /// RACETOUR_21_BEST_TIME
    pub const racetour_21_best_time: i32 = 298;
    /// RACETOUR_22_BEST_TIME
    pub const racetour_22_best_time: i32 = 299;
    /// RACETOUR_23_BEST_TIME
    pub const racetour_23_best_time: i32 = 300;
    /// RACETOUR_24_BEST_TIME
    pub const racetour_24_best_time: i32 = 301;
    /// PASSED_SWEET2
    pub const passed_sweet2: i32 = 302;
    /// PASSED_STRAP3
    pub const passed_strap3: i32 = 303;
    /// PASSED_ZERO1
    pub const passed_zero1: i32 = 304;
    /// PASSED_SYNDICATE_AND_WOOZIE
    pub const passed_syndicate_and_woozie: i32 = 305;
    /// PASSED_CASINO7
    pub const passed_casino7: i32 = 306;
    /// PASSED_HEIST8
    pub const passed_heist8: i32 = 307;
    /// PASSED_MANSION2
    pub const passed_mansion2: i32 = 308;
    /// STARTED_RIOT1
    pub const started_riot1: i32 = 309;
    /// PASSED_RYDER2
    pub const passed_ryder2: i32 = 310;
    /// PASSED_FARLIE3
    pub const passed_farlie3: i32 = 311;
    /// PASSED_HEIST1
    pub const passed_heist1: i32 = 312;
    /// PASSED_SYNDICATE2
    pub const passed_syndicate2: i32 = 313;
    /// PASSED_LAFIN1
    pub const passed_lafin1: i32 = 314;
    /// PASSED_CAT2
    pub const passed_cat2: i32 = 315;
    /// PASSED_SYNDICATE1
    pub const passed_syndicate1: i32 = 316;
    /// PASSED_CASINO4
    pub const passed_casino4: i32 = 317;
    /// PASSED_CAT1
    pub const passed_cat1: i32 = 318;
    /// PASSED_BCRASH1
    pub const passed_bcrash1: i32 = 319;
    /// PASSED_DESERT1
    pub const passed_desert1: i32 = 320;
    /// PASSED_GARAGE1
    pub const passed_garage1: i32 = 321;
    /// PASSED_BCESAR4
    pub const passed_bcesar4: i32 = 322;
    /// PASSED_LAFIN2
    pub const passed_lafin2: i32 = 323;
    /// PASSED_GARAGE2
    pub const passed_garage2: i32 = 324;
    /// PASSED_DESERT4
    pub const passed_desert4: i32 = 325;
    /// PASSED_DESERT12
    pub const passed_desert12: i32 = 326;
    /// PASSED_CASINO3
    pub const passed_casino3: i32 = 327;
    /// PASSED_CASINO6
    pub const passed_casino6: i32 = 328;
    /// PASSED_CASINO10
    pub const passed_casino10: i32 = 329;
    /// PASSED_DESERT3
    pub const passed_desert3: i32 = 330;
    /// PASSED_DESERT5
    pub const passed_desert5: i32 = 331;
    /// PASSED_DESERT8
    pub const passed_desert8: i32 = 332;
    /// PASSED_DESERT10
    pub const passed_desert10: i32 = 333;
    /// PASSED_MANSION3
    pub const passed_mansion3: i32 = 334;
    /// PASSED_RIOT1
    pub const passed_riot1: i32 = 335;
    /// PASSED_SCRASH1
    pub const passed_scrash1: i32 = 336;
    /// PASSED_STRAP4
    pub const passed_strap4: i32 = 337;
    /// PASSED_TRUTH2
    pub const passed_truth2: i32 = 338;
    /// PASSED_VCRASH2
    pub const passed_vcrash2: i32 = 339;
    /// STARTED_BADLANDS
    pub const started_badlands: i32 = 340;
    /// STARTED_CAT2
    pub const started_cat2: i32 = 341;
    /// STARTED_CRASH1
    pub const started_crash1: i32 = 342;
    /// MAX_INT_FLOAT_STATS
    pub const max_int_float_stats: i32 = 343;
    /// PLAYING_TIME, an alias
    pub const playing_time: i32 = 320;
    /// NOT_USED_BLANK_1, an alias
    pub const not_used_blank_1: i32 = 321;
    /// NUMBER_TAGS, an alias
    pub const number_tags: i32 = 322;
    /// LEAST_FAVORITE_GANG, an alias
    pub const least_favorite_gang: i32 = 323;
    /// GANG_MEMBERS_WASTED, an alias
    pub const gang_members_wasted: i32 = 324;
    /// CRIMINALS_WASTED, an alias
    pub const criminals_wasted: i32 = 325;
    /// MOST_FAVORITE_RADIO_STATION, an alias
    pub const most_favorite_radio_station: i32 = 326;
    /// LEAST_FAVORITE_RADIO_STATION, an alias
    pub const least_favorite_radio_station: i32 = 327;
    /// CURRENT_WEAPON_SKILL, an alias
    pub const current_weapon_skill: i32 = 328;
    /// WEAPON_SKILLS, an alias
    pub const weapon_skills: i32 = 329;
    /// PILOT_RANKING, an alias
    pub const pilot_ranking: i32 = 330;
    /// STRONGEST_GANG_1, an alias
    pub const strongest_gang_1: i32 = 331;
    /// STRONGEST_GANG_2, an alias
    pub const strongest_gang_2: i32 = 332;
    /// STRONGEST_GANG_3, an alias
    pub const strongest_gang_3: i32 = 333;
    /// MONEY_LOST_GAMBLING, an alias
    pub const money_lost_gambling: i32 = 334;
    /// HEALTH, an alias
    pub const health: i32 = 335;
    /// GANG_MEMBER_COUNT, an alias
    pub const gang_member_count: i32 = 336;
    /// TERRITORY_UNDER_CONTROL, an alias
    pub const territory_under_control: i32 = 337;
    /// MAX_BLANK_STATS, an alias
    pub const max_blank_stats: i32 = 338;
    /// FIRST_INT_STAT, an alias, an invented name
    pub const first_int_stat: i32 = 120;
}

/// the abilities a stat changes (climbing, jumping...)
pub mod stat_mod_abilities {
    /// STAT_MODIFIER_CLIMB_HEIGHT
    pub const climb_height: i32 = 0;
    /// STAT_MODIFIER_CLIMB_SPEED
    pub const climb_speed: i32 = 1;
    /// STAT_MODIFIER_JUMP_SPEED
    pub const jump_speed: i32 = 2;
    /// STAT_MODIFIER_FIGHT_SPEED
    pub const fight_speed: i32 = 3;
    /// STAT_MODIFIER_FIGHT_DAMAGE
    pub const fight_damage: i32 = 4;
    /// STAT_MODIFIER_BMX_SPRINT_SPEED
    pub const bmx_sprint_speed: i32 = 5;
    /// STAT_MODIFIER_BMX_BUNNYHOP
    pub const bmx_bunnyhop: i32 = 6;
    /// STAT_MODIFIER_SPRINT_ENERGY
    pub const sprint_energy: i32 = 7;
    /// STAT_MODIFIER_BREATH_UNDERWATER
    pub const breath_underwater: i32 = 8;
    /// STAT_MODIFIER_MAX_HEALTH
    pub const max_health: i32 = 9;
    /// STAT_MODIFIER_MAX_HEALTH_LIMIT
    pub const max_health_limit: i32 = 10;
    /// STAT_MODIFIER_BIKE_WHEELIE_MULT
    pub const bike_wheelie_mult: i32 = 11;
    /// STAT_MODIFIER_BIKE_BALANCE_FORCE
    pub const bike_balance_force: i32 = 12;
    /// STAT_MODIFIER_BIKE_BALANCE_DAMPING
    pub const bike_balance_damping: i32 = 13;
    /// STAT_MODIFIER_CAR_INAIR_BALANCE
    pub const car_inair_balance: i32 = 14;
    /// STAT_MODIFIER_TAKE_DAMAGE_MULT
    pub const take_damage_mult: i32 = 15;
}

/// the stat-change messages
pub mod stat_messages {
    /// STAT_INC_CYCLE_STAMINA
    pub const inc_cycle_stamina: i32 = 0;
    /// STAT_INC_SWIM_STAMINA
    pub const inc_swim_stamina: i32 = 1;
    /// STAT_INC_SPRINT_STAMINA
    pub const inc_sprint_stamina: i32 = 2;
    /// STAT_INC_RUNNING
    pub const inc_running: i32 = 3;
    /// STAT_INC_DRIVING_SKILL
    pub const inc_driving_skill: i32 = 4;
    /// STAT_INC_FLYING_SKILL
    pub const inc_flying_skill: i32 = 5;
    /// STAT_INC_CYCLE_SKILL
    pub const inc_cycle_skill: i32 = 6;
    /// STAT_INC_MOTORBIKE_SKILL
    pub const inc_motorbike_skill: i32 = 7;
    /// STAT_INC_BOAT_SKILL
    pub const inc_boat_skill: i32 = 8;
    /// STAT_INC_BODY_MUSCLE
    pub const inc_body_muscle: i32 = 9;
    /// STAT_INC_BREATH_UNDERWATER
    pub const inc_breath_underwater: i32 = 10;
    /// STAT_INC_MAX_HEALTH
    pub const inc_max_health: i32 = 11;
    /// STAT_INC_PISTOL_SKILL
    pub const inc_pistol_skill: i32 = 12;
    /// STAT_INC_PISTOL_SILENCED_SKILL
    pub const inc_pistol_silenced_skill: i32 = 13;
    /// STAT_INC_DESERT_EAGLE_SKILL
    pub const inc_desert_eagle_skill: i32 = 14;
    /// STAT_INC_SHOTGUN_SKILL
    pub const inc_shotgun_skill: i32 = 15;
    /// STAT_INC_SAWNOFF_SHOTGUN_SKILL
    pub const inc_sawnoff_shotgun_skill: i32 = 16;
    /// STAT_INC_SPAS12_SHOTGUN_SKILL
    pub const inc_spas12_shotgun_skill: i32 = 17;
    /// STAT_INC_MICRO_UZI_SKILL
    pub const inc_micro_uzi_skill: i32 = 18;
    /// STAT_INC_MP5_SKILL
    pub const inc_mp5_skill: i32 = 19;
    /// STAT_INC_AK47_SKILL
    pub const inc_ak47_skill: i32 = 20;
    /// STAT_INC_M4_SKILL
    pub const inc_m4_skill: i32 = 21;
    /// STAT_INC_SNIPERRIFLE_SKILL
    pub const inc_sniperrifle_skill: i32 = 22;
    /// STAT_DEC_FAT
    pub const dec_fat: i32 = 23;
    /// STAT_DEC_BODY_MUSCLE
    pub const dec_body_muscle: i32 = 24;
    /// STAT_DEC_MAX_HEALTH
    pub const dec_max_health: i32 = 25;
    /// STAT_EXERCISE_RATE_CYCLE
    pub const exercise_rate_cycle: i32 = 26;
    /// STAT_EXERCISE_RATE_CYCLE_SPRINT
    pub const exercise_rate_cycle_sprint: i32 = 27;
    /// STAT_EXERCISE_RATE_SWIM
    pub const exercise_rate_swim: i32 = 28;
    /// STAT_EXERCISE_RATE_SWIM_SPRINT
    pub const exercise_rate_swim_sprint: i32 = 29;
    /// STAT_EXERCISE_RATE_SPRINT
    pub const exercise_rate_sprint: i32 = 30;
    /// STAT_EXERCISE_RATE_RUN
    pub const exercise_rate_run: i32 = 31;
    /// STAT_EXERCISE_RATE_FIGHT
    pub const exercise_rate_fight: i32 = 32;
    /// STAT_TIMELIMIT_CYCLE_STAMINA
    pub const timelimit_cycle_stamina: i32 = 33;
    /// STAT_TIMELIMIT_SWIM_STAMINA
    pub const timelimit_swim_stamina: i32 = 34;
    /// STAT_TIMELIMIT_SPRINT_STAMINA
    pub const timelimit_sprint_stamina: i32 = 35;
    /// STAT_TIMELIMIT_RUNNING
    pub const timelimit_running: i32 = 36;
    /// STAT_TIMELIMIT_DRIVING_SKILL
    pub const timelimit_driving_skill: i32 = 37;
    /// STAT_TIMELIMIT_FLYING_SKILL
    pub const timelimit_flying_skill: i32 = 38;
    /// STAT_TIMELIMIT_CYCLE_SKILL
    pub const timelimit_cycle_skill: i32 = 39;
    /// STAT_TIMELIMIT_MOTORBIKE_SKILL
    pub const timelimit_motorbike_skill: i32 = 40;
    /// STAT_TIMELIMIT_BOAT_SKILL
    pub const timelimit_boat_skill: i32 = 41;
    /// STAT_TIMELIMIT_FAT_ADJUST
    pub const timelimit_fat_adjust: i32 = 42;
    /// STAT_TIMELIMIT_FAT_ADJUST_STRENUOUS
    pub const timelimit_fat_adjust_strenuous: i32 = 43;
    /// STAT_TIMELIMIT_BREATH_UNDERWATER
    pub const timelimit_breath_underwater: i32 = 44;
    /// STAT_TIMELIMIT_MAX_HEALTH
    pub const timelimit_max_health: i32 = 45;
    /// STAT_TIMELIMIT_PISTOL_SKILL
    pub const timelimit_pistol_skill: i32 = 46;
    /// STAT_TIMELIMIT_PISTOL_SILENCED_SKILL
    pub const timelimit_pistol_silenced_skill: i32 = 47;
    /// STAT_TIMELIMIT_DESERT_EAGLE_SKILL
    pub const timelimit_desert_eagle_skill: i32 = 48;
    /// STAT_TIMELIMIT_SHOTGUN_SKILL
    pub const timelimit_shotgun_skill: i32 = 49;
    /// STAT_TIMELIMIT_SAWNOFF_SHOTGUN_SKILL
    pub const timelimit_sawnoff_shotgun_skill: i32 = 50;
    /// STAT_TIMELIMIT_SPAS12_SHOTGUN_SKILL
    pub const timelimit_spas12_shotgun_skill: i32 = 51;
    /// STAT_TIMELIMIT_MICRO_UZI_SKILL
    pub const timelimit_micro_uzi_skill: i32 = 52;
    /// STAT_TIMELIMIT_MP5_SKILL
    pub const timelimit_mp5_skill: i32 = 53;
    /// STAT_TIMELIMIT_M4_SKILL
    pub const timelimit_m4_skill: i32 = 54;
    /// STAT_TIMELIMIT_AK47_SKILL
    pub const timelimit_ak47_skill: i32 = 55;
    /// STAT_TIMELIMIT_SNIPERRIFLE_SKILL
    pub const timelimit_sniperrifle_skill: i32 = 56;
    /// STAT_TIMELIMIT_DEATH_HEALTH
    pub const timelimit_death_health: i32 = 57;
    /// STAT_TIMELIMIT_ADD_TO_HEALTH
    pub const timelimit_add_to_health: i32 = 58;
    /// MAX_REACTION_STATS
    pub const max_reaction_stats: i32 = 59;
}

/// radar icons
pub mod radar_sprites {
    /// RADAR_SPRITE_NONE
    pub const none: i32 = 0;
    /// RADAR_SPRITE_BORDER
    pub const border: i32 = 1;
    /// RADAR_SPRITE_CENTRE
    pub const centre: i32 = 2;
    /// RADAR_SPRITE_MAP_HERE
    pub const map_here: i32 = 3;
    /// RADAR_SPRITE_NORTH
    pub const north: i32 = 4;
    /// RADAR_SPRITE_AIRYARD
    pub const airyard: i32 = 5;
    /// RADAR_SPRITE_GUN
    pub const gun: i32 = 6;
    /// RADAR_SPRITE_BARBERS
    pub const barbers: i32 = 7;
    /// RADAR_SPRITE_BIG_SMOKE
    pub const big_smoke: i32 = 8;
    /// RADAR_SPRITE_BOATYARD
    pub const boatyard: i32 = 9;
    /// RADAR_SPRITE_BURGERSHOT
    pub const burgershot: i32 = 10;
    /// RADAR_SPRITE_BULLDOZER
    pub const bulldozer: i32 = 11;
    /// RADAR_SPRITE_CAT_PINK
    pub const cat_pink: i32 = 12;
    /// RADAR_SPRITE_CESAR
    pub const cesar: i32 = 13;
    /// RADAR_SPRITE_CHICKEN
    pub const chicken: i32 = 14;
    /// RADAR_SPRITE_CJ
    pub const cj: i32 = 15;
    /// RADAR_SPRITE_CRASH1
    pub const crash1: i32 = 16;
    /// RADAR_SPRITE_DINER
    pub const diner: i32 = 17;
    /// RADAR_SPRITE_EMMETGUN
    pub const emmetgun: i32 = 18;
    /// RADAR_SPRITE_ENEMYATTACK
    pub const enemyattack: i32 = 19;
    /// RADAR_SPRITE_FIRE
    pub const fire: i32 = 20;
    /// RADAR_SPRITE_GIRLFRIEND
    pub const girlfriend: i32 = 21;
    /// RADAR_SPRITE_HOSPITAL
    pub const hospital: i32 = 22;
    /// RADAR_SPRITE_LOCO
    pub const loco: i32 = 23;
    /// RADAR_SPRITE_MADDOG
    pub const maddog: i32 = 24;
    /// RADAR_SPRITE_MAFIA
    pub const mafia: i32 = 25;
    /// RADAR_SPRITE_MCSTRAP
    pub const mcstrap: i32 = 26;
    /// RADAR_SPRITE_MOD_GARAGE
    pub const mod_garage: i32 = 27;
    /// RADAR_SPRITE_OGLOC
    pub const ogloc: i32 = 28;
    /// RADAR_SPRITE_PIZZA
    pub const pizza: i32 = 29;
    /// RADAR_SPRITE_POLICE
    pub const police: i32 = 30;
    /// RADAR_SPRITE_PROPERTY_GREEN
    pub const property_green: i32 = 31;
    /// RADAR_SPRITE_PROPERTY_RED
    pub const property_red: i32 = 32;
    /// RADAR_SPRITE_RACE
    pub const race: i32 = 33;
    /// RADAR_SPRITE_RYDER
    pub const ryder: i32 = 34;
    /// RADAR_SPRITE_SAVEHOUSE
    pub const savehouse: i32 = 35;
    /// RADAR_SPRITE_SCHOOL
    pub const school: i32 = 36;
    /// RADAR_SPRITE_MYSTERY
    pub const mystery: i32 = 37;
    /// RADAR_SPRITE_SWEET
    pub const sweet: i32 = 38;
    /// RADAR_SPRITE_TATTOO
    pub const tattoo: i32 = 39;
    /// RADAR_SPRITE_TRUTH
    pub const truth: i32 = 40;
    /// RADAR_SPRITE_WAYPOINT
    pub const waypoint: i32 = 41;
    /// RADAR_SPRITE_TORENO_RANCH
    pub const toreno_ranch: i32 = 42;
    /// RADAR_SPRITE_TRIADS
    pub const triads: i32 = 43;
    /// RADAR_SPRITE_TRIADS_CASINO
    pub const triads_casino: i32 = 44;
    /// RADAR_SPRITE_TSHIRT
    pub const tshirt: i32 = 45;
    /// RADAR_SPRITE_WOOZIE
    pub const woozie: i32 = 46;
    /// RADAR_SPRITE_ZERO
    pub const zero: i32 = 47;
    /// RADAR_SPRITE_DATE_DISCO
    pub const date_disco: i32 = 48;
    /// RADAR_SPRITE_DATE_DRINK
    pub const date_drink: i32 = 49;
    /// RADAR_SPRITE_DATE_FOOD
    pub const date_food: i32 = 50;
    /// RADAR_SPRITE_TRUCK
    pub const truck: i32 = 51;
    /// RADAR_SPRITE_CASH
    pub const cash: i32 = 52;
    /// RADAR_SPRITE_FLAG
    pub const flag: i32 = 53;
    /// RADAR_SPRITE_GYM
    pub const gym: i32 = 54;
    /// RADAR_SPRITE_IMPOUND
    pub const impound: i32 = 55;
    /// RADAR_SPRITE_RUNWAY_LIGHT
    pub const runway_light: i32 = 56;
    /// RADAR_SPRITE_RUNWAY
    pub const runway: i32 = 57;
    /// RADAR_SPRITE_GANG_B
    pub const gang_b: i32 = 58;
    /// RADAR_SPRITE_GANG_P
    pub const gang_p: i32 = 59;
    /// RADAR_SPRITE_GANG_Y
    pub const gang_y: i32 = 60;
    /// RADAR_SPRITE_GANG_N
    pub const gang_n: i32 = 61;
    /// RADAR_SPRITE_GANG_G
    pub const gang_g: i32 = 62;
    /// RADAR_SPRITE_SPRAY
    pub const spray: i32 = 63;
    /// MAX_RADAR_SPRITE_BLIPS
    pub const max_radar_sprite_blips: i32 = 64;
}

/// what a radar blip points at
pub mod blip_types {
    /// BLIPTYPE_UNUSED
    pub const unused: i32 = 0;
    /// BLIPTYPE_CAR
    pub const car: i32 = 1;
    /// BLIPTYPE_CHAR
    pub const char_: i32 = 2;
    /// BLIPTYPE_OBJECT
    pub const object: i32 = 3;
    /// BLIPTYPE_COORDS
    pub const coords: i32 = 4;
    /// BLIPTYPE_CONTACT
    pub const contact: i32 = 5;
    /// BLIPTYPE_SEARCHLIGHT
    pub const searchlight: i32 = 6;
    /// BLIPTYPE_PICKUP
    pub const pickup: i32 = 7;
    /// BLIPTYPE_AIRSTRIP
    pub const airstrip: i32 = 8;
}

/// where a blip shows (radar, marker, both)
pub mod blip_displays {
    /// BLIPDISPLAY_NEITHER
    pub const neither: i32 = 0;
    /// BLIPDISPLAY_MARKERONLY
    pub const markeronly: i32 = 1;
    /// BLIPDISPLAY_BLIPONLY
    pub const bliponly: i32 = 2;
    /// BLIPDISPLAY_BOTH
    pub const both: i32 = 3;
}

/// a coordinate blip's colour scheme
pub mod blip_appearances {
    /// COORD_BLIP_APPEARANCE_NORMAL
    pub const normal: i32 = 0;
    /// COORD_BLIP_APPEARANCE_FRIEND
    pub const friend_: i32 = 1;
    /// COORD_BLIP_APPEARANCE_ENEMY
    pub const enemy: i32 = 2;
}

/// a blip above, below or level with the player
pub mod blip_heights {
    /// BLIP_HEIGHER_THAN_PLAYER
    pub const heigher_than_player: i32 = 0;
    /// BLIP_LOWER_THAN_PLAYER
    pub const lower_than_player: i32 = 1;
    /// BLIP_LEVEL_TO_PLAYER
    pub const level_to_player: i32 = 2;
}

/// kinds of vehicle (car, bike, heli...)
pub mod vehicle_types {
    /// VEHICLE_TYPE_NONE
    pub const none: i32 = -1;
    /// VEHICLE_TYPE_CAR
    pub const car: i32 = 0;
    /// VEHICLE_TYPE_MONSTERTRUCK
    pub const monstertruck: i32 = 1;
    /// VEHICLE_TYPE_QUADBIKE
    pub const quadbike: i32 = 2;
    /// VEHICLE_TYPE_HELI
    pub const heli: i32 = 3;
    /// VEHICLE_TYPE_PLANE
    pub const plane: i32 = 4;
    /// VEHICLE_TYPE_BOAT
    pub const boat: i32 = 5;
    /// VEHICLE_TYPE_TRAIN
    pub const train: i32 = 6;
    /// VEHICLE_TYPE_NOT_USED
    pub const not_used: i32 = 7;
    /// VEHICLE_TYPE_FAKE_PLANE
    pub const fake_plane: i32 = 8;
    /// VEHICLE_TYPE_BIKE
    pub const bike: i32 = 9;
    /// VEHICLE_TYPE_BMX
    pub const bmx: i32 = 10;
    /// VEHICLE_TYPE_TRAILER
    pub const trailer: i32 = 11;
}

/// where a vehicle upgrade goes
pub mod vehicle_upgrade_positions {
    /// VEH_UPGRADE_BONNET
    pub const bonnet: i32 = 0;
    /// VEH_UPGRADE_BONNET_LEFT
    pub const bonnet_left: i32 = 1;
    /// VEH_UPGRADE_BONNET_RIGHT
    pub const bonnet_right: i32 = 2;
    /// VEH_UPGRADE_BONNET_DAMAGED
    pub const bonnet_damaged: i32 = 3;
    /// VEH_UPGRADE_BONNET_LEFT_DAMAGED
    pub const bonnet_left_damaged: i32 = 4;
    /// VEH_UPGRADE_BONNET_RIGHT_DAMAGED
    pub const bonnet_right_damaged: i32 = 5;
    /// VEH_UPGRADE_SPOILER
    pub const spoiler: i32 = 6;
    /// VEH_UPGRADE_SPOILER_DAMAGED
    pub const spoiler_damaged: i32 = 7;
    /// VEH_UPGRADE_WING_LEFT
    pub const wing_left: i32 = 8;
    /// VEH_UPGRADE_WING_RIGHT
    pub const wing_right: i32 = 9;
    /// VEH_UPGRADE_FRONTBULLBAR
    pub const frontbullbar: i32 = 10;
    /// VEH_UPGRADE_BACKBULLBAR
    pub const backbullbar: i32 = 11;
    /// VEH_UPGRADE_FRONTLIGHTS
    pub const frontlights: i32 = 12;
    /// VEH_UPGRADE_FRONTLIGHTS_DAMAGED
    pub const frontlights_damaged: i32 = 13;
    /// VEH_UPGRADE_ROOF
    pub const roof: i32 = 14;
    /// VEH_UPGRADE_NITRO
    pub const nitro: i32 = 15;
    /// VEH_UPGRADE_HYDRAULICS
    pub const hydraulics: i32 = 16;
    /// VEH_UPGRADE_STEREO
    pub const stereo: i32 = 17;
    /// VEH_UPGRADE_MAX
    pub const max: i32 = 18;
}

/// the vehicle upgrade slots scripts use
pub mod vehicle_upgrades {
    /// VEHICLE_UPGRADE_BONNET
    pub const bonnet: i32 = 0;
    /// VEHICLE_UPGRADE_BONNET_LEFT_RIGHT
    pub const bonnet_left_right: i32 = 1;
    /// VEHICLE_UPGRADE_SPOILER
    pub const spoiler: i32 = 2;
    /// VEHICLE_UPGRADE_WING
    pub const wing: i32 = 3;
    /// VEHICLE_UPGRADE_FRONT_BULLBAR
    pub const front_bullbar: i32 = 4;
    /// VEHICLE_UPGRADE_REAR_BULLBAR
    pub const rear_bullbar: i32 = 5;
    /// VEHICLE_UPGRADE_FRONT_LIGHTS
    pub const front_lights: i32 = 6;
    /// VEHICLE_UPGRADE_ROOF
    pub const roof: i32 = 7;
    /// VEHICLE_UPGRADE_NITRO
    pub const nitro: i32 = 8;
    /// VEHICLE_UPGRADE_HYDRAULICS
    pub const hydraulics: i32 = 9;
    /// VEHICLE_UPGRADE_STEREO
    pub const stereo: i32 = 10;
    /// VEHICLE_REPLACEMENT_CHASSIS
    pub const vehicle_replacement_chassis: i32 = 11;
    /// VEHICLE_REPLACEMENT_WHEEL
    pub const vehicle_replacement_wheel: i32 = 12;
    /// VEHICLE_REPLACEMENT_EXHAUST
    pub const vehicle_replacement_exhaust: i32 = 13;
    /// VEHICLE_REPLACEMENT_FRONT_BUMPER
    pub const vehicle_replacement_front_bumper: i32 = 14;
    /// VEHICLE_REPLACEMENT_REAR_BUMPER
    pub const vehicle_replacement_rear_bumper: i32 = 15;
    /// VEHICLE_REPLACEMENT_MISC
    pub const vehicle_replacement_misc: i32 = 16;
}

/// handling.cfg's vehicle handling entries
pub mod handling_ids {
    /// VT_LANDSTAL
    pub const landstal: i32 = 0;
    /// VT_BRAVURA
    pub const bravura: i32 = 1;
    /// VT_BUFFALO
    pub const buffalo: i32 = 2;
    /// VT_LINERUN
    pub const linerun: i32 = 3;
    /// VT_PEREN
    pub const peren: i32 = 4;
    /// VT_SENTINEL
    pub const sentinel: i32 = 5;
    /// VT_DUMPER
    pub const dumper: i32 = 6;
    /// VT_FIRETRUK
    pub const firetruk: i32 = 7;
    /// VT_TRASH
    pub const trash: i32 = 8;
    /// VT_STRETCH
    pub const stretch: i32 = 9;
    /// VT_MANANA
    pub const manana: i32 = 10;
    /// VT_INFERNUS
    pub const infernus: i32 = 11;
    /// VT_VOODOO
    pub const voodoo: i32 = 12;
    /// VT_PONY
    pub const pony: i32 = 13;
    /// VT_MULE
    pub const mule: i32 = 14;
    /// VT_CHEETAH
    pub const cheetah: i32 = 15;
    /// VT_AMBULAN
    pub const ambulan: i32 = 16;
    /// VT_MOONBEAM
    pub const moonbeam: i32 = 17;
    /// VT_ESPERANT
    pub const esperant: i32 = 18;
    /// VT_TAXI
    pub const taxi: i32 = 19;
    /// VT_WASHINGTON
    pub const washington: i32 = 20;
    /// VT_BOBCAT
    pub const bobcat: i32 = 21;
    /// VT_MRWHOOP
    pub const mrwhoop: i32 = 22;
    /// VT_BFINJECT
    pub const bfinject: i32 = 23;
    /// VT_PREMIER
    pub const premier: i32 = 24;
    /// VT_ENFORCER
    pub const enforcer: i32 = 25;
    /// VT_SECURICA
    pub const securica: i32 = 26;
    /// VT_BANSHEE
    pub const banshee: i32 = 27;
    /// VT_BUS
    pub const bus: i32 = 28;
    /// VT_RHINO
    pub const rhino: i32 = 29;
    /// VT_BARRACKS
    pub const barracks: i32 = 30;
    /// VT_HOTKNIFE
    pub const hotknife: i32 = 31;
    /// VT_ARTICT1
    pub const artict1: i32 = 32;
    /// VT_PREVION
    pub const previon: i32 = 33;
    /// VT_COACH
    pub const coach: i32 = 34;
    /// VT_CABBIE
    pub const cabbie: i32 = 35;
    /// VT_STALLION
    pub const stallion: i32 = 36;
    /// VT_RUMPO
    pub const rumpo: i32 = 37;
    /// VT_RCBANDIT
    pub const rcbandit: i32 = 38;
    /// VT_ROMERO
    pub const romero: i32 = 39;
    /// VT_PACKER
    pub const packer: i32 = 40;
    /// VT_MONSTER
    pub const monster: i32 = 41;
    /// VT_ADMIRAL
    pub const admiral: i32 = 42;
    /// VT_TRAM
    pub const tram: i32 = 43;
    /// VT_AIRTRAIN
    pub const airtrain: i32 = 44;
    /// VT_ARTICT2
    pub const artict2: i32 = 45;
    /// VT_TURISMO
    pub const turismo: i32 = 46;
    /// VT_FLATBED
    pub const flatbed: i32 = 47;
    /// VT_YANKEE
    pub const yankee: i32 = 48;
    /// VT_GOLFCART
    pub const golfcart: i32 = 49;
    /// VT_SOLAIR
    pub const solair: i32 = 50;
    /// VT_TOPFUN
    pub const topfun: i32 = 51;
    /// VT_GLENDALE
    pub const glendale: i32 = 52;
    /// VT_OCEANIC
    pub const oceanic: i32 = 53;
    /// VT_PATRIOT
    pub const patriot: i32 = 54;
    /// VT_HERMES
    pub const hermes: i32 = 55;
    /// VT_SABRE
    pub const sabre: i32 = 56;
    /// VT_ZR350
    pub const zr350: i32 = 57;
    /// VT_WALTON
    pub const walton: i32 = 58;
    /// VT_REGINA
    pub const regina: i32 = 59;
    /// VT_COMET
    pub const comet: i32 = 60;
    /// VT_BURRITO
    pub const burrito: i32 = 61;
    /// VT_CAMPER
    pub const camper: i32 = 62;
    /// VT_BAGGAGE
    pub const baggage: i32 = 63;
    /// VT_DOZER
    pub const dozer: i32 = 64;
    /// VT_RANCHER
    pub const rancher: i32 = 65;
    /// VT_FBIRANCHER
    pub const fbirancher: i32 = 66;
    /// VT_VIRGO
    pub const virgo: i32 = 67;
    /// VT_GREENWOOD
    pub const greenwood: i32 = 68;
    /// VT_HOTRING
    pub const hotring: i32 = 69;
    /// VT_SANDKING
    pub const sandking: i32 = 70;
    /// VT_BLISTAC
    pub const blistac: i32 = 71;
    /// VT_BOXVILLE
    pub const boxville: i32 = 72;
    /// VT_BENSON
    pub const benson: i32 = 73;
    /// VT_MESA
    pub const mesa: i32 = 74;
    /// VT_BLOODRA
    pub const bloodra: i32 = 75;
    /// VT_BLOODRB
    pub const bloodrb: i32 = 76;
    /// VT_SUPERGT
    pub const supergt: i32 = 77;
    /// VT_ELEGANT
    pub const elegant: i32 = 78;
    /// VT_JOURNEY
    pub const journey: i32 = 79;
    /// VT_PETROL
    pub const petrol: i32 = 80;
    /// VT_RDTRAIN
    pub const rdtrain: i32 = 81;
    /// VT_NEBULA
    pub const nebula: i32 = 82;
    /// VT_MAJESTIC
    pub const majestic: i32 = 83;
    /// VT_BUCCANEE
    pub const buccanee: i32 = 84;
    /// VT_CEMENT
    pub const cement: i32 = 85;
    /// VT_TOWTRUCK
    pub const towtruck: i32 = 86;
    /// VT_FORTUNE
    pub const fortune: i32 = 87;
    /// VT_CADRONA
    pub const cadrona: i32 = 88;
    /// VT_FBITRUCK
    pub const fbitruck: i32 = 89;
    /// VT_WILLARD
    pub const willard: i32 = 90;
    /// VT_FORKLIFT
    pub const forklift: i32 = 91;
    /// VT_TRACTOR
    pub const tractor: i32 = 92;
    /// VT_COMBINE
    pub const combine: i32 = 93;
    /// VT_FELTZER
    pub const feltzer: i32 = 94;
    /// VT_REMINGTON
    pub const remington: i32 = 95;
    /// VT_SLAMVAN
    pub const slamvan: i32 = 96;
    /// VT_BLADE
    pub const blade: i32 = 97;
    /// VT_FREIGHT
    pub const freight: i32 = 98;
    /// VT_STREAK
    pub const streak: i32 = 99;
    /// VT_VINCENT
    pub const vincent: i32 = 100;
    /// VT_BULLET
    pub const bullet: i32 = 101;
    /// VT_CLOVER
    pub const clover: i32 = 102;
    /// VT_SADLER
    pub const sadler: i32 = 103;
    /// VT_RANGER
    pub const ranger: i32 = 104;
    /// VT_HUSTLER
    pub const hustler: i32 = 105;
    /// VT_INTRUDER
    pub const intruder: i32 = 106;
    /// VT_PRIMO
    pub const primo: i32 = 107;
    /// VT_TAMPA
    pub const tampa: i32 = 108;
    /// VT_SUNRISE
    pub const sunrise: i32 = 109;
    /// VT_MERIT
    pub const merit: i32 = 110;
    /// VT_UTILITY
    pub const utility: i32 = 111;
    /// VT_YOSEMITE
    pub const yosemite: i32 = 112;
    /// VT_WINDSOR
    pub const windsor: i32 = 113;
    /// VT_MONSTER_A
    pub const monster_a: i32 = 114;
    /// VT_MONSTER_B
    pub const monster_b: i32 = 115;
    /// VT_URANUS
    pub const uranus: i32 = 116;
    /// VT_JESTER
    pub const jester: i32 = 117;
    /// VT_SULTAN
    pub const sultan: i32 = 118;
    /// VT_STRATUM
    pub const stratum: i32 = 119;
    /// VT_ELEGY
    pub const elegy: i32 = 120;
    /// VT_TIGER
    pub const tiger: i32 = 121;
    /// VT_FLASH
    pub const flash: i32 = 122;
    /// VT_TAHOMA
    pub const tahoma: i32 = 123;
    /// VT_SAVANNA
    pub const savanna: i32 = 124;
    /// VT_BANDITO
    pub const bandito: i32 = 125;
    /// VT_FREIFLAT
    pub const freiflat: i32 = 126;
    /// VT_STREAKC
    pub const streakc: i32 = 127;
    /// VT_KART
    pub const kart: i32 = 128;
    /// VT_MOWER
    pub const mower: i32 = 129;
    /// VT_DUNE
    pub const dune: i32 = 130;
    /// VT_SWEEPER
    pub const sweeper: i32 = 131;
    /// VT_BROADWAY
    pub const broadway: i32 = 132;
    /// VT_TORNADO
    pub const tornado: i32 = 133;
    /// VT_DFT30
    pub const dft30: i32 = 134;
    /// VT_HUNTLEY
    pub const huntley: i32 = 135;
    /// VT_STAFFORD
    pub const stafford: i32 = 136;
    /// VT_NEWSVAN
    pub const newsvan: i32 = 137;
    /// VT_TUG
    pub const tug: i32 = 138;
    /// VT_PETROTR
    pub const petrotr: i32 = 139;
    /// VT_EMPEROR
    pub const emperor: i32 = 140;
    /// VT_FLOAT
    pub const float_: i32 = 141;
    /// VT_EUROS
    pub const euros: i32 = 142;
    /// VT_HOTDOG
    pub const hotdog: i32 = 143;
    /// VT_CLUB
    pub const club: i32 = 144;
    /// VT_ARTICT3
    pub const artict3: i32 = 145;
    /// VT_RCCAM
    pub const rccam: i32 = 146;
    /// VT_POLICE_SF
    pub const police_sf: i32 = 147;
    /// VT_POLICE_LS
    pub const police_ls: i32 = 148;
    /// VT_POLICE_VG
    pub const police_vg: i32 = 149;
    /// VT_POLRANGER
    pub const polranger: i32 = 150;
    /// VT_PICADOR
    pub const picador: i32 = 151;
    /// VT_SWATVAN
    pub const swatvan: i32 = 152;
    /// VT_ALPHA
    pub const alpha: i32 = 153;
    /// VT_PHEONIX
    pub const pheonix: i32 = 154;
    /// VT_BAGBOXA
    pub const bagboxa: i32 = 155;
    /// VT_BAGBOXB
    pub const bagboxb: i32 = 156;
    /// VT_TUGSTAIR
    pub const tugstair: i32 = 157;
    /// VT_BOXBURG
    pub const boxburg: i32 = 158;
    /// VT_FARMTR1
    pub const farmtr1: i32 = 159;
    /// VT_UTILTR1
    pub const utiltr1: i32 = 160;
    /// VT_ROLLER
    pub const roller: i32 = 161;
    /// VT_BIKE
    pub const bike: i32 = 162;
    /// VT_MOPED
    pub const moped: i32 = 163;
    /// VT_DIRTBIKE
    pub const dirtbike: i32 = 164;
    /// VT_FCR900
    pub const fcr900: i32 = 165;
    /// VT_NRG500
    pub const nrg500: i32 = 166;
    /// VT_HPV1000
    pub const hpv1000: i32 = 167;
    /// VT_BF400
    pub const bf400: i32 = 168;
    /// VT_WAYFARER
    pub const wayfarer: i32 = 169;
    /// VT_QUADBIKE
    pub const quadbike: i32 = 170;
    /// VT_BMX
    pub const bmx: i32 = 171;
    /// VT_CHOPPERBIKE
    pub const chopperbike: i32 = 172;
    /// VT_MTB
    pub const mtb: i32 = 173;
    /// VT_FREEWAY
    pub const freeway: i32 = 174;
    /// VT_PREDATOR
    pub const predator: i32 = 175;
    /// VT_SPEEDER
    pub const speeder: i32 = 176;
    /// VT_REEFER
    pub const reefer: i32 = 177;
    /// VT_RIO
    pub const rio: i32 = 178;
    /// VT_SQUALO
    pub const squalo: i32 = 179;
    /// VT_TROPIC
    pub const tropic: i32 = 180;
    /// VT_COASTGUARD
    pub const coastguard: i32 = 181;
    /// VT_DINGHY
    pub const dinghy: i32 = 182;
    /// VT_MARQUIS
    pub const marquis: i32 = 183;
    /// VT_CUPBOAT
    pub const cupboat: i32 = 184;
    /// VT_LAUNCH
    pub const launch: i32 = 185;
    /// VT_SEAPLANE
    pub const seaplane: i32 = 186;
    /// VT_VORTEX
    pub const vortex: i32 = 187;
    /// VT_RUSTLER
    pub const rustler: i32 = 188;
    /// VT_BEAGLE
    pub const beagle: i32 = 189;
    /// VT_CROPDUST
    pub const cropdust: i32 = 190;
    /// VT_STUNT
    pub const stunt: i32 = 191;
    /// VT_SHAMAL
    pub const shamal: i32 = 192;
    /// VT_HYDRA
    pub const hydra: i32 = 193;
    /// VT_NEVADA
    pub const nevada: i32 = 194;
    /// VT_AT400
    pub const at400: i32 = 195;
    /// VT_ANDROM
    pub const androm: i32 = 196;
    /// VT_DODO
    pub const dodo: i32 = 197;
    /// VT_SPARROW
    pub const sparrow: i32 = 198;
    /// VT_SEASPARROW
    pub const seasparrow: i32 = 199;
    /// VT_MAVERICK
    pub const maverick: i32 = 200;
    /// VT_COASTMAV
    pub const coastmav: i32 = 201;
    /// VT_POLICEMAV
    pub const policemav: i32 = 202;
    /// VT_HUNTER
    pub const hunter: i32 = 203;
    /// VT_LEVIATHN
    pub const leviathn: i32 = 204;
    /// VT_CARGOBOB
    pub const cargobob: i32 = 205;
    /// VT_RAINDANC
    pub const raindanc: i32 = 206;
    /// VT_RCBARON
    pub const rcbaron: i32 = 207;
    /// VT_RCGOBLIN
    pub const rcgoblin: i32 = 208;
    /// VT_RCRAIDER
    pub const rcraider: i32 = 209;
    /// VT_MAX
    pub const max: i32 = 210;
}

/// handling.cfg's handling flags (bits)
pub mod handling_flags {
    /// HF_1GEAR_BOOST
    pub const _1gear_boost: i32 = 1;
    /// HF_2GEAR_BOOST
    pub const _2gear_boost: i32 = 2;
    /// HF_NPC_ANTI_ROLL
    pub const npc_anti_roll: i32 = 4;
    /// HF_NPC_NEUTRAL_HANDLING
    pub const npc_neutral_handling: i32 = 8;
    /// HF_NO_HANDBRAKE
    pub const no_handbrake: i32 = 16;
    /// HF_STEER_REARWHEELS
    pub const steer_rearwheels: i32 = 32;
    /// HF_HANDBRAKE_REARWHEELSTEER
    pub const handbrake_rearwheelsteer: i32 = 64;
    /// HF_ALT_STEERING_OPTION
    pub const alt_steering_option: i32 = 128;
    /// HF_WHEEL_F_NARROW_X2
    pub const wheel_f_narrow_x2: i32 = 256;
    /// HF_WHEEL_F_NARROW
    pub const wheel_f_narrow: i32 = 512;
    /// HF_WHEEL_F_WIDE
    pub const wheel_f_wide: i32 = 1024;
    /// HF_WHEEL_F_WIDE_X2
    pub const wheel_f_wide_x2: i32 = 2048;
    /// HF_WHEEL_R_NARROW_X2
    pub const wheel_r_narrow_x2: i32 = 4096;
    /// HF_WHEEL_R_NARROW
    pub const wheel_r_narrow: i32 = 8192;
    /// HF_WHEEL_R_WIDE
    pub const wheel_r_wide: i32 = 16384;
    /// HF_WHEEL_R_WIDE_X2
    pub const wheel_r_wide_x2: i32 = 32768;
    /// HF_HYDRAULICS_GEOMETRY
    pub const hydraulics_geometry: i32 = 65536;
    /// HF_HYDRAULICS_INSTALLED
    pub const hydraulics_installed: i32 = 131072;
    /// HF_HYDRAULICS_NOT_AVAILABLE
    pub const hydraulics_not_available: i32 = 262144;
    /// HF_NOS_INSTALLED
    pub const nos_installed: i32 = 524288;
    /// HF_OFFROAD_ABILITIES
    pub const offroad_abilities: i32 = 1048576;
    /// HF_OFFROAD_ABILITIES_X2
    pub const offroad_abilities_x2: i32 = 2097152;
    /// HF_HALOGEN_LIGHTS
    pub const halogen_lights: i32 = 4194304;
    /// HF_PROCESS_REARWHEEL_1ST
    pub const process_rearwheel_1st: i32 = 8388608;
    /// HF_USE_TOPSPEED_LIMIT
    pub const use_topspeed_limit: i32 = 16777216;
    /// HF_LOW_RIDER
    pub const low_rider: i32 = 33554432;
    /// HF_STREET_RACER
    pub const street_racer: i32 = 67108864;
    /// HF_SWINGING_CHASSIS
    pub const swinging_chassis: i32 = 268435456;
    /// HF_LAST_AVAILABLE_FLAG
    pub const last_available_flag: i32 = -2147483648;
}

/// handling.cfg's model flags (bits)
pub mod vehicle_model_flags {
    /// MF_IS_VAN
    pub const is_van: i32 = 1;
    /// MF_IS_BUS
    pub const is_bus: i32 = 2;
    /// MF_IS_LOW
    pub const is_low: i32 = 4;
    /// MF_IS_BIG
    pub const is_big: i32 = 8;
    /// MF_REVERSE_BONNET
    pub const reverse_bonnet: i32 = 16;
    /// MF_HANGING_BOOT
    pub const hanging_boot: i32 = 32;
    /// MF_TAILGATE_BOOT
    pub const tailgate_boot: i32 = 64;
    /// MF_NOSWING_BOOT
    pub const noswing_boot: i32 = 128;
    /// MF_NO_DOORS
    pub const no_doors: i32 = 256;
    /// MF_TANDEM_SEATING
    pub const tandem_seating: i32 = 512;
    /// MF_SIT_IN_BOAT
    pub const sit_in_boat: i32 = 1024;
    /// MF_CONVERTIBLE
    pub const convertible: i32 = 2048;
    /// MF_NO_EXHAUST
    pub const no_exhaust: i32 = 4096;
    /// MF_DOUBLE_EXHAUST
    pub const double_exhaust: i32 = 8192;
    /// MF_NO_1STPERSON_LOOKBEHIND
    pub const no_1stperson_lookbehind: i32 = 16384;
    /// MF_FORCE_DOORS_CHECK
    pub const force_doors_check: i32 = 32768;
    /// MF_AXLE_F_NOTILT
    pub const axle_f_notilt: i32 = 65536;
    /// MF_AXLE_F_SOLID
    pub const axle_f_solid: i32 = 131072;
    /// MF_AXLE_F_MCPHERSON
    pub const axle_f_mcpherson: i32 = 262144;
    /// MF_AXLE_F_REVERSETILT
    pub const axle_f_reversetilt: i32 = 524288;
    /// MF_AXLE_R_NOTILT
    pub const axle_r_notilt: i32 = 1048576;
    /// MF_AXLE_R_SOLID
    pub const axle_r_solid: i32 = 2097152;
    /// MF_AXLE_R_MCPHERSON
    pub const axle_r_mcpherson: i32 = 4194304;
    /// MF_AXLE_R_REVERSETILT
    pub const axle_r_reversetilt: i32 = 8388608;
    /// MF_IS_BIKE
    pub const is_bike: i32 = 16777216;
    /// MF_IS_HELI
    pub const is_heli: i32 = 33554432;
    /// MF_IS_PLANE
    pub const is_plane: i32 = 67108864;
    /// MF_IS_BOAT
    pub const is_boat: i32 = 134217728;
    /// MF_NO_PANEL_BOUNCING
    pub const no_panel_bouncing: i32 = 268435456;
    /// MF_DOUBLE_REAR_WHEELS
    pub const double_rear_wheels: i32 = 536870912;
    /// MF_FORCE_GRND_CLEARANCE
    pub const force_grnd_clearance: i32 = 1073741824;
    /// MF_IS_HATCHBACK
    pub const is_hatchback: i32 = -2147483648;
}

/// a vehicle's door lock state
pub mod car_lock_states {
    /// CARLOCK_NONE
    pub const none: i32 = 0;
    /// CARLOCK_UNLOCKED
    pub const unlocked: i32 = 1;
    /// CARLOCK_LOCKED
    pub const locked: i32 = 2;
    /// CARLOCK_LOCKOUT_PLAYER_ONLY
    pub const lockout_player_only: i32 = 3;
    /// CARLOCK_LOCKED_PLAYER_INSIDE
    pub const locked_player_inside: i32 = 4;
    /// CARLOCK_LOCKED_INITIALLY
    pub const locked_initially: i32 = 5;
    /// CARLOCK_FORCE_SHUT_DOORS
    pub const force_shut_doors: i32 = 6;
    /// CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED
    pub const locked_but_can_be_damaged: i32 = 7;
}

/// flying vehicles' flight models
pub mod flight_models {
    /// FLIGHTMODEL_DODO
    pub const dodo: i32 = 0;
    /// FLIGHTMODEL_RCPLANE
    pub const rcplane: i32 = 1;
    /// FLIGHTMODEL_RCHELI
    pub const rcheli: i32 = 2;
    /// FLIGHTMODEL_PLANE
    pub const plane: i32 = 3;
    /// FLIGHTMODEL_PLANE_LOWPOWER
    pub const plane_lowpower: i32 = 4;
    /// FLIGHTMODEL_PLANE_GLIDER
    pub const plane_glider: i32 = 5;
    /// FLIGHTMODEL_HELI
    pub const heli: i32 = 6;
    /// FLIGHTMODEL_HELI2
    pub const heli2: i32 = 7;
    /// FLIGHTMODEL_AUTOGYRO
    pub const autogyro: i32 = 8;
}

/// a wheel's damage state
pub mod wheel_states {
    /// DT_WHEEL_INTACT
    pub const intact: i32 = 0;
    /// DT_WHEEL_BURST
    pub const burst: i32 = 1;
    /// DT_WHEEL_MISSING
    pub const missing: i32 = 2;
}

/// a door's damage state
pub mod door_states {
    /// DT_DOOR_INTACT
    pub const intact: i32 = 0;
    /// DT_DOOR_SWINGING_FREE
    pub const swinging_free: i32 = 1;
    /// DT_DOOR_BASHED
    pub const bashed: i32 = 2;
    /// DT_DOOR_BASHED_AND_SWINGING_FREE
    pub const bashed_and_swinging_free: i32 = 3;
    /// DT_DOOR_MISSING
    pub const missing: i32 = 4;
}

/// a light's damage state
pub mod light_states {
    /// DT_LIGHT_OK
    pub const ok: i32 = 0;
    /// DT_LIGHT_SMASHED
    pub const smashed: i32 = 1;
}

/// a panel's damage state
pub mod panel_states {
    /// DT_PANEL_INTACT
    pub const intact: i32 = 0;
    /// DT_PANEL_BASHED
    pub const bashed: i32 = 1;
    /// DT_PANEL_BASHED2
    pub const bashed2: i32 = 2;
    /// DT_PANEL_MISSING
    pub const missing: i32 = 3;
}

/// a vehicle's wheels, for its damage
pub mod wheels {
    /// FRONT_LEFT_WHEEL
    pub const front_left_wheel: i32 = 0;
    /// REAR_LEFT_WHEEL
    pub const rear_left_wheel: i32 = 1;
    /// FRONT_RIGHT_WHEEL
    pub const front_right_wheel: i32 = 2;
    /// REAR_RIGHT_WHEEL
    pub const rear_right_wheel: i32 = 3;
    /// MAX_WHEELS
    pub const max_wheels: i32 = 4;
}

/// a vehicle's doors, bonnet and boot, for its damage
pub mod doors {
    /// BONNET
    pub const bonnet: i32 = 0;
    /// BOOT
    pub const boot: i32 = 1;
    /// FRONT_LEFT_DOOR
    pub const front_left_door: i32 = 2;
    /// FRONT_RIGHT_DOOR
    pub const front_right_door: i32 = 3;
    /// REAR_LEFT_DOOR
    pub const rear_left_door: i32 = 4;
    /// REAR_RIGHT_DOOR
    pub const rear_right_door: i32 = 5;
    /// MAX_DOORS
    pub const max_doors: i32 = 6;
}

/// a vehicle's panels, for its damage
pub mod panels {
    /// FRONT_LEFT_PANEL
    pub const front_left_panel: i32 = 0;
    /// FRONT_RIGHT_PANEL
    pub const front_right_panel: i32 = 1;
    /// REAR_LEFT_PANEL
    pub const rear_left_panel: i32 = 2;
    /// REAR_RIGHT_PANEL
    pub const rear_right_panel: i32 = 3;
    /// WINDSCREEN_PANEL
    pub const windscreen_panel: i32 = 4;
    /// FRONT_BUMPER
    pub const front_bumper: i32 = 5;
    /// REAR_BUMPER
    pub const rear_bumper: i32 = 6;
    /// MAX_PANELS
    pub const max_panels: i32 = 7;
}

/// a vehicle's lights, for its damage
pub mod lights {
    /// LEFT_HEADLIGHT
    pub const left_headlight: i32 = 0;
    /// RIGHT_HEADLIGHT
    pub const right_headlight: i32 = 1;
    /// LEFT_TAIL_LIGHT
    pub const left_tail_light: i32 = 2;
    /// RIGHT_TAIL_LIGHT
    pub const right_tail_light: i32 = 3;
    /// MAX_LIGHTS
    pub const max_lights: i32 = 4;
}

/// what a car's driver is told to do
pub mod car_missions {
    /// MISSION_NONE
    pub const none: i32 = 0;
    /// MISSION_CRUISE
    pub const cruise: i32 = 1;
    /// MISSION_RAMPLAYER_FARAWAY
    pub const ramplayer_faraway: i32 = 2;
    /// MISSION_RAMPLAYER_CLOSE
    pub const ramplayer_close: i32 = 3;
    /// MISSION_BLOCKPLAYER_FARAWAY
    pub const blockplayer_faraway: i32 = 4;
    /// MISSION_BLOCKPLAYER_CLOSE
    pub const blockplayer_close: i32 = 5;
    /// MISSION_BLOCKPLAYER_HANDBRAKESTOP
    pub const blockplayer_handbrakestop: i32 = 6;
    /// MISSION_WAITFORDELETION
    pub const waitfordeletion: i32 = 7;
    /// MISSION_GOTOCOORDINATES
    pub const gotocoordinates: i32 = 8;
    /// MISSION_GOTOCOORDINATES_STRAIGHTLINE
    pub const gotocoordinates_straightline: i32 = 9;
    /// MISSION_EMERGENCYVEHICLE_STOP
    pub const emergencyvehicle_stop: i32 = 10;
    /// MISSION_STOP_FOREVER
    pub const stop_forever: i32 = 11;
    /// MISSION_GOTOCOORDINATES_ACCURATE
    pub const gotocoordinates_accurate: i32 = 12;
    /// MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE
    pub const gotocoordinates_straightline_accurate: i32 = 13;
    /// MISSION_GOTOCOORDINATES_ASTHECROWSWIMS
    pub const gotocoordinates_asthecrowswims: i32 = 14;
    /// MISSION_RAMCAR_FARAWAY
    pub const ramcar_faraway: i32 = 15;
    /// MISSION_RAMCAR_CLOSE
    pub const ramcar_close: i32 = 16;
    /// MISSION_BLOCKCAR_FARAWAY
    pub const blockcar_faraway: i32 = 17;
    /// MISSION_BLOCKCAR_CLOSE
    pub const blockcar_close: i32 = 18;
    /// MISSION_BLOCKCAR_HANDBRAKESTOP
    pub const blockcar_handbrakestop: i32 = 19;
    /// MISSION_HELI_FLYTOCOORS
    pub const heli_flytocoors: i32 = 20;
    /// MISSION_BOAT_ATTACKPLAYER
    pub const boat_attackplayer: i32 = 21;
    /// MISSION_PLANE_FLYTOCOORS
    pub const plane_flytocoors: i32 = 22;
    /// MISSION_HELI_ATTACK_PLAYER
    pub const heli_attack_player: i32 = 23;
    /// MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1
    pub const slowly_drive_towards_player_1: i32 = 24;
    /// MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2
    pub const slowly_drive_towards_player_2: i32 = 25;
    /// MISSION_BLOCKPLAYER_FORWARDANDBACK
    pub const blockplayer_forwardandback: i32 = 26;
    /// MISSION_PROTECTION_REAR
    pub const protection_rear: i32 = 27;
    /// MISSION_PROTECTION_FRONT
    pub const protection_front: i32 = 28;
    /// MISSION_ESCORT_LEFT
    pub const escort_left: i32 = 29;
    /// MISSION_ESCORT_RIGHT
    pub const escort_right: i32 = 30;
    /// MISSION_ESCORT_REAR
    pub const escort_rear: i32 = 31;
    /// MISSION_ESCORT_FRONT
    pub const escort_front: i32 = 32;
    /// MISSION_GOTOCOORDINATES_RACING
    pub const gotocoordinates_racing: i32 = 33;
    /// MISSION_FOLLOW_RECORDED_PATH
    pub const follow_recorded_path: i32 = 34;
    /// MISSION_PLANE_ATTACK_PLAYER
    pub const plane_attack_player: i32 = 35;
    /// MISSION_PLANE_FLYINDIRECTION
    pub const plane_flyindirection: i32 = 36;
    /// MISSION_PLANE_FOLLOW_ENTITY
    pub const plane_follow_entity: i32 = 37;
    /// MISSION_HELI_FLYINDIRECTION
    pub const heli_flyindirection: i32 = 38;
    /// MISSION_HELI_FOLLOW_ENTITY
    pub const heli_follow_entity: i32 = 39;
    /// MISSION_HELI_POLICE_BEHAVIOUR
    pub const heli_police_behaviour: i32 = 40;
    /// MISSION_HELI_NEWS_BEHAVIOUR
    pub const heli_news_behaviour: i32 = 41;
    /// MISSION_HELI_FLY_AWAY_FROM_PLAYER
    pub const heli_fly_away_from_player: i32 = 42;
    /// MISSION_APPROACHPLAYER_FARAWAY
    pub const approachplayer_faraway: i32 = 43;
    /// MISSION_APPROACHPLAYER_CLOSE
    pub const approachplayer_close: i32 = 44;
    /// MISSION_PARK_PERPENDICULAR
    pub const park_perpendicular: i32 = 45;
    /// MISSION_PARK_PARALLEL
    pub const park_parallel: i32 = 46;
    /// MISSION_HELI_LAND
    pub const heli_land: i32 = 47;
    /// MISSION_HELI_LAND_TOUCHING_DOWN
    pub const heli_land_touching_down: i32 = 48;
    /// MISSION_PARK_PERPENDICULAR_2
    pub const park_perpendicular_2: i32 = 49;
    /// MISSION_PARK_PARALLEL_2
    pub const park_parallel_2: i32 = 50;
    /// MISSION_HELI_KEEP_ENTITY_IN_VIEW
    pub const heli_keep_entity_in_view: i32 = 51;
    /// MISSION_FOLLOWCAR_FARAWAY
    pub const followcar_faraway: i32 = 52;
    /// MISSION_FOLLOWCAR_CLOSE
    pub const followcar_close: i32 = 53;
    /// MISSION_KILLPED_FARAWAY
    pub const killped_faraway: i32 = 54;
    /// MISSION_KILLPED_CLOSE
    pub const killped_close: i32 = 55;
    /// MISSION_HELI_ATTACK_PLAYER_FLY_AWAY
    pub const heli_attack_player_fly_away: i32 = 56;
    /// MISSION_PLANE_CRASH_AND_BURN
    pub const plane_crash_and_burn: i32 = 57;
    /// MISSION_HELI_CRASH_AND_BURN
    pub const heli_crash_and_burn: i32 = 58;
    /// MISSION_PLANE_ATTACK_PLAYER_POLICE
    pub const plane_attack_player_police: i32 = 59;
    /// MISSION_DO_DRIVEBY_CLOSE
    pub const do_driveby_close: i32 = 60;
    /// MISSION_DO_DRIVEBY_FARAWAY
    pub const do_driveby_faraway: i32 = 61;
    /// MISSION_PLANE_DOG_FIGHT_ENTITY
    pub const plane_dog_fight_entity: i32 = 62;
    /// MISSION_PLANE_DOG_FIGHT_PLAYER
    pub const plane_dog_fight_player: i32 = 63;
    /// MISSION_BOAT_CIRCLEPLAYER
    pub const boat_circleplayer: i32 = 64;
    /// MISSION_ESCORT_LEFT_FARAWAY
    pub const escort_left_faraway: i32 = 65;
    /// MISSION_ESCORT_RIGHT_FARAWAY
    pub const escort_right_faraway: i32 = 66;
    /// MISSION_ESCORT_REAR_FARAWAY
    pub const escort_rear_faraway: i32 = 67;
    /// MISSION_ESCORT_FRONT_FARAWAY
    pub const escort_front_faraway: i32 = 68;
}

/// how a car's driver drives
pub mod driving_modes {
    /// DRIVINGMODE_STOPFORCARS
    pub const stopforcars: i32 = 0;
    /// DRIVINGMODE_SLOWDOWNFORCARS
    pub const slowdownforcars: i32 = 1;
    /// DRIVINGMODE_AVOIDCARS
    pub const avoidcars: i32 = 2;
    /// DRIVINGMODE_PLOUGHTHROUGH
    pub const ploughthrough: i32 = 3;
    /// DRIVINGMODE_STOPFORCARS_IGNORELIGHTS
    pub const stopforcars_ignorelights: i32 = 4;
    /// DRIVINGMODE_AVOIDCARS_OBEYLIGHTS
    pub const avoidcars_obeylights: i32 = 5;
    /// DRIVINGMODE_AVOIDCARS_STOPFORPEDS_OBEYLIGHTS
    pub const avoidcars_stopforpeds_obeylights: i32 = 6;
}

/// a car driver's short actions (wait, reverse, turn...)
pub mod temp_actions {
    /// TEMPACT_NONE
    pub const none: i32 = 0;
    /// TEMPACT_WAIT
    pub const wait: i32 = 1;
    /// TEMPACT_EMPTYTOBEREUSED
    pub const emptytobereused: i32 = 2;
    /// TEMPACT_REVERSE
    pub const reverse: i32 = 3;
    /// TEMPACT_HANDBRAKETURNLEFT
    pub const handbraketurnleft: i32 = 4;
    /// TEMPACT_HANDBRAKETURNRIGHT
    pub const handbraketurnright: i32 = 5;
    /// TEMPACT_HANDBRAKESTRAIGHT
    pub const handbrakestraight: i32 = 6;
    /// TEMPACT_TURNLEFT
    pub const turnleft: i32 = 7;
    /// TEMPACT_TURNRIGHT
    pub const turnright: i32 = 8;
    /// TEMPACT_GOFORWARD
    pub const goforward: i32 = 9;
    /// TEMPACT_SWIRVELEFT
    pub const swirveleft: i32 = 10;
    /// TEMPACT_SWIRVERIGHT
    pub const swirveright: i32 = 11;
    /// TEMPACT_STUCKINTRAFFIC
    pub const stuckintraffic: i32 = 12;
    /// TEMPACT_REVERSE_LEFT
    pub const reverse_left: i32 = 13;
    /// TEMPACT_REVERSE_RIGHT
    pub const reverse_right: i32 = 14;
    /// TEMPACT_PLANE_FLY_UP
    pub const plane_fly_up: i32 = 15;
    /// TEMPACT_PLANE_FLY_STRAIGHT
    pub const plane_fly_straight: i32 = 16;
    /// TEMPACT_PLANE_SHARP_LEFT
    pub const plane_sharp_left: i32 = 17;
    /// TEMPACT_PLANE_SHARP_RIGHT
    pub const plane_sharp_right: i32 = 18;
    /// TEMPACT_HEADON_COLLISION
    pub const headon_collision: i32 = 19;
    /// TEMPACT_SWIRVELEFT_STOP
    pub const swirveleft_stop: i32 = 20;
    /// TEMPACT_SWIRVERIGHT_STOP
    pub const swirveright_stop: i32 = 21;
    /// TEMPACT_REVERSE_STRAIGHT
    pub const reverse_straight: i32 = 22;
    /// TEMPACT_BOOST_USE_STEERING_ANGLE
    pub const boost_use_steering_angle: i32 = 23;
    /// TEMPACT_BRAKE
    pub const brake: i32 = 24;
}

/// a car model's frames
pub mod car_nodes {
    /// CAR_NULL
    pub const null_: i32 = 0;
    /// CAR_CHASSIS
    pub const chassis: i32 = 1;
    /// CAR_WHEEL_RF
    pub const wheel_rf: i32 = 2;
    /// CAR_WHEEL_RM
    pub const wheel_rm: i32 = 3;
    /// CAR_WHEEL_RR
    pub const wheel_rr: i32 = 4;
    /// CAR_WHEEL_LF
    pub const wheel_lf: i32 = 5;
    /// CAR_WHEEL_LM
    pub const wheel_lm: i32 = 6;
    /// CAR_WHEEL_LR
    pub const wheel_lr: i32 = 7;
    /// CAR_DOOR_RF
    pub const door_rf: i32 = 8;
    /// CAR_DOOR_RR
    pub const door_rr: i32 = 9;
    /// CAR_DOOR_LF
    pub const door_lf: i32 = 10;
    /// CAR_DOOR_LR
    pub const door_lr: i32 = 11;
    /// CAR_BUMPFRONT
    pub const bumpfront: i32 = 12;
    /// CAR_BUMPREAR
    pub const bumprear: i32 = 13;
    /// CAR_WING_RF
    pub const wing_rf: i32 = 14;
    /// CAR_WING_LF
    pub const wing_lf: i32 = 15;
    /// CAR_BONNET
    pub const bonnet: i32 = 16;
    /// CAR_BOOT
    pub const boot: i32 = 17;
    /// CAR_WINDSCREEN
    pub const windscreen: i32 = 18;
    /// CAR_EXHAUST
    pub const exhaust: i32 = 19;
    /// CAR_MISC_A
    pub const misc_a: i32 = 20;
    /// CAR_MISC_B
    pub const misc_b: i32 = 21;
    /// CAR_MISC_C
    pub const misc_c: i32 = 22;
    /// CAR_MISC_D
    pub const misc_d: i32 = 23;
    /// CAR_MISC_E
    pub const misc_e: i32 = 24;
    /// MAX_CAR_NODES
    pub const max_car_nodes: i32 = 25;
}

/// a bike model's frames
pub mod bike_nodes {
    /// BIKE_NULL
    pub const null_: i32 = 0;
    /// BIKE_CHASSIS
    pub const chassis: i32 = 1;
    /// BIKE_FORKS
    pub const forks: i32 = 2;
    /// BIKE_SWINGARM
    pub const swingarm: i32 = 3;
    /// BIKE_WHEEL_F
    pub const wheel_f: i32 = 4;
    /// BIKE_WHEEL_R
    pub const wheel_r: i32 = 5;
    /// BIKE_MUDGUARD_F
    pub const mudguard_f: i32 = 6;
    /// BIKE_HANDLEBARS
    pub const handlebars: i32 = 7;
    /// BIKE_MISC_A
    pub const misc_a: i32 = 8;
    /// BIKE_MISC_B
    pub const misc_b: i32 = 9;
    /// MAX_BIKE_NODES
    pub const max_bike_nodes: i32 = 10;
}

/// a plane model's frames
pub mod plane_nodes {
    /// PLANE_NULL
    pub const null_: i32 = 11;
    /// PLANE_STATIC_PROP
    pub const static_prop: i32 = 12;
    /// PLANE_MOVING_PROP
    pub const moving_prop: i32 = 13;
    /// PLANE_STATIC_PROP2
    pub const static_prop2: i32 = 14;
    /// PLANE_MOVING_PROP2
    pub const moving_prop2: i32 = 15;
    /// PLANE_RUDDER
    pub const rudder: i32 = 16;
    /// PLANE_ELEVATOR_L
    pub const elevator_l: i32 = 17;
    /// PLANE_ELEVATOR_R
    pub const elevator_r: i32 = 18;
    /// PLANE_AILERON_L
    pub const aileron_l: i32 = 19;
    /// PLANE_AILERON_R
    pub const aileron_r: i32 = 20;
    /// PLANE_GEAR_L
    pub const gear_l: i32 = 21;
    /// PLANE_GEAR_R
    pub const gear_r: i32 = 22;
    /// PLANE_MISC_A
    pub const misc_a: i32 = 23;
    /// PLANE_MISC_B
    pub const misc_b: i32 = 24;
    /// MAX_PLANE_NODES
    pub const max_plane_nodes: i32 = 25;
}

/// a train model's frames
pub mod train_nodes {
    /// TRAIN_NULL
    pub const null_: i32 = 0;
    /// TRAIN_DOORLHS
    pub const doorlhs: i32 = 1;
    /// TRAIN_DOORRHS
    pub const doorrhs: i32 = 2;
    /// TRAIN_WHEEL_RF1
    pub const wheel_rf1: i32 = 3;
    /// TRAIN_WHEEL_RF2
    pub const wheel_rf2: i32 = 4;
    /// TRAIN_WHEEL_RF3
    pub const wheel_rf3: i32 = 5;
    /// TRAIN_WHEEL_RR1
    pub const wheel_rr1: i32 = 6;
    /// TRAIN_WHEEL_RR2
    pub const wheel_rr2: i32 = 7;
    /// TRAIN_WHEEL_RR3
    pub const wheel_rr3: i32 = 8;
    /// TRAIN_WHEEL_LF1
    pub const wheel_lf1: i32 = 9;
    /// TRAIN_WHEEL_LF2
    pub const wheel_lf2: i32 = 10;
    /// TRAIN_WHEEL_LF3
    pub const wheel_lf3: i32 = 11;
    /// TRAIN_WHEEL_LR1
    pub const wheel_lr1: i32 = 12;
    /// TRAIN_WHEEL_LR2
    pub const wheel_lr2: i32 = 13;
    /// TRAIN_WHEEL_LR3
    pub const wheel_lr3: i32 = 14;
    /// TRAIN_BOGIE_FRONT
    pub const bogie_front: i32 = 15;
    /// TRAIN_BOGIE_REAR
    pub const bogie_rear: i32 = 16;
    /// MAX_TRAIN_NODES
    pub const max_train_nodes: i32 = 17;
}

/// a ped model's frames
pub mod ped_nodes {
    /// PED_NULL
    pub const null_: i32 = 0;
    /// PED_TORSO
    pub const torso: i32 = 1;
    /// PED_HEAD
    pub const head: i32 = 2;
    /// PED_UPPERARML
    pub const upperarml: i32 = 3;
    /// PED_UPPERARMR
    pub const upperarmr: i32 = 4;
    /// PED_HANDL
    pub const handl: i32 = 5;
    /// PED_HANDR
    pub const handr: i32 = 6;
    /// PED_UPPERLEGL
    pub const upperlegl: i32 = 7;
    /// PED_UPPERLEGR
    pub const upperlegr: i32 = 8;
    /// PED_FOOTL
    pub const footl: i32 = 9;
    /// PED_FOOTR
    pub const footr: i32 = 10;
    /// PED_KNEER
    pub const kneer: i32 = 11;
    /// PED_KNEEL
    pub const kneel: i32 = 12;
    /// PED_LOWERARML
    pub const lowerarml: i32 = 13;
    /// PED_LOWERARMR
    pub const lowerarmr: i32 = 14;
    /// PED_UPPERCLAVICLEL
    pub const upperclaviclel: i32 = 15;
    /// PED_UPPERCLAVICLER
    pub const upperclavicler: i32 = 16;
    /// PED_NECK
    pub const neck: i32 = 17;
    /// PED_JAW
    pub const jaw: i32 = 18;
    /// MAX_PED_NODES
    pub const max_ped_nodes: i32 = 19;
}

/// weather types
pub mod weather_types {
    /// WEATHER_EXTRASUNNY_LA
    pub const extrasunny_la: i32 = 0;
    /// WEATHER_SUNNY_LA
    pub const sunny_la: i32 = 1;
    /// WEATHER_EXTRASUNNY_SMOG_LA
    pub const extrasunny_smog_la: i32 = 2;
    /// WEATHER_SUNNY_SMOG_LA
    pub const sunny_smog_la: i32 = 3;
    /// WEATHER_CLOUDY_LA
    pub const cloudy_la: i32 = 4;
    /// WEATHER_SUNNY_SF
    pub const sunny_sf: i32 = 5;
    /// WEATHER_EXTRASUNNY_SF
    pub const extrasunny_sf: i32 = 6;
    /// WEATHER_CLOUDY_SF
    pub const cloudy_sf: i32 = 7;
    /// WEATHER_RAINY_SF
    pub const rainy_sf: i32 = 8;
    /// WEATHER_FOGGY_SF
    pub const foggy_sf: i32 = 9;
    /// WEATHER_SUNNY_VEGAS
    pub const sunny_vegas: i32 = 10;
    /// WEATHER_EXTRASUNNY_VEGAS
    pub const extrasunny_vegas: i32 = 11;
    /// WEATHER_CLOUDY_VEGAS
    pub const cloudy_vegas: i32 = 12;
    /// WEATHER_EXTRASUNNY_COUNTRYSIDE
    pub const extrasunny_countryside: i32 = 13;
    /// WEATHER_SUNNY_COUNTRYSIDE
    pub const sunny_countryside: i32 = 14;
    /// WEATHER_CLOUDY_COUNTRYSIDE
    pub const cloudy_countryside: i32 = 15;
    /// WEATHER_RAINY_COUNTRYSIDE
    pub const rainy_countryside: i32 = 16;
    /// WEATHER_EXTRASUNNY_DESERT
    pub const extrasunny_desert: i32 = 17;
    /// WEATHER_SUNNY_DESERT
    pub const sunny_desert: i32 = 18;
    /// WEATHER_SANDSTORM_DESERT
    pub const sandstorm_desert: i32 = 19;
    /// WEATHER_UNDERWATER
    pub const underwater: i32 = 20;
    /// WEATHER_EXTRACOLOURS_1
    pub const extracolours_1: i32 = 21;
    /// WEATHER_EXTRACOLOURS_2
    pub const extracolours_2: i32 = 22;
    /// WEATHER_LAST
    pub const last: i32 = 23;
}

/// the map's weather regions
pub mod weather_regions {
    /// WEATHERREGION_DEFAULT
    pub const default_: i32 = 0;
    /// WEATHERREGION_LA
    pub const la: i32 = 1;
    /// WEATHERREGION_SF
    pub const sf: i32 = 2;
    /// WEATHERREGION_VEGAS
    pub const vegas: i32 = 3;
    /// WEATHERREGION_DESERT
    pub const desert: i32 = 4;
}

/// kinds of pickup
pub mod pickup_types {
    /// PICKUP_NONE
    pub const none: i32 = 0;
    /// PICKUP_IN_SHOP
    pub const in_shop: i32 = 1;
    /// PICKUP_ON_STREET
    pub const on_street: i32 = 2;
    /// PICKUP_ONCE
    pub const once: i32 = 3;
    /// PICKUP_ONCE_TIMEOUT
    pub const once_timeout: i32 = 4;
    /// PICKUP_ONCE_TIMEOUT_SLOW
    pub const once_timeout_slow: i32 = 5;
    /// PICKUP_COLLECTABLE1
    pub const collectable1: i32 = 6;
    /// PICKUP_IN_SHOP_OUT_OF_STOCK
    pub const in_shop_out_of_stock: i32 = 7;
    /// PICKUP_MONEY
    pub const money: i32 = 8;
    /// PICKUP_MINE_INACTIVE
    pub const mine_inactive: i32 = 9;
    /// PICKUP_MINE_ARMED
    pub const mine_armed: i32 = 10;
    /// PICKUP_NAUTICAL_MINE_INACTIVE
    pub const nautical_mine_inactive: i32 = 11;
    /// PICKUP_NAUTICAL_MINE_ARMED
    pub const nautical_mine_armed: i32 = 12;
    /// PICKUP_FLOATINGPACKAGE
    pub const floatingpackage: i32 = 13;
    /// PICKUP_FLOATINGPACKAGE_FLOATING
    pub const floatingpackage_floating: i32 = 14;
    /// PICKUP_ON_STREET_SLOW
    pub const on_street_slow: i32 = 15;
    /// PICKUP_ASSET_REVENUE
    pub const asset_revenue: i32 = 16;
    /// PICKUP_PROPERTY_LOCKED
    pub const property_locked: i32 = 17;
    /// PICKUP_PROPERTY_FORSALE
    pub const property_forsale: i32 = 18;
    /// PICKUP_MONEY_DOESNTDISAPPEAR
    pub const money_doesntdisappear: i32 = 19;
    /// PICKUP_SNAPSHOT
    pub const snapshot: i32 = 20;
    /// PICKUP_2P
    pub const _2p: i32 = 21;
    /// PICKUP_ONCE_FOR_MISSION
    pub const once_for_mission: i32 = 22;
}

/// the map's levels (cities)
pub mod levels {
    /// LEVEL_GENERIC
    pub const generic: i32 = 0;
    /// LEVEL_LOSANGELES
    pub const losangeles: i32 = 1;
    /// LEVEL_SANFRANCISCO
    pub const sanfrancisco: i32 = 2;
    /// LEVEL_LASVEGAS
    pub const lasvegas: i32 = 3;
    /// MAX_LEVELS
    pub const max_levels: i32 = 4;
}

/// the interiors' areas (the main map is 0)
pub mod areas {
    /// AREA_MAIN_MAP
    pub const main_map: i32 = 0;
    /// AREA_HOTEL
    pub const hotel: i32 = 1;
    /// AREA_MANSION
    pub const mansion: i32 = 2;
    /// AREA_BANK
    pub const bank: i32 = 3;
    /// AREA_MALL
    pub const mall: i32 = 4;
    /// AREA_STRIP_CLUB
    pub const strip_club: i32 = 5;
    /// AREA_LAWYERS
    pub const lawyers: i32 = 6;
    /// AREA_COFFEE_SHOP
    pub const coffee_shop: i32 = 7;
    /// AREA_CONCERT_HALL
    pub const concert_hall: i32 = 8;
    /// AREA_STUDIO
    pub const studio: i32 = 9;
    /// AREA_RIFLE_RANGE
    pub const rifle_range: i32 = 10;
    /// AREA_BIKER_BAR
    pub const biker_bar: i32 = 11;
    /// AREA_POLICE_STATION
    pub const police_station: i32 = 12;
    /// AREA_EVERYWHERE
    pub const everywhere: i32 = 13;
    /// AREA_DIRT
    pub const dirt: i32 = 14;
    /// AREA_BLOOD
    pub const blood: i32 = 15;
    /// AREA_OVALRING
    pub const ovalring: i32 = 16;
    /// AREA_MALIBU_CLUB
    pub const malibu_club: i32 = 17;
    /// AREA_PRINT_WORKS
    pub const print_works: i32 = 18;
    /// MAX_VISIBLE_AREAS
    pub const max_visible_areas: i32 = 19;
}

/// kinds of map zone
pub mod zone_types {
    /// ZONE_NAVIGATION
    pub const navigation: i32 = 0;
    /// ZONE_LOCAL_NAVIGATION
    pub const local_navigation: i32 = 1;
    /// ZONE_INFORMATION
    pub const information: i32 = 2;
    /// ZONE_MAP
    pub const map: i32 = 3;
}

/// ped races for the population
pub mod pop_races {
    /// POPRACE_NONE
    pub const none: i32 = 0;
    /// POPRACE_B
    pub const b: i32 = 1;
    /// POPRACE_W
    pub const w: i32 = 2;
    /// POPRACE_WB
    pub const wb: i32 = 3;
    /// POPRACE_O
    pub const o: i32 = 4;
    /// POPRACE_OB
    pub const ob: i32 = 5;
    /// POPRACE_OW
    pub const ow: i32 = 6;
    /// POPRACE_OWB
    pub const owb: i32 = 7;
    /// POPRACE_H
    pub const h: i32 = 8;
    /// POPRACE_HB
    pub const hb: i32 = 9;
    /// POPRACE_HW
    pub const hw: i32 = 10;
    /// POPRACE_HWB
    pub const hwb: i32 = 11;
    /// POPRACE_HO
    pub const ho: i32 = 12;
    /// POPRACE_HOB
    pub const hob: i32 = 13;
    /// POPRACE_HOW
    pub const how: i32 = 14;
    /// POPRACE_HOWB
    pub const howb: i32 = 15;
}

/// population zone types
pub mod pop_zones {
    /// POPCYCLE_ZONE_BUSINESS
    pub const business: i32 = 0;
    /// POPCYCLE_ZONE_DESERT
    pub const desert: i32 = 1;
    /// POPCYCLE_ZONE_ENTERTAINMENT
    pub const entertainment: i32 = 2;
    /// POPCYCLE_ZONE_COUNTRYSIDE
    pub const countryside: i32 = 3;
    /// POPCYCLE_ZONE_RESIDENTIAL_RICH
    pub const residential_rich: i32 = 4;
    /// POPCYCLE_ZONE_RESIDENTIAL_AVERAGE
    pub const residential_average: i32 = 5;
    /// POPCYCLE_ZONE_RESIDENTIAL_POOR
    pub const residential_poor: i32 = 6;
    /// POPCYCLE_ZONE_GANGLAND
    pub const gangland: i32 = 7;
    /// POPCYCLE_ZONE_BEACH
    pub const beach: i32 = 8;
    /// POPCYCLE_ZONE_SHOPPING
    pub const shopping: i32 = 9;
    /// POPCYCLE_ZONE_PARK
    pub const park: i32 = 10;
    /// POPCYCLE_ZONE_INDUSTRY
    pub const industry: i32 = 11;
    /// POPCYCLE_ZONE_ENTERTAINMENT_BUSY
    pub const entertainment_busy: i32 = 12;
    /// POPCYCLE_ZONE_SHOPPING_BUSY
    pub const shopping_busy: i32 = 13;
    /// POPCYCLE_ZONE_SHOPPING_POSH
    pub const shopping_posh: i32 = 14;
    /// POPCYCLE_ZONE_RESIDENTIAL_RICH_SECLUDED
    pub const residential_rich_secluded: i32 = 15;
    /// POPCYCLE_ZONE_AIRPORT
    pub const airport: i32 = 16;
    /// POPCYCLE_ZONE_GOLF_CLUB
    pub const golf_club: i32 = 17;
    /// POPCYCLE_ZONE_OUT_OF_TOWN_FACTORY
    pub const out_of_town_factory: i32 = 18;
    /// POPCYCLE_ZONE_AIRPORT_RUNWAY
    pub const airport_runway: i32 = 19;
    /// POPCYCLE_ZONETYPES
    pub const popcycle_zonetypes: i32 = 20;
}

/// population groups
pub mod pop_groups {
    /// POPCYCLE_GROUP_WORKERS
    pub const workers: i32 = 0;
    /// POPCYCLE_GROUP_BUSINESS
    pub const business: i32 = 1;
    /// POPCYCLE_GROUP_CLUBBERS
    pub const clubbers: i32 = 2;
    /// POPCYCLE_GROUP_FARMERS
    pub const farmers: i32 = 3;
    /// POPCYCLE_GROUP_BEACHFOLK
    pub const beachfolk: i32 = 4;
    /// POPCYCLE_GROUP_PARKFOLK
    pub const parkfolk: i32 = 5;
    /// POPCYCLE_GROUP_CASUAL_RICH
    pub const casual_rich: i32 = 6;
    /// POPCYCLE_GROUP_CASUAL_AVERAGE
    pub const casual_average: i32 = 7;
    /// POPCYCLE_GROUP_CASUAL_POOR
    pub const casual_poor: i32 = 8;
    /// POPCYCLE_GROUP_PROSTITUTES
    pub const prostitutes: i32 = 9;
    /// POPCYCLE_GROUP_CRIMINALS
    pub const criminals: i32 = 10;
    /// POPCYCLE_GROUP_GOLFERS
    pub const golfers: i32 = 11;
    /// POPCYCLE_GROUP_SERVANTS
    pub const servants: i32 = 12;
    /// POPCYCLE_GROUP_AIRCREW
    pub const aircrew: i32 = 13;
    /// POPCYCLE_GROUP_ENTERTAINERS
    pub const entertainers: i32 = 14;
    /// POPCYCLE_GROUP_OUT_OF_TOWN_FACTORY_WORKERS
    pub const out_of_town_factory_workers: i32 = 15;
    /// POPCYCLE_GROUP_DESERT_FOLK
    pub const desert_folk: i32 = 16;
    /// POPCYCLE_GROUP_AIRCREW_RUNWAY
    pub const aircrew_runway: i32 = 17;
    /// POPCYCLE_TYPEGROUPS
    pub const popcycle_typegroups: i32 = 18;
}

/// kinds of interior
pub mod interior_types {
    /// IT_SHOP
    pub const shop: i32 = 0;
    /// IT_OFFICE
    pub const office: i32 = 1;
    /// IT_LOUNGE
    pub const lounge: i32 = 2;
    /// IT_BEDROOM
    pub const bedroom: i32 = 3;
    /// IT_KITCHEN
    pub const kitchen: i32 = 4;
    /// IT_BATHROOM
    pub const bathroom: i32 = 5;
    /// IT_OFFLICENSE
    pub const offlicense: i32 = 6;
    /// IT_HOTELROOM
    pub const hotelroom: i32 = 7;
    /// IT_MISC
    pub const misc: i32 = 8;
    /// MAX_NUM_INTERIOR_TYPES
    pub const max_num_interior_types: i32 = 9;
    /// IT_TESTROOM
    pub const testroom: i32 = 99;
}

/// crimes the police respond to
pub mod crime_types {
    /// CRIME_NONE
    pub const none: i32 = 0;
    /// CRIME_POSSESSION_GUN
    pub const possession_gun: i32 = 1;
    /// CRIME_HIT_PED
    pub const hit_ped: i32 = 2;
    /// CRIME_HIT_COP
    pub const hit_cop: i32 = 3;
    /// CRIME_SHOOT_PED
    pub const shoot_ped: i32 = 4;
    /// CRIME_SHOOT_COP
    pub const shoot_cop: i32 = 5;
    /// CRIME_STEAL_CAR
    pub const steal_car: i32 = 6;
    /// CRIME_RUN_REDLIGHT
    pub const run_redlight: i32 = 7;
    /// CRIME_RECKLESS_DRIVING
    pub const reckless_driving: i32 = 8;
    /// CRIME_SPEEDING
    pub const speeding: i32 = 9;
    /// CRIME_RUNOVER_PED
    pub const runover_ped: i32 = 10;
    /// CRIME_RUNOVER_COP
    pub const runover_cop: i32 = 11;
    /// CRIME_DESTROY_HELI
    pub const destroy_heli: i32 = 12;
    /// CRIME_PED_SET_ON_FIRE
    pub const ped_set_on_fire: i32 = 13;
    /// CRIME_COP_SET_ON_FIRE
    pub const cop_set_on_fire: i32 = 14;
    /// CRIME_CAR_SET_ON_FIRE
    pub const car_set_on_fire: i32 = 15;
    /// CRIME_DESTROY_PLANE
    pub const destroy_plane: i32 = 16;
    /// CRIME_CAUSE_EXPLOSION
    pub const cause_explosion: i32 = 17;
    /// CRIME_STAB_PED
    pub const stab_ped: i32 = 18;
    /// CRIME_STAB_COP
    pub const stab_cop: i32 = 19;
    /// CRIME_DESTROY_VEHICLE
    pub const destroy_vehicle: i32 = 20;
    /// CRIME_DAMAGE_TO_PROPERTY
    pub const damage_to_property: i32 = 21;
    /// CRIME_TARGET_COP
    pub const target_cop: i32 = 22;
    /// MAX_CRIMES
    pub const max_crimes: i32 = 23;
}

/// wanted levels
pub mod wanted_levels {
    /// WANTED_CLEAN
    pub const clean: i32 = 0;
    /// WANTED_LEVEL1
    pub const level1: i32 = 1;
    /// WANTED_LEVEL2
    pub const level2: i32 = 2;
    /// WANTED_LEVEL3
    pub const level3: i32 = 3;
    /// WANTED_LEVEL4
    pub const level4: i32 = 4;
    /// WANTED_LEVEL5
    pub const level5: i32 = 5;
    /// WANTED_LEVEL6
    pub const level6: i32 = 6;
}

/// radio stations
pub mod radio_stations {
    /// RS_POLICE_BAND
    pub const police_band: i32 = 0;
    /// RS_CLASSIC_HIP_HOP
    pub const classic_hip_hop: i32 = 1;
    /// RS_COUNTRY
    pub const country: i32 = 2;
    /// RS_CLASSIC_ROCK
    pub const classic_rock: i32 = 3;
    /// RS_DISCO_FUNK_SOUL
    pub const disco_funk_soul: i32 = 4;
    /// RS_HOUSE_CLASSICS
    pub const house_classics: i32 = 5;
    /// RS_MODERN_HIP_HOP
    pub const modern_hip_hop: i32 = 6;
    /// RS_MODERN_ROCK
    pub const modern_rock: i32 = 7;
    /// RS_NEW_JACK_SWING
    pub const new_jack_swing: i32 = 8;
    /// RS_REGGAE
    pub const reggae: i32 = 9;
    /// RS_RARE_GROOVE
    pub const rare_groove: i32 = 10;
    /// RS_TALK
    pub const talk: i32 = 11;
    /// RS_MP3
    pub const mp3: i32 = 12;
    /// RS_OFF
    pub const off: i32 = 13;
    /// NUM_RADIO_STATIONS
    pub const num_radio_stations: i32 = 14;
}

/// kinds of garage
pub mod garage_types {
    /// GARAGE_NONE
    pub const none: i32 = 0;
    /// GARAGE_MISSION
    pub const mission: i32 = 1;
    /// GARAGE_BOMBSHOP1
    pub const bombshop1: i32 = 2;
    /// GARAGE_BOMBSHOP2
    pub const bombshop2: i32 = 3;
    /// GARAGE_BOMBSHOP3
    pub const bombshop3: i32 = 4;
    /// GARAGE_RESPRAY
    pub const respray: i32 = 5;
    /// GARAGE_COLLECTORSITEMS
    pub const collectorsitems: i32 = 6;
    /// GARAGE_COLLECTSPECIFICCARS
    pub const collectspecificcars: i32 = 7;
    /// GARAGE_COLLECTCARS_1
    pub const collectcars_1: i32 = 8;
    /// GARAGE_COLLECTCARS_2
    pub const collectcars_2: i32 = 9;
    /// GARAGE_COLLECTCARS_3
    pub const collectcars_3: i32 = 10;
    /// GARAGE_FORCARTOCOMEOUTOF
    pub const forcartocomeoutof: i32 = 11;
    /// GARAGE_60SECONDS
    pub const _60seconds: i32 = 12;
    /// GARAGE_CRUSHER
    pub const crusher: i32 = 13;
    /// GARAGE_MISSION_KEEPCAR
    pub const mission_keepcar: i32 = 14;
    /// GARAGE_FOR_SCRIPT_TO_OPEN
    pub const for_script_to_open: i32 = 15;
    /// GARAGE_HIDEOUT_ONE
    pub const hideout_one: i32 = 16;
    /// GARAGE_HIDEOUT_TWO
    pub const hideout_two: i32 = 17;
    /// GARAGE_HIDEOUT_THREE
    pub const hideout_three: i32 = 18;
    /// GARAGE_FOR_SCRIPT_TO_OPEN_AND_CLOSE
    pub const for_script_to_open_and_close: i32 = 19;
    /// GARAGE_KEEPS_OPENING_FOR_SPECIFIC_CAR
    pub const keeps_opening_for_specific_car: i32 = 20;
    /// GARAGE_MISSION_KEEPCAR_REMAINCLOSED
    pub const mission_keepcar_remainclosed: i32 = 21;
    /// GARAGE_COLLECTCARS_4
    pub const collectcars_4: i32 = 22;
    /// GARAGE_FOR_SCRIPT_TO_OPEN_CLOSE_FOR_SPECIFIED_CAR
    pub const for_script_to_open_close_for_specified_car: i32 = 23;
    /// GARAGE_HIDEOUT_FOUR
    pub const hideout_four: i32 = 24;
    /// GARAGE_HIDEOUT_FIVE
    pub const hideout_five: i32 = 25;
    /// GARAGE_HIDEOUT_SIX
    pub const hideout_six: i32 = 26;
    /// GARAGE_HIDEOUT_SEVEN
    pub const hideout_seven: i32 = 27;
    /// GARAGE_HIDEOUT_EIGHT
    pub const hideout_eight: i32 = 28;
    /// GARAGE_HIDEOUT_NINE
    pub const hideout_nine: i32 = 29;
    /// GARAGE_HIDEOUT_TEN
    pub const hideout_ten: i32 = 30;
    /// GARAGE_HIDEOUT_ELEVEN
    pub const hideout_eleven: i32 = 31;
    /// GARAGE_HIDEOUT_TWELVE
    pub const hideout_twelve: i32 = 32;
    /// GARAGE_POLICE_IMPOUND_LA
    pub const police_impound_la: i32 = 33;
    /// GARAGE_POLICE_IMPOUND_SF
    pub const police_impound_sf: i32 = 34;
    /// GARAGE_POLICE_IMPOUND_LV
    pub const police_impound_lv: i32 = 35;
    /// GARAGE_OPEN_FOR_LOW_RIDERS
    pub const open_for_low_riders: i32 = 36;
    /// GARAGE_OPEN_FOR_STREET_RACERS
    pub const open_for_street_racers: i32 = 37;
    /// GARAGE_OPEN_FOR_NORMAL_CARS
    pub const open_for_normal_cars: i32 = 38;
    /// GARAGE_HIDEOUT_THIRTEEN
    pub const hideout_thirteen: i32 = 39;
    /// GARAGE_HIDEOUT_FOURTEEN
    pub const hideout_fourteen: i32 = 40;
    /// GARAGE_HIDEOUT_FIFTEEN
    pub const hideout_fifteen: i32 = 41;
    /// GARAGE_HIDEOUT_SIXTEEN
    pub const hideout_sixteen: i32 = 42;
    /// GARAGE_CLOSE_WHEN_EMPTY
    pub const close_when_empty: i32 = 43;
    /// GARAGE_HIDEOUT_SEVENTEEN
    pub const hideout_seventeen: i32 = 44;
    /// GARAGE_HIDEOUT_EIGHTEEN
    pub const hideout_eighteen: i32 = 45;
    /// MAX_NUM_GARAGES, an invented name
    pub const max_num_garages: i32 = 50;
}

/// surface types (surface.dat)
pub mod surface_types {
    /// SURFACE_TYPE_DEFAULT
    pub const default_: i32 = 0;
    /// SURFACE_TYPE_TARMAC
    pub const tarmac: i32 = 1;
    /// SURFACE_TYPE_TARMAC_FUCKED
    pub const tarmac_fucked: i32 = 2;
    /// SURFACE_TYPE_TARMAC_REALLYFUCKED
    pub const tarmac_reallyfucked: i32 = 3;
    /// SURFACE_TYPE_PAVEMENT
    pub const pavement: i32 = 4;
    /// SURFACE_TYPE_PAVEMENT_FUCKED
    pub const pavement_fucked: i32 = 5;
    /// SURFACE_TYPE_GRAVEL
    pub const gravel: i32 = 6;
    /// SURFACE_TYPE_FUCKED_CONCRETE
    pub const fucked_concrete: i32 = 7;
    /// SURFACE_TYPE_PAINTED_GROUND
    pub const painted_ground: i32 = 8;
    /// SURFACE_TYPE_GRASS_SHORT_LUSH
    pub const grass_short_lush: i32 = 9;
    /// SURFACE_TYPE_GRASS_MEDIUM_LUSH
    pub const grass_medium_lush: i32 = 10;
    /// SURFACE_TYPE_GRASS_LONG_LUSH
    pub const grass_long_lush: i32 = 11;
    /// SURFACE_TYPE_GRASS_SHORT_DRY
    pub const grass_short_dry: i32 = 12;
    /// SURFACE_TYPE_GRASS_MEDIUM_DRY
    pub const grass_medium_dry: i32 = 13;
    /// SURFACE_TYPE_GRASS_LONG_DRY
    pub const grass_long_dry: i32 = 14;
    /// SURFACE_TYPE_GOLFGRASS_ROUGH
    pub const golfgrass_rough: i32 = 15;
    /// SURFACE_TYPE_GOLFGRASS_SMOOTH
    pub const golfgrass_smooth: i32 = 16;
    /// SURFACE_TYPE_STEEP_SLIDYGRASS
    pub const steep_slidygrass: i32 = 17;
    /// SURFACE_TYPE_STEEP_CLIFF
    pub const steep_cliff: i32 = 18;
    /// SURFACE_TYPE_FLOWERBED
    pub const flowerbed: i32 = 19;
    /// SURFACE_TYPE_MEADOW
    pub const meadow: i32 = 20;
    /// SURFACE_TYPE_WASTEGROUND
    pub const wasteground: i32 = 21;
    /// SURFACE_TYPE_WOODLANDGROUND
    pub const woodlandground: i32 = 22;
    /// SURFACE_TYPE_VEGETATION
    pub const vegetation: i32 = 23;
    /// SURFACE_TYPE_MUD_WET
    pub const mud_wet: i32 = 24;
    /// SURFACE_TYPE_MUD_DRY
    pub const mud_dry: i32 = 25;
    /// SURFACE_TYPE_DIRT
    pub const dirt: i32 = 26;
    /// SURFACE_TYPE_DIRTTRACK
    pub const dirttrack: i32 = 27;
    /// SURFACE_TYPE_SAND_DEEP
    pub const sand_deep: i32 = 28;
    /// SURFACE_TYPE_SAND_MEDIUM
    pub const sand_medium: i32 = 29;
    /// SURFACE_TYPE_SAND_COMPACT
    pub const sand_compact: i32 = 30;
    /// SURFACE_TYPE_SAND_ARID
    pub const sand_arid: i32 = 31;
    /// SURFACE_TYPE_SAND_MORE
    pub const sand_more: i32 = 32;
    /// SURFACE_TYPE_SAND_BEACH
    pub const sand_beach: i32 = 33;
    /// SURFACE_TYPE_CONCRETE_BEACH
    pub const concrete_beach: i32 = 34;
    /// SURFACE_TYPE_ROCK_DRY
    pub const rock_dry: i32 = 35;
    /// SURFACE_TYPE_ROCK_WET
    pub const rock_wet: i32 = 36;
    /// SURFACE_TYPE_ROCK_CLIFF
    pub const rock_cliff: i32 = 37;
    /// SURFACE_TYPE_WATER_RIVERBED
    pub const water_riverbed: i32 = 38;
    /// SURFACE_TYPE_WATER_SHALLOW
    pub const water_shallow: i32 = 39;
    /// SURFACE_TYPE_CORNFIELD
    pub const cornfield: i32 = 40;
    /// SURFACE_TYPE_HEDGE
    pub const hedge: i32 = 41;
    /// SURFACE_TYPE_WOOD_CRATES
    pub const wood_crates: i32 = 42;
    /// SURFACE_TYPE_WOOD_SOLID
    pub const wood_solid: i32 = 43;
    /// SURFACE_TYPE_WOOD_THIN
    pub const wood_thin: i32 = 44;
    /// SURFACE_TYPE_GLASS
    pub const glass: i32 = 45;
    /// SURFACE_TYPE_GLASS_WINDOWS_LARGE
    pub const glass_windows_large: i32 = 46;
    /// SURFACE_TYPE_GLASS_WINDOWS_SMALL
    pub const glass_windows_small: i32 = 47;
    /// SURFACE_TYPE_EMPTY1
    pub const empty1: i32 = 48;
    /// SURFACE_TYPE_EMPTY2
    pub const empty2: i32 = 49;
    /// SURFACE_TYPE_GARAGE_DOOR
    pub const garage_door: i32 = 50;
    /// SURFACE_TYPE_THICK_METAL_PLATE
    pub const thick_metal_plate: i32 = 51;
    /// SURFACE_TYPE_SCAFFOLD_POLE
    pub const scaffold_pole: i32 = 52;
    /// SURFACE_TYPE_LAMP_POST
    pub const lamp_post: i32 = 53;
    /// SURFACE_TYPE_METAL_GATE
    pub const metal_gate: i32 = 54;
    /// SURFACE_TYPE_METAL_CHAIN_FENCE
    pub const metal_chain_fence: i32 = 55;
    /// SURFACE_TYPE_GIRDER
    pub const girder: i32 = 56;
    /// SURFACE_TYPE_FIRE_HYDRANT
    pub const fire_hydrant: i32 = 57;
    /// SURFACE_TYPE_CONTAINER
    pub const container: i32 = 58;
    /// SURFACE_TYPE_NEWS_VENDOR
    pub const news_vendor: i32 = 59;
    /// SURFACE_TYPE_WHEELBASE
    pub const wheelbase: i32 = 60;
    /// SURFACE_TYPE_CARDBOARDBOX
    pub const cardboardbox: i32 = 61;
    /// SURFACE_TYPE_PED
    pub const ped: i32 = 62;
    /// SURFACE_TYPE_CAR
    pub const car: i32 = 63;
    /// SURFACE_TYPE_CAR_PANEL
    pub const car_panel: i32 = 64;
    /// SURFACE_TYPE_CAR_MOVINGCOMPONENT
    pub const car_movingcomponent: i32 = 65;
    /// SURFACE_TYPE_TRANSPARENT_CLOTH
    pub const transparent_cloth: i32 = 66;
    /// SURFACE_TYPE_RUBBER
    pub const rubber: i32 = 67;
    /// SURFACE_TYPE_PLASTIC
    pub const plastic: i32 = 68;
    /// SURFACE_TYPE_TRANSPARENT_STONE
    pub const transparent_stone: i32 = 69;
    /// SURFACE_TYPE_WOOD_BENCH
    pub const wood_bench: i32 = 70;
    /// SURFACE_TYPE_CARPET
    pub const carpet: i32 = 71;
    /// SURFACE_TYPE_FLOORBOARD
    pub const floorboard: i32 = 72;
    /// SURFACE_TYPE_STAIRSWOOD
    pub const stairswood: i32 = 73;
    /// SURFACE_TYPE_P_SAND
    pub const p_sand: i32 = 74;
    /// SURFACE_TYPE_P_SAND_DENSE
    pub const p_sand_dense: i32 = 75;
    /// SURFACE_TYPE_P_SAND_ARID
    pub const p_sand_arid: i32 = 76;
    /// SURFACE_TYPE_P_SAND_COMPACT
    pub const p_sand_compact: i32 = 77;
    /// SURFACE_TYPE_P_SAND_ROCKY
    pub const p_sand_rocky: i32 = 78;
    /// SURFACE_TYPE_P_SANDBEACH
    pub const p_sandbeach: i32 = 79;
    /// SURFACE_TYPE_P_GRASS_SHORT
    pub const p_grass_short: i32 = 80;
    /// SURFACE_TYPE_P_GRASS_MEADOW
    pub const p_grass_meadow: i32 = 81;
    /// SURFACE_TYPE_P_GRASS_DRY
    pub const p_grass_dry: i32 = 82;
    /// SURFACE_TYPE_P_WOODLAND
    pub const p_woodland: i32 = 83;
    /// SURFACE_TYPE_P_WOODDENSE
    pub const p_wooddense: i32 = 84;
    /// SURFACE_TYPE_P_ROADSIDE
    pub const p_roadside: i32 = 85;
    /// SURFACE_TYPE_P_ROADSIDEDES
    pub const p_roadsidedes: i32 = 86;
    /// SURFACE_TYPE_P_FLOWERBED
    pub const p_flowerbed: i32 = 87;
    /// SURFACE_TYPE_P_WASTEGROUND
    pub const p_wasteground: i32 = 88;
    /// SURFACE_TYPE_P_CONCRETE
    pub const p_concrete: i32 = 89;
    /// SURFACE_TYPE_P_OFFICEDESK
    pub const p_officedesk: i32 = 90;
    /// SURFACE_TYPE_P_711SHELF1
    pub const p_711shelf1: i32 = 91;
    /// SURFACE_TYPE_P_711SHELF2
    pub const p_711shelf2: i32 = 92;
    /// SURFACE_TYPE_P_711SHELF3
    pub const p_711shelf3: i32 = 93;
    /// SURFACE_TYPE_P_RESTUARANTTABLE
    pub const p_restuaranttable: i32 = 94;
    /// SURFACE_TYPE_P_BARTABLE
    pub const p_bartable: i32 = 95;
    /// SURFACE_TYPE_P_UNDERWATERLUSH
    pub const p_underwaterlush: i32 = 96;
    /// SURFACE_TYPE_P_UNDERWATERBARREN
    pub const p_underwaterbarren: i32 = 97;
    /// SURFACE_TYPE_P_UNDERWATERCORAL
    pub const p_underwatercoral: i32 = 98;
    /// SURFACE_TYPE_P_UNDERWATERDEEP
    pub const p_underwaterdeep: i32 = 99;
    /// SURFACE_TYPE_P_RIVERBED
    pub const p_riverbed: i32 = 100;
    /// SURFACE_TYPE_P_RUBBLE
    pub const p_rubble: i32 = 101;
    /// SURFACE_TYPE_P_BEDROOMFLOOR
    pub const p_bedroomfloor: i32 = 102;
    /// SURFACE_TYPE_P_KIRCHENFLOOR
    pub const p_kirchenfloor: i32 = 103;
    /// SURFACE_TYPE_P_LIVINGRMFLOOR
    pub const p_livingrmfloor: i32 = 104;
    /// SURFACE_TYPE_P_CORRIDORFLOOR
    pub const p_corridorfloor: i32 = 105;
    /// SURFACE_TYPE_P_711FLOOR
    pub const p_711floor: i32 = 106;
    /// SURFACE_TYPE_P_FASTFOODFLOOR
    pub const p_fastfoodfloor: i32 = 107;
    /// SURFACE_TYPE_P_SKANKYFLOOR
    pub const p_skankyfloor: i32 = 108;
    /// SURFACE_TYPE_P_MOUNTAIN
    pub const p_mountain: i32 = 109;
    /// SURFACE_TYPE_P_MARSH
    pub const p_marsh: i32 = 110;
    /// SURFACE_TYPE_P_BUSHY
    pub const p_bushy: i32 = 111;
    /// SURFACE_TYPE_P_BUSHYMIX
    pub const p_bushymix: i32 = 112;
    /// SURFACE_TYPE_P_BUSHYDRY
    pub const p_bushydry: i32 = 113;
    /// SURFACE_TYPE_P_BUSHYMID
    pub const p_bushymid: i32 = 114;
    /// SURFACE_TYPE_P_GRASSWEEFLOWERS
    pub const p_grassweeflowers: i32 = 115;
    /// SURFACE_TYPE_P_GRASSDRYTALL
    pub const p_grassdrytall: i32 = 116;
    /// SURFACE_TYPE_P_GRASSLUSHTALL
    pub const p_grasslushtall: i32 = 117;
    /// SURFACE_TYPE_P_GRASSGRNMIX
    pub const p_grassgrnmix: i32 = 118;
    /// SURFACE_TYPE_P_GRASSBRNMIX
    pub const p_grassbrnmix: i32 = 119;
    /// SURFACE_TYPE_P_GRASSLOW
    pub const p_grasslow: i32 = 120;
    /// SURFACE_TYPE_P_GRASSROCKY
    pub const p_grassrocky: i32 = 121;
    /// SURFACE_TYPE_P_GRASSSMALLTREES
    pub const p_grasssmalltrees: i32 = 122;
    /// SURFACE_TYPE_P_DIRTROCKY
    pub const p_dirtrocky: i32 = 123;
    /// SURFACE_TYPE_P_DIRTWEEDS
    pub const p_dirtweeds: i32 = 124;
    /// SURFACE_TYPE_P_GRASSWEEDS
    pub const p_grassweeds: i32 = 125;
    /// SURFACE_TYPE_P_RIVEREDGE
    pub const p_riveredge: i32 = 126;
    /// SURFACE_TYPE_P_POOLSIDE
    pub const p_poolside: i32 = 127;
    /// SURFACE_TYPE_P_FORESTSTUMPS
    pub const p_foreststumps: i32 = 128;
    /// SURFACE_TYPE_P_FORESTSTICKS
    pub const p_foreststicks: i32 = 129;
    /// SURFACE_TYPE_P_FORRESTLEAVES
    pub const p_forrestleaves: i32 = 130;
    /// SURFACE_TYPE_P_DESERTROCKS
    pub const p_desertrocks: i32 = 131;
    /// SURFACE_TYPE_P_FORRESTDRY
    pub const p_forrestdry: i32 = 132;
    /// SURFACE_TYPE_P_SPARSEFLOWERS
    pub const p_sparseflowers: i32 = 133;
    /// SURFACE_TYPE_P_BUILDINGSITE
    pub const p_buildingsite: i32 = 134;
    /// SURFACE_TYPE_P_DOCKLANDS
    pub const p_docklands: i32 = 135;
    /// SURFACE_TYPE_P_INDUSTRIAL
    pub const p_industrial: i32 = 136;
    /// SURFACE_TYPE_P_INDUSTJETTY
    pub const p_industjetty: i32 = 137;
    /// SURFACE_TYPE_P_CONCRETELITTER
    pub const p_concretelitter: i32 = 138;
    /// SURFACE_TYPE_P_ALLEYRUBISH
    pub const p_alleyrubish: i32 = 139;
    /// SURFACE_TYPE_P_JUNKYARDPILES
    pub const p_junkyardpiles: i32 = 140;
    /// SURFACE_TYPE_P_JUNKYARDGRND
    pub const p_junkyardgrnd: i32 = 141;
    /// SURFACE_TYPE_P_DUMP
    pub const p_dump: i32 = 142;
    /// SURFACE_TYPE_P_CACTUSDENSE
    pub const p_cactusdense: i32 = 143;
    /// SURFACE_TYPE_P_AIRPORTGRND
    pub const p_airportgrnd: i32 = 144;
    /// SURFACE_TYPE_P_CORNFIELD
    pub const p_cornfield: i32 = 145;
    /// SURFACE_TYPE_P_GRASSLIGHT
    pub const p_grasslight: i32 = 146;
    /// SURFACE_TYPE_P_GRASSLIGHTER
    pub const p_grasslighter: i32 = 147;
    /// SURFACE_TYPE_P_GRASSLIGHTER2
    pub const p_grasslighter2: i32 = 148;
    /// SURFACE_TYPE_P_GRASSMID1
    pub const p_grassmid1: i32 = 149;
    /// SURFACE_TYPE_P_GRASSMID2
    pub const p_grassmid2: i32 = 150;
    /// SURFACE_TYPE_P_GRASSDARK
    pub const p_grassdark: i32 = 151;
    /// SURFACE_TYPE_P_GRASSDARK2
    pub const p_grassdark2: i32 = 152;
    /// SURFACE_TYPE_P_GRASSDIRTMIX
    pub const p_grassdirtmix: i32 = 153;
    /// SURFACE_TYPE_P_RIVERBEDSTONE
    pub const p_riverbedstone: i32 = 154;
    /// SURFACE_TYPE_P_RIVERBEDSHALLOW
    pub const p_riverbedshallow: i32 = 155;
    /// SURFACE_TYPE_P_RIVERBEDWEEDS
    pub const p_riverbedweeds: i32 = 156;
    /// SURFACE_TYPE_P_SEAWEED
    pub const p_seaweed: i32 = 157;
    /// SURFACE_TYPE_DOOR
    pub const door: i32 = 158;
    /// SURFACE_TYPE_PLASTICBARRIER
    pub const plasticbarrier: i32 = 159;
    /// SURFACE_TYPE_PARKGRASS
    pub const parkgrass: i32 = 160;
    /// SURFACE_TYPE_STAIRSSTONE
    pub const stairsstone: i32 = 161;
    /// SURFACE_TYPE_STAIRSMETAL
    pub const stairsmetal: i32 = 162;
    /// SURFACE_TYPE_STAIRSCARPET
    pub const stairscarpet: i32 = 163;
    /// SURFACE_TYPE_FLOORMETAL
    pub const floormetal: i32 = 164;
    /// SURFACE_TYPE_FLOORCONCRETE
    pub const floorconcrete: i32 = 165;
    /// SURFACE_TYPE_BIN_BAG
    pub const bin_bag: i32 = 166;
    /// SURFACE_TYPE_THIN_METAL_SHEET
    pub const thin_metal_sheet: i32 = 167;
    /// SURFACE_TYPE_METAL_BARREL
    pub const metal_barrel: i32 = 168;
    /// SURFACE_TYPE_PLASTIC_CONE
    pub const plastic_cone: i32 = 169;
    /// SURFACE_TYPE_PLASTIC_DUMPSTER
    pub const plastic_dumpster: i32 = 170;
    /// SURFACE_TYPE_METAL_DUMPSTER
    pub const metal_dumpster: i32 = 171;
    /// SURFACE_TYPE_WOOD_PICKET_FENCE
    pub const wood_picket_fence: i32 = 172;
    /// SURFACE_TYPE_WOOD_SLATTED_FENCE
    pub const wood_slatted_fence: i32 = 173;
    /// SURFACE_TYPE_WOOD_RANCH_FENCE
    pub const wood_ranch_fence: i32 = 174;
    /// SURFACE_TYPE_UNBREAKABLE_GLASS
    pub const unbreakable_glass: i32 = 175;
    /// SURFACE_TYPE_HAY_BALE
    pub const hay_bale: i32 = 176;
    /// SURFACE_TYPE_GORE
    pub const gore: i32 = 177;
    /// SURFACE_TYPE_RAILTRACK
    pub const railtrack: i32 = 178;
    /// NUM_SURFACE_TYPES
    pub const num_surface_types: i32 = 179;
}

/// camera modes
pub mod camera_modes {
    /// MODE_NONE
    pub const none: i32 = 0;
    /// MODE_TOPDOWN
    pub const topdown: i32 = 1;
    /// MODE_GTACLASSIC
    pub const gtaclassic: i32 = 2;
    /// MODE_BEHINDCAR
    pub const behindcar: i32 = 3;
    /// MODE_FOLLOWPED
    pub const followped: i32 = 4;
    /// MODE_AIMING
    pub const aiming: i32 = 5;
    /// MODE_DEBUG
    pub const debug: i32 = 6;
    /// MODE_SNIPER
    pub const sniper: i32 = 7;
    /// MODE_ROCKETLAUNCHER
    pub const rocketlauncher: i32 = 8;
    /// MODE_MODELVIEW
    pub const modelview: i32 = 9;
    /// MODE_BILL
    pub const bill: i32 = 10;
    /// MODE_SYPHON
    pub const syphon: i32 = 11;
    /// MODE_CIRCLE
    pub const circle: i32 = 12;
    /// MODE_CHEESYZOOM
    pub const cheesyzoom: i32 = 13;
    /// MODE_WHEELCAM
    pub const wheelcam: i32 = 14;
    /// MODE_FIXED
    pub const fixed: i32 = 15;
    /// MODE_1STPERSON
    pub const _1stperson: i32 = 16;
    /// MODE_FLYBY
    pub const flyby: i32 = 17;
    /// MODE_CAM_ON_A_STRING
    pub const cam_on_a_string: i32 = 18;
    /// MODE_REACTION
    pub const reaction: i32 = 19;
    /// MODE_FOLLOW_PED_WITH_BIND
    pub const follow_ped_with_bind: i32 = 20;
    /// MODE_CHRIS
    pub const chris: i32 = 21;
    /// MODE_BEHINDBOAT
    pub const behindboat: i32 = 22;
    /// MODE_PLAYER_FALLEN_WATER
    pub const player_fallen_water: i32 = 23;
    /// MODE_CAM_ON_TRAIN_ROOF
    pub const cam_on_train_roof: i32 = 24;
    /// MODE_CAM_RUNNING_SIDE_TRAIN
    pub const cam_running_side_train: i32 = 25;
    /// MODE_BLOOD_ON_THE_TRACKS
    pub const blood_on_the_tracks: i32 = 26;
    /// MODE_IM_THE_PASSENGER_WOOWOO
    pub const im_the_passenger_woowoo: i32 = 27;
    /// MODE_SYPHON_CRIM_IN_FRONT
    pub const syphon_crim_in_front: i32 = 28;
    /// MODE_PED_DEAD_BABY
    pub const ped_dead_baby: i32 = 29;
    /// MODE_PILLOWS_PAPS
    pub const pillows_paps: i32 = 30;
    /// MODE_LOOK_AT_CARS
    pub const look_at_cars: i32 = 31;
    /// MODE_ARRESTCAM_ONE
    pub const arrestcam_one: i32 = 32;
    /// MODE_ARRESTCAM_TWO
    pub const arrestcam_two: i32 = 33;
    /// MODE_M16_1STPERSON
    pub const m16_1stperson: i32 = 34;
    /// MODE_SPECIAL_FIXED_FOR_SYPHON
    pub const special_fixed_for_syphon: i32 = 35;
    /// MODE_FIGHT_CAM
    pub const fight_cam: i32 = 36;
    /// MODE_TOP_DOWN_PED
    pub const top_down_ped: i32 = 37;
    /// MODE_LIGHTHOUSE
    pub const lighthouse: i32 = 38;
    /// MODE_SNIPER_RUNABOUT
    pub const sniper_runabout: i32 = 39;
    /// MODE_ROCKETLAUNCHER_RUNABOUT
    pub const rocketlauncher_runabout: i32 = 40;
    /// MODE_1STPERSON_RUNABOUT
    pub const _1stperson_runabout: i32 = 41;
    /// MODE_M16_1STPERSON_RUNABOUT
    pub const m16_1stperson_runabout: i32 = 42;
    /// MODE_FIGHT_CAM_RUNABOUT
    pub const fight_cam_runabout: i32 = 43;
    /// MODE_EDITOR
    pub const editor: i32 = 44;
    /// MODE_HELICANNON_1STPERSON
    pub const helicannon_1stperson: i32 = 45;
    /// MODE_CAMERA
    pub const camera: i32 = 46;
    /// MODE_ATTACHCAM
    pub const attachcam: i32 = 47;
    /// MODE_TWOPLAYER
    pub const twoplayer: i32 = 48;
    /// MODE_TWOPLAYER_IN_CAR_AND_SHOOTING
    pub const twoplayer_in_car_and_shooting: i32 = 49;
    /// MODE_TWOPLAYER_SEPARATE_CARS
    pub const twoplayer_separate_cars: i32 = 50;
    /// MODE_ROCKETLAUNCHER_HS
    pub const rocketlauncher_hs: i32 = 51;
    /// MODE_ROCKETLAUNCHER_RUNABOUT_HS
    pub const rocketlauncher_runabout_hs: i32 = 52;
    /// MODE_AIMWEAPON
    pub const aimweapon: i32 = 53;
    /// MODE_TWOPLAYER_SEPARATE_CARS_TOPDOWN
    pub const twoplayer_separate_cars_topdown: i32 = 54;
    /// MODE_AIMWEAPON_FROMCAR
    pub const aimweapon_fromcar: i32 = 55;
    /// MODE_DW_HELI_CHASE
    pub const dw_heli_chase: i32 = 56;
    /// MODE_DW_CAM_MAN
    pub const dw_cam_man: i32 = 57;
    /// MODE_DW_BIRDY
    pub const dw_birdy: i32 = 58;
    /// MODE_DW_PLANE_SPOTTER
    pub const dw_plane_spotter: i32 = 59;
    /// MODE_DW_DOG_FIGHT
    pub const dw_dog_fight: i32 = 60;
    /// MODE_DW_FISH
    pub const dw_fish: i32 = 61;
    /// MODE_DW_PLANECAM1
    pub const dw_planecam1: i32 = 62;
    /// MODE_DW_PLANECAM2
    pub const dw_planecam2: i32 = 63;
    /// MODE_DW_PLANECAM3
    pub const dw_planecam3: i32 = 64;
    /// MODE_AIMWEAPON_ATTACHED
    pub const aimweapon_attached: i32 = 65;
}

/// 3D marker shapes
pub mod marker_types {
    /// MARKER3D_ARROW
    pub const arrow: i32 = 0;
    /// MARKER3D_CYLINDER2
    pub const cylinder2: i32 = 1;
    /// MARKER3D_TUBE
    pub const tube: i32 = 2;
    /// MARKER3D_ARROW2
    pub const arrow2: i32 = 3;
    /// MARKER3D_TORUS
    pub const torus: i32 = 4;
    /// MARKER3D_CONE
    pub const cone: i32 = 5;
    /// MARKER3D_CONE_NO_COLLISION
    pub const cone_no_collision: i32 = 6;
    /// MARKER3D_NUM
    pub const num: i32 = 7;
}

/// checkpoint shapes
pub mod checkpoint_types {
    /// CHECKPOINT_TUBE
    pub const tube: i32 = 0;
    /// CHECKPOINT_ENDTUBE
    pub const endtube: i32 = 1;
    /// CHECKPOINT_EMPTYTUBE
    pub const emptytube: i32 = 2;
    /// CHECKPOINT_TORUS
    pub const torus: i32 = 3;
    /// CHECKPOINT_TORUS_NOFADE
    pub const torus_nofade: i32 = 4;
    /// CHECKPOINT_TORUSROT
    pub const torusrot: i32 = 5;
    /// CHECKPOINT_TORUSTHROUGH
    pub const torusthrough: i32 = 6;
    /// CHECKPOINT_TORUS_UPDOWN
    pub const torus_updown: i32 = 7;
    /// CHECKPOINT_TORUS_DOWN
    pub const torus_down: i32 = 8;
    /// CHECKPOINT_NUM
    pub const num: i32 = 9;
}

/// corona shapes
pub mod corona_types {
    /// CORONATYPE_SHINYSTAR
    pub const shinystar: i32 = 0;
    /// CORONATYPE_HEADLIGHT
    pub const headlight: i32 = 1;
    /// CORONATYPE_MOON
    pub const moon: i32 = 2;
    /// CORONATYPE_REFLECTION
    pub const reflection: i32 = 3;
    /// CORONATYPE_HEADLIGHTLINE
    pub const headlightline: i32 = 4;
    /// CORONATYPE_HEX
    pub const hex: i32 = 5;
    /// CORONATYPE_CIRCLE
    pub const circle: i32 = 6;
    /// CORONATYPE_RING
    pub const ring: i32 = 7;
    /// CORONATYPE_STREAK
    pub const streak: i32 = 8;
    /// CORONATYPE_TORUS
    pub const torus: i32 = 9;
    /// CORONATYPE_NONE
    pub const none: i32 = 10;
}

/// text font styles
pub mod font_styles {
    /// FO_FONT_STYLE_BANK
    pub const bank: i32 = 0;
    /// FO_FONT_STYLE_STANDARD
    pub const standard: i32 = 1;
    /// FO_FONT_STYLE_SPACEAGE
    pub const spaceage: i32 = 2;
    /// FO_FONT_STYLE_HEADING
    pub const heading: i32 = 3;
    /// FO_FONT_STYLE_JAPAN_BANK
    pub const japan_bank: i32 = 4;
    /// FO_FONT_STYLE_HEADING_JAPAN
    pub const heading_japan: i32 = 5;
    /// FO_FONT_STYLE_STANDARD_JAPAN
    pub const standard_japan: i32 = 6;
    /// FO_FONT_STYLE_JAPAN, an alias
    pub const japan: i32 = 2;
}

/// text alignments
pub mod font_alignments {
    /// FO_CENTRE
    pub const centre: i32 = 0;
    /// FO_LEFT
    pub const left: i32 = 1;
    /// FO_RIGHT
    pub const right: i32 = 2;
}

/// kinds of entity
pub mod entity_types {
    /// ENTITY_TYPE_NOTHING
    pub const nothing: i32 = 0;
    /// ENTITY_TYPE_BUILDING
    pub const building: i32 = 1;
    /// ENTITY_TYPE_VEHICLE
    pub const vehicle: i32 = 2;
    /// ENTITY_TYPE_PED
    pub const ped: i32 = 3;
    /// ENTITY_TYPE_OBJECT
    pub const object: i32 = 4;
    /// ENTITY_TYPE_DUMMY
    pub const dummy: i32 = 5;
    /// ENTITY_TYPE_NOTINPOOLS
    pub const notinpools: i32 = 6;
}

/// an entity's status (player, physics, abandoned...)
pub mod entity_statuses {
    /// STATUS_PLAYER
    pub const player: i32 = 0;
    /// STATUS_PLAYER_PLAYBACKFROMBUFFER
    pub const player_playbackfrombuffer: i32 = 1;
    /// STATUS_SIMPLE
    pub const simple: i32 = 2;
    /// STATUS_PHYSICS
    pub const physics: i32 = 3;
    /// STATUS_ABANDONED
    pub const abandoned: i32 = 4;
    /// STATUS_WRECKED
    pub const wrecked: i32 = 5;
    /// STATUS_TRAIN_MOVING
    pub const train_moving: i32 = 6;
    /// STATUS_TRAIN_NOT_MOVING
    pub const train_not_moving: i32 = 7;
    /// STATUS_PLAYER_REMOTE
    pub const player_remote: i32 = 8;
    /// STATUS_PLAYER_DISABLED
    pub const player_disabled: i32 = 9;
    /// STATUS_TRAILER
    pub const trailer: i32 = 10;
    /// STATUS_SIMPLE_TRAILER
    pub const simple_trailer: i32 = 11;
    /// STATUS_GHOST
    pub const ghost: i32 = 12;
}

/// kinds of model
pub mod model_info_types {
    /// MI_TYPE_NONE
    pub const none: i32 = 0;
    /// MI_TYPE_ATOMIC
    pub const atomic: i32 = 1;
    /// MI_TYPE_MLO
    pub const mlo: i32 = 2;
    /// MI_TYPE_TIME
    pub const time: i32 = 3;
    /// MI_TYPE_WEAPON
    pub const weapon: i32 = 4;
    /// MI_TYPE_CLUMP
    pub const clump: i32 = 5;
    /// MI_TYPE_VEHICLE
    pub const vehicle: i32 = 6;
    /// MI_TYPE_PED
    pub const ped: i32 = 7;
    /// MI_TYPE_LOD
    pub const lod: i32 = 8;
    /// MI_TYPE_XTRACOMPS
    pub const xtracomps: i32 = 9;
}

/// animation IDs
pub mod animations {
    /// ANIM_STD_WALK
    pub const std_walk: i32 = 0;
    /// ANIM_STD_RUN
    pub const std_run: i32 = 1;
    /// ANIM_STD_RUNFAST
    pub const std_runfast: i32 = 2;
    /// ANIM_STD_IDLE
    pub const std_idle: i32 = 3;
    /// ANIM_STD_ROADCROSS
    pub const std_roadcross: i32 = 4;
    /// ANIM_STD_STARTWALK
    pub const std_startwalk: i32 = 5;
    /// ANIM_STD_RUNSTOP1
    pub const std_runstop1: i32 = 6;
    /// ANIM_STD_RUNSTOP2
    pub const std_runstop2: i32 = 7;
    /// ANIM_STD_IDLE_CAM
    pub const std_idle_cam: i32 = 8;
    /// ANIM_STD_IDLE_HBHB
    pub const std_idle_hbhb: i32 = 9;
    /// ANIM_STD_IDLE_TIRED
    pub const std_idle_tired: i32 = 10;
    /// ANIM_STD_IDLE_BIGGUN
    pub const std_idle_biggun: i32 = 11;
    /// ANIM_STD_CHAT
    pub const std_chat: i32 = 12;
    /// ANIM_STD_HAILTAXI
    pub const std_hailtaxi: i32 = 13;
    /// ANIM_STD_IDLE_SWIM
    pub const std_idle_swim: i32 = 14;
    /// ANIM_STD_KO_FRONT
    pub const std_ko_front: i32 = 15;
    /// ANIM_STD_KO_LEFT
    pub const std_ko_left: i32 = 16;
    /// ANIM_STD_KO_BACK
    pub const std_ko_back: i32 = 17;
    /// ANIM_STD_KO_RIGHT
    pub const std_ko_right: i32 = 18;
    /// ANIM_STD_KO_SHOT_FACE
    pub const std_ko_shot_face: i32 = 19;
    /// ANIM_STD_KO_SHOT_STOMACH
    pub const std_ko_shot_stomach: i32 = 20;
    /// ANIM_STD_CHOKING_GAS
    pub const std_choking_gas: i32 = 21;
    /// ANIM_STD_SPINFORWARD_LEFT
    pub const std_spinforward_left: i32 = 22;
    /// ANIM_STD_SPINFORWARD_RIGHT
    pub const std_spinforward_right: i32 = 23;
    /// ANIM_STD_HIGHIMPACT_FRONT
    pub const std_highimpact_front: i32 = 24;
    /// ANIM_STD_HIGHIMPACT_LEFT
    pub const std_highimpact_left: i32 = 25;
    /// ANIM_STD_HIGHIMPACT_BACK
    pub const std_highimpact_back: i32 = 26;
    /// ANIM_STD_HIGHIMPACT_RIGHT
    pub const std_highimpact_right: i32 = 27;
    /// ANIM_STD_HITBYGUN_FRONT
    pub const std_hitbygun_front: i32 = 28;
    /// ANIM_STD_HITBYGUN_LEFT
    pub const std_hitbygun_left: i32 = 29;
    /// ANIM_STD_HITBYGUN_BACK
    pub const std_hitbygun_back: i32 = 30;
    /// ANIM_STD_HITBYGUN_RIGHT
    pub const std_hitbygun_right: i32 = 31;
    /// ANIM_STD_HIT_FRONT
    pub const std_hit_front: i32 = 32;
    /// ANIM_STD_HIT_LEFT
    pub const std_hit_left: i32 = 33;
    /// ANIM_STD_HIT_BACK
    pub const std_hit_back: i32 = 34;
    /// ANIM_STD_HIT_RIGHT
    pub const std_hit_right: i32 = 35;
    /// ANIM_STD_HIT_FLOOR
    pub const std_hit_floor: i32 = 36;
    /// ANIM_STD_HIT_WALK
    pub const std_hit_walk: i32 = 37;
    /// ANIM_STD_HIT_WALL
    pub const std_hit_wall: i32 = 38;
    /// ANIM_STD_HIT_FLOOR_FRONT
    pub const std_hit_floor_front: i32 = 39;
    /// ANIM_STD_HIT_BEHIND
    pub const std_hit_behind: i32 = 40;
    /// ANIM_STD_MELEE_FWD
    pub const std_melee_fwd: i32 = 41;
    /// ANIM_STD_MELEE_LEFT
    pub const std_melee_left: i32 = 42;
    /// ANIM_STD_MELEE_BACK
    pub const std_melee_back: i32 = 43;
    /// ANIM_STD_MELEE_RIGHT
    pub const std_melee_right: i32 = 44;
    /// ANIM_STD_FIGHT_SHUFFLE_F
    pub const std_fight_shuffle_f: i32 = 45;
    /// ANIM_STD_FIGHT_SHUFFLE_B
    pub const std_fight_shuffle_b: i32 = 46;
    /// ANIM_STD_FIGHT_2IDLE
    pub const std_fight_2idle: i32 = 47;
    /// ANIM_STD_DETONATE
    pub const std_detonate: i32 = 48;
    /// ANIM_STD_WEAPON_STANCE
    pub const std_weapon_stance: i32 = 49;
    /// ANIM_STD_WEAPON_FWD
    pub const std_weapon_fwd: i32 = 50;
    /// ANIM_STD_WEAPON_LEFT
    pub const std_weapon_left: i32 = 51;
    /// ANIM_STD_WEAPON_BACK
    pub const std_weapon_back: i32 = 52;
    /// ANIM_STD_WEAPON_RIGHT
    pub const std_weapon_right: i32 = 53;
    /// ANIM_STD_WEAPON_2IDLE
    pub const std_weapon_2idle: i32 = 54;
    /// ANIM_STD_WEAPON_CROUCH
    pub const std_weapon_crouch: i32 = 55;
    /// ANIM_STD_WEAPON_CROUCH_FWD
    pub const std_weapon_crouch_fwd: i32 = 56;
    /// ANIM_STD_WEAPON_CROUCH_LEFT
    pub const std_weapon_crouch_left: i32 = 57;
    /// ANIM_STD_WEAPON_CROUCH_BACK
    pub const std_weapon_crouch_back: i32 = 58;
    /// ANIM_STD_WEAPON_CROUCH_RIGHT
    pub const std_weapon_crouch_right: i32 = 59;
    /// ANIM_STD_CAR_SIT
    pub const std_car_sit: i32 = 60;
    /// ANIM_STD_CAR_SIT_LO
    pub const std_car_sit_lo: i32 = 61;
    /// ANIM_STD_CAR_SIT_BAD
    pub const std_car_sit_bad: i32 = 62;
    /// ANIM_STD_CAR_SIT_PRO
    pub const std_car_sit_pro: i32 = 63;
    /// ANIM_STD_CAR_SIT_P
    pub const std_car_sit_p: i32 = 64;
    /// ANIM_STD_CAR_SIT_P_LO
    pub const std_car_sit_p_lo: i32 = 65;
    /// ANIM_STD_CAR_DRIVE_LEFT
    pub const std_car_drive_left: i32 = 66;
    /// ANIM_STD_CAR_DRIVE_RIGHT
    pub const std_car_drive_right: i32 = 67;
    /// ANIM_STD_CAR_DRIVE_LEFT_LO
    pub const std_car_drive_left_lo: i32 = 68;
    /// ANIM_STD_CAR_DRIVE_RIGHT_LO
    pub const std_car_drive_right_lo: i32 = 69;
    /// ANIM_STD_CAR_DRIVE_LEFT_BAD
    pub const std_car_drive_left_bad: i32 = 70;
    /// ANIM_STD_CAR_DRIVE_RIGHT_BAD
    pub const std_car_drive_right_bad: i32 = 71;
    /// ANIM_STD_CAR_DRIVE_LEFT_PRO
    pub const std_car_drive_left_pro: i32 = 72;
    /// ANIM_STD_CAR_DRIVE_RIGHT_PRO
    pub const std_car_drive_right_pro: i32 = 73;
    /// ANIM_STD_CAR_DRIVEBY_LEFT
    pub const std_car_driveby_left: i32 = 74;
    /// ANIM_STD_CAR_DRIVEBY_RIGHT
    pub const std_car_driveby_right: i32 = 75;
    /// ANIM_STD_CAR_DRIVEBY_LEFT_LO
    pub const std_car_driveby_left_lo: i32 = 76;
    /// ANIM_STD_CAR_DRIVEBY_RIGHT_LO
    pub const std_car_driveby_right_lo: i32 = 77;
    /// ANIM_STD_CAR_LOOKBEHIND
    pub const std_car_lookbehind: i32 = 78;
    /// ANIM_STD_CAR_LOOKBEHIND_BAD
    pub const std_car_lookbehind_bad: i32 = 79;
    /// ANIM_STD_CAR_LOOKBEHIND_PRO
    pub const std_car_lookbehind_pro: i32 = 80;
    /// ANIM_STD_BOAT_DRIVE
    pub const std_boat_drive: i32 = 81;
    /// ANIM_STD_BOAT_DRIVE_LEFT
    pub const std_boat_drive_left: i32 = 82;
    /// ANIM_STD_BOAT_DRIVE_RIGHT
    pub const std_boat_drive_right: i32 = 83;
    /// ANIM_STD_BOAT_LOOKBEHIND
    pub const std_boat_lookbehind: i32 = 84;
    /// ANIM_STD_CAR_DRIVE_LEFT_SLOW
    pub const std_car_drive_left_slow: i32 = 85;
    /// ANIM_STD_CAR_DRIVE_RIGHT_SLOW
    pub const std_car_drive_right_slow: i32 = 86;
    /// ANIM_STD_CAR_DRIVE_LEFT_BAD_SLOW
    pub const std_car_drive_left_bad_slow: i32 = 87;
    /// ANIM_STD_CAR_DRIVE_RIGHT_BAD_SLOW
    pub const std_car_drive_right_bad_slow: i32 = 88;
    /// ANIM_STD_CAR_DRIVE_LEFT_PRO_SLOW
    pub const std_car_drive_left_pro_slow: i32 = 89;
    /// ANIM_STD_CAR_DRIVE_RIGHT_PRO_SLOW
    pub const std_car_drive_right_pro_slow: i32 = 90;
    /// ANIM_STD_CAR_SIT_TRUCK
    pub const std_car_sit_truck: i32 = 91;
    /// ANIM_STD_CAR_DRIVE_LEFT_TRUCK
    pub const std_car_drive_left_truck: i32 = 92;
    /// ANIM_STD_CAR_DRIVE_RIGHT_TRUCK
    pub const std_car_drive_right_truck: i32 = 93;
    /// ANIM_STD_CAR_LOOKBEHIND_TRUCK
    pub const std_car_lookbehind_truck: i32 = 94;
    /// ANIM_STD_CAR_SIT_KART
    pub const std_car_sit_kart: i32 = 95;
    /// ANIM_STD_CAR_DRIVE_LEFT_KART
    pub const std_car_drive_left_kart: i32 = 96;
    /// ANIM_STD_CAR_DRIVE_RIGHT_KART
    pub const std_car_drive_right_kart: i32 = 97;
    /// ANIM_STD_CAR_LOOKBEHIND_KART
    pub const std_car_lookbehind_kart: i32 = 98;
    /// ANIM_STD_BIKE_PICKUP_LHS
    pub const std_bike_pickup_lhs: i32 = 99;
    /// ANIM_STD_BIKE_PICKUP_RHS
    pub const std_bike_pickup_rhs: i32 = 100;
    /// ANIM_STD_BIKE_PULLUP_LHS
    pub const std_bike_pullup_lhs: i32 = 101;
    /// ANIM_STD_BIKE_PULLUP_RHS
    pub const std_bike_pullup_rhs: i32 = 102;
    /// ANIM_STD_BIKE_ELBOW_LHS
    pub const std_bike_elbow_lhs: i32 = 103;
    /// ANIM_STD_BIKE_ELBOW_RHS
    pub const std_bike_elbow_rhs: i32 = 104;
    /// ANIM_STD_BIKE_FALLOFF
    pub const std_bike_falloff: i32 = 105;
    /// ANIM_STD_BIKE_FALLBACK
    pub const std_bike_fallback: i32 = 106;
    /// ANIM_STD_CAR_HOOKERTALK
    pub const std_car_hookertalk: i32 = 107;
    /// ANIM_STD_CRAWLOUT_LHS
    pub const std_crawlout_lhs: i32 = 108;
    /// ANIM_STD_CRAWLOUT_RHS
    pub const std_crawlout_rhs: i32 = 109;
    /// ANIM_STD_ROLLOUT_LHS
    pub const std_rollout_lhs: i32 = 110;
    /// ANIM_STD_ROLLOUT_RHS
    pub const std_rollout_rhs: i32 = 111;
    /// ANIM_STD_GET_UP
    pub const std_get_up: i32 = 112;
    /// ANIM_STD_GET_UP_LEFT
    pub const std_get_up_left: i32 = 113;
    /// ANIM_STD_GET_UP_RIGHT
    pub const std_get_up_right: i32 = 114;
    /// ANIM_STD_GET_UP_FRONT
    pub const std_get_up_front: i32 = 115;
    /// ANIM_STD_JUMP_LAUNCH
    pub const std_jump_launch: i32 = 116;
    /// ANIM_STD_JUMP_LAUNCH_R
    pub const std_jump_launch_r: i32 = 117;
    /// ANIM_STD_JUMP_GLIDE
    pub const std_jump_glide: i32 = 118;
    /// ANIM_STD_JUMP_LAND
    pub const std_jump_land: i32 = 119;
    /// ANIM_STD_FALL
    pub const std_fall: i32 = 120;
    /// ANIM_STD_FALL_GLIDE
    pub const std_fall_glide: i32 = 121;
    /// ANIM_STD_FALL_LAND
    pub const std_fall_land: i32 = 122;
    /// ANIM_STD_FALL_COLLAPSE
    pub const std_fall_collapse: i32 = 123;
    /// ANIM_STD_FALL_ONBACK
    pub const std_fall_onback: i32 = 124;
    /// ANIM_STD_FALL_ONFRONT
    pub const std_fall_onfront: i32 = 125;
    /// ANIM_STD_EVADE_STEP
    pub const std_evade_step: i32 = 126;
    /// ANIM_STD_EVADE_DIVE
    pub const std_evade_dive: i32 = 127;
    /// ANIM_STD_CLIMB_GRAB
    pub const std_climb_grab: i32 = 128;
    /// ANIM_STD_CLIMB_IDLE
    pub const std_climb_idle: i32 = 129;
    /// ANIM_STD_CLIMB_PULLUP
    pub const std_climb_pullup: i32 = 130;
    /// ANIM_STD_CLIMB_STANDUP
    pub const std_climb_standup: i32 = 131;
    /// ANIM_STD_CLIMB_STANDFINISH
    pub const std_climb_standfinish: i32 = 132;
    /// ANIM_STD_CLIMB_VAULTOVER
    pub const std_climb_vaultover: i32 = 133;
    /// ANIM_STD_CLIMB_VAULTFINISH
    pub const std_climb_vaultfinish: i32 = 134;
    /// ANIM_STD_XPRESS_SCRATCH
    pub const std_xpress_scratch: i32 = 135;
    /// ANIM_STD_TURN180
    pub const std_turn180: i32 = 136;
    /// ANIM_STD_TURN_L
    pub const std_turn_l: i32 = 137;
    /// ANIM_STD_TURN_R
    pub const std_turn_r: i32 = 138;
    /// ANIM_STD_ARREST
    pub const std_arrest: i32 = 139;
    /// ANIM_STD_DROWN
    pub const std_drown: i32 = 140;
    /// ANIM_STD_DUCK_COWER
    pub const std_duck_cower: i32 = 141;
    /// ANIM_STD_HANDSUP
    pub const std_handsup: i32 = 142;
    /// ANIM_STD_HANDSCOWER
    pub const std_handscower: i32 = 143;
    /// ANIM_STD_PARTIAL_FUCKU
    pub const std_partial_fucku: i32 = 144;
    /// ANIM_STD_PHONE_IN
    pub const std_phone_in: i32 = 145;
    /// ANIM_STD_PHONE_OUT
    pub const std_phone_out: i32 = 146;
    /// ANIM_STD_PHONE_TALK
    pub const std_phone_talk: i32 = 147;
    /// ANIM_STD_SEAT_DOWN
    pub const std_seat_down: i32 = 148;
    /// ANIM_STD_SEAT_UP
    pub const std_seat_up: i32 = 149;
    /// ANIM_STD_SEAT_IDLE
    pub const std_seat_idle: i32 = 150;
    /// ANIM_STD_ATM
    pub const std_atm: i32 = 151;
    /// ANIM_STD_ABSEIL
    pub const std_abseil: i32 = 152;
    /// ANIM_STD_OPENDOOR
    pub const std_opendoor: i32 = 153;
    /// ANIM_STD_FACIAL_SURPRISEPANIC
    pub const std_facial_surprisepanic: i32 = 154;
    /// ANIM_STD_FACIAL_SURPRISEMILD
    pub const std_facial_surprisemild: i32 = 155;
    /// ANIM_STD_FACIAL_CURIOSITY
    pub const std_facial_curiosity: i32 = 156;
    /// ANIM_STD_FACIAL_ANGER
    pub const std_facial_anger: i32 = 157;
    /// ANIM_STD_FACIAL_HAPPINESS
    pub const std_facial_happiness: i32 = 158;
    /// ANIM_STD_FACIAL_SADNESS
    pub const std_facial_sadness: i32 = 159;
    /// ANIM_STD_FACIAL_TALKING
    pub const std_facial_talking: i32 = 160;
    /// ANIM_STD_FACIAL_CHEWING
    pub const std_facial_chewing: i32 = 161;
    /// ANIM_DRIVE_RELAXED_TAP_L
    pub const drive_relaxed_tap_l: i32 = 162;
    /// ANIM_DRIVE_RELAXED_TAP_R
    pub const drive_relaxed_tap_r: i32 = 163;
    /// ANIM_STD_SHOVE
    pub const std_shove: i32 = 164;
    /// ANIM_STD_LOOK
    pub const std_look: i32 = 165;
    /// ANIM_STD_ENDCHAT1
    pub const std_endchat1: i32 = 166;
    /// ANIM_STD_ENDCHAT2
    pub const std_endchat2: i32 = 167;
    /// ANIM_STD_ENDCHAT3
    pub const std_endchat3: i32 = 168;
    /// ANIM_STD_CAR_SMOKING
    pub const std_car_smoking: i32 = 169;
    /// ANIM_STD_CAR_SMOKING_PASS
    pub const std_car_smoking_pass: i32 = 170;
    /// ANIM_STD_DAM_ARML_B
    pub const std_dam_arml_b: i32 = 171;
    /// ANIM_STD_DAM_ARML_F
    pub const std_dam_arml_f: i32 = 172;
    /// ANIM_STD_DAM_ARML_L
    pub const std_dam_arml_l: i32 = 173;
    /// ANIM_STD_DAM_ARMR_B
    pub const std_dam_armr_b: i32 = 174;
    /// ANIM_STD_DAM_ARMR_F
    pub const std_dam_armr_f: i32 = 175;
    /// ANIM_STD_DAM_ARMR_R
    pub const std_dam_armr_r: i32 = 176;
    /// ANIM_STD_DAM_LEGL_B
    pub const std_dam_legl_b: i32 = 177;
    /// ANIM_STD_DAM_LEGL_F
    pub const std_dam_legl_f: i32 = 178;
    /// ANIM_STD_DAM_LEGL_L
    pub const std_dam_legl_l: i32 = 179;
    /// ANIM_STD_DAM_LEGR_B
    pub const std_dam_legr_b: i32 = 180;
    /// ANIM_STD_DAM_LEGR_F
    pub const std_dam_legr_f: i32 = 181;
    /// ANIM_STD_DAM_LEGR_R
    pub const std_dam_legr_r: i32 = 182;
    /// ANIM_STD_DAM_STOMACH_B
    pub const std_dam_stomach_b: i32 = 183;
    /// ANIM_STD_DAM_STOMACH_F
    pub const std_dam_stomach_f: i32 = 184;
    /// ANIM_STD_DAM_STOMACH_L
    pub const std_dam_stomach_l: i32 = 185;
    /// ANIM_STD_DAM_STOMACH_R
    pub const std_dam_stomach_r: i32 = 186;
    /// ANIM_STD_DEAD_IN_CAR_LHS
    pub const std_dead_in_car_lhs: i32 = 187;
    /// ANIM_STD_DEAD_IN_CAR_RHS
    pub const std_dead_in_car_rhs: i32 = 188;
    /// ANIM_STD_CAR_RADIO
    pub const std_car_radio: i32 = 189;
    /// ANIM_STD_GANG_WEAPON_IDLE
    pub const std_gang_weapon_idle: i32 = 190;
    /// ANIM_STD_NUM
    pub const std_num: i32 = 191;
    /// ANIM_DOOR_OPENLEFT
    pub const door_openleft: i32 = 192;
    /// ANIM_DOOR_OPENRIGHT
    pub const door_openright: i32 = 193;
    /// ANIM_BIKE_RIDE
    pub const bike_ride: i32 = 194;
    /// ANIM_BIKE_READY
    pub const bike_ready: i32 = 195;
    /// ANIM_BIKE_LEFT
    pub const bike_left: i32 = 196;
    /// ANIM_BIKE_RIGHT
    pub const bike_right: i32 = 197;
    /// ANIM_BIKE_LEANB
    pub const bike_leanb: i32 = 198;
    /// ANIM_BIKE_LEANF
    pub const bike_leanf: i32 = 199;
    /// ANIM_BIKE_WALKBACK
    pub const bike_walkback: i32 = 200;
    /// ANIM_BIKE_HIT
    pub const bike_hit: i32 = 201;
    /// ANIM_BIKE_DRIVEBY_LHS
    pub const bike_driveby_lhs: i32 = 202;
    /// ANIM_BIKE_DRIVEBY_RHS
    pub const bike_driveby_rhs: i32 = 203;
    /// ANIM_BIKE_DRIVEBY_FORWARD
    pub const bike_driveby_forward: i32 = 204;
    /// ANIM_BIKE_RIDE_P
    pub const bike_ride_p: i32 = 205;
    /// ANIM_BIKE_BUNNYHOP
    pub const bike_bunnyhop: i32 = 206;
    /// ANIM_BIKE_PEDAL
    pub const bike_pedal: i32 = 207;
    /// ANIM_BIKE_SPRINT
    pub const bike_sprint: i32 = 208;
    /// ANIM_ATTACK_1
    pub const attack_1: i32 = 209;
    /// ANIM_ATTACK_2
    pub const attack_2: i32 = 210;
    /// ANIM_ATTACK_EXTRA1
    pub const attack_extra1: i32 = 211;
    /// ANIM_ATTACK_EXTRA2
    pub const attack_extra2: i32 = 212;
    /// ANIM_ATTACK_3
    pub const attack_3: i32 = 213;
    /// ANIM_MELEE_ATTACK_1
    pub const melee_attack_1: i32 = 214;
    /// ANIM_MELEE_ATTACK_2
    pub const melee_attack_2: i32 = 215;
    /// ANIM_MELEE_ATTACK_3
    pub const melee_attack_3: i32 = 216;
    /// ANIM_MELEE_GROUND
    pub const melee_ground: i32 = 217;
    /// ANIM_MELEE_RUNNING
    pub const melee_running: i32 = 218;
    /// ANIM_MELEE_HIT_1
    pub const melee_hit_1: i32 = 219;
    /// ANIM_MELEE_HIT_2
    pub const melee_hit_2: i32 = 220;
    /// ANIM_MELEE_HIT_3
    pub const melee_hit_3: i32 = 221;
    /// ANIM_MELEE_BLOCK
    pub const melee_block: i32 = 222;
    /// ANIM_MELEE_IDLE
    pub const melee_idle: i32 = 223;
    /// ANIM_WEAPON_ATTACK
    pub const weapon_attack: i32 = 224;
    /// ANIM_WEAPON_ATTACK_CROUCH
    pub const weapon_attack_crouch: i32 = 225;
    /// ANIM_WEAPON_RELOAD
    pub const weapon_reload: i32 = 226;
    /// ANIM_WEAPON_RELOAD_CROUCH
    pub const weapon_reload_crouch: i32 = 227;
    /// ANIM_WEAPON_THROW_START
    pub const weapon_throw_start: i32 = 228;
    /// ANIM_WEAPON_THROW_LO
    pub const weapon_throw_lo: i32 = 229;
    /// ANIM_WEAPON_THROW_HI
    pub const weapon_throw_hi: i32 = 230;
    /// ANIM_GANGDB_WINDOW_LHS
    pub const gangdb_window_lhs: i32 = 231;
    /// ANIM_GANGDB_ROOF_LHS
    pub const gangdb_roof_lhs: i32 = 232;
    /// ANIM_GANGDB_FWD_LHS
    pub const gangdb_fwd_lhs: i32 = 233;
    /// ANIM_GANGDB_BAK_LHS
    pub const gangdb_bak_lhs: i32 = 234;
    /// ANIM_GANGDB_WINDOW_RHS
    pub const gangdb_window_rhs: i32 = 235;
    /// ANIM_GANGDB_ROOF_RHS
    pub const gangdb_roof_rhs: i32 = 236;
    /// ANIM_GANGDB_FWD_RHS
    pub const gangdb_fwd_rhs: i32 = 237;
    /// ANIM_GANGDB_BAK_RHS
    pub const gangdb_bak_rhs: i32 = 238;
    /// ANIM_BEACH_LIE_MALE_1
    pub const beach_lie_male_1: i32 = 239;
    /// ANIM_BEACH_LIE_MALE_2
    pub const beach_lie_male_2: i32 = 240;
    /// ANIM_BEACH_LIE_FEMALE_1
    pub const beach_lie_female_1: i32 = 241;
    /// ANIM_BEACH_LIE_FEMALE_2
    pub const beach_lie_female_2: i32 = 242;
    /// ANIM_BEACH_LIE_FEMALE_3
    pub const beach_lie_female_3: i32 = 243;
    /// ANIM_SUNBATHE_DOWN_MALE_1
    pub const sunbathe_down_male_1: i32 = 244;
    /// ANIM_SUNBATHE_DOWN_MALE_2
    pub const sunbathe_down_male_2: i32 = 245;
    /// ANIM_SUNBATHE_DOWN_FEMALE_1
    pub const sunbathe_down_female_1: i32 = 246;
    /// ANIM_SUNBATHE_DOWN_FEMALE_2
    pub const sunbathe_down_female_2: i32 = 247;
    /// ANIM_SUNBATHE_DOWN_FEMALE_3
    pub const sunbathe_down_female_3: i32 = 248;
    /// ANIM_SUNBATHE_UP_MALE_1
    pub const sunbathe_up_male_1: i32 = 249;
    /// ANIM_SUNBATHE_UP_MALE_2
    pub const sunbathe_up_male_2: i32 = 250;
    /// ANIM_SUNBATHE_UP_FEMALE_1
    pub const sunbathe_up_female_1: i32 = 251;
    /// ANIM_SUNBATHE_UP_FEMALE_2
    pub const sunbathe_up_female_2: i32 = 252;
    /// ANIM_SUNBATHE_UP_FEMALE_3
    pub const sunbathe_up_female_3: i32 = 253;
    /// ANIM_SUNBATHE_IDLEA_MALE_1
    pub const sunbathe_idlea_male_1: i32 = 254;
    /// ANIM_SUNBATHE_IDLEB_MALE_1
    pub const sunbathe_idleb_male_1: i32 = 255;
    /// ANIM_SUNBATHE_IDLEC_MALE_1
    pub const sunbathe_idlec_male_1: i32 = 256;
    /// ANIM_SUNBATHE_IDLEA_FEMALE_1
    pub const sunbathe_idlea_female_1: i32 = 257;
    /// ANIM_SUNBATHE_IDLEB_FEMALE_1
    pub const sunbathe_idleb_female_1: i32 = 258;
    /// ANIM_SUNBATHE_IDLEC_FEMALE_1
    pub const sunbathe_idlec_female_1: i32 = 259;
    /// ANIM_MEDIC_CPR
    pub const medic_cpr: i32 = 260;
    /// ANIM_PLAYER_IDLE1
    pub const player_idle1: i32 = 261;
    /// ANIM_PLAYER_IDLE2
    pub const player_idle2: i32 = 262;
    /// ANIM_PLAYER_IDLE3
    pub const player_idle3: i32 = 263;
    /// ANIM_PLAYER_IDLE4
    pub const player_idle4: i32 = 264;
    /// ANIM_RIOT_ANGRY
    pub const riot_angry: i32 = 265;
    /// ANIM_RIOT_ANGRY_B
    pub const riot_angry_b: i32 = 266;
    /// ANIM_RIOT_CHANT
    pub const riot_chant: i32 = 267;
    /// ANIM_RIOT_PUNCHES
    pub const riot_punches: i32 = 268;
    /// ANIM_RIOT_SHOUT
    pub const riot_shout: i32 = 269;
    /// ANIM_RIOT_CHALLENGE
    pub const riot_challenge: i32 = 270;
    /// ANIM_RIOT_FUCKYOU
    pub const riot_fuckyou: i32 = 271;
    /// ANIM_STRIP_A
    pub const strip_a: i32 = 272;
    /// ANIM_STRIP_B
    pub const strip_b: i32 = 273;
    /// ANIM_STRIP_C
    pub const strip_c: i32 = 274;
    /// ANIM_STRIP_D
    pub const strip_d: i32 = 275;
    /// ANIM_STRIP_E
    pub const strip_e: i32 = 276;
    /// ANIM_STRIP_F
    pub const strip_f: i32 = 277;
    /// ANIM_STRIP_G
    pub const strip_g: i32 = 278;
    /// ANIM_GANG_TALK_A
    pub const gang_talk_a: i32 = 279;
    /// ANIM_GANG_TALK_B
    pub const gang_talk_b: i32 = 280;
    /// ANIM_GANG_TALK_C
    pub const gang_talk_c: i32 = 281;
    /// ANIM_GANG_TALK_D
    pub const gang_talk_d: i32 = 282;
    /// ANIM_GANG_TALK_E
    pub const gang_talk_e: i32 = 283;
    /// ANIM_GANG_TALK_F
    pub const gang_talk_f: i32 = 284;
    /// ANIM_GANG_TALK_G
    pub const gang_talk_g: i32 = 285;
    /// ANIM_GANG_TALK_H
    pub const gang_talk_h: i32 = 286;
    /// ANIM_GANG_DRUGS_DEAL
    pub const gang_drugs_deal: i32 = 287;
    /// ANIM_GANG_DRUGS_BUY
    pub const gang_drugs_buy: i32 = 288;
    /// ANIM_GANG_GREET_A
    pub const gang_greet_a: i32 = 289;
    /// ANIM_GANG_GREET_B
    pub const gang_greet_b: i32 = 290;
    /// ANIM_GANG_GREET_CA
    pub const gang_greet_ca: i32 = 291;
    /// ANIM_GANG_GREET_CB
    pub const gang_greet_cb: i32 = 292;
    /// ANIM_GANG_GREET_D
    pub const gang_greet_d: i32 = 293;
    /// ANIM_GANG_GREET_E
    pub const gang_greet_e: i32 = 294;
    /// ANIM_GANG_GREET_F
    pub const gang_greet_f: i32 = 295;
    /// ANIM_GANG_SHAKE_CAR
    pub const gang_shake_car: i32 = 296;
    /// ANIM_GANG_BARGE_CAR
    pub const gang_barge_car: i32 = 297;
    /// ANIM_GANG_KICK_CAR
    pub const gang_kick_car: i32 = 298;
    /// ANIM_GANG_DRINK
    pub const gang_drink: i32 = 299;
    /// ANIM_GANG_SMOKE
    pub const gang_smoke: i32 = 300;
    /// ANIM_GANG_DRINK_FAT
    pub const gang_drink_fat: i32 = 301;
    /// ANIM_GANG_SMOKE_FAT
    pub const gang_smoke_fat: i32 = 302;
    /// ANIM_GANG_CARLEAN_IN
    pub const gang_carlean_in: i32 = 303;
    /// ANIM_GANG_CARLEAN_LOOP
    pub const gang_carlean_loop: i32 = 304;
    /// ANIM_GANG_CARLEAN_OUT
    pub const gang_carlean_out: i32 = 305;
    /// ANIM_GANG_JOIN_YES
    pub const gang_join_yes: i32 = 306;
    /// ANIM_GANG_JOIN_NO
    pub const gang_join_no: i32 = 307;
    /// ANIM_ATTR_SEATSTEP_DOWN
    pub const attr_seatstep_down: i32 = 308;
    /// ANIM_ATTR_SEATSTEP_UP
    pub const attr_seatstep_up: i32 = 309;
    /// ANIM_ATTR_SEATSTEP_IDLE
    pub const attr_seatstep_idle: i32 = 310;
    /// ANIM_SWIM_BREAST
    pub const swim_breast: i32 = 311;
    /// ANIM_SWIM_CRAWL
    pub const swim_crawl: i32 = 312;
    /// ANIM_SWIM_DIVE
    pub const swim_dive: i32 = 313;
    /// ANIM_SWIM_UWATER
    pub const swim_uwater: i32 = 314;
    /// ANIM_SWIM_UWATER_IDLE
    pub const swim_uwater_idle: i32 = 315;
    /// ANIM_SWIM_JUMP
    pub const swim_jump: i32 = 316;
    /// ANIM_CARRY_PICKUP
    pub const carry_pickup: i32 = 317;
    /// ANIM_CARRY_HOLD
    pub const carry_hold: i32 = 318;
    /// ANIM_CARRY_PUTDOWN
    pub const carry_putdown: i32 = 319;
    /// ANIM_HANDSIGNAL1
    pub const handsignal1: i32 = 320;
    /// ANIM_HANDSIGNAL2
    pub const handsignal2: i32 = 321;
    /// ANIM_HANDSIGNAL3
    pub const handsignal3: i32 = 322;
    /// ANIM_HANDSIGNAL4
    pub const handsignal4: i32 = 323;
    /// ANIM_HANDSIGNAL5
    pub const handsignal5: i32 = 324;
    /// ANIM_INT_SHOP_SHELF
    pub const int_shop_shelf: i32 = 325;
    /// ANIM_INT_SHOP_PAY
    pub const int_shop_pay: i32 = 326;
    /// ANIM_INT_SHOP_SERVE
    pub const int_shop_serve: i32 = 327;
    /// ANIM_INT_OFFICE_DESK_IN
    pub const int_office_desk_in: i32 = 328;
    /// ANIM_INT_OFFICE_DESK_OUT
    pub const int_office_desk_out: i32 = 329;
    /// ANIM_INT_OFFICE_DESK_IDLELOOP
    pub const int_office_desk_idleloop: i32 = 330;
    /// ANIM_INT_OFFICE_DESK_TYPELOOP
    pub const int_office_desk_typeloop: i32 = 331;
    /// ANIM_INT_OFFICE_DESK_BOREDLOOP
    pub const int_office_desk_boredloop: i32 = 332;
    /// ANIM_INT_OFFICE_DESK_CRASH
    pub const int_office_desk_crash: i32 = 333;
    /// ANIM_INT_OFFICE_DESK_DRINK
    pub const int_office_desk_drink: i32 = 334;
    /// ANIM_INT_OFFICE_DESK_READ
    pub const int_office_desk_read: i32 = 335;
    /// ANIM_INT_OFFICE_DESK_WATCH
    pub const int_office_desk_watch: i32 = 336;
    /// ANIM_INT_BEDRM_BED_IN_L
    pub const int_bedrm_bed_in_l: i32 = 337;
    /// ANIM_INT_BEDRM_BED_LOOP_L
    pub const int_bedrm_bed_loop_l: i32 = 338;
    /// ANIM_INT_BEDRM_BED_OUT_L
    pub const int_bedrm_bed_out_l: i32 = 339;
    /// ANIM_INT_BEDRM_BED_IN_R
    pub const int_bedrm_bed_in_r: i32 = 340;
    /// ANIM_INT_BEDRM_BED_LOOP_R
    pub const int_bedrm_bed_loop_r: i32 = 341;
    /// ANIM_INT_BEDRM_BED_OUT_R
    pub const int_bedrm_bed_out_r: i32 = 342;
    /// ANIM_INT_LOUNGE_CHAIR_IN
    pub const int_lounge_chair_in: i32 = 343;
    /// ANIM_INT_LOUNGE_CHAIR_OUT
    pub const int_lounge_chair_out: i32 = 344;
    /// ANIM_INT_LOUNGE_CHAIR_LOOP
    pub const int_lounge_chair_loop: i32 = 345;
    /// ANIM_INT_KITCHEN_SINK
    pub const int_kitchen_sink: i32 = 346;
    /// ANIM_STEALTH_READY
    pub const stealth_ready: i32 = 347;
    /// ANIM_STEALTH_ATTACK
    pub const stealth_attack: i32 = 348;
    /// ANIM_STEALTH_HIT_PART1
    pub const stealth_hit_part1: i32 = 349;
    /// ANIM_STEALTH_HIT_PART2
    pub const stealth_hit_part2: i32 = 350;
    /// ANIM_VEH_ALIGN_LHS
    pub const veh_align_lhs: i32 = 351;
    /// ANIM_VEH_ALIGN_RHS
    pub const veh_align_rhs: i32 = 352;
    /// ANIM_VEH_ALIGNHI_LHS
    pub const veh_alignhi_lhs: i32 = 353;
    /// ANIM_VEH_ALIGNHI_RHS
    pub const veh_alignhi_rhs: i32 = 354;
    /// ANIM_VEH_OPEN_OUTSIDE_FRONT_LHS
    pub const veh_open_outside_front_lhs: i32 = 355;
    /// ANIM_VEH_OPEN_OUTSIDE_FRONT_RHS
    pub const veh_open_outside_front_rhs: i32 = 356;
    /// ANIM_VEH_OPEN_OUTSIDE_REAR_LHS
    pub const veh_open_outside_rear_lhs: i32 = 357;
    /// ANIM_VEH_OPEN_OUTSIDE_REAR_RHS
    pub const veh_open_outside_rear_rhs: i32 = 358;
    /// ANIM_VEH_GETIN_FRONT_LHS
    pub const veh_getin_front_lhs: i32 = 359;
    /// ANIM_VEH_GETIN_FRONT_RHS
    pub const veh_getin_front_rhs: i32 = 360;
    /// ANIM_VEH_GETIN_REAR_LHS
    pub const veh_getin_rear_lhs: i32 = 361;
    /// ANIM_VEH_GETIN_REAR_RHS
    pub const veh_getin_rear_rhs: i32 = 362;
    /// ANIM_VEH_GETIN_WINDOW
    pub const veh_getin_window: i32 = 363;
    /// ANIM_VEH_PULLOUT_LHS
    pub const veh_pullout_lhs: i32 = 364;
    /// ANIM_VEH_PULLOUT_RHS
    pub const veh_pullout_rhs: i32 = 365;
    /// ANIM_VEH_PULLOUT_WINDOW
    pub const veh_pullout_window: i32 = 366;
    /// ANIM_VEH_CLOSE_INSIDE_FRONT_LHS
    pub const veh_close_inside_front_lhs: i32 = 367;
    /// ANIM_VEH_CLOSE_INSIDE_FRONT_RHS
    pub const veh_close_inside_front_rhs: i32 = 368;
    /// ANIM_VEH_CLOSE_INSIDE_REAR_LHS
    pub const veh_close_inside_rear_lhs: i32 = 369;
    /// ANIM_VEH_CLOSE_INSIDE_REAR_RHS
    pub const veh_close_inside_rear_rhs: i32 = 370;
    /// ANIM_VEH_SHUFFLE_LHS
    pub const veh_shuffle_lhs: i32 = 371;
    /// ANIM_VEH_SHUFFLE_RHS
    pub const veh_shuffle_rhs: i32 = 372;
    /// ANIM_VEH_GETOUT_FRONT_LHS
    pub const veh_getout_front_lhs: i32 = 373;
    /// ANIM_VEH_GETOUT_FRONT_RHS
    pub const veh_getout_front_rhs: i32 = 374;
    /// ANIM_VEH_GETOUT_REAR_LHS
    pub const veh_getout_rear_lhs: i32 = 375;
    /// ANIM_VEH_GETOUT_REAR_RHS
    pub const veh_getout_rear_rhs: i32 = 376;
    /// ANIM_VEH_GETOUT_WINDOW
    pub const veh_getout_window: i32 = 377;
    /// ANIM_VEH_JACKED_LHS
    pub const veh_jacked_lhs: i32 = 378;
    /// ANIM_VEH_JACKED_RHS
    pub const veh_jacked_rhs: i32 = 379;
    /// ANIM_VEH_CLOSE_OUTSIDE_FRONT_LHS
    pub const veh_close_outside_front_lhs: i32 = 380;
    /// ANIM_VEH_CLOSE_OUTSIDE_FRONT_RHS
    pub const veh_close_outside_front_rhs: i32 = 381;
    /// ANIM_VEH_CLOSE_OUTSIDE_REAR_LHS
    pub const veh_close_outside_rear_lhs: i32 = 382;
    /// ANIM_VEH_CLOSE_OUTSIDE_REAR_RHS
    pub const veh_close_outside_rear_rhs: i32 = 383;
    /// ANIM_VEH_JUMPOUT_LHS
    pub const veh_jumpout_lhs: i32 = 384;
    /// ANIM_VEH_JUMPOUT_RHS
    pub const veh_jumpout_rhs: i32 = 385;
    /// ANIM_VEH_CLOSE_DOOR_ROLLING
    pub const veh_close_door_rolling: i32 = 386;
    /// ANIM_VEH_FALL_OUT_LHS
    pub const veh_fall_out_lhs: i32 = 387;
    /// ANIM_VEH_FALL_OUT_RHS
    pub const veh_fall_out_rhs: i32 = 388;
    /// ANIM_VEH_OPEN_OUTSIDE_LOCKED_LHS
    pub const veh_open_outside_locked_lhs: i32 = 389;
    /// ANIM_VEH_OPEN_OUTSIDE_LOCKED_RHS
    pub const veh_open_outside_locked_rhs: i32 = 390;
}

/// animation groups
pub mod anim_groups {
    /// ANIM_STD_PED
    pub const std_ped: i32 = 0;
    /// ANIM_STD_DOOR
    pub const std_door: i32 = 1;
    /// ANIM_BIKE_PED
    pub const bike_ped: i32 = 2;
    /// ANIM_BIKEV_PED
    pub const bikev_ped: i32 = 3;
    /// ANIM_BIKEH_PED
    pub const bikeh_ped: i32 = 4;
    /// ANIM_BIKED_PED
    pub const biked_ped: i32 = 5;
    /// ANIM_BIKEW_PED
    pub const bikew_ped: i32 = 6;
    /// ANIM_BMX_PED
    pub const bmx_ped: i32 = 7;
    /// ANIM_MTB_PED
    pub const mtb_ped: i32 = 8;
    /// ANIM_CHOPPA_PED
    pub const choppa_ped: i32 = 9;
    /// ANIM_QUAD_PED
    pub const quad_ped: i32 = 10;
    /// ANIM_ATTACK_PYTHON
    pub const attack_python: i32 = 11;
    /// ANIM_ATTACK_PYTHON_POOR
    pub const attack_python_poor: i32 = 12;
    /// ANIM_ATTACK_COLT45
    pub const attack_colt45: i32 = 13;
    /// ANIM_ATTACK_COLT45_COP
    pub const attack_colt45_cop: i32 = 14;
    /// ANIM_ATTACK_COLT45_PRO
    pub const attack_colt45_pro: i32 = 15;
    /// ANIM_ATTACK_SAWNOFF
    pub const attack_sawnoff: i32 = 16;
    /// ANIM_ATTACK_SAWNOFF_PRO
    pub const attack_sawnoff_pro: i32 = 17;
    /// ANIM_ATTACK_SILENCED
    pub const attack_silenced: i32 = 18;
    /// ANIM_ATTACK_SHOTGUN
    pub const attack_shotgun: i32 = 19;
    /// ANIM_ATTACK_SHOTGUN_POOR
    pub const attack_shotgun_poor: i32 = 20;
    /// ANIM_ATTACK_BUDDYSGUN
    pub const attack_buddysgun: i32 = 21;
    /// ANIM_ATTACK_BUDDY_POOR
    pub const attack_buddy_poor: i32 = 22;
    /// ANIM_ATTACK_UZI
    pub const attack_uzi: i32 = 23;
    /// ANIM_ATTACK_UZI_POOR
    pub const attack_uzi_poor: i32 = 24;
    /// ANIM_ATTACK_RIFLE
    pub const attack_rifle: i32 = 25;
    /// ANIM_ATTACK_RIFLE_POOR
    pub const attack_rifle_poor: i32 = 26;
    /// ANIM_ATTACK_SNIPER
    pub const attack_sniper: i32 = 27;
    /// ANIM_ATTACK_GRENADE
    pub const attack_grenade: i32 = 28;
    /// ANIM_ATTACK_FLAME
    pub const attack_flame: i32 = 29;
    /// ANIM_ATTACK_ROCKET
    pub const attack_rocket: i32 = 30;
    /// ANIM_ATTACK_SPRAYCAN
    pub const attack_spraycan: i32 = 31;
    /// ANIM_ATTACK_GOGGLES
    pub const attack_goggles: i32 = 32;
    /// ANIM_MELEE_UNARMED_1
    pub const melee_unarmed_1: i32 = 33;
    /// ANIM_MELEE_UNARMED_2
    pub const melee_unarmed_2: i32 = 34;
    /// ANIM_MELEE_UNARMED_3
    pub const melee_unarmed_3: i32 = 35;
    /// ANIM_MELEE_UNARMED_4
    pub const melee_unarmed_4: i32 = 36;
    /// ANIM_MELEE_BBBAT_1
    pub const melee_bbbat_1: i32 = 37;
    /// ANIM_MELEE_GOLFCLUB_1
    pub const melee_golfclub_1: i32 = 38;
    /// ANIM_MELEE_KNIFE_1
    pub const melee_knife_1: i32 = 39;
    /// ANIM_MELEE_SWORD_1
    pub const melee_sword_1: i32 = 40;
    /// ANIM_MELEE_DILDO
    pub const melee_dildo: i32 = 41;
    /// ANIM_MELEE_FLOWERS
    pub const melee_flowers: i32 = 42;
    /// ANIM_MELEE_CHAINSAW
    pub const melee_chainsaw: i32 = 43;
    /// ANIM_MELEE_KICK_STD
    pub const melee_kick_std: i32 = 44;
    /// ANIM_MELEE_PISTOLWHIP
    pub const melee_pistolwhip: i32 = 45;
    /// ANIM_MEDIC_PED
    pub const medic_ped: i32 = 46;
    /// ANIM_BEACH_PED
    pub const beach_ped: i32 = 47;
    /// ANIM_SUNBATHE_PED
    pub const sunbathe_ped: i32 = 48;
    /// ANIM_PLAYER_IDLES_PED
    pub const player_idles_ped: i32 = 49;
    /// ANIM_RIOT_PED
    pub const riot_ped: i32 = 50;
    /// ANIM_STRIPPER_PED
    pub const stripper_ped: i32 = 51;
    /// ANIM_GANG_PED
    pub const gang_ped: i32 = 52;
    /// ANIM_ATTR_PED
    pub const attr_ped: i32 = 53;
    /// ANIM_PLAYER_PED
    pub const player_ped: i32 = 54;
    /// ANIM_PLAYER_FAT_PED
    pub const player_fat_ped: i32 = 55;
    /// ANIM_PLAYER_MUSCLE_PED
    pub const player_muscle_ped: i32 = 56;
    /// ANIM_PLAYER_ROCKET_PED
    pub const player_rocket_ped: i32 = 57;
    /// ANIM_PLAYER_FAT_ROCKET_PED
    pub const player_fat_rocket_ped: i32 = 58;
    /// ANIM_PLAYER_MUSCLE_ROCKET_PED
    pub const player_muscle_rocket_ped: i32 = 59;
    /// ANIM_PLAYER_2ARMED_PED
    pub const player_2armed_ped: i32 = 60;
    /// ANIM_PLAYER_FAT_2ARMED_PED
    pub const player_fat_2armed_ped: i32 = 61;
    /// ANIM_PLAYER_MUSCLE_2ARMED_PED
    pub const player_muscle_2armed_ped: i32 = 62;
    /// ANIM_PLAYER_BBBAT_PED
    pub const player_bbbat_ped: i32 = 63;
    /// ANIM_PLAYER_FAT_BBBAT_PED
    pub const player_fat_bbbat_ped: i32 = 64;
    /// ANIM_PLAYER_MUSCLE_BBBAT_PED
    pub const player_muscle_bbbat_ped: i32 = 65;
    /// ANIM_PLAYER_CHAINSAW_PED
    pub const player_chainsaw_ped: i32 = 66;
    /// ANIM_PLAYER_FAT_CHAINSAW_PED
    pub const player_fat_chainsaw_ped: i32 = 67;
    /// ANIM_PLAYER_MUSCLE_CHAINSAW_PED
    pub const player_muscle_chainsaw_ped: i32 = 68;
    /// ANIM_PLAYER_SNEAK_PED
    pub const player_sneak_ped: i32 = 69;
    /// ANIM_PLAYER_JETPACK_PED
    pub const player_jetpack_ped: i32 = 70;
    /// ANIM_SWIM_PED
    pub const swim_ped: i32 = 71;
    /// ANIM_GANG_DRIVEBY
    pub const gang_driveby: i32 = 72;
    /// ANIM_BIKE_DRIVEBY
    pub const bike_driveby: i32 = 73;
    /// ANIM_COP_DRIVEBY
    pub const cop_driveby: i32 = 74;
    /// ANIM_QUAD_DRIVEBY
    pub const quad_driveby: i32 = 75;
    /// ANIM_PLAYER_FAT_TIRED_PED
    pub const player_fat_tired_ped: i32 = 76;
    /// ANIM_HANDSIGNAL_PED
    pub const handsignal_ped: i32 = 77;
    /// ANIM_HANDSIGNAL_PEDL
    pub const handsignal_pedl: i32 = 78;
    /// ANIM_HANDSIGNAL_LHAND
    pub const handsignal_lhand: i32 = 79;
    /// ANIM_HANDSIGNAL_RHAND
    pub const handsignal_rhand: i32 = 80;
    /// ANIM_CARRY_BOX
    pub const carry_box: i32 = 81;
    /// ANIM_CARRY_BOX_05
    pub const carry_box_05: i32 = 82;
    /// ANIM_CARRY_BOX_105
    pub const carry_box_105: i32 = 83;
    /// ANIM_INT_HOUSE_PED
    pub const int_house_ped: i32 = 84;
    /// ANIM_INT_OFFICE_PED
    pub const int_office_ped: i32 = 85;
    /// ANIM_INT_SHOP_PED
    pub const int_shop_ped: i32 = 86;
    /// ANIM_STEALTH_KNIFE
    pub const stealth_knife: i32 = 87;
    /// ANIM_VEH_STD
    pub const veh_std: i32 = 88;
    /// ANIM_VEH_LOW
    pub const veh_low: i32 = 89;
    /// ANIM_VEH_TRK
    pub const veh_trk: i32 = 90;
    /// ANIM_VEH_BIKESTD
    pub const veh_bikestd: i32 = 91;
    /// ANIM_VEH_BIKESPORT
    pub const veh_bikesport: i32 = 92;
    /// ANIM_VEH_BIKEVESPA
    pub const veh_bikevespa: i32 = 93;
    /// ANIM_VEH_BIKEHARLEY
    pub const veh_bikeharley: i32 = 94;
    /// ANIM_VEH_BIKEDIRT
    pub const veh_bikedirt: i32 = 95;
    /// ANIM_VEH_BIKEWAYF
    pub const veh_bikewayf: i32 = 96;
    /// ANIM_VEH_BIKEBMX
    pub const veh_bikebmx: i32 = 97;
    /// ANIM_VEH_BIKEMTB
    pub const veh_bikemtb: i32 = 98;
    /// ANIM_VEH_BIKECHOPPA
    pub const veh_bikechoppa: i32 = 99;
    /// ANIM_VEH_BIKEQUAD
    pub const veh_bikequad: i32 = 100;
    /// ANIM_VEH_VAN
    pub const veh_van: i32 = 101;
    /// ANIM_VEH_RUSTLER
    pub const veh_rustler: i32 = 102;
    /// ANIM_VEH_COACH
    pub const veh_coach: i32 = 103;
    /// ANIM_VEH_BUS
    pub const veh_bus: i32 = 104;
    /// ANIM_VEH_DOZER
    pub const veh_dozer: i32 = 105;
    /// ANIM_VEH_KART
    pub const veh_kart: i32 = 106;
    /// ANIM_VEH_CONVERTIBLE
    pub const veh_convertible: i32 = 107;
    /// ANIM_VEH_MTRUCK
    pub const veh_mtruck: i32 = 108;
    /// ANIM_VEH_TRAINCARRIAGE
    pub const veh_traincarriage: i32 = 109;
    /// ANIM_VEH_STD_HIGH
    pub const veh_std_high: i32 = 110;
    /// ANIM_VEH_STD_VORTEX
    pub const veh_std_vortex: i32 = 111;
    /// ANIM_VEH_TANK
    pub const veh_tank: i32 = 112;
    /// ANIM_VEH_BFINJ
    pub const veh_bfinj: i32 = 113;
    /// ANIM_VEH_LEAR
    pub const veh_lear: i32 = 114;
    /// ANIM_VEH_HARRIER
    pub const veh_harrier: i32 = 115;
    /// ANIM_VEH_STD_UPRIGHT
    pub const veh_std_upright: i32 = 116;
    /// ANIM_VEH_NEVADA
    pub const veh_nevada: i32 = 117;
    /// ANIM_NUM_ASSOCGROUPS
    pub const num_assocgroups: i32 = 118;
}

/// Each set's entries, in the game's order (`models::SET` for the models).
pub mod sets {
    /// weapon types, as the game's weapon.dat and its scripts number them
    pub const weapon_types: &[(&str, i32)] = &[
    ("unarmed", 0),
    ("brassknuckle", 1),
    ("golfclub", 2),
    ("nightstick", 3),
    ("knife", 4),
    ("baseballbat", 5),
    ("shovel", 6),
    ("pool_cue", 7),
    ("katana", 8),
    ("chainsaw", 9),
    ("dildo1", 10),
    ("dildo2", 11),
    ("vibe1", 12),
    ("vibe2", 13),
    ("flowers", 14),
    ("cane", 15),
    ("grenade", 16),
    ("teargas", 17),
    ("molotov", 18),
    ("rocket", 19),
    ("rocket_hs", 20),
    ("freefall_bomb", 21),
    ("pistol", 22),
    ("pistol_silenced", 23),
    ("desert_eagle", 24),
    ("shotgun", 25),
    ("sawnoff_shotgun", 26),
    ("spas12_shotgun", 27),
    ("micro_uzi", 28),
    ("mp5", 29),
    ("ak47", 30),
    ("m4", 31),
    ("tec9", 32),
    ("countryrifle", 33),
    ("sniperrifle", 34),
    ("rocketlauncher", 35),
    ("rocketlauncher_hs", 36),
    ("flamethrower", 37),
    ("minigun", 38),
    ("remote_satchel_charge", 39),
    ("detonator", 40),
    ("spraycan", 41),
    ("extinguisher", 42),
    ("camera", 43),
    ("nightvision", 44),
    ("infrared", 45),
    ("parachute", 46),
    ("last_weapontype", 47),
    ("armour", 48),
    ("rammedbycar", 49),
    ("runoverbycar", 50),
    ("explosion", 51),
    ("uzi_driveby", 52),
    ("drowning", 53),
    ("fall", 54),
    ("unidentified", 55),
    ("anymelee", 56),
    ("anyweapon", 57),
    ("flare", 58),
    ];
    /// the slots a ped carries weapons in
    pub const weapon_slots: &[(&str, i32)] = &[
    ("unarmed", 0),
    ("melee", 1),
    ("handgun", 2),
    ("shotgun", 3),
    ("smg", 4),
    ("rifle", 5),
    ("sniper", 6),
    ("heavy", 7),
    ("thrown", 8),
    ("special", 9),
    ("gift", 10),
    ("parachute", 11),
    ("weaponslop_type_detonator", 12),
    ];
    /// weapon skill levels
    pub const weapon_skills: &[(&str, i32)] = &[
    ("poor", 0),
    ("std", 1),
    ("pro", 2),
    ("special", 3),
    ("max_number", 4),
    ];
    /// how a weapon fires
    pub const fire_types: &[(&str, i32)] = &[
    ("melee", 0),
    ("instant_hit", 1),
    ("projectile", 2),
    ("area_effect", 3),
    ("camera", 4),
    ("use_", 5),
    ("last_firetype", 6),
    ];
    /// a weapon's state (ready, firing, reloading...)
    pub const weapon_states: &[(&str, i32)] = &[
    ("ready", 0),
    ("firing", 1),
    ("reloading", 2),
    ("out_of_ammo", 3),
    ("melee_madecontact", 4),
    ];
    /// explosion types
    pub const explosion_types: &[(&str, i32)] = &[
    ("grenade", 0),
    ("molotov", 1),
    ("rocket", 2),
    ("rocket_weak", 3),
    ("car", 4),
    ("car_quick", 5),
    ("boat", 6),
    ("heli", 7),
    ("mine", 8),
    ("object", 9),
    ("tank_grenade", 10),
    ("small", 11),
    ("tiny", 12),
    ("exp_last_explosiontype", 13),
    ];
    /// ped types (the player, civilians, cops, the gangs: gang1 to gang10)
    pub const ped_types: &[(&str, i32)] = &[
    ("player1", 0),
    ("player2", 1),
    ("player_network", 2),
    ("player_unused", 3),
    ("civmale", 4),
    ("civfemale", 5),
    ("cop", 6),
    ("gang1", 7),
    ("gang2", 8),
    ("gang3", 9),
    ("gang4", 10),
    ("gang5", 11),
    ("gang6", 12),
    ("gang7", 13),
    ("gang8", 14),
    ("gang9", 15),
    ("gang10", 16),
    ("dealer", 17),
    ("medic", 18),
    ("fire", 19),
    ("criminal", 20),
    ("bum", 21),
    ("prostitute", 22),
    ("special", 23),
    ("mission1", 24),
    ("mission2", 25),
    ("mission3", 26),
    ("mission4", 27),
    ("mission5", 28),
    ("mission6", 29),
    ("mission7", 30),
    ("mission8", 31),
    ("last_pedtype", 32),
    ];
    /// the ped stat sets of pedstats.dat
    pub const ped_stats: &[(&str, i32)] = &[
    ("player", 0),
    ("cop", 1),
    ("medic", 2),
    ("fire", 3),
    ("gang1", 4),
    ("gang2", 5),
    ("gang3", 6),
    ("gang4", 7),
    ("gang5", 8),
    ("gang6", 9),
    ("gang7", 10),
    ("gang8", 11),
    ("gang9", 12),
    ("gang10", 13),
    ("street_guy", 14),
    ("suit_guy", 15),
    ("sensible_guy", 16),
    ("geek_guy", 17),
    ("old_guy", 18),
    ("tough_guy", 19),
    ("street_girl", 20),
    ("suit_girl", 21),
    ("sensible_girl", 22),
    ("geek_girl", 23),
    ("old_girl", 24),
    ("tough_girl", 25),
    ("tramp_male", 26),
    ("tramp_female", 27),
    ("tourist", 28),
    ("prostitute", 29),
    ("criminal", 30),
    ("busker", 31),
    ("taxidriver", 32),
    ("psycho", 33),
    ("steward", 34),
    ("sportsfan", 35),
    ("shopper", 36),
    ("oldshopper", 37),
    ("beach_guy", 38),
    ("beach_girl", 39),
    ("skater", 40),
    ("std_mission", 41),
    ("coward", 42),
    ("num", 43),
    ];
    /// how one ped type regards another
    pub const acquaintances: &[(&str, i32)] = &[
    ("respect", 0),
    ("like", 1),
    ("ignore", 2),
    ("dislike", 3),
    ("hate", 4),
    ("max_num_acquaintance_types", 5),
    ];
    /// kinds of cop
    pub const cop_types: &[(&str, i32)] = &[
    ("normal", 0),
    ("motorcycle", 1),
    ("swat", 2),
    ("heli_swat", 3),
    ("fbi", 4),
    ("army", 5),
    ("miamivice", 6),
    ("rural", 7),
    ];
    /// what a ped is doing
    pub const ped_states: &[(&str, i32)] = &[
    ("none", 0),
    ("idle", 1),
    ("look_entity", 2),
    ("look_heading", 3),
    ("wander_range", 4),
    ("wander_path", 5),
    ("seek_position", 6),
    ("seek_entity", 7),
    ("flee_position", 8),
    ("flee_entity", 9),
    ("pursue", 10),
    ("follow_path", 11),
    ("sniper_mode", 12),
    ("rocketlauncher_mode", 13),
    ("dummy", 14),
    ("pause", 15),
    ("attack", 16),
    ("fight", 17),
    ("face_phone", 18),
    ("make_phonecall", 19),
    ("chat", 20),
    ("mug", 21),
    ("aimgun", 22),
    ("ai_control", 23),
    ("seek_car", 24),
    ("seek_boat_position", 25),
    ("follow_route", 26),
    ("cpr", 27),
    ("solicit", 28),
    ("buy_ice_cream", 29),
    ("investigate_event", 30),
    ("evade_step", 31),
    ("on_fire", 32),
    ("sunbathe", 33),
    ("flash", 34),
    ("jog", 35),
    ("answer_mobile", 36),
    ("hang_out", 37),
    ("states_no_ai", 38),
    ("abseil_from_heli", 39),
    ("sit", 40),
    ("jump", 41),
    ("fall", 42),
    ("getup", 43),
    ("stagger", 44),
    ("evade_dive", 45),
    ("states_can_shoot", 46),
    ("enter_train", 47),
    ("exit_train", 48),
    ("arrest_player", 49),
    ("driving", 50),
    ("passenger", 51),
    ("taxi_passenger", 52),
    ("open_door", 53),
    ("die", 54),
    ("dead", 55),
    ("die_by_stealth", 56),
    ("carjack", 57),
    ("dragged_from_car", 58),
    ("enter_car", 59),
    ("steal_car", 60),
    ("exit_car", 61),
    ("hands_up", 62),
    ("arrested", 63),
    ("deploy_stinger", 64),
    ("num_states", 65),
    ];
    /// how a ped is moving
    pub const move_states: &[(&str, i32)] = &[
    ("none", 0),
    ("still", 1),
    ("turn_l", 2),
    ("turn_r", 3),
    ("walk", 4),
    ("jog", 5),
    ("run", 6),
    ("sprint", 7),
    ];
    /// fighting styles and their combos
    pub const melee_combos: &[(&str, i32)] = &[
    ("idle", 0),
    ("move_", 1),
    ("block", 2),
    ("end_", 3),
    ("unarmed_1", 4),
    ("unarmed_2", 5),
    ("unarmed_3", 6),
    ("unarmed_4", 7),
    ("bballbat", 8),
    ("knife", 9),
    ("golfclub", 10),
    ("sword", 11),
    ("chainsaw", 12),
    ("dildo", 13),
    ("flowers", 14),
    ("kick_std", 15),
    ("pistol_whip", 16),
    ("num", 17),
    ];
    /// drive-by styles
    pub const driveby_styles: &[(&str, i32)] = &[
    ("fixed_lhs", 0),
    ("fixed_rhs", 1),
    ("start_from_lhs", 2),
    ("start_from_rhs", 3),
    ("ai_side", 4),
    ("fixed_fwd", 5),
    ("fixed_bak", 6),
    ("ai_fwd_bak", 7),
    ("ai_all_dirn", 8),
    ];
    /// the player's clothes slots (models)
    pub const clothes_models: &[(&str, i32)] = &[
    ("shirt", 0),
    ("head", 1),
    ("hands", 2),
    ("trousers", 3),
    ("shoes", 4),
    ("necklace", 5),
    ("watch", 6),
    ("glasses", 7),
    ("hat", 8),
    ("extra1", 9),
    ("max_models", 10),
    ];
    /// the player's clothes slots (textures)
    pub const clothes_textures: &[(&str, i32)] = &[
    ("shirt", 0),
    ("head", 1),
    ("trousers", 2),
    ("shoes", 3),
    ("tattoos1", 4),
    ("tattoos2", 5),
    ("tattoos3", 6),
    ("tattoos4", 7),
    ("tattoos5", 8),
    ("tattoos6", 9),
    ("tattoos7", 10),
    ("tattoos8", 11),
    ("tattoos9", 12),
    ("necklace", 13),
    ("watch", 14),
    ("glasses", 15),
    ("hat", 16),
    ("extra1", 17),
    ("clothes_max_textures", 18),
    ];
    /// how clothes replace each other
    pub const clothes_rules: &[(&str, i32)] = &[
    ("cutscene_replace", 0),
    ("clothes_replace", 1),
    ("clothes_texture", 2),
    ("hide_clothes", 3),
    ("ignore_remove", 4),
    ("ignore_add", 5),
    ("exclusive_remove", 6),
    ("exclusive_add", 7),
    ];
    /// the parts of a ped a hit can land on
    pub const ped_pieces: &[(&str, i32)] = &[
    ("leg", 0),
    ("mid", 1),
    ("head", 2),
    ("ped_sphere_chest", 3),
    ("ped_sphere_midsection", 4),
    ("ped_sphere_upperarm_l", 5),
    ("ped_sphere_upperarm_r", 6),
    ("ped_sphere_leg_l", 7),
    ("ped_sphere_leg_r", 8),
    ("ped_sphere_head", 9),
    ];
    /// stat IDs (floats from 0, integers from first_int_stat), as the stats menu and scripts number them
    pub const stats: &[(&str, i32)] = &[
    ("progress_made", 0),
    ("total_progress", 1),
    ("longest_basketball", 2),
    ("dist_foot", 3),
    ("dist_car", 4),
    ("dist_bike", 5),
    ("dist_boat", 6),
    ("dist_golf_cart", 7),
    ("dist_helicoptor", 8),
    ("dist_plane", 9),
    ("longest_wheelie_dist", 10),
    ("longest_stoppie_dist", 11),
    ("longest_2wheel_dist", 12),
    ("weapon_budget", 13),
    ("fashion_budget", 14),
    ("property_budget", 15),
    ("spraying_budget", 16),
    ("longest_wheelie_time", 17),
    ("longest_stoppie_time", 18),
    ("longest_2wheel_time", 19),
    ("food_budget", 20),
    ("fat", 21),
    ("stamina", 22),
    ("body_muscle", 23),
    ("max_health", 24),
    ("sex_appeal", 25),
    ("dist_swimming", 26),
    ("dist_cycle", 27),
    ("dist_treadmill", 28),
    ("dist_excersise_bike", 29),
    ("tattoo_budget", 30),
    ("hairdressing_budget", 31),
    ("not_used_float_6", 32),
    ("prostitute_budget", 33),
    ("not_used_float_2", 34),
    ("money_spent_gambling", 35),
    ("money_made_pimping", 36),
    ("money_won_gambling", 37),
    ("biggest_gambling_win", 38),
    ("biggest_gambling_loss", 39),
    ("largest_burglary_swag", 40),
    ("money_made_burglary", 41),
    ("not_used_float_3", 42),
    ("not_used_float_4", 43),
    ("longest_treadmill_time", 44),
    ("longest_excersise_bike_time", 45),
    ("heaviest_weight_bench_press", 46),
    ("heaviest_weight_dumbells", 47),
    ("best_time_hotring", 48),
    ("best_time_bmx", 49),
    ("not_used_int_11", 50),
    ("longest_chase_time", 51),
    ("last_chase_time", 52),
    ("wage_bill", 53),
    ("strip_club_budget", 54),
    ("car_mod_budget", 55),
    ("time_spent_shopping", 56),
    ("not_used_int_1", 57),
    ("not_used_int_3", 58),
    ("not_used_int_4", 59),
    ("not_used_int_19", 60),
    ("not_used_int_5", 61),
    ("total_shopping_budget", 62),
    ("time_spent_underwater", 63),
    ("respect_total", 64),
    ("respect_girlfriend", 65),
    ("respect_clothes", 66),
    ("respect_fitness", 67),
    ("respect", 68),
    ("weapontype_pistol_skill", 69),
    ("weapontype_pistol_silenced_skill", 70),
    ("weapontype_desert_eagle_skill", 71),
    ("weapontype_shotgun_skill", 72),
    ("weapontype_sawnoff_shotgun_skill", 73),
    ("weapontype_spas12_shotgun_skill", 74),
    ("weapontype_micro_uzi_skill", 75),
    ("weapontype_mp5_skill", 76),
    ("weapontype_ak47_skill", 77),
    ("weapontype_m4_skill", 78),
    ("weapontype_sniperrifle_skill", 79),
    ("sex_appeal_clothes", 80),
    ("gambling", 81),
    ("max_float_stats", 82),
    ("people_killed_by_others", 120),
    ("people_killed_by_player", 121),
    ("cars_destroyed", 122),
    ("boats_destroyed", 123),
    ("helicoptors_destroyed", 124),
    ("property_destroyed", 125),
    ("rounds_fired", 126),
    ("explosives_used", 127),
    ("bullets_hit", 128),
    ("tyres_popped", 129),
    ("heads_popped", 130),
    ("wanted_stars_attained", 131),
    ("wanted_stars_evaded", 132),
    ("times_arrested", 133),
    ("days_passed", 134),
    ("times_died", 135),
    ("times_saved", 136),
    ("times_cheated", 137),
    ("sprayings", 138),
    ("max_jump_distance", 139),
    ("max_jump_height", 140),
    ("max_jump_flips", 141),
    ("max_jump_spins", 142),
    ("best_stunt", 143),
    ("unique_jumps_found", 144),
    ("unique_jumps_done", 145),
    ("missions_attempted", 146),
    ("missions_passed", 147),
    ("total_missions", 148),
    ("taxi_money_made", 149),
    ("passengers_delivered_in_taxi", 150),
    ("lives_saved", 151),
    ("criminals_caught", 152),
    ("fires_extinguished", 153),
    ("pizzas_delivered", 154),
    ("assassinations", 155),
    ("latest_dance_score", 156),
    ("vigilante_level", 157),
    ("ambulance_level", 158),
    ("firefighter_level", 159),
    ("driving_skill", 160),
    ("truck_missions_passed", 161),
    ("truck_money_made", 162),
    ("recruited_gang_members_killed", 163),
    ("armour", 164),
    ("energy", 165),
    ("photos_taken", 166),
    ("kill_frenzies_attempted", 167),
    ("kill_frenzies_passed", 168),
    ("flight_time", 169),
    ("times_drowned", 170),
    ("num_girls_pimped", 171),
    ("best_position_hotring", 172),
    ("flight_time_jetpack", 173),
    ("shooting_range_score", 174),
    ("valet_cars_parked", 175),
    ("kills_since_last_checkpoint", 176),
    ("total_legitimate_kills", 177),
    ("bloodring_kills", 178),
    ("bloodring_time", 179),
    ("no_more_hurricanes", 180),
    ("cities_passed", 181),
    ("police_bribes", 182),
    ("cars_stolen", 183),
    ("current_girlfriends", 184),
    ("bad_dates", 185),
    ("girls_dated", 186),
    ("times_scored_with_girl", 187),
    ("dates", 188),
    ("girls_dumped", 189),
    ("times_visited_prostitute", 190),
    ("houses_burgled", 191),
    ("safes_cracked", 192),
    ("not_used_int_2", 193),
    ("stolen_items_sold", 194),
    ("eight_balls_in_pool", 195),
    ("wins_in_pool", 196),
    ("losses_in_pool", 197),
    ("visits_to_gym", 198),
    ("not_used_int_6", 199),
    ("meals_eaten", 200),
    ("quarry_money_made", 201),
    ("quarry_completion_time", 202),
    ("not_used_int_7", 203),
    ("not_used_int_8", 204),
    ("highest_ped_kills_on_spree", 205),
    ("highest_police_kills_on_spree", 206),
    ("highest_civ_vehicles_destroyed_on_spree", 207),
    ("highest_cop_vehicles_destroyed_on_spree", 208),
    ("highest_tanks_destroyed_on_spree", 209),
    ("pimping_level", 210),
    ("kickstart_best_score", 211),
    ("best_lap_time_hotring", 212),
    ("vehicles_exported", 213),
    ("vehicles_imported", 214),
    ("highest_score_in_basketball_challenge", 215),
    ("fires_started", 216),
    ("drugs_sold", 217),
    ("drugs_bought", 218),
    ("best_lap_time_dirttrack", 219),
    ("best_time_dirttrack", 220),
    ("best_position_dirttrack", 221),
    ("best_time_nrg", 222),
    ("flying_skill", 223),
    ("respect_mission", 224),
    ("underwater_breath_stamina", 225),
    ("gore_rating_level", 226),
    ("sex_rating_level", 227),
    ("respect_mission_total", 228),
    ("bike_skill", 229),
    ("cycle_skill", 230),
    ("snapshots_taken", 231),
    ("total_snapshots", 232),
    ("luck", 233),
    ("territories_taken_over", 234),
    ("territories_lost", 235),
    ("number_territories_held", 236),
    ("highest_number_territories_held", 237),
    ("number_gang_members_recruited", 238),
    ("number_enemy_gang_members_killed", 239),
    ("number_friendly_gang_members_killed", 240),
    ("horseshoes_collected", 241),
    ("total_horseshoes", 242),
    ("oysters_collected", 243),
    ("total_oysters", 244),
    ("calories", 245),
    ("p2_rampage_best_time", 246),
    ("p2_cars_rampage_best_time", 247),
    ("p2_peds_rampage_best_time", 248),
    ("p2_heli_rampage_best_time", 249),
    ("p2_bike_rampage_best_time", 250),
    ("keepie_uppy_best_time", 251),
    ("girlfriend_denise", 252),
    ("girlfriend_michelle", 253),
    ("girlfriend_helena", 254),
    ("girlfriend_barbara", 255),
    ("girlfriend_katie", 256),
    ("girlfriend_millie", 257),
    ("racetour_0_best_position", 258),
    ("racetour_0_best_time", 259),
    ("racetour_1_best_position", 260),
    ("racetour_1_best_time", 261),
    ("racetour_2_best_position", 262),
    ("racetour_2_best_time", 263),
    ("racetour_3_best_position", 264),
    ("racetour_3_best_time", 265),
    ("racetour_4_best_position", 266),
    ("racetour_4_best_time", 267),
    ("racetour_5_best_position", 268),
    ("racetour_5_best_time", 269),
    ("racetour_6_best_position", 270),
    ("racetour_6_best_time", 271),
    ("racetour_7_best_position", 272),
    ("racetour_7_best_time", 273),
    ("racetour_8_best_position", 274),
    ("racetour_8_best_time", 275),
    ("racetour_9_best_position", 276),
    ("racetour_9_best_time", 277),
    ("racetour_10_best_position", 278),
    ("racetour_10_best_time", 279),
    ("racetour_11_best_position", 280),
    ("racetour_11_best_time", 281),
    ("racetour_12_best_position", 282),
    ("racetour_12_best_time", 283),
    ("racetour_13_best_position", 284),
    ("racetour_13_best_time", 285),
    ("racetour_14_best_position", 286),
    ("racetour_14_best_time", 287),
    ("racetour_15_best_position", 288),
    ("racetour_15_best_time", 289),
    ("racetour_16_best_position", 290),
    ("racetour_16_best_time", 291),
    ("racetour_17_best_position", 292),
    ("racetour_17_best_time", 293),
    ("racetour_18_best_position", 294),
    ("racetour_18_best_time", 295),
    ("racetour_19_best_time", 296),
    ("racetour_20_best_time", 297),
    ("racetour_21_best_time", 298),
    ("racetour_22_best_time", 299),
    ("racetour_23_best_time", 300),
    ("racetour_24_best_time", 301),
    ("passed_sweet2", 302),
    ("passed_strap3", 303),
    ("passed_zero1", 304),
    ("passed_syndicate_and_woozie", 305),
    ("passed_casino7", 306),
    ("passed_heist8", 307),
    ("passed_mansion2", 308),
    ("started_riot1", 309),
    ("passed_ryder2", 310),
    ("passed_farlie3", 311),
    ("passed_heist1", 312),
    ("passed_syndicate2", 313),
    ("passed_lafin1", 314),
    ("passed_cat2", 315),
    ("passed_syndicate1", 316),
    ("passed_casino4", 317),
    ("passed_cat1", 318),
    ("passed_bcrash1", 319),
    ("passed_desert1", 320),
    ("passed_garage1", 321),
    ("passed_bcesar4", 322),
    ("passed_lafin2", 323),
    ("passed_garage2", 324),
    ("passed_desert4", 325),
    ("passed_desert12", 326),
    ("passed_casino3", 327),
    ("passed_casino6", 328),
    ("passed_casino10", 329),
    ("passed_desert3", 330),
    ("passed_desert5", 331),
    ("passed_desert8", 332),
    ("passed_desert10", 333),
    ("passed_mansion3", 334),
    ("passed_riot1", 335),
    ("passed_scrash1", 336),
    ("passed_strap4", 337),
    ("passed_truth2", 338),
    ("passed_vcrash2", 339),
    ("started_badlands", 340),
    ("started_cat2", 341),
    ("started_crash1", 342),
    ("max_int_float_stats", 343),
    ("playing_time", 320),
    ("not_used_blank_1", 321),
    ("number_tags", 322),
    ("least_favorite_gang", 323),
    ("gang_members_wasted", 324),
    ("criminals_wasted", 325),
    ("most_favorite_radio_station", 326),
    ("least_favorite_radio_station", 327),
    ("current_weapon_skill", 328),
    ("weapon_skills", 329),
    ("pilot_ranking", 330),
    ("strongest_gang_1", 331),
    ("strongest_gang_2", 332),
    ("strongest_gang_3", 333),
    ("money_lost_gambling", 334),
    ("health", 335),
    ("gang_member_count", 336),
    ("territory_under_control", 337),
    ("max_blank_stats", 338),
    ("first_int_stat", 120),
    ];
    /// the abilities a stat changes (climbing, jumping...)
    pub const stat_mod_abilities: &[(&str, i32)] = &[
    ("climb_height", 0),
    ("climb_speed", 1),
    ("jump_speed", 2),
    ("fight_speed", 3),
    ("fight_damage", 4),
    ("bmx_sprint_speed", 5),
    ("bmx_bunnyhop", 6),
    ("sprint_energy", 7),
    ("breath_underwater", 8),
    ("max_health", 9),
    ("max_health_limit", 10),
    ("bike_wheelie_mult", 11),
    ("bike_balance_force", 12),
    ("bike_balance_damping", 13),
    ("car_inair_balance", 14),
    ("take_damage_mult", 15),
    ];
    /// the stat-change messages
    pub const stat_messages: &[(&str, i32)] = &[
    ("inc_cycle_stamina", 0),
    ("inc_swim_stamina", 1),
    ("inc_sprint_stamina", 2),
    ("inc_running", 3),
    ("inc_driving_skill", 4),
    ("inc_flying_skill", 5),
    ("inc_cycle_skill", 6),
    ("inc_motorbike_skill", 7),
    ("inc_boat_skill", 8),
    ("inc_body_muscle", 9),
    ("inc_breath_underwater", 10),
    ("inc_max_health", 11),
    ("inc_pistol_skill", 12),
    ("inc_pistol_silenced_skill", 13),
    ("inc_desert_eagle_skill", 14),
    ("inc_shotgun_skill", 15),
    ("inc_sawnoff_shotgun_skill", 16),
    ("inc_spas12_shotgun_skill", 17),
    ("inc_micro_uzi_skill", 18),
    ("inc_mp5_skill", 19),
    ("inc_ak47_skill", 20),
    ("inc_m4_skill", 21),
    ("inc_sniperrifle_skill", 22),
    ("dec_fat", 23),
    ("dec_body_muscle", 24),
    ("dec_max_health", 25),
    ("exercise_rate_cycle", 26),
    ("exercise_rate_cycle_sprint", 27),
    ("exercise_rate_swim", 28),
    ("exercise_rate_swim_sprint", 29),
    ("exercise_rate_sprint", 30),
    ("exercise_rate_run", 31),
    ("exercise_rate_fight", 32),
    ("timelimit_cycle_stamina", 33),
    ("timelimit_swim_stamina", 34),
    ("timelimit_sprint_stamina", 35),
    ("timelimit_running", 36),
    ("timelimit_driving_skill", 37),
    ("timelimit_flying_skill", 38),
    ("timelimit_cycle_skill", 39),
    ("timelimit_motorbike_skill", 40),
    ("timelimit_boat_skill", 41),
    ("timelimit_fat_adjust", 42),
    ("timelimit_fat_adjust_strenuous", 43),
    ("timelimit_breath_underwater", 44),
    ("timelimit_max_health", 45),
    ("timelimit_pistol_skill", 46),
    ("timelimit_pistol_silenced_skill", 47),
    ("timelimit_desert_eagle_skill", 48),
    ("timelimit_shotgun_skill", 49),
    ("timelimit_sawnoff_shotgun_skill", 50),
    ("timelimit_spas12_shotgun_skill", 51),
    ("timelimit_micro_uzi_skill", 52),
    ("timelimit_mp5_skill", 53),
    ("timelimit_m4_skill", 54),
    ("timelimit_ak47_skill", 55),
    ("timelimit_sniperrifle_skill", 56),
    ("timelimit_death_health", 57),
    ("timelimit_add_to_health", 58),
    ("max_reaction_stats", 59),
    ];
    /// radar icons
    pub const radar_sprites: &[(&str, i32)] = &[
    ("none", 0),
    ("border", 1),
    ("centre", 2),
    ("map_here", 3),
    ("north", 4),
    ("airyard", 5),
    ("gun", 6),
    ("barbers", 7),
    ("big_smoke", 8),
    ("boatyard", 9),
    ("burgershot", 10),
    ("bulldozer", 11),
    ("cat_pink", 12),
    ("cesar", 13),
    ("chicken", 14),
    ("cj", 15),
    ("crash1", 16),
    ("diner", 17),
    ("emmetgun", 18),
    ("enemyattack", 19),
    ("fire", 20),
    ("girlfriend", 21),
    ("hospital", 22),
    ("loco", 23),
    ("maddog", 24),
    ("mafia", 25),
    ("mcstrap", 26),
    ("mod_garage", 27),
    ("ogloc", 28),
    ("pizza", 29),
    ("police", 30),
    ("property_green", 31),
    ("property_red", 32),
    ("race", 33),
    ("ryder", 34),
    ("savehouse", 35),
    ("school", 36),
    ("mystery", 37),
    ("sweet", 38),
    ("tattoo", 39),
    ("truth", 40),
    ("waypoint", 41),
    ("toreno_ranch", 42),
    ("triads", 43),
    ("triads_casino", 44),
    ("tshirt", 45),
    ("woozie", 46),
    ("zero", 47),
    ("date_disco", 48),
    ("date_drink", 49),
    ("date_food", 50),
    ("truck", 51),
    ("cash", 52),
    ("flag", 53),
    ("gym", 54),
    ("impound", 55),
    ("runway_light", 56),
    ("runway", 57),
    ("gang_b", 58),
    ("gang_p", 59),
    ("gang_y", 60),
    ("gang_n", 61),
    ("gang_g", 62),
    ("spray", 63),
    ("max_radar_sprite_blips", 64),
    ];
    /// what a radar blip points at
    pub const blip_types: &[(&str, i32)] = &[
    ("unused", 0),
    ("car", 1),
    ("char_", 2),
    ("object", 3),
    ("coords", 4),
    ("contact", 5),
    ("searchlight", 6),
    ("pickup", 7),
    ("airstrip", 8),
    ];
    /// where a blip shows (radar, marker, both)
    pub const blip_displays: &[(&str, i32)] = &[
    ("neither", 0),
    ("markeronly", 1),
    ("bliponly", 2),
    ("both", 3),
    ];
    /// a coordinate blip's colour scheme
    pub const blip_appearances: &[(&str, i32)] = &[
    ("normal", 0),
    ("friend_", 1),
    ("enemy", 2),
    ];
    /// a blip above, below or level with the player
    pub const blip_heights: &[(&str, i32)] = &[
    ("heigher_than_player", 0),
    ("lower_than_player", 1),
    ("level_to_player", 2),
    ];
    /// kinds of vehicle (car, bike, heli...)
    pub const vehicle_types: &[(&str, i32)] = &[
    ("none", -1),
    ("car", 0),
    ("monstertruck", 1),
    ("quadbike", 2),
    ("heli", 3),
    ("plane", 4),
    ("boat", 5),
    ("train", 6),
    ("not_used", 7),
    ("fake_plane", 8),
    ("bike", 9),
    ("bmx", 10),
    ("trailer", 11),
    ];
    /// where a vehicle upgrade goes
    pub const vehicle_upgrade_positions: &[(&str, i32)] = &[
    ("bonnet", 0),
    ("bonnet_left", 1),
    ("bonnet_right", 2),
    ("bonnet_damaged", 3),
    ("bonnet_left_damaged", 4),
    ("bonnet_right_damaged", 5),
    ("spoiler", 6),
    ("spoiler_damaged", 7),
    ("wing_left", 8),
    ("wing_right", 9),
    ("frontbullbar", 10),
    ("backbullbar", 11),
    ("frontlights", 12),
    ("frontlights_damaged", 13),
    ("roof", 14),
    ("nitro", 15),
    ("hydraulics", 16),
    ("stereo", 17),
    ("max", 18),
    ];
    /// the vehicle upgrade slots scripts use
    pub const vehicle_upgrades: &[(&str, i32)] = &[
    ("bonnet", 0),
    ("bonnet_left_right", 1),
    ("spoiler", 2),
    ("wing", 3),
    ("front_bullbar", 4),
    ("rear_bullbar", 5),
    ("front_lights", 6),
    ("roof", 7),
    ("nitro", 8),
    ("hydraulics", 9),
    ("stereo", 10),
    ("vehicle_replacement_chassis", 11),
    ("vehicle_replacement_wheel", 12),
    ("vehicle_replacement_exhaust", 13),
    ("vehicle_replacement_front_bumper", 14),
    ("vehicle_replacement_rear_bumper", 15),
    ("vehicle_replacement_misc", 16),
    ];
    /// handling.cfg's vehicle handling entries
    pub const handling_ids: &[(&str, i32)] = &[
    ("landstal", 0),
    ("bravura", 1),
    ("buffalo", 2),
    ("linerun", 3),
    ("peren", 4),
    ("sentinel", 5),
    ("dumper", 6),
    ("firetruk", 7),
    ("trash", 8),
    ("stretch", 9),
    ("manana", 10),
    ("infernus", 11),
    ("voodoo", 12),
    ("pony", 13),
    ("mule", 14),
    ("cheetah", 15),
    ("ambulan", 16),
    ("moonbeam", 17),
    ("esperant", 18),
    ("taxi", 19),
    ("washington", 20),
    ("bobcat", 21),
    ("mrwhoop", 22),
    ("bfinject", 23),
    ("premier", 24),
    ("enforcer", 25),
    ("securica", 26),
    ("banshee", 27),
    ("bus", 28),
    ("rhino", 29),
    ("barracks", 30),
    ("hotknife", 31),
    ("artict1", 32),
    ("previon", 33),
    ("coach", 34),
    ("cabbie", 35),
    ("stallion", 36),
    ("rumpo", 37),
    ("rcbandit", 38),
    ("romero", 39),
    ("packer", 40),
    ("monster", 41),
    ("admiral", 42),
    ("tram", 43),
    ("airtrain", 44),
    ("artict2", 45),
    ("turismo", 46),
    ("flatbed", 47),
    ("yankee", 48),
    ("golfcart", 49),
    ("solair", 50),
    ("topfun", 51),
    ("glendale", 52),
    ("oceanic", 53),
    ("patriot", 54),
    ("hermes", 55),
    ("sabre", 56),
    ("zr350", 57),
    ("walton", 58),
    ("regina", 59),
    ("comet", 60),
    ("burrito", 61),
    ("camper", 62),
    ("baggage", 63),
    ("dozer", 64),
    ("rancher", 65),
    ("fbirancher", 66),
    ("virgo", 67),
    ("greenwood", 68),
    ("hotring", 69),
    ("sandking", 70),
    ("blistac", 71),
    ("boxville", 72),
    ("benson", 73),
    ("mesa", 74),
    ("bloodra", 75),
    ("bloodrb", 76),
    ("supergt", 77),
    ("elegant", 78),
    ("journey", 79),
    ("petrol", 80),
    ("rdtrain", 81),
    ("nebula", 82),
    ("majestic", 83),
    ("buccanee", 84),
    ("cement", 85),
    ("towtruck", 86),
    ("fortune", 87),
    ("cadrona", 88),
    ("fbitruck", 89),
    ("willard", 90),
    ("forklift", 91),
    ("tractor", 92),
    ("combine", 93),
    ("feltzer", 94),
    ("remington", 95),
    ("slamvan", 96),
    ("blade", 97),
    ("freight", 98),
    ("streak", 99),
    ("vincent", 100),
    ("bullet", 101),
    ("clover", 102),
    ("sadler", 103),
    ("ranger", 104),
    ("hustler", 105),
    ("intruder", 106),
    ("primo", 107),
    ("tampa", 108),
    ("sunrise", 109),
    ("merit", 110),
    ("utility", 111),
    ("yosemite", 112),
    ("windsor", 113),
    ("monster_a", 114),
    ("monster_b", 115),
    ("uranus", 116),
    ("jester", 117),
    ("sultan", 118),
    ("stratum", 119),
    ("elegy", 120),
    ("tiger", 121),
    ("flash", 122),
    ("tahoma", 123),
    ("savanna", 124),
    ("bandito", 125),
    ("freiflat", 126),
    ("streakc", 127),
    ("kart", 128),
    ("mower", 129),
    ("dune", 130),
    ("sweeper", 131),
    ("broadway", 132),
    ("tornado", 133),
    ("dft30", 134),
    ("huntley", 135),
    ("stafford", 136),
    ("newsvan", 137),
    ("tug", 138),
    ("petrotr", 139),
    ("emperor", 140),
    ("float_", 141),
    ("euros", 142),
    ("hotdog", 143),
    ("club", 144),
    ("artict3", 145),
    ("rccam", 146),
    ("police_sf", 147),
    ("police_ls", 148),
    ("police_vg", 149),
    ("polranger", 150),
    ("picador", 151),
    ("swatvan", 152),
    ("alpha", 153),
    ("pheonix", 154),
    ("bagboxa", 155),
    ("bagboxb", 156),
    ("tugstair", 157),
    ("boxburg", 158),
    ("farmtr1", 159),
    ("utiltr1", 160),
    ("roller", 161),
    ("bike", 162),
    ("moped", 163),
    ("dirtbike", 164),
    ("fcr900", 165),
    ("nrg500", 166),
    ("hpv1000", 167),
    ("bf400", 168),
    ("wayfarer", 169),
    ("quadbike", 170),
    ("bmx", 171),
    ("chopperbike", 172),
    ("mtb", 173),
    ("freeway", 174),
    ("predator", 175),
    ("speeder", 176),
    ("reefer", 177),
    ("rio", 178),
    ("squalo", 179),
    ("tropic", 180),
    ("coastguard", 181),
    ("dinghy", 182),
    ("marquis", 183),
    ("cupboat", 184),
    ("launch", 185),
    ("seaplane", 186),
    ("vortex", 187),
    ("rustler", 188),
    ("beagle", 189),
    ("cropdust", 190),
    ("stunt", 191),
    ("shamal", 192),
    ("hydra", 193),
    ("nevada", 194),
    ("at400", 195),
    ("androm", 196),
    ("dodo", 197),
    ("sparrow", 198),
    ("seasparrow", 199),
    ("maverick", 200),
    ("coastmav", 201),
    ("policemav", 202),
    ("hunter", 203),
    ("leviathn", 204),
    ("cargobob", 205),
    ("raindanc", 206),
    ("rcbaron", 207),
    ("rcgoblin", 208),
    ("rcraider", 209),
    ("max", 210),
    ];
    /// handling.cfg's handling flags (bits)
    pub const handling_flags: &[(&str, i32)] = &[
    ("_1gear_boost", 1),
    ("_2gear_boost", 2),
    ("npc_anti_roll", 4),
    ("npc_neutral_handling", 8),
    ("no_handbrake", 16),
    ("steer_rearwheels", 32),
    ("handbrake_rearwheelsteer", 64),
    ("alt_steering_option", 128),
    ("wheel_f_narrow_x2", 256),
    ("wheel_f_narrow", 512),
    ("wheel_f_wide", 1024),
    ("wheel_f_wide_x2", 2048),
    ("wheel_r_narrow_x2", 4096),
    ("wheel_r_narrow", 8192),
    ("wheel_r_wide", 16384),
    ("wheel_r_wide_x2", 32768),
    ("hydraulics_geometry", 65536),
    ("hydraulics_installed", 131072),
    ("hydraulics_not_available", 262144),
    ("nos_installed", 524288),
    ("offroad_abilities", 1048576),
    ("offroad_abilities_x2", 2097152),
    ("halogen_lights", 4194304),
    ("process_rearwheel_1st", 8388608),
    ("use_topspeed_limit", 16777216),
    ("low_rider", 33554432),
    ("street_racer", 67108864),
    ("swinging_chassis", 268435456),
    ("last_available_flag", -2147483648),
    ];
    /// handling.cfg's model flags (bits)
    pub const vehicle_model_flags: &[(&str, i32)] = &[
    ("is_van", 1),
    ("is_bus", 2),
    ("is_low", 4),
    ("is_big", 8),
    ("reverse_bonnet", 16),
    ("hanging_boot", 32),
    ("tailgate_boot", 64),
    ("noswing_boot", 128),
    ("no_doors", 256),
    ("tandem_seating", 512),
    ("sit_in_boat", 1024),
    ("convertible", 2048),
    ("no_exhaust", 4096),
    ("double_exhaust", 8192),
    ("no_1stperson_lookbehind", 16384),
    ("force_doors_check", 32768),
    ("axle_f_notilt", 65536),
    ("axle_f_solid", 131072),
    ("axle_f_mcpherson", 262144),
    ("axle_f_reversetilt", 524288),
    ("axle_r_notilt", 1048576),
    ("axle_r_solid", 2097152),
    ("axle_r_mcpherson", 4194304),
    ("axle_r_reversetilt", 8388608),
    ("is_bike", 16777216),
    ("is_heli", 33554432),
    ("is_plane", 67108864),
    ("is_boat", 134217728),
    ("no_panel_bouncing", 268435456),
    ("double_rear_wheels", 536870912),
    ("force_grnd_clearance", 1073741824),
    ("is_hatchback", -2147483648),
    ];
    /// a vehicle's door lock state
    pub const car_lock_states: &[(&str, i32)] = &[
    ("none", 0),
    ("unlocked", 1),
    ("locked", 2),
    ("lockout_player_only", 3),
    ("locked_player_inside", 4),
    ("locked_initially", 5),
    ("force_shut_doors", 6),
    ("locked_but_can_be_damaged", 7),
    ];
    /// flying vehicles' flight models
    pub const flight_models: &[(&str, i32)] = &[
    ("dodo", 0),
    ("rcplane", 1),
    ("rcheli", 2),
    ("plane", 3),
    ("plane_lowpower", 4),
    ("plane_glider", 5),
    ("heli", 6),
    ("heli2", 7),
    ("autogyro", 8),
    ];
    /// a wheel's damage state
    pub const wheel_states: &[(&str, i32)] = &[
    ("intact", 0),
    ("burst", 1),
    ("missing", 2),
    ];
    /// a door's damage state
    pub const door_states: &[(&str, i32)] = &[
    ("intact", 0),
    ("swinging_free", 1),
    ("bashed", 2),
    ("bashed_and_swinging_free", 3),
    ("missing", 4),
    ];
    /// a light's damage state
    pub const light_states: &[(&str, i32)] = &[
    ("ok", 0),
    ("smashed", 1),
    ];
    /// a panel's damage state
    pub const panel_states: &[(&str, i32)] = &[
    ("intact", 0),
    ("bashed", 1),
    ("bashed2", 2),
    ("missing", 3),
    ];
    /// a vehicle's wheels, for its damage
    pub const wheels: &[(&str, i32)] = &[
    ("front_left_wheel", 0),
    ("rear_left_wheel", 1),
    ("front_right_wheel", 2),
    ("rear_right_wheel", 3),
    ("max_wheels", 4),
    ];
    /// a vehicle's doors, bonnet and boot, for its damage
    pub const doors: &[(&str, i32)] = &[
    ("bonnet", 0),
    ("boot", 1),
    ("front_left_door", 2),
    ("front_right_door", 3),
    ("rear_left_door", 4),
    ("rear_right_door", 5),
    ("max_doors", 6),
    ];
    /// a vehicle's panels, for its damage
    pub const panels: &[(&str, i32)] = &[
    ("front_left_panel", 0),
    ("front_right_panel", 1),
    ("rear_left_panel", 2),
    ("rear_right_panel", 3),
    ("windscreen_panel", 4),
    ("front_bumper", 5),
    ("rear_bumper", 6),
    ("max_panels", 7),
    ];
    /// a vehicle's lights, for its damage
    pub const lights: &[(&str, i32)] = &[
    ("left_headlight", 0),
    ("right_headlight", 1),
    ("left_tail_light", 2),
    ("right_tail_light", 3),
    ("max_lights", 4),
    ];
    /// what a car's driver is told to do
    pub const car_missions: &[(&str, i32)] = &[
    ("none", 0),
    ("cruise", 1),
    ("ramplayer_faraway", 2),
    ("ramplayer_close", 3),
    ("blockplayer_faraway", 4),
    ("blockplayer_close", 5),
    ("blockplayer_handbrakestop", 6),
    ("waitfordeletion", 7),
    ("gotocoordinates", 8),
    ("gotocoordinates_straightline", 9),
    ("emergencyvehicle_stop", 10),
    ("stop_forever", 11),
    ("gotocoordinates_accurate", 12),
    ("gotocoordinates_straightline_accurate", 13),
    ("gotocoordinates_asthecrowswims", 14),
    ("ramcar_faraway", 15),
    ("ramcar_close", 16),
    ("blockcar_faraway", 17),
    ("blockcar_close", 18),
    ("blockcar_handbrakestop", 19),
    ("heli_flytocoors", 20),
    ("boat_attackplayer", 21),
    ("plane_flytocoors", 22),
    ("heli_attack_player", 23),
    ("slowly_drive_towards_player_1", 24),
    ("slowly_drive_towards_player_2", 25),
    ("blockplayer_forwardandback", 26),
    ("protection_rear", 27),
    ("protection_front", 28),
    ("escort_left", 29),
    ("escort_right", 30),
    ("escort_rear", 31),
    ("escort_front", 32),
    ("gotocoordinates_racing", 33),
    ("follow_recorded_path", 34),
    ("plane_attack_player", 35),
    ("plane_flyindirection", 36),
    ("plane_follow_entity", 37),
    ("heli_flyindirection", 38),
    ("heli_follow_entity", 39),
    ("heli_police_behaviour", 40),
    ("heli_news_behaviour", 41),
    ("heli_fly_away_from_player", 42),
    ("approachplayer_faraway", 43),
    ("approachplayer_close", 44),
    ("park_perpendicular", 45),
    ("park_parallel", 46),
    ("heli_land", 47),
    ("heli_land_touching_down", 48),
    ("park_perpendicular_2", 49),
    ("park_parallel_2", 50),
    ("heli_keep_entity_in_view", 51),
    ("followcar_faraway", 52),
    ("followcar_close", 53),
    ("killped_faraway", 54),
    ("killped_close", 55),
    ("heli_attack_player_fly_away", 56),
    ("plane_crash_and_burn", 57),
    ("heli_crash_and_burn", 58),
    ("plane_attack_player_police", 59),
    ("do_driveby_close", 60),
    ("do_driveby_faraway", 61),
    ("plane_dog_fight_entity", 62),
    ("plane_dog_fight_player", 63),
    ("boat_circleplayer", 64),
    ("escort_left_faraway", 65),
    ("escort_right_faraway", 66),
    ("escort_rear_faraway", 67),
    ("escort_front_faraway", 68),
    ];
    /// how a car's driver drives
    pub const driving_modes: &[(&str, i32)] = &[
    ("stopforcars", 0),
    ("slowdownforcars", 1),
    ("avoidcars", 2),
    ("ploughthrough", 3),
    ("stopforcars_ignorelights", 4),
    ("avoidcars_obeylights", 5),
    ("avoidcars_stopforpeds_obeylights", 6),
    ];
    /// a car driver's short actions (wait, reverse, turn...)
    pub const temp_actions: &[(&str, i32)] = &[
    ("none", 0),
    ("wait", 1),
    ("emptytobereused", 2),
    ("reverse", 3),
    ("handbraketurnleft", 4),
    ("handbraketurnright", 5),
    ("handbrakestraight", 6),
    ("turnleft", 7),
    ("turnright", 8),
    ("goforward", 9),
    ("swirveleft", 10),
    ("swirveright", 11),
    ("stuckintraffic", 12),
    ("reverse_left", 13),
    ("reverse_right", 14),
    ("plane_fly_up", 15),
    ("plane_fly_straight", 16),
    ("plane_sharp_left", 17),
    ("plane_sharp_right", 18),
    ("headon_collision", 19),
    ("swirveleft_stop", 20),
    ("swirveright_stop", 21),
    ("reverse_straight", 22),
    ("boost_use_steering_angle", 23),
    ("brake", 24),
    ];
    /// a car model's frames
    pub const car_nodes: &[(&str, i32)] = &[
    ("null_", 0),
    ("chassis", 1),
    ("wheel_rf", 2),
    ("wheel_rm", 3),
    ("wheel_rr", 4),
    ("wheel_lf", 5),
    ("wheel_lm", 6),
    ("wheel_lr", 7),
    ("door_rf", 8),
    ("door_rr", 9),
    ("door_lf", 10),
    ("door_lr", 11),
    ("bumpfront", 12),
    ("bumprear", 13),
    ("wing_rf", 14),
    ("wing_lf", 15),
    ("bonnet", 16),
    ("boot", 17),
    ("windscreen", 18),
    ("exhaust", 19),
    ("misc_a", 20),
    ("misc_b", 21),
    ("misc_c", 22),
    ("misc_d", 23),
    ("misc_e", 24),
    ("max_car_nodes", 25),
    ];
    /// a bike model's frames
    pub const bike_nodes: &[(&str, i32)] = &[
    ("null_", 0),
    ("chassis", 1),
    ("forks", 2),
    ("swingarm", 3),
    ("wheel_f", 4),
    ("wheel_r", 5),
    ("mudguard_f", 6),
    ("handlebars", 7),
    ("misc_a", 8),
    ("misc_b", 9),
    ("max_bike_nodes", 10),
    ];
    /// a plane model's frames
    pub const plane_nodes: &[(&str, i32)] = &[
    ("null_", 11),
    ("static_prop", 12),
    ("moving_prop", 13),
    ("static_prop2", 14),
    ("moving_prop2", 15),
    ("rudder", 16),
    ("elevator_l", 17),
    ("elevator_r", 18),
    ("aileron_l", 19),
    ("aileron_r", 20),
    ("gear_l", 21),
    ("gear_r", 22),
    ("misc_a", 23),
    ("misc_b", 24),
    ("max_plane_nodes", 25),
    ];
    /// a train model's frames
    pub const train_nodes: &[(&str, i32)] = &[
    ("null_", 0),
    ("doorlhs", 1),
    ("doorrhs", 2),
    ("wheel_rf1", 3),
    ("wheel_rf2", 4),
    ("wheel_rf3", 5),
    ("wheel_rr1", 6),
    ("wheel_rr2", 7),
    ("wheel_rr3", 8),
    ("wheel_lf1", 9),
    ("wheel_lf2", 10),
    ("wheel_lf3", 11),
    ("wheel_lr1", 12),
    ("wheel_lr2", 13),
    ("wheel_lr3", 14),
    ("bogie_front", 15),
    ("bogie_rear", 16),
    ("max_train_nodes", 17),
    ];
    /// a ped model's frames
    pub const ped_nodes: &[(&str, i32)] = &[
    ("null_", 0),
    ("torso", 1),
    ("head", 2),
    ("upperarml", 3),
    ("upperarmr", 4),
    ("handl", 5),
    ("handr", 6),
    ("upperlegl", 7),
    ("upperlegr", 8),
    ("footl", 9),
    ("footr", 10),
    ("kneer", 11),
    ("kneel", 12),
    ("lowerarml", 13),
    ("lowerarmr", 14),
    ("upperclaviclel", 15),
    ("upperclavicler", 16),
    ("neck", 17),
    ("jaw", 18),
    ("max_ped_nodes", 19),
    ];
    /// weather types
    pub const weather_types: &[(&str, i32)] = &[
    ("extrasunny_la", 0),
    ("sunny_la", 1),
    ("extrasunny_smog_la", 2),
    ("sunny_smog_la", 3),
    ("cloudy_la", 4),
    ("sunny_sf", 5),
    ("extrasunny_sf", 6),
    ("cloudy_sf", 7),
    ("rainy_sf", 8),
    ("foggy_sf", 9),
    ("sunny_vegas", 10),
    ("extrasunny_vegas", 11),
    ("cloudy_vegas", 12),
    ("extrasunny_countryside", 13),
    ("sunny_countryside", 14),
    ("cloudy_countryside", 15),
    ("rainy_countryside", 16),
    ("extrasunny_desert", 17),
    ("sunny_desert", 18),
    ("sandstorm_desert", 19),
    ("underwater", 20),
    ("extracolours_1", 21),
    ("extracolours_2", 22),
    ("last", 23),
    ];
    /// the map's weather regions
    pub const weather_regions: &[(&str, i32)] = &[
    ("default_", 0),
    ("la", 1),
    ("sf", 2),
    ("vegas", 3),
    ("desert", 4),
    ];
    /// kinds of pickup
    pub const pickup_types: &[(&str, i32)] = &[
    ("none", 0),
    ("in_shop", 1),
    ("on_street", 2),
    ("once", 3),
    ("once_timeout", 4),
    ("once_timeout_slow", 5),
    ("collectable1", 6),
    ("in_shop_out_of_stock", 7),
    ("money", 8),
    ("mine_inactive", 9),
    ("mine_armed", 10),
    ("nautical_mine_inactive", 11),
    ("nautical_mine_armed", 12),
    ("floatingpackage", 13),
    ("floatingpackage_floating", 14),
    ("on_street_slow", 15),
    ("asset_revenue", 16),
    ("property_locked", 17),
    ("property_forsale", 18),
    ("money_doesntdisappear", 19),
    ("snapshot", 20),
    ("_2p", 21),
    ("once_for_mission", 22),
    ];
    /// the map's levels (cities)
    pub const levels: &[(&str, i32)] = &[
    ("generic", 0),
    ("losangeles", 1),
    ("sanfrancisco", 2),
    ("lasvegas", 3),
    ("max_levels", 4),
    ];
    /// the interiors' areas (the main map is 0)
    pub const areas: &[(&str, i32)] = &[
    ("main_map", 0),
    ("hotel", 1),
    ("mansion", 2),
    ("bank", 3),
    ("mall", 4),
    ("strip_club", 5),
    ("lawyers", 6),
    ("coffee_shop", 7),
    ("concert_hall", 8),
    ("studio", 9),
    ("rifle_range", 10),
    ("biker_bar", 11),
    ("police_station", 12),
    ("everywhere", 13),
    ("dirt", 14),
    ("blood", 15),
    ("ovalring", 16),
    ("malibu_club", 17),
    ("print_works", 18),
    ("max_visible_areas", 19),
    ];
    /// kinds of map zone
    pub const zone_types: &[(&str, i32)] = &[
    ("navigation", 0),
    ("local_navigation", 1),
    ("information", 2),
    ("map", 3),
    ];
    /// ped races for the population
    pub const pop_races: &[(&str, i32)] = &[
    ("none", 0),
    ("b", 1),
    ("w", 2),
    ("wb", 3),
    ("o", 4),
    ("ob", 5),
    ("ow", 6),
    ("owb", 7),
    ("h", 8),
    ("hb", 9),
    ("hw", 10),
    ("hwb", 11),
    ("ho", 12),
    ("hob", 13),
    ("how", 14),
    ("howb", 15),
    ];
    /// population zone types
    pub const pop_zones: &[(&str, i32)] = &[
    ("business", 0),
    ("desert", 1),
    ("entertainment", 2),
    ("countryside", 3),
    ("residential_rich", 4),
    ("residential_average", 5),
    ("residential_poor", 6),
    ("gangland", 7),
    ("beach", 8),
    ("shopping", 9),
    ("park", 10),
    ("industry", 11),
    ("entertainment_busy", 12),
    ("shopping_busy", 13),
    ("shopping_posh", 14),
    ("residential_rich_secluded", 15),
    ("airport", 16),
    ("golf_club", 17),
    ("out_of_town_factory", 18),
    ("airport_runway", 19),
    ("popcycle_zonetypes", 20),
    ];
    /// population groups
    pub const pop_groups: &[(&str, i32)] = &[
    ("workers", 0),
    ("business", 1),
    ("clubbers", 2),
    ("farmers", 3),
    ("beachfolk", 4),
    ("parkfolk", 5),
    ("casual_rich", 6),
    ("casual_average", 7),
    ("casual_poor", 8),
    ("prostitutes", 9),
    ("criminals", 10),
    ("golfers", 11),
    ("servants", 12),
    ("aircrew", 13),
    ("entertainers", 14),
    ("out_of_town_factory_workers", 15),
    ("desert_folk", 16),
    ("aircrew_runway", 17),
    ("popcycle_typegroups", 18),
    ];
    /// kinds of interior
    pub const interior_types: &[(&str, i32)] = &[
    ("shop", 0),
    ("office", 1),
    ("lounge", 2),
    ("bedroom", 3),
    ("kitchen", 4),
    ("bathroom", 5),
    ("offlicense", 6),
    ("hotelroom", 7),
    ("misc", 8),
    ("max_num_interior_types", 9),
    ("testroom", 99),
    ];
    /// crimes the police respond to
    pub const crime_types: &[(&str, i32)] = &[
    ("none", 0),
    ("possession_gun", 1),
    ("hit_ped", 2),
    ("hit_cop", 3),
    ("shoot_ped", 4),
    ("shoot_cop", 5),
    ("steal_car", 6),
    ("run_redlight", 7),
    ("reckless_driving", 8),
    ("speeding", 9),
    ("runover_ped", 10),
    ("runover_cop", 11),
    ("destroy_heli", 12),
    ("ped_set_on_fire", 13),
    ("cop_set_on_fire", 14),
    ("car_set_on_fire", 15),
    ("destroy_plane", 16),
    ("cause_explosion", 17),
    ("stab_ped", 18),
    ("stab_cop", 19),
    ("destroy_vehicle", 20),
    ("damage_to_property", 21),
    ("target_cop", 22),
    ("max_crimes", 23),
    ];
    /// wanted levels
    pub const wanted_levels: &[(&str, i32)] = &[
    ("clean", 0),
    ("level1", 1),
    ("level2", 2),
    ("level3", 3),
    ("level4", 4),
    ("level5", 5),
    ("level6", 6),
    ];
    /// radio stations
    pub const radio_stations: &[(&str, i32)] = &[
    ("police_band", 0),
    ("classic_hip_hop", 1),
    ("country", 2),
    ("classic_rock", 3),
    ("disco_funk_soul", 4),
    ("house_classics", 5),
    ("modern_hip_hop", 6),
    ("modern_rock", 7),
    ("new_jack_swing", 8),
    ("reggae", 9),
    ("rare_groove", 10),
    ("talk", 11),
    ("mp3", 12),
    ("off", 13),
    ("num_radio_stations", 14),
    ];
    /// kinds of garage
    pub const garage_types: &[(&str, i32)] = &[
    ("none", 0),
    ("mission", 1),
    ("bombshop1", 2),
    ("bombshop2", 3),
    ("bombshop3", 4),
    ("respray", 5),
    ("collectorsitems", 6),
    ("collectspecificcars", 7),
    ("collectcars_1", 8),
    ("collectcars_2", 9),
    ("collectcars_3", 10),
    ("forcartocomeoutof", 11),
    ("_60seconds", 12),
    ("crusher", 13),
    ("mission_keepcar", 14),
    ("for_script_to_open", 15),
    ("hideout_one", 16),
    ("hideout_two", 17),
    ("hideout_three", 18),
    ("for_script_to_open_and_close", 19),
    ("keeps_opening_for_specific_car", 20),
    ("mission_keepcar_remainclosed", 21),
    ("collectcars_4", 22),
    ("for_script_to_open_close_for_specified_car", 23),
    ("hideout_four", 24),
    ("hideout_five", 25),
    ("hideout_six", 26),
    ("hideout_seven", 27),
    ("hideout_eight", 28),
    ("hideout_nine", 29),
    ("hideout_ten", 30),
    ("hideout_eleven", 31),
    ("hideout_twelve", 32),
    ("police_impound_la", 33),
    ("police_impound_sf", 34),
    ("police_impound_lv", 35),
    ("open_for_low_riders", 36),
    ("open_for_street_racers", 37),
    ("open_for_normal_cars", 38),
    ("hideout_thirteen", 39),
    ("hideout_fourteen", 40),
    ("hideout_fifteen", 41),
    ("hideout_sixteen", 42),
    ("close_when_empty", 43),
    ("hideout_seventeen", 44),
    ("hideout_eighteen", 45),
    ("max_num_garages", 50),
    ];
    /// surface types (surface.dat)
    pub const surface_types: &[(&str, i32)] = &[
    ("default_", 0),
    ("tarmac", 1),
    ("tarmac_fucked", 2),
    ("tarmac_reallyfucked", 3),
    ("pavement", 4),
    ("pavement_fucked", 5),
    ("gravel", 6),
    ("fucked_concrete", 7),
    ("painted_ground", 8),
    ("grass_short_lush", 9),
    ("grass_medium_lush", 10),
    ("grass_long_lush", 11),
    ("grass_short_dry", 12),
    ("grass_medium_dry", 13),
    ("grass_long_dry", 14),
    ("golfgrass_rough", 15),
    ("golfgrass_smooth", 16),
    ("steep_slidygrass", 17),
    ("steep_cliff", 18),
    ("flowerbed", 19),
    ("meadow", 20),
    ("wasteground", 21),
    ("woodlandground", 22),
    ("vegetation", 23),
    ("mud_wet", 24),
    ("mud_dry", 25),
    ("dirt", 26),
    ("dirttrack", 27),
    ("sand_deep", 28),
    ("sand_medium", 29),
    ("sand_compact", 30),
    ("sand_arid", 31),
    ("sand_more", 32),
    ("sand_beach", 33),
    ("concrete_beach", 34),
    ("rock_dry", 35),
    ("rock_wet", 36),
    ("rock_cliff", 37),
    ("water_riverbed", 38),
    ("water_shallow", 39),
    ("cornfield", 40),
    ("hedge", 41),
    ("wood_crates", 42),
    ("wood_solid", 43),
    ("wood_thin", 44),
    ("glass", 45),
    ("glass_windows_large", 46),
    ("glass_windows_small", 47),
    ("empty1", 48),
    ("empty2", 49),
    ("garage_door", 50),
    ("thick_metal_plate", 51),
    ("scaffold_pole", 52),
    ("lamp_post", 53),
    ("metal_gate", 54),
    ("metal_chain_fence", 55),
    ("girder", 56),
    ("fire_hydrant", 57),
    ("container", 58),
    ("news_vendor", 59),
    ("wheelbase", 60),
    ("cardboardbox", 61),
    ("ped", 62),
    ("car", 63),
    ("car_panel", 64),
    ("car_movingcomponent", 65),
    ("transparent_cloth", 66),
    ("rubber", 67),
    ("plastic", 68),
    ("transparent_stone", 69),
    ("wood_bench", 70),
    ("carpet", 71),
    ("floorboard", 72),
    ("stairswood", 73),
    ("p_sand", 74),
    ("p_sand_dense", 75),
    ("p_sand_arid", 76),
    ("p_sand_compact", 77),
    ("p_sand_rocky", 78),
    ("p_sandbeach", 79),
    ("p_grass_short", 80),
    ("p_grass_meadow", 81),
    ("p_grass_dry", 82),
    ("p_woodland", 83),
    ("p_wooddense", 84),
    ("p_roadside", 85),
    ("p_roadsidedes", 86),
    ("p_flowerbed", 87),
    ("p_wasteground", 88),
    ("p_concrete", 89),
    ("p_officedesk", 90),
    ("p_711shelf1", 91),
    ("p_711shelf2", 92),
    ("p_711shelf3", 93),
    ("p_restuaranttable", 94),
    ("p_bartable", 95),
    ("p_underwaterlush", 96),
    ("p_underwaterbarren", 97),
    ("p_underwatercoral", 98),
    ("p_underwaterdeep", 99),
    ("p_riverbed", 100),
    ("p_rubble", 101),
    ("p_bedroomfloor", 102),
    ("p_kirchenfloor", 103),
    ("p_livingrmfloor", 104),
    ("p_corridorfloor", 105),
    ("p_711floor", 106),
    ("p_fastfoodfloor", 107),
    ("p_skankyfloor", 108),
    ("p_mountain", 109),
    ("p_marsh", 110),
    ("p_bushy", 111),
    ("p_bushymix", 112),
    ("p_bushydry", 113),
    ("p_bushymid", 114),
    ("p_grassweeflowers", 115),
    ("p_grassdrytall", 116),
    ("p_grasslushtall", 117),
    ("p_grassgrnmix", 118),
    ("p_grassbrnmix", 119),
    ("p_grasslow", 120),
    ("p_grassrocky", 121),
    ("p_grasssmalltrees", 122),
    ("p_dirtrocky", 123),
    ("p_dirtweeds", 124),
    ("p_grassweeds", 125),
    ("p_riveredge", 126),
    ("p_poolside", 127),
    ("p_foreststumps", 128),
    ("p_foreststicks", 129),
    ("p_forrestleaves", 130),
    ("p_desertrocks", 131),
    ("p_forrestdry", 132),
    ("p_sparseflowers", 133),
    ("p_buildingsite", 134),
    ("p_docklands", 135),
    ("p_industrial", 136),
    ("p_industjetty", 137),
    ("p_concretelitter", 138),
    ("p_alleyrubish", 139),
    ("p_junkyardpiles", 140),
    ("p_junkyardgrnd", 141),
    ("p_dump", 142),
    ("p_cactusdense", 143),
    ("p_airportgrnd", 144),
    ("p_cornfield", 145),
    ("p_grasslight", 146),
    ("p_grasslighter", 147),
    ("p_grasslighter2", 148),
    ("p_grassmid1", 149),
    ("p_grassmid2", 150),
    ("p_grassdark", 151),
    ("p_grassdark2", 152),
    ("p_grassdirtmix", 153),
    ("p_riverbedstone", 154),
    ("p_riverbedshallow", 155),
    ("p_riverbedweeds", 156),
    ("p_seaweed", 157),
    ("door", 158),
    ("plasticbarrier", 159),
    ("parkgrass", 160),
    ("stairsstone", 161),
    ("stairsmetal", 162),
    ("stairscarpet", 163),
    ("floormetal", 164),
    ("floorconcrete", 165),
    ("bin_bag", 166),
    ("thin_metal_sheet", 167),
    ("metal_barrel", 168),
    ("plastic_cone", 169),
    ("plastic_dumpster", 170),
    ("metal_dumpster", 171),
    ("wood_picket_fence", 172),
    ("wood_slatted_fence", 173),
    ("wood_ranch_fence", 174),
    ("unbreakable_glass", 175),
    ("hay_bale", 176),
    ("gore", 177),
    ("railtrack", 178),
    ("num_surface_types", 179),
    ];
    /// camera modes
    pub const camera_modes: &[(&str, i32)] = &[
    ("none", 0),
    ("topdown", 1),
    ("gtaclassic", 2),
    ("behindcar", 3),
    ("followped", 4),
    ("aiming", 5),
    ("debug", 6),
    ("sniper", 7),
    ("rocketlauncher", 8),
    ("modelview", 9),
    ("bill", 10),
    ("syphon", 11),
    ("circle", 12),
    ("cheesyzoom", 13),
    ("wheelcam", 14),
    ("fixed", 15),
    ("_1stperson", 16),
    ("flyby", 17),
    ("cam_on_a_string", 18),
    ("reaction", 19),
    ("follow_ped_with_bind", 20),
    ("chris", 21),
    ("behindboat", 22),
    ("player_fallen_water", 23),
    ("cam_on_train_roof", 24),
    ("cam_running_side_train", 25),
    ("blood_on_the_tracks", 26),
    ("im_the_passenger_woowoo", 27),
    ("syphon_crim_in_front", 28),
    ("ped_dead_baby", 29),
    ("pillows_paps", 30),
    ("look_at_cars", 31),
    ("arrestcam_one", 32),
    ("arrestcam_two", 33),
    ("m16_1stperson", 34),
    ("special_fixed_for_syphon", 35),
    ("fight_cam", 36),
    ("top_down_ped", 37),
    ("lighthouse", 38),
    ("sniper_runabout", 39),
    ("rocketlauncher_runabout", 40),
    ("_1stperson_runabout", 41),
    ("m16_1stperson_runabout", 42),
    ("fight_cam_runabout", 43),
    ("editor", 44),
    ("helicannon_1stperson", 45),
    ("camera", 46),
    ("attachcam", 47),
    ("twoplayer", 48),
    ("twoplayer_in_car_and_shooting", 49),
    ("twoplayer_separate_cars", 50),
    ("rocketlauncher_hs", 51),
    ("rocketlauncher_runabout_hs", 52),
    ("aimweapon", 53),
    ("twoplayer_separate_cars_topdown", 54),
    ("aimweapon_fromcar", 55),
    ("dw_heli_chase", 56),
    ("dw_cam_man", 57),
    ("dw_birdy", 58),
    ("dw_plane_spotter", 59),
    ("dw_dog_fight", 60),
    ("dw_fish", 61),
    ("dw_planecam1", 62),
    ("dw_planecam2", 63),
    ("dw_planecam3", 64),
    ("aimweapon_attached", 65),
    ];
    /// 3D marker shapes
    pub const marker_types: &[(&str, i32)] = &[
    ("arrow", 0),
    ("cylinder2", 1),
    ("tube", 2),
    ("arrow2", 3),
    ("torus", 4),
    ("cone", 5),
    ("cone_no_collision", 6),
    ("num", 7),
    ];
    /// checkpoint shapes
    pub const checkpoint_types: &[(&str, i32)] = &[
    ("tube", 0),
    ("endtube", 1),
    ("emptytube", 2),
    ("torus", 3),
    ("torus_nofade", 4),
    ("torusrot", 5),
    ("torusthrough", 6),
    ("torus_updown", 7),
    ("torus_down", 8),
    ("num", 9),
    ];
    /// corona shapes
    pub const corona_types: &[(&str, i32)] = &[
    ("shinystar", 0),
    ("headlight", 1),
    ("moon", 2),
    ("reflection", 3),
    ("headlightline", 4),
    ("hex", 5),
    ("circle", 6),
    ("ring", 7),
    ("streak", 8),
    ("torus", 9),
    ("none", 10),
    ];
    /// text font styles
    pub const font_styles: &[(&str, i32)] = &[
    ("bank", 0),
    ("standard", 1),
    ("spaceage", 2),
    ("heading", 3),
    ("japan_bank", 4),
    ("heading_japan", 5),
    ("standard_japan", 6),
    ("japan", 2),
    ];
    /// text alignments
    pub const font_alignments: &[(&str, i32)] = &[
    ("centre", 0),
    ("left", 1),
    ("right", 2),
    ];
    /// kinds of entity
    pub const entity_types: &[(&str, i32)] = &[
    ("nothing", 0),
    ("building", 1),
    ("vehicle", 2),
    ("ped", 3),
    ("object", 4),
    ("dummy", 5),
    ("notinpools", 6),
    ];
    /// an entity's status (player, physics, abandoned...)
    pub const entity_statuses: &[(&str, i32)] = &[
    ("player", 0),
    ("player_playbackfrombuffer", 1),
    ("simple", 2),
    ("physics", 3),
    ("abandoned", 4),
    ("wrecked", 5),
    ("train_moving", 6),
    ("train_not_moving", 7),
    ("player_remote", 8),
    ("player_disabled", 9),
    ("trailer", 10),
    ("simple_trailer", 11),
    ("ghost", 12),
    ];
    /// kinds of model
    pub const model_info_types: &[(&str, i32)] = &[
    ("none", 0),
    ("atomic", 1),
    ("mlo", 2),
    ("time", 3),
    ("weapon", 4),
    ("clump", 5),
    ("vehicle", 6),
    ("ped", 7),
    ("lod", 8),
    ("xtracomps", 9),
    ];
    /// animation IDs
    pub const animations: &[(&str, i32)] = &[
    ("std_walk", 0),
    ("std_run", 1),
    ("std_runfast", 2),
    ("std_idle", 3),
    ("std_roadcross", 4),
    ("std_startwalk", 5),
    ("std_runstop1", 6),
    ("std_runstop2", 7),
    ("std_idle_cam", 8),
    ("std_idle_hbhb", 9),
    ("std_idle_tired", 10),
    ("std_idle_biggun", 11),
    ("std_chat", 12),
    ("std_hailtaxi", 13),
    ("std_idle_swim", 14),
    ("std_ko_front", 15),
    ("std_ko_left", 16),
    ("std_ko_back", 17),
    ("std_ko_right", 18),
    ("std_ko_shot_face", 19),
    ("std_ko_shot_stomach", 20),
    ("std_choking_gas", 21),
    ("std_spinforward_left", 22),
    ("std_spinforward_right", 23),
    ("std_highimpact_front", 24),
    ("std_highimpact_left", 25),
    ("std_highimpact_back", 26),
    ("std_highimpact_right", 27),
    ("std_hitbygun_front", 28),
    ("std_hitbygun_left", 29),
    ("std_hitbygun_back", 30),
    ("std_hitbygun_right", 31),
    ("std_hit_front", 32),
    ("std_hit_left", 33),
    ("std_hit_back", 34),
    ("std_hit_right", 35),
    ("std_hit_floor", 36),
    ("std_hit_walk", 37),
    ("std_hit_wall", 38),
    ("std_hit_floor_front", 39),
    ("std_hit_behind", 40),
    ("std_melee_fwd", 41),
    ("std_melee_left", 42),
    ("std_melee_back", 43),
    ("std_melee_right", 44),
    ("std_fight_shuffle_f", 45),
    ("std_fight_shuffle_b", 46),
    ("std_fight_2idle", 47),
    ("std_detonate", 48),
    ("std_weapon_stance", 49),
    ("std_weapon_fwd", 50),
    ("std_weapon_left", 51),
    ("std_weapon_back", 52),
    ("std_weapon_right", 53),
    ("std_weapon_2idle", 54),
    ("std_weapon_crouch", 55),
    ("std_weapon_crouch_fwd", 56),
    ("std_weapon_crouch_left", 57),
    ("std_weapon_crouch_back", 58),
    ("std_weapon_crouch_right", 59),
    ("std_car_sit", 60),
    ("std_car_sit_lo", 61),
    ("std_car_sit_bad", 62),
    ("std_car_sit_pro", 63),
    ("std_car_sit_p", 64),
    ("std_car_sit_p_lo", 65),
    ("std_car_drive_left", 66),
    ("std_car_drive_right", 67),
    ("std_car_drive_left_lo", 68),
    ("std_car_drive_right_lo", 69),
    ("std_car_drive_left_bad", 70),
    ("std_car_drive_right_bad", 71),
    ("std_car_drive_left_pro", 72),
    ("std_car_drive_right_pro", 73),
    ("std_car_driveby_left", 74),
    ("std_car_driveby_right", 75),
    ("std_car_driveby_left_lo", 76),
    ("std_car_driveby_right_lo", 77),
    ("std_car_lookbehind", 78),
    ("std_car_lookbehind_bad", 79),
    ("std_car_lookbehind_pro", 80),
    ("std_boat_drive", 81),
    ("std_boat_drive_left", 82),
    ("std_boat_drive_right", 83),
    ("std_boat_lookbehind", 84),
    ("std_car_drive_left_slow", 85),
    ("std_car_drive_right_slow", 86),
    ("std_car_drive_left_bad_slow", 87),
    ("std_car_drive_right_bad_slow", 88),
    ("std_car_drive_left_pro_slow", 89),
    ("std_car_drive_right_pro_slow", 90),
    ("std_car_sit_truck", 91),
    ("std_car_drive_left_truck", 92),
    ("std_car_drive_right_truck", 93),
    ("std_car_lookbehind_truck", 94),
    ("std_car_sit_kart", 95),
    ("std_car_drive_left_kart", 96),
    ("std_car_drive_right_kart", 97),
    ("std_car_lookbehind_kart", 98),
    ("std_bike_pickup_lhs", 99),
    ("std_bike_pickup_rhs", 100),
    ("std_bike_pullup_lhs", 101),
    ("std_bike_pullup_rhs", 102),
    ("std_bike_elbow_lhs", 103),
    ("std_bike_elbow_rhs", 104),
    ("std_bike_falloff", 105),
    ("std_bike_fallback", 106),
    ("std_car_hookertalk", 107),
    ("std_crawlout_lhs", 108),
    ("std_crawlout_rhs", 109),
    ("std_rollout_lhs", 110),
    ("std_rollout_rhs", 111),
    ("std_get_up", 112),
    ("std_get_up_left", 113),
    ("std_get_up_right", 114),
    ("std_get_up_front", 115),
    ("std_jump_launch", 116),
    ("std_jump_launch_r", 117),
    ("std_jump_glide", 118),
    ("std_jump_land", 119),
    ("std_fall", 120),
    ("std_fall_glide", 121),
    ("std_fall_land", 122),
    ("std_fall_collapse", 123),
    ("std_fall_onback", 124),
    ("std_fall_onfront", 125),
    ("std_evade_step", 126),
    ("std_evade_dive", 127),
    ("std_climb_grab", 128),
    ("std_climb_idle", 129),
    ("std_climb_pullup", 130),
    ("std_climb_standup", 131),
    ("std_climb_standfinish", 132),
    ("std_climb_vaultover", 133),
    ("std_climb_vaultfinish", 134),
    ("std_xpress_scratch", 135),
    ("std_turn180", 136),
    ("std_turn_l", 137),
    ("std_turn_r", 138),
    ("std_arrest", 139),
    ("std_drown", 140),
    ("std_duck_cower", 141),
    ("std_handsup", 142),
    ("std_handscower", 143),
    ("std_partial_fucku", 144),
    ("std_phone_in", 145),
    ("std_phone_out", 146),
    ("std_phone_talk", 147),
    ("std_seat_down", 148),
    ("std_seat_up", 149),
    ("std_seat_idle", 150),
    ("std_atm", 151),
    ("std_abseil", 152),
    ("std_opendoor", 153),
    ("std_facial_surprisepanic", 154),
    ("std_facial_surprisemild", 155),
    ("std_facial_curiosity", 156),
    ("std_facial_anger", 157),
    ("std_facial_happiness", 158),
    ("std_facial_sadness", 159),
    ("std_facial_talking", 160),
    ("std_facial_chewing", 161),
    ("drive_relaxed_tap_l", 162),
    ("drive_relaxed_tap_r", 163),
    ("std_shove", 164),
    ("std_look", 165),
    ("std_endchat1", 166),
    ("std_endchat2", 167),
    ("std_endchat3", 168),
    ("std_car_smoking", 169),
    ("std_car_smoking_pass", 170),
    ("std_dam_arml_b", 171),
    ("std_dam_arml_f", 172),
    ("std_dam_arml_l", 173),
    ("std_dam_armr_b", 174),
    ("std_dam_armr_f", 175),
    ("std_dam_armr_r", 176),
    ("std_dam_legl_b", 177),
    ("std_dam_legl_f", 178),
    ("std_dam_legl_l", 179),
    ("std_dam_legr_b", 180),
    ("std_dam_legr_f", 181),
    ("std_dam_legr_r", 182),
    ("std_dam_stomach_b", 183),
    ("std_dam_stomach_f", 184),
    ("std_dam_stomach_l", 185),
    ("std_dam_stomach_r", 186),
    ("std_dead_in_car_lhs", 187),
    ("std_dead_in_car_rhs", 188),
    ("std_car_radio", 189),
    ("std_gang_weapon_idle", 190),
    ("std_num", 191),
    ("door_openleft", 192),
    ("door_openright", 193),
    ("bike_ride", 194),
    ("bike_ready", 195),
    ("bike_left", 196),
    ("bike_right", 197),
    ("bike_leanb", 198),
    ("bike_leanf", 199),
    ("bike_walkback", 200),
    ("bike_hit", 201),
    ("bike_driveby_lhs", 202),
    ("bike_driveby_rhs", 203),
    ("bike_driveby_forward", 204),
    ("bike_ride_p", 205),
    ("bike_bunnyhop", 206),
    ("bike_pedal", 207),
    ("bike_sprint", 208),
    ("attack_1", 209),
    ("attack_2", 210),
    ("attack_extra1", 211),
    ("attack_extra2", 212),
    ("attack_3", 213),
    ("melee_attack_1", 214),
    ("melee_attack_2", 215),
    ("melee_attack_3", 216),
    ("melee_ground", 217),
    ("melee_running", 218),
    ("melee_hit_1", 219),
    ("melee_hit_2", 220),
    ("melee_hit_3", 221),
    ("melee_block", 222),
    ("melee_idle", 223),
    ("weapon_attack", 224),
    ("weapon_attack_crouch", 225),
    ("weapon_reload", 226),
    ("weapon_reload_crouch", 227),
    ("weapon_throw_start", 228),
    ("weapon_throw_lo", 229),
    ("weapon_throw_hi", 230),
    ("gangdb_window_lhs", 231),
    ("gangdb_roof_lhs", 232),
    ("gangdb_fwd_lhs", 233),
    ("gangdb_bak_lhs", 234),
    ("gangdb_window_rhs", 235),
    ("gangdb_roof_rhs", 236),
    ("gangdb_fwd_rhs", 237),
    ("gangdb_bak_rhs", 238),
    ("beach_lie_male_1", 239),
    ("beach_lie_male_2", 240),
    ("beach_lie_female_1", 241),
    ("beach_lie_female_2", 242),
    ("beach_lie_female_3", 243),
    ("sunbathe_down_male_1", 244),
    ("sunbathe_down_male_2", 245),
    ("sunbathe_down_female_1", 246),
    ("sunbathe_down_female_2", 247),
    ("sunbathe_down_female_3", 248),
    ("sunbathe_up_male_1", 249),
    ("sunbathe_up_male_2", 250),
    ("sunbathe_up_female_1", 251),
    ("sunbathe_up_female_2", 252),
    ("sunbathe_up_female_3", 253),
    ("sunbathe_idlea_male_1", 254),
    ("sunbathe_idleb_male_1", 255),
    ("sunbathe_idlec_male_1", 256),
    ("sunbathe_idlea_female_1", 257),
    ("sunbathe_idleb_female_1", 258),
    ("sunbathe_idlec_female_1", 259),
    ("medic_cpr", 260),
    ("player_idle1", 261),
    ("player_idle2", 262),
    ("player_idle3", 263),
    ("player_idle4", 264),
    ("riot_angry", 265),
    ("riot_angry_b", 266),
    ("riot_chant", 267),
    ("riot_punches", 268),
    ("riot_shout", 269),
    ("riot_challenge", 270),
    ("riot_fuckyou", 271),
    ("strip_a", 272),
    ("strip_b", 273),
    ("strip_c", 274),
    ("strip_d", 275),
    ("strip_e", 276),
    ("strip_f", 277),
    ("strip_g", 278),
    ("gang_talk_a", 279),
    ("gang_talk_b", 280),
    ("gang_talk_c", 281),
    ("gang_talk_d", 282),
    ("gang_talk_e", 283),
    ("gang_talk_f", 284),
    ("gang_talk_g", 285),
    ("gang_talk_h", 286),
    ("gang_drugs_deal", 287),
    ("gang_drugs_buy", 288),
    ("gang_greet_a", 289),
    ("gang_greet_b", 290),
    ("gang_greet_ca", 291),
    ("gang_greet_cb", 292),
    ("gang_greet_d", 293),
    ("gang_greet_e", 294),
    ("gang_greet_f", 295),
    ("gang_shake_car", 296),
    ("gang_barge_car", 297),
    ("gang_kick_car", 298),
    ("gang_drink", 299),
    ("gang_smoke", 300),
    ("gang_drink_fat", 301),
    ("gang_smoke_fat", 302),
    ("gang_carlean_in", 303),
    ("gang_carlean_loop", 304),
    ("gang_carlean_out", 305),
    ("gang_join_yes", 306),
    ("gang_join_no", 307),
    ("attr_seatstep_down", 308),
    ("attr_seatstep_up", 309),
    ("attr_seatstep_idle", 310),
    ("swim_breast", 311),
    ("swim_crawl", 312),
    ("swim_dive", 313),
    ("swim_uwater", 314),
    ("swim_uwater_idle", 315),
    ("swim_jump", 316),
    ("carry_pickup", 317),
    ("carry_hold", 318),
    ("carry_putdown", 319),
    ("handsignal1", 320),
    ("handsignal2", 321),
    ("handsignal3", 322),
    ("handsignal4", 323),
    ("handsignal5", 324),
    ("int_shop_shelf", 325),
    ("int_shop_pay", 326),
    ("int_shop_serve", 327),
    ("int_office_desk_in", 328),
    ("int_office_desk_out", 329),
    ("int_office_desk_idleloop", 330),
    ("int_office_desk_typeloop", 331),
    ("int_office_desk_boredloop", 332),
    ("int_office_desk_crash", 333),
    ("int_office_desk_drink", 334),
    ("int_office_desk_read", 335),
    ("int_office_desk_watch", 336),
    ("int_bedrm_bed_in_l", 337),
    ("int_bedrm_bed_loop_l", 338),
    ("int_bedrm_bed_out_l", 339),
    ("int_bedrm_bed_in_r", 340),
    ("int_bedrm_bed_loop_r", 341),
    ("int_bedrm_bed_out_r", 342),
    ("int_lounge_chair_in", 343),
    ("int_lounge_chair_out", 344),
    ("int_lounge_chair_loop", 345),
    ("int_kitchen_sink", 346),
    ("stealth_ready", 347),
    ("stealth_attack", 348),
    ("stealth_hit_part1", 349),
    ("stealth_hit_part2", 350),
    ("veh_align_lhs", 351),
    ("veh_align_rhs", 352),
    ("veh_alignhi_lhs", 353),
    ("veh_alignhi_rhs", 354),
    ("veh_open_outside_front_lhs", 355),
    ("veh_open_outside_front_rhs", 356),
    ("veh_open_outside_rear_lhs", 357),
    ("veh_open_outside_rear_rhs", 358),
    ("veh_getin_front_lhs", 359),
    ("veh_getin_front_rhs", 360),
    ("veh_getin_rear_lhs", 361),
    ("veh_getin_rear_rhs", 362),
    ("veh_getin_window", 363),
    ("veh_pullout_lhs", 364),
    ("veh_pullout_rhs", 365),
    ("veh_pullout_window", 366),
    ("veh_close_inside_front_lhs", 367),
    ("veh_close_inside_front_rhs", 368),
    ("veh_close_inside_rear_lhs", 369),
    ("veh_close_inside_rear_rhs", 370),
    ("veh_shuffle_lhs", 371),
    ("veh_shuffle_rhs", 372),
    ("veh_getout_front_lhs", 373),
    ("veh_getout_front_rhs", 374),
    ("veh_getout_rear_lhs", 375),
    ("veh_getout_rear_rhs", 376),
    ("veh_getout_window", 377),
    ("veh_jacked_lhs", 378),
    ("veh_jacked_rhs", 379),
    ("veh_close_outside_front_lhs", 380),
    ("veh_close_outside_front_rhs", 381),
    ("veh_close_outside_rear_lhs", 382),
    ("veh_close_outside_rear_rhs", 383),
    ("veh_jumpout_lhs", 384),
    ("veh_jumpout_rhs", 385),
    ("veh_close_door_rolling", 386),
    ("veh_fall_out_lhs", 387),
    ("veh_fall_out_rhs", 388),
    ("veh_open_outside_locked_lhs", 389),
    ("veh_open_outside_locked_rhs", 390),
    ];
    /// animation groups
    pub const anim_groups: &[(&str, i32)] = &[
    ("std_ped", 0),
    ("std_door", 1),
    ("bike_ped", 2),
    ("bikev_ped", 3),
    ("bikeh_ped", 4),
    ("biked_ped", 5),
    ("bikew_ped", 6),
    ("bmx_ped", 7),
    ("mtb_ped", 8),
    ("choppa_ped", 9),
    ("quad_ped", 10),
    ("attack_python", 11),
    ("attack_python_poor", 12),
    ("attack_colt45", 13),
    ("attack_colt45_cop", 14),
    ("attack_colt45_pro", 15),
    ("attack_sawnoff", 16),
    ("attack_sawnoff_pro", 17),
    ("attack_silenced", 18),
    ("attack_shotgun", 19),
    ("attack_shotgun_poor", 20),
    ("attack_buddysgun", 21),
    ("attack_buddy_poor", 22),
    ("attack_uzi", 23),
    ("attack_uzi_poor", 24),
    ("attack_rifle", 25),
    ("attack_rifle_poor", 26),
    ("attack_sniper", 27),
    ("attack_grenade", 28),
    ("attack_flame", 29),
    ("attack_rocket", 30),
    ("attack_spraycan", 31),
    ("attack_goggles", 32),
    ("melee_unarmed_1", 33),
    ("melee_unarmed_2", 34),
    ("melee_unarmed_3", 35),
    ("melee_unarmed_4", 36),
    ("melee_bbbat_1", 37),
    ("melee_golfclub_1", 38),
    ("melee_knife_1", 39),
    ("melee_sword_1", 40),
    ("melee_dildo", 41),
    ("melee_flowers", 42),
    ("melee_chainsaw", 43),
    ("melee_kick_std", 44),
    ("melee_pistolwhip", 45),
    ("medic_ped", 46),
    ("beach_ped", 47),
    ("sunbathe_ped", 48),
    ("player_idles_ped", 49),
    ("riot_ped", 50),
    ("stripper_ped", 51),
    ("gang_ped", 52),
    ("attr_ped", 53),
    ("player_ped", 54),
    ("player_fat_ped", 55),
    ("player_muscle_ped", 56),
    ("player_rocket_ped", 57),
    ("player_fat_rocket_ped", 58),
    ("player_muscle_rocket_ped", 59),
    ("player_2armed_ped", 60),
    ("player_fat_2armed_ped", 61),
    ("player_muscle_2armed_ped", 62),
    ("player_bbbat_ped", 63),
    ("player_fat_bbbat_ped", 64),
    ("player_muscle_bbbat_ped", 65),
    ("player_chainsaw_ped", 66),
    ("player_fat_chainsaw_ped", 67),
    ("player_muscle_chainsaw_ped", 68),
    ("player_sneak_ped", 69),
    ("player_jetpack_ped", 70),
    ("swim_ped", 71),
    ("gang_driveby", 72),
    ("bike_driveby", 73),
    ("cop_driveby", 74),
    ("quad_driveby", 75),
    ("player_fat_tired_ped", 76),
    ("handsignal_ped", 77),
    ("handsignal_pedl", 78),
    ("handsignal_lhand", 79),
    ("handsignal_rhand", 80),
    ("carry_box", 81),
    ("carry_box_05", 82),
    ("carry_box_105", 83),
    ("int_house_ped", 84),
    ("int_office_ped", 85),
    ("int_shop_ped", 86),
    ("stealth_knife", 87),
    ("veh_std", 88),
    ("veh_low", 89),
    ("veh_trk", 90),
    ("veh_bikestd", 91),
    ("veh_bikesport", 92),
    ("veh_bikevespa", 93),
    ("veh_bikeharley", 94),
    ("veh_bikedirt", 95),
    ("veh_bikewayf", 96),
    ("veh_bikebmx", 97),
    ("veh_bikemtb", 98),
    ("veh_bikechoppa", 99),
    ("veh_bikequad", 100),
    ("veh_van", 101),
    ("veh_rustler", 102),
    ("veh_coach", 103),
    ("veh_bus", 104),
    ("veh_dozer", 105),
    ("veh_kart", 106),
    ("veh_convertible", 107),
    ("veh_mtruck", 108),
    ("veh_traincarriage", 109),
    ("veh_std_high", 110),
    ("veh_std_vortex", 111),
    ("veh_tank", 112),
    ("veh_bfinj", 113),
    ("veh_lear", 114),
    ("veh_harrier", 115),
    ("veh_std_upright", 116),
    ("veh_nevada", 117),
    ("num_assocgroups", 118),
    ];
}
