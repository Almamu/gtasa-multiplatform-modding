# Quickstart & Verification: Entry Hooks from the Symbols File

The runnable validation guide for `004-asi-symbol-hooks`. The in-game section (H1–H7) extends the
PC procedure (001's V1–V10, 003's S1–S8) and is Principle VI's documented procedure (FR-013).

## Prerequisites

- 003's prerequisites: the PC 1.0 US compact exe (`23343eaa…`), an ASI loader (`dinput8.dll`),
  the decomp's `gta_sa.symbols.txt` next to the exe.
- This branch rebased on `main` after 003 merged.

## Build and automated checks

```sh
cmake --preset host && cmake --build --preset host && ctest --preset host   # registry, first-byte checks
cmake --preset pc-release && cmake --build --preset pc-release              # core + loader
ctest --test-dir build/pc-release                                            # tests/pc (wine)
```

Expected: `tests/pc` hooks (through MinHook) naked functions with the game's four real starts:
the dispatcher runs first, results are unchanged, a `jmp`-first one is refused with its bytes
unchanged, removal restores the bytes; `no_game_memory_writes` passes with only
`hook_patch_win32.cpp` (and `third_party/minhook`) allowed.

## In-game verification (H1–H7)

Each run: start the game, at the main menu start a new game, play about 20 s, open the pause menu
and quit the game. Read `gtasamf\logs\session.log` against
[contracts/log-format-delta.md](./contracts/log-format-delta.md).

| # | Setup | Expected |
|---|---|---|
| H1 | Normal install, 10 runs (SC-001) | Four `HOOK … state=installed` lines; `PHASE: point=game-init` once after starting the game, `PHASE: point=per-frame first`, `PHASE: point=game-shutdown` on quitting; `HOOK_REMOVED … restored=yes` for all four, per-frame's `calls` ≤ its `game_frames` and ≥ 98% of it; clean `SHUTDOWN`; the game plays as without gtasamf |
| H2 | H1's per-frame `HOOK_REMOVED` lines (SC-003) | `avg_us` ≤ 100 in every run |
| H3 | No symbols file (SC-004) | Four `HOOK … state=refused reason=symbols-unavailable`; no `PHASE`; game plays normally |
| H4 | A symbols file without the `?Process@CGame@@SAXXZ` line; then one with `?Initialise@CGame@@SA_NPBD@Z` listed twice at different addresses (SC-004) | Only that point refused (`missing` / `ambiguous`); the others installed and firing |
| H5 | H1's sessions (SC-002) | Every `HOOK_REMOVED` says `restored=yes` (the core read the original bytes back) |
| H6 | Another tool's patch on a target (`tests/pc` only: a `jmp`-first function) | Refused `already-patched`, bytes unchanged |
| H7 | 003's S1 and 001's V3 with this core | Unchanged results (an unknown exe logs no `HOOK` line) |

Record the date, commit, exe hash, ASI loader, symbols file and pass/fail for H1–H7 in
`docs/verification/pc-hooks.md` and in the PR.
