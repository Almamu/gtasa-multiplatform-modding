# Quickstart & Verification: WebAssembly Mod Runtime and the First Modding API

## Build

```sh
cmake --preset host && cmake --build --preset host && ctest --preset host
# mods (needs a clang with the wasm32 target):
cmake -S mods -B build/mods && cmake --build build/mods   # → build/mods/<id>/{mod.wasm,mod.ini,assets}
```

Expected host results:
- the manifest and version checks;
- load order, lifecycle, enable and disable during a running game;
- containment (`test-faults`: invalid module, wrong major, trap, endless loop, 64 MiB memory, bad
  handle, a pointer outside memory);
- settings and saved data (including a damaged `data.bin`);
- the debug menu model;
- the conformance mods calling every v1 function against the fake backend;
- `host_interface_drift` (the generated files match `api/host-interface.json`).

## Retail PC (laptop)

Copy the mod folders into `<game>\mods\`. Read the session log
([contracts/log-format-delta.md](./contracts/log-format-delta.md)).

| # | Steps | Expected |
|---|---|---|
| W1 | Start with the conformance mods (C, C++, Rust, Lua, JavaScript) | `MODS state=available`, `MOD_LOADED` ×5, every capability available, each mod's self-test reports pass through `MOD_LOG` |
| W2 | Start a game, play a minute, quit | `on_game_start` once, `on_frame` each frame (≥ 98% of the game's frames), `on_game_end` once; `MOD_STATS` |
| W3 | `test-faults` with one working mod | each bad mod `MOD_REJECTED` or `MOD_FAULT` once and shown failed; the working one runs; no crash, 10/10 runs (SC-003) |
| W4 | Mods window: disable and enable a running mod in play | effect immediate: its blips and page go and come back; `started_mid_game=1`; the state is kept after a restart |
| W5 | ExGangWars port (C++) | a war can be started against the Aztecas or the Rifa; defensive wars happen outside Ballas/Vagos land; the map colours blend; disabling it restores the game's rules |
| W6 | Collectibles on Radar port (Lua) | tags, snapshots, horseshoes, oysters and unique jumps nearby on the radar; the nearest of each always shown; a collected one disappears |
| W7 | Achievements port (JavaScript) | an achievement unlocks with a notification in play; it's listed on the mod's page; still unlocked after a restart |
| W8 | 10 mods each doing per-frame work | `MOD_STATS` sum ≤ 1 ms per frame on average (SC-002); start ≤ 1 s slower (SC-006) |
| W10 | Developer mode: a script mod with a changed `src/` script; then off | on: `MODS dev_mode=on`, the mod runs the loose script, disable/enable reloads it; off: the packed scripts run and `src/` is ignored |
| W9 | Without the symbols file | `MODS state=available`, game capabilities unavailable, mods told; nothing crashes |

## sa_modern

| # | Steps | Expected |
|---|---|---|
| M1 | Linux x86-64 and i386 (Xvfb), Windows x86/x64 (laptop): W1–W3 with the same mod folders | the same results as retail, from the same `.wasm` files |
| M2 | W5–W7 on Linux x86-64 and Windows x64 | as retail |
| M3 | W4 | as retail |
| M4 | macOS and Linux aarch64 | built and harness-tested in CI only |

Record the results in `docs/verification/pc-mods.md` and `docs/verification/sa-modern-mods.md`.
