# sa_modern mods: verification record

The verification record for spec 006 on sa_modern: the WebAssembly mod runtime through the embed
API and sa_modern's game table (constitution Principle VI).

**Procedure**: M1–M4 in
[specs/006-wasm-mod-runtime/quickstart.md](../../specs/006-wasm-mod-runtime/quickstart.md#sa_modern),
against [the 006 log delta](../../specs/006-wasm-mod-runtime/contracts/log-format-delta.md). The
session log is `<user dir>/gtasamf/logs/session.log`; the mods folder is `<user dir>/mods`.

## Results (in game)

| Date | gtasamf | sa_modern | Target | Renderer | M1 (W1/W2) | W5 | W6 | W7 | Machine |
|------|---------|-----------|--------|----------|------------|----|----|----|---------|
| 2026-12-24 | `9bc7377` | `gtasamf-mods` (sa_modern#5885) | linux-x86_64 | GL ES 2 (llvmpipe) | ✅ | ◐ | — | — | Xvfb |
| 2026-12-25 | `938c514` (+ the game table's colour fix) | `main` `d07056d92` + sa_modern#5930 | macos-arm64 | Metal | ✅ | ◐ | ✅ | ✅ | the user's Mac (Apple Silicon, macOS 27.2.1), native |
| 2026-12-25 | `6524f7e` | the same | macos-arm64 | Metal | ✅ (W3 too) | | | | the same; W4/M3 ✅ (toggle in play, kept after a restart) |
| 2026-12-25 | `9abad1f` | `main` + #5930 | linux-x86_64 | GL ES 2 (llvmpipe) | ✅ | | ✅ | ✅ | Xvfb |
| 2026-12-25 | `938c514` | `main` `b1efff259` (its CI exe) | windows-x64 | Direct3D 9 | ✅ | | ✅ | ✅ | Windows 11 laptop (GTX 1050), native |
| 2026-12-25 | `938c514` | the same | windows-x86 | Direct3D 9 | ✅ | | ✅ | ✅ | the same |

◐: the gang-war policy's hooks run (the policy, the game's rules and the policy again on Linux;
the game's calls on macOS), but a war fought with a new gang needs play the scripted pad doesn't
do (manual).

### 2026-12-25, macOS arm64

A RelWithDebInfo build of sa_modern's `main` (`d07056d92`) with `thirdparty/gtasamf` replaced by
gtasamf at `938c514`, on the Mac. Runs driven by `GTASA_PORT_TEST_PAD` (a FIFO: `key <name> 0|1`,
`screenshot <path>`), `GTASA_PORT_SELECT=skip`, `GTASA_PORT_PLAY=1` (a new game straight from the
menu), a scratch `GTASA_USER_DIR` with the three ports and the five conformance mods.

- **M1**: `MODS: state=available … found=8`, `MOD_CAPABILITY`: all seven available, eight
  `MOD_LOADED` (load_ms: compiled 0, Lua 13, JavaScript 7, the ports 0–23), every conformance mod
  `DONE … fail=0` (C 68, C++ 72, Rust 59, Lua 77, JavaScript 63 in the non-strict, in-game mode),
  no `MOD_FAULT`.
- **W7** (Achievements): typing WHOATEALLTHEPIES through the pad's keys maxes CJ's fat stat;
  `MOD_LOG: id=achievements unlocked ACH06 I'll Have Two Number 9s`, and gtasamf's notification
  shows top right with the mod's icon. Run again with the same user folder: no unlock (it was
  kept in `mod-data/achievements/data.bin`, `{"version":1,"list":"steam","unlocked":["ACH06"]}`
  behind gtasamf's header). gtasamf's window (F10 from the pause menu) lists all eight running.
- **W6** (Collectibles on Radar): blips on the radar around Grove Street from the start, the
  out-of-range nearest at the edge. They were all light yellow: `CRadar::SetCoordBlip` ignores its
  colour, and the game table and the retail backend now recolour each blip with
  `CRadar::ChangeBlipColour` (gtasamf `938c514`, sa_modern#5930); after it the tags are green.
- **Frame time** (`MOD_STATS`, about 3300 frames a run): Achievements 154 µs, Collectibles on Radar
  149 µs, ExGangWars 2 µs, the conformance mods under 20 µs.
- **Found**: a run with `GTASA_PORT_TRACE` set crashes at start on macOS: `RQBackend.cpp`'s static
  `SelectTheOne` logs before the port log's fmtlog state exists (sa_modern#5931). Not gtasamf's;
  the runs here don't set the variable.

### 2026-12-25, the debug menu (US5) on macOS arm64

gtasamf at `6524f7e`, the same sa_modern build. The pause menu, gtasamf's window (F10), Debug
ticked in its window list, through the test pad's mouse. The pad's coordinates map 1:1 inside the
menu's 4:3 box (gtasamf keeps its cursor there).

- The Debug window lists each running mod with debug entries under its name. The five conformance
  mods each show their int (5, 0..10), float (0.5), toggle, text ("hello") and "press me".
- Clicking Conformance (C)'s int slider at its right end sets 10, the toggle ticks, and "press me"
  reaches the mod: `MOD_LOG: id=conformance-c PASS on_debug_action checks=1`. Every conformance
  mod still ends `fail=0`.
- Retail: the same window, but the run driver's mouse clicks never reach the game (DirectInput), so
  clicking it on retail is a manual check.

### 2026-12-25, W3 and W4 (M1, M3) on macOS arm64

The same build (gtasamf `6524f7e`), through the test pad.

- **W3** (fault containment), run `w3mac`: the ten `fault-*` mods of `tests/host/mods` and
  `test-lifecycle`. `MOD_REJECTED` with its reason for `fault-bad-import` (an import the interface
  doesn't define), `fault-not-a-module` and `fault-wrong-major` (targets 2.0). One `MOD_FAULT … action=disabled`
  each for `fault-trap` (unreachable), `fault-bad-pointer` (an argument outside its memory),
  `fault-js-throw`, `fault-lua-error` (Lua's message and traceback) and `fault-loop` ("instruction
  limit reached (5000000)"). `fault-bad-handle` gets error codes and `fault-memory-hog` stops at its
  16 MiB limit; neither is a fault, as the host tests have them. `test-lifecycle` ran all 2661
  frames, `faults=0`; `SHUTDOWN: state=ready`.
- **W4 / M3** (turning a mod off and on in play), run `w4mac`: from the pause menu, gtasamf's Mods
  window, Collectibles on Radar's toggle clicked: `MOD_UNLOADED`, `MOD_DISABLED … by=player`, and
  back in play its blips are gone from the radar. Clicked again: `MOD_ENABLED … by=player`,
  `MOD_LOADED` (mid-game), and its blips are back within the first refresh, in their colours.
  Run `w4mac2`: left off and quit, `mods.ini` has `collectibles-on-radar = disabled`, and the next
  start finds it (`MOD_FOUND`) without loading it.

### 2026-12-25, M2 on Linux x86-64

sa_modern's main (`d07056d92`, with sa_modern#5930) and gtasamf at `9abad1f`, built in
`nix/linux-port-shell.nix`, run on a private Xvfb display (llvmpipe, about 22 fps) under `bwrap`,
scratch user and HOME/XDG folders, `GTASA_PORT_PLAY=1`, keys through the port's test pad
(`ui1/run-m2.sh`).

- The eight mods load; every conformance mod `DONE … fail=0`; `SHUTDOWN: state=ready`, exit 0.
- **W7**: WHOATEALLTHEPIES typed through the pad: `unlocked ACH06 I'll Have Two Number 9s`, and
  gtasamf's notification with the mod's icon a few seconds later (the round-robin reaches that
  achievement within a second or so at this frame rate). A second run with the same user folder
  unlocks nothing: the progress was kept.
- **W6**: the collectible blips around Grove Street, in their colours.
- Frame time: Achievements 153 µs, Collectibles on Radar 159 µs, ExGangWars 2 µs.

### 2026-12-25, M1 and M2 on Windows x64 and x86

sa_modern's main (`b1efff259`, gtasamf `938c514`: the same host interface as `9abad1f`), the
exes from its CI (`verify` run 51718585665), in copies of the laptop's sa_modern test game with the
eight mods of `tests/host/mods` in `<game dir>\mods` (sa_modern's user folder on Windows is the
game folder). Direct3D 9, `ALSOFT_DRIVERS=null`. The run driver (`sym3\run-smm.ps1`, the 005 one
with letter keys, `type:` and a WM_CLOSE step): Enter on the device dialog (Windows has no
`GTASA_PORT_SELECT`/`GTASA_PORT_PLAY`), Down, Enter, Down, Enter for a new game, Space through the
intro, then WHOATEALLTHEPIES typed as key events.

- **M1** (both): the eight mods `MOD_LOADED`; every conformance mod `DONE … fail=0`; gtasamf's
  notice on the start-up menu; closing the window ends with `SHUTDOWN: state=ready`.
- **W7** (both): `unlocked ACH06 I'll Have Two Number 9s` and the notification with the mod's icon;
  the progress is in `gtasamf\mod-data\achievements\data.bin`. Unlike retail, sa_modern reads the
  keyboard through SDL, so the injected keys register as a cheat.
- **W6** (both): the collectible blips around Grove Street in their colours.
- Frame time over about 6500 frames: Achievements 186/171 µs (x64/x86), Collectibles on Radar
  168/142 µs, the rest 1–21 µs.
