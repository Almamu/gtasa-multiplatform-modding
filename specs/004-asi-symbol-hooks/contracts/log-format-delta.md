# Contract: Session Log Format (004 delta)

Extends [001's log format](../../001-pc-bootstrap/contracts/log-format.md) and the 002/003 deltas.
Line format, levels, rotation and existing events are unchanged. ASI path only.

## New events

| Event | Level | When | Fields |
|---|---|---|---|
| `HOOK` | INFO / WARN | at start, after `SYMBOLS`, before `STARTUP_OUTCOME`, one per target | `point=<id> owner=<owner> function=<linker name> address=0x<hex> state=installed` or `state=refused reason=<reason>` |
| `PHASE` | INFO | when game-init or game-shutdown fires; per-frame's first call only | `point=<id> [first]` |
| `HOOK_FAULT` | ERROR | the framework's work at a point failed (once per point) | `point=<id> fault=<exception or SEH code> action=disabled` |
| `HOOK_REMOVED` | INFO / ERROR | at stop, one per installed target | `point=<id> owner=<owner> function=<name> calls=<n> avg_us=<n> max_us=<n> restored=yes\|no`; per-frame also `game_frames=<n>` (the frame counter's increase between its first and last call) |

With symbols unavailable, each target logs `state=refused reason=symbols-unavailable`.

## Example (PC 1.0, a new game started and quit)

```text
… [core] SYMBOLS: state=loaded … symbols=27353 …
… [core] HOOK: point=game-init owner=core/game-init function=?Initialise@CGame@@SA_NPBD@Z address=0x0053bc80 state=installed
… [core] HOOK: point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ address=0x0053bee0 state=installed
… [core] HOOK: point=game-shutdown owner=core/game-shutdown function=?Shutdown@CGame@@SA_NXZ address=0x0053c900 state=installed
… [core] HOOK: point=game-shutdown owner=core/game-shutdown function=?ShutDownForRestart@CGame@@SAXXZ address=0x0053c550 state=installed
… [core] STARTUP_OUTCOME: ready
… [core] PHASE: point=game-init
… [core] PHASE: point=per-frame first
… [core] PHASE: point=game-shutdown
… [core] HOOK_REMOVED: point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ calls=1834 game_frames=1834 avg_us=1 max_us=12 restored=yes
… [core] SHUTDOWN: state=ready
```
