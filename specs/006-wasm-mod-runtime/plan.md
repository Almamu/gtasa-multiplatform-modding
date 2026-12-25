On retail every change is a hook at the start of a function the symbols file names, or a read or write of named data, and never a patch inside a function body (FR-023). The gang-war functions use a "replace" hook (the detour doesn't call the original), still at the function's start. # Implementation Plan: WebAssembly Mod Runtime and the First Modding API

**Branch**: `006-wasm-mod-runtime` | **Date**: 2026-12-24 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/006-wasm-mod-runtime/spec.md`

## Summary

The core gains an embedded WebAssembly runtime and runs mods from a mods folder. Mods call version
1.0 of gtasamf's host interface and never touch the game. The core answers each call through a
**game backend**: on retail PC from the symbols file, on sa_modern from a table of game functions
the game passes at start. The same `.wasm` therefore runs on both.

- **Engine**: WAMR 2.4.6 (Bytecode Alliance, Apache-2.0 with LLVM exception), vendored, classic
  interpreter with legacy exception handling (Lua needs it, R14): no JIT, no AOT, no WASI for mods. It builds with MSVC for 32-bit Windows and for every
  sa_modern target, and it has the two controls containment needs: a per-call instruction limit
  and an asynchronous terminate (R1, R2). The engine sits behind its own interface so a JIT can be added
  per platform later (R1).
- **The host interface** is defined once in `api/host-interface.json`. A CMake script generates
  the C guest header, the core's import table and the reference documentation from it; the outputs
  are committed and a test checks they match (R4).
- **A mod** is a folder `mods/<id>/` holding `mod.wasm`, `mod.ini` (name, author, version,
  description) and its own files. The targeted interface version is a custom section the guest
  header writes into the module, so it can't drift from what the mod was built against (R5).
- **The mod manager** checks, loads, orders, enables and disables mods immediately (FR-008), runs
  their callbacks on the game's main thread inside a trap boundary with instruction and memory
  limits, and cleans up everything a mod added (R2, R6).
- **The lifecycle on sa_modern** comes from two new embed calls at the places 004 hooks on retail
  (`gtasamf_embed_frame`, `gtasamf_embed_game_end`; `on_game_start` goes out on a game's first frame on
  both builds;
  contracts/embed-game.md "Lifecycle").
- **Game access** goes through `GameBackend`, one abstract C++ interface. Its PC implementation
  resolves symbols (`FindPlayerPed`, `CRadar::SetCoordBlip`, `CTheScripts::ScriptSpace`,
  `CStats::GetStatValue`, `CTagManager`, `CPickups::aPickUps`, `CStuntJumpManager`, `CTheZones`,
  `CGangWars`…). The gang-war policy replaces whole game functions by symbol, rewritten from the
  decomp, never mid-function patches. Its sa_modern implementation calls the `gtasamf_embed_game`
  table the game passes in the start call (R7, R8, contracts/embed-game.md).
- **The UI**: 005's mockup becomes the real Mods window. Each mod can have a page in gtasamf's
  window. The framework's debug menu is a built-in panel. Notifications are drawn by the core over
  the game. Mod textures are PNG files decoded by the core into RenderWare rasters through 005's
  `UiRwApi` (R9, R10).
- **Guest side**: v1's languages are C, C++ and Rust (compiled mods) and Lua and JavaScript (script
  mods; constitution v2.4.0, R13). Lua 5.5.1 and quickjs-ng 0.19.0 are built to `.wasm` with
  wasi-sdk and embedded in the core as **language runtimes**; each script mod runs in its own
  instance (R14). Bindings for all four languages are generated from the one definition (R15).
  There's a conformance mod per language, and the three simple-tier ports are written in C++
  (ExGangWars), Lua (Collectibles on Radar) and JavaScript (Achievements.SA).
  A script mod's scripts are packed into its `mod.wasm` by `gtasamf-pack` (custom sections, source
  not bytecode); loose scripts are read only in an explicit developer mode (R16).
- **Delivery**: core and host interface first, tested on the host against a fake game backend.
  Then the retail backend, then sa_modern's table (a separate sa_modern PR), then the ports.

## Technical Context

**Language/Version**: C++20 (core); C89-compatible C for `embed.h` additions; mods in C11/C++17
(freestanding, clang `wasm32-unknown-unknown`), Rust (`wasm32-unknown-unknown`), Lua 5.5 and
JavaScript (ES2023, quickjs-ng).

**Primary Dependencies**: **WAMR 2.4.6**, vendored in `third_party/wamr` (core, `iwasm` classic
interpreter with legacy exception handling and the platform layers for Windows, Linux and Darwin only). **stb_image** (public
domain), vendored, for PNG textures. **Lua 5.5.1** and **quickjs-ng 0.19.0** (MIT), vendored under `runtimes/`
and built to `.wasm` with **wasi-sdk**; the built runtimes are committed and embedded in the core
(R14). Existing: Dear ImGui (005), MinHook (004, retail).

**Storage**: plain files next to the session log: `gtasamf/mods.ini` (each mod's enabled state),
`gtasamf/mod-data/<id>/settings.ini` and `data.bin` (R6).

**Testing**:
- host tests: manifest and version checks, ordering, lifecycle, enable and disable, containment
  (trap, instruction limit, memory limit, invalid arguments), handles, settings and saved data, the
  debug menu model, the generator's drift check. All of this runs real `.wasm` test mods against a
  fake `GameBackend`;
- the embed harness: the game table through the embed API;
- `tests/pc`: the PC backend's detours where they can run without the game;
- in game: W1–W9 on the laptop, M1–M4 on sa_modern (quickstart.md).

**Target Platform**: retail PC 1.0 compact (ASI, x86 MSVC); sa_modern on every target (Windows
x86/x64, Linux x86/x64/aarch64, macOS arm64/x86_64).

**Project Type**: native runtime library (PC DLL and embedded core), a guest SDK, reference mods,
and an sa_modern change.

**Performance Goals**: 10 mods add ≤ 1 ms per frame on average (SC-002); loading 10 mods adds ≤ 1 s
to start (SC-006).

**Constraints**: no JIT (later Android and PS2 targets, R1); mods have no ambient system access
(no WASI); callbacks only on the main thread; every host call validates its arguments; the
loader↔core ABI is unchanged (the embed table travels in the embed host struct, as 005's RW table).

**Scale/Scope**: about 45 host functions and 6 events in v1.0 (contracts/host-interface-v1.md);
per-mod limits of 16 MiB linear memory, 64 blips, 1 page, 128 debug entries, 32 textures and
1 MiB saved data (data-model.md).

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Status | How |
|---|---|---|
| I. One API, every platform | ✅ | One `.wasm` per compiled mod, the same scripts per script mod (constitution v2.4.0); the host interface has no addresses, layouts or platform types; every function's semantics are build-independent, and per-build gaps are capabilities (III). |
| II. Strict layering | ✅ | The loader is unchanged; the runtime, mod manager and game backends live in the core; mods see only the host interface; the guest binding is generated from the single definition and adds nothing. |
| III. Platform isolation & capability | ✅ | All build knowledge is in `GameBackend` implementations (PC: symbols; sa_modern: the game table). A missing symbol or table entry makes that capability unavailable, which mods can query (`gtasamf_capability`). No fallback addresses. |
| IV. Hook safety & lifecycle | ✅ | Mods install no hooks. The core's new detours (gang wars, collectible and blip clean-up at game restart) go through 004's registry. Phases are declared per function. Faults are trapped, attributed, logged once, and the mod is disabled and cleaned up. |
| V. API stability | ✅ | Interface v1.0, semantic versioning; each mod declares its version in a custom section checked at load; every function and event documented with phases, threading and availability (generated reference). |
| VI. Verifiable on every target | ✅ | Host tests against a fake backend; conformance reference mods for C and C++ that run on the host harness and in game; verification procedures W1–W9 and M1–M4; the session log records load, validation and faults. |
| VII. WASM sandbox | ✅ | Only `.wasm` is loaded: compiled mods, and the language runtimes gtasamf ships, one instance per script mod with the same limits; no native interpreter; the runtimes' internal WASI subset is documented and unavailable to compiled mods (R14); opaque handles; every pointer and length into linear memory is bounds-checked; feature set: wasm32 MVP plus mutable-globals, sign-extension, bulk-memory, non-trapping float-to-int and multi-value; no threads, SIMD or WASI (contracts/mod-package.md); file access only to the mod's own folder and data through host functions. |
| VIII. Game-source changes as hooks | ✅ | sa_modern passes the game table at start (the start exception). Its gang-war policy calls are placed where retail's detours replace whole functions, so both match (contracts/embed-game.md). |

No violations; Complexity Tracking stays empty.

## Project Structure

### Documentation (this feature)

```text
specs/006-wasm-mod-runtime/
├── plan.md              # This file
├── research.md          # Phase 0: R1–R12
├── data-model.md        # Phase 1
├── quickstart.md        # Phase 1: W1–W9 (retail), M1–M4 (sa_modern)
├── contracts/
│   ├── host-interface-v1.md   # the mod-facing API (functions, events, errors, phases)
│   ├── mod-package.md         # the mod folder, mod.ini, the version section, state files
│   ├── embed-game.md          # sa_modern's game table (embed.h additions) + retail equivalents
│   └── log-format-delta.md    # MOD_* session-log events
└── tasks.md             # Phase 2 (/speckit-tasks)
```

### Source Code (repository root)

```text
api/
└── host-interface.json              # the single definition of host interface v1.0
cmake/
└── GenerateHostInterface.cmake      # JSON → guest header, core table, docs (+ drift check)
include/gtasamf/
├── embed.h                          # + gtasamf_embed_game table (V4 host struct field)
└── mod/gtasamf.h                    # generated guest header (C/C++)
sdk/
├── runtime/                         # freestanding guest runtime: malloc/free, mem*, str*, printf-lite
└── cmake/GtasamfMod.cmake           # builds a mod folder with clang --target=wasm32
core/common/mods/
├── runtime.{h,cpp}                  # WAMR wrapper: load, instantiate, call with limits, terminate
├── manifest.{h,cpp}                 # mod.ini + the version section; validation
├── mod_manager.{h,cpp}              # discovery, ordering, state, enable/disable, lifecycle dispatch
├── host_api.{h,cpp}                 # import implementations (argument checks → GameBackend)
├── host_api_table.inc               # generated
├── handles.{h,cpp}                  # opaque handle tables per mod
├── storage.{h,cpp}                  # mods.ini, settings.ini, data.bin (atomic writes)
├── game_backend.h                   # the build-independent game interface
└── fake_game_backend.{h,cpp}        # tests only
core/common/ui/
├── ui_mods_window.{h,cpp}           # replaces ui_mockup_mods: the real Mods window + mod pages
├── ui_debug_menu.{h,cpp}            # the framework's debug menu panel
└── ui_notifications.{h,cpp}         # on-screen notifications
core/platform/windows/
└── pc_game_backend.{h,cpp}          # GameBackend from the symbols file (+ gang-war detours)
core/common/ui/ui_embed.cpp          # + the sa_modern GameBackend over gtasamf_embed_game
third_party/
├── wamr/                            # WAMR 2.4.6 subset (README.md: version, commit, sha256)
└── stb/stb_image.h
runtimes/
├── lua/                             # Lua 5.5.1 + generated gtasamf_lua.c + loader → lua.wasm
├── js/                              # quickjs-ng 0.19.0 + generated gtasamf_js.c + loader → javascript.wasm
└── README.md                        # versions, wasi-sdk version, sha256 of the committed .wasm
sdk/rust/gtasamf/                    # generated Rust crate
sdk/pack/                            # gtasamf-pack: a folder of scripts → mod.wasm (C++, no deps)
mods/                                # reference mods (built to .wasm by the SDK)
├── conformance-c/ -cpp/ -rust/ -lua/ -js/   # every v1 function and event, one per language
├── test-faults/                     # invalid, wrong version, trap, loop, memory hog
├── exgangwars/ (C++)  collectibles-on-radar/ (Lua)  achievements/ (JavaScript)   # issue #11
tests/host/
└── test_mods_*.cpp                  # against the fake backend, with built test mods
```

**Structure Decision**: the runtime and the mod manager are common core code, compiled into both
the PC DLL and `gtasamf_embed`. The two game backends sit in the platform-specific places 005 used
(`pc_*` for the DLL, `ui_embed.cpp` for the embedded core). The guest SDK and reference mods are
new top-level directories, built with clang's `wasm32` target. The PC and embedded builds don't
need it; host tests use pre-built test modules when clang isn't available (R3).

## Complexity Tracking

None.
