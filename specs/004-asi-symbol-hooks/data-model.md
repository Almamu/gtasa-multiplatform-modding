# Data Model: Entry Hooks from the Symbols File

Entities from [spec.md](./spec.md), with rules from [research.md](./research.md) and
[contracts/hook-registry.md](./contracts/hook-registry.md).

## HookPoint (fixed, per build)

| Field | Type | Rule |
|---|---|---|
| id | `game-init` \| `per-frame` \| `game-shutdown` | one per lifecycle phase |
| targets | list of linker names | ≥ 1; from the PC backend's list (R1) |
| work | what the dispatcher does when it fires | R6 |
| state | `installed` \| `partial` \| `unavailable` | from its targets |
| calls, total_us, max_us | integers | across its targets |
| disabled | bool | set after a fault (R7) |

## HookTarget (per run)

| Field | Type | Rule |
|---|---|---|
| name | linker name | looked up in the symbols table (003) |
| owner | text | who installed it (Principle IV): `core/<point id>` in this feature; later features name the feature or mod |
| address | 32-bit | only from a `found` lookup |
| original | bytes, 16 | the target's first bytes, read before hooking (for the read-back check) |
| trampoline | address | MinHook's, the detour's way back into the original |
| state | `pending` → `installed` \| `refused(reason)` → `removed` \| `restore-failed` | see transitions |

## State transitions (one target)

```text
pending ──lookup not found / code checks fail──► refused(reason)        (no byte changed)
pending ──jump written──► installed ──remove_all──► removed             (bytes == original)
                                    └─restore check fails─► restore-failed (ERROR logged)
```

## Relationships

- A HookPoint has 1..n HookTargets; the registry owns all of them; MinHook owns the trampolines.
- The registry uses the SymbolTable (003) for addresses and the CodePatcher (Windows, MinHook) for writes.
