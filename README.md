# gtasa-multiplatform-modding (gtasamf)

A common modding API for *Grand Theft Auto: San Andreas* on every platform the game ships on
(PC, Android, PS2…). Mods will be WebAssembly modules that run unchanged everywhere; a small
per-platform loader starts a shared core that owns all hooks and game access. The rules the
project follows are in the [constitution](.specify/memory/constitution.md).

## Status

The framework starts, identifies the game and either becomes ready or refuses safely; with the
game's symbols it hooks the game's lifecycle (spec 004), shows its menu notice and window (spec 005),
and runs **WebAssembly mods** ([spec 006](specs/006-wasm-mod-runtime/spec.md)): compiled ones
(C, C++, Rust) and scripts (Lua 5.5, JavaScript), against a versioned host interface
([reference](docs/api/host-interface-v1.md)). **Resource packs** ([spec 008](specs/008-resource-packs/spec.md),
[guide](docs/modding/resource-packs.md)) replace or add the game's models, textures, sounds and radio
tracks without code, in a priority order set in the window. Supported builds:
[docs/support-matrix.md](docs/support-matrix.md).

- **PC (retail 1.0)** ([spec 001](specs/001-pc-bootstrap/spec.md)): an ASI loader starts the core
  DLL, which identifies the executable by its SHA-256.
- **sa_modern** ([spec 002](specs/002-sa-modern-embed/spec.md)): the core is compiled into the
  game (Windows, Linux, macOS), which starts it itself and declares what build it is. No ASI
  loader. How a host embeds gtasamf: [docs/embedding.md](docs/embedding.md).

## Building

Tools: CMake ≥ 3.25, Ninja, clang (host tests), clang-cl + lld-link with an `xwin` Windows SDK
(PC core), and the VS.NET 2002 toolchain (cl 13.00.9466) in gtasa-pc-matching's `deps/vc7`
layout, run under wine on Linux (PC loader). `devenv shell` provides everything but the two SDKs.

```sh
# Host unit tests (no game, no Windows SDK)
cmake --preset host && cmake --build --preset host && ctest --preset host

# PC loader + core → build/pc-release/gtasamf.asi, gtasamf-core.dll
export GTASAMF_VC7_ROOT=/path/to/deps/vc7   # e.g. from gtasa-pc-matching's gtasa-buildtools.zip
export GTASAMF_XWIN_ROOT=$PWD/deps/xwin      # `fetch-xwin` in the dev shell (Microsoft license)
cmake --preset pc-release && cmake --build --preset pc-release

# Loader only (no Windows SDK needed)
cmake --preset loader-vc7 && cmake --build --preset loader-vc7

# Embedded core + its harness (002), per target: embed-linux-x86_64, embed-linux-i386,
# embed-windows-x86, embed-windows-x64 (the Windows harness runs under wine)
cmake --preset embed-linux-x86_64 && cmake --build --preset embed-linux-x86_64 && ctest --preset embed-linux-x86_64

# Mods (006): WebAssembly, a separate project; needs a clang with the wasm32 target and wasm-ld,
# cargo with wasm32-unknown-unknown for Rust, and gtasamf-pack for script mods
cmake -S mods -B build/mods && cmake --build build/mods
```

Details: [specs/001-pc-bootstrap/quickstart.md](specs/001-pc-bootstrap/quickstart.md),
[specs/002-sa-modern-embed/quickstart.md](specs/002-sa-modern-embed/quickstart.md).

## Layout

| Folder | What |
|--------|------|
| `include/gtasamf/` | `boundary.h` (the loader↔core C ABI, 1.2), `embed.h` (what a host calls), `types.h` |
| `loader/pc/` | the PC ASI loader (`gtasamf.asi`, VS.NET 2002) |
| `loader/embed/` | the embed glue a host links (C++98, loader baseline) |
| `loader/common/`, `loader/win32/` | entrypoint code shared by both |
| `core/common/` | platform-neutral core logic (start sequence, identification, the session log and its writer thread) |
| `core/platform/windows/`, `core/platform/posix/` | the core's backends |
| `third_party/minhook/` | MinHook v1.3.4 (BSD-2), the PC core's hooking library ([spec 004](specs/004-asi-symbol-hooks/spec.md)) |
| `third_party/imgui/` | Dear ImGui v1.93.1 (MIT), the framework's UI, drawn through the game's RenderWare ([spec 005](specs/005-pause-menu-ui/spec.md)) |
| `third_party/wamr/` | WAMR 2.4.6 (Apache-2.0 with LLVM exception), the mods' WebAssembly engine: the fast interpreter, a vendored subset with two local patches ([its README](third_party/wamr/README.md); [spec 006](specs/006-wasm-mod-runtime/spec.md)) |
| `third_party/stb/` | stb_image (public domain / MIT), mods' PNG textures |
| `runtimes/` | the Lua and JavaScript runtimes, built to WebAssembly and committed with their provenance ([its README](runtimes/README.md)) |
| `api/` | `host-interface.json`, the one definition of the mods' interface, and `game-values.tsv`, the game's values by set (imported from the decompilations, [spec 007](specs/007-game-constants/spec.md)); the headers, the bindings and the references ([interface](docs/api/host-interface-v1.md), [game values](docs/api/game-values.md)) are generated from them ([its README](api/README.md)) |
| `sdk/` | what mod authors build with: the CMake helper, the C runtime, the Rust crate, `gtasamf-pack` (script mods) |
| `mods/` | the conformance mods (one per language) and the ports of issue #11: ExGangWars (C++), Collectibles on Radar (Lua), Achievements (JavaScript) |
| `tests/host/`, `tests/embed/` | unit tests and the embed harness (`tests/host/mods/`: the built mods the tests load) |

## Installing (PC)

Requires a standard ASI loader. Copy `gtasamf.asi` and `gtasamf-core.dll` into the same folder
your ASI loader scans (the game folder or `scripts\`).

Each session is logged to `<game dir>\gtasamf\logs\session.log` (the previous one is kept as
`session.prev.log`; if the game folder isn't writable, `%LOCALAPPDATA%\gtasamf\logs\`).

**The game's symbols** ([spec 003](specs/003-asi-symbol-loading/spec.md), [spec 010](specs/010-modding-manifest/spec.md)): put the symbols of your exe next to it, named after it. The core prefers the SDK v1 game manifest (`gta_sa.exe` → `gta_sa.modding.txt`) and falls back to the legacy symbols file (`gta_sa.symbols.txt`) when the manifest is missing, wrong or damaged. gtasamf doesn't ship either: they come from the game's build. For retail 1.0 (compact), download the decomp's manifest (its `symbols` release has published it instead of the legacy file since gtasa-windows-matching `454958b00`):
<https://github.com/Almamu/gtasa-windows-matching/releases/download/symbols/gta_sa.modding.txt>.
The core uses a file only if it names your exact exe (by SHA-256); without both, or with wrong or damaged ones, the framework still starts and the log's `SYMBOLS` line says why symbols are
unavailable. With symbols, the core hooks the game's lifecycle functions (game-init, per-frame,
game-shutdown; [spec 004](specs/004-asi-symbol-hooks/spec.md)) and removes the hooks when the game exits.

**The menu notice and UI** ([spec 005](specs/005-pause-menu-ui/spec.md)): with symbols, the pause
menu and the start-up menu show `<game> - gtasamf v<version> - Press F10 to open menu` bottom-left (the game: the detected build on retail, the host's name and version embedded). F10 or a
click on it opens the framework's window; F10 again, the close button, or leaving the menu closes
it. While it's open the menu gets no input.

**Mods** ([spec 006](specs/006-wasm-mod-runtime/spec.md)): put each mod's folder (its `mod.ini` and
`mod.wasm`, and `assets/` if it has one) in `<game dir>\mods\`; on sa_modern, in `<user dir>\mods\`.
The same folder works on every build. The window's **Mods** list shows each mod's state and turns
it on or off at once (kept in `gtasamf\mods.ini`), with a tab for each mod's page; **Debug** shows
the mods' debug entries and every mod's time per frame. A mod that crashes or loops is stopped
and reported in the session log; the game and the other mods keep running. A mod's settings and
saved data are in `gtasamf\mod-data\<id>\`. **Developer mode** (`dev_mode = 1` under `[gtasamf]`
in `gtasamf\gtasamf.ini`) runs a script mod's loose scripts from its `src/` folder instead of its
packed ones. Writing mods: [docs/modding/getting-started.md](docs/modding/getting-started.md).

## Legal

This repository contains no game files. The framework only works with your own, legally
obtained copy of the game; it identifies the executable by its SHA-256 and never ships it.
