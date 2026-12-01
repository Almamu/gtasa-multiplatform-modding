# gtasa-multiplatform-modding (gtasamf)

A common modding API for *Grand Theft Auto: San Andreas* on every platform the game ships on
(PC, Android, PS2…). Mods will be WebAssembly modules that run unchanged everywhere; a small
per-platform loader starts a shared core that owns all hooks and game access. The rules the
project follows are in the [constitution](.specify/memory/constitution.md).

## Status

**PC bootstrap only** ([spec 001](specs/001-pc-bootstrap/spec.md)): the loader starts the core,
the core identifies the game executable and either becomes ready or refuses safely. No hooks,
mods or WASM runtime yet. Supported builds: [docs/support-matrix.md](docs/support-matrix.md).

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
```

Details: [specs/001-pc-bootstrap/quickstart.md](specs/001-pc-bootstrap/quickstart.md).

## Installing (PC)

Requires a standard ASI loader. Copy `gtasamf.asi` and `gtasamf-core.dll` into the same folder
your ASI loader scans (the game folder or `scripts\`).

Each session is logged to `<game dir>\gtasamf\logs\session.log` (the previous one is kept as
`session.prev.log`; if the game folder isn't writable, `%LOCALAPPDATA%\gtasamf\logs\`).

## Legal

This repository contains no game files. The framework only works with your own, legally
obtained copy of the game; it identifies the executable by its SHA-256 and never ships it.
