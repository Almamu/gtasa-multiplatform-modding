# Research: Entry Hooks from the Symbols File (ASI Deployments)

Decisions for [plan.md](./plan.md). Reference: gtasa-windows-matching at the `symbols` release's
revision `ea41f44e7` (its `src/Game/Core/Game.cpp`, `Main.cpp`, `win/osw.cpp`), and the retail
compact 1.0 exe (`23343eaa…`).

## R1. Which game functions back each phase

**Decision**:

| Phase | Function (linker name, address in 1.0 compact) | Called from |
|---|---|---|
| game-init | `CGame::Initialise(const char*)` — `?Initialise@CGame@@SA_NPBD@Z`, `0x53bc80` | `InitialiseGame` / `TheGame` (`Main.cpp`), when a game is started or loaded from the menu |
| per-frame | `CGame::Process()` — `?Process@CGame@@SAXXZ`, `0x53bee0` | `Idle` (`Main.cpp:924`), once per frame of play |
| game-shutdown | `CGame::Shutdown()` — `?Shutdown@CGame@@SA_NXZ`, `0x53c900` | `osw.cpp:3574`, quitting the game while playing |
| game-shutdown | `CGame::ShutDownForRestart()` — `?ShutDownForRestart@CGame@@SAXXZ`, `0x53c550` | `osw.cpp:3550/3562`, a game torn down to start or load another |

game-shutdown has two targets: a played game ends through exactly one of them (quit, or
restart/load). A hook point may therefore have several targets; it fires once per call of any.

**Rationale**: these are the game's own lifecycle entry points, each called only from the main
thread's game loop (R4). `CGame::Process` is the gameplay update; the front end (menu) is
`FrontendIdle` and isn't a "frame of the game's update".

**Alternatives**: `Idle` for per-frame (also runs rendering; Process is the update);
`CGame::FinalShutdown` (process exit only, after a game may already be gone); `GameInit`/
`InitialiseRenderWare` (run before the `dinput8` ASI loader loads the core: never reached).

## R2. How a before hook works: MinHook (user's choice, 2026-12-23)

**Decision**: hooks are made with **MinHook v1.3.4** (BSD-2-Clause, TsudaKageyu/minhook), vendored
as source in `third_party/minhook` at that tag, built into the PC core DLL only. Each target gets a
small C++ detour with the target's own signature (from the decomp), which calls the core's
dispatcher and then the original through MinHook's trampoline:

```cpp
bool __cdecl Initialise_detour(const char* dat) { dispatch(Point::GameInit); return g_Initialise(dat); }
void __cdecl Process_detour()                    { dispatch(Point::PerFrame); g_Process(); }
bool __cdecl Shutdown_detour()                   { dispatch(Point::GameShutdown); return g_Shutdown(); }
void __cdecl ShutDownForRestart_detour()         { dispatch(Point::GameShutdown); g_ShutDownForRestart(); }
```

The game's function then runs with its original arguments and returns its own result (FR-002).
The four signatures are static `CGame` members (`cdecl`, research R1); each detour's signature is
checked against the decomp's declaration in review.

**Rationale**: MinHook relocates the overwritten instructions itself (its HDE32 decoder, including
`call rel32`, which `ShutDownForRestart`'s 9-byte start needs), places trampolines within reach,
and suspends the process's other threads while it writes. It is small plain C with no
dependencies, builds with MSVC and clang-cl, and is the long-standing choice for 32-bit game
modding. Typed detours are simpler than a register-saving generated stub.

**Alternatives** (user chose MinHook): our own x86 relocator and stub (the first plan: more code
to write and audit); Microsoft Detours (MIT, larger, last tagged release 2018); safetyhook
(BSL-1.0, mid-function hooks, but C++23 and Zydis); PolyHook 2 (heavier).

## R3. Our checks before MinHook touches a target

**Decision**: MinHook decides what it can relocate (`MH_CreateHook` fails with
`MH_ERROR_UNSUPPORTED_FUNCTION` otherwise). Before calling it, the core itself refuses:
- a target whose first byte is `E9`/`EB` (`jmp`) or `CC` (`int3`): another tool already patched
  it (spec edge case), and MinHook would hook on top of it;
- a target outside the exe's executable section (`.text`).

**Rationale**: the four targets start with `56 8b 74 24 08`, `83 ec 0c 53 56`, `56 57 b9 imm32`
and `56 57 6a 00 e8 rel32` (read from the retail compact exe): all ordinary, all within what
HDE32 decodes. The "already patched" rule is ours (MinHook would happily chain).

## R4. Installing and removing without racing the game

**Decision**: hooks are created and enabled inside the core's `start`, removed in `stop`; every
target is a function only the game's main thread calls (R1).
- With the `dinput8.dll` ASI loader, `start` runs on the game's main thread, so no target is
  executing while it's written; MinHook also suspends the other threads during `MH_EnableHook`
  (`CreateToolhelp32Snapshot`/`SuspendThread`: no DLL loads, allowed under the loader lock).
- `stop` (at `DLL_PROCESS_DETACH`) disables and removes them (`MH_DisableHook`, `MH_RemoveHook`),
  then `MH_Uninitialize`.
- If `start` isn't on the thread that owns the game window (another ASI loader), nothing is hooked
  and the log says why (`not-main-thread`).

## R5. The registry (Principle IV)

**Decision**: `core/common/hook_registry.{h,cpp}` keeps the hook points and per-run state,
platform-neutral and host-tested, over a `CodePatcher` interface. The Windows implementation
(`core/platform/windows/hook_patch_win32.cpp`) is the only code that calls MinHook or otherwise
changes game memory. `cmake/CheckNoGameWrites.cmake` fails if `MH_*` calls or memory-protection
APIs appear anywhere else under `core/` or `loader/` (SC-005); `third_party/minhook` is the vetted
exception. The registry records, per target: address, original bytes (read before hooking, for the
read-back check at removal), state, calls, time spent.

## R6. What the framework does at each phase (this feature)

**Decision**: the dispatcher counts calls and time per hook point, and logs:
- `PHASE: game-init` and `PHASE: game-shutdown` each time they fire (rare);
- per-frame: nothing per frame; the first call logs `PHASE: per-frame first`, and the count and
  average cost are logged when the hooks are removed.

Logging from a hook goes through the session log's asynchronous mode (#6, ABI 1.2), so the game's
thread never waits on the disk.

**Rationale**: proves each hook fires at the right moment without slowing a frame (SC-003), and
gives later features (events for mods) the exact places to attach.

## R7. Faults and re-entry inside a hook

**Decision**: the dispatcher runs the phase's work inside `try/catch` and an SEH `__try`; a fault
is logged once per hook point (`HOOK_FAULT`), that point's work is disabled for the rest of the
session, and the detour still calls the game's function (FR-009). A thread-local flag skips
the work if the dispatcher is re-entered on the same thread (a hooked function called from the
framework's own code).

## R8. Measuring the per-frame cost (SC-003)

**Decision**: the dispatcher times each per-frame call with `QueryPerformanceCounter` and reports
the average and maximum at removal (`HOOK_REMOVED … avg_us= max_us=`). For SC-001 it also reads
the game's frame counter `CTimer::m_FrameCounter` (`?m_FrameCounter@CTimer@@2IA`, looked up in the
symbols; `CTimer::Update` increments it once per frame, just before `CGame::Process`) on each
per-frame call, keeping the first and last values: `game_frames` = last − first + 1 (a counter
that can't be found leaves `game_frames=unknown`). **Corrected 2026-12-24 (first in-game run)**:
`m_FrameCounter` counts every `CTimer::Update`, which `FrontendIdle` (menus),
`CGame::InitialiseWhenRestarting` and a loading path in `player.cpp` call too, not only `Idle`
before `CGame::Process`; the first run counted 362 calls over 366 ticks (the pause menu and the
quit). So per-frame's calls can't exceed `game_frames` and must be ≥ 98% of it (SC-001), not equal. SC-003 passes when the
average is ≤ 100 µs (it should be ~1 µs).

## R9. Testing without the game

**Decision**:
- **Host** (any OS): the registry's states with a fake patcher (lookup refusals, the "already
  patched" and outside-code checks, removal restoring, read-back mismatch), and the
  first-byte check against the four real starts (R3).
- **Windows x86 process** (`tests/pc`, MSVC in CI, MSVC on the laptop or MinGW/wine locally):
  functions with the game's four real first-byte sequences (written as naked functions), hooked
  through the real patcher and MinHook: the dispatcher runs first, the result is unchanged, a
  `jmp`-first function is refused with its bytes unchanged, removal restores the bytes exactly.
- **In game**: quickstart H1–H7.
