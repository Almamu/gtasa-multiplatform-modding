# PC symbols: verification record

The verification record for spec 003 (symbols file loading on the ASI path, constitution Principle
VI, FR-016). Run it before merging any change to `core/common/symbols_file.*`,
`core/common/symbol_table.*`, `core/platform/windows/symbols_*` or the symbols step in
`core/common/core_start.*`.

**Procedure**: scenarios S1–S8 in
[specs/003-asi-symbol-loading/quickstart.md](../../specs/003-asi-symbol-loading/quickstart.md#in-game-verification-manual-procedure-s1s8).
Check each `SYMBOLS` line against
[the 003 log delta](../../specs/003-asi-symbol-loading/contracts/log-format-delta.md).

## Results (in game)

| Date | gtasamf | exe sha256 | symbols file (build line) | S1 | S2 | S3 | S4 | S5 | S6 | S7 | S8 | Machine | Notes |
|------|---------|------------|---------------------------|----|----|----|----|----|----|----|----|---------|-------|
| 2026-12-23 | `003-asi-symbol-loading` (uncommitted) | `23343eaa…62419` | decomp `symbols` release, revision `ea41f44e7` | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | partial | Windows 11 laptop (GTX 1050), native | see below |

### 2026-12-23 run details

**Environment**:
- The user's Windows 11 laptop, natively (no wine). `gtasamf.asi` built there with VS.NET 2002
  (cl 13.00); the core with MSVC (VS 2022 17.11, `/W4`, no warnings), not clang-cl.
- A copy of the game folder without movies, the compact 1.0 exe as `gta_sa.exe`, Ultimate ASI
  Loader v10.0.3 (`dinput8.dll`, x86, sha256 of its zip checked against GitHub's), and
  `gta_sa.symbols.txt` from
  <https://github.com/Almamu/gtasa-windows-matching/releases/download/symbols/gta_sa.symbols.txt>.
- Each launch: started in the user's session (scheduled task), Enter past the splash at 15 s,
  screenshot of the main menu, then quit through it (Salir de la partida → Sí).

**Results**:
- **S1**: 10/10 launches logged `SYMBOLS: state=loaded … symbols=27353 ambiguous=50 …
  revision=ea41f44e753c…`, `STARTUP_OUTCOME: ready`, reached the menu and quit with
  `SHUTDOWN: state=ready` (no crash reports).
- **S2** (probe core): 10/10 launches, three `SYMBOLS_PROBE … ok` each:
  `ms_fPedNominalRadius` 0.35, `gfFireFrequencyVariations` 1.16,1.08,1,0.92,0.84,
  `ms_iAcquaintanceScanPeriod` 500. A first S2 round probed `CRenderer::ms_lodDistScale` and read
  1.8 every time, not 1.2: the address is right (the exe's `.data` holds 1.2 there), but the game
  sets it from the player's draw distance before the ASI loader loads the core. The probe now uses
  `ms_fPedNominalRadius` (research R9).
- **S3**: `load_ms` 14–15 in all S1 sessions (≤ 100). (`hash_ms` 26–28.)
- **S4**: `reason=missing path=…\gta_sa.symbols.txt`, `ready`, menu reached, clean `SHUTDOWN`.
- **S5**: each `ready`, menu reached, clean `SHUTDOWN`:
  - another sha256 → `reason=mismatch file_sha256=23343eab… exe_sha256=23343eaa…`;
  - `zz` before line 2's address → `reason=damaged line=2 detail="address isn't 1 to 16 hex digits"`;
  - a 0-byte file → `reason=damaged detail="no build line"`;
  - read denied (icacls) → `reason=unreadable error=5`.
- **S6** (probe core): an older decomp file for the same exe (the laptop's 2026-12-03 build of
  gtasa-windows-matching `main`, before #46: 24,927 symbols, no `revision`) → `state=loaded
  symbols=24927 … revision=none`, all three probes `ok`. With S1/S2's file (27,353, revision
  `ea41f44e7`), that's two revisions with no gtasamf change (SC-005).
- **S7**: the published file with `revision test123` → `state=loaded … revision=test123`.
- **S8** (001's procedure with this core), partial:
  - V1 is S1; V2: `session.prev.log` held the previous run (by pid) ✅;
  - V3: the retail SecuROM 1.0 exe (`1de2cd98…`) → `class=unknown`, `refused`, **no `SYMBOLS`
    line**, menu reached, `SHUTDOWN: state=refused` ✅;
  - V8: `gtasamf\logs` unwritable → the whole session in `%LOCALAPPDATA%\gtasamf\logs` with symbols
    loaded and `ready` ✅ (the run driver, which watches the game folder's log, stopped that game
    at 60 s, so it has no `SHUTDOWN`);
  - V4–V7 (loader-only: missing/garbage core, ABI skew, two loaders) not rerun: the loader and ABI
    are unchanged (SC-006: `git diff --stat main -- loader/ include/gtasamf/boundary.h
    include/gtasamf/embed.h` is empty); V9 (time to menu) and V10 (code dump) not rerun.

## Automated (no game)

| Date | What | Result |
|------|------|--------|
| 2026-12-23 | Host tests (`host` preset, clang 21): parser, table, lookup, start sequence, the real-output fixture (research R10) | ✅ 60 test cases, 11/11 CTest (incl. `variant_sources`) |
| 2026-12-23 | Embedded Linux x86-64 (`embed-linux-x86_64`): the embedded core builds without the symbols code | ✅ 18/18 CTest |
| 2026-12-23 | `tests/pc/symbols_win32_test` (the Windows backend in a real process), cross-built with MinGW-w64 GCC 16.2 (i686) and run under wine 11.0 | ✅ 3 test cases, 46 assertions |
| 2026-12-23 | Windows 11 laptop, MSVC (VS 2022 17.11) + Ninja, as CI's `embed-windows`: x86 (PC core DLL + embedded core), x64 (embedded core), x86 with `GTASAMF_TEST_SYMBOL_PROBE=ON` | ✅ x86 11/11 CTest (`symbols_win32` natively), x64 10/10, probe 11/11; no `warning C` at the PC core's `/W4` |
| 2026-12-23 | The full published file (gtasa-windows-matching `symbols` release, revision `ea41f44e7`, 27,353 symbols) parsed and indexed on the host | ✅ loaded, 50 ambiguous names, 1.7 MB, 7.8 ms |

### 2026-12-24: with 004's core (entry hooks)

Every 004 H1 run (10, see [pc-hooks.md](pc-hooks.md)) loaded the same file (`symbols=27353`,
`revision=ea41f44e7`) and reached `ready`; H7's unknown exe still logs no `SYMBOLS` line. S1 and 001's
V3 hold with the hooking core.
