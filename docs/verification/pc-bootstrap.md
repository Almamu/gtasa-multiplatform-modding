# PC bootstrap: manual verification procedure

The documented verification procedure for the PC loader and PC core backend (constitution
Principle VI, spec FR-022). Run it before merging any change to `loader/pc/`,
`core/platform/pc/` or `include/gtasamf/`, and record the result below and in the pull request.

**Procedure**: scenarios V1–V10 in
[specs/001-pc-bootstrap/quickstart.md](../../specs/001-pc-bootstrap/quickstart.md#in-game-verification-manual-procedure).
Check each session log (`<game dir>\gtasamf\logs\session.log`) against
[contracts/log-format.md](../../specs/001-pc-bootstrap/contracts/log-format.md).

## Results (in game)

| Date | Commit | Exe sha256 | V1 | V2 | V3 | V4 | V5 | V6 | V7 | V8 | V9 | V10 | Notes |
|------|--------|------------|----|----|----|----|----|----|----|----|----|-----|-------|
| 2026-12-01 | e4fd643 | `23343eaa…62419` | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | Under wine (see below) |

### 2026-12-01 run details

Environment: Linux, wine 11.0 (WoW64, gtasa-pc-matching's playtest prefix), Xvfb + openbox,
Ultimate ASI Loader v10.0.3 (`dinput8.dll`), the compact exe with the game data of a 1.0 install,
intro movies left out. Not yet repeated on native Windows.

- **V1**: 10/10 consecutive launches reached the main menu with `STARTUP_OUTCOME: ready`, 0
  faults. Quitting through the game's menu logged `SHUTDOWN: state=ready` (7 runs; in 3 runs the
  scripted menu keys missed and the game was killed, which never notifies DLLs).
- **V2**: from the second launch on, `session.prev.log` always held the previous session.
- **V3**: another 1.0 exe (`1de2cd98…`) → `class=unknown`, `refused`, game playable, `SHUTDOWN:
  state=refused`.
- **V4–V6**: `CORE_NOT_FOUND`; `CORE_LOAD_FAILED` (garbage file and 64-bit DLL);
  `HANDSHAKE … result=loader-outdated` with the `pc-abi-skew` core. Game reached the menu each time.
- **V7**: two loaders → one session, one `DUPLICATE`, `ready`.
- **V8**: read-only `gtasamf\logs` → whole session logged in `%LOCALAPPDATA%\gtasamf\logs`.
- **V9**: framework startup (`SESSION_START` → `STARTUP_RESULT`) took 22–27 ms per launch, of
  which hashing the exe took 20–26 ms (`hash_ms`). Measured from the log instead of time-to-menu,
  as it isolates exactly what the framework adds.
- **V10**: executable sections (`.text`, `_rwcseg`) dumped from the running game at the main menu
  with the ASI loader alone and with the ASI loader + gtasamf: byte-identical
  (sha256 `ff414c16…a67ae`).

Notes for repeating it under wine: the game folder path must be short (GTA SA keeps paths in
fixed 256-character buffers and crashes during startup with a long one); Alt+F4 under wine kills
the process without DLL notifications, so quit through the game's menu to see `SHUTDOWN`.

## Smoke test under wine (no game)

Not a substitute for the in-game procedure: a small harness exe loads `gtasamf.asi` the way an
ASI loader does and exits normally, under wine 11.0. The harness is an unknown build to the real
catalog; a test core built with `-DGTASAMF_BUILD_CATALOG=<catalog listing the harness>` covers
the ready path.

| Date | Scenario (≈ V#) | Result |
|------|-----------------|--------|
| 2026-12-01 | Unknown build (≈ V3) | ✅ `class=unknown`, `refused reason="unknown build"`, `STARTUP_RESULT code=1`, `SHUTDOWN state=refused` |
| 2026-12-01 | Second run (≈ V2) | ✅ `session.prev.log` holds the first run |
| 2026-12-01 | Supported build (≈ V1, one run) | ✅ `class=supported`, `ready`, `code=0`, `SHUTDOWN state=ready` |
| 2026-12-01 | Explicit unload (FreeLibrary) | ✅ `stop()` path, one `SHUTDOWN` |
| 2026-12-01 | Core missing (≈ V4) | ✅ `CORE_NOT_FOUND` with path |
| 2026-12-01 | Garbage / 64-bit core (≈ V5) | ✅ `CORE_LOAD_FAILED error=193` with system message |
| 2026-12-01 | Core ABI 2.0, `pc-abi-skew` (≈ V6) | ✅ `HANDSHAKE result=loader-outdated action="update the loader"`, start not called |
| 2026-12-01 | Two loaders (≈ V7) | ✅ one session, one `DUPLICATE` |
| 2026-12-01 | Read-only game dir (≈ V8) | ✅ full session logged under `%LOCALAPPDATA%\gtasamf\logs` |

In every scenario the harness loaded the ASI and exited normally.
