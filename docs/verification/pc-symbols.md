# PC symbols: verification record

The verification record for spec 003 (symbols file loading on the ASI path, constitution Principle
VI, FR-016) and spec 010 (the SDK v1 game manifest, FR-015). Run it before merging any change to
`core/common/symbols_file.*`, `core/common/modding_file.*`, `core/common/symbol_table.*`,
`core/common/symbols_sources.h`, `core/platform/windows/symbols_*` or the symbols step in
`core/common/core_start.*`.

**Procedure**: scenarios S1–S8 in
[specs/003-asi-symbol-loading/quickstart.md](../../specs/003-asi-symbol-loading/quickstart.md#in-game-verification-manual-procedure-s1s8),
plus spec 010's scenarios M1–M5 below. Check each `SYMBOLS` line against
[the 003 log delta](../../specs/003-asi-symbol-loading/contracts/log-format-delta.md) and
[010's delta](../../specs/010-modding-manifest/contracts/log-format-delta.md).

**Spec 010 scenarios** (on a supported PC 1.0 install, with the known-value check of 003's S2 each
time):

- **M1** (manifest only): `gta_sa.modding.txt` next to the exe, no legacy file → `state=loaded
  path=…\gta_sa.modding.txt`, the manifest's symbol count, `build="<generator> <target_triple>"`,
  `revision=<source_revision>`, `ready`.
- **M2** (both files, both valid): → the manifest's path and count (the manifest wins).
- **M3** (damaged or mismatched manifest, valid legacy file): → `state=loaded` with the legacy
  file's path (the soft fallback).
- **M4** (damaged manifest, no legacy file): → `reason=damaged path=…\gta_sa.modding.txt` with the
  line; (no manifest, damaged legacy file): → the legacy file's damage.
- **M5** (neither file): → `reason=missing path=…\gta_sa.modding.txt` (the preferred source's
  path).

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
| 2027-01-03 | Host tests (`host` preset, clang 21) on branch `010-modding-manifest`: the manifest parser against the decomp's real output (fixture `gta_sa.sample.modding.txt`), the table's manifest build (build_id check, RVA addressing, keys, ambiguity), the soft-fallback decision in every combination, plus all of 003's tests | ✅ 256 test cases, 13/13 CTest |
| 2027-01-03 | Embedded Linux x86-64 (`embed-linux-x86_64`): the embedded core still builds without the symbols code | ✅ 28/28 CTest |
| 2027-01-03 | The decomp's full real manifest (gtasa-windows-matching `7e0046c96`'s `build/gta_sa.modding.txt`, 35,904 records, 3.3 MB) parsed and indexed on the host with the new parser and table | ✅ loaded, 61 ambiguous names, 23 ms; all 98 decorated names the core looks up resolve, at the same addresses the legacy file gives (e.g. `?FindPlayerPed@@…` 0x56e210, `?Players@CWorld@@…` 0xb7cd98) |
| 2027-01-03 | `tools/format.py --check` (clang-format 21.1.8) and `tools/tidy.py -p build/host` (clang-tidy 21.1.8) | ✅ clean, no findings |
| 2027-01-02 | Windows 11 laptop (DESKTOP-A2CLS96) over SSH, MSVC VS 2022 x86 + Ninja (branch `010-modding-manifest` at `C:\gtasa-test\amf15`): the PC core DLL and all tests build; `ctest --test-dir build\x86` | ✅ 20/20 CTest, incl. `symbols_win32` **6/6 cases, 94 assertions** natively (003's cases plus 010's T009–T013: manifest load, both files, every fallback case) |
| 2027-01-02 | In-game on the laptop, retail compact 1.0 US exe (`23343eaa…62419`) in a game-folder copy (`C:\gtasa-test\amf15-game`), VC7-built `gtasamf.asi` + Ultimate ASI Loader v10.0.3, scenarios M1–M5 (logs at `C:\gtasa-test\amf15-game\gtasamf\logs\session-M*.log`) | ✅ all 7 scenarios, each `STARTUP_OUTCOME: ready` — see the table below |
| 2027-01-02 | The player's `Documents\GTA San Andreas User Files` before/after all 14 game runs (snapshot at `C:\gtasa-test\amf15-userfiles-backup` with SHA-256 manifest) | ✅ untouched: same 13 files, zero modified after 22:00, no new files |

### 2027-01-02 in-game results (M1–M5, spec 010)

Machine: the Windows 11 laptop, native. Exe: compact 1.0 US `23343eaa…62419`. Core: MSVC x86;
the verified binary identifies itself as `core=0.8.0` in the logs — the version string went
0.8.0 → 0.8.1 → **0.7.4** afterwards (version-string-only changes; the maintainer's rule is
patch-only versioning, so this feature ships as 0.7.4). Each row is one launch; the `SYMBOLS`
line is quoted from the session log.

| Scenario | Files next to the exe | Result |
|---|---|---|
| M1 | manifest only | `state=loaded path=…\gta_sa.modding.txt symbols=35904 ambiguous=61 build="gtasa-pc-matching i386-pc-windows-msvc" revision=7e0046c96…-dirty load_ms=80`, `ready` |
| M2 | both, both valid | manifest wins: same line as M1 (`load_ms=51`), `ready` |
| M3a | damaged manifest + valid legacy | fallback: `state=loaded path=…\gta_sa.symbols.txt symbols=45737 … load_ms=170`, `ready` |
| M3b | mismatched manifest + valid legacy | fallback: `state=loaded path=…\gta_sa.symbols.txt … load_ms=30`, `ready` |
| M4a | damaged manifest, no legacy | `state=unavailable reason=damaged path=…\gta_sa.modding.txt line=28 detail="attribute without ="`, `ready` |
| M4b | no manifest, damaged legacy | `state=unavailable reason=damaged path=…\gta_sa.symbols.txt line=2 detail="address isn't 1 to 16 hex digits"`, `ready` |
| M5 | neither | `state=unavailable reason=missing path=…\gta_sa.modding.txt`, `ready` |

Hook evidence (the point of loading symbols): with the manifest (M1, M2) every entry hook
installs, at the same addresses the legacy file gives — e.g. `CGame::Initialise` 0x0053bc80 —
and the two plain C names install from **either** source at identical addresses:
`RwStreamOpen` 0x007ecef0 and `fopen` 0x008232d8 `state=installed` in M1/M2 (manifest) and in
M3a/M3b (legacy fallback). The first M1 run exposed that these two lookups missed with the
manifest (raw COFF underscore `_RwStreamOpen`/`_fopen` vs the legacy file's stripped spelling);
fixed in pc_resources.cpp by naming them `GTASAMF_SYMBOL("RwStreamOpen", "_RwStreamOpen")` /
`GTASAMF_SYMBOL("fopen", "_fopen")` and re-verified in the second pass (the `.run1` logs keep
the first pass). With no symbols (M4a/M4b/M5) the hooks are `refused reason=symbols-unavailable`
and the game still reaches `ready`, as 003 requires.

Not verified in these runs: the visual menu (the runs were scripted over SSH; the game sat at
its splash and was killed after 50 s — the log lines above are written at ASI load, before any
input), and the known-value probe (S2, needs the `GTASAMF_TEST_SYMBOL_PROBE` core).

### 2026-12-24: with 004's core (entry hooks)

Every 004 H1 run (10, see [pc-hooks.md](pc-hooks.md)) loaded the same file (`symbols=27353`,
`revision=ea41f44e7`) and reached `ready`; H7's unknown exe still logs no `SYMBOLS` line. S1 and 001's
V3 hold with the hooking core.
