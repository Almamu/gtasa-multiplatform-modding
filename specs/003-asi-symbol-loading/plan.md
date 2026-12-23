# Implementation Plan: Symbols File Loading on the ASI Path

**Branch**: `003-asi-symbol-loading` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/003-asi-symbol-loading/spec.md`

## Summary

On retail PC 1.0 (the ASI path), the core loads the symbols file the game's build wrote next to
the exe, and can then look up game functions and data by their linker name:

- **Find**: `<exe dir>\<exe stem>.symbols.txt`, exactly where and how the decomp's
  `linksymbols.py` writes it (R1). gtasamf ships no symbols file.
- **Check**: the file is used only if its build line's SHA-256 equals the running exe's (already
  computed by 001), and only if every line parses and every address falls inside the running
  image. Otherwise none of it is used (R2–R4).
- **Load**: a pure parser and a sorted name table in `core/common`, host-tested against a sample
  of the decomp's real output (R8, R10). The Windows backend finds and reads the file and gets
  the image range.
- **Report**: one `SYMBOLS` log line per supported-build session, `loaded` (count, build line,
  revision, time) or `unavailable` (missing, unreadable, mismatch, damaged). A bad file never
  changes the outcome: the core is still `ready` (R7).
- **Lookup**: `found` / `missing` / `ambiguous` / `unavailable`, internal to the core, for the
  features that will hook the game.
- **Unchanged**: the ASI loader, the loader↔core ABI (1.1) and the embedded core (spec 002).

## Technical Context

**Language/Version**: C++20 in the core (clang-cl 21 for the PC DLL, as 001; the host tests'
clang/MSVC). No loader code changes, so the C++98 loader baseline isn't touched.

**Primary Dependencies**: none new. kernel32 (`GetModuleFileNameW`, `GetModuleHandleW`,
`CreateFileW`, `ReadFile`). Tests: doctest (as 001/002).

**Storage**: reads `<exe dir>\<exe stem>.symbols.txt` (≤ 16 MiB). Writes only the session log.

**Testing**:
- Host tests: `test_symbols_file` (grammar, every damaged form, CRLF/BOM, extra build-line
  fields), `test_symbol_table` (lookup results, ambiguity, duplicates, relocation, range), and
  `test_core_start` extended with a fake `load_symbols` (sequencing, `ready` on every failure).
- A fixture cut from real decomp output (R10).
- `CheckVariantSources.cmake`: symbols sources never in `gtasamf_embed`.
- In game: S1–S8 ([quickstart.md](./quickstart.md)), including a probe core (R9).

**Target Platform**: PC retail 1.0 US (compact), `pc-win32-x86`, through the ASI loader. Run under
wine for automated verification, as 001.

**Project Type**: Native runtime library (the PC core DLL) with host tests.

**Performance Goals**: load (read + parse + sort + checks) ≤ 100 ms (SC-003), logged as `load_ms`.
Expected ~20–40 ms for a 2–3 MB file.

**Constraints**:
- No game memory written (FR-011); only the probe build reads game data (R9).
- File ≤ 16 MiB; table ≤ 4 MiB for real files (up to 35,000 symbols), and at most names + 24
  bytes a symbol for any accepted file (R6).
- `start` may run under the loader lock: file I/O only, no threads, no DLL loads (as 001).
- A bad file is a result, never a fault (R7).

**Scale/Scope**: ~400–500 lines of core code (parser ~200, table ~120, Windows backend ~100,
start-sequence changes ~30), ~400 lines of tests, a fixture of a few hundred lines, docs.

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Rule | Status | Notes |
|------|--------|-------|
| I. One API, every platform | ✅ N/A | No host interface change. The lookup is core-internal |
| II. Strict layering | ✅ | Core only. The loader is untouched (SC-006): the core finds the file from the exe path |
| II. Single core codebase | ✅ | Parser and table in `core/common`; only file and image access in `core/platform/windows` (R8) |
| III. Platform isolation | ✅ | Build knowledge comes from the build's own file; Windows specifics stay in the backend |
| III. Detect build, refuse unknown | ✅ | Symbols load only after 001 classifies the build `supported` |
| III. Generated address files, by symbolic name | ✅ | Names resolved from the decomp-generated file; no hardcoded or fallback address (FR-010) |
| III. Address file records project, revision, build | ✅ | The build line records the build and, since gtasa-windows-matching#46 (merged 2026-12-23), the source `revision`; the core logs both (R11). Files without `revision` still load but aren't counted as supported (Complexity Tracking) |
| III. Generated files not hand-edited; overrides separate | ✅ | gtasamf never writes the file. Overrides are out of scope (nothing needs one) |
| III. Missing symbol → capability unavailable | ✅ | `missing`/`ambiguous`/`unavailable` lookups; `SYMBOLS: state=unavailable` (contracts/symbol-lookup.md) |
| IV. Hook safety & lifecycle | ✅ | No hooks, no writes. Table lifetime: end of `start` to `stop` (contract) |
| V. API stability | ✅ | ABI stays 1.1; no public API added |
| VI. Verifiable | ✅ | Host tests incl. real-output fixture; S1–S8 added to the PC procedure; support matrix gains a symbols row only after S1–S8 pass |
| VII. WASM sandbox | ✅ | Mods can't reach the lookup or any address |
| VIII. Game-source changes as hooks | ✅ N/A | No game source changes |
| Constraint: legal | ✅ | No game code or data shipped; the fixture holds names and addresses only (R10) |
| Constraint: resource limits | ✅ | Start-up only, bounded file and memory (R6); nothing per frame |
| Workflow: branching | ✅ | `003-asi-symbol-loading` from `main` |

**Post-design re-check (after Phase 1)**: all gates pass. The Principle III revision gap closed when
gtasa-windows-matching#46 merged (2026-12-23); only files written before it lack a revision,
which Complexity Tracking covers. No waivers.

## Capability status per platform

| Product | Target | Symbols | Notes |
|---|---|---|---|
| PC retail 1.0 US (compact) | windows-x86 (ASI) | planned → supported after S1–S8, for symbols files with a `revision` field | needs the decomp's symbols file next to the exe. Files without `revision` (before gtasa-windows-matching#46) load and are logged `revision=none`, but aren't listed as supported (Principle III) |
| Other PC exes | windows-x86 (ASI) | unavailable | refused before symbols (001) |
| sa_modern | every target (embedded) | not applicable | calls into the core; no addresses (002) |

## Project Structure

### Documentation (this feature)

```text
specs/003-asi-symbol-loading/
├── plan.md              # This file
├── research.md          # Phase 0: decisions R1–R12
├── data-model.md        # Phase 1
├── quickstart.md        # Phase 1: build, host tests, in-game S1–S8
├── contracts/
│   ├── symbols-file-format.md   # what the core accepts (grammar, checks, location)
│   ├── symbol-lookup.md         # core-internal lookup results and lifetime
│   └── log-format-delta.md      # SYMBOLS, SYMBOLS_PROBE
├── checklists/
│   ├── requirements.md
│   └── symbols.md
└── tasks.md             # Phase 2 (/speckit-tasks)
```

### Source Code (repository root)

```text
core/
├── CMakeLists.txt              # + symbols sources in GTASAMF_CORE_SYMBOLS (DLL only); probe option
├── common/
│   ├── symbols_file.cpp/.h     # NEW: pure parser → BuildLine + symbols | ParseError
│   ├── symbol_table.cpp/.h     # NEW: table, relocation, range check, lookup
│   ├── core_start.cpp/.h       # + PlatformServices::load_symbols; SYMBOLS line; table ownership
│   └── … (unchanged)
└── platform/windows/
    ├── symbols_win32.cpp/.h    # NEW: path from the exe, bounded read, module base + SizeOfImage
    ├── symbols_probe.cpp       # NEW, GTASAMF_TEST_SYMBOL_PROBE only: R9's three reads
    └── core_entry.cpp          # + Win32Services::load_symbols (DLL); embedded: not applicable

tests/host/
├── test_symbols_file.cpp       # NEW
├── test_symbol_table.cpp       # NEW
├── test_core_start.cpp         # + symbols sequencing
└── data/symbols/
    ├── gta_sa.sample.symbols.txt   # NEW: cut from real decomp output (R10)
    └── README.md                   # source project, revision, how it was cut

cmake/CheckVariantSources.cmake # + symbols sources never in gtasamf_embed
CMakePresets.json               # + pc-symbol-probe (test build)
docs/
├── support-matrix.md           # + symbols row (after S1–S8)
├── verification/pc-symbols.md  # NEW: S1–S8 results
└── (README Installing (PC))    # + the symbols file next to the exe, where to get it
specs/001-pc-bootstrap/contracts/log-format.md   # pointer to the 003 delta
```

**Structure Decision**: the feature lives entirely in the core's PC DLL variant: portable parsing
and lookup in `core/common` (host-tested on every CI runner), and the Windows-only file and image
access in `core/platform/windows`. The loader, the ABI and the embed variant don't change.

## Complexity Tracking

| Violation | Why Needed | Simpler Alternative Rejected Because |
|-----------|------------|-------------------------------------|
| Principle III: older symbols files don't record their source revision | The file comes from the game's build (spec clarification); files written before gtasa-windows-matching#46 (merged 2026-12-23) have no revision field. The core logs the build line as provenance and the `revision` field when present (R11) | Shipping our own copy with a provenance record (rejected by the user: the file varies with the exe); refusing files without a revision (no file has one today, so the feature would do nothing). Fixed upstream by gtasa-windows-matching#46 and sa_modern#5810. Interim gate: the support matrix lists PC 1.0 symbols as supported only for files with the `revision` field, so the gap never reaches a "supported" claim |
