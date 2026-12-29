# Implementation Plan: The Game's Constants and Enums for Every Mod Language

**Branch**: `007-game-constants` | **Date**: 2026-12-29 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/007-game-constants/spec.md`

## Summary

Mods get the game's own values by the game's own names, in every language, instead of copying
numbers out of a decompilation. About 75 game-value sets (weapons, ped types, stats, radar sprites,
vehicles, weather, pickups, animations…, research R1) plus the 14,832 model IDs, each value the
same on PC 1.0 and on sa_modern.

- **The facts come from the decompilations**: each one gains a generic `tools/export-enums.py`
  that dumps every enum and integer `#define` with its revision (contracts/enum-dump-format.md;
  Android's from its DWARF, so its names are the original ones). These are PRs to
  gtasa-windows-matching, gtasa-android-matching and gtasa-ps2-matching.
- **gtasamf chooses and commits**: `api/game-values.sets` (hand-written: which sets, from which
  enums) and an import script turn the dumps into `api/game-values.tsv` (generated, committed,
  never edited). The import keeps only values PC and Android agree on, reports PS2's differences,
  and fails if a released name would vanish or change (R2, R3, R7;
  contracts/game-values-definition.md).
- **The generator** (006's `cmake/GenerateHostInterface.cmake`) reads the TSV line by line and
  writes C/C++ headers, Rust modules, the core's lookup table and the reference (R4). The drift
  test covers them.
- **Every value is `<set>.<entry>`** in every language: `gtasamf::game::weapon_types::ak47` (C++,
  Rust), `gtasamf.game.weapon_types.ak47` (Lua, JavaScript), `GTASAMF_GAME_WEAPON_TYPES_AK47` (C).
  Entries are the game's names lower-cased without the set's prefix; a leading digit or a reserved
  word gets a `_` (`models._711_c`, `default_`), one spelling everywhere; the reference shows the
  game's own name beside each (R6).
- **Compiled mods** get compile-time constants and static listing arrays
  (`gtasamf::game::sets::weapon_types`); models in a header or module of their own (R5).
- **Script mods** (Lua, JavaScript) get `gtasamf.game`: a set appears on first use and each entry
  is looked up in the core the first time and cached. Three runtime-only imports (`gtasamf_rt.game_value`,
  `game_entry`, `game_name`) serve them, so the runtimes carry no table and a values update
  doesn't change `lua.wasm` or `javascript.wasm` (R5).
- **Version**: host interface 1.0 → **1.1** (MINOR: additions only).
- **The ports**: Achievements drops its own stat and gang tables (FR-013).

## Technical Context

**Language/Version**: CMake 3.20+ script mode (import and generator, as in 006); C++20 (core
table and imports); C89-compatible C for the guest headers; Rust 2021 (crate); C for the Lua and
JavaScript runtimes' bindings; Python 3 in the decompilation repos' devenvs (their exporters).

**Primary Dependencies**: none new. The decomps' existing tooling (Android's DWARF reader in
`tools/dwarf2h.py`; PC's and PS2's headers and their `real name unknown` / `name invented`
markers); 006's generator, runtimes and conformance mods.

**Storage**: `api/game-values.sets`, `api/game-values.tsv` (≈18,000 lines), optional
`api/game-values.overrides`; generated outputs committed as 006's are.

**Testing**: `host_interface_drift` (extended to the new outputs); host unit tests for the core's
lookup (name to value, listing, value to name, aliases, bad arguments) and the three runtime
imports; the conformance mods in all five languages (FR-012); the import's failure cases (G2) as a
CTest running the import on fixture dumps under `tests/host/data/enums/`; the memory check (G5).

**Target Platform**: every build: retail PC 1.0 (x86) and sa_modern (Linux x86-64/i386/arm64,
Windows x86/x64, macOS arm64/x86_64). No game access, so no backend work and nothing per platform.

**Project Type**: library / SDK (host interface data, guest bindings, core table).

**Performance Goals**: compiled mods: zero run-time cost. Scripts: first read of a name under
1 ms (one host call, binary search under 1 µs); later reads a table hit (SC-003).

**Constraints**: no decompiled source in the repository (names, values, short descriptions only);
values identical on PC and Android; a script mod that reads no game value uses no more memory
than before (within 4 KB); the generator stays linear (R4).

**Scale/Scope**: ≈75 sets, ≈3,000 entries plus 14,832 models; core table ≈340 KB read-only (R8).

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Status |
|---|---|
| I. One API, every platform | Pass. One value per name on every supported build; values that differ are left out (R2). No platform types or addresses. |
| II. Layering | Pass. Definition → generated bindings; the runtimes' bindings add nothing the definition doesn't define (lookups of its entries). Mods don't touch the core. |
| III. Platform isolation, generated files | Pass. The values come from the decomps' exports with their revisions; the TSV is generated and never hand-edited; manual entries only via `game-values.overrides` with reasons. No capability: nothing here reaches the game, so it's available on every build (stated in the reference). |
| IV. Hooks and lifecycle | Pass. No hooks. The three imports are valid in every phase, main thread, as 006's `gtasamf_rt` imports. |
| V. API stability | Pass. 1.1, additions only; released names never change value or vanish (the import enforces, R7); renames keep the old name as deprecated. |
| VI. Verifiable | Pass. Host tests, drift test, conformance in every language, retail and sa_modern runs (quickstart G1–G7). |
| VII. Sandbox | Pass. The imports validate every pointer and length; runtime-only, as `file_read`. |
| VIII. Source changes as hooks | N/A. No change to any game's source; sa_modern needs only the submodule bump. |
| Legal | Pass. Enumerator names, integer values and gtasamf's own one-line descriptions; no source, no assets. Model names are the data files' model names, as the decomp's generated header already carries. |
| Components / platforms (workflow) | Host interface (definition, 1.1), guest bindings (C, C++, Rust, Lua, JS), core (table, imports), runtimes (bindings, rebuilt once). External: the three decomps' exporters. Every platform; capability: always available. |

No violations; Complexity Tracking is empty.

**Re-check after Phase 1**: unchanged. The design adds no game access, no platform branch and no
hook; the only new imports are runtime-only lookups over generated data.

## Project Structure

### Documentation (this feature)

```text
specs/007-game-constants/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
├── contracts/
│   ├── enum-dump-format.md        # what the decomps' exporters write
│   ├── game-values-definition.md  # sets file, TSV, import, generated outputs
│   └── bindings.md                # each language's surface, the gtasamf_rt imports
└── tasks.md                       # /speckit-tasks
```

### Source Code (repository root)

```text
api/
├── host-interface.json            # version 1.1; the three gtasamf_rt imports documented
├── game-values.sets               # NEW, hand-written: which sets, from which enums
├── game-values.tsv                # NEW, generated by the import
└── game-values.overrides          # NEW only if ever needed
cmake/
├── ImportGameValues.cmake         # NEW: dumps + sets → TSV + report
└── GenerateHostInterface.cmake    # + reads the TSV; writes the outputs below
include/gtasamf/mod/
├── game.h                         # NEW, generated
└── game_models.h                  # NEW, generated
sdk/rust/gtasamf/src/
├── game.rs                        # NEW, generated (consts, sets, name())
└── game_models.rs                 # NEW, generated
core/common/mods/
├── game_values.inc                # NEW, generated table
├── game_values.cpp/.h             # NEW: lookup over the table
└── host_api.cpp                   # + gtasamf_rt.game_value / game_entry / game_name
runtimes/lua/gtasamf_lua_game.c    # NEW: gtasamf.game (lazy table, list, name)
runtimes/js/gtasamf_js_game.c      # NEW: game in "gtasamf" (Proxy, list, name)
runtimes/{lua,js}/*.wasm           # rebuilt once (bytes + README hashes)
docs/api/game-values.md            # NEW, generated reference
docs/verification/game-values.md   # NEW: quickstart records
tests/host/
├── game_values_test.cpp           # NEW
├── data/enums/                    # NEW: small fixture dumps for the import's checks
└── mods/conformance-*/            # + game-value checks in all five languages
mods/achievements/src/main.js      # uses game values, drops its tables
```

External (separate PRs): `tools/export-enums.py` in gtasa-windows-matching,
gtasa-android-matching and gtasa-ps2-matching.

**Structure Decision**: follows 006's layout: the definition under `api/`, generator scripts under
`cmake/`, generated outputs committed next to their hand-written neighbours and guarded by the
drift test.

## Delivery order

1. The exporters in the three decomps (PRs there), and fixture dumps for gtasamf's tests.
2. The sets file, the import, the first TSV (G1, G2).
3. Generator outputs and the core table with its tests (G3).
4. The runtime imports and the Lua and JS bindings; runtimes rebuilt (G5).
5. Conformance checks in five languages (G4); Achievements (G6).
6. Version 1.1, reference, support matrix; retail and sa_modern runs (G7); sa_modern submodule bump.

## Complexity Tracking

None.
