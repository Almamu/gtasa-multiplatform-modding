# Research: The Game's Constants and Enums for Every Mod Language

Inventory done 2026-12-29 against gtasa-windows-matching, gtasa-android-matching and
gtasa-ps2-matching at their current `main` (each set's revision is recorded when it's imported,
R3). "Same" below means identical names and values.

## R1. Which sets go in

**Decision**: the sets in the table below, each in full. A set is in if a mod deals with its
values (a host function takes or returns them now, or a mod reads them from the game's data or
the script world). Engine internals are out.

| gtasamf set | The game's enum or group (PC header under `src/Game/`) | Entries |
|---|---|---|
| `weapon_types` | `eWeaponType` (Weapons/WeaponInfo.h) | 59 |
| `weapon_slots`, `weapon_skills`, `fire_types`, `weapon_states` | `eWeaponSlot`, `eWeaponSkill`, `eFireType` (WeaponInfo.h), `eWeaponState` (Weapon.h) | 13, 5, 7, 5 |
| `explosion_types` | `eExplosionType` (Weapons/explosion.h) | 14 |
| `ped_types` | `ePedType` (Peds/PedType.h), with `NUM_GANGS` | 33 + 1 |
| `ped_stats` | `ePedStats` (Peds/PedType.h) | 44 |
| `acquaintances` | `eAcquaintanceType` (Peds/PedType.h) | 6 |
| `cop_types` | `eCopType` (Peds/copped.h) | 8 |
| `ped_states`, `move_states` | `ePedState`, `eMoveState` (Peds/Ped.h) | 66, 8 |
| `melee_combos`, `driveby_styles` | `eMeleeCombo`, `eDrivebyStyle` (Task/TaskAttack.h) | 18, 9 |
| `stats` | Core/Stats.h's float, integer and "playing time" anonymous enums, with `FIRST_INT_STAT`, `MAX_INT_STATS` | 83 + 224 (+ the 19 aliases) |
| `stat_mod_abilities`, `stat_messages` | `eStatModAbilities`, the `STAT_INC_…` anonymous enum (Core/Stats.h) | 16, 60 |
| `radar_sprites` | the `RADAR_SPRITE_…` anonymous enum (FrontEnd/Radar.h) | 65 |
| `blip_types`, `blip_displays`, `blip_appearances`, `blip_heights` | `eBlipType`, `eBlipDisplay`, `eCoordBlipAppearance`, the `BLIP_HEIGHER_…` enum (Radar.h) | 9, 4, 3, 3 |
| `vehicle_types`, `vehicle_upgrade_positions`, `vehicle_upgrades` | `VehicleType`, `VehicleUpgradePosn` (ModelInfo/VehicleModelInfo.h), the `VEHICLE_UPGRADE_…` enum (Control/script.h) | 13, 19, 17 |
| `vehicle_colours` | `NUM_VEHICLE_COLOURS`, `NUM_VEHICLE_COLOUR_SLOTS`, `MAX_POSSIBLE_VEHICLE_COLOURS` | 3 |
| `handling_ids`, `handling_flags`, `vehicle_model_flags` | the `VT_…` enum, `VehHandlingFlags`, `VehModelFlags` (Vehicles/handlingMgr.h) | 211, 29, 32 |
| `car_lock_states`, `flight_models`, the damage sets | `eCarLockState`, `eFlightModel` (Vehicles/Vehicle.h), DamageMgr.h's enums | 8, 9, small |
| `car_missions`, `driving_modes`, `temp_actions` | Control/autopilot.h's `MISSION_…`, `DRIVINGMODE_…`, `TEMPACT_…` | 69, 7, 25 |
| `car_nodes`, `bike_nodes`, `ped_nodes`, … | Renderer/HierarchyIds.h's enums | 11–26 each |
| `weather_types`, `weather_regions` | `eWeatherType`, `eWeatherRegion` (Renderer/weather.h) | 24, 5 |
| `pickup_types` | the `PICKUP_…` enum (Control/pickups.h) | 23 |
| `levels`, `areas` | `eLevelName`, `eVisibleArea` (Core/Game.h) | 5, 20 |
| `zone_types`, `pop_races`, `pop_zones`, `pop_groups` | `eZoneType`, `POPRACE_…` (Core/zones.h), Peds/PopCycle.h's groups | 4, 16, 21, 19 |
| `interior_types` | `eInteriorType` (Renderer/2DEffect.h) | 11 |
| `crime_types`, `wanted_levels` | `eCrimeType` (Core/Crime.h), `eWantedLevel` (Core/Wanted.h) | 24, 7 |
| `radio_stations` | `eRadioStations` (Audio/RadioStations.h) | 15 |
| `animations`, `anim_groups` | `AnimationId`, `AssocGroupId` (Animation/AnimManagerData.h) | 391, 119 |
| `garage_types` | the `GARAGE_…` enum (Control/garages.h), `MAX_NUM_GARAGES` | 46 + 1 |
| `surface_types` | the `SURFACE_TYPE_…` enum (Core/SurfaceTable.h) | 180 |
| `clothes_…` | `ePlayerClothesModels`, `…Textures`, `…Rules` (Clothes/clothes.h) | 11, 19, 8 |
| `camera_modes` | the `MODE_…` enum (Core/Camera.h) | 66 |
| `marker_types`, `checkpoint_types`, `corona_types` | Renderer/specialfx.h, Coronas.h | 8, 10, 11 |
| `font_styles`, `font_alignments` | Renderer/font.h | 8, 3 |
| `entity_types`, `entity_statuses`, `model_info_types`, `ped_pieces` | Core/Entity.h, ModelInfo/BaseModelInfo.h, PedModelInfo.h | 7, 13, 10, 10 |
| `models` (on its own, R5) | `eModelId` (Core/ModelIds.h, generated from the game's IDE files) | 14,832 |

**Left out, because a value differs between supported builds** (FR-003; reported by the import):
- `eCheat`: Android has 112 entries and every shared one has another value (`FASTWEATHER` 11 on
  PC, 18 on Android).
- The HUD colours: Android inserts `HUD_COLOUR_NEWBLUE` at 4 and the twelve after it move.
- Entries only, not whole sets: the `NUM_…` terminators of `e_ControllerAction`, `LANGUAGE` and
  `BIG_MESSAGE_…`, which Android extends. (Controller actions, languages and big messages aren't in
  the table anyway; listed for when they are.)

**Out as internals**: the audio enums (tracks, banks, sounds, speech), events and task types, the
streaming flags, loading states, menus and front-end sprites, RenderWare and RsKeyCodes, path
finding, camera internals, profiling. **Out as not the game's code**: script opcodes (`COMMAND_…`,
2,638; Android has 67 more), mission-script globals, zone names (data, `info.zon`), cheat key
hashes.

**Rationale**: covers every value the 006 ports re-defined (stats, gangs through `PedType`), every
enum a 006 host function takes or returns, and what the #11 ports to come need (weapons, peds,
vehicles, pickups, weather). Each set is all-or-nothing except for platform differences.

**Alternatives considered**: every enum in the code (the user chose against it); a hand-written
list of values (drifts, and is what the ports did).

## R2. Which builds a value must agree on

**Decision**: a value is exported only if PC 1.0 (gtasa-windows-matching) and Android
(gtasa-android-matching) agree on it. sa_modern's game code is the Android version's, so these
two are the two supported builds. PS2 is compared and its differences reported, but they don't
block: PS2 isn't a supported build yet. Today's only PS2 difference in the table is
`eRadioStations` (`RS_OFF` and `RS_MP3` swap, and `NUM_` is 13 not 14).

**Caveat recorded**: the PS2 decompilation started from PC's sources and fixes differences in
place, so "same as PC" on PS2 can mean "not corrected yet". Only a difference is evidence.

**Rationale**: constitution I (one value everywhere) for the builds gtasamf runs on, with an early
warning for the next one.

**Alternatives considered**: per-platform values (breaks "the same .wasm everywhere"); PC only
(sa_modern would get wrong cheats and HUD colours).

## R3. Where the definition comes from

**Decision**: three pieces.

1. **Each decompilation exports its enums** as a plain text dump: a new `tools/export-enums.py` in
   gtasa-windows-matching and in gtasa-android-matching (from its DWARF, which has the original
   names), and in gtasa-ps2-matching. One line per enumerator: the enum's name (or `@` and its
   first enumerator, for an anonymous one), the enumerator, its value, the header, and whether the
   name is the original or invented (the decomps' `// real name unknown` and "name invented"
   markers). Selected `#define` groups come along by name. The first line records the project and
   the revision (`git rev-parse HEAD`, plus `-dirty`), as `export-symbols.py` does for the symbols
   file. These are contributions to the decomp projects, generic and useful beyond gtasamf.
2. **gtasamf says what it takes**: `api/game-values.sets`, hand-written, lists each gtasamf set:
   its name, description, and the enums and defines it takes from the dumps.
3. **An import script** (`cmake/ImportGameValues.cmake`, run on request, not in the build) reads the
   sets file and the three dumps, applies R2, and writes `api/game-values.tsv` (the definition,
   committed, never edited) and a report (added, removed, changed, left out, and PS2's
   differences). It fails if a name gtasamf released is gone or has another value (R7). A manual
   entry, if ever needed, goes in `api/game-values.overrides` with its reason (constitution III).

**Rationale**: the same pattern as the symbols file: the decomps own the facts and export them with
their revision; gtasamf owns the choice and commits a reviewable copy. Mods compile against it, so
it must be in the repository (the symbols file is read at run time; this can't be).

**Alternatives considered**: parsing the decomps' headers from gtasamf (couples gtasamf to their
source layout; the decomps already know which names are invented); copying headers (decompiled
source in the repository, against the Legal rule); hand-kept values (constitution III).

## R4. The definition's format and the generator

**Decision**: `api/game-values.tsv`, one line per entry: set, name, value, since (the interface
version that added it), flags (`alias`, `invented`, `deprecated=<replacement>`). Sets are
described by `#set` lines (name, description, source enum, revision). The existing generator
(`cmake/GenerateHostInterface.cmake`) reads it with `file(STRINGS)`, line by line.

**Rationale**: about 18,000 lines with the models. `string(JSON GET …)` re-parses the document on
every call, which would make a JSON definition quadratic in CMake; a line format reads in one pass
(measured 2026-12-29: 006's generator already takes 1.8 s for its 182-line JSON). Diffs stay one line per change.

**Alternatives considered**: adding the values to `api/host-interface.json` (too slow, R4's
measurement, and buries the interface in data); a generator in another language (the build has
only CMake and a C++ compiler on every host; 006 R4).

## R5. How each language gets the values

Every language reaches a value through its set (R6): `weapon_types.ak47`. Examples are in
contracts/bindings.md.

**Decision**:
- **C++**: `include/gtasamf/mod/game.h`, every set but `models`, as
  `namespace gtasamf::game::weapon_types { inline constexpr std::int32_t ak47 = 30; }`.
  `include/gtasamf/mod/game_models.h` has `gtasamf::game::models`. For listing, each set's entries
  as an array in a namespace of their own, `gtasamf::game::sets::weapon_types` (name and value),
  and `gtasamf::game::name(set, value)`. Arrays sit apart from the values so an entry can never
  clash with them; what a mod doesn't use, the linker drops.
- **C** (the same headers, no namespaces): the same path as one macro,
  `GTASAMF_GAME_WEAPON_TYPES_AK47`; arrays `gtasamf_game_set_weapon_types[]` with
  `GTASAMF_GAME_SET_WEAPON_TYPES_COUNT`, and `gtasamf_game_name(set, count, value)`.
- **Rust**: `gtasamf::game::weapon_types::ak47` (`pub const ak47: i32 = 30;`, the generated modules
  allow lower-case constants), `gtasamf::game::sets::weapon_types` (`&[(&str, i32)]`),
  `gtasamf::game::name(set, value)`; `gtasamf::game::models` likewise. Unused constants and slices
  aren't linked in.
- **Lua and JavaScript**: `gtasamf.game` (Lua) and `import { game } from "gtasamf"` (JS). Reading
  `game.weapon_types` gives the set (a table the binding makes on first use, or nil for no such
  set); reading `.ak47` on it asks the core the first time and keeps the answer (Lua `__index`, a
  JS `Proxy`). `game.list("weapon_types")` and `game.name("weapon_types", 30)` list and name; no
  set is called `list` or `name` (the import refuses one). The lookups are three new `gtasamf_rt`
  imports (runtime modules only, like `file_read`): `game_value(set, name)`, `game_entry(set,
  index)`, `game_name(set, value)`. Models need no separate load: only the names a script reads
  are kept in its memory.
- The core holds the table once, generated as `core/common/mods/game_values.inc` (sorted by set
  and name for binary search, plus each set's entries in order).

**Rationale**: compiled languages pay nothing at run time and keep only what they use (FR-005,
FR-007). Script runtimes keep no copy: a table in `lua.wasm` would be copied into every script
mod's linear memory (WAMR instantiates data segments per instance), about 300 KB with the models.
And updating the values doesn't change the committed runtime modules: only the core's table.
One path per value (`set.entry`) in every language, the user's choice (spec Clarifications).

**Alternatives considered**: the game's prefixed names flat in one namespace
(`game::WEAPONTYPE_AK47`; the user preferred namespaces); tables compiled into the runtimes
(memory per mod, a runtime rebuild for every value update); host-interface imports for compiled
mods too (a call for a constant); C++ `enum class` per set (aliases and the `NUM_` counts are
awkward in one, and it would differ from C and Rust; plain constants are the same everywhere).

## R6. Names

**Decision**:
- **Sets**: gtasamf's names, lower case with `_`, plural for kinds of things (R1's table), stable
  once released. Never `list`, `name` or `sets`.
- **Entries**: the game's name, lower-cased, without the set's prefix. The sets file gives each
  source its prefix (`strip WEAPONTYPE_`); an entry that doesn't start with it keeps its whole name
  (`stats.respect_total`: the game's stat names have no prefix; `ped_types.num_gangs`).
- **Not an identifier**: a name that would start with a digit gets a leading `_`
  (`models._711_c`, `models._8road2`); one that is a reserved word in any supported language (C,
  C++, Rust, Lua, JavaScript) gets a trailing `_` (`default_`, `null_`, `char_`, `float_`). One
  spelling for every language, whichever reserves it. Checked against the 15,604 names of the
  biggest sets today: 10 start with a digit and 4 are reserved words.
- **Clashes**: entry names must be unique in their set after this; the import fails on a clash
  and the sets file spells one with `rename` and a reason. C's macro (`GTASAMF_GAME_<SET>_<ENTRY>`,
  upper case) must be unique too; the import checks it.
- **The game's name stays known**: each entry records its original game name; the reference shows
  it beside the entry, so a reader of the decompilations can find `WEAPONTYPE_AK47` as
  `weapon_types.ak47`.
- The spelling is stored in the definition, not recomputed, so a later language that reserves
  another word can't rename a released entry; that language's binding spells it with its own
  documented rule.

**Original or invented**: Android's names come from its DWARF (original); PC's enums mostly reuse
them; nearly every `#define` name is invented (`// real name unknown`). Each entry records which,
and the reference marks invented names, which are the likeliest to be renamed later (R7).

## R7. Versioning

**Decision**: the values are part of the host interface's version (FR-009): this feature is 1.1.
Adding sets or entries is MINOR; each entry records the version that added it. A released name
never changes its value or disappears: when a decomp renames it, the import keeps the old name as
an alias with `deprecated=<new name>`, for at least one MINOR version (constitution V). The import
compares against the committed definition and fails on a removal or a value change unless the
sets file records the decision.

**Rationale**: compiled mods inline the values, so an old `.wasm` never breaks; script mods look up
names at run time, so a dropped name would break them silently.

## R8. Costs and limits

- **Core table**: about 18,000 entries; names about 230 KB, values and indices about 110 KB, in
  read-only data. Fine on PC and sa_modern's targets; PS2 (32 MB) will want it in a file or
  compressed, decided when PS2 is supported.
- **Lookup**: a binary search over the names, under 1 µs; the first read of a name from a script
  is one host call, later reads are a table hit (SC-003).
- **Generator**: one pass over the TSV; the `host_interface_drift` test covers the new outputs.

## R9. 006's constants

**Decision**: 006's own constants (`GANG_*`, `BLIP_*`, `COLLECTIBLE_*`…) stay as they are: they're
gtasamf's API, documented with it. `GANG_GROVE` (1) and the game's `ped_types.gang2` (8, `PEDTYPE_GANG2`) are
different numberings of the same gangs; the reference says so. Achievements switches to the
game's stats (`game.stats.respect_total`) and gtasamf's
`GANG_GROVE` (FR-013).
