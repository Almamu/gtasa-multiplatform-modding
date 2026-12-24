---
description: "Task list for 004-asi-symbol-hooks"
---

# Tasks: Entry Hooks from the Symbols File (ASI Deployments)

**Input**: Design documents from `/specs/004-asi-symbol-hooks/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md), [research.md](./research.md),
[data-model.md](./data-model.md), [contracts/](./contracts/), [quickstart.md](./quickstart.md)

**Tests**: Included. Spec FR-012 requires automated proof without the game; constitution
Principle VI requires it. Test tasks come before the code they cover and must fail until it exists.

**Organization**: by user story:
- US1 (P1): framework code runs before a game function's own code (the three phases);
- US2 (P2): a hook that can't be installed safely is skipped and reported;
- US3 (P3): every hook is removed cleanly when the framework stops.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: can run in parallel (different files, no dependency on an incomplete task)
- **[Story]**: the user story the task belongs to (US1, US2, US3)

## Conventions used by every task

- **ASI path only**: every new source is in the PC DLL's source list (`core/CMakeLists.txt`), never
  in `gtasamf_embed`; `cmake/CheckVariantSources.cmake` enforces it (T005).
- **Core code**: C++20. `core/common/` has no OS headers. MinHook, Windows memory and the PC's
  function names live only in `core/platform/windows/` (research R5).
- **Only `core/platform/windows/hook_patch_win32.cpp` may call MinHook (`MH_*`) or change memory
  protection** (`cmake/CheckNoGameWrites.cmake`, T006).
- **The loader and the ABI don't change** (no edit under `loader/` or `include/gtasamf/`).
- **Hook points and targets** are exactly those of [contracts/hook-registry.md](./contracts/hook-registry.md);
  log fields exactly those of [contracts/log-format-delta.md](./contracts/log-format-delta.md).
- Target states (data-model): "pending → installed | refused(reason) → removed | restore-failed";
  "A refused target's bytes are never changed".

---

## Phase 1: Setup (Shared Infrastructure)

- [X] T001 After PR #7 (003) merges, rebase `004-asi-symbol-hooks` on `main` so 003's symbol table
  (`core/common/symbol_table.h`, `CoreSession::lookup`) and #6's asynchronous session log are
  present; build the `host` preset to confirm.
- [X] T002 Vendor MinHook v1.3.4 in `third_party/minhook/` from the `v1.3.4` tag of
  TsudaKageyu/minhook: `include/MinHook.h`, `src/` (`buffer.c/.h`, `hook.c`, `trampoline.c/.h`,
  `hde/`), `LICENSE.txt` unchanged; add `third_party/minhook/README.md` recording the tag, the
  commit, the download date and that nothing was modified.
- [X] T003 In `core/CMakeLists.txt`, add a static library `gtasamf_minhook` (C, from
  `third_party/minhook/src`, x86 only, its own warnings off) built only when the PC DLL is; link it
  into `gtasamf-core`. Add the source list `GTASAMF_CORE_HOOKS` (`common/hook_registry.cpp`) to
  `gtasamf-core` and `gtasamf_core_common`, and `GTASAMF_CORE_HOOKS_WIN32`
  (`platform/windows/hook_patch_win32.cpp`, `platform/windows/hook_dispatch.cpp`,
  `platform/windows/pc_hook_points.cpp`) to `gtasamf-core` only; write them into `DLL_SOURCES`.
  Create the files as empty translation units with headers.
- [X] T004 [P] Register `tests/host/test_hook_registry.cpp` in `tests/host/CMakeLists.txt`, and
  `tests/pc/hooks_win32_test.cpp` (linking `gtasamf_minhook`) in `tests/pc/CMakeLists.txt`.

---

## Phase 2: Foundational (Blocking Prerequisites)

**⚠️ CRITICAL**: No user story work can begin until this phase is complete.

### Tests (write first, must fail)

- [X] T005 [P] Extend `cmake/CheckVariantSources.cmake`: fail if `EMBED_SOURCES` contains
  `hook_registry`, `hook_patch_win32`, `hook_dispatch`, `pc_hook_points` or anything under
  `third_party/minhook`.
- [X] T006 [P] Rework `cmake/CheckNoGameWrites.cmake`: under `core/` and `loader/`, fail on
  `VirtualProtect`, `VirtualProtectEx`, `WriteProcessMemory`, `FlushInstructionCache` or any `MH_`
  call in any file except `core/platform/windows/hook_patch_win32.cpp`; don't scan
  `third_party/`. Keep its usage line and test name (`no_game_memory_writes`).
- [X] T007 [P] Write `tests/host/test_hook_registry.cpp` against a fake `CodePatcher` (records
  calls, holds a fake memory of byte arrays) and a fake lookup, per contracts/hook-registry.md:
  - three points, four targets; all `found` → all `installed`, points `installed`;
  - lookup `missing`/`ambiguous`/`unavailable` → that target `refused(missing|ambiguous|symbols-unavailable)`, the patcher never called for it;
  - a target whose fake bytes start `E9`, `EB` or `CC` → `refused(already-patched <hex>)`, bytes unchanged;
  - outside the code range → `refused(outside-code)`;
  - the patcher reporting a MinHook error → `refused(minhook <status>)`;
  - a point with one of two targets refused → `partial`; all refused → `unavailable`;
  - a second point naming an already-targeted function → that target `refused(duplicate-target)`, the first unaffected;
  - every target records `owner` = `core/<point id>`;
  - `remove_all()` → `removed`, the fake memory equal to the original bytes; a read-back mismatch → `restore-failed`; a second `remove_all()` does nothing;
  - `fired(id)` counts per point and accumulates time; a disabled point counts but doesn't run its work.

### Implementation

- [X] T008 Implement `core/common/hook_registry.{h,cpp}`: `enum class HookPointId { GameInit, PerFrame, GameShutdown }`; `HookTarget` and `HookPoint` per data-model.md (including "owner | who installed it (Principle IV): `core/<point id>` in this feature"); a `CodePatcher` interface (`read(addr, n)`, `is_code(addr)`, `hook(addr, detour, &trampoline) → status`, `unhook(addr) → status`, `on_main_thread()`); `HookRegistry::install_all(lookup)`, `remove_all()`, `fired(id, micros)`, `disable(id)`, and per-target results for the log (reasons as contracts/hook-registry.md spells them). Refuse a target whose function is already a target of another point (`duplicate-target`). No exceptions for refusals.
- [X] T009 Add to `core/common/core_start.{h,cpp}` (not in `GTASAMF_EMBEDDED` builds): `PlatformServices::install_hooks(const SymbolTable&)` returning the per-target results (default: none) and `remove_hooks()` returning per-target removal results; in `CoreSession::start`, after the `SYMBOLS` line and before `STARTUP_OUTCOME`, call it (also when symbols are unavailable, so each target logs `refused reason=symbols-unavailable`) and log one `HOOK` line per target; `HOOK` and `HOOK_REMOVED` carry `owner=`; in `stop()`, before `SHUTDOWN`, call `remove_hooks()` and log one `HOOK_REMOVED` per target that was installed. Extend `tests/host/test_core_start.cpp` with the ordering and the `symbols-unavailable` case.

**Checkpoint**: host tests T005–T009 pass; the embedded build is unchanged.

---

## Phase 3: User Story 1 - Framework code runs before a game function's own code (Priority: P1) 🎯 MVP

**Goal**: the three phases' hooks installed on PC 1.0 and firing before the game's functions.

**Independent Test**: quickstart H1, H2.

### Tests for User Story 1 (write first, must fail)

- [X] T010 [P] [US1] Write `tests/pc/hooks_win32_test.cpp` (Windows x86 only): four `__declspec(naked)` functions whose first bytes are exactly the game's (`56 8b 74 24 08`, `83 ec 0c 53 56`, `56 57 b9 imm32`, `56 57 6a 00 e8 rel32`, research R3), each then doing something observable (return a value, write a global, call a helper); hook each through the real `hook_patch_win32` patcher with a test dispatcher; check the dispatcher ran before the function's own effect, the function's result and side effects are unchanged, and calling it 1000 times counts 1000.

### Implementation for User Story 1

- [X] T011 [US1] Implement `core/platform/windows/hook_patch_win32.{h,cpp}`, the only MinHook caller: `MH_Initialize` once; `hook()` = `MH_CreateHook` + `MH_EnableHook`; `unhook()` = `MH_DisableHook` + `MH_RemoveHook`; `read()` copies bytes (read only); `is_code()` checks the address is inside the main module's executable section (PE section flags); `on_main_thread()` compares the current thread with the game window's thread (`GetWindowThreadProcessId` of the process's top-level window, or the main thread id when no window exists yet); map every `MH_STATUS` to its name for `minhook <status>`; `MH_Uninitialize` after the last unhook.
- [X] T012 [US1] Implement `core/platform/windows/hook_dispatch.{h,cpp}`: the four typed detours of research R2 (`bool __cdecl` / `void __cdecl`, matching the decomp's `CGame::Initialise(const char*)`, `CGame::Process()`, `CGame::Shutdown()`, `CGame::ShutDownForRestart()`), each calling `dispatch(HookPointId)` then the original through its trampoline; `dispatch` times the call (`QueryPerformanceCounter`), calls `HookRegistry::fired`, and runs the point's work: log `PHASE: point=game-init` / `point=game-shutdown` each time, `PHASE: point=per-frame first` once (research R6). On each per-frame call also read `CTimer::m_FrameCounter` (looked up once as `?m_FrameCounter@CTimer@@2IA`) and keep its first and last values (research R8). Logging goes through the session log's asynchronous mode.
- [X] T013 [US1] Implement `core/platform/windows/pc_hook_points.cpp`: the three points and four linker names of contracts/hook-registry.md, each target paired with its detour and trampoline slot.
- [X] T014 [US1] Wire it in `core/platform/windows/core_entry.cpp` (`!GTASAMF_EMBEDDED`): `Win32Services::install_hooks` builds the registry over `hook_patch_win32` and the core's symbol table; `remove_hooks` calls `remove_all()`.
- [X] T015 [US1] Run quickstart H1 and H2 on the user's Windows 11 laptop (driver `C:\gtasa-test\sym3`, extended to start a new game and quit from the pause menu) and record them in `docs/verification/pc-hooks.md` (new).

**Checkpoint**: US1 works in game.

---

## Phase 4: User Story 2 - A hook that can't be installed safely is skipped and reported (Priority: P2)

**Goal**: every refusal leaves its bytes unchanged, is logged with its reason, and the game runs.

**Independent Test**: quickstart H3, H4, H6.

### Tests for User Story 2 (write first, must fail)

- [X] T016 [P] [US2] Extend `tests/pc/hooks_win32_test.cpp`: a naked function starting `E9 rel32` (as if another tool hooked it) and one starting `CC` → refused `already-patched`, bytes byte-identical; an address in `.data` → refused `outside-code`; a hook attempted from a second thread → refused `not-main-thread`.

### Implementation for User Story 2

- [X] T017 [US2] Make every refusal path in `core/common/hook_registry.cpp` and `core/platform/windows/hook_patch_win32.cpp` produce the contract's exact reason text and log level (WARN), and make a refused point's work never run.
- [X] T018 [US2] Contain faults in `core/platform/windows/hook_dispatch.cpp` (research R7): C++ `try/catch` and an SEH `__try` around the point's work; on a fault log `HOOK_FAULT: point=<id> fault=<…> action=disabled` once, disable the point, still call the original; a thread-local flag skips the work on re-entry. Extend `tests/pc/hooks_win32_test.cpp` with a dispatcher work that throws and one that faults: the original still runs and returns its value.
- [X] T019 [US2] Run quickstart H3 and H4 in game and record them in `docs/verification/pc-hooks.md`.

**Checkpoint**: US1 and US2 work.

---

## Phase 5: User Story 3 - Every hook is removed cleanly when the framework stops (Priority: P3)

**Goal**: at stop, every installed hook is removed and the bytes are checked against the originals.

**Independent Test**: quickstart H5; `tests/pc` removal checks.

### Tests for User Story 3 (write first, must fail)

- [X] T020 [P] [US3] Extend `tests/pc/hooks_win32_test.cpp`: after `remove_all()`, each test function's first 16 bytes equal those read before hooking, and calling it no longer runs the dispatcher.

### Implementation for User Story 3

- [X] T021 [US3] Implement removal in `core/common/hook_registry.cpp` and `core/platform/windows/hook_patch_win32.cpp`: unhook each installed target, read back and compare with the original bytes, report `restored=yes|no` (ERROR and `restore-failed` on a mismatch); idempotent; called from `CoreSession::stop()` (also at `DLL_PROCESS_DETACH`).
- [X] T022 [US3] Log per removed target `HOOK_REMOVED: point=… owner=… function=… calls=… avg_us=… max_us=… restored=…` (contracts/log-format-delta.md), with the per-frame average and maximum from the dispatcher's timing (research R8), and for per-frame `game_frames=<last − first + 1>` (or `unknown`).
- [X] T023 [US3] Run quickstart H5 in game and record it in `docs/verification/pc-hooks.md`.

**Checkpoint**: all three stories work.

---

## Phase 6: Polish & Cross-Cutting Concerns

- [X] T024 [P] Add the 004 delta pointer to `specs/001-pc-bootstrap/contracts/log-format.md` (next to 002's and 003's).
- [X] T025 [P] Add an "entry hooks" column to `docs/support-matrix.md` (PC 1.0 compact: supported once H1–H5 pass; sa_modern: not applicable).
- [X] T026 [P] README: under Layout, `third_party/minhook` (MinHook v1.3.4, BSD-2, PC core only); under Installing (PC), that the framework hooks the game's lifecycle functions when symbols are present.
- [X] T027 Run quickstart H7 (003's S1 and 001's V3 with this core) and record it in `docs/verification/pc-hooks.md` and `docs/verification/pc-symbols.md`.
- [X] T028 Build and test every preset (`host`, `embed-linux-x86_64`, `pc-release` or its MSVC equivalent on the laptop) and confirm CI's Windows x86 job runs `tests/pc` (`hooks_win32` and `symbols_win32`).

---

## Dependencies & Execution Order

### Phase dependencies

- **Setup**: T001 first (needs 003 merged); then T002 → T003; T004 after T003.
- **Foundational**: T005, T006, T007 in parallel; then T008 → T009.
- **US1**: T010 first; T011 → T012 → T013 → T014; T015 last (in game).
- **US2**: needs T011, T012. T016 → T017 → T018 → T019.
- **US3**: needs T011. T020 → T021 → T022 → T023.
- **Polish**: T024–T026 any time after Phase 2; T027, T028 last.

### User story dependencies

- US1 is the MVP. US2 and US3 extend its patcher and dispatcher.

## Parallel Opportunities

- Phase 2 tests: T005, T006, T007.
- Each story's test task ([P]) while the previous story's in-game run is pending.
- Polish: T024, T025, T026.

### Parallel example: Foundational

```text
T005 cmake/CheckVariantSources.cmake
T006 cmake/CheckNoGameWrites.cmake
T007 tests/host/test_hook_registry.cpp
```

## Implementation Strategy

### MVP first (US1 only)

1. Phases 1–2: MinHook vendored, the registry and its guards, host-tested.
2. Phase 3: the patcher, detours and hook points; H1–H2 in game.
3. Stop and validate: the three phases fire at the right moments and the game plays normally.

### Incremental delivery

1. US2: refusals and fault containment (H3, H4, H6).
2. US3: clean removal (H5).
3. Polish: docs, matrix, 003/001 regression (H7).

**In-game prerequisite** (T015, T019, T023, T027): the laptop's compact 1.0 setup from 003
(`C:\gtasa-test\sym3-game`), with the run driver extended to start a new game and quit while
playing.
