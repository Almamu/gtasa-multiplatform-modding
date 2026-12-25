# Writing a gtasamf mod

A gtasamf mod is a folder with a `mod.ini` and a `mod.wasm`: a WebAssembly module that talks to
the game only through gtasamf's host interface. The same folder runs on every build gtasamf
supports: retail PC through the ASI loader, and sa_modern on Windows, Linux and macOS. The
interface's reference (every function, its phases, capability and errors) is generated:
[docs/api/host-interface-v1.md](../api/host-interface-v1.md).

Mods can be written in C, C++ or Rust (compiled to WebAssembly), or in Lua 5.5 or JavaScript
(scripts packed into a module that gtasamf runs with its own interpreter). The reference mods in
[`mods/`](../../mods) show each language: a conformance mod per language that calls every function,
and three ports of real mods (ExGangWars in C++, Collectibles on Radar in Lua, Achievements in
JavaScript).

## The folder

```text
<game dir>\mods\<id>\          (sa_modern: <user dir>/mods/<id>/)
  mod.ini        [mod] id, name, author, version, description (and homepage)
  mod.wasm       the module
  assets/        optional: PNGs for gtasamf_texture_load
```

The folder's name must be the mod's `id`. `mod.ini` holds only what the Mods window shows. The
interface version a mod targets is inside its module (a `gtasamf.api` custom section that the
SDK adds), and gtasamf refuses a module that targets a version it doesn't offer.

## A compiled mod (C, C++)

Build with the SDK's CMake helper, [`sdk/cmake/GtasamfMod.cmake`](../../sdk/cmake/GtasamfMod.cmake). It
needs a clang that targets `wasm32`, and `wasm-ld`:

```cmake
cmake_minimum_required(VERSION 3.20)
project(my_mod NONE)
include("<gtasamf>/sdk/cmake/GtasamfMod.cmake")
gtasamf_add_compiled_mod(my-mod INI "${CMAKE_CURRENT_SOURCE_DIR}/mod.ini"
  SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/main.c" ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
```

```c
#include <gtasamf/mod/gtasamf.h>
#include "gtasamf_rt.h"   /* malloc, string functions, snprintf, gtasamf_logf */

void gtasamf_on_loaded(int32_t api_minor) { gtasamf_logf(GTASAMF_LOG_INFO, "hello, api 1.%d", api_minor); }

void gtasamf_on_frame(float dt)
{
    gtasamf_vec3 p;
    if (gtasamf_player_position(&p) == GTASAMF_OK) { /* ... */ }
}
```

`cmake -S . -B build && cmake --build build` makes `build/my-mod/` (`mod.wasm`, `mod.ini`,
`assets/`): the folder to copy into the mods folder. Define only the events you handle
(`gtasamf_on_loaded`, `_on_game_start`, `_on_frame`, `_on_game_end`, `_on_debug_action`,
`_on_unloading`). Every function returns `GTASAMF_OK` or an error (`GTASAMF_E_*`); values come back
through pointers.

C++ works the same (the `.cpp` sources compile as C++17 without exceptions or RTTI; see
[`mods/exgangwars`](../../mods/exgangwars)). The SDK's `gtasamf_rt` gives `malloc` and a small C
library; there's no standard library beyond that.

## A Rust mod

A `cdylib` crate that depends on [`sdk/rust/gtasamf`](../../sdk/rust) (its README has the
`Cargo.toml`), built for `wasm32-unknown-unknown` with `panic = "abort"`, and added with
`gtasamf_add_rust_mod(<id> INI <mod.ini> CRATE <crate dir>)`. Functions return `Result`.

## A script mod (Lua, JavaScript)

The scripts are packed into the mod's `mod.wasm` by `gtasamf-pack` (built with the main project
when `GTASAMF_BUILD_SDK=ON`); the helper does it:

```cmake
gtasamf_add_script_mod(my-mod INI "${CMAKE_CURRENT_SOURCE_DIR}/mod.ini"
  LANGUAGE lua ENTRY main.lua DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
```

The entry script runs when the mod loads; define the events as globals (Lua) or exports
(JavaScript). `require` (Lua) and `import` (JavaScript) load the mod's own other scripts.

- **Lua**: `local g = gtasamf`. Results are return values, a structure as its fields
  (`local x, y, z = g.player_position()`, `g.blip_add(x, y, z, icon, colour)`); an error is
  `nil, code`.
- **JavaScript**: `import * as g from "gtasamf"`. Results are return values (objects for
  structures); an error throws a `GtasamfError` with its `code`.

Scripts run in an interpreter that runs inside WebAssembly, so they cost far more per operation
than compiled code. Spread work over frames, keep host calls out of loops over things that don't
change, and avoid formatting numbers into strings in a hot loop (see research R17 in
[spec 006](../../specs/006-wasm-mod-runtime/research.md)). The two script ports do this.

## Developer mode

Set `dev_mode = 1` under `[gtasamf]` in `<game dir>\gtasamf\gtasamf.ini`. A script mod then runs its
loose scripts from its folder's `src/` instead of its packed ones. Turning the mod off and on in the
Mods window reloads them. Without developer mode, loose scripts are never read.

## What a mod gets, and its limits

- **Phases**: each function says when it can be called (loading, menus, game, unloading); a call
  outside them returns `GTASAMF_E_PHASE`. Game state (the player, script globals, stats, zones,
  collectibles, blips) needs a game running.
- **Capabilities**: a build that can't provide something (for example retail without its symbols
  file) reports it unavailable: `gtasamf_capability(GTASAMF_CAP_*)` returns 0, and the call
  returns `GTASAMF_E_UNAVAILABLE`, never made-up data.
- **Per mod**: 64 radar blips, 32 textures (PNG, up to 1024 pixels a side), one page in gtasamf's
  window (64 lines), 8 queued notifications, 128 debug entries, 256 settings (values up to 1 KiB),
  1 MiB of saved data, 100 log lines a second. A compiled module is at most 8 MiB, with at most
  16 MiB of memory.
- **Time**: `on_loaded` and `on_game_start` may run 50 million WebAssembly instructions,
  the other events 5 million. A mod over that, or one that traps, is stopped and reported
  (`MOD_FAULT` in the session log); the game and the other mods keep running.
- **Settings and saved data** live in `gtasamf\mod-data\<id>\`.
- **The debug menu**: `gtasamf_debug_i32`, `_f32`, `_bool`, `_text` and `_action` put a mod's
  variables and buttons in gtasamf's Debug window, under the mod's name. Changes are written
  straight to the variable.

## Checking a mod

`<game dir>\gtasamf\logs\session.log` has a line per mod: found, loaded (with its load time) or
rejected (with the reason), its log lines, faults, and at the end its time per frame. The
[log format](../../specs/006-wasm-mod-runtime/contracts/log-format-delta.md) lists them. The
Mods window shows the same states.
