---
description: "Tasks: data files in resource packs (spec 009)"
---

# Tasks: Data Files in Resource Packs

**Input**: [spec.md](./spec.md), [plan.md](./plan.md), [research.md](./research.md), [data-model.md](./data-model.md),
[contracts/](./contracts/), [quickstart.md](./quickstart.md).

**Tests**: host tests are part of the project's gates (constitution VI; quickstart.md's host tests), so each story has
them, written before its code.

## Conventions used by every task

- **No new hooks.** Text data files are served at spec 008's open redirect (`loose_files.cpp`: retail's `fopen`
  before-hook, sa_modern's `gtasamf_embed_open_path`); binary IPLs at its streaming override (research R1, R2).
  Retail stays at function starts and named data (constitution VIII).
- **Platform-neutral** code in `core/common/resources/`: no OS or game headers; the game only through
  `resource_backend.h`; PC knowledge in `core/platform/windows/pc_resources.*`.
- **Everything by the priority list** (FR-005): one entry with a file replaces the game's whole; two or more merge
  three-way against the game's file (FR-003, research R3), as modloader's `GetMergedData` and `find_dominant_data`
  do: a changed record beats the game's; between differing changes the highest entry wins; a record the game has
  and any copy lacks is removed.
- **Data files apply at start only** (FR-010): no live remap for them or for binary IPLs.
- **Never write the game's files** (FR-013): merges and the generated `gta.dat` live in `gtasamf/cache/data/`.
- Log events exactly as [contracts/log-format-delta.md](./contracts/log-format-delta.md); the embed additions exactly
  as [contracts/embed-data.md](./contracts/embed-data.md); `embed.h` grows append-only (constitution V).
- Code style per `docs/code-style.md` (`CClass`, `eEnum`, `m_`/`p`, no new loose globals or free functions);
  `tools/format.py --check` and `tools/tidy.py -p build/host` pass.
- Commits as Almamu (`-c user.name=Almamu -c user.email=gtasa@alma.mu`) with the session trailer.

---

## Phase 1: Setup

- [X] T001 Add the new units to the core's sources and the host tests to their target: `core/common/resources/data_kinds.cpp`, `data_merge.cpp`, `data_cache.cpp`, `gta_dat.cpp` in `core/CMakeLists.txt`; `tests/host/test_resources_data.cpp`, `test_resources_data_merge.cpp` in `tests/host/CMakeLists.txt`
- [X] T002 [P] Add the data-file fixtures under `tests/host/data/datafiles/`: a trimmed game `handling.cfg`, `carcols.dat`, `object.dat`, a vehicle `.ide` and a map `.ide` (objs, tobj, txdp sections), a `gta.dat`, each with two edited copies (different records changed; the same record changed; a record left out; one malformed line). Write them by hand from the game's formats (no game data copied; constitution "Legal") (as built: the fixtures are strings in the test files, in the game's formats, rather than files under `tests/host/data/datafiles/`)

---

## Phase 2: Foundational

**Purpose**: data kinds in the index and the open redirect, which every story uses.

- [X] T003 Classify data files in `core/common/resources/packs.cpp`: `.ide .ipl .zon .dat .cfg` and `gta.dat`, `handling.cfg`, `carcols.dat`, `object.dat`, `timecyc.dat` as data kinds keyed `name|<file name>` lower case (data-model "Data file"); keep `main.scm`, `nodes*.dat`, `.rrr` and `cuts.img` reported as `data-file-not-supported` (log-format-delta)
- [X] T004 Create `CDataKinds` in `core/common/resources/data_kinds.h/.cpp`: kind from a file name → rule `merge` (`.ide`, `handling.cfg`, `carcols.dat`, `object.dat`) or `override` (the rest), and where `open` or `stream` (data-model "Data kind"); `.zon` marked never opened on San Andreas (research R7)
- [X] T005 Extend the index (`core/common/resources/index.h/.cpp`) with data keys: per key, the enabled entries that have it, highest first, and the state `none`, `single` or `merged` (data-model "Merge"); published in the same immutable snapshot (spec 008 research R7)
- [X] T006 Serve data files at the open redirect in `core/common/resources/loose_files.cpp`: for a read open whose file name is a data key, return the single entry's file, or the cached merge's path (US3) or generated `gta.dat` (US1), else pass through; `SetDir` prefixes and either separator accepted, case ignored (contracts/embed-data.md "Paths")
- [X] T007 [P] Host test in `tests/host/test_resources_data.cpp`: classification of every kind in T003-T004; a single entry's `handling.cfg` served whole at `DATA\HANDLING.CFG` and at `HANDLING.CFG` with `SetDir("DATA")`; no entry → pass through; the game's file never opened for writing

**Checkpoint**: one entry's data file replaces the game's, on the host.

---

## Phase 3: User Story 1 — A pack changes the game's data the game way (Priority: P1) 🎯 MVP

**Goal**: data files from packs, mods' `resources/` and modloader folders replace the game's, text and binary IPLs
included, with loader lines for new IDE/IPL files.

**Independent Test**: quickstart D1, D4, D5.

### Tests for User Story 1

- [X] T008 [P] [US1] Host test in `tests/host/test_resources_data.cpp`: the generated `gta.dat` (research R5): `IDE` loader lines inserted after the last `IDE` line, `IPL` lines after the last `IPL` line, lowest-priority entry first; based on the highest entry's `gta.dat` when one has it; served from the cache
- [X] T009 [P] [US1] Host test in `tests/host/test_resources_data.cpp`: a new `.ide` no gta.dat or loader line names → `DATA_NOT_LOADED`, not served; one named → served (FR-004); a `.zon` → `DATA_UNUSED`
- [X] T010 [P] [US1] Host test in `tests/host/test_resources_streaming.cpp`: an entry's `lan_stream0.ipl` replaces the archive entry of that name (fake streaming table); an index change while running leaves IPL slots unchanged (FR-010)

### Implementation for User Story 1

- [X] T011 [US1] Create `CGtaDat` in `core/common/resources/gta_dat.h/.cpp`: reads the `gta.dat` in effect and every enabled entry's `IDE <path>`/`IPL <path>` loader lines (`.txt` files, spec 008's reader extended with `IPL`), writes the generated file to the cache (T020 provides it; until then a temporary file in `gtasamf/cache/data/`), and records `ide_lines`/`ipl_lines` for `DATA_GTA_DAT`
- [X] T012 [US1] FR-004 in `core/common/resources/resources_session.cpp`: after the index, a new `.ide`/`.ipl` (no game file of its name under `game_dir`) not named by the generated or effective `gta.dat` is dropped from the index and logged `DATA_NOT_LOADED`
- [X] T013 [US1] Drop spec 008's `LoadObjectTypes` call for `IDE` lines: `CStreamingOverrides`/session code that calls the table's `load_ide` at `gtasamf_embed_cd_directories_begin`, and retail's call in `core/platform/windows/pc_resources.cpp`; the lines now come in through the generated `gta.dat`; `PACK_IDE` removed (log-format-delta)
- [X] T014 [US1] Binary IPLs in `core/common/resources/packs.cpp` and `streaming_overrides.cpp`: `.ipl` served by name as an archive entry; `Remap` skips IPL slots (FR-010); `PACKS kinds=` gains `ipl`; on sa_modern the kind is unavailable until `slot_for_name` answers `.ipl` names (research R2) (as built: no `slot_for_name` change is needed on either build, since an entry is matched by its name in the archive's directory; research R2)
- [X] T015 [US1] Log lines in `core/common/resources/resources_session.cpp`: `DATA_FILE` (`from=entry`), `DATA_GTA_DAT`, `DATA_NOT_LOADED`, `DATA_UNUSED`, and `PACK_SERVED kind=data` (log-format-delta)

**Checkpoint**: D1, D4, D5 pass on the host; one entry's data replaces the game's.

---

## Phase 4: User Story 3 — Two mods' data files combine (Priority: P2)

Ordered before US2 because the full-map case depends on the merge's removal rule.

**Goal**: modloader's three-way merge for `.ide`, `handling.cfg`, `carcols.dat`, `object.dat`, cached.

**Independent Test**: quickstart D2, D3.

### Tests for User Story 3

- [X] T016 [P] [US3] Host test in `tests/host/test_resources_data_merge.cpp`, per kind with T002's fixtures: one copy → its file whole; two copies with different records → both; the same record → the higher entry's and a conflict; a record a copy leaves out → removed and counted in `dropped`; a malformed line → skipped with entry and line number; whitespace-only differences → no change
- [X] T017 [P] [US3] Host test in `tests/host/test_resources_data_merge.cpp`: the cache (research R4): a second start with the same inputs is a hit (no rebuild); a changed input file, order, on/off or gtasamf version rebuilds it; a deleted cache is rebuilt; the output is byte-identical for the same inputs (FR-007)

### Implementation for User Story 3

- [X] T018 [US3] Create the parsers in `core/common/resources/data_merge.h/.cpp` (`CDataMerge`): records per kind with research R3's keys. `.ide`: `objs tobj hier anim weap cars peds` by id, `txdp` by dictionary name, `2dfx` by (id, position, type). `handling.cfg`: (line type: cars, `!`, `$`, `%`, `^`; identifier). `carcols.dat`: `col` by index, `car`/`car4` by model name. `object.dat`: by model name. Values compared as parsed (numbers by value, names case-insensitive); each record keeps its source line
- [X] T019 [US3] The three-way merge in `core/common/resources/data_merge.cpp`: modloader's dominance (a custom record beats the default; the less common value wins; between differing values the highest entry; a key the default has and any copy lacks is removed); output in the default's order, added records at their section's end in entry order lowest first (research R3)
- [X] T020 [US3] Create `CDataCache` in `core/common/resources/data_cache.h/.cpp`: `gtasamf/cache/data/<file name>` and its listing (inputs' path, size, modification time and a 64-bit FNV-1a content hash: the embedded core has no SHA-256; the order; gtasamf's version); write to a temporary file then rename; a mismatching or unreadable listing rebuilds (data-model "Cache listing") (as built: a 64-bit FNV-1a content hash, since the embedded core has no SHA-256)
- [X] T021 [US3] Build the merges at session start in `core/common/resources/resources_session.cpp`, before the game opens data files: per `merged` key, merge through the cache and point the index at the result; log `DATA_FILE from=merge cache=hit|built`, `DATA_CONFLICT` (at most 200 lines, then a count), `DATA_DROPPED`, `DATA_LINE`
- [X] T022 [US3] Make the generated `gta.dat` (T011) use `CDataCache` too

**Checkpoint**: D2, D3 pass on the host; merges match modloader's rules.

---

## Phase 5: User Story 2 — A player switches the whole map with one pack (Priority: P1)

**Goal**: a full-map pack works by the usual rules, with the host's check before use and the query after.

**Independent Test**: quickstart D6 (sa_modern), and on the host: a full-map fixture replaces every data file and
leaves no game record in its `.ide`s.

### Tests for User Story 2

- [X] T023 [P] [US2] Host test in `tests/host/test_resources_data.cpp`: a full-map fixture (its own `gta.dat`, two `.ide`s named like the game's with other ids, an `.ipl`): alone, every file is the pack's whole; merged with another entry's copy of one `.ide`, no game record survives that the map's copy lacks; a pack above it overrides one file by name
- [X] T024 [P] [US2] Embed harness cases in `tests/embed/harness.cpp`: `check_entry` refusing an entry → none of its assets or data files served, `PACK_REFUSED` with the reason, the entry still enabled in `resourcepacks.ini`; a reason longer than 256 bytes cut at a UTF-8 boundary; `gtasamf_embed_entries` and `gtasamf_embed_data_source` answers for the game's file, one entry's and a merge's, by file name and by `DATA\\GTA.DAT`; both answer 0 and -1 before start

### Implementation for User Story 2

- [X] T025 [US2] Append to `gtasamf_embed_resources` in `include/gtasamf/embed.h`: `check_entry(folder, files, count, reason, cap)`, and declare `gtasamf_embed_entry`, `gtasamf_embed_entries`, `gtasamf_embed_data_source`, exactly as contracts/embed-data.md (since 0.6); export them from the embed glue (`loader/embed/`, the core's embed entry points); bump the core version to 0.6.0 (as built: the CMake version stays 0.3.0, as it did for the 0.4 and 0.5 additions; the cache is keyed on version and git revision)
- [X] T026 [US2] The host check in `core/common/resources/resources_session.cpp`: once per enabled entry at session start, before the index, through the backend (`resource_backend.h` gains an optional `CheckEntry`; `embed_resource_backend.cpp` calls the table's member when its `struct_size` has it); a refused entry is left out of the index that start (FR-008); `cap` = 256, the reason cut at a UTF-8 character boundary
- [X] T027 [US2] The queries in `core/common/resources/resources_session.cpp` and `embed_resource_backend.cpp`: entries in use (id, folder, `pack.ini` name and version), and a data file's source (`game`, one entry, or a merge with its entries highest first) from the start's snapshot; a path's file name looked up case-insensitively (contracts/embed-data.md)
- [X] T028 [US2] The window in `core/common/ui/ui_resource_packs.cpp`: a refused entry shows the host's reason for the session; entries' data files listed with used / merged / overridden by an entry above, and a copy that drops records with its count (FR-012)
- [X] T029 [US2] `docs/embedding.md`: a "Since 0.6" section (the table's `check_entry`, the two calls, paths as the game writes them, `load_ide` no longer called)

**Checkpoint**: D6's host side passes; sa_modern can implement its side.

---

## Phase 6: User Story 4 — A modloader data mod works as it is (Priority: P3)

**Goal**: modloader folders' and mods' `resources/` data files served by the same rules.

**Independent Test**: quickstart D7.

- [X] T030 [P] [US4] Host test in `tests/host/test_resources_session.cpp`: a modloader folder with `handling.cfg`, `carcols.dat` and a `.ide` → served (alone) and merged (with a pack's copies) at its place in the list; its data files no longer in `not_served`; a mod's `resources/` data used only while the mod is on
- [X] T031 [US4] In `core/common/resources/packs.cpp`, count modloader entries' data files as served (spec 008 FR-016 counted them in `not_served`), keeping scripts, plugins and readmes counted

---

## Phase 7: Retail, sa_modern and verification

- [ ] T032 Retail: build with MSVC x86 on the Windows laptop (`C:\gtasa-test\`, a folder of this session's own) and run quickstart D1-D5 and D7 on retail PC 1.0, recording results in `docs/verification/data-files.md`. For SC-002's modloader comparison, run modloader once on a copy of the game with T002-like inputs, and save its merged outputs as host-test reference files in `tests/host/data/datafiles/modloader/`. That modloader download needs the user's OK
- [X] T033 Tell the sa_modern session there's a gtasamf version to bump to: commit, 0.6, contracts/embed-data.md. Its side is `slot_for_name` for `.ipl`, `check_entry`, save translation on `gtasamf_embed_data_source`, and the PS2 pack folder. Then run D6 with it and record the result in `docs/verification/data-files.md` (as built: D6 run by sa_modern 2026-12-31, docs/verification/data-files.md; it found the added-IPL bug, fixed in #24)
- [ ] T034 D8 (start time, SC-004): hold until the user says the measuring machine is free

---

## Phase 8: Polish & Cross-Cutting

- [X] T035 [P] Update `specs/008-resource-packs/contracts/pack-format.md` (data files now served: link to this spec's data-files.md) and `docs/support-matrix.md` (the data and ipl kinds per build)
- [X] T036 [P] `tools/format.py --check`, `tools/tidy.py -p build/host`, `ctest --preset host`, `ctest --preset embed-linux-x86_64`, and the laptop's MSVC build and tests pass
- [X] T037 Mark the spec's tasks done here and open the pull request (refs #14, Almamu/sa_modern#5949) (as built: #22)

---

## Dependencies & Execution Order

- Phase 1 → Phase 2 → US1 (Phase 3) → US3 (Phase 4) → US2 (Phase 5); US4 (Phase 6) after Phase 4. Phase 7 after the
  stories it runs; Phase 8 last.
- US2 needs US3's merge (its full-map `.ide` case is the removal rule) and US1's generated `gta.dat`.
- Within a phase: tests first, then implementation in task order; `[P]` tasks touch different files.

### Parallel opportunities

- T002 with T001; T007 with T006's work in progress (a different file).
- T008, T009, T010 together; T016, T017 together; T023, T024 together.
- T035 with T036.

## Parallel Example: Phase 4

```text
T016 test_resources_data_merge.cpp (merge per kind)  ||  T017 test_resources_data_merge.cpp (cache) - same file: one after the other
T018 data_merge.cpp  ->  T019 data_merge.cpp  ->  T021 resources_session.cpp
T020 data_cache.cpp (independent of T018-T019)
```

## Implementation Strategy

1. **MVP (US1)**: Phases 1-3. One entry's data files replace the game's, loader lines work, binary IPLs are
   served. That alone covers single data mods and the PS2 pack's files, except the removal rule a merge needs.
2. **US3**: the merge and its cache; two data mods together.
3. **US2**: the host check and queries; sa_modern can then build its side (T033).
4. **US4**: modloader's data mods.
5. Retail and sa_modern runs, then the pull request.
