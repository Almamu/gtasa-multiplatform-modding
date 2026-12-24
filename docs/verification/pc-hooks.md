# PC entry hooks: verification record

The verification record for spec 004 (entry hooks from the symbols file, ASI deployments;
constitution Principles IV and VI, FR-013). Run it before merging any change to
`core/common/hook_registry.*`, `core/platform/windows/hook_*`, `core/platform/windows/pc_hook_points.cpp`,
the hooks step in `core/common/core_start.*`, or `third_party/minhook`.

**Procedure**: H1–H7 in
[specs/004-asi-symbol-hooks/quickstart.md](../../specs/004-asi-symbol-hooks/quickstart.md#in-game-verification-h1h7),
against [the 004 log delta](../../specs/004-asi-symbol-hooks/contracts/log-format-delta.md).

## Results (in game)

| Date | gtasamf | exe sha256 | symbols file | H1 | H2 | H3 | H4 | H5 | H6 | H7 | Machine |
|------|---------|------------|--------------|----|----|----|----|----|----|----|---------|
| 2026-12-24 | `004-asi-symbol-hooks` (uncommitted) | `23343eaa…62419` | decomp `symbols` release, revision `ea41f44e7` | ✅ | ✅ | ✅ | ✅ | ✅ | tests/pc ✅ | ✅ | Windows 11 laptop (GTX 1050), native |

### 2026-12-24 run details

**Environment**: the user's Windows 11 laptop, natively. `gtasamf.asi` built there with VS.NET 2002
(cl 13.00); the core with MSVC (VS 2022 17.11, `/W4`, no warnings), with MinHook v1.3.4. A copy of
the game folder without movies, the compact 1.0 exe, Ultimate ASI Loader v10.0.3 (`dinput8.dll`),
the decomp's published `gta_sa.symbols.txt`. Each run: Enter past the splash, Iniciar partida →
Nueva partida, Space to skip the intro cutscene, play a few seconds, Esc to the pause menu, Salir de
la partida → Sí.

**Results**:
- **H1** (10 consecutive runs): every run logged four `HOOK … state=installed`
  (`CGame::Initialise` 0x53bc80, `CGame::Process` 0x53bee0, `CGame::Shutdown` 0x53c900,
  `CGame::ShutDownForRestart` 0x53c550), `PHASE: point=game-init` once on starting the new game,
  `PHASE: point=per-frame first`, `PHASE: point=game-shutdown` on quitting, four
  `HOOK_REMOVED … restored=yes` and a clean `SHUTDOWN: state=ready`; no crash reports.
  - per-frame `calls` / `game_frames`: 744/748, 596/600, 648/652, 600/604, 626/630, 708/712,
    600/604, 608/612, 588/592, 626/630: always 4 below the frame counter (≥ 99.3%, SC-001), the
    counter's ticks outside `CGame::Process` (menus, the quit; research R8).
  - `CGame::Shutdown` fired once per run (quitting while playing); `ShutDownForRestart` 0 calls,
    as expected without a restart or load.
- **H2**: per-frame `avg_us=0` and `max_us` 11–19 in all ten (≤ 100, SC-003).
- **H5**: all 40 removals `restored=yes` (the core read each function's first 16 bytes back and
  compared them with those read before hooking, SC-002).
- **H3** (no symbols file): `SYMBOLS: state=unavailable reason=missing`, four `HOOK … state=refused
  reason=symbols-unavailable`, no `PHASE`, `ready`; the new game played and quit normally.
- **H4** (one point's function unusable):
  - without `?Process@CGame@@SAXXZ`: only per-frame refused (`missing`); game-init and
    game-shutdown installed, fired and removed `restored=yes`;
  - `?Initialise@CGame@@SA_NPBD@Z` listed twice at different addresses: only game-init refused
    (`ambiguous`); per-frame (656/660 frames) and game-shutdown worked and were restored.
- **H6**: covered by `tests/pc/hooks_win32_test` (a `jmp`-first and an `int3`-first function refused
  `already-patched`, bytes unchanged).
- **H7**: the retail SecuROM exe (`1de2cd98…`, not in the catalog): `class=unknown`, `refused`, no
  `SYMBOLS` or `HOOK` line, clean `SHUTDOWN: state=refused`. 003's S1 holds in every H1 run
  (`SYMBOLS: state=loaded … symbols=27353`).
- Earlier attempts of H1 that didn't quit were the run driver's (a single Esc ignored after the
  cutscene, Down presses too fast, the cutscene not skipped): the hooks behaved the same in all of
  them (installed, game-init and per-frame firing); the driver now checks the pause menu is up.

## Automated (no game)

| Date | What | Result |
|------|------|--------|
| 2026-12-24 | Host tests (`host`, clang 21): registry (fake patcher), start/stop sequencing | ✅ 77 cases, 11/11 CTest (incl. `variant_sources`, `no_game_memory_writes`) |
| 2026-12-24 | Embedded Linux x86-64: no hook code in the embedded core | ✅ 21/21 |
| 2026-12-24 | MSVC on the laptop: x86 (PC core + `tests/pc`), x64, the in-game build | ✅ 14/14, 12/12, 14/14; `hooks_win32_test` 4 cases / 47 assertions: the game's four real starts hooked through MinHook (incl. the relocated `call rel32`), refusals, a thrown exception and an access violation contained, byte-exact removal |
