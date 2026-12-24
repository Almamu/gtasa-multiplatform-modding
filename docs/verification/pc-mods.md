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
