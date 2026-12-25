# Research: WebAssembly Mod Runtime and the First Modding API

## R1. The WebAssembly engine

**Decision**: **WAMR** (WebAssembly Micro Runtime, Bytecode Alliance) **2.4.6** (2026-11-17),
Apache-2.0 with LLVM exception, vendored in `third_party/wamr` as a source subset. Build options:
the classic interpreter (`WAMR_BUILD_INTERP=1`, `WAMR_BUILD_FAST_INTERP=0`,
`WAMR_BUILD_EXCE_HANDLING=1`: Lua's errors need exception handling, which WAMR has only in the
classic interpreter; see R14), `WAMR_BUILD_AOT=0`,
`WAMR_BUILD_JIT=0`, `WAMR_BUILD_LIBC_WASI=0`, `WAMR_BUILD_LIBC_BUILTIN=0`), instruction metering on
(`WAMR_BUILD_INSTRUCTION_METERING=1`), and platform layers `windows`, `linux` and `darwin` only.

**Rationale**:
- **Builds everywhere we need**: WAMR's build scripts list `X86_32`, `X86_64`, `AARCH64` and
  others as targets, and it has a Windows platform layer (`core/shared/platform/windows`) built
  with MSVC, so 32-bit Windows (retail) works along with every sa_modern target. Its target list
  also includes ARM, MIPS and RISC-V for the later Android and PS2 work.
- **No JIT needed**: WAMR's interpreters (fast and classic; v1 uses the classic one, R14) are fully
  portable (no executable memory), which consoles
  and some mobile platforms forbid anyway. Mods in v1 do little per frame (SC-002 budget), so an
  interpreter fits.
- **Containment controls**: `wasm_runtime_set_instruction_count_limit(exec_env, n)` ends execution
  when the count is reached. Both the classic and the fast interpreter implement the metering.
  `wasm_runtime_terminate(module_inst)` makes an instance fail as if it trapped, from another
  thread. Traps come back as an exception string (`wasm_runtime_get_exception`).
- **Native imports** are registered per module name with signatures
  (`wasm_runtime_register_natives_raw`: one 64-bit slot per argument, so no per-architecture
  `invokeNative` assembly is needed on x86, x64 or arm64), which the generator can emit as a table (R4).
- **Active**: last release 2026-11, pushed daily, about 6,300 stars.

**JIT, decided 2026-12-24 (revisit later)**: the interpreter for v1, with the engine behind its own
interface in the core, so a JIT can be turned on per platform later without changing mods (a `.wasm`
is portable whatever runs it; a JIT only changes speed). Findings that keep the JIT out of v1:
WAMR's Fast JIT generates x86-64 code only (`core/iwasm/fast-jit/cg/x86-64`), so retail's 32-bit
x86 can't use it; the LLVM JIT links all of LLVM into the core; neither JIT implements instruction
metering (a JIT needs a watchdog thread calling `wasm_runtime_terminate` instead); and some later
targets forbid generating code at run time. Candidates when it is revisited: Fast JIT on the 64-bit
sa_modern builds (with the watchdog), or compiling each mod in advance on first run and caching it
(AOT with WAMR's LLVM-based compiler), measured against the per-mod times the session log reports.

**Alternatives**:
- **wasm3**: tiny and portable, but in "minimal maintenance" (no release since 2021) and with no
  built-in way to stop a running loop.
- **wasmi, tinywasm** (Rust): good interpreters, but they would add a Rust toolchain to every core
  build, including MSVC x86 and later PS2.
- **Wasmtime, Wasmer**: JIT runtimes; heavy, and no JIT is allowed on some targets.

## R2. Containment: time, memory, traps

**Decision**:
- **Time**: each callback (and each host-initiated call into a mod) runs with an instruction limit:
  5,000,000 for per-frame callbacks and 50,000,000 for `loaded`. Reaching it is a fault. The core
  also measures each call's time for the statistics (FR-022).
- **Memory**: each mod's linear memory is capped at 16 MiB (256 pages) at instantiation; the
  WAMR stack is 64 KiB per mod. A module that declares a larger minimum is rejected at load time.
- **Traps** (unreachable, out-of-bounds, division by zero, stack overflow, instruction limit):
  caught by WAMR. The core logs `MOD_FAULT` once and disables the mod for the session, removing its
  blips, page, debug entries and textures and closing its handles. The game and other mods
  continue.
- **Invalid arguments** from a mod (a bad handle, a pointer or length out of the mod's memory, a
  string without its terminator in range) return a defined error code, except where the contract
  marks them fatal (a pointer outside linear memory): those terminate the mod as a fault.
- **Native faults inside the core** while serving a mod (shouldn't happen, but host functions touch
  game memory) are caught by the same C++/SEH guard as 004's dispatcher and 005's panels, and
  attributed to the mod whose call it was.

**Rationale**: instruction metering is deterministic and needs no watchdog thread. The thread-safety
rules stay simple (Principle IV: callbacks on the main thread only). The numbers allow about 1 ms of
interpreted work per mod per frame on the reference laptop, with plenty of margin for `loaded`.

**Alternatives**: a watchdog thread calling `wasm_runtime_terminate` after a deadline (kept in
reserve for host functions that block, which v1 doesn't have); wall-clock limits only
(non-deterministic across machines).

## R3. Guest toolchain and the binding

**Decision**:
- Mods are built with **clang/LLVM for `wasm32-unknown-unknown`**, linked with `wasm-ld
  --no-entry`, exporting their callbacks, importing the host functions from module `"gtasamf"`.
- **The C/C++ binding**: the generated header `include/gtasamf/mod/gtasamf.h` (imports with
  `import_module`/`import_name` attributes, constants, event signatures, and the version custom
  section, R5), plus `sdk/runtime`: a freestanding runtime with `malloc`/`free` over the module's
  heap, `mem*`, `str*` and a small `snprintf`. No WASI, no libc++. C++ mods use
  `-fno-exceptions -fno-rtti` and the freestanding headers.
- **Reference types** are in the feature set (amended during implementation, T024): Rust links its
  `compiler_builtins` pre-built with them even under fat LTO and `target-cpu=mvp`, and clang ≥ 19
  enables them by default. WAMR's classic interpreter supports them (`WASM_ENABLE_REF_TYPES=1`), at
  no cost to mods that don't use them. The alternative, nightly `-Zbuild-std` for every Rust mod, was
  rejected.
- `sdk/cmake/GtasamfMod.cmake` builds a mod folder (`mod.wasm`, `mod.ini`, assets) from sources.
  The repository's CMake builds the reference mods when a wasm-capable clang is found; otherwise
  the host tests use pre-built test modules checked in under `tests/host/mods/` (small, rebuilt by
  a CI job that has clang).

**Rationale**: clang ships the wasm32 target everywhere (nix, Homebrew, MSVC's clang, official LLVM
builds). A freestanding runtime keeps mods small and free of WASI imports the host doesn't offer
(Principle VII: no ambient access).

**Alternatives**: wasi-sdk with wasi-libc (needs the WASI imports, or stubs that would pretend
there's a file system); Emscripten (JavaScript glue, not suited); Rust and AssemblyScript (welcome
later as guest languages, but the constitution's minimum is C/C++).

## R4. The single host-interface definition

**Decision**: `api/host-interface.json` lists the interface version, types, constants (error
codes, icons, gangs, collectible kinds, capabilities), functions (name, parameters with WASM types
and meaning, result, valid phases, threading, fatal argument rules, capability, doc text) and events
(name, arguments, phases). `cmake/GenerateHostInterface.cmake`, using CMake's built-in JSON parser
(`string(JSON)`, CMake ≥ 3.19), generates:
- `include/gtasamf/mod/gtasamf.h`: the guest header;
- `core/common/mods/host_api_table.inc`: the core's native-symbol table, with WAMR signature strings
  pointing to `host_api.cpp` implementations;
- `docs/api/host-interface-v1.md`: the reference (Principle V).

The outputs are committed. A CTest regenerates them into the build tree and fails if they differ
(the same pattern as 002's variant check).

**Rationale**: the constitution asks for one machine-readable definition with generated bindings
(II). CMake is already required everywhere, including the laptop's MSVC builds, so no Python or
other tool is added.

**Alternatives**: WIT and the component model (WAMR doesn't support components; overkill for a C
ABI); witx (deprecated); hand-written headers (forbidden unless kept in sync, II).

## R5. The mod package

**Decision**: a mod is a folder `mods/<id>/` with:
- `mod.wasm`: the module;
- `mod.ini`: `id`, `name`, `author`, `version`, `description`, optional `homepage`;
- `assets/` (optional): its own files, readable by the mod through host functions only.

The targeted host-interface version is **not** in `mod.ini`. The guest header writes it into a
custom section `gtasamf.api` (`"1.0"`) via clang's `.custom_section.` section attribute, so the
version is exactly the header the mod was compiled with. The core reads it before instantiating:
compatible means the same major and a minor ≤ the core's.

`id`: lowercase letters, digits, `-`, `_`, `.`, 1–64 characters, and it must match the folder name.
Two folders can't share an id. The mods folder is `<game dir>\mods\` on retail and `<user dir>/mods/` on
sa_modern (user decision 2026-12-24: where players look, not inside gtasamf's folder). gtasamf only
reads it, so it needs no fallback; gtasamf's own files (`gtasamf\mods.ini`, `gtasamf\mod-data\`) keep
001's fallback to `%LOCALAPPDATA%\gtasamf\` when the game folder isn't writable.

**Rationale**: one folder per mod is what players already know from Mod Loader. A text `mod.ini`
can be edited and read without tools. The version in the binary is authoritative (Principle V).

## R6. State, settings and saved data

**Decision**:
- `gtasamf/mods.ini`: `[mods] <id> = enabled|disabled`, written when the player toggles. A mod
  without an entry is enabled (FR-009).
- `gtasamf/mod-data/<id>/settings.ini`: the mod's named settings (`gtasamf_setting_get_int/
  set_int`, float, bool, string), saved when changed and at unload.
- `gtasamf/mod-data/<id>/data.bin`: one blob up to 1 MiB (`gtasamf_data_read/write`). A damaged file
  (a bad header or checksum) is renamed `data.bin.bad-<time>` and the mod reads "empty".
- Every write goes through a temporary file and a rename.

**Rationale**: per-mod data outside the mod's own folder survives updating the mod. Atomic writes
protect against a crash mid-write.

## R7. The game backend

**Decision**: `GameBackend` is an abstract C++ interface in `core/common/mods/game_backend.h`, with
build-independent types (positions in metres, health as floats, gangs and collectible kinds as
enums). Each capability can report itself unavailable. Implementations:
- **PC** (`pc_game_backend.cpp`): symbols from 003's table. The player through `FindPlayerPed` and
  `CWorld::Players`. Script globals through `CTheScripts::ScriptSpace`. Stats through
  `CStats::GetStatValue`. Blips through `CRadar::SetCoordBlip`, `ChangeBlipDisplay`,
  `SetBlipSprite` and `ClearBlip`. Notifications through `CHud::SetHelpMessage`. Collectibles
  through `CTagManager` (tags), `CPickups::aPickUps` (snapshots, horseshoes and oysters, by model)
  and the `CStuntJump` pool (unique jumps). Zones through `CTheZones::NavigationZoneArray` and
  `ZoneInfoArray`. All of them were checked present in the published PC 1.0 symbols file
  (2026-12-24). Struct fields the backend reads (a ped's health, a pickup's model and position)
  come from the decomp's layouts, kept in the PC backend only (Principle III).
- **sa_modern** (`ui_embed.cpp`): forwards each call to the `gtasamf_embed_game` table the game
  passes at start (R8). A NULL entry makes that capability unavailable.
- **Fake** (`fake_game_backend.cpp`, tests): scriptable state.

**Rationale**: the host interface stays the same on every build, and each backend is the only place
that knows its build (Principle III).

## R8. sa_modern's side

**Decision**: `gtasamf_embed_host` gains `const gtasamf_embed_game* game`
(`GTASAMF_EMBED_HOST_V4_SIZE`), a table of C functions sa_modern implements in a new
`src/Game/Core/GtasamfGame.cpp` using its own classes (the same game code as retail). The gang-war
policy is the one place the game hands a whole function to gtasamf: each of the five gang-war
functions retail replaces (R9) starts with a call (`gtasamf_embed_<function>`) that, while a mod's
policy differs, runs gtasamf's version and makes the game return. Both builds run the same code over
the same named data (`gtasamf_embed_game.gang_wars`), and nothing changes inside a function body
(Principle VIII). Details in contracts/embed-game.md.

## R9. Gang-war policy without mid-function patches

**Decision**: v1 exposes ExGangWars' behaviour as a **policy**, not as patches:
- `gtasamf_gangs_set_fightable(gang, bool)`: which gangs can be provoked into, and attack in, wars;
- `gtasamf_gangs_set_defensive_wars_anywhere(bool)`;
- `gtasamf_gangs_set_zone_colour_mode(GTASAMF_ZONE_COLOUR_OWNER | ..._DENSITY_BLEND)`;
- reads: each zone's gang densities and the territory counts.

Every one of ExGangWars' patches falls inside a function the PC 1.0 symbols file names (checked
2026-12-24): the provoke check in `CGangWars::AddKillToProvocation` (0x443950), the defensive-war
choice in `CGangWars::PickZoneToAttack` (0x443b00), the attacking gang in
`CGangWars::StartOffensiveGangWar` (0x446050), the territory count in
`CGangWars::UpdateTerritoryUnderControlPercentage` (0x443de0), and the map colours in
`CTheZones::FillZonesWithGangColours` (0x572440).

**The rule (FR-023)**: hooks only at function starts, never inside a body. These five are
**replace** hooks: the detour runs a reimplementation and doesn't call the original. 004's registry
gains that kind next to before and after; it records the kind and removes the hook like any other.

Retail: when any policy differs from the game's default, the core replaces the whole affected
functions by symbol with reimplementations from the decomp that consult the policy. These are
004-registry detours, removed when the last mod using the policy unloads. ExGangWars' instruction
patches (`Nop`, byte patches at fixed addresses) aren't reproduced. Their effect is part of the
reimplemented functions. sa_modern: each of the five starts with a call into the core that runs the
same reimplementation while a policy differs (R8).

**Shared implementation (2026-12-24)**: one reimplementation, `core/common/mods/gang_wars.cpp`, for
both builds. It reaches the game only through `gtasamf_embed_gang_wars`, a table of the game's own
statics and functions, each a name in the symbols file. Retail fills it from the symbols file
(`pc_gang_wars.cpp`); sa_modern passes it from its classes. With the game's policy it leaves exactly
what the game's functions leave; `tests/host/test_gang_wars.cpp` checks that against the
decompilation's versions on random worlds. The policy as implemented:
- fightable gangs (never the Families): their kills provoke; their summed strength is the enemy's
  in PickZoneToAttack and the territory count, the strongest of them (a later gang winning a tie,
  as the game picks the Vagos over equal Ballas) attacking or holding the zone; the territory
  ratings list the Families then the fightable gangs, sorted as the game sorts its three, top 3;
  StartOffensiveGangWar starts only against a fightable gang;
- defensive wars anywhere: PickZoneToAttack skips the home exclusion and the Families' strength test;
- zone colour mode 1: every gang blends into a zone's colour (the game: the first three).

StartOffensiveGangWar resets `pDriveByCar`, a file-scope global in gangwars.cpp (`?pDriveByCar@@3PAVCAutomobile@@A`
in PC 1.0's symbols file), so all five are replaced on retail.

**Rationale**: only whole functions have symbols. Rewriting them from the decomp is the
constitution's way (VIII) and keeps the API semantic, so other gang mods can use it too.

## R10. Textures, mod pages, notifications

**Decision**:
- **Textures**: `gtasamf_texture_load("assets/x.png")` decodes a PNG with stb_image in the core
  (dimensions ≤ 1024, RGBA8) into a raster through 005's `UiRwApi`, on the main thread at the next
  frame the UI draws, and returns a handle. Limit 32 per mod.
- **Mod pages**: each mod may create one page in gtasamf's window (title, up to 64 lines of text,
  optional icons using its textures), shown as a tab of the Mods window. Answer to the plan
  question (2026-12-24): a page in the game's own front-end menu comes later.
- **Notifications**: `gtasamf_notify(text, texture, seconds)` queues a toast that the core draws at
  the top right with ImGui. Unlike the window it also shows in play, through a per-frame draw hook
  in play: retail after-hook on `CHud::Draw`, sa_modern a new embed call at the same place
  (contracts/embed-game.md). The game's own help box (`CHud::SetHelpMessage`) stays available as
  `gtasamf_help_message(text)`.

**Rationale**: the window and toasts reuse 005's renderer, which works on every renderer.
Notifications must be visible in play (achievements unlock while driving), hence the HUD hook.

## R11. The debug menu

**Decision**: a built-in panel in gtasamf's window. Mods register entries with
`gtasamf_debug_int(name, ptr, min, max)`, `_float`, `_bool`, `_text` and `_action(name, id)`, where
`ptr` is an offset into the mod's memory that the core reads and writes between frames (checked on
every access). Actions raise the `on_debug_action(id)` event. Entries are grouped by mod and removed
at unload. A framework section shows each mod's state and time per frame (FR-020).

## R12. Enabling and disabling during play

**Decision** (spec clarification A): disabling calls `on_unloading`, then tears down the instance
and everything it registered (blips, page, debug entries, textures, gang policies, handles).
Enabling instantiates the mod, calls `on_loaded`, and, when a game is running, `on_game_start` with
`started_mid_game = 1`. A mod disabled after a fault stays disabled until the player re-enables it.

**Rationale**: cleanup is already required (FR-012); mid-game start is one flag the mod can check.

## R13. Languages for v1 (decided 2026-12-24, constitution v2.4.0)

**Decision**: compiled mods in **C, C++ and Rust**; script mods in **Lua and JavaScript**, run by
language runtimes that gtasamf ships as WebAssembly modules (constitution I and VII). Each script mod
gets its own instance of its language's runtime, so its memory, limits, fault containment and host
interface are the same as for a compiled mod. Not native interpreters in the core (the alternative
weighed with the user: faster, but outside the sandbox, three bindings in the core, and a larger
amendment).

## R14. The language runtimes

**Decision**:
- **Lua 5.5.1** (MIT; the latest release, 2026) and **quickjs-ng 0.19.0** (MIT; 2026-12-23,
  the actively maintained QuickJS fork), each compiled to one `.wasm` with **wasi-sdk** (clang +
  wasi-libc), plus the generated binding (R15) that exposes the host interface as a `gtasamf` Lua
  table and a `gtasamf` JavaScript module, and a small loader that runs the mod's entry script
  (`main.lua` or `main.js`) and dispatches the events to the script's handlers.
- **Lua's errors** use `setjmp`/`longjmp`. In WebAssembly that needs exception handling
  (`-mllvm -wasm-enable-sjlj`). WAMR supports only the **legacy** exception-handling proposal, and
  only in its **classic** interpreter (its build documentation, checked 2026-12-24). So the core
  uses WAMR's classic interpreter with `WAMR_BUILD_EXCE_HANDLING=1` (this replaces R1's fast
  interpreter). Instruction metering works in the classic interpreter too (R1). Cost: the classic
  interpreter is slower than the fast one. To be measured against SC-002, and to revisit when WAMR's
  fast interpreter or a JIT gains exception handling (R1's JIT note).
- **The C library's system calls**: wasi-libc imports a few WASI functions. The core implements a
  minimal internal subset **for language runtimes only**: `fd_write` (stdout and stderr go to the
  mod's `MOD_LOG`), `clock_time_get` (the host's real-time and monotonic clocks), `random_get`, `proc_exit` (ends the
  mod as a fault), and empty `args`/`environ`; the calls wasi-libc's start-up and stdio make about
  files (`fd_read`, `fd_seek`, `fd_close`, `fd_fdstat_*`, `fd_prestat_*`, `fd_renumber`,
  `path_open`) are there only to fail (`EBADF`, `ENOTCAPABLE`). There are no files, sockets or other calls, and compiled mods
  can't import them (constitution VII: no ambient access; the subset is documented).
- **Shipped inside the core**: the two runtime `.wasm` files are embedded in the core binary as
  data (about 0.3 MB for Lua and 1.5 MB for QuickJS), so a runtime can never be missing or the wrong
  version. They're built by a CMake target that needs wasi-sdk; the built files are committed with
  their provenance (versions, wasi-sdk version, sha256) in `runtimes/README.md`, and a CI job
  rebuilds them and checks they match, so MSVC-only builds (the laptop) don't need wasi-sdk.
- **Loading**: each runtime module is parsed once; each script mod instantiates it. Limits for
  script mods are those of R2 times 10 for instructions (an interpreter running an interpreter) and
  32 MiB of memory, documented.
- **Script mod package**: `mod.ini` adds `language = lua|javascript`, `entry = main.lua` and
  `api = 1.0` (a script has no module to carry R5's custom section, so the version lives in the
  metadata, constitution V v2.4.0). Scripts may `require` or `import` other scripts in the mod's
  folder only, through the runtime's loader, which reads them with the host's file functions.

**Alternatives**: the fast interpreter with Lua's errors rebuilt without `longjmp` (a deep change
to Lua); Lua compiled as C++ with exceptions (needs exception handling too); asyncify-based
`setjmp` (whole-program instrumentation, slow); native interpreters (rejected, R13).

## R15. Bindings for every language from the one definition

**Decision**: `cmake/GenerateHostInterface.cmake` (R4) also generates:
- **Rust**: a crate `sdk/rust/gtasamf` (`#![no_std]` + `alloc`, `extern "C"` blocks with
  `#[link(wasm_import_module = "gtasamf")]`, safe wrappers that return `Result`, the version
  custom section via `#[link_section = "gtasamf.api"]`), built with the `wasm32-unknown-unknown`
  target;
- **Lua**: `runtimes/lua/gtasamf_lua.c`, registering one Lua function per host function into the
  `gtasamf` table (numbers and strings; a structure is passed as its fields, in both directions:
  `x, y, z = gtasamf.player_position()`, `blip_add(x, y, z, icon, colour)`; only arrays are
  tables; errors as `nil, code`. Tables for structures were dropped before v1 shipped: each one
  cost about 4 µs to allocate, R18);
- **JavaScript**: `runtimes/js/gtasamf_js.c`, a QuickJS native module `gtasamf` with the same
  functions (exceptions are thrown as `GtasamfError` with the code);
- **C/C++**: the header (R3).

Each binding is a mechanical mapping. None adds behaviour (constitution II and VII). Each language
has a conformance reference mod that calls every function and checks every event: `conformance-c`,
`conformance-cpp`, `conformance-rust`, `conformance-lua`, `conformance-js`.

**The ports in several languages**: to exercise the languages on real mods, ExGangWars is ported
in C++, Collectibles on Radar in Lua, and Achievements.SA in JavaScript.

## R16. Script mods are packed into their module; developer mode

**Decision** (2026-12-24):
- **The package**: a script mod's `mod.wasm` is a valid WebAssembly module with no functions,
  only custom sections: `gtasamf.api` (the version, as compiled mods have it), `gtasamf.script`
  (`language`, `entry`), and `gtasamf.files` (a table of path, length and UTF-8 source for every
  script). The core reads the scripts from the module and passes them to the language runtime's
  loader (`require` and `import` resolve inside the table). Loose scripts on disk are never read
  outside developer mode. `mod.ini` keeps only the display fields (name, author, version,
  description). The API version and language come from the module (constitution V), so this
  supersedes R14's `api =`/`language =`/`entry =` keys, which apply only to loose scripts in
  developer mode.
- **Source, not bytecode**: Lua and QuickJS bytecode is tied to the exact interpreter build, and a
  runtime update within a major version must not break script mods (constitution VII v2.4.0), so
  the source is packed. The runtime compiles it when the mod loads.
- **The tool**: `gtasamf-pack`, a small portable C++ command-line tool in `sdk/pack/`
  (`gtasamf-pack <folder> -o mod.wasm`). It validates `mod.ini`, writes the sections, and refuses
  files outside the folder. It's built with the host compiler and has no dependencies, so script
  authors don't need clang or a wasm toolchain. `sdk/cmake/GtasamfMod.cmake` uses it for script
  mods. The format is documented in contracts/mod-package.md.
- **Developer mode**: off by default. It's turned on by `dev_mode = 1` in `gtasamf/gtasamf.ini` or
  `GTASAMF_DEVMODE=1` in the environment. In it, a script mod folder's `src/` scripts (with
  `language`/`entry`/`api` in `mod.ini`) override the packed ones, and a folder with `src/` but no
  `mod.wasm` loads from `src/`. Disabling and re-enabling the mod in the Mods window reloads its
  scripts. The session log writes `MODS dev_mode=on` (WARN) and `MOD_LOADED … source=loose` per
  mod, and the Mods window shows a "developer mode" banner and a marker on those mods. Compiled
  mods aren't affected: their code is always the module.

**Rationale**: one file per mod, as for compiled mods. Nothing a player installs is a pile of
editable scripts, and authors still get a fast edit-reload loop.

**Alternatives**: scripts as a data segment of a real module (needs clang to build, which the tool
avoids); one module per mod that contains the runtime too (each mod would carry the interpreter
again, which R13 rejected); bytecode (fragile across runtime updates).

## R17. The classic interpreter's block cache, and script mods' frame time (2026-12-24)

**Finding**: porting Achievements.SA (T052) showed script mods far over SC-002. In Release, an
empty JavaScript `on_frame` cost 1.3 ms, and a 100-iteration loop 67 ms. WAMR itself was fast
(a C loop ran about 5M instructions in 8 ms). The JavaScript runtime's code ran about 700 times
slower per instruction. The cause: the classic interpreter finds a `block`'s or `if`'s end by
scanning the bytecode, and caches the answer in a table in the exec env of
`BLOCK_ADDR_CACHE_SIZE` (64) × 2 entries, indexed by the block's address. QuickJS's
`JS_CallInternal` and Lua's `luaV_execute` enter hundreds of nested blocks per operation, so the
table thrashes and nearly every block entry rescans part of a huge function.

**First decision** (superseded the same day, below): `BLOCK_ADDR_CACHE_SIZE=1024` (core/CMakeLists.txt, one of WAMR's PUBLIC definitions,
so every unit that sees `WASMExecEnv` agrees). That's 48 KiB per instance on x64 and 24 KiB on x86.
Measured on the same benchmark (average per frame, Release):

| JS frame | 64 (WAMR's default) | 1024 | 4096 |
|---|---|---|---|
| empty `on_frame` | 1291 µs | 46 µs | 47 µs |
| 100-iteration loop | 67358 µs | 2894 µs | 2617 µs |
| 100 host calls | 145541 µs | 3705 µs | 3250 µs |
| 1000-iteration loop | 661212 µs | 28633 µs | 27769 µs |

Past 1024 the gain is within noise. Compiled mods are unaffected: their functions are small.

**And the mods**: script mods should still spread their per-frame work. The ports do:
Achievements checks one achievement a frame (round-robin), plus once a second the checks that
compare values over time. Collectibles on Radar scans one kind a frame (a refresh every 0.5 s).
Host tests: Achievements went from about 50 ms to 0.6 ms per frame, and Collectibles from 12 ms
to 0.8 ms.

**Then the real cause**: even with the cache, a JavaScript loop iteration cost about 28 µs. With
WAMR counting instructions per wasm function, about 680,000 of a 100-iteration loop's instructions
were in `JS_CallInternal`, about 6,800 per iteration. A C `switch` with a few hundred cases
compiles to that many nested `block`s and a `br_table`. Native engines and JITs treat `block` as
free, but the classic interpreter executes every one, on every bytecode the script runs. Lua's
`luaV_execute` has the same shape.

**Decision (2026-12-24, the user's choice)**: WAMR's **fast interpreter** (`WASM_ENABLE_FAST_INTERP=1`),
which compiles blocks and branches away when it loads a module. The cache setting goes (the fast
interpreter doesn't use it). Same JavaScript benchmark, Release:

| JS frame | classic, cache 1024 | fast interpreter |
|---|---|---|
| empty `on_frame` | 46 µs | 3 µs |
| 100-iteration loop | 2894 µs | 98 µs |
| 100 host calls | 3705 µs | 198 µs |

The fast interpreter has no exception handling (R14), which Lua's errors needed. R18 gives Lua
another way to raise them. Instruction metering works the same, and so does the switch-dispatch
build that MSVC uses (CI's `WASM_ENABLE_LABELS_AS_VALUES=0` job). The ports per frame in the host
tests, Release: Achievements 118 µs on average (it was 611 µs with the cache, about 50 ms
before it), Collectibles on Radar 445 µs (804 µs, 12 ms).

**Dispatch**: WAMR enables computed-goto dispatch only under `__GNUC__`, which clang-cl doesn't
define, so the clang-cl cores (retail's) used switch dispatch, about 1.4 times slower on the
script runtimes. `core/CMakeLists.txt` now turns it on for any Clang; only MSVC's cl (sa_modern's
Windows build) keeps the switch.

**What script mods should avoid** (found tuning Collectibles on Radar): host calls in a loop over
things that don't change (it now reads each collectible's position once per game and re-reads the
collected flags 8 a frame), and turning numbers into strings in a hot loop (Lua and QuickJS
format numbers through the C library's printf, which costs microseconds interpreted). Its steady
state on a game-sized world (320 collectibles), Release: 208 µs a frame, now 90 µs; Achievements
52 µs.

## R18. Lua's errors without WebAssembly exception handling (2026-12-24)

**Problem**: the fast interpreter (R17) has no exception handling, and no WAMR release adds it to
the fast interpreter (issues #3435 and #3753 are open, with no work under way). PUC Lua raises
errors with `longjmp`, which wasi-sdk builds on wasm exceptions. The same goes for every Lua
written in C and every wrapper of one (mlua's wasm builds need wasm exceptions; Luau uses C++
exceptions or `longjmp`).

**Alternatives looked at**: Rust implementations whose errors are `Result` values. omniLua (a port
of PUC 5.4 and 5.5, MIT) has the right semantics and built-in limits, but it's young, has one
maintainer, and the binding would have to be rewritten in Rust. piccolo lacks most of the string
library and `xpcall`. rilua is Lua 5.1. Go implementations (golua, gopher-lua) make modules of
several MB that run slowly under an interpreter. Keeping the classic interpreter for every mod
loses R17's gain.

**Decision**: PUC Lua 5.5.1, unmodified, with its throw and try replaced through the hooks Lua
provides (`LUAI_THROW`, `LUAI_TRY` in `ldo.c`), implemented on Binaryen's Asyncify:
- `runtimes/lua/gtasamf_lua_throw.h`, force-included: `LUAI_THROW` calls `gtasamf_lua_throw()`,
  which sets a flag and starts an Asyncify unwind. Every instrumented frame then returns at once,
  saving its locals to a buffer (256 KiB; Lua's C stack is bounded by `LUAI_MAXCCALLS`).
- `LUAI_TRY` calls `gtasamf_lua_try(f, L, ud)`, which Asyncify leaves alone
  (`asyncify-removelist`). When `f` returns during an unwind, it stops the unwind and returns
  normally, and Lua carries on with the status `luaD_throw` set, exactly as after a `longjmp`.
  Nothing is ever rewound, so a protected call costs nothing until something throws.
- `runtimes/lua/shim/setjmp.h`: an empty `<setjmp.h>` (with a placeholder `jmp_buf`), because
  `ldo.c` includes it whatever `LUAI_THROW` is, and wasi-libc's refuses to compile without wasm
  exceptions.
- `lua.wasm` is linked as before (without exception handling) and goes through
  `wasm-opt --asyncify --pass-arg=asyncify-removelist@gtasamf_lua_try -O2`.

**The rule it adds**: an unwind can't cross a host frame. Lua never calls back into the module from
inside a host call, so this holds. It's the same rule `longjmp` had, but now a break traps instead
of silently working.

**Checked**: the host tests pass under the fast interpreter, including `fault-lua-error`, developer
mode, and new error-semantics checks in `conformance-lua`: `error` with strings, tables and levels,
nested `pcall`, VM and C-function errors, `xpcall` with a handler, errors in metamethods, an error
ending a coroutine, `yield` across `pcall`, deep recursion, a C-stack overflow (`pcall` nested 200
deep), and the state still working afterwards.

**Cost**: `lua.wasm` grows from 334 KB to 530 KB. Lua on the fast interpreter, Release, per frame:

| Lua frame | with Asyncify | without (no errors possible) |
|---|---|---|
| empty `on_frame` | 6 µs | 3 µs |
| 1000-iteration loop | 272 µs | 227 µs |
| 100 `stat_get` | 129 µs | 77 µs |
| 100 small tables | 799 µs | 475 µs |
| 100 `collectible_get` | 1520 µs | 970 µs |

What remains is allocation: a table costs about 4 µs interpreted, and the binding returns each
structure as a table (`collectible_get` makes two). Lua's generational collector doesn't help, so
the cost is the allocation itself. **Decided (the user, before v1 ships)**: the Lua binding passes structures as their fields
(multiple values, R15), so only arrays allocate (`zone_get`'s densities).

**Building it (found checking CI, 2026-12-25)**: keep binaryen off the PATH and pass `wasm-opt` by
its full path (`GTASAMF_WASM_OPT`). clang's WebAssembly driver runs any `wasm-opt` on the PATH
after linking at `-O2` (it adds `--keep-section=target_features` to the link, then optimizes the
output), which strips the name section, so Asyncify's removelist can't find `gtasamf_lua_try`
(it warns, and Lua's errors would stop working), and both modules' bytes change.
`runtimes/CMakeLists.txt` refuses to configure with a `wasm-opt` on the PATH, and CI builds binaryen
by path. With that, the pinned toolchain gives the committed bytes.
