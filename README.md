# gtasa-multiplatform-modding (gtasamf)

A common modding API for *Grand Theft Auto: San Andreas* on every platform the game ships on
(PC, Android, PS2…). Mods will be WebAssembly modules that run unchanged everywhere; a small
per-platform loader starts a shared core that owns all hooks and game access. The rules the
project follows are in the [constitution](.specify/memory/constitution.md).

## Status

**Bootstrap only**: the framework starts, identifies the game and either becomes ready or refuses
safely. No hooks, mods or WASM runtime yet. Supported builds:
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
| `tests/host/`, `tests/embed/` | unit tests and the embed harness |

## Installing (PC)

Requires a standard ASI loader. Copy `gtasamf.asi` and `gtasamf-core.dll` into the same folder
your ASI loader scans (the game folder or `scripts\`).

Each session is logged to `<game dir>\gtasamf\logs\session.log` (the previous one is kept as
`session.prev.log`; if the game folder isn't writable, `%LOCALAPPDATA%\gtasamf\logs\`).

**The game's symbols file** ([spec 003](specs/003-asi-symbol-loading/spec.md)): put the symbols file
of your exe next to it, named after it (`gta_sa.exe` → `gta_sa.symbols.txt`). gtasamf doesn't ship
one: it comes from the game's build. For retail 1.0 (compact), download the decomp's:
<https://github.com/Almamu/gtasa-windows-matching/releases/download/symbols/gta_sa.symbols.txt>.
The core uses it only if its first line names your exact exe (by SHA-256); without it, or with a
wrong or damaged one, the framework still starts and the log's `SYMBOLS` line says why symbols are
unavailable. With symbols, the core hooks the game's lifecycle functions (game-init, per-frame,
game-shutdown; [spec 004](specs/004-asi-symbol-hooks/spec.md)) and removes the hooks when the game exits.

**The menu notice and UI** ([spec 005](specs/005-pause-menu-ui/spec.md)): with symbols, the pause
menu and the start-up menu show `gtasamf <version> - F10 or click to open` bottom-left. F10 or a
click on it opens the framework's window (for now a preview Mods list with made-up mods); F10 again,
the close button, or leaving the menu closes it. While it's open the menu gets no input.

## Legal

This repository contains no game files. The framework only works with your own, legally
obtained copy of the game; it identifies the executable by its SHA-256 and never ships it.
