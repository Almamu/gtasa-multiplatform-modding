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
| `WeaponType` | `eWeaponType` (Weapons/WeaponInfo.h) | 59 |
| `WeaponSlot`, `WeaponSkill`, `FireType`, `WeaponState` | `eWeaponSlot`, `eWeaponSkill`, `eFireType` (WeaponInfo.h), `eWeaponState` (Weapon.h) | 13, 5, 7, 5 |
| `ExplosionType` | `eExplosionType` (Weapons/explosion.h) | 14 |
| `PedType` | `ePedType` (Peds/PedType.h), with `NUM_GANGS` | 33 + 1 |
| `PedStats` | `ePedStats` (Peds/PedType.h) | 44 |
| `Acquaintance` | `eAcquaintanceType` (Peds/PedType.h) | 6 |
| `CopType` | `eCopType` (Peds/copped.h) | 8 |
| `PedState`, `MoveState` | `ePedState`, `eMoveState` (Peds/Ped.h) | 66, 8 |
| `MeleeCombo`, `DrivebyStyle` | `eMeleeCombo`, `eDrivebyStyle` (Task/TaskAttack.h) | 18, 9 |
| `Stat` | Core/Stats.h's float, integer and "playing time" anonymous enums, with `FIRST_INT_STAT`, `MAX_INT_STATS` | 83 + 224 (+ the 19 aliases) |
| `StatModAbility`, `StatMessage` | `eStatModAbilities`, the `STAT_INC_…` anonymous enum (Core/Stats.h) | 16, 60 |
| `RadarSprite` | the `RADAR_SPRITE_…` anonymous enum (FrontEnd/Radar.h) | 65 |
| `BlipType`, `BlipDisplay`, `BlipAppearance`, `BlipHeight` | `eBlipType`, `eBlipDisplay`, `eCoordBlipAppearance`, the `BLIP_HEIGHER_…` enum (Radar.h) | 9, 4, 3, 3 |
| `VehicleType`, `VehicleUpgradePosn`, `VehicleUpgrade` | `VehicleType`, `VehicleUpgradePosn` (ModelInfo/VehicleModelInfo.h), the `VEHICLE_UPGRADE_…` enum (Control/script.h) | 13, 19, 17 |
| `VehicleColour` | `NUM_VEHICLE_COLOURS`, `NUM_VEHICLE_COLOUR_SLOTS`, `MAX_POSSIBLE_VEHICLE_COLOURS` | 3 |
| `Handling`, `HandlingFlag`, `VehicleModelFlag` | the `VT_…` enum, `VehHandlingFlags`, `VehModelFlags` (Vehicles/handlingMgr.h) | 211, 29, 32 |
| `CarLock`, `FlightModel`, the damage sets | `eCarLockState`, `eFlightModel` (Vehicles/Vehicle.h), DamageMgr.h's enums | 8, 9, small |
| `CarMission`, `DrivingMode`, `TempAction` | Control/autopilot.h's `MISSION_…`, `DRIVINGMODE_…`, `TEMPACT_…` | 69, 7, 25 |
| `CarNode`, `BikeNode`, `PedNode`, … | Renderer/HierarchyIds.h's enums | 11–26 each |
| `Weather`, `WeatherRegion` | `eWeatherType`, `eWeatherRegion` (Renderer/weather.h) | 24, 5 |
| `Pickup` | the `PICKUP_…` enum (Control/pickups.h) | 23 |
| `Level`, `Area` | `eLevelName`, `eVisibleArea` (Core/Game.h) | 5, 20 |
| `ZoneType`, `PopRace`, `PopZone`, `PopGroup` | `eZoneType`, `POPRACE_…` (Core/zones.h), Peds/PopCycle.h's groups | 4, 16, 21, 19 |
| `Interior` | `eInteriorType` (Renderer/2DEffect.h) | 11 |
| `Crime`, `WantedLevel` | `eCrimeType` (Core/Crime.h), `eWantedLevel` (Core/Wanted.h) | 24, 7 |
| `RadioStation` | `eRadioStations` (Audio/RadioStations.h) | 15 |
| `Animation`, `AnimGroup` | `AnimationId`, `AssocGroupId` (Animation/AnimManagerData.h) | 391, 119 |
| `Garage` | the `GARAGE_…` enum (Control/garages.h), `MAX_NUM_GARAGES` | 46 + 1 |
| `Surface` | the `SURFACE_TYPE_…` enum (Core/SurfaceTable.h) | 180 |
| `Clothes…` | `ePlayerClothesModels`, `…Textures`, `…Rules` (Clothes/clothes.h) | 11, 19, 8 |
| `CameraMode` | the `MODE_…` enum (Core/Camera.h) | 66 |
| `Marker`, `Checkpoint`, `Corona` | Renderer/specialfx.h, Coronas.h | 8, 10, 11 |
| `FontStyle`, `FontAlign` | Renderer/font.h | 8, 3 |
| `EntityType`, `EntityStatus`, `ModelInfoType`, `PedPiece` | Core/Entity.h, ModelInfo/BaseModelInfo.h, PedModelInfo.h | 7, 13, 10, 10 |
| `Model` (on its own, R5) | `eModelId` (Core/ModelIds.h, generated from the game's IDE files) | 14,832 |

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

**Decision**:
- **C and C++**: `include/gtasamf/mod/game.h`, every set but `Model`, as `#define GTASA_<NAME>
  (<value>)` (the game's name, prefixed). `include/gtasamf/mod/game_models.h` has `Model`
  (`GTASA_MODEL_INFERNUS`). For listing: one `static const` array per set in the header
  (`gtasa_set_WeaponType[]`, names and values); the linker drops what isn't used.
- **Rust**: `gtasamf::game` with `pub const WEAPONTYPE_AK47: i32 = 30;` and `gtasamf::game::sets`
  for listing; `gtasamf::game::models` for `Model`. Unused constants and slices aren't linked in.
- **Lua and JavaScript**: `gtasamf.game` (Lua) and `import * as game from "gtasamf/game"` (JS):
  reading `game.WEAPONTYPE_AK47` asks the core the first time and keeps the answer in a table
  (Lua `__index`, a JS `Proxy`); `game.list("WeaponType")` and `game.name("WeaponType", 30)` for
  listing and naming. The lookups are three new `gtasamf_rt` imports (runtime modules only, like
  `file_read`): `game_value`, `game_entry`, `game_name`. Models need no separate load: only the
  names a script reads are kept in its memory.
- The core holds the table once, generated as `core/common/mods/game_values.inc` (sorted by name
  for binary search, plus each set's entries in order).

**Rationale**: compiled languages pay nothing at run time and keep only what they use (FR-005,
FR-007). Script runtimes keep no copy: a table in `lua.wasm` would be copied into every script
mod's linear memory (WAMR instantiates data segments per instance), about 300 KB with the models.
And updating the values doesn't change the committed runtime modules: only the core's table.

**Alternatives considered**: tables compiled into the runtimes (memory per mod, a runtime rebuild
for every value update); host-interface imports for compiled mods too (a call for a constant);
`GTASAMF_` as the C prefix (`GTASAMF_WEAPONTYPE_AK47` reads as gtasamf's own value; `GTASA_` marks
the game's).

## R6. Names

**Decision**: the game's enumerator names, unchanged (`WEAPONTYPE_AK47`, `PEDTYPE_GANG2`,
`RADAR_SPRITE_TAG`). Set names are gtasamf's, CamelCase, stable (R1's table). Names must be unique
across all sets (the C and flat script spellings need it); the import fails on a clash, and the
sets file can rename one entry with a documented reason. Names are upper case, so no language's
reserved word clashes; a name the game's data spells with a character that isn't a letter, a digit
or `_` is already mapped by `model-ids.py` (`MODEL_` plus the name, anything else made `_`).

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
gtasamf's API, documented with it. `GANG_GROVE` (1) and the game's `PEDTYPE_GANG2` (8) are
different numberings of the same gangs; the reference says so. Achievements switches to the
game's stat names (`game.RESPECT_TOTAL`; the game's stat names have no prefix) and gtasamf's
`GANG_GROVE` (FR-013).
