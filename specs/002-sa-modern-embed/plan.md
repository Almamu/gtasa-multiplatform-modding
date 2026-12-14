# Implementation Plan: Core Embedded in sa_modern (No ASI Loader)

**Branch**: `002-sa-modern-embed` | **Date**: 2026-12-14 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/002-sa-modern-embed/spec.md`

## Summary

Make the core embeddable, so that sa_modern runs the framework on all of its desktop targets
without an ASI loader:

- **One static library, `gtasamf_embed`**: the core's shared code, one platform backend
  (Windows or POSIX), and a small C++98 **embed glue**.
- **How sa_modern uses it**: sa_modern pins this repository as a submodule and links the library.
  It calls `gtasamf_embed_start()` near the top of `WinMain`/`main` and `gtasamf_embed_stop()` at
  exit.
- **The boundary**: the glue speaks the same loader↔core boundary as the ASI loader, extended
  append-only to ABI **1.1** with the entrypoint kind, the host's declared identity and a UTF-8
  log path.
- **Identification**: the embedded core identifies the game from the declared identity, not by
  hash. It uses no addresses and never hooks the game: in sa_modern, the game calls the core.
- **Windows mixed installs**: the game exports a marker that tells a 1.1 ASI loader to stand
  aside and record `DUPLICATE`.
- **Core layout**: the core is split into `core_start` (shared) plus `platform/windows` and
  `platform/posix` backends.
- **Testing**: CI builds every target with native runners (MSVC for Windows), and an embed harness
  runs the embedded path on each one without game files.
- **Retail PC**: unchanged (001 verification still passes).

## Technical Context

**Language/Version**:
- Core: C++20 (MSVC 19.29+, clang 14+, Apple clang 14+, clang-cl 21).
- Entrypoint code (`loader/embed`, `loader/win32`, `loader/pc`, `loader/common`): the C++98
  loader baseline, with no exceptions and no RTTI.
- Public headers (`boundary.h`, `embed.h`): C89/C++98.

**Primary Dependencies**:
- None at run time beyond the C/C++ runtime and the OS: kernel32 on Windows, libc and libstdc++
  or libc++ on POSIX.
- Build: CMake ≥ 3.25 and Ninja, plus the 001 toolchains (VC7 under wine, clang-cl and xwin).
- Tests: doctest.

**Storage**: the session log.
- Windows: `<exe dir>\gtasamf\logs`, falling back to `%LOCALAPPDATA%`.
- Linux and macOS: `<sa_modern user dir>/gtasamf/logs`.

**Testing**:
- Host unit tests: new `declared_build`, `target` and `core_start` sequencing tests with a fake
  `PlatformServices`.
- The embed harness on all 7 targets in CI.
- The cl 13.00 and C++98 dialect checks extended to the glue.
- The 001 V1–V10 procedure (retail regression).
- The new in-game procedure E1–E8 on sa_modern.

**Target Platform**: sa_modern on:
- Windows x86 and x64;
- Linux i386, x86-64 and aarch64;
- macOS arm64 and x86_64.

Retail PC 1.0 (x86) through the ASI loader stays as in 001.

**Project Type**: Native runtime library (a static library for hosts, plus the 001 DLL), with an
entrypoint, a harness and host tests.

**Performance Goals**: Embedded start-up under 50 ms (SC-004). There's no hashing, so a few ms is
expected.

**Constraints**:
- Must never stop sa_modern from starting or running (FR-010).
- No addresses, hooks or memory patching in the embedded core (FR-008).
- Glue ≤ 500 lines (SC-006).
- No allocation crosses the boundary.
- The core must build inside sa_modern's build with sa_modern's compilers (FR-015).

**Scale/Scope**:
- About 300–400 lines of new glue, and about 400 lines moved or added in the core (the
  `core_start` split and the POSIX backend).
- A few lines in the ASI loader.
- The harness, CI jobs and docs.
- The sa_modern change is a separate PR in sa_modern, about 40 lines plus the submodule.

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Rule | Status | Notes |
|------|--------|-------|
| I. One API, Every Platform | ✅ N/A | No host interface yet. Embedding broadens the platforms the same core reaches |
| II. Strict layering | ✅ | The glue only bootstraps: log path, duplicate, handshake, start/stop (R7). Identification lives in the core |
| II. Single core codebase | ✅ | sa_modern builds this repo's core source from a pinned submodule (R1). The ASI DLL and every embedded build share `core/common` (R11) |
| III. Platform isolation | ✅ | Windows and POSIX differences live in `core/platform/{windows,posix}` and `loader/{win32,embed}` |
| III. Detect build, refuse unknown | ✅ | Declared-identity classification, with refusal reasons (R4) |
| III. Generated address files | ✅ N/A | The embedded core uses no game addresses at all (R5, spec FR-008). The ASI path uses none yet |
| IV. Hook safety & lifecycle | ✅ | No hooks. Explicit start/stop plus an idempotent `atexit` stop (R6). Faults contained: SEH and C++ on Windows, C++ on POSIX, with the POSIX limit documented (R10) |
| V. API stability | ✅ | ABI 1.0 → 1.1, append-only. `embed.h` is versioned by `struct_size` and the ABI (contracts) |
| VI. Verifiable | ✅ | Harness on all targets in CI. Manual E1–E8. Unverified targets are listed as such (R13) |
| VII. WASM sandbox | ✅ N/A | No mods |
| Constraint: loader baseline | ✅ | The glue is C++98 with no exceptions, and is compile-checked with cl 13.00 and `-std=c++98 -pedantic` (R7) |
| Constraint: modern core + documented toolchains | ✅ | C++20, with the minimum compilers documented (R12) |
| Constraint: C ABI boundary | ✅ | C structs only, and UTF-8 or UTF-16 strings owned by the caller during `start` |
| Constraint: support matrix | ✅ | sa_modern is listed per target, separately from retail (FR-019) |
| Workflow: branching | ✅ | `002-sa-modern-embed` from `main`. The sa_modern PR is on its own branch in sa_modern |

**Post-design re-check (after Phase 1)**: all gates pass. Two points are design choices, not
waivers:
- POSIX contains C++ exceptions only (R10). Signals belong to sa_modern's crash handler.
- A pre-1.1 ASI loader can still win against the embedded core on Windows (R8, documented). The
  001 loader was never released.

## Capability status per platform

This feature delivers only the **bootstrap** capability: start, identify, log, stop. There are no
hooks, host interface or mods yet.

| Product | Target | Bootstrap | Notes |
|---------|--------|-----------|-------|
| PC retail 1.0 US (compact) | windows-x86 (ASI) | supported (001) | must still pass V1–V10 (E8) |
| sa_modern | windows-x86, windows-x64 | planned, verified under wine | E1–E7 under wine (T051, T052, T042) |
| sa_modern | linux-i386, linux-x86_64 | planned, verified natively | E1–E7 (T033, T037) |
| sa_modern | linux-aarch64 | planned, built and harness-tested in CI | "built, not verified" until run on arm64 hardware |
| sa_modern | macos-arm64, macos-x86_64 | planned, built and harness-tested in CI | "built, not verified" until run on a Mac |

Other capabilities (address-based hooks, game→core calls, the host interface) are
unavailable on every target in this feature.

## Project Structure

### Documentation (this feature)

```text
specs/002-sa-modern-embed/
├── plan.md              # This file
├── research.md          # Phase 0: decisions R1–R13
├── data-model.md        # Phase 1
├── quickstart.md        # Phase 1: builds, harness, in-game procedure E1–E8
├── contracts/
│   ├── loader-core-abi-1.1.md   # delta to 001's loader-core-abi.md
│   ├── embed-api.md             # what a host (sa_modern) calls
│   └── log-format-delta.md      # new fields/events on top of 001's log-format.md
├── checklists/requirements.md
└── tasks.md             # Phase 2 (/speckit-tasks)
```

### Source Code (repository root)

```text
include/gtasamf/
├── types.h
├── boundary.h             # ABI 1.1: entrypoint, host identity, log_path_utf8
└── embed.h                # NEW: host-facing embed API (C)

loader/common/             # unchanged: log_line, abi_compat, log_rotation (C++98)
loader/win32/              # NEW: moved from loader/pc: UTF-16 log append, paths, duplicate mutex
loader/pc/                 # ASI loader: uses loader/win32; 1.1: embedded-host marker check (R8)
loader/embed/              # NEW, C++98: the embed glue
├── embed.cpp              # start/stop sequence, pending DUPLICATE note, atexit
├── embed_target.h         # target name from compiler macros
├── embed_win32.cpp        # log path + mutex (loader/win32), exported note function
└── embed_posix.cpp        # log path under user_dir, stdio append, mkdir/rename

core/
├── CMakeLists.txt         # targets: gtasamf_core_common, gtasamf-core (DLL), gtasamf_embed (static)
├── common/
│   ├── core_start.cpp/.h      # NEW: shared start/stop/log sequence over PlatformServices
│   ├── declared_build.cpp/.h  # NEW: declared-identity classification (pure)
│   ├── startup_decision_catalog.cpp  # NEW: BuildMatch overload, split out (DLL only)
│   ├── target.h               # NEW: compile-time target name
│   └── … (001 files unchanged)
└── platform/
    ├── windows/           # renamed from pc/: log_sink_win32, guard_seh, exe_fingerprint (ASI), dllmain (DLL)
    └── posix/             # NEW: log_sink_posix, guard_cpp

tests/host/                # + test_declared_build, test_target, test_core_start
tests/embed/               # NEW: harness.cpp (+ Windows note-DLL), CTest registration
cmake/
├── toolchains/clang-cl-x86_64-windows.cmake   # NEW
├── CheckNoGameWrites.cmake                    # + embed/posix sources, POSIX banned APIs
└── CheckLoaderSize.cmake                      # + loader/embed ≤ 500 lines
CMakePresets.json          # + embed-* presets (one per local target)
.github/workflows/ci.yml   # + embed-linux, embed-linux-arm, embed-macos, embed-windows
docs/
├── embedding.md           # NEW: how a host embeds gtasamf (sa_modern as the example)
├── support-matrix.md      # + sa_modern rows per target
└── verification/sa-modern-embed.md   # NEW: E1–E8 results
```

**Structure Decision**:
- **Entrypoints**: `loader/embed/` is a new entrypoint beside `loader/pc/`, and `loader/win32/`
  holds what both share on Windows.
- **Core backends**: `core/platform/pc` becomes `core/platform/windows`, because it now serves x64
  sa_modern too. A `posix` sibling covers Linux and macOS.
- **Build targets**: `gtasamf_embed` is the only build target hosts depend on.

## Complexity Tracking

No constitution violations to justify.
