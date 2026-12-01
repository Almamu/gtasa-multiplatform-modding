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
| | | | | | | | | | | | | | |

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
