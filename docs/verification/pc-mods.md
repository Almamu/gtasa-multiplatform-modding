# PC mods (spec 006): manual verification

The in-game checks of the WebAssembly mod runtime on retail PC 1.0 (constitution VI). Procedure:
scenarios W1–W10 in [specs/006-wasm-mod-runtime/quickstart.md](../../specs/006-wasm-mod-runtime/quickstart.md#retail-pc-laptop).
Check `<game dir>\gtasamf\logs\session.log` against
[contracts/log-format-delta.md](../../specs/006-wasm-mod-runtime/contracts/log-format-delta.md).

## Results

| Date | Commit | W1 | W2 | Notes |
|------|--------|----|----|-------|
| 2026-12-24 | `ee1c47c` + the MSVC fixes of the next commit | ◐ | ✅ | Before the PC game backend (T044): every capability unavailable |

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
