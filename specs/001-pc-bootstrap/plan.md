# Implementation Plan: PC Bootstrap (Loader → Core Startup)

**Branch**: `001-pc-bootstrap` | **Date**: 2026-12-01 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/001-pc-bootstrap/spec.md`

## Summary

Bring the framework up inside the PC game for the first time:

- A tiny **loader** (`gtasamf.asi`), built with the real VS.NET 2002 toolchain shared with
  gtasa-pc-matching, loads a separately built **core** (`gtasamf-core.dll`, clang-cl, C++20,
  i686, static CRT).
- The two sides agree on a single versioned, plain-C ABI entry point.
- The core fingerprints the game executable (SHA-256 of the file) and classifies it against a
  build catalog kept as data. The only supported entry is gtasa-pc-matching's compact
  exe. The core then reaches `READY`, or `REFUSED` without touching the game.
- Both sides write one shared session log, with rotation.
- Every failure path leaves the game running.
- No hooks, address files, or WASM.

## Technical Context

**Language/Version**:
- Loader: C++98 dialect accepted by cl 13.00.9466 (VS.NET 2002), static CRT.
- Core: C++20 with clang-cl (or MSVC v143), static CRT.
- Boundary header: C89/C++98-compatible.

**Primary Dependencies**:
- None at runtime besides `kernel32`.
- Build: CMake ≥ 3.25, Ninja, clang-cl/lld-link plus `xwin` SDK, wine (Linux, for VC7), and VC7
  from gtasa-pc-matching's `deps/vc7` layout.
- Tests: doctest (vendored header).

**Storage**: Log files (`<game>\gtasamf\logs\`). The build catalog is a TSV compiled in.

**Testing**:
- Host unit tests (doctest + CTest) for the pure logic in `core/common/` and `loader/common/`.
  Loader logic is compiled with `-std=c++98 -pedantic`.
- A clang `-std=c++98 -pedantic` compile of the loader.
- The manual in-game procedure V1–V10 ([quickstart.md](./quickstart.md)).

**Target Platform**: Windows, 32-bit x86 game process (GTA:SA PC 1.0 US, the compact exe
from gtasa-pc-matching), via a standard ASI loader.

**Project Type**: Native plugin/runtime (two DLLs), plus host test executable.

**Performance Goals**: Added startup time ≤ 1 s (SC-004). Hashing ~14 MB is expected to take
≤ 150 ms.

**Constraints**:
- Runs under the Windows loader lock: no threads, no non-system `LoadLibrary` in `start`.
- Must never fail the game's startup.
- Loader ≤ 500 lines of code (SC-006).
- No allocation crosses the boundary.

**Scale/Scope**: About 2 small binaries. Roughly 300–500 lines of loader code and ~1.5k lines of
core code plus tests.

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Rule | Status | Notes |
|------|--------|-------|
| I. One API, Every Platform | ✅ N/A | No host interface or mod-facing API in this feature |
| II. Strict layering | ✅ | Loader only rotates the log and does load/handshake/start/stop. Game logic and detection are in the core |
| II. Single core codebase | ✅ | `core/common/` is shared code. Win32 specifics are in `core/platform/pc/` |
| III. Platform isolation | ✅ | Fingerprint reading and the log sink are in the PC backend. Classification and catalog logic are platform-neutral |
| III. Explicit capability / refuse unknown builds | ✅ | Unknown or unsupported → `REFUSED`, no modification (FR-013) |
| III. Generated address files | ✅ N/A | No game symbols used. Catalog hashes record their source (`source` column) |
| IV. Hook safety & lifecycle | ✅ | No hooks. Core state machine defined (data-model). Failures contained (FR-020) |
| V. API stability | ✅ | Boundary ABI versioned (major.minor, append-only structs). No mod API yet |
| VI. Verifiable | ✅ | Host tests for the pure logic, manual procedure V1–V10, a log on every outcome |
| VII. WASM sandbox | ✅ N/A | No mods |
| Constraint: loader baseline (VC2002) | ✅ | Built with real cl 13.00 (R1), plus a C++98 dialect check |
| Constraint: modern core + documented toolchain | ✅ | clang-cl C++20 i686 /MT (R2), documented in quickstart/dev shell |
| Constraint: loader↔core C ABI | ✅ | `extern "C" __cdecl`, C types, no cross-frees ([contract](./contracts/loader-core-abi.md)) |
| Constraint: legal | ✅ | Only executable *hashes* are committed. No game files |
| Constraint: support matrix | ✅ | `docs/support-matrix.md` lists PC 1.0 US (compact) for "bootstrap" |
| Workflow: branching | ✅ | Work on `001-pc-bootstrap`, draft PR #1 |

**Post-design re-check (after Phase 1)**: all gates still pass. One design point needs care
rather than a waiver: work done under the loader lock (R4). It is bounded by the contract
(`start` does no thread or DLL work), so there is no constitution violation.

## Project Structure

### Documentation (this feature)

```text
specs/001-pc-bootstrap/
├── plan.md              # This file
├── research.md          # Phase 0: decisions R1–R13
├── data-model.md        # Phase 1
├── quickstart.md        # Phase 1: build, tests, in-game procedure V1–V10
├── contracts/
│   ├── loader-core-abi.md
│   ├── log-format.md
│   └── build-catalog-format.md
├── checklists/requirements.md
└── tasks.md             # Phase 2 (/speckit-tasks, not created here)
```

### Source Code (repository root)

```text
include/gtasamf/
├── types.h                # project fixed-width integer types (C89/C++98, VC7-safe)
└── boundary.h             # loader↔core ABI (contract)

loader/common/              # C++98 (VC2002-compatible) pure logic, also built for host tests
├── abi_compat.cpp/.h      # loader-side handshake compatibility rule
├── log_line.cpp/.h        # log-line formatter (must match core's byte for byte)
└── log_rotation.cpp/.h    # rotation decision (pure)

loader/pc/
├── loader.cpp             # DllMain: duplicate check, rotate log, load/handshake/start/stop
├── loader_log.cpp/.h      # minimal Win32 append-only logger (no CRT stdio)
└── CMakeLists.txt         # VC7 custom commands (wine on non-Windows) + clang C++98 check

core/
├── CMakeLists.txt
├── common/                # platform-neutral, also built for the host
│   ├── build_catalog.cpp/.h     # classify(); table generated from data/builds/*.tsv
│   ├── sha256.cpp/.h
│   ├── log_format.cpp/.h
│   ├── startup_decision.cpp/.h  # BuildMatch → ready/refused outcome
│   └── core_state.cpp/.h        # state machine
└── platform/pc/           # Win32 backend
    ├── dllmain.cpp        # detach → SHUTDOWN
    ├── core_entry.cpp     # gtasamf_core_query, start/stop (catch-all boundary)
    ├── exe_fingerprint.cpp
    └── log_sink_win32.cpp

data/builds/pc.tsv         # build catalog (contract)
cmake/
├── toolchains/clang-cl-i686-windows.cmake
├── Vc7.cmake              # locate GTASAMF_VC7_ROOT, wine wrapper
├── GenerateBuildCatalog.cmake
├── CheckNoGameWrites.cmake      # CTest guard: banned memory-patching APIs
└── CheckLoaderSize.cmake        # CTest guard: loader ≤ 500 lines (SC-006)
tests/host/                # doctest unit tests for core/common and loader/common
└── data/                  # catalog fixtures (valid and invalid)
third_party/doctest/
docs/
├── support-matrix.md
└── verification/pc-bootstrap.md   # links to quickstart V1–V10
CMakeLists.txt, CMakePresets.json  # presets: host, pc-release, pc-debug, pc-abi-skew
devenv.nix / devenv.yaml / .envrc  # dev shell (R11)
```

**Structure Decision**: The layout mirrors the constitution's layers:
- `loader/<platform>/` for each platform's bootstrap. Android and PS2 come later.
- One `core/` tree, split into `common/` (shared, host-testable) and `platform/<name>/`
  (backends).
- `include/gtasamf/` for the C boundary shared by both sides.
- `data/` for catalogs.

## Complexity Tracking

No constitution violations to justify.
