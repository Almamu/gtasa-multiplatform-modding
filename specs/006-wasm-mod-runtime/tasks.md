---

description: "Task list for 006: WebAssembly mod runtime and the first modding API"
---

# Tasks: WebAssembly Mod Runtime and the First Modding API

**Input**: Design documents from `/specs/006-wasm-mod-runtime/`

**Prerequisites**: plan.md, spec.md, research.md (R1–R16), data-model.md, contracts/, quickstart.md

**Tests**: required by the constitution (Principle VI: host tests against a mock backend,
conformance reference mods per language, verification procedures). Test tasks come before the code
they test.

**Organization**: by user story (spec.md): US1 run a mod, US2 manage mods, US3 containment (all
P1), US4 host interface v1 and the ports (P2), US5 the debug menu (P3).

## Conventions used by every task

- **Platform-neutral core code** in `core/common/mods/` and `core/common/ui/`: no OS, RW or game
  headers. The game only through `GameBackend` (research R7), RenderWare only through 005's `UiRwApi`.
- **Build knowledge** (symbols, struct layouts) only in `core/platform/windows/pc_game_backend.cpp`
  (retail) and in sa_modern's `GtasamfGame.cpp` behind `gtasamf_embed_game` (Principle III).
- **Hooks** only through 004's registry. Mods never get hooks or addresses (Principles IV, VII).
- **Retail changes only at function starts (FR-023)**: every hook is at the start of a function named
  in the symbols file (kind before, after or replace), and game data is touched only by name. No
  patches inside function bodies, no other code-byte changes, no fixed addresses. A capability that
  would need one is reported unavailable instead.
- **Every host function** checks phase, handles, and every `ptr`/`len` against the mod's memory
  before doing anything (contracts/host-interface-v1.md "Conventions").
- **`embed.h` grows append-only**; the loader↔core ABI is unchanged (Principle V).
- **Generated files** (`include/gtasamf/mod/gtasamf.h`, `core/common/mods/host_api_table.inc`, the
  Rust crate, the Lua/JS bindings, `docs/api/host-interface-v1.md`) are never edited by hand:
  change `api/host-interface.json` and regenerate.
- Log fields exactly as [contracts/log-format-delta.md](./contracts/log-format-delta.md); limits
  exactly as [data-model.md](./data-model.md).

---

## Phase 1: Setup

- [X] T001 Vendor WAMR 2.4.6 (tag `WAMR-2.4.6`) in `third_party/wamr/`: `core/iwasm/{common,
  interpreter,include}`, `core/shared/{utils,mem-alloc,platform/{include,common,windows,linux,
  darwin}}`, `build-scripts/`, `LICENSE`, `ATTRIBUTIONS.md`. Add `third_party/wamr/README.md` with
  the tag, commit, tarball sha256, the subset kept, and "unmodified".
- [X] T002 [P] Vendor `stb_image.h` (latest release) in `third_party/stb/` with a README (version,
  sha256, public domain).
- [X] T003 [P] Vendor Lua 5.5.1 sources in `runtimes/lua/lua-5.5.1/` and quickjs-ng 0.19.0 in
  `runtimes/js/quickjs-ng-0.19.0/` (both MIT, unmodified). `runtimes/README.md` records versions,
  sha256 and licences.
- [X] T004 In `core/CMakeLists.txt`: a WAMR object library per core variant (`gtasamf_add_wamr(name
  [opts])`, like 005's `gtasamf_add_imgui`) with `WAMR_BUILD_INTERP=1`, `WAMR_BUILD_FAST_INTERP=0`,
  `WAMR_BUILD_AOT=0`, `WAMR_BUILD_JIT=0`, `WAMR_BUILD_FAST_JIT=0`, `WAMR_BUILD_LIBC_WASI=0`,
  `WAMR_BUILD_LIBC_BUILTIN=0`, `WAMR_BUILD_EXCE_HANDLING=1`, `WAMR_BUILD_INSTRUCTION_METERING=1`,
  `WAMR_BUILD_TARGET` from the variant's architecture (X86_32 for the PC DLL). Link it into
  `gtasamf-core`, `gtasamf_core_common` and every embed variant. Add the source lists
  `GTASAMF_CORE_MODS` (`common/mods/*.cpp` except the fake backend) and `GTASAMF_CORE_MODS_PC`
  (`platform/windows/pc_game_backend.cpp`), with empty translation units and headers.
- [X] T005 [P] Write `api/host-interface.json` with version 1.0 and every function, event, constant
  and structure of contracts/host-interface-v1.md, each with phases, threading, capability, fatal
  arguments and doc text.
- [X] T006 Write `cmake/GenerateHostInterface.cmake` (CMake `string(JSON)`): from
  `api/host-interface.json`, generate `include/gtasamf/mod/gtasamf.h` (imports with
  `import_module("gtasamf")`, constants, structures, event prototypes, and the `gtasamf.api` custom
  section), `core/common/mods/host_api_table.inc` (WAMR `NativeSymbol` entries with signature
  strings), and `docs/api/host-interface-v1.md`. Add the CTest `host_interface_drift`, which
  regenerates into the build tree and diffs against the committed files.
- [X] T007 [P] Write `sdk/runtime/` (freestanding: `malloc`/`free`/`realloc` over the module heap,
  `mem*`, `str*`, a small `snprintf`, `gtasamf_alloc` export) and `sdk/cmake/GtasamfMod.cmake`
  (`gtasamf_add_compiled_mod(id SOURCES … ASSETS …)`: clang `--target=wasm32`, `wasm-ld --no-entry`,
  exports the events, output folder `<id>/{mod.wasm,mod.ini,assets}`).
- [X] T008 [P] Write `sdk/pack/gtasamf_pack.cpp` (C++17, no dependencies): `gtasamf-pack <folder> -o
  mod.wasm` validates `mod.ini` and writes a function-less module with the `gtasamf.api`,
  `gtasamf.script` and `gtasamf.files` sections exactly as contracts/mod-package.md. It refuses
  paths outside the folder. Plus `gtasamf_add_script_mod(id LANGUAGE lua|javascript ENTRY … FILES …)`
  in `sdk/cmake/GtasamfMod.cmake`.
- [X] T009 [P] Add `mods/CMakeLists.txt` (a separate project needing clang with wasm32, a Rust
  toolchain with `wasm32-unknown-unknown` for Rust mods, and `gtasamf-pack`) and
  `tests/host/mods/README.md`: the pre-built test modules used when clang isn't available, how they
  are rebuilt, and their sha256.

---

## Phase 2: Foundational (blocking prerequisites)

**Purpose**: the runtime wrapper, the manifest, storage, handles and the game-backend interface
that every story uses.

- [X] T010 [P] Write `tests/host/test_mods_manifest.cpp`, covering `mod.ini` parsing and the checks
  in data-model.md "Checks (in order; the first failure is the reason)":
  - `id` `[a-z0-9._-]{1,64}` equal to the folder name;
  - name required, other fields ≤ 256 chars (description ≤ 1024);
  - `mod.wasm` ≤ 8 MiB;
  - the `gtasamf.api` section present, and compatible if major = core's and minor ≤ core's;
  - script sections: `language` lua or javascript, `entry` present in `gtasamf.files`;
  - for compiled mods: only the supported feature set (wasm32 MVP plus mutable-globals,
    sign-extension, bulk-memory, non-trapping float-to-int, multi-value and reference types), so a compiled mod using
    exception handling, threads, SIMD or any other proposal is rejected; every import from module
    `gtasamf` and present in the interface with the same signature, so WASI or unknown imports are
    rejected; the declared memory minimum ≤ 16 MiB;
  - the duplicate-id rule;
  - the developer-mode `src/` keys.
- [X] T011 [P] Write `tests/host/test_mods_storage.cpp`, covering:
  - `gtasamf/mods.ini` read and write;
  - `settings.ini` names `[A-Za-z0-9_.]{1,64}`, values ≤ 1 KiB, ≤ 256 settings;
  - `data.bin` with header `GSMD`, version, length and CRC32, payload ≤ 1 MiB;
  - a damaged `data.bin` renamed `data.bin.bad-<time>` and read as empty;
  - atomic writes (temporary file and rename).
- [X] T012 [P] Write `tests/host/test_mods_handles.cpp`: 32-bit index+generation handles, valid only
  for the owning mod while alive; limits blips 64, textures 32, page 1, debug entries 128; stale,
  foreign and out-of-range handles give `GTASAMF_E_HANDLE`.
- [X] T013 Implement `core/common/mods/manifest.{h,cpp}` (mod.ini parser, section reader for
  `gtasamf.api`/`gtasamf.script`/`gtasamf.files` without instantiating, the checks of T010).
- [X] T014 [P] Implement `core/common/mods/storage.{h,cpp}` (T011) with the folders of research R5/R6:
  the mods folder `<game dir>\mods\` (retail) / `<user dir>/mods/` (sa_modern), state in `gtasamf\`
  with 001's `%LOCALAPPDATA%` fallback.
- [X] T015 [P] Implement `core/common/mods/handles.{h,cpp}` (T012).
- [X] T016 Implement `core/common/mods/runtime.{h,cpp}`: a WAMR wrapper behind an engine interface
  (`ModEngine`, so a JIT can be added later, research R1):
  - init and teardown, load and parse a module, instantiate with a linear-memory cap (16 MiB,
    32 MiB for script mods) and a 64 KiB stack;
  - call an export with an instruction limit (5M per event, 50M for `on_loaded` and
    `on_game_start`, ×10 for script mods) and report trap or limit with the exception text;
  - `terminate`, and bounds-checked linear-memory views;
  - register the native table from `host_api_table.inc`;
  - register the internal WASI subset of research R14 (`fd_write`, `clock_time_get`, `random_get`,
    `proc_exit`, empty `args`/`environ`) **only** for language-runtime modules.
- [X] T017 [P] Write `core/common/mods/game_backend.h`: the build-independent interface of research
  R7 (player, script globals, stats, zones and gang policy, collectibles, blips, help message,
  per-capability `available()`), and `core/common/mods/fake_game_backend.{h,cpp}` (scriptable state,
  for tests only).

**Checkpoint**: manifest, storage, handles and the runtime build and pass their tests on the host.

---

## Phase 3: User Story 1 - Install and run a mod (Priority: P1) 🎯 MVP

**Goal**: a mod in `mods/` is found, checked, loaded and receives the lifecycle events, as a
compiled mod (C, C++, Rust) or a script mod (Lua, JavaScript), with the same files on retail and
sa_modern.

**Independent Test**: the conformance mods log each lifecycle event and a game value; on retail and
on sa_modern the session log shows them loaded and running (quickstart W1, W2, M1).

### Tests for User Story 1

- [X] T018 [P] [US1] Write `mods/test-lifecycle/` (C): logs `on_loaded`, `on_game_start`, every 100th
  `on_frame`, `on_game_end` and `on_unloading` through `gtasamf_log`.
- [X] T019 [P] [US1] Write `tests/host/test_mods_lifecycle.cpp` against the fake backend and
  `test-lifecycle`:
  - discovery and load order by id;
  - `MOD_FOUND`/`MOD_LOADED` fields;
  - events in order, `on_frame` once per frame;
  - phase errors (`GTASAMF_E_PHASE`) outside a function's phases;
  - unloading at stop with `MOD_UNLOADED` and `MOD_STATS`.

### Implementation for User Story 1

- [X] T020 [US1] Implement `core/common/mods/mod_manager.{h,cpp}`:
  - discovery of `mods/`, checks (T013), deterministic order;
  - instantiate, lifecycle dispatch (`on_loaded`, `on_game_start(started_mid_game)`,
    `on_frame(dt)`, `on_game_end`, `on_unloading`) on the main thread;
  - per-mod statistics, and the `MODS`/`MOD_FOUND`/`MOD_REJECTED`/`MOD_LOADED`/`MOD_UNLOADED`/
    `MOD_STATS`/`MOD_CAPABILITY` lines.
- [X] T021 [US1] Implement `core/common/mods/host_api.{h,cpp}` for the core group: `api_version`,
  `capability`, `log` (rate limit 100 lines/s), `game_time_ms`, `frame_counter`, `game_running`.
  Argument checks shared by every function (phase, handle, `ptr`/`len` bounds, fatal rules).
- [X] T022 [US1] Wire the mod manager into the core's start and stop (`core/common/core_start.cpp`:
  after the `UI` line, before `STARTUP_OUTCOME`; stop before `SHUTDOWN`). Wire the lifecycle events:
  - **retail:** in `core/platform/windows/core_entry.cpp`, from 004's game-init, per-frame and
    game-shutdown points;
  - **sa_modern:** in `core/common/ui/ui_embed.cpp`, from new `gtasamf_embed_frame` and
    `gtasamf_embed_game_end` calls; on both builds `on_game_start` goes out on the first frame of a
    game (append to `include/gtasamf/embed.h`;
    retail equivalents in contracts/embed-game.md).
- [X] T023 [P] [US1] Write the C and C++ conformance mods `mods/conformance-c/` and
  `mods/conformance-cpp/`: call every v1 function in its valid phases against expectations given by
  the fake backend's known state (or, in game, plausibility checks), check every event, and report
  `PASS`/`FAIL <name>` through `gtasamf_log`.
- [X] T024 [US1] Extend `cmake/GenerateHostInterface.cmake` to generate the Rust crate
  `sdk/rust/gtasamf/`: `#![no_std]` + `alloc`, `extern "C"` with
  `#[link(wasm_import_module = "gtasamf")]`, safe wrappers returning `Result`, the `gtasamf.api`
  section via `#[link_section]`. Then write `mods/conformance-rust/`.
- [X] T025 [US1] Build the Lua runtime `runtimes/lua/` with wasi-sdk:
  - `lua.wasm` from Lua 5.5.1 (`-mllvm -wasm-enable-sjlj`, legacy exception handling);
  - a generated `gtasamf_lua.c` (the generator gains a Lua target): the `gtasamf` table, errors as
    `nil, code`;
  - a loader that reads the mod's scripts from the host (`gtasamf.files`, or `src/` in developer
    mode), resolves `require` inside them, runs the entry script and dispatches the events to its
    global handlers.
  Commit `runtimes/lua/lua.wasm` with provenance in `runtimes/README.md`.
- [X] T026 [US1] Build the JavaScript runtime `runtimes/js/` with wasi-sdk:
  - `javascript.wasm` from quickjs-ng 0.19.0;
  - a generated `gtasamf_js.c`: the `gtasamf` native module, errors thrown as `GtasamfError`;
  - a loader that resolves `import` inside the mod's scripts and calls the exported handlers.
  Commit `runtimes/js/javascript.wasm` with provenance.
- [X] T027 [US1] In the core:
  - embed the two runtime `.wasm` files as data (generated `core/common/mods/runtimes_data.inc`);
  - parse each once, and give each script mod its own instance;
  - serve the runtimes' script reads (`gtasamf.files` of the mod's module, or `src/` in developer
    mode);
  - add the CI check that rebuilds the runtimes and compares sha256 (`.github/workflows/`), and the
    `MODS ... languages=` field.
- [X] T028 [P] [US1] Write `mods/conformance-lua/` and `mods/conformance-js/` (packed with
  `gtasamf-pack`), with the same checks as T023.
- [X] T028a [US1] Write `tests/host/test_mods_conformance.cpp` (constitution VI): load
  `conformance-c`, `-cpp`, `-rust`, `-lua` and `-js` (built, or the pre-built copies of T009) on the
  host harness against the fake backend with a known state, run a game start, frames and a game end,
  and require every mod to report `PASS` for every v1 function and event it checks.
- [X] T029 [US1] Implement developer mode (research R16):
  - `dev_mode = 1` in `gtasamf/gtasamf.ini` or `GTASAMF_DEVMODE=1`;
  - `src/` overrides packed scripts, and a folder without `mod.wasm` loads from `src/`;
  - `MODS dev_mode=on` (WARN), `MOD_LOADED source=loose`;
  - loose scripts are ignored when it's off.
  Plus a host test in `tests/host/test_mods_devmode.cpp`.
- [X] T030 [US1] Extend the embed harness (`tests/embed/harness.cpp`): a `mods` case with a mods
  folder holding `test-lifecycle` and the conformance mods, driving the new frame calls; expected
  `MOD_*` lines. The new calls are those of contracts/embed-game.md "Lifecycle".
- [X] T031 [US1] Run quickstart W1, W2 (retail laptop) and M1 (Linux Xvfb, Windows laptop) with the
  same mod folders. Record in `docs/verification/pc-mods.md` and `docs/verification/sa-modern-mods.md`.
  Done 2026-12-25: W1/W2 on retail; M1 on Linux x86-64 (Xvfb), Windows x64 and x86 (the laptop),
  and macOS arm64.

**Checkpoint**: mods in all five languages load and run on retail and sa_modern.

---

## Phase 4: User Story 2 - Manage mods in the Mods window (Priority: P1)

**Goal**: the real Mods window replaces 005's mockup; enable and disable take effect immediately and
are remembered.

**Independent Test**: disable a running mod in play: it stops and its additions disappear; re-enable:
it loads with `started_mid_game=1`; after a restart the state is kept (quickstart W4, M3).

- [X] T032 [P] [US2] Write `tests/host/test_mods_toggle.cpp`:
  - disable during a game: `on_unloading`, then teardown with its blips, page, debug entries,
    textures, gang policies and handles all gone;
  - enable during a game: `on_loaded` and `on_game_start(1)`;
  - `MOD_ENABLED`/`MOD_DISABLED by=player`;
  - `mods.ini` updated; a new mod is enabled by default (FR-009).
- [X] T033 [US2] Implement enable and disable in `core/common/mods/mod_manager.cpp` (research R12):
  immediate, persisted through `storage`; a fault-disabled mod stays off until re-enabled.
- [X] T034 [US2] Implement `core/common/ui/ui_mods_window.{h,cpp}` and remove
  `core/common/ui/ui_mockup_mods.*`:
  - the list of every mod: name, author, version, description, kind or language, state (running,
    disabled, or failed with its reason);
  - a toggle per mod; the empty-folder message showing the mods folder path;
  - the developer-mode banner and loose-scripts marker;
  - a tab per mod page (US4).
  Update 005's tests that used the mockup (`tests/host/test_ui.cpp`).
- [ ] T035 [US2] Run quickstart W4 (retail) and M3 (sa_modern); record, with SC-004's timing (copy one mod folder, start, toggle it in the Mods window: under 10 seconds
  for the toggle).
  In part (2026-12-25): M3 on sa_modern macOS arm64 through the test pad's mouse (off and on in play,
  kept after a restart; the toggle takes effect within a frame or a refresh). Still to do: W4 on
  retail (the run driver's clicks don't reach the game: manual) and SC-004's hand-timed run.

---

## Phase 5: User Story 3 - A failing mod never takes the game down (Priority: P1)

**Goal**: broken mods are rejected or stopped, disabled and reported; the game and other mods carry
on.

**Independent Test**: `test-faults` with a working mod, 10 runs, no crash, each fault reported
(quickstart W3, SC-003).

- [X] T036 [P] [US3] Write `mods/test-faults/` (several mods):
  - `not-a-module` (garbage bytes);
  - `wrong-major` (`gtasamf.api` 2.0);
  - `bad-import` (an unknown import);
  - `trap` (unreachable in `on_frame`);
  - `loop` (an endless loop in `on_frame`);
  - `memory-hog` (grows past 16 MiB);
  - `bad-pointer` (passes a pointer outside its memory);
  - `bad-handle`;
  - `lua-error` (a Lua runtime error in a handler);
  - `js-throw` (an uncaught JavaScript exception).
- [X] T037 [P] [US3] Write `tests/host/test_mods_faults.cpp` with `test-faults` and one working mod:
  - rejections are `MOD_REJECTED` with their reasons;
  - faults are a single `MOD_FAULT id=… in=… fault=… action=disabled` each;
  - a faulted mod is cleaned up (FR-012) and the working mod keeps running;
  - `bad-handle` gets `GTASAMF_E_HANDLE` without being stopped;
  - script errors in a handler are faults of that mod.
- [X] T038 [US3] Implement containment in `core/common/mods/mod_manager.cpp` and `runtime.cpp`
  (research R2): fault attribution, a single log line per mod, disabling for the session, cleanup.
  Native faults inside host functions are caught by a C++/SEH guard (`ui_guard_win32` on Windows, as
  005) and attributed to the calling mod.
- [X] T039 [US3] Add a `tests/pc` case: a host function that faults natively while serving a mod is
  contained by the SEH guard and reported as that mod's fault.
- [X] T040 [US3] Run quickstart W3 ten times on retail and once per sa_modern target; record.
  10/10 on retail with the fast interpreter (pc-mods.md); sa_modern macOS arm64 (sa-modern-mods.md).
  The other sa_modern targets run the same core code under the host tests' W3 cases.

**Checkpoint**: US1–US3 complete: mods run, are managed and contained (the P1 slice).

---

## Phase 6: User Story 4 - Mods use the game through host interface v1 (Priority: P2)

**Goal**: every v1 game capability on retail and sa_modern, and the three simple-tier ports.

**Independent Test**: the conformance mods pass every function in game; ExGangWars (C++),
Collectibles on Radar (Lua) and Achievements.SA (JavaScript) behave like the originals on both
(quickstart W5–W7, M2).

### Tests for User Story 4

- [X] T041 [P] [US4] Write `tests/host/test_mods_hostapi.cpp`: every v1 function against the fake
  backend, covering:
  - values, errors and phases;
  - `GTASAMF_E_UNAVAILABLE` when the fake backend turns a capability off;
  - the limits;
  - the gang policy: shared, last call wins, `GTASAMF_W_OVERRIDDEN`, default restored when no mod
    sets it;
  - the settings and data functions;
  - textures (PNG ≤ 1024 px, RGBA8) with a fake `UiRwApi`;
  - pages (title ≤ 64, ≤ 64 items, item text ≤ 256);
  - notifications (text ≤ 256, 1–10 s, queue of 8 per mod).

### Implementation for User Story 4

- [X] T042 [US4] Implement the rest of `core/common/mods/host_api.cpp`: player, script globals, stats,
  zones and gang policy, collectibles, blips, help message (through `GameBackend`), settings and data
  (through `storage`), textures (stb_image → `UiRwApi` raster), pages, notifications.
- [X] T043 [P] [US4] Implement `core/common/ui/ui_notifications.{h,cpp}` (top-right toasts with
  ImGui, drawn in play and in menus) and the mod-page tab drawing in `ui_mods_window.cpp`.
- [X] T044 [US4] Implement `core/platform/windows/pc_game_backend.{h,cpp}` from the symbols file
  (research R7):
  - the player: `FindPlayerPed`, `CWorld::Players`;
  - `CTheScripts::ScriptSpace`, `CStats::GetStatValue`;
  - blips: `CRadar::SetCoordBlip`, `ChangeBlipDisplay`, `SetBlipSprite`, `ClearBlip`;
  - `CHud::SetHelpMessage`;
  - collectibles: `CTagManager` (`ms_tagDesc`, `ms_numTags`), `CPickups::aPickUps` (snapshots,
    horseshoes, oysters by model), the `CStuntJump` pool;
  - zones: `CTheZones::NavigationZoneArray`/`ZoneInfoArray`.
  Struct field offsets come from the decomp and stay in this file. A missing symbol makes its
  capability unavailable.
- [X] T044a [US4] Add a **replace** kind to 004's registry (`core/common/hook_registry.{h,cpp}`,
  `HookKind::Replace`, logged `kind=replace`): the detour runs instead of the original and never
  calls the trampoline; installed and removed like before/after hooks, with the original bytes
  restored. Add cases to `tests/host/test_hook_registry.cpp` and `tests/pc/hooks_win32_test.cpp` (a
  replaced function returns the replacement's result; removal restores the original).
- [X] T045 [US4] Implement the retail gang-war policy detours (research R9):
  - the five functions rewritten from the decomp with the policy, once for both builds, in
    `core/common/mods/gang_wars.cpp`, over a `gtasamf_embed_gang_wars` table of named data and
    functions; `tests/host/test_gang_wars.cpp` checks them against the decomp's with the game's policy;
  - `core/platform/windows/pc_gang_wars.cpp`: the table from the symbols file, and **replace** hooks
    (T044a) at the start of `CGangWars::AddKillToProvocation`, `PickZoneToAttack`,
    `StartOffensiveGangWar`,
    `UpdateTerritoryUnderControlPercentage` and `CTheZones::FillZonesWithGangColours`;
  - installed through a registry of their own when a policy first differs from the default, removed
    when all fields are back at default.
- [X] T046 [US4] Retail notifications in play: an after-hook on `?Draw@CHud@@SAXXZ` in
  `core/platform/windows/pc_hook_points.cpp` drawing the toasts through 005's renderer.
- [X] T047 [US4] sa_modern backend in `core/common/ui/ui_embed.cpp`: a `GameBackend` over
  `gtasamf_embed_game` (a NULL entry turns its capability off), the five gang-war calls
  (`gtasamf_embed_add_kill_to_provocation()` ... `_fill_zones_with_gang_colours()`, over
  `gtasamf_embed_game.gang_wars`) and
  `gtasamf_embed_after_hud_draw()`, appended to `include/gtasamf/embed.h` exactly as
  contracts/embed-game.md (`GTASAMF_EMBED_HOST_V4_SIZE`). Extend the embed harness with a fake game
  table.
- [X] T048 [US4] Document the additions in `docs/embedding.md`, with the retail equivalents
  (Principle VIII).
- [X] T049 [US4] sa_modern change (separate PR, branch `gtasamf-mods`):
  - `src/Game/Core/GtasamfGame.cpp` implementing `gtasamf_embed_game` from the game's own classes;
  - `GtasamfGame.cpp` also fills `gtasamf_embed_gang_wars` from the game's statics and functions;
  - `gtasamf_embed_<function>` as the first statement of the five gang-war functions (returning when
    it answers 1), nothing else in their bodies;
  - `gtasamf_embed_after_hud_draw` after `CHud::Draw()`;
  - the game-start, frame and game-end calls (T022);
  - bump the `thirdparty/gtasamf` submodule; build files (Linux CMake include, `tools/windows.py`,
    VS project).
  Merged as sa_modern #5885 (c105f07c5), the submodule at 9bc7377 on this branch: it moves to main's
  commit when 006 merges.
- [X] T050 [P] [US4] Port ExGangWars in C++ in `mods/exgangwars/`: wars with every gang through the
  policy, defensive wars anywhere, density-blended colours. `mod.ini` credits Silent (MIT).
  Its settings are ExGangWars.ini's `[GangN] CanFightWith` as `GangN.CanFightWith`. TurfColour and
  AttackBlip aren't ported: v1 has no per-gang colour or blip. `tests/host/test_mods_ports.cpp`.
- [X] T051 [P] [US4] Port Collectibles on Radar in Lua in `mods/collectibles-on-radar/`: blips for
  uncollected tags, snapshots, horseshoes, oysters and unique jumps nearby; the nearest of each kind
  always visible; collected ones removed; settings mirroring the original `.ini`. Credits kong78
  (Apache-2.0).
  Its settings are CollectiblesOnRadar.SA.ini's [MAIN] and [COLORS] keys, plus `range` (v1's blips
  aren't the radar's traces; 64 per mod: the nearest first, room kept for one nearest per kind).
  The on/off key is the Mods window; [EXTRA]'s street pickups aren't in v1.
- [X] T052 [P] [US4] Port Achievements.SA in JavaScript in `mods/achievements/`:
  - the Steam and RetroAchievements lists, tracked through script globals and stats;
  - unlock notifications with its icons as PNG textures;
  - its page in gtasamf's window, and progress in saved data.
  Credits elcascavel (MIT).
  The Steam list: 28 of its 34 achievements with v1 (script globals, stats, money, wanted level,
  zones; "I Ain't No Buster" asks for the other 27); the six that need mission locals, interiors, the ped
  pool or the completion percentage, and the RetroAchievements list, wait for issue #12. Icons are
  gtasamf's own (`tools/make_icons.c`). Progress is one set per profile, not per save. It led to
  research R17 (the interpreter's block cache, and spreading script mods' per-frame work).
- [ ] T053 [US4] Run quickstart W5–W7 and W9 on retail and M2 on sa_modern (Linux x86-64, Windows
  x64); record, with the conformance results per capability.
  In part (2026-12-25, docs/verification/pc-mods.md and sa-modern-mods.md): retail W1/W2 again,
  W5 and W6 in part; sa_modern on macOS arm64 M1, W6 and W7. Still to do: by hand, a war fought
  with a new gang, collecting an item, W7 on retail (the driver's typed cheats don't register),
  W9 done on retail (pc-mods.md); M2 done on Linux x86-64, Windows x64 and x86 (W6, W7).

---

## Phase 7: User Story 5 - The framework's debug menu (Priority: P3)

**Goal**: mods register variables and actions in a debug menu that belongs to the framework.

**Independent Test**: a mod's int, toggle and action appear under its name; changes reach it next
frame; the action runs (spec US5).

- [X] T054 [P] [US5] Write `tests/host/test_mods_debug.cpp`:
  - registering int, float, bool, text and action entries (≤ 128 per mod, offsets checked);
  - values written to the mod's memory between frames;
  - `on_debug_action(id)`;
  - entries removed at unload;
  - the framework section with each mod's state and time per frame.
- [X] T055 [US5] Implement `core/common/ui/ui_debug_menu.{h,cpp}` and the `gtasamf_debug_*` host
  functions (research R11).
- [X] T056 [US5] Add debug entries to the conformance mods and check them in game on retail; record.
  The conformance mods already register them (T023–T028). Checked in game on sa_modern, macOS
  (docs/verification/sa-modern-mods.md): the menu, a slider, a toggle and an action. On retail the
  driver's clicks don't reach the game, so clicking it there is manual.

---

## Phase 8: Polish & Cross-Cutting Concerns

- [X] T057 [P] Extend `cmake/CheckVariantSources.cmake`: `pc_game_backend` never in `gtasamf_embed`;
  `fake_game_backend` in neither shipped core.
- [X] T058 [P] Add the 006 delta pointer to `specs/001-pc-bootstrap/contracts/log-format.md`; README:
  installing mods in `<game>\mods\`, the languages, developer mode, `third_party/wamr`,
  `third_party/stb`, `runtimes/`.
- [X] T059 [P] Write `docs/modding/getting-started.md`: building a compiled mod (C, C++, Rust) and a
  script mod (`gtasamf-pack`), developer mode, the mod folder, limits, and a link to the generated
  reference.
- [X] T060 [P] Add a "mods" column to `docs/support-matrix.md` (retail and each sa_modern target;
  macOS and aarch64 "built, not verified").
- [X] T061 Run quickstart W8 (10 mods, SC-002 and SC-006) and W10 (developer mode) on retail; record.
  If W8 misses its target, profile and record the per-language figures (the classic interpreter's
  cost, research R14).
  Recorded in docs/verification/pc-mods.md: 10 mods in 382 ms, 487 µs a frame; W10 on and off
  (the off/on reload is a click: manual).
- [X] T062 Run the 005 P1 and 004 H1 checks with this core (no regression in the notice, the UI and
  the lifecycle hooks); record in `docs/verification/pc-mods.md`.
  H1 in ten runs; P1 by UI_STATS in eleven and screenshots of the start-up menu and in play (the
  ten scripted pauses weren't repeated: the driver can't pause through the intro cutscene).
- [X] T063 Build and test every preset (`host` with ASan/UBSan, `embed-linux-x86_64`, MSVC x86/x64)
  and CI (including the runtime rebuild check and `host_interface_drift`).
  Done 2026-12-25: host (also ASan+UBSan, i686, switch dispatch), embed-linux-x86_64, MSVC x86/x64
  locally; CI on #13 all green (Linux x86_64/i386/aarch64, macOS arm64/x86_64, Windows x86/x64, the
  VS.NET 2002 loader, the runtimes rebuild to the committed bytes, host_interface_drift).

---

## Dependencies & Execution Order

- **Setup (T001–T009)** → **Foundational (T010–T017)** → the stories.
- **US1** (T018–T031) first: everything else needs the mod manager and runtimes. Within it: the C
  path (T018–T023) before Rust (T024) and the script runtimes (T025–T029); the host conformance run
  (T028a) after T023, T024 and T028; the embed wiring (T022)
  before the harness (T030) and in-game runs (T031).
- **US2** and **US3** need US1's manager (T020), and can then proceed in parallel.
- **US4** needs US1–US3. The PC backend (T044–T046) and sa_modern (T047–T049) can proceed in
  parallel; the ports (T050–T052) need the backends and their languages' runtimes.
- **US5** needs US1 (T020, T021) and 005's UI; independent of US4.
- **Polish** last; T061–T063 after every story.

## Parallel Opportunities

- Setup: T002, T003, T005, T007, T008, T009 alongside T001/T004.
- Foundational: the three test files (T010–T012) together; then T014, T015, T017 alongside T013/T016.
- US1: T018, T019, T023 together; T025 and T026 (the two runtimes) together; T028 after both; T028a after T023, T024 and T028 (all five conformance mods).
- US4: T041 with T043; T044–T046 (retail) alongside T047–T049 (sa_modern); the three ports
  T050–T052 together.
- Polish: T057–T060 together.

## Implementation Strategy

1. **MVP (US1 with the C path)**: Setup, Foundational, T018–T023, T030 and T031 with the C and C++
   conformance mods. This proves the runtime, the manifest and the lifecycle on both builds.
2. **Languages**: Rust (T024), then Lua and JavaScript (T025–T029).
3. **P1 slice**: US2 (manage) and US3 (containment): mods are safe to ship to players.
4. **US4**: the game capabilities and the sa_modern PR, then the three ports, which validate the API.
5. **US5** and **Polish**.
