# Quickstart: Core Embedded in sa_modern

How to build `gtasamf_embed`, run the embed harness, and verify the feature in game. Contracts:
[embed-api](./contracts/embed-api.md), [ABI 1.1](./contracts/loader-core-abi-1.1.md),
[log format delta](./contracts/log-format-delta.md).

## Build and automated checks (this repository)

| Target | Command (dev shell) | Notes |
|--------|---------------------|-------|
| Host tests | `cmake --preset host && cmake --build --preset host && ctest --preset host` | adds declared-build, target and core_start tests |
| Linux x86-64 | `cmake --preset embed-linux-x86_64 && cmake --build --preset embed-linux-x86_64 && ctest --preset embed-linux-x86_64` | builds `gtasamf_embed` and runs the harness |
| Linux i386 | `--preset embed-linux-i386` | clang `-m32`, needs multilib |
| Windows x64 (clang-cl) | `--preset embed-windows-x64` | xwin. The harness runs under wine |
| Windows x86 (clang-cl) | `--preset embed-windows-x86` | the same |
| Retail DLL and loader | `pc-release`, `loader-vc7`, `loader-check` (001) | the VC7 build also compile-checks `loader/embed` + `loader/win32` |
| Linux aarch64, macOS, MSVC | CI only (`embed-linux-arm`, `embed-macos`, `embed-windows`) | research R12 |

**Expected**: every harness run reports these cases passing:
- `ready`;
- `refused` (incomplete identity);
- `failed` with the process alive (the fault build);
- rotation;
- `DUPLICATE` (Windows only).

`ctest` also runs the no-game-writes and size guards (the glue is ≤ 500 lines).

## sa_modern build with gtasamf

The sa_modern PR adds the submodule and calls ([embed-api](./contracts/embed-api.md), "sa_modern
integration"). Then:

- **Linux**: `nix-shell nix/linux-port-shell.nix --run 'cmake -S port/linux -B build/linux && cmake --build build/linux'`
  (and `--arg x64 true`, `-DGTASA_PORT_ARCH=x86_64` with `build/linux64`).
- **Windows**: the exes come from sa_modern's CI on that PR (MSVC, x86 and x64).
- **Check**: the CMake configure output names the gtasamf revision being embedded.

## In-game verification (manual procedure E1–E8)

Run this on each target. Results go in `docs/verification/sa-modern-embed.md`.

**Where the log is**:
- Linux: `~/.local/share/gtasa-pc/gtasamf/logs/session.log` (or `$GTASA_USER_DIR/...`).
- macOS: `~/Library/Application Support/gtasa-pc/gtasamf/logs/`.
- Windows: `<exe dir>\gtasamf\logs\`.

| # | Scenario | Steps | Expected |
|---|----------|-------|----------|
| E1 | Ready, ×10 (SC-001) | Start sa_modern 10 times, reach the main menu, quit through the menu | Each log: `SESSION_START entrypoint=embedded target=<t>` → `HANDSHAKE result=ok` → `BUILD_DETECTED source=declared … class=supported` → `ready` → `SHUTDOWN state=ready`. No faults |
| E2 | Rotation | After E1 | `session.prev.log` holds the previous session |
| E3 | Refusal (US2-1) | Test build with an empty revision (gtasamf option `-DGTASAMF_TEST_EMPTY_REVISION=ON`, passed to the sa_modern configure) | `refused reason="incomplete identity: missing revision"`; the game plays |
| E4 | Fault (US2-2) | Test build with gtasamf option `GTASAMF_TEST_FAULT_ON_START=throw` (and `=seh` on Windows) | `failed reason="internal fault …"`; the game reaches the menu |
| E5 | Duplicate (US3, Windows) | Add Ultimate ASI Loader + a 1.1 `gtasamf.asi` + `gtasamf-core.dll` | One session, one `DUPLICATE entrypoint=asi … action="ignored: the game embeds gtasamf"`, `ready` |
| E6 | Unwritable log folder | Linux: make `<user_dir>/gtasamf` read-only. Windows: as 001 V8 | Linux: no log, the game plays. Windows: `%LOCALAPPDATA%` log |
| E7 | Start-up cost (SC-002, SC-004) | (a) Read `SESSION_START` → `STARTUP_RESULT` from E1's logs. (b) Time to the main menu, median of 5 launches, against the same sa_modern revision without the gtasamf commit | (a) < 50 ms. (b) The difference is no more than (a) plus the run-to-run spread |
| E8 | Retail regression (FR-018, SC-005) | Run 001's V1–V10 with the same gtasamf revision's DLL and ASI | All pass |

Targets without hardware (Linux aarch64, macOS) stay "built, not verified" in
`docs/support-matrix.md` until E1–E7 run on them. The harness already covers them in CI.
