# Implementation Plan: Data Files in Resource Packs

**Branch**: `009-data-files` | **Date**: 2026-12-30 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/009-data-files/spec.md`

## Summary

Packs, mods' `resources/` folders and modloader's mod folders carry the game's data files, in spec 008's priority
list and nothing else.

- **Served where they're opened**: every text data file the game reads goes through `CFileMgr::OpenFile`, so spec
  008's open-by-name redirect serves them too: the winning entry's file, or a merged file from a cache (research R1).
  No new hook on either build.
- **Merged as modloader merges**: one entry with a file replaces the game's; two or more merge three-way against the
  game's file by record (`.ide` by id, `handling.cfg` by vehicle, `carcols.dat` by car, `object.dat` by model),
  removing records a copy leaves out (R3). Results are cached, keyed on the inputs' hashes (R4).
- **`gta.dat` and loader lines**: `gta.dat` is override only; `IDE`/`IPL` loader lines produce a generated `gta.dat`,
  so the game loads every file in its own order (R5).
- **Binary IPLs** are served by spec 008's streaming override, by name, without live remap (R2).
- **The host** (sa_modern) can check each entry before use and ask where each data file in effect came from (R8,
  contracts/embed-data.md).

## Technical Context

**Language/Version**: C++20 in the core (`core/common/resources/`), as spec 008; the C ABI (`include/gtasamf/embed.h`)
in C.

**Primary Dependencies**: none new (the cache's content hash is a 64-bit FNV-1a: the embedded core has no SHA-256).

**Storage**: the priority list (`gtasamf/resourcepacks.ini`, spec 008); the merge cache in `gtasamf/cache/data/`
(R4).

**Testing**: host tests (doctest) for parsing and merging each kind against modloader's rules, the cache, the
generated `gta.dat`, the index's data keys and the host check; the embed harness for the new calls; retail and
sa_modern runs (quickstart.md).

**Target Platform**: retail PC 1.0 (x86, the ASI core) and sa_modern (Windows x64, Linux, macOS), as spec 008.

**Project Type**: a library (the core), embedded or injected.

**Performance Goals**: SC-004: with a warm cache, start at most 1 s slower; a cold build at most 5 s with 20 entries
carrying data files.

**Constraints**: retail uses only function-start hooks and named data (constitution VIII); data files apply at start
only (FR-010); the game's files are never written (FR-013).

**Scale/Scope**: a full map pack (the PS2 set: about 200 IDE and IPL files, 2 archives); 20 data mods.

## Constitution Check

| Principle | How |
|---|---|
| I. One API, every platform | No new mod-facing API; packs work the same on retail and sa_modern (FR-014). |
| II. Strict layering | The resource layer stays in `core/common/resources/`; the loader is untouched. |
| III. Platform isolation & capability | A data kind a build can't serve is reported unavailable (FR-014): `data` needs the loose kind's open point, `ipl` the archives' (R2). |
| IV. Hook safety & lifecycle | No new hooks: the existing `fopen`/`OpenFile` and CdStream hooks (R1, R2). |
| V. Public API stability | The embed interface grows at the end of `gtasamf_embed_resources` (`struct_size`) and by one call; a MINOR bump of the embed ABI, documented in `docs/embedding.md` (contracts/embed-data.md). The mods' host interface is unchanged. |
| VI. Verifiable on every target | Host tests per kind; retail and sa_modern runs recorded in `docs/verification/` (quickstart.md). |
| VII. WASM sandbox | Not touched. |
| VIII. Game-source changes as hooks | Retail: no new hook (R1). sa_modern: no new call point; `check_entry` is a table member (R10). |
| Code style (2.5.0) | New code follows docs/code-style.md; `tools/tidy.py` and `tools/format.py` pass. |

No violation; nothing for Complexity Tracking.

## Project Structure

### Documentation (this feature)

```text
specs/009-data-files/
├── plan.md              # this file
├── research.md          # R1-R10
├── data-model.md        # data kinds, records, merges, the cache, host verdicts
├── quickstart.md        # D1-D8 runs
├── contracts/
│   ├── data-files.md    # what a pack can carry, and how each kind is used
│   ├── embed-data.md    # check_entry, gtasamf_embed_data_source, gtasamf_embed_entries
│   └── log-format-delta.md
└── tasks.md             # /speckit-tasks
```

### Source Code (repository root)

```text
core/common/resources/
├── packs.cpp/.h               # data kinds classified (R1, R2, R7)
├── index.cpp/.h               # data keys in the snapshot
├── data_kinds.cpp/.h          # NEW: kind -> override or merge, and its record key (R3)
├── data_merge.cpp/.h          # NEW: the parsers and the three-way merge (R3)
├── data_cache.cpp/.h          # NEW: listings and cached files (R4)
├── gta_dat.cpp/.h             # NEW: the generated gta.dat (R5)
├── loose_files.cpp            # serves data files and merged files at the open redirect (R1)
├── streaming_overrides.cpp    # .ipl entries, no live remap (R2)
└── resources_session.cpp      # the host check (R8), merges at start, the new log lines
core/common/ui/ui_resource_packs.cpp   # data files per entry (FR-012)
include/gtasamf/embed.h                 # the table's new members and the new calls (contracts/embed-data.md)
loader/embed/ + core glue               # the new calls exported
tests/host/test_resources_data*.cpp     # NEW
tests/embed/harness.cpp                 # check_entry and the queries
docs/embedding.md, docs/verification/data-files.md
```

**Structure Decision**: the spec 008 resource layer, extended in place; four new units for data kinds, merging, the
cache and the generated `gta.dat`.

## Complexity Tracking

None.
