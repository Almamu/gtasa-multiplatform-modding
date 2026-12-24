# Contract: Hook Registry (core-internal)

The core's single place that changes game code (Principle IV). Internal to the core's PC DLL: not
in the loader↔core ABI, not in the host interface, never reachable by mods, absent from the
embedded core.

## Hook points (this feature)

| Id | Phase | Targets (linker names, research R1) | Fires |
|---|---|---|---|
| `game-init` | game-init | `?Initialise@CGame@@SA_NPBD@Z` | once per game started or loaded |
| `per-frame` | per-frame | `?Process@CGame@@SAXXZ` | once per frame of play |
| `game-shutdown` | game-shutdown | `?Shutdown@CGame@@SA_NXZ`, `?ShutDownForRestart@CGame@@SAXXZ` | once per game torn down |

The list lives in the PC backend (`core/platform/windows/pc_hook_points.cpp`): the names are this
build's (Principle III).

## Operations

- `install_all(lookup)`: for each target, in order: lookup (003) → `found`? → the code checks of
  research R3/R4 → `MH_CreateHook` + `MH_EnableHook` (MinHook writes the jump). Each target ends
  `installed` or `refused(reason)`. Never throws for a refusal. A hook point is `installed` when
  all its targets are, `partial` when some are, `unavailable` when none are.
- `remove_all()`: for each `installed` target, `MH_DisableHook` + `MH_RemoveHook` (MinHook writes
  the original bytes back), then compare them with the bytes read before hooking; ends `removed`
  (or `restore-failed`, logged as an ERROR). Idempotent.
- `fired(id)`: called by the target's detour (the dispatcher); counts, times and runs the phase's work
  (research R6, R7).

## Refusal reasons

`duplicate-target` (the function is already a target of another point: each function belongs to
at most one point), `symbols-unavailable`, `missing`, `ambiguous`, `outside-code` (target not in the exe's executable
section), `already-patched <hex>` (a leading `jmp`/`int3`, R3), `not-main-thread` (R4),
`minhook <status>` (MinHook refused: e.g. `MH_ERROR_UNSUPPORTED_FUNCTION`, `MH_ERROR_MEMORY_ALLOC`).

## Guarantees

- Every target records its owner (`core/<point id>` here), its original bytes, MinHook's
  trampoline and how to remove it (Principle IV).
- A refused target's bytes are never changed.
- MinHook writes the jump with the other threads suspended, and only the main thread runs the
  targets (R4).
- After `remove_all()`, every target's bytes equal the original bytes (checked).
- Only `hook_patch_win32.cpp` may call MinHook or memory-protection APIs
  (`CheckNoGameWrites.cmake`; `third_party/minhook` is the vetted exception).
