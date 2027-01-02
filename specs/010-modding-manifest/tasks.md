---
description: "Task list for 010-modding-manifest"
---

# Tasks: The SDK Game Manifest (gta_sa.modding.txt)

**Input**: Design documents from `/specs/010-modding-manifest/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md),
[contracts/modding-file-format.md](./contracts/modding-file-format.md),
[contracts/log-format-delta.md](./contracts/log-format-delta.md)

**Tests**: Included. Spec FR-014 and constitution Principle VI require automated coverage of the
parser, the table's manifest build and the fallback decision. Test tasks come before the code
they cover, and must fail until it exists.

**Organization**: tasks are grouped by user story:
- US1 (P1): a player who downloads today's symbols gets working symbols;
- US2 (P1): the legacy file still works, and the manifest wins when both load;
- US3 (P2): a broken manifest never costs a working legacy file.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: can run in parallel (different files, no dependency on an incomplete task)
- **[Story]**: the user story the task belongs to (US1, US2, US3)

## Conventions used by every task

- **Core code** (`core/**`): C++20, docs/code-style.md's names (`CClass`, `eEnum`, `m_nCount`,
  `pPointer`, PascalCase methods). `core/common/` includes no OS headers and builds for the host.
  Windows code lives only in `core/platform/windows/`.
- **The loader and the ABIs don't change**: no edit under `loader/`, `include/gtasamf/` or
  `api/` (SC-005).
- **No game memory writes**: `cmake/CheckNoGameWrites.cmake` must keep passing.
- **Grammar and limits** are those of
  [contracts/modding-file-format.md](./contracts/modding-file-format.md): strings with exactly
  the `\\`, `\"`, `\n`, `\t` escapes, `0x` hexadecimal RVAs, `true`/`false` booleans, file
  "≤ 16 MiB" (003's `SYMBOLS_FILE_MAX_BYTES`).
- **Log fields** are exactly those of
  [contracts/log-format-delta.md](./contracts/log-format-delta.md).
- **Formatting and tidy**: `tools/format.py --check` and `tools/tidy.py` pass on every changed
  file (clang-format/clang-tidy 21.1.8).

---

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: build wiring and test data the stories need.

- [X] T001 Create the manifest fixture `tests/host/data/symbols/gta_sa.sample.modding.txt` from
  the decomp's real output (`gtasa-windows-matching` `7e0046c96`'s `build/gta_sa.modding.txt`):
  the `[manifest]` and `[abi]` sections unchanged, then a cut of `[symbols]` records (the first
  200, every 200th after them, the records of the names the core looks up, and two names at
  several RVAs for the ambiguity tests) — names and addresses only, no game code or data
  (003 FR-015's policy). Write `tests/host/data/symbols/README.md`'s manifest section: source,
  build_id, full-file hash, the cut command. Add the `GTASAMF_MODDING_FIXTURE` compile definition
  in `tests/host/CMakeLists.txt` next to `GTASAMF_SYMBOLS_FIXTURE`.
- [X] T002 Add `common/modding_file.cpp` to the core's source lists in `core/CMakeLists.txt`:
  to `gtasamf-core` (DLL) and `gtasamf_core_common` (host tests), never to `gtasamf_add_embed`'s
  sources that 003 kept symbols out of (the embedded core has no symbols step); create
  `core/common/modding_file.h` and `.cpp` as empty files that compile.

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: the parser and the table's manifest build, which every story needs.

- [X] T003 [US1] Write `tests/host/test_modding_file.cpp` against
  contracts/modding-file-format.md: the fixture parses (build_id, image_base, relocatable,
  generator, target_triple, source_revision, symbol count, first record's name/rva/line); the
  tolerated forms (CRLF, blank lines, comments, sections in any order, unknown keys, unknown
  record attributes, layout sections skipped, a `key=` attribute, escaped strings); and each
  damaged form with its line number (no `[manifest]`/`[abi]`/`[symbols]`, missing or duplicated
  `format_version`/`build_id`/`image_base`/`relocatable`, `format_version` ≠ 1, bad `build_id`
  hex, malformed `rva`, unterminated string, bad escape, control character in a string, record
  without `rva`/`name`, a `symbol` record outside `[symbols]`, a junk line inside a consumed
  section, no symbol records). Watch it fail (the parser doesn't exist).
- [X] T004 [US1] Implement `core/common/modding_file.{h,cpp}`: `CModdingManifest` (generator,
  target_triple, source_revision, build_id, image_base, relocatable, symbols with name/key/rva/
  line) and `ParseModdingFile(bytes) -> std::variant<CModdingManifest, CParseError>`, reusing
  003's `CParseError` kinds (add `PARSE_ERROR_NO_MANIFEST`/`PARSE_ERROR_BAD_MANIFEST` as the
  contract's table names them, or reuse the existing kinds — keep 003's log reasons unchanged).
  Pure parser: no OS access, no exceptions for bad input, views/strings owned by the result.
  Make T003 pass.
- [X] T005 [US1] Extend `tests/host/test_symbol_table.cpp` with the manifest build:
  `CSymbolTable::Build(CModdingManifest, image, exeSha)` — loaded; mismatch (build_id ≠ exeSha,
  with both digests kept for the log); fixed addressing (`image_base + rva`); relocatable
  addressing (actual base + rva); an address outside the image → damaged with the record's line;
  a `key` indexing the same address as its name; a name at two RVAs → ambiguous; lookup by
  `GTASAMF_SYMBOL(key, decorated)` finding the key first and falling back to the decorated name.
  Watch it fail.
- [X] T006 [US1] Implement the `CSymbolTable::Build` overload for `CModdingManifest` in
  `core/common/symbol_table.{h,cpp}`, mirroring the legacy build: the build_id check, the RVA
  adjustment (FR-009), the image-range check, name+key entries, dedup, ambiguity marking; set
  `m_BuildRaw` to `<generator> <target_triple>` (either part omitted when absent; both absent →
  `modding format_version=1`) and `m_Revision` to `source_revision` for the log
  (contracts/log-format-delta.md). Make T005 pass.
- [X] T007 [US3] Write `tests/host/test_symbols_sources.cpp` for the fallback decision
  (`core/common/symbols_sources.h`, header-only): given the manifest's and the legacy's
  `CSymbolsLoad` results, the chosen result is — manifest loaded → the manifest's; manifest
  failed + legacy loaded → the legacy's; both failed + manifest reason ≠ missing → the manifest's
  (its reason, path, line, digests); both failed + manifest missing → the legacy's; both missing
  → missing with the manifest's path. Watch it fail.
- [X] T008 [US3] Implement `core/common/symbols_sources.h`:
  `CSymbolsLoad SelectSymbolsLoad(CSymbolsLoad modding, CSymbolsLoad legacy)` — a pure function
  over the two results (FR-005). Make T007 pass.

## Phase 3: User Story 1 - A player who downloads today's symbols gets working symbols (Priority: P1) 🎯 MVP

**Purpose**: the Windows backend loads the manifest.

- [X] T009 [US1] Extend `tests/pc/symbols_win32_test.cpp` (Windows only): the test exe writes a
  manifest for its own image (its own SHA-256 as build_id, the RVA of its own marker variable,
  `image_base` from its own PE header, `relocatable=true`) next to itself as
  `<exe name>.modding.txt`, loads it the way the PC core does, and checks the looked-up address is
  the marker's. **Run natively on the Windows laptop 2027-01-02** (docs/verification/pc-symbols.md).
- [X] T010 [US1] Implement the manifest load in `core/platform/windows/symbols_win32.{h,cpp}`:
  `ModdingPathForExe()` (`<exe dir>\<exe name without extension>.modding.txt`, mirroring
  `SymbolsPathForExe()`), `LoadModdingFileWin32(path, image, exeSha)` (the same read discipline
  as `LoadSymbolsFileWin32`: the 16 MiB limit, unreadable with the OS error, then
  `ParseModdingFile` + the table's manifest build), keeping `LoadSymbolsFileWin32` unchanged for
  the legacy file. Make T009 pass (on Windows).

## Phase 4: User Story 2 - The legacy file still works, and the manifest wins when both load (Priority: P1)

**Purpose**: the preference, wired into the PC DLL's symbols step.

- [X] T011 [US2] Extend `tests/pc/symbols_win32_test.cpp`: with both files present and valid for
  the test exe, `LoadSymbolsWin32` reports the manifest's path and the manifest's symbol count;
  with only the legacy file, it reports the legacy file's, exactly as 003. **Run natively on the Windows laptop 2027-01-02.**
- [X] T012 [US2] Rewire `LoadSymbolsWin32(exeSha)` in `core/platform/windows/symbols_win32.cpp`:
  load the manifest (T010), load the legacy file, and return
  `SelectSymbolsLoad(modding, legacy)` (T008). The logged path is the chosen result's
  (FR-012). Make T011 pass (on Windows).

## Phase 5: User Story 3 - A broken manifest never costs a working legacy file (Priority: P2)

**Purpose**: the fallback cases, end to end.

- [X] T013 [US3] Extend `tests/pc/symbols_win32_test.cpp`: a damaged manifest (a malformed
  record) + a valid legacy file → the legacy file loads; a mismatched manifest (another
  build_id) + a valid legacy file → the legacy file loads; a damaged manifest + no legacy file →
  unavailable/damaged with the manifest's path and line; no manifest + a damaged legacy file →
  the legacy file's damage; neither file → missing with the manifest's path. **Written; run left
  for the Windows verification run.**
- [X] T014 [US3] Verify T013's cases pass on Windows with T012's wiring (no new code expected;
  fix what the tests find). **Run natively on the Windows laptop 2027-01-02.**

## Phase 6: Polish & Cross-Cutting Concerns

**Purpose**: version, documents, and the gates every change runs.

- [X] T015 Bump `GTASAMF_CORE_VERSION` in `CMakeLists.txt`: 0.7.3 → **0.7.4** (PATCH — the
  maintainer's rule is patch-only versioning, no MINOR bumps; the loader version is unchanged —
  the entrypoints don't change). Also updated CONTRIBUTING.md/AGENTS.md's versioning rule to
  match.
- [X] T016 Update the documents that must stay true:
  - `docs/support-matrix.md`: the symbols column now prefers `gta_sa.modding.txt` (the decomp's
    `symbols` release publishes it since gtasa-windows-matching `454958b00`) with the legacy
    file as fallback; the download pointer moves to the manifest.
  - `docs/modding/getting-started.md`: the install instructions name both files and the
    preference.
  - `docs/verification/pc-symbols.md`: add the manifest steps (FR-015): manifest-only, both
    files, and each fallback case, each with the known-value check; record this branch's
    verification run (what was run, on which build, what's left).
  - `specs/003-asi-symbol-loading/contracts/symbols-file-format.md` and `log-format-delta.md`:
    a pointer that since 010 the core prefers the manifest (010's contracts) and falls back to
    the legacy file under 010's rule.
  - This spec's tasks: mark each task done as it lands.
- [X] T017 Run the gates: `cmake --preset host && cmake --build --preset host && ctest --preset
  host` (13/13), `cmake --preset embed-linux-x86_64 && cmake --build --preset embed-linux-x86_64
  && ctest --preset embed-linux-x86_64` (28/28), `tools/format.py --check`, `tools/tidy.py
  -p build/host` (no findings) — all pass on the development host. Also parsed and indexed the
  decomp's full real manifest on the host (35,904 symbols, 23 ms, all 98 lookups the core makes
  resolve). The Windows build, the PC tests and the in-game scenarios M1–M5 were run natively on the
  Windows laptop 2027-01-02 (docs/verification/pc-symbols.md); they also caught and fixed the
  plain-C-name lookup gap (pc_resources.cpp's `RwStreamOpen`/`fopen`).

## Dependencies & Execution Order

- Phase 1 (T001–T002) before everything.
- Phase 2 (T003–T008) before Phases 3–5: the parser (T004) and table build (T006) block the
  backend; the decision (T008) blocks the wiring (T012).
- T003/T005/T007 (tests) precede T004/T006/T008 (code) within each pair.
- Phase 3 (T009–T010) and Phase 4 (T011–T012) can follow Phase 2 independently of Phase 5.
- Phase 6 (T015–T017) last.

## Parallel Opportunities

- T001 (fixture) and T002 (build wiring) are independent.
- T003, T005, T007 (the three test files) are independent of each other.
- T009 and T011/T013 (the PC test's cases) touch one file: sequence them, don't parallelize.

## Implementation Strategy

1. MVP = Phase 2 + T009–T010: the core reads a manifest alone (US1).
2. Then the preference (US2) and the fallback cases (US3), each test-first.
3. Gates and documents last (Phase 6).

## Notes

- The reference manifest (`gtasa-windows-matching` `7e0046c96`'s `build/gta_sa.modding.txt`,
  build_id `23343eaa…62419` = retail 1.0 US compact) was checked during planning: 35,904 symbol
  records, 3.3 MiB, `relocatable=false`, `image_base=0x400000`, no `key=` attributes, and all 98
  decorated names the core looks up present exactly once.
- The PC tests (T009–T014) and the in-game scenarios M1–M5 were run natively on the Windows
  laptop on 2027-01-02 (FR-015); results in docs/verification/pc-symbols.md.
