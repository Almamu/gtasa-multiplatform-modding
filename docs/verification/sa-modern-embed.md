# sa_modern embed: verification procedure

The verification procedure for the embedded core and the embed glue on sa_modern (constitution
Principle VI, spec 002 FR-019). Run it before merging any change to `loader/embed/`,
`core/platform/posix/`, `core/platform/windows/`, `core/common/` or `include/gtasamf/`. Record the
results below, and in the pull request.

**Procedure**: scenarios E1–E8 in
[specs/002-sa-modern-embed/quickstart.md](../../specs/002-sa-modern-embed/quickstart.md#in-game-verification-manual-procedure).
Check each session log against
[the log format](../../specs/001-pc-bootstrap/contracts/log-format.md) and
[its 002 additions](../../specs/002-sa-modern-embed/contracts/log-format-delta.md).

## Results (in game)

| Date | gtasamf | sa_modern | Target | E1 | E2 | E3 | E4 | E5 | E6 | E7 | Notes |
|------|---------|-----------|--------|----|----|----|----|----|----|----|-------|
| 2026-12-14 | `002-sa-modern-embed` (uncommitted) | `4c4424661` + integration | linux-x86_64 | ✅ | ✅ | ✅ | ✅ | n/a | ✅ | ✅ | Xvfb, llvmpipe |
| 2026-12-14 | `002-sa-modern-embed` (uncommitted) | `4c4424661` + integration | linux-i386 | ✅ | ✅ | ✅ | ✅ | n/a | ✅ | ✅ | Xvfb, llvmpipe |
| 2026-12-14 | `73313ac` | `a1fbe478d` (gtasamf-embed, sa_modern CI exe) | windows-x86 | ✅ | ✅ | harness | harness | ✅ | ✅ | ✅ | wine 11.0 (see below) |
| 2026-12-14 | `73313ac` | `a1fbe478d` (gtasamf-embed, sa_modern CI exe) | windows-x64 | ✅ | ✅ | harness | harness | n/a | ✅ | ✅ | wine 11.0; no 64-bit ASI exists, so E5 can't arise |
| 2026-12-23 | `d4e0e90` (gtasamf#4) | `5530df796` (`gtasamf-host-log`) | linux-x86_64 | ✅ | ✅ | harness | harness | n/a | ✅ | — | headless build (see below) |
| 2026-12-23 | `d4e0e90` (gtasamf#4) | `5530df796` (`gtasamf-host-log`) | linux-i386 | ✅ | ✅ | harness | harness | n/a | ✅ | — | headless build (see below) |
| 2026-12-23 | `d4e0e90` (gtasamf#4) | `5530df796` (sa_modern CI exe) | windows-x86 | 1 launch | — | harness | harness | — | — | — | wine 11.0 (see below) |
| 2026-12-23 | `d4e0e90` (gtasamf#4) | `5530df796` (sa_modern CI exe) | windows-x64 | 1 launch | — | harness | harness | n/a | — | — | wine 11.0 (see below) |
| — | | | linux-aarch64, macos-arm64, macos-x86_64 | | | | | | | | no hardware: built and harness-tested in CI only |

E5 (a duplicate entrypoint) only applies to Windows, because ASI loaders exist only there. E8 (the
retail regression, 001's V1–V9 with this branch's DLL and ASI) passed on 2026-12-14, recorded in
[pc-bootstrap.md](pc-bootstrap.md).

### 2026-12-14 run details (Linux)

**Environment**:
- Linux, with sa_modern's own nix shell (`nix/linux-port-shell.nix`, with `--arg x64 true` for
  x86-64).
- Xvfb with openbox, Mesa llvmpipe (software GL ES 3.2), windowed (`GTASA_PORT_WINDOWED=1`), and the
  device window skipped (`GTASA_PORT_SELECT=skip`).
- The game data of a 1.0 install, without the intro movies.
- A fresh `GTASA_USER_DIR` per scenario.
- Each launch reached the main menu, then quit through the menu (Down ×3, Return, Down, Return).

**sa_modern**:
- `origin/main` at `4c4424661`, plus the integration change (submodule `thirdparty/gtasamf`,
  `main`'s start and stop, `port/linux/CMakeLists.txt`).
- The submodule held this branch's working tree, which wasn't committed yet.

**Results**:
- **E1**: 10 out of 10 consecutive launches on each target reached `STARTUP_OUTCOME: ready`, with
  `BUILD_DETECTED: source=declared product=sa_modern version=v0.2.4-10-g4c4424661-dirty
  revision=4c4424661e5d target=<target> class=supported`, and with no crash.
  - Every session ended with `SHUTDOWN: state=ready`.
  - On i386, in 1 of the 10 runs, the scripted menu keys missed and the run was ended by SIGTERM.
    sa_modern handles SIGTERM as a quit, so `SHUTDOWN` was still logged.
- **E2**: from the second launch on, `session.prev.log` always held the previous session (checked
  by pid).
- **E3** (both targets): a build with `GTASAMF_TEST_EMPTY_REVISION=ON` logged `refused reason="incomplete identity:
  missing revision"`, `STARTUP_RESULT: code=1` and `SHUTDOWN: state=refused`. The game reached the
  menu and quit normally.
- **E4** (both targets): a build with `GTASAMF_TEST_FAULT_ON_START=throw` logged `failed reason="internal fault
  (exception: test fault)"`, `STARTUP_RESULT: code=2` and `SHUTDOWN: state=failed`. The game
  reached the menu and quit normally.
- **E6** (both targets): with `<user_dir>/gtasamf` read-only, no log was written (0 files) and the game reached the
  menu and quit normally.
- **E7**: `SESSION_START` → `STARTUP_RESULT` took under 1 ms in all 20 E1 sessions (the log's
  resolution is 1 ms). There is no hashing on the embedded path.
  - The time-to-menu comparison against a build without gtasamf (SC-002) wasn't measured
    precisely: the scripted runs only sample the screen every 3 s.
  - What the framework adds before the menu is the span above, plus loading a 9 MB executable
    that is slightly larger.

### 2026-12-14 run details (Windows, under wine)

**Environment**:
- The x86 and x64 `gta_sa.exe` built by MSVC in sa_modern's CI (`verify` run 49209437307) on the
  `gtasamf-embed` branch, with the DLLs it ships beside it.
- wine 11.0 (gtasa-pc-matching's playtest prefix), Xvfb with openbox, and software GL.
- The game data of a 1.0 install, without the movies.
- Each launch accepted the device dialog with Return, then pressed one Shift (the game pauses until
  it gets input), and quit through the menu: Return, Down ×3, Return, Down, Return.

**Results**:
- **E1**: 10 out of 10 launches on each target reached `ready`, with `BUILD_DETECTED: source=declared
  product=sa_modern version=a1fbe47 revision=a1fbe478d1dc target=windows-x86|windows-x64
  class=supported`. All 10 logged `SHUTDOWN: state=ready`, and there were 0 faults.
- **E2**: rotation was correct in 9 of 9 launches on each target (by pid).
- **E5** (x86):
  - With Ultimate ASI Loader as `dinput8.dll` (delay-loaded, so it loads after `WinMain` starts the
    framework), `DUPLICATE: entrypoint=asi … action="ignored: the game embeds gtasamf"` was logged
    after `STARTUP_RESULT`.
  - As `winmm.dll` (loaded before `WinMain`), the note was held and logged right after
    `SESSION_START`.
  - In both, there was one session and `ready`.
  - On x64 no ASI loads: the ASI loader and `gtasamf.asi` are 32-bit only.
- **E6**: with a read-only `gtasamf\logs` next to the exe, the whole session was logged under
  `%LOCALAPPDATA%\gtasamf\logs`.
- **E7**: `SESSION_START` → `STARTUP_RESULT` took 6 ms at most on x86, and 3 ms on x64.
- **E3 and E4** weren't run in game on Windows. sa_modern's Windows build has no switch to pass
  gtasamf's test options. The same paths are covered on both Windows targets by the harness, in CI
  with MSVC and locally under wine: `refused_identity`, `fault`, and `fault_seh` (a real access
  violation, contained).

### 2026-12-23 run details (gtasamf#4: the host's logger, the session log's writer thread)

The change: the session log is written by a thread of its own between start and stop, and an
embedding host may pass its own logger (ABI 1.2). sa_modern passes `PortLog`.

- **Linux x86-64 and i386**: sa_modern's headless build (`GTASA_PORT_WINDOW=headless`,
  `GTASA_HEADLESS_FRAMES=3000`), one `GTASA_USER_DIR` for the 10 launches of each target, scratch
  `HOME`/`XDG_*`, `bwrap` without `/dev/input`.
  - **E1**: 10 of 10 launches on each target logged `STARTUP_OUTCOME: ready` and `SHUTDOWN:
    state=ready`, 7 lines each, and exited with 0. The 7 lines were also on stderr through
    sa_modern's log (`gtasamf: <the line>`).
  - **E2**: `session.prev.log` held the previous launch's session in 9 of 9 (by pid).
  - **E6**: with `<user_dir>/gtasamf` read-only, no file was written and the game exited with 0;
    the host's logger still got all 7 lines.
  - `strace -f` (x86-64, 3 runs): the 7 writes to `session.log` are all on the main thread, in
    start and stop, as before the change; no writer thread is started, since nothing logs between
    them yet.
- **Windows x86 and x64**: the MSVC exes from sa_modern's CI (`verify` run 51410232661) under
  wine 11.0, a scratch prefix (its home folders made real), Xvfb, software GL. One launch each,
  which ended 15 s in, at the first scripted key, without getting past the start-up window (so
  not E1 in full): `ready`, then `SHUTDOWN: state=ready`, in
  `<exe dir>\gtasamf\logs\session.log`; the same 7 lines on stderr through `PortLog`, identical
  to the file's but for wine's CRLF.
- **E3, E4**: by the harness (`refused_identity`, `fault`, and `fault_seh` on Windows) in CI on
  every target, with the new `host_log`, `host_log_v1` and `host_log_no_file` cases.
- **E8 (retail)**: not run in game. The ASI path's change is the two NULL `host_log` fields in
  `gtasamf.asi` and the DLL's sink, which still writes at once in start and stop: CI builds the
  DLL with MSVC x86 and the ASI with cl 13.00.

## sa_modern change size (SC-006)

sa_modern branch `gtasamf-embed` at `45c6b09f0` (on `main` `b87f1886e`, submodule at `af93ee4`, this
repository's merged 002), measured with `git diff --stat origin/main`:

- **12 files, 157 lines added, 2 removed** in total.
- **Code and build: 6 files, +126/−2**:
  - start-up and exit: `src/Game/win/osw.cpp` (+15), `port/linux/platform/osw_linux.cpp` (+16);
  - build: `port/linux/CMakeLists.txt` (+17), `tools/windows.py` (+32/−2),
    `ide/vs2025/gtasamf.targets` (+45, new), `ide/vs2025/gtasa.vcxproj` (+1).
- **The rest**: `.gitmodules`, the submodule, and the CI workflows (+27, fetching the submodule).

Nothing outside the build setup and the start-up and exit paths changes.

## Embed harness (no game)

The harness (`tests/embed/`) runs the whole embedded path on every target in CI (`.github/workflows/ci.yml`:
`embed-linux`, `embed-linux-arm`, `embed-macos`, `embed-windows`). Local runs:

| Date | Target | Toolchain | Cases | Result |
|------|--------|-----------|-------|--------|
| 2026-12-14 | linux-x86_64 | clang 21 | ready, rotation, restart, unknown_product, refused_identity, fault, no_user_dir | ✅ 7/7 |
| 2026-12-14 | linux-i386 | clang 21 (i686) | the same | ✅ 7/7 |
| 2026-12-14 | windows-x86 | clang-cl 21 + xwin, under wine | ready, rotation, restart, unknown_product, refused_identity, fault, fault_seh, duplicate_before, duplicate_after, mutex_held | ✅ 10/10 |
| 2026-12-14 | windows-x64 | clang-cl 21 + xwin, under wine | the same | ✅ 10/10 |
| 2026-12-14 | windows-x86 | the real VS.NET 2002 `gtasamf.asi` in place of the test DLL | duplicate_before, duplicate_after | ✅ the ASI stands aside, and the embedded session logs `DUPLICATE: entrypoint=asi` |
| 2026-12-23 | linux-x86_64 | clang 21, also under TSan and ASan + UBSan | the 7 above, host_log, host_log_v1, host_log_no_file | ✅ 10/10 |
