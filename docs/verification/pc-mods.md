# PC mods (spec 006): manual verification

The in-game checks of the WebAssembly mod runtime on retail PC 1.0 (constitution VI). Procedure:
scenarios W1–W10 in [specs/006-wasm-mod-runtime/quickstart.md](../../specs/006-wasm-mod-runtime/quickstart.md#retail-pc-laptop).
Check `<game dir>\gtasamf\logs\session.log` against
[contracts/log-format-delta.md](../../specs/006-wasm-mod-runtime/contracts/log-format-delta.md).

## Results

| Date | Commit | W1 | W2 | Notes |
|------|--------|----|----|-------|
| 2026-12-24 | `ee1c47c` + the MSVC fixes of the next commit | ◐ | ✅ | Before the PC game backend (T044): every capability unavailable |
| 2026-12-24 | `39c8c1a` + uncommitted (amf8) | | | W3: 10/10 (see below) |
| 2026-12-24 | the PC backend commit (amf9) | ✅ | ✅ | W1 again with the PC backend: every capability available; W3 rerun with the WAMR fix; the backend probe (see below) |
| 2026-12-25 | `5ca516f` + the Collectibles change of the next commit (amf10) | ✅ | ✅ | The fast interpreter and Asyncify Lua (R17, R18); W5–W7 in part (see below) |

◐: everything but "every capability available", which needs the PC backend (T044); repeated then.

### 2026-12-24 run details

Environment: the Windows 11 laptop, native, the compact PC 1.0 US exe (`23343eaa…62419`), Ultimate
ASI Loader, `gtasamf-core.dll` built with MSVC 2022 x86 (Release), run `w2` of the run driver: the
start-up menu, a new game, the intro skipped, a minute in play, quit through the menu.

Mods folder `<game dir>\mods\`: `test-lifecycle`, `conformance-c`, `-cpp`, `-rust`, `-lua`, `-js`,
the same files as `tests/host/mods/` (no rebuild for Windows).

- **W1** (start): `MODS: state=available runtime=wamr-2.4.6 api=1.0
  languages=c,cpp,rust,lua-5.5.1,quickjs-ng-0.19.0 dev_mode=off found=6`, six `MOD_FOUND`, six
  `MOD_LOADED` before `STARTUP_OUTCOME: ready` (load_ms: C 6, C++ 5, Rust 4, Lua 132, JavaScript
  723). `MOD_CAPABILITY`: all seven unavailable (the lifecycle-only backend until T044). Every
  conformance mod finished with `DONE … fail=0` (C 76, C++ 81, Rust 66, Lua 68, JavaScript 70 checks
  in the non-strict, in-game mode), no `MOD_FAULT`.
- **W2** (a game): `on_game_start mid_game=0` once on the first frame, `on_frame` 832 times for the
  game's 836 frames (99.5%: the four before the per-frame hook's first call), `on_game_end frames=832`
  once at `CGame::Shutdown`, then `on_unloading` (phase checks right), `MOD_UNLOADED` and `MOD_STATS`
  for all six (`faults=0`). Cost per frame, all six mods: 1.08 ms average (the per-frame hook's
  `avg_us=1076`), of which JavaScript 0.82 ms, Lua 0.21 ms, the compiled mods 1–5 µs each.
  `SHUTDOWN: state=ready`; every hook restored.

### W3 (fault containment), 10 runs, 2026-12-24

Mods folder: the ten `fault-*` test mods and `test-lifecycle`; run driver steps `w3` (a new game,
about 20 s in play, quit through the menu). All ten runs identical: 3 `MOD_REJECTED` (not a module,
wrong major, unknown import, each with its reason), 5 `MOD_FAULT` once each (trap, endless loop at
the 5M instruction limit, bad pointer in `gtasamf_log`, Lua error, JavaScript exception), 8
`MOD_LOADED`; `fault-memory-hog` capped at 256 pages without a fault; `fault-bad-handle` got
`GTASAMF_E_HANDLE` and kept running; `test-lifecycle` ran through the game; `SHUTDOWN: state=ready`;
no core, hook or UI fault; 0 crashes in 10 (SC-003).

Found by these runs: `fault-lua-error` reported `uncaught wasm exception` instead of Lua's message.
WAMR's classic interpreter, in the switch dispatch every MSVC build uses, restarted the throw
handler's inner loop after a catch, so Lua's `pcall` never caught. Fixed with a local WAMR patch
(`third_party/wamr/patches/0001-switch-dispatch-exception-handlers.patch`), reproduced and checked
on Linux with `-DWASM_ENABLE_LABELS_AS_VALUES=0` (CI now runs the host tests that way too). Rerun with
the fix: `fault="main.lua:7: attempt to index a nil value (local 't') stack traceback: ..."`.

### The PC backend in game (amf9), 2026-12-24

- `MOD_CAPABILITY`: all seven available; the five conformance mods `fail=0` in game.
- A developer-mode Lua probe read: the player at 2488.6, -1666.9, 13.9 on the first frame (Grove
  Street), then 2240, -1262 once the intro mission leaves CJ in an Idlewood alley with a BMX (the
  screenshots agree), health 100, money 0 then 350, wanted 0, on foot (-1); 379 zones; 100 tags;
  frame counter and game time from CTimer.
- Blips: a tag blip (the radar's spray sprite) shows on the radar next to CJ; set always visible it
  sits at the radar's edge when far. The help message shows in the game's help box, the toast at the
  top right in play (then made larger and moved below the HUD).
- Not yet seen: snapshot, horseshoe and oyster pickups (0 at the start of a new game: the main
  script creates them later) and unique jumps (unavailable: the stunt-jump pool isn't in PC 1.0's
  symbols file).

### The ports, on the fast interpreter (amf10), 2026-12-25

Environment as above: the MSVC 2022 x86 core (switch dispatch: MSVC has no computed goto), the
driver copy `sym3\run6.ps1` (adds letter keys and a `type:` step). Mods folder: the five
conformance mods, `exgangwars`, `collectibles-on-radar` and `achievements`, the files of
`tests/host/mods/`.

- **W1/W2 again** (runs t5, t9): `MODS: state=available … found=8`, eight `MOD_LOADED` (load_ms:
  C 4, C++ 4, Rust 4, Lua 69, JavaScript 39, the ports 52–108), every conformance mod `DONE …
  fail=0` (C 78, C++ 83, Rust 67, Lua 85 with the new error-handling checks, JavaScript 71), no
  `MOD_FAULT`, every hook restored. Per frame: the JavaScript conformance mod 15 µs (0.82 ms on the
  classic interpreter), Lua 16 µs (0.21 ms).
- **W5** (ExGangWars), in part: at load the five replace hooks install
  (`HOOK: point=gang-policy … kind=replace state=installed`), `UpdateTerritoryUnderControlPercentage`
  and `FillZonesWithGangColours` run through them in play, and all five are removed with
  `restored=yes` at the end. 4 µs a frame. Not checked: fighting a war against the Aztecas or
  Rifa, a defensive war and the map's colours. Those need play the driver can't do (manual).
- **W6** (Collectibles on Radar), in part: blips on the radar around Grove Street from the first
  frames, the out-of-range nearest ones at the radar's edge. They were all light yellow
  (`CRadar::SetCoordBlip` ignores its colour); with `938c514` each is recoloured with
  `ChangeBlipColour` and the tags show green (run t10). Not checked: collecting one (manual).
- **W7** (Achievements), not yet: the driver can't make anything unlock. Its letter keys reach
  the game (WASD turn CJ), but typed cheats don't register, and nothing unlocks in the first
  minutes of a new game. The mod loads and runs (155–215 µs a frame). Unlocking, the page and the
  restart are covered by the host tests; to check by hand.
- **Frame time**: the first run (t1) measured Collectibles at 958 µs a frame and Achievements at
  235 µs, which led to research R17's later changes. In run t9, all eight mods together cost 485 µs
  a frame on average (the per-frame hook's `avg_us`, SC-002's limit is 1 ms for ten): Collectibles
  274 µs, Achievements 161 µs, ExGangWars 4 µs, the conformance mods 1–16 µs.

### W8 and W10 (amf10), 2026-12-25

The same core and driver. Mods folder for W8: the three ports, the five conformance mods,
`test-lifecycle` and `test-hostapi` (ten mods; all but `test-hostapi` have per-frame work).

- **W8, SC-006** (run t12): ten `MOD_LOADED` between `MODS` and `STARTUP_OUTCOME: ready` in 382 ms
  (load_ms: the ports 54–96, JavaScript 41, Lua 69, the compiled mods 0–5). Within 1 s.
- **W8, SC-002** (run t12, 804 frames): the mods' `MOD_STATS` add up to 487 µs a frame on average
  (Collectibles on Radar 285, Achievements 163, the JavaScript and Lua conformance mods 15 and 16,
  ExGangWars 4, the rest 0–1). The per-frame hook, dispatch included, averages 500 µs (`avg_us` of
  `HOOK_REMOVED: point=per-frame`). Within 1 ms. Every conformance mod `fail=0`.
- **W10 on** (run t13): `conformance-lua` with a loose `src/main.lua` that logs "loose scripts",
  `dev_mode = 1`: `MODS: … dev_mode=on` at WARN, `MOD_LOG: id=conformance-lua loose scripts`,
  `MOD_LOADED: … source=loose`.
- **W10 off** (run t14): the same folder, `dev_mode = 0`: `MOD_LOADED: … source=module`, the packed
  scripts run (`DONE conformance-lua pass=85 fail=0`), `src/` ignored.
- Not checked: reloading the loose scripts by turning the mod off and on (a click in the Mods
  window; the driver's clicks don't reach the game: manual).

### 004's H1 and 005's P1 with this core (T062), 2026-12-25

- **H1** (lifecycle hooks), ten runs that quit through the menu (t1–t3, t5, t6, t9, t10, t12–t14):
  four `HOOK … state=installed`, `PHASE` game-init, per-frame first and game-shutdown, four
  `HOOK_REMOVED … restored=yes`, per-frame `calls` 4 below `game_frames` (99.5%), and
  `SHUTDOWN: state=ready` in every one. Three more runs (t4, t7, t11) were killed after the driver's
  menu presses missed Quit; their logs end early. That's the driver, not the core.
- **P1** (the notice), in part: in the same ten runs and in t15, `UI_STATS` has `menu_frames` =
  `notice_frames` (447–1133 frames); t15's screenshots show the notice on the start-up menu, F10
  opening and closing the window there (`UI_OPEN`/`UI_CLOSE by=key`), and no notice in play or in
  the intro cutscene; t7 shows it in the pause menu's Options page. The ten pause/resume cycles
  with a screenshot each weren't repeated: in t15 the intro cutscene wasn't skipped, and the
  driver's brightness check kept pressing Esc during it.

### W9 (no symbols file), 2026-12-25

Run t16: the test game's `gta_sa.symbols.txt` renamed for one run (restored after it), the ten
mods of W8. `SYMBOLS: state=unavailable reason=missing`, every `HOOK … state=refused
reason=symbols-unavailable`, `UI: state=unavailable`. Then `MODS: state=available … found=10`,
`MOD_CAPABILITY`: all seven unavailable, ten `MOD_LOADED`, every conformance mod `DONE … fail=0` in
its non-strict mode (the unavailable capabilities answered `GTASAMF_E_UNAVAILABLE`), no
`MOD_FAULT`, `SHUTDOWN: state=ready`. Without the per-frame hook no frame events go out, as
designed (spec 004).

### W3 again on the fast interpreter (amf10), 10 runs, 2026-12-25

The MSVC core (switch dispatch, so WAMR's patch 0002 is what stops a loop), runs w3r1–w3r10. Mods
folder: the ten `fault-*` mods of `tests/host/mods` and `test-lifecycle`. In every run:
`MOD_REJECTED` with its reason for `fault-bad-import`, `fault-not-a-module` and `fault-wrong-major`;
one `MOD_FAULT … action=disabled` each for `fault-bad-pointer`, `fault-js-throw`, `fault-loop`
("instruction limit reached (5000000)"), `fault-lua-error` (Lua's message and traceback) and
`fault-trap`; `fault-bad-handle` and `fault-memory-hog` get error codes and a memory limit, not
faults. `test-lifecycle` ran every frame (704–878) with `faults=0`, `SHUTDOWN: state=ready`, the game
quit through its menu. 10/10, no crash or hang (SC-003).
