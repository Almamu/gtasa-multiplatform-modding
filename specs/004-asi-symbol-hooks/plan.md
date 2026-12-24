# Implementation Plan: Entry Hooks from the Symbols File (ASI Deployments)

**Branch**: `004-asi-symbol-hooks` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/004-asi-symbol-hooks/spec.md`

## Summary

On the ASI path, after 003 loads the game's symbols, the core installs **before** hooks on the
game functions that mark three lifecycle phases, found by name:
- **game-init** → `CGame::Initialise`, **per-frame** → `CGame::Process`, **game-shutdown** →
  `CGame::Shutdown` and `CGame::ShutDownForRestart` (research R1).
- Hooks are made with **MinHook v1.3.4** (BSD-2, vendored): each target gets a typed C++ detour
  that calls the core's dispatcher, then the original through MinHook's trampoline (R2). MinHook
  relocates the overwritten instructions; the core first refuses a function someone already
  patched (leading `jmp`/`int3`) or one outside the exe's code, with no byte changed (R3).
- Hooks are written on the game's main thread during `start` and removed at `stop`, so no game
  thread can run a half-written instruction (R4).
- A central registry records every hook and is the only code allowed to change game memory (R5,
  Principle IV). The dispatcher logs each phase, counts and times calls, and contains faults (R6–R8).
- Unchanged: the ASI loader, the ABI, and the embedded core (no hooking code there).

## Technical Context

**Language/Version**: C++20 in the core (clang-cl / MSVC for the PC DLL); MinHook is C (built with the
same compilers, its own warning level).

**Primary Dependencies**: **MinHook v1.3.4** (TsudaKageyu/minhook, BSD-2-Clause), vendored as source
in `third_party/minhook` at that tag, PC DLL only. kernel32 (`QueryPerformanceCounter`; MinHook
uses `VirtualAlloc`, `VirtualProtect`, thread suspension). 003's symbol table; #6's asynchronous session
log for lines logged from hooks.

**Storage**: the session log only.

**Testing**: host tests (registry with a fake patcher, first-byte checks); `tests/pc` (Windows x86: the real
patcher on naked functions with the game's real prologues); in game H1–H7 on Windows 11 natively
(the laptop) and under wine.

**Target Platform**: PC retail 1.0 US (compact), `pc-win32-x86`, ASI path.

**Project Type**: Native runtime library (the PC core DLL).

**Performance Goals**: per-frame hook ≤ 100 µs average (SC-003); expected ~1 µs.

**Constraints**: no game thread may run a partly written target (R4); refusals change no byte;
only the registry's patcher writes game memory; installation inside `start` (may hold the loader
lock: no threads, no DLL loads).

**Scale/Scope**: ~400–500 lines of core code (patcher ~100, registry ~200, detours, dispatcher
and hook points ~150), plus MinHook vendored (~2k lines), ~500 lines of tests, docs.

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Rule | Status | Notes |
|------|--------|-------|
| I. One API, every platform | ✅ N/A | No host interface yet; the phases are what a later API will expose everywhere |
| II. Strict layering | ✅ | Core only; the loader is untouched. Hooks live in the core, as II requires |
| II. Single core codebase | ✅ | Registry in `core/common`; MinHook, the patcher and the PC's hook-point names in the PC backend |
| III. Platform isolation | ✅ | The PC's function names and x86 code knowledge stay in the PC backend (R5) |
| III. By symbolic name, from the address file | ✅ | Every target from a `found` 003 lookup; no hardcoded address (FR-004) |
| III. Missing symbol → capability unavailable | ✅ | Refused targets make their point `unavailable`/`partial`, logged (contract) |
| IV. Central registry; record, owner, removal | ✅ | The registry is the only writer (guard), records original bytes, removes all at stop (R5) |
| IV. Mods don't hook | ✅ | No mods; hooks are the core's |
| IV. Lifecycle phases documented | ✅ | game-init, per-frame, game-shutdown, with their functions and firing rules (contract) |
| IV. Defined thread/context | ✅ | Hooks fire on the game's main thread (R4), documented in the contract |
| IV. Failures contained | ✅ | Faults in a point's work are caught, logged, the point disabled, the game's function still runs (R7) |
| IV. Hooks removable; shutdown restores | ✅ | `remove_all` with read-back check (R5) |
| V. API stability | ✅ | ABI unchanged; no public API |
| VI. Verifiable | ✅ | Host + `tests/pc` + H1–H7; support matrix gains an "entry hooks" column only after H1–H7 |
| VII. WASM sandbox | ✅ N/A | No mods |
| VIII. Game-source changes as hooks | ✅ | Before hooks are VIII's "core runs before it" shape; sa_modern's equivalent would be a call at the same functions' start (not needed now) |
| Constraint: resource limits | ✅ | Per-frame cost measured and bounded (R8) |
| Constraint: dependencies vendored, pinned, licensed | ✅ | MinHook v1.3.4 source in `third_party/minhook` with its BSD-2 licence; PC DLL only (the embedded core's guard rejects it) |
| Workflow: branching | ✅ | `004-asi-symbol-hooks` from `main`; rebased after 003 merges |

**Post-design re-check (after Phase 1)**: all gates pass, no waivers. 001's blanket "no game memory
writes" guard is narrowed (not removed) to "only the registry's patcher", which is Principle IV's
rule; V10 (code section identical) now holds after `stop`, checked by `restored=yes`.

## Capability status per platform

| Product | Target | Entry hooks | Notes |
|---|---|---|---|
| PC retail 1.0 US (compact) | windows-x86 (ASI) | planned → supported after H1–H7 | needs symbols (003) |
| PC 1.0 without symbols | windows-x86 (ASI) | unavailable | every point refused, logged |
| sa_modern | every target | not applicable | the game calls the core |

## Project Structure

### Documentation (this feature)

```text
specs/004-asi-symbol-hooks/
├── plan.md, research.md (R1–R9), data-model.md, quickstart.md (H1–H7)
├── contracts/
│   ├── hook-registry.md      # hook points, operations, refusal reasons, guarantees
│   └── log-format-delta.md   # HOOK, PHASE, HOOK_FAULT, HOOK_REMOVED
├── checklists/requirements.md
└── tasks.md                  # /speckit-tasks
```

### Source Code (repository root)

```text
core/
├── common/
│   ├── hook_registry.cpp/.h     # NEW: points, targets, states; over a CodePatcher interface
│   └── core_start.cpp/.h        # + install after SYMBOLS, remove at stop (PC only)
└── platform/windows/
    ├── hook_patch_win32.cpp/.h  # NEW: the only caller of MinHook: create/enable/remove, read-back
    ├── hook_dispatch.cpp/.h     # NEW: the detours and the dispatcher (counts, timing, phase work, SEH/C++ guard)
    ├── pc_hook_points.cpp       # NEW: the three points and their linker names (R1)
    └── core_entry.cpp           # + Win32Services wires the registry
tests/host/test_hook_registry.cpp                         # NEW
tests/pc/hooks_win32_test.cpp                              # NEW (naked functions, real patcher)
third_party/minhook/            # NEW: MinHook v1.3.4 source (BSD-2), PC DLL only
cmake/CheckNoGameWrites.cmake  # MH_* and memory-protection calls only in hook_patch_win32.cpp
docs/verification/pc-hooks.md  # NEW: H1–H7
docs/support-matrix.md         # + entry hooks column
```

**Structure Decision**: the registry's bookkeeping is platform-neutral (`core/common`); everything
that knows Windows memory, MinHook or the PC's function names is in the PC backend. Only the
PC DLL's source list gets these files; the embedded core's guard rejects them.

## Complexity Tracking

No constitution violations to justify.
