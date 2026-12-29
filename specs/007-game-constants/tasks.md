---

description: "Task list for 007: the game's constants and enums for every mod language"
---

# Tasks: The Game's Constants and Enums for Every Mod Language

**Input**: Design documents from `/specs/007-game-constants/`

**Prerequisites**: plan.md, spec.md, research.md (R1–R9), data-model.md, contracts/, quickstart.md

**Tests**: required by the constitution (Principle VI: host tests, conformance reference mods in
every language, verification records). Test tasks come before the code they test.

**Organization**: by user story (spec.md): US1 values by name in every language (P1), US2 model IDs
paid for only when used (P2), US3 listing and naming (P3), US4 regeneration from the decomps (P3).

## Conventions used by every task

- **Spelling** (research R6, data-model.md "Entry"): a value is `<set>.<entry>`. A set name is
  lower case with `_`, plural for kinds of things, never `list`, `name` or `sets`. An entry is the
  game's name lower-cased without its source's `strip` prefix, `[a-z_][a-z0-9_]*`, unique in its
  set, `_` before a leading digit (`_711_c`), `_` after a reserved word of C, C++, Rust, Lua or
  JavaScript (`default_`). The spelling is stored in `api/game-values.tsv`, never recomputed by the
  generator.
- **Paths per language** exactly as [contracts/bindings.md](./contracts/bindings.md):
  `gtasamf::game::<set>::<entry>` (C++, Rust), `GTASAMF_GAME_<SET>_<ENTRY>` (C),
  `gtasamf.game.<set>.<entry>` (Lua, JavaScript); listing in `gtasamf::game::sets::<set>` /
  `game.list("<set>")`, naming with `game::name(set, value)` / `game.name("<set>", value)`.
- **Generated files** (`api/game-values.tsv`, `include/gtasamf/mod/game.h`, `game_models.h`,
  `sdk/rust/gtasamf/src/game.rs`, `game_models.rs`, `core/common/mods/game_values.inc`,
  `docs/api/game-values.md`) are never edited by hand: change `api/game-values.sets` or the dumps
  and re-run the import, then the generator.
- **A value is exported only if PC and Android agree** (R2); PS2 is compared and reported only.
- **No decompiled source in the repository**: names, integer values, gtasamf's own one-line
  descriptions (constitution, Legal).
- **The `gtasamf_rt` imports** check every pointer and length against the mod's memory before
  anything else, as 006's `file_read` does (constitution VII).
- Commits as Almamu (`-c user.name=Almamu -c user.email=gtasa@alma.mu`), with the session trailer.

---

## Phase 1: Setup (the decompilations' exports)

**Purpose**: the facts, exported by the projects that own them (research R3,
[contracts/enum-dump-format.md](./contracts/enum-dump-format.md)).

- [X] T001 [P] In `../gtasa-windows-matching`, on a branch, add `tools/export-enums.py` writing the
  dump format of contracts/enum-dump-format.md from `src/`: every enum (named, `@<first>` for
  anonymous, `Class::eName` for class-scoped) and every integer `#define`, values resolved (implicit
  increments and expressions), `invented` where the line or block carries `// real name unknown`,
  header line `# enums gtasa-windows-matching, pc-1.0, revision <git rev-parse HEAD>[-dirty]`.
  Include `src/Game/Core/ModelIds.h`'s `eModelId`. Document it next to `export-symbols.py`; open
  the PR there (with the user's OK to push to that repo).
- [X] T002 [P] In `../gtasa-android-matching`, add `tools/export-enums.py` reading the DWARF with
  `tools/dwarf2h.py`'s reader (original names and values), plus `src/Code/Core/ModelIds.h`'s
  `#define MODEL_…` lines as `#MODEL_…` entries; header `# enums gtasa-android-matching,
  android-2.10, revision …`. Every name `original` except `#define`s the sources mark invented.
  Open the PR there.
- [X] T003 [P] In `../gtasa-ps2-matching`, add `tools/export-enums.py` (as T001, from its `src/`;
  `invented` from its "name invented" marker); header `# enums gtasa-ps2-matching, ps2, revision …`.
  Open the PR there.
- [X] T004 Run the three exporters at their PR heads into the scratchpad, and spot-check against
  research R1: `eWeaponType` 59 entries 0–58 on all three; `eCheat` differs on Android; the HUD
  colours shift on Android; `eRadioStations` `RS_OFF`/`RS_MP3` swapped on PS2; 14,832 models on PC
  and Android. Record the three revisions for T007.
  - *Done:* PRs gtasa-windows-matching#49, gtasa-android-matching#2918, gtasa-ps2-matching#1604. Android reads
    `build/split/libGTASA.so` (`make split` + `sh build/split/link.sh`, no game files). As research R1 found: `CCheat::eCheat`
    differs on Android, the HUD colours shift, PS2 swaps `RS_OFF`/`RS_MP3`; 14,832 models on both. Six defines PC names
    are missing on Android (`NUM_GANGS`, `MAX_INT_STATS`, `NUM_VEHICLE_UPGRADES`, three vehicle-colour limits): filed as
    gtasa-android-matching#2917, left out until it's fixed there (the user's call: a gap in one tree is that tree's bug).

---

## Phase 2: Foundational (the definition, the import, the core table)

**Purpose**: the committed definition every story reads. Blocks all stories.

- [X] T005 Write small fixture dumps in `tests/host/data/enums/` (`pc.enums`, `android.enums`,
  `ps2.enums`, a few hundred lines from T004's real dumps plus synthetic cases): an anonymous enum,
  a `#define` group, an alias, a value Android changes, an entry PS2 changes, a model starting with
  a digit, an entry that lower-cases to `default`, a set whose entries lack the prefix, and a
  matching `tests/host/data/enums/fixture.sets`.
- [X] T006 Write `cmake/ImportGameValues.cmake` per contracts/game-values-definition.md "The
  import": parse the sets file (`set`, `from … strip`, `rename`, `keep`) and the dumps with
  `file(STRINGS)` (linear, R4); match sources; keep an entry only if PC and Android give the same
  name and value (R2), else put it in the report; compare PS2 and report; spell entries (strip,
  lower-case, `_` before a leading digit, `_` after a word in the reserved list of C, C++, Rust,
  Lua and JavaScript kept at the top of the script); mark aliases, invented names and `since`
  (`-DVERSION`); fail, writing nothing, on: a source missing from PC or Android, a duplicate
  spelling in a set or a duplicate `GTASAMF_GAME_<SET>_<ENTRY>`, a set named `list`, `name` or
  `sets`, a released entry (in the committed TSV) gone or changed without `keep`/`rename`. Merge
  `api/game-values.overrides` if it exists. Print the report.
- [X] T007 Write `api/game-values.sets` with every set of research R1's table (names exactly as
  there, `models` marked `own-module`), each source with its `strip` prefix and a one-line
  description in gtasamf's words. Run T006 with T004's real dumps and `-DVERSION=1.1`; commit
  `api/game-values.tsv`. The report must list `eCheat` and the HUD colours as left out and PS2's
  radio-station difference (quickstart G1).
- [X] T008 [P] Write `tests/host/test_game_values_import.cmake` (a CTest, `game_values_import`)
  running T006 on the fixtures: the expected TSV (checked in as
  `tests/host/data/enums/expected.tsv`), the spellings `_711_c` and `default_`, the Android-changed
  value left out, and each failure case of T006 failing with the offending name in its output.
  Register it in `tests/host/CMakeLists.txt`.
- [X] T009 Bump `api/host-interface.json` to version 1.1, and add the three `gtasamf_rt` imports
  (`game_value`, `game_entry`, `game_name`, signatures exactly as contracts/bindings.md) to the
  definition's documented runtime-only imports.
- [X] T010 Extend `cmake/GenerateHostInterface.cmake` to read `api/game-values.tsv` with
  `file(STRINGS)` and write `core/common/mods/game_values.inc`: every entry as `{set, entry,
  value, flags}` sorted by set then entry for binary search, and per set its entries in game order
  (index ranges into one array). Extend `host_interface_drift` (`cmake/CheckHostInterfaceDrift.cmake`)
  to cover every new output of this and later generator tasks.
- [X] T011 Write `tests/host/test_game_values.cpp` (core lookup, against the fixture-generated
  table and the real one): name to value, unknown set and unknown entry, listing in order with the
  right count, value to the first non-alias name, an unknown value. Then write
  `core/common/mods/game_values.h/.cpp` (`find_value(set, entry)`, `entry_at(set, index)`,
  `name_of(set, value)`, no allocation) over `game_values.inc` until it passes.

**Checkpoint**: the definition is committed, the import is tested, and the core can answer any
lookup.

---

## Phase 3: User Story 1 - Values by name in every language (Priority: P1) 🎯 MVP

**Goal**: C, C++, Rust, Lua and JavaScript mods read any game value as `<set>.<entry>`, the same
number in every language.

**Independent Test**: quickstart G3 and G4's value checks: the drift test passes, and every
conformance mod checks one sample entry per set and a missing name, `fail=0`.

### Tests for User Story 1

- [X] T012 [P] [US1] Add game-value checks to the C and C++ conformance mods
  (`mods/conformance-c/conformance_checks.h`, `main.c`; `mods/conformance-cpp/`): one sample entry
  per set by its C macro and (C++) its namespace path, including `game::stats::respect_total`,
  `game::ped_types::gang2` and a reserved-word entry, against expected numbers taken from
  `api/game-values.tsv`.
  - *Done:* a dozen sets' samples checked against known values (weapons, ped types, stats, radar sprites, vehicles,
    weather, pickups, animations, handling, surfaces, car frames, crimes) plus the spellings; every entry of every set is
    covered by the core test instead (T011: each found by its own name), not by one sample per set.
- [X] T013 [P] [US1] Same checks in `mods/conformance-rust/src/lib.rs` through
  `gtasamf::game::<set>::<entry>`.
- [X] T014 [P] [US1] Same checks in `mods/conformance-lua/src/lib/checks.lua` and
  `mods/conformance-js/src/lib/checks.js` through `gtasamf.game`, plus: a missing entry is `nil` /
  `undefined`, an unknown set is `nil` / `undefined`, a second read of an entry makes no host call
  (count `gtasamf_rt.game_value` calls through the test harness's import counter).
  - *Done:* caching is checked from inside the script (Lua `rawget` after a read, JS `Object.keys` of a set: only what
    was read is kept), not with an import counter. JS also checks the objects are read-only. Scripts don't list all
    14,832 models in `on_loaded` (the event's instruction limit); they name one, and C and Rust count the set.
- [X] T015 [P] [US1] Add to `tests/host/test_mods_hostapi.cpp`: the three `gtasamf_rt` imports
  reject a bad pointer or length with a fault attributed to the mod; a compiled mod that imports
  them is rejected at load, as for `file_read`; `game_value` with an empty name reports whether the
  set exists.
  - *Done in part:* the rejection (`fault-rt-import`, a C mod importing `gtasamf_rt.game_value`). A bad pointer can
    only come from a runtime module, which is gtasamf's own; the imports check every pointer with 006's `mem()`, as
    `file_read` does, and that path isn't reachable from a test mod. The empty-name answer is used by both bindings
    (unknown sets are nil / undefined in the conformance checks).

### Implementation for User Story 1

- [X] T016 [US1] Generate `include/gtasamf/mod/game.h` from the TSV (every set but `own-module`
  ones): for C, `#define GTASAMF_GAME_<SET>_<ENTRY> (<value>)`; under `#ifdef __cplusplus`,
  `namespace gtasamf::game::<set> { inline constexpr std::int32_t <entry> = <value>; }`; a comment
  per entry with the game's name and `invented`/`deprecated` flags. C89-compatible outside the C++
  block.
- [X] T017 [P] [US1] Generate `sdk/rust/gtasamf/src/game.rs` (`#![allow(non_upper_case_globals)]`,
  `pub mod <set> { pub const <entry>: i32 = <value>; }`, doc comments with the game's name) and
  wire `pub mod game;` into the generated `lib.rs`.
- [X] T018 [US1] Implement `gtasamf_rt.game_value` in `core/common/mods/host_api.cpp` over T011's
  lookup (check pointers and lengths first; `OK` or `E_NOT_FOUND`; empty name = set exists), and
  register it for runtime modules only.
- [X] T019 [P] [US1] Write `runtimes/lua/gtasamf_lua_game.c`: `gtasamf.game` as a table with an
  `__index` that, for a set the core knows, creates and caches a set table whose `__index` calls
  `game_value` and caches the answer (`nil` for a missing entry, not cached); `nil` for an unknown
  set. Hook it into `luaopen_gtasamf` (`runtimes/lua/gtasamf_lua_main.c` or the generated module's
  registration).
- [X] T020 [P] [US1] Write `runtimes/js/gtasamf_js_game.c`: export `game` from module `"gtasamf"`,
  a `Proxy` whose `get` makes and caches a per-set `Proxy` (or `undefined` for an unknown set) whose
  `get` calls `game_value` and caches the result (`undefined` for a missing entry).
- [X] T021 [US1] Rebuild `runtimes/lua/lua.wasm` and `runtimes/js/javascript.wasm` with the pinned
  toolchain (`runtimes/README.md`; `GTASAMF_WASM_OPT` by full path, binaryen off PATH), update the
  hashes in `runtimes/README.md`, keep both files mode 644.
- [X] T022 [US1] Rebuild the test mods into `tests/host/mods/` (`tests/host/mods/README.md`'s
  commands) and update `tests/host/mods/SHA256SUMS`; run `ctest --preset host` until the
  conformance mods are `fail=0` in all five languages and T015 passes.
  - *Done:* built with the pinned nixpkgs' unwrapped clang 21.1.8, lld and rustc 1.99 (it ships
    `wasm32-unknown-unknown`); every conformance mod `fail=0` (C 152, C++ 165, Rust 129, Lua 153, JS 139 passes).
    The core's offered version came from a hard-coded `{1, 0}` in `mod_manager.cpp`; it's the generated table's now.
- [X] T023 [US1] Port `mods/achievements/src/main.js` to `game.stats.<entry>` for every stat in its
  `STAT` table and gtasamf's `GANG_GROVE` for its own `GANG_GROVE`; delete both tables (its
  `GLOBAL` table stays: mission-script globals are out of scope). Rebuild it into
  `tests/host/mods/achievements/`; `test_mods_ports.cpp` passes (FR-013, quickstart G6).

**Checkpoint**: US1 works on the host in every language; the MVP.

---

## Phase 4: User Story 2 - Model IDs, paid for only when used (Priority: P2)

**Goal**: `models.<entry>` in every language; compiled mods include models only on purpose; a
script mod's memory grows only with the names it reads.

**Independent Test**: quickstart G5 and G4's model checks.

### Tests for User Story 2

- [X] T024 [P] [US2] Add to the five conformance mods (T012–T014's files): `models.infernus` = 411,
  `models._711_c` and `models._8road2` with their values from the TSV; C and C++ through
  `game_models.h` only.
- [X] T025 [P] [US2] Add `tests/host/test_game_values_memory.cpp`: load a Lua and a JavaScript test
  mod that read no game value, record each instance's linear-memory size after `on_loaded`; then
  the same mods reading one model ID; the difference must be under 4 KB (SC-003). Add the two pairs
  of test mods under `mods/test-game-values/` and their builds under `tests/host/mods/`.

### Implementation for User Story 2

- [X] T026 [US2] Generate `include/gtasamf/mod/game_models.h` (C macros and
  `gtasamf::game::models`, as T016) and `sdk/rust/gtasamf/src/game_models.rs` (`pub mod models`,
  re-exported as `gtasamf::game::models`) for every `own-module` set; keep them out of `game.h` and
  `game.rs`.
- [X] T027 [US2] Rebuild the test mods (as T022) and run `ctest --preset host`: T024 and T025 pass.
  Check with `wasm-objdump -x` that a C mod using `GTASAMF_GAME_MODELS_INFERNUS` carries no model
  name strings (FR-007), and record the sizes in `docs/verification/game-values.md`.

**Checkpoint**: US1 and US2 work independently.

---

## Phase 5: User Story 3 - Listing a set and naming a value (Priority: P3)

**Goal**: every language lists a set's entries in game order and names a value.

**Independent Test**: quickstart G4's listing and naming checks.

### Tests for User Story 3

- [X] T028 [P] [US3] Add to the five conformance mods: `weapon_types` lists 59 entries, first
  `unarmed`, last as in the TSV; `name(weapon_types, 30)` is `"ak47"`; an alias's value names the
  first entry; an unknown value gives no name; `list("no_such_set")` gives nil / undefined (scripts).
- [X] T029 [P] [US3] Add to `tests/host/test_mods_hostapi.cpp`: `game_entry` past the end and
  `game_name` for an unknown value return `E_NOT_FOUND`; a name buffer too small reports the needed
  length and writes nothing beyond `cap`.
  - *Done in part:* past-the-end listing and unknown values are checked through the scripts (`list` stops, `name` is
    nil / undefined). The small-buffer case is only reachable from a runtime module (the bindings pass 128 bytes, longer
    than any entry); the import writes at most `cap` bytes and reports the full length.

### Implementation for User Story 3

- [X] T030 [US3] Generate the listing arrays and helpers: in `game.h`/`game_models.h`,
  `static const gtasamf_game_entry gtasamf_game_set_<set>[]`, `GTASAMF_GAME_SET_<SET>_COUNT`,
  `static inline gtasamf_game_name(set, count, value)`, and `gtasamf::game::sets::<set>` plus
  `gtasamf::game::name(set, value)` for C++; in `game.rs`/`game_models.rs`,
  `gtasamf::game::sets::<set>: &[(&str, i32)]` and `gtasamf::game::name`.
- [X] T031 [US3] Implement `gtasamf_rt.game_entry` and `gtasamf_rt.game_name` in
  `core/common/mods/host_api.cpp` (checks first, as T018).
- [X] T032 [P] [US3] Add `game.list(set)` (an array of `{name, value}` in order, or nil) and
  `game.name(set, value)` to `runtimes/lua/gtasamf_lua_game.c`.
- [X] T033 [P] [US3] Add `game.list(set)` and `game.name(set, value)` to
  `runtimes/js/gtasamf_js_game.c`.
- [X] T034 [US3] Rebuild the runtimes (as T021) and the test mods (as T022); `ctest --preset host`
  passes with T028 and T029.

**Checkpoint**: US1–US3 work independently.

---

## Phase 6: User Story 4 - Regeneration from the decompilations (Priority: P3)

**Goal**: a maintainer regenerates from newer decomp revisions in one reviewable change, and the
import protects released names.

**Independent Test**: quickstart G1 and G2.

- [X] T035 [US4] Run quickstart G1 with the real dumps at the revisions the TSV records: the TSV is
  unchanged. Record it in `docs/verification/game-values.md` with the report (left out, PS2
  differences) and the time the import takes (SC-004: under a minute).
- [X] T036 [US4] Run quickstart G2 on scratch copies of the PC dump (delete `WEAPONTYPE_AK47`,
  change `PEDTYPE_GANG2`): the import fails naming both and writes nothing. Then add `keep ak47 :
  <reason>` to a scratch sets file and confirm the entry stays, and a renamed entry is kept as
  `deprecated=<new>`. Record it.
- [X] T037 [US4] Document the maintainer's procedure in `api/README.md` (or the existing API doc):
  run the three exporters, the import with `-DVERSION`, read the report, regenerate, commit the TSV
  and the outputs together; when to use `keep`, `rename` and `game-values.overrides`.
  - *Done:* `api/README.md`.

**Checkpoint**: all four stories done.

---

## Phase 7: Polish & Cross-Cutting Concerns

- [X] T038 [P] Generate `docs/api/game-values.md` from the TSV: every set (name, description,
  sources and revisions) and entry (gtasamf's spelling, the game's name, value, since, flags), the
  spelling rules of R6, and the note that 006's `GANG_*` are gtasamf's own numbering; link it from
  `docs/api/host-interface-v1.md`'s generator output and the README.
- [X] T039 [P] Update `docs/support-matrix.md`: game values available on every build (no game
  access), host interface 1.1.
- [X] T040 Run every preset's build and tests (`host`, `embed-linux-x86_64`, `embed-windows-x86`,
  `pc-release`, the runtimes job's rebuild) and push; CI green on the PR.
  - *Done:* `host` and `embed-linux-x86_64` here, MSVC x86 on the laptop; PR #16's CI green on every job.
- [ ] T041 Quickstart G7: run the conformance mods on retail PC (laptop, `C:\gtasa-test\sym3-game`)
  and on sa_modern Linux x86-64 and Windows x64 with this branch's core: `fail=0` on each. Record
  in `docs/verification/game-values.md`.
  - *Partly done:* sa_modern Linux x86-64, every conformance mod `fail=0` in game. Retail waits for the laptop
    (another session's game was running on it); sa_modern Windows x64 not run (006's Windows game copies were
    cleaned up). Retail and Windows deferred by the user (2026-12-29: "we'll test windows later on");
    merged without them.
- [X] T042 Quickstart G6 in game: Achievements on sa_modern Linux (006's M2 run): ACH06 still
  unlocks. Record it.
- [ ] T043 Open the gtasamf PR (body ending with the Claude Code line and the session URL); after it
  merges, open the sa_modern submodule bump PR (journal entry, "No visible change:" line).

---

## Dependencies & Execution Order

- **Phase 1** (T001–T003 in parallel, separate repos) → T004.
- **Phase 2** depends on T004: T005 → T006 → T007; T008 after T006; T009 independent; T010 after
  T007; T011 after T010. Blocks every story.
- **US1** (Phase 3) after Phase 2. **US2** needs US1's generator and runtime work (T016–T021).
  **US3** needs US1's runtime files (T019, T020) and T016/T017. **US4** needs only Phase 2.
- **Polish** after the stories it documents; T043 last.

### Parallel opportunities

- T001, T002, T003 (three repos).
- T008 with T009; T012, T013, T014, T015 (different mods and files).
- T017 with T016; T019 with T020; T024 with T025; T028 with T029; T032 with T033; T038 with T039.
- US4 (T035–T037) can run alongside US1–US3 once Phase 2 is done.

## Parallel Example: User Story 1

```text
T012 C/C++ conformance checks   | T013 Rust checks | T014 Lua/JS checks | T015 import tests
then T016 game.h  ∥  T017 game.rs ; T018 game_value ; T019 Lua ∥ T020 JS ; T021 ; T022 ; T023
```

## Implementation Strategy

1. **MVP**: Phases 1–3. Every language reads every non-model set by name; Achievements uses it.
   Stop and validate (G3, G4 values, G6 on the host).
2. Add US2 (models), then US3 (listing, naming); each rebuilds the runtimes and the test mods once.
3. US4's records and procedure whenever Phase 2 is done.
4. Polish: reference, matrix, in-game runs, PRs.
