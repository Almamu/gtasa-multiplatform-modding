# Quickstart & Verification: PC Bootstrap

This is the runnable validation guide for `001-pc-bootstrap`. Its "In-game verification" section
is the documented manual procedure for the PC bootstrap required by the constitution
(Principle VI, FR-022).

## Prerequisites

- The repository's dev shell (`devenv shell`), or the equivalent tools ([research.md](./research.md) R11).
- The VS.NET 2002 toolchain in gtasa-pc-matching's `deps/vc7` layout, for example from
  `gtasa-buildtools.zip` (check it against that project's `config/deps-zip.sha256`), with
  `GTASAMF_VC7_ROOT=<path>/deps/vc7` set.
- The Windows SDK/CRT for clang-cl via `xwin` (Linux), or VS 2022+ (Windows). With xwin 0.9,
  use `--sdk-version 10.0.22621` (`fetch-xwin` in the dev shell does): the newest SDK in its
  manifest ships no x86 libraries. Set `GTASAMF_XWIN_ROOT=<path>/deps/xwin`.

Toolchain used for the first verified build (2026-12-01): VS.NET 2002 cl 13.00.9466 / LINK 7.00
under wine 11.0 (loader); clang-cl/lld-link 21.1.8 with Windows SDK 10.0.22621 via xwin 0.9.0
(core); host tests with clang 21 and libstdc++.
- For in-game checks: your own PC game install, plus a standard ASI loader, plus one of the
  supported executables ([contracts/build-catalog-format.md](./contracts/build-catalog-format.md)).
  For the refusal test, also any other executable.

## Build

```sh
cmake --preset pc-release          # configures core (clang-cl, i686, /MT) + loader (VC7 via wine)
cmake --build --preset pc-release  # → build/pc-release/gtasamf.asi, gtasamf-core.dll
```

Expected: both artifacts are produced, and the loader build shows cl `13.00.9466` in its log.

## Host tests (no game)

```sh
cmake --preset host && cmake --build --preset host && ctest --preset host
```

Expected: all pass. They cover ABI compatibility, build classification, SHA-256 known-answer
vectors, log formatting, the rotation decision, the catalog generator's rejections, the
no-memory-patching guard and the loader size limit.

Other presets: `loader-vc7` builds only the loader (no Windows SDK needed); `loader-check` runs
the C++98/C89 dialect check with a GNU-style clang and mingw-w64 headers (as CI does).

## Install

Copy `gtasamf.asi` and `gtasamf-core.dll` into the same folder your ASI loader scans (the game
folder or `scripts\`).

## In-game verification (manual procedure)

Run each scenario and check `<game dir>\gtasamf\logs\session.log` against
[contracts/log-format.md](./contracts/log-format.md).

| # | Setup | Expected |
|---|-------|----------|
| V1 | Supported exe, normal install. Launch 10 times in a row (SC-001) | Every launch reaches the main menu. Log: `HANDSHAKE result=ok`, `BUILD_DETECTED class=supported`, `STARTUP_OUTCOME: ready`. After a normal exit: `SHUTDOWN` |
| V2 | Launch V1 a second time | `session.prev.log` holds V1's log, and `session.log` is new |
| V3 | Unsupported or unknown exe | Main menu reached. `class=unknown` (or `unsupported` with a name), `STARTUP_OUTCOME: refused` |
| V4 | Delete `gtasamf-core.dll` | Main menu reached. `CORE_NOT_FOUND` with the path |
| V5 | Replace the core with a garbage file / 64-bit DLL | Main menu reached. `CORE_LOAD_FAILED` with the system message |
| V6 | Core built with ABI major+1 (test build preset `pc-abi-skew`) | Main menu reached. `HANDSHAKE result=loader-outdated` |
| V7 | Two copies of the loader (`gtasamf.asi`, `gtasamf2.asi`) | One `SESSION_START` chain, plus one `DUPLICATE` |
| V8 | Make `gtasamf\logs` read-only | Game is unaffected. The log appears in the `%LOCALAPPDATA%` fallback |
| V9 | Supported exe: time to the main menu with and without the framework, 3 runs each | Difference ≤ 1 s (SC-004). `hash_ms` is logged |
| V10 | Supported exe: dump the game's code section after reaching the menu, with and without the framework | Byte-identical (SC-003) |

Record the date, the commit, the exe hash, and pass/fail for V1–V10 in the PR when merging
changes to the PC loader or backend.
