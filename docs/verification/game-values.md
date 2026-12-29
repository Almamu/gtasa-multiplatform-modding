# Verification: the game's values (spec 007)

The quickstart scenarios of `specs/007-game-constants/quickstart.md`, run 2026-12-29 on the
development machine (Linux x86-64), branch `007-game-constants`.

## The decompilations' exports

| Build | Project, revision | Enumerators | Enums | Defines |
|---|---|---|---|---|
| pc-1.0 | gtasa-windows-matching `93025f02c` (PR #49) | 27,454 | 459 | 2,894 |
| android-2.10 | gtasa-android-matching `6a340339c` (PR #2918), from the original's DWARF | 22,768 | 713 | 15,712 |
| ps2 | gtasa-ps2-matching `e00979b80` (PR #1604) | 27,563 | 480 | 2,968 |

## G1: the import is reproducible (US4, SC-004)

The import at those revisions, with the committed `api/game-values.tsv` as the release record:
78 sets, 17,297 entries, and `git diff --exit-code api/game-values.tsv` passes. It takes 17.6 s
(under SC-004's minute). The report:

- Left out, missing in gtasa-android-matching (filed as gtasa-android-matching#2917): `NUM_GANGS`,
  `MAX_INT_STATS`, `NUM_VEHICLE_UPGRADES`, `NUM_VEHICLE_COLOURS`, `NUM_VEHICLE_COLOUR_SLOTS`,
  `MAX_POSSIBLE_VEHICLE_COLOURS`. `vehicle_colours` has no entry until that's fixed, and isn't in
  the bindings yet.
- PS2 differs: `radio_stations` `RS_MP3` (12 on PC and Android, 13 on PS2), `RS_OFF` (13, 12),
  `NUM_RADIO_STATIONS` (14, 13).
- Not in any set because the builds disagree on the whole enum: `CCheat::eCheat` (every value
  differs on Android) and the HUD colours (Android adds `HUD_COLOUR_NEWBLUE` at 4).

## G2: a released name can't silently go (US4)

On scratch copies of the PC and Android dumps without `WEAPONTYPE_AK47` and with `PEDTYPE_GANG2`
= 99, the import fails, naming both (`weapon_types.ak47 (WEAPONTYPE_AK47) was released and isn't in
the dumps any more`, `ped_types.gang2 (PEDTYPE_GANG2) was released as 8 and is now 99`), and the
definition is untouched. The CTest `game_values_import` runs the same cases on fixture dumps, plus
`keep` (the entry stays, `kept`), a spelling clash, a C-name clash, a missing source and a set named
`list`.

## G3: bindings in step (FR-005, FR-010)

`host_interface_drift` passes: `game.h`, `game_models.h`, `game.rs`, `game_models.rs`,
`game_values.inc` and `docs/api/game-values.md` equal a fresh generation. The headers compile as
C89 (`-pedantic -Werror`), C11, and C++17 with both headers together.

## G4: conformance in every language (US1, US3, FR-012)

`ctest --preset host`: 13/13. The conformance mods, each through its own bindings: a dozen sets'
samples, the spellings (`_1gear_boost`, `default_`, `null_`), three models, missing names and sets,
listing `weapon_types` (59, `unarmed` to `flare`), naming (`ak47`, an alias's value naming the first
entry, an unknown value), and in the scripts caching (Lua `rawget`, JS `Object.keys`) and JS's
read-only objects.

| Mod | pass | fail |
|---|---|---|
| conformance-c | 152 | 0 |
| conformance-cpp | 165 | 0 |
| conformance-rust | 129 | 0 |
| conformance-lua | 153 | 0 |
| conformance-js | 139 | 0 |

A compiled mod importing `gtasamf_rt.game_value` is rejected (`fault-rt-import`).

## G5: script memory (US2, SC-003)

`test_game_values_memory.cpp`, with the `mods/test-game-values` mods:

- Lua's heap grows by **184 bytes** when a script reads `gtasamf.game.models.infernus` (under 4 KB).
- The instances' linear memory after `on_loaded` is the same with and without that read: Lua
  1,024 KiB and 1,024 KiB, JavaScript 2,048 KiB and 2,048 KiB.
- The core's lookup: 1.5 µs (debug build) for `entry_at` + `find` over all 14,832 models. The
  first read from a script on the laptop is still to be timed (G7).

**Compiled mods** (FR-007, T027): `conformance-c` uses model constants and lists `weapon_types`;
its `mod.wasm` (34,104 bytes) has no model name in it, only the listed set's names. Listing a set
links the whole set in: the Rust conformance mod listing `models::SET` was 401,678 bytes, 35,008
without it.

## G6, G7: in game

**sa_modern, Linux x86-64** (2026-12-29): sa_modern `main` (`2a053e4a4`) with its gtasamf submodule at
this branch (`5f651ab`), built with `nix/linux-port-shell.nix` (x86-64, no warnings), run on a private
Xvfb display (`ui1/run-007.sh`, the same as 006's M2 run) with the eight 006 mods rebuilt for 1.1:

- G7: every conformance mod `fail=0` in game (C 106, C++ 119, Rust 93, Lua 119, JS 105 passes; the
  game-value checks run in `on_loaded`), no faults over 1,392 frames, `SHUTDOWN: state=ready`.
- G6: WHOATEALLTHEPIES typed through the test pad after the intro: `MOD_LOG: id=achievements unlocked
  ACH06 I'll Have Two Number 9s` (the fat stat read as `game.stats.fat`), kept in
  `mod-data/achievements/data.bin` (`{"version":1,"list":"steam","unlocked":["ACH06"]}`).
  Achievements: 172 µs a frame on average.

**Retail PC**: not run yet. The core builds with MSVC x86 on the laptop (19/19 tests), but another
session's game held the laptop during this session (retail GTA:SA quits at start while another
instance runs); the test game was left as it was for 006's checks.
