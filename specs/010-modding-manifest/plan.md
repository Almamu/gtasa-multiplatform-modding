# Implementation Plan: The SDK Game Manifest (gta_sa.modding.txt)

**Branch**: `010-modding-manifest` | **Date**: 2027-01-03 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/010-modding-manifest/spec.md`

## Summary

The core learns to read the SDK v1 game manifest (`gta_sa.modding.txt`) that the game builds'
pipelines now export, and prefers it over the legacy symbols file (spec 003), which stays as the
fallback under a soft-fallback rule: the manifest is used only when it loads cleanly; otherwise
the legacy file is tried; when neither loads, the log tells the story of the preferred file that
exists.

- **A second parser, same shape as 003's**: `core/common/modding_file.{h,cpp}`, a pure parser
  (bytes in, parsed manifest or the first error with its line number out; no OS access, no
  exceptions for bad input), reading `[manifest]`, `[abi]` and `[symbols]` per
  [contracts/modding-file-format.md](./contracts/modding-file-format.md) and skipping every other
  section without validation.
- **One table, two sources**: `CSymbolTable` gains a `Build` overload for a parsed manifest. The
  identity check is the same (`build_id` vs the exe's SHA-256); addresses are RVAs adjusted per
  the manifest spec (`relocatable` → actual base + RVA, else `image_base` + RVA); names and
  optional `key`s index addresses exactly as the legacy file's do, so `GTASAMF_SYMBOL` lookups and
  every consumer of the table are unchanged.
- **The choice is platform-neutral and testable**: the soft-fallback decision (which of the two
  load results is used and reported) is a pure function in `core/common/`, so the host tests cover
  every combination without Windows; the Windows backend only finds the two paths, loads each and
  calls it.
- **The log line keeps 003's shape**: `path=` names the file the result came from; for a manifest
  load `build=` carries `<generator> <target_triple>` and `revision=` the `source_revision`
  ([contracts/log-format-delta.md](./contracts/log-format-delta.md)).

## Technical Context

**Language/Version**: C++20 in the core (`core/common/`), as spec 003; the Windows backend in
`core/platform/windows/`.

**Primary Dependencies**: none new. The parser mirrors `core/common/symbols_file.cpp`'s
techniques; the SHA-256 compare reuses `common/sha256.h`.

**Storage**: none new. Both files live next to the running exe, found by the Windows backend as
003's does.

**Testing**: host tests (doctest) for the manifest parser against a sample of the decomp's real
output (FR-014), for the table's manifest build (mismatch, RVA adjustment, out-of-image, keys,
ambiguity), and for the fallback decision in every combination; the PC test
(`tests/pc/symbols_win32_test.cpp`) gains a manifest case in a real process (Windows only).

**Target Platform**: retail PC 1.0 (x86, the ASI core) only — the only backend with a symbols
step. The host tests build and run on every development host.

**Project Type**: a library (the core), embedded or injected.

**Performance Goals**: SC-003: manifest loading ≤ 100 ms on the verification machine (the
reference manifest is 3.3 MiB, 35,904 symbols, within the 16 MiB limit).

**Constraints**: retail uses only function-start hooks and named data (constitution VIII) — this
feature adds no hooks; no game memory writes (003 FR-011, `cmake/CheckNoGameWrites.cmake` keeps
passing); the loader, the loader↔core ABI, the embed ABI and the host interface don't change
(SC-005); `core/common/` includes no OS headers and builds for the host.

**Scale/Scope**: one exact executable's manifest (35,904 symbols in the reference export); the
legacy file remains supported unchanged.

## Constitution Check

| Principle | How |
|---|---|
| I. One API, every platform | No new mod-facing API; the manifest is another source for the same table every platform's core shares. |
| II. Strict layering | The parser and the choice live in `core/common/`; the loader is untouched; nothing crosses the loader↔core boundary. |
| III. Platform isolation & capability | The manifest's provenance (`generator`, `target_triple`, `source_revision`) is logged as the file states it (FR-003); a symbol missing from a build's manifest is reported unavailable through the existing lookup statuses, never guessed (FR-010). |
| IV. Hook safety & lifecycle | No new hooks; loading stays read-only (FR-010, 003 FR-011). |
| V. Public API stability | The `SYMBOLS` log event keeps its shape; only the per-source field mapping is documented (contracts/log-format-delta.md). No ABI change (SC-005). |
| VI. Verifiable on every target | Host tests for the parser, table and fallback (FR-014); the PC verification procedure gains manifest steps (FR-015), recorded in `docs/verification/pc-symbols.md`. |
| VII. WASM sandbox | Not touched. |
| VIII. Game-source changes as hooks | Not touched: no game-source change, no new hook. |

## Complexity Tracking

| Violation | Why needed | Simpler alternative rejected |
|---|---|---|
| A second file parser alongside 003's | The two formats share no grammar (INI sections and quoted records vs `address name` lines); one parser for both would be a conditional mess and would risk the legacy path 003 verified. | Extending `symbols_file.cpp` with format detection: rejected — the formats are unrelated and the legacy parser's strictness is a verified asset. |
| A pure fallback-decision function in `core/common/` | The choice has 4×4 outcome combinations that must be host-tested (FR-014); burying it in the Windows backend would leave them untested on the host. | Deciding inline in `symbols_win32.cpp`: rejected — untestable without Windows. |

## Project Structure

**New files**:

- `core/common/modding_file.h`, `core/common/modding_file.cpp` — the manifest parser.
- `core/common/symbols_sources.h` (header-only) — the soft-fallback decision over two
  `CSymbolsLoad` results.
- `tests/host/test_modding_file.cpp` — parser tests.
- `tests/host/data/symbols/gta_sa.sample.modding.txt` + its README — the real-output sample
  (names and addresses only, 003 FR-015's policy).

**Changed files**:

- `core/common/symbol_table.{h,cpp}` — `Build` overload for a parsed manifest; `BuildLine()` /
  `Revision()` carry the manifest's identity for the log.
- `core/platform/windows/symbols_win32.{h,cpp}` — both paths, both loads, the decision call.
- `core/CMakeLists.txt`, `tests/host/CMakeLists.txt`, `tests/pc/symbols_win32_test.cpp`,
  `CMakeLists.txt` (version bump 0.7.3 → 0.7.4, PATCH — the maintainer's rule is patch-only
  versioning).
- Documents: this spec's tasks, `docs/support-matrix.md`, `docs/modding/getting-started.md`,
  `docs/verification/pc-symbols.md`, and pointers from 003's contracts to 010's.

## Design Decisions (from the spec's clarifications)

1. **Soft fallback** (FR-005): manifest first; on any failure, the legacy file; when neither
   loads, report the manifest's failure if the manifest file exists, else the legacy's; with
   neither present, report missing with the manifest's path.
2. **Symbols only** (FR-008): `[manifest]`, `[abi]`, `[symbols]` consumed; layout and unknown
   sections skipped without validation; unknown keys and record attributes accepted and ignored.
3. **Strict where consumed**: missing/duplicated singleton keys, `format_version` ≠ 1, malformed
   records or strings, no symbol records, out-of-image addresses → damaged with the line number;
   a partially valid manifest is never partly used (FR-007).
4. **Keys supported, not required**: `key=` indexes the address like the legacy `key:` field;
   today's export has none and lookups resolve by decorated name through the existing
   `GTASAMF_SYMBOL` fallback (all 98 C++ decorated names the core looks up appear exactly once in the
   reference manifest; the two plain C names use the macro's raw-spelling fallback).
