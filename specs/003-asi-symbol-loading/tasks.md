---
description: "Task list for 003-asi-symbol-loading"
---

# Tasks: Symbols File Loading on the ASI Path

**Input**: Design documents from `/specs/003-asi-symbol-loading/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md), [research.md](./research.md),
[data-model.md](./data-model.md), [contracts/](./contracts/), [quickstart.md](./quickstart.md)

**Tests**: Included. Spec FR-015 and constitution Principle VI require automated coverage of the
parser and the failure cases. Test tasks come before the code they cover, and must fail until it
exists.

**Organization**: tasks are grouped by user story:
- US1 (P1): the core knows the game's symbols on a supported build;
- US2 (P2): a missing or wrong symbols file is reported, and the game still runs;
- US3 (P3): a newer symbols file from the game's build just works.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: can run in parallel (different files, no dependency on an incomplete task)
- **[Story]**: the user story the task belongs to (US1, US2, US3)

## Conventions used by every task

- **Core code** (`core/**`): C++20. `core/common/` includes no OS headers and builds for the host.
  Windows code lives only in `core/platform/windows/`.
- **The loader and the ABI don't change**: no edit under `loader/`, `include/gtasamf/boundary.h`
  or `include/gtasamf/embed.h` (SC-006).
- **Variants**: every new symbols source goes in the PC DLL's source list only, never in
  `gtasamf_embed` (research R8).
- **No game memory writes** (FR-011): `cmake/CheckNoGameWrites.cmake` must keep passing.
- **Grammar and limits** are those of [contracts/symbols-file-format.md](./contracts/symbols-file-format.md):
  "address = 1*16 HEXDIG ; either case, no 0x", "name = 1*1024 name-byte ; not SP, HTAB, CR, LF,
  or a byte < 0x20 or 0x7F", file "≤ 16 MiB", "A key given twice is damaged".
- **Log fields** are exactly those of [contracts/log-format-delta.md](./contracts/log-format-delta.md).

---

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: build wiring and test data the stories need.

- [X] T001 Add the source list `GTASAMF_CORE_SYMBOLS` (`common/symbols_file.cpp`,
  `common/symbol_table.cpp`) and `GTASAMF_CORE_SYMBOLS_WIN32`
  (`platform/windows/symbols_win32.cpp`) in `core/CMakeLists.txt`. Add them to `gtasamf-core`
  (DLL) and the common ones to `gtasamf_core_common` (host tests); never to `gtasamf_add_embed`.
  Write both into `DLL_SOURCES` of the variants file. Create the four source files as empty
  translation units with their headers so the build configures.
- [X] T002 [P] Add the root CMake option `GTASAMF_TEST_SYMBOL_PROBE` (default OFF) in
  `CMakeLists.txt`; in `core/CMakeLists.txt`, when ON, add `platform/windows/symbols_probe.cpp`
  to `gtasamf-core` and define `GTASAMF_TEST_SYMBOL_PROBE`. Add the configure and build preset
  `pc-symbol-probe` (inherits `pc-release`, sets the option ON) in `CMakePresets.json`.
- [X] T003 [P] Create the fixture `tests/host/data/symbols/gta_sa.sample.symbols.txt` from a real
  `build/gta_sa.symbols.txt` of gtasa-windows-matching's matching build at revision
  `2e96fa9bc6f8` (research R10): its build line unchanged, then about 300 symbol lines that include
  `?ms_lodDistScale@CRenderer@@1MA`, the two other probe data of R9, at least two ambiguous names
  (the same name at two addresses, e.g. a static such as `infinity`), at least one address with
  several names, and lines with and without the readable column. Names and addresses only.
  Write `tests/host/data/symbols/README.md`: source project, revision, the command used to cut
  it, and the full file's symbol count. If the matching build isn't available, cut it from the
  `gta_sa.symbols.txt` of a sa_modern `verify` artifact instead and record that.
- [X] T004 [P] Register `test_symbols_file.cpp` and `test_symbol_table.cpp` in
  `tests/host/CMakeLists.txt` (`gtasamf_host_tests`), and pass
  `GTASAMF_SYMBOLS_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/data/symbols/gta_sa.sample.symbols.txt"`.

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: the pure parser, the table and the start-sequence hook every story uses.

**⚠️ CRITICAL**: No user story work can begin until this phase is complete.

### Tests (write first, must fail)

- [X] T005 [P] Write `tests/host/test_symbols_file.cpp` for the parser of T008, per
  contracts/symbols-file-format.md:
  - the fixture parses: its build line fields (`exe`, `arch`, `format`, `base`, `placement`,
    `sha256`, `raw`) and its symbol count;
  - accepted: CRLF line endings, a UTF-8 BOM at byte 0, empty lines before the build line,
    comment lines (`#` in the first column) after it, uppercase hex, 1-digit and 16-digit
    addresses, the readable column after a tab, a build line with `, revision abc` (recorded)
    and with an unknown `, foo bar` field (ignored);
  - rejected with the right `ParseError` kind and line number: no build line (`no_build_line`),
    a build line missing `sha256` or `base` or with a bad placement (`bad_build_line`), a repeated
    build-line key (`bad_build_line`), an address with `0x` or 17 digits, two spaces before the
    name, a name of 1025 bytes, a name with a control byte, a line with no name (`bad_line` with
    its line number), a file of only a build line (`no_symbols`), input over 16 MiB (`too_large`,
    checked before parsing).
- [X] T006 [P] Write `tests/host/test_symbol_table.cpp` for the table of T009, per data-model.md
  and contracts/symbol-lookup.md:
  - building from the parsed fixture with a matching `ImageRange` and SHA-256: `loaded`, symbol
    and ambiguous counts;
  - lookup: `found` with the address for a unique name; `missing`; `ambiguous` for a name at two
    addresses; identical lines collapse to one symbol (not ambiguous); several names at one
    address are each `found`; byte-exact comparison (case differs → `missing`, trailing space →
    `missing`);
  - `fixed`: addresses as written; `relocatable`: moved by `actual base - base`;
  - an address outside `[base, base + size)` after adjustment → `damaged` with that line number;
  - SHA-256 mismatch → `mismatch` carrying both hashes;
  - an `unavailable` table, and a table after `release()`: every lookup `unavailable`.
- [X] T007 [P] Extend `tests/host/test_core_start.cpp`: `FakeServices` gains `load_symbols`
  returning a scripted result. Check that for a `supported` decision the `SYMBOLS` line comes after
  `BUILD_DETECTED` and before `STARTUP_OUTCOME: ready`; that every unavailable reason still ends
  `ready`; that refused and unknown decisions call `load_symbols` never and log no `SYMBOLS`; that a
  `load_symbols` that throws ends `STARTUP_OUTCOME: failed reason="internal fault (exception: …)"`;
  that a "not applicable" result (the embedded core) logs nothing; and that after `stop()` the
  session's lookup returns `unavailable`.

### Implementation

- [X] T008 Implement the parser in `core/common/symbols_file.{h,cpp}` (data-model "BuildLine",
  "Symbol", "SymbolsFile"): `parse_symbols_file(std::string_view bytes) →
  std::variant<SymbolsFile, ParseError>`, with no OS calls and no exceptions for bad input.
  Store names as views into the input plus the address as `std::uint64_t`; skip the readable
  column. `revision` optional; unknown keys ignored; "A key given twice is damaged".
- [X] T009 Implement the table in `core/common/symbol_table.{h,cpp}`: `SymbolTable::build(const
  SymbolsFile&, ImageRange, const Sha256Digest& exe_sha) → SymbolTable` (state `loaded` or
  `unavailable` with reason `mismatch`/`damaged` and line); one contiguous name buffer plus a
  sorted array `{name offset, name length, process address, ambiguous flag}` (research R6); the
  `lookup(std::string_view) → LookupResult` of contracts/symbol-lookup.md; `release()`;
  `SymbolTable::unavailable(reason, detail)` for the backend's `missing`/`unreadable`/too-large
  cases. Memory: ≤ 4 MiB for real files (up to 35,000 symbols); for any accepted file, at most
  the names' bytes plus 24 bytes a symbol (no copy of the readable column). Add a host test in
  `tests/host/test_symbol_table.cpp` that builds a 35,000-symbol table and checks its reported
  size (`SymbolTable::memory_bytes()`) is ≤ 4 MiB.
- [X] T010 Add to `core/common/core_start.{h,cpp}`: a `SymbolsLoad` result type (`not_applicable`,
  or a `SymbolTable` plus the `SYMBOLS` message and level and `load_ms`); `virtual SymbolsLoad
  PlatformServices::load_symbols(const Identification&)` with a default returning
  `not_applicable`; in `CoreSession::start`, call it only when the decision is `Ready`, log
  `SYMBOLS` (fields of contracts/log-format-delta.md, formatted by a helper in `core_start.cpp`)
  and keep the table; `CoreSession::lookup(std::string_view)`; release the table in `stop()` after
  logging `SHUTDOWN`. A thrown exception propagates to the existing guard (research R7).

**Checkpoint**: host tests T005, T006, T007 pass on the host preset; the embedded build is
unchanged (`variant_sources` passes).

---

## Phase 3: User Story 1 - The core knows the game's symbols on a supported build (Priority: P1) 🎯 MVP

**Goal**: on PC 1.0 with the game's symbols file next to the exe, the core loads it, logs
`SYMBOLS: state=loaded`, and its lookups find game data at the right addresses.

**Independent Test**: quickstart S1–S3: 10 launches log `state=loaded` with the same count and
`ready`; the probe core's three `SYMBOLS_PROBE … ok`; every `load_ms` ≤ 100.

### Tests for User Story 1 (write first, must fail)

- [X] T011 [P] [US1] Write a Windows test program `tests/pc/symbols_win32_test.cpp` (built only on
  WIN32 x86 when `GTASAMF_BUILD_PC`, registered with CTest; run under wine through the
  `CMAKE_CROSSCOMPILING_EMULATOR` locally and natively in CI's `embed-windows` x86 job). It
  computes its own exe's SHA-256, writes `<its exe stem>.symbols.txt` next to itself with a valid
  build line (`fixed` or `relocatable` per its real image) and the address of one of its own
  static variables, then calls `load_symbols_win32` (T012) and checks `loaded`, the count, and that
  the looked-up address equals `&variable`. Add it to `tests/pc/CMakeLists.txt` and
  `add_subdirectory(tests/pc)` from the root `CMakeLists.txt` under `GTASAMF_BUILD_PC`.

### Implementation for User Story 1

- [X] T012 [US1] Implement `core/platform/windows/symbols_win32.{h,cpp}`: `load_symbols_win32(const
  Sha256Digest& exe_sha) → SymbolsLoad`:
  - path: `GetModuleFileNameW(NULL)`'s directory and stem + `L".symbols.txt"` (research R1),
    logged as UTF-8;
  - read with `CreateFileW`/`GetFileSizeEx`/`ReadFile`; over 16 MiB → `damaged detail="larger
    than 16 MiB"` without reading it; not found (`ERROR_FILE_NOT_FOUND`, `ERROR_PATH_NOT_FOUND`)
    → `missing`; other open/read errors → `unreadable error=<code>`;
  - image range: `GetModuleHandleW(NULL)` and the PE optional header's `SizeOfImage`, read only
    (research R4);
  - parse (T008), build (T009), time it as `load_ms`.
- [X] T013 [US1] In `core/platform/windows/core_entry.cpp`, under `!GTASAMF_EMBEDDED`: keep the
  exe's SHA-256 from `identify_exe` (extend `Identification` with an optional digest in
  `core/common/core_start.h`, or keep it in `Win32Services`), and override
  `Win32Services::load_symbols` to call `load_symbols_win32`. The embedded variant keeps the
  default (`not_applicable`).
- [X] T014 [US1] Implement the probe `core/platform/windows/symbols_probe.cpp`
  (`GTASAMF_TEST_SYMBOL_PROBE` only), called from `Win32Services::load_symbols` after a `loaded`
  result: look up the three data of research R9 by their linker names (take the exact names of
  `gfFireFrequencyVariations` and `CPedAcquaintanceScanner::ms_iAcquaintanceScanPeriod` from the
  fixture of T003), read them (read only), and log one `SYMBOLS_PROBE` per datum: values,
  expected, `ok`/`mismatch` (INFO / ERROR). A lookup that isn't `found` logs `mismatch` with the
  result.
- [X] T015 [US1] Run quickstart S1, S2 and S3 on PC 1.0 under wine with the decomp's
  `gta_sa.symbols.txt` next to the exe, and record the results in
  `docs/verification/pc-symbols.md` (new: date, commit, exe hash, the file's build line, symbol
  count, `load_ms` per session, the probe lines).

**Checkpoint**: US1 works in game: symbols load, the probe reads the known values.

---

## Phase 4: User Story 2 - A missing or wrong symbols file is reported, and the game still runs (Priority: P2)

**Goal**: every way the file can be wrong logs its specific reason, no address is used, and the
game runs as without gtasamf.

**Independent Test**: quickstart S4 and S5: missing, mismatched, damaged and 0-byte files each log
their reason with `ready`, and the game reaches the menu.

### Tests for User Story 2 (write first, must fail)

- [X] T016 [P] [US2] Extend `tests/pc/symbols_win32_test.cpp` with the backend's failure cases:
  no file (`missing` with the path), a file with another SHA-256 (`mismatch`, both hashes), a
  damaged line 2 (`damaged line=2`), a 0-byte file (`damaged`, no build line), a file over 16 MiB
  (`damaged detail="larger than 16 MiB"`, read refused), an address outside its image (`damaged`
  with the line), a file opened exclusively by the test (`unreadable error=…`); in every case each
  lookup is `unavailable`.

### Implementation for User Story 2

- [X] T017 [US2] Make every unavailable result of T012 carry exactly the fields of
  contracts/log-format-delta.md ("Unavailable (exactly one reason)") and log at WARN; check
  `SYMBOLS_PROBE` isn't logged when unavailable. Adjust `core/platform/windows/symbols_win32.cpp`
  and the formatter in `core/common/core_start.cpp`.
- [X] T018 [US2] Run quickstart S4 and S5 on PC 1.0 under wine and record them in
  `docs/verification/pc-symbols.md`.

**Checkpoint**: US1 and US2 both work; a bad file never changes the outcome.

---

## Phase 5: User Story 3 - A newer symbols file from the game's build just works (Priority: P3)

**Goal**: a symbols file from another decomp revision, or one with the future `revision` field,
loads with no gtasamf change.

**Independent Test**: quickstart S6 and S7.

### Tests for User Story 3 (write first, must fail)

- [X] T019 [P] [US3] In `tests/host/test_symbols_file.cpp` and `tests/host/test_core_start.cpp`:
  the fixture with `, revision 2e96fa9bc6f8` appended to its build line parses and the `SYMBOLS`
  line carries `revision=2e96fa9bc6f8`; without it, `revision=none`; with an unknown field after
  `revision`, both still parse.

### Implementation for User Story 3

- [X] T020 [US3] Log `revision=<value|none>` in the `SYMBOLS` loaded line (formatter in
  `core/common/core_start.cpp`), as contracts/log-format-delta.md defines.
- [X] T021 [US3] Run quickstart S6 and S7 under wine and record them in
  `docs/verification/pc-symbols.md`:
  - S6: build gtasa-windows-matching's matching build at two revisions whose
    `build/gta_sa.symbols.txt` symbol counts differ (e.g. `2e96fa9bc6f8` and an earlier one), and
    load each with the probe core; record both revisions and counts (SC-005);
  - S7: a copy with `, revision test123` appended to its build line.

**Checkpoint**: all three stories work.

---

## Phase 6: Polish & Cross-Cutting Concerns

- [X] T022 [P] Extend `cmake/CheckVariantSources.cmake`: fail if `EMBED_SOURCES` contains
  `symbols_file`, `symbol_table`, `symbols_win32` or `symbols_probe` (research R8).
- [X] T023 [P] Add to `README.md` "Installing (PC)": the game's symbols file goes next to the exe
  as `<exe name>.symbols.txt`; for retail 1.0 it comes from gtasa-windows-matching's matching build
  (link gtasa-windows-matching#46 for a download); without it the framework still starts and logs
  why symbols are unavailable.
- [X] T024 [P] Add a pointer to the 003 delta in `specs/001-pc-bootstrap/contracts/log-format.md`
  (next to the 002 pointer).
- [X] T025 [P] Add a "Symbols" row for PC 1.0 US (compact) to `docs/support-matrix.md`: marked
  supported only once S1–S7 pass (T015, T018, T021), and only for symbols files that carry the
  `revision` field (Principle III; plan Complexity Tracking). Until gtasa-windows-matching#46
  lands, the row says "loads; not supported until the decomp's file records its revision
  (gtasa-windows-matching#46)". sa_modern: not applicable.
- [ ] T026 Run quickstart S8 (001's V1–V10 with this branch's core) and record it in
  `docs/verification/pc-bootstrap.md` and `docs/verification/pc-symbols.md`; record SC-006's
  `git diff --stat main -- loader/ include/gtasamf/boundary.h include/gtasamf/embed.h` (empty).
- [ ] T027 Run every preset's build and tests (`host`, `pc-release`, `pc-symbol-probe`,
  `embed-linux-x86_64`, `embed-windows-x86`) and confirm CI's `embed-windows` x86 job runs
  `tests/pc` (`.github/workflows/ci.yml`).

---

## Dependencies & Execution Order

### Phase dependencies

- **Setup (Phase 1)**: no dependencies. T002, T003, T004 can start together after T001.
- **Foundational (Phase 2)**: needs Phase 1. Tests T005, T006, T007 first (parallel), then T008 →
  T009 → T010.
- **US1 (Phase 3)**: needs Phase 2. T011 first; T012 → T013 → T014; T015 last (in game).
- **US2 (Phase 4)**: needs T012 (the backend). T016 → T017 → T018.
- **US3 (Phase 5)**: needs Phase 2 only (T019, T020); T021 needs T014 (the probe core).
- **Polish (Phase 6)**: T022–T025 any time after Phase 2; T026 and T027 last.

### User story dependencies

- US1 is the MVP and the base: US2 and US3 extend its backend and log line.
- US3's host-side part (T019, T020) is independent of US1 and US2.

## Parallel Opportunities

- Phase 1: T002, T003, T004.
- Phase 2 tests: T005, T006, T007.
- Phase 6: T022, T023, T024, T025.

### Parallel example: Foundational

```text
T005 tests/host/test_symbols_file.cpp
T006 tests/host/test_symbol_table.cpp
T007 tests/host/test_core_start.cpp
```

## Implementation Strategy

### MVP first (US1 only)

1. Phases 1–2: parser, table and start-sequence hook, all host-tested.
2. Phase 3: the Windows backend, the probe, S1–S3 in game.
3. Stop and validate: symbols load and the probe reads the known values.

### Incremental delivery

1. US2: the failure cases, S4–S5.
2. US3: the `revision` field, S6–S7.
3. Polish: variant guard, docs, support matrix, 001 regression (S8).

**In-game prerequisite** for T015, T018, T021, T026: the decomp's `gta_sa.symbols.txt` for the
retail exe (a build of gtasa-windows-matching's matching build, until #46 publishes a download).

## Implementation notes (2026-12-23)

- **T003**: the fixture is cut from gtasa-windows-matching's `symbols` release (revision
  `ea41f44e7`, published by #46), not from a local build at `2e96fa9bc6f8`: it's the same tool's
  output for the same exe, already with the `revision` field. That download has no readable
  column, so the tests add one where they need it. `tests/host/data/symbols/README.md` records it.
- **T011/T016**: verified natively on the user's Windows 11 laptop with MSVC (VS 2022 17.11: x86
  11/11, x64 10/10, probe build 11/11, no warnings at `/W4`), and on Linux by cross-building
  `tests/pc/symbols_win32_test` with MinGW-w64 and running it under wine (3 cases, 46 assertions).
  The Linux machine has no `deps/xwin` (the MSVC SDK download needs the user's licence
  acceptance), so the clang-cl build is CI's to check.
- **T013**: the exe's SHA-256 is kept in `Win32Services` (not in `Identification`), so
  `core_start.h` stays free of Windows-only fields.
- **Embedded variant**: `core_start` is shared with the embedded core, so its symbols step is
  compiled only without `GTASAMF_EMBEDDED` (the variant guard of T022 checks the source lists).
- **T015, T018, T021**: run natively on the user's Windows 11 laptop (S1–S7 all pass; record in
  `docs/verification/pc-symbols.md`), with the core built by MSVC there, not clang-cl. S2's first
  datum changed from `CRenderer::ms_lodDistScale` to `CPedGeometryAnalyser::ms_fPedNominalRadius`
  (research R9: the game sets the former from the draw distance before the core loads).
- **Open**:
  - T026: S8 is partial (V1 = S1, V2, V3, V8 rerun and pass; V4–V7 are loader-only and the loader
    is unchanged; V9, V10 not rerun).
  - T027: `host`, `embed-linux-x86_64` and the MSVC equivalents of `pc-release`,
    `pc-symbol-probe` and `embed-windows-x86/x64` pass; the clang-cl presets themselves need
    `deps/xwin` on Linux (or CI).
