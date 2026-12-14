# Contract: Session Log Format (delta)

This extends [001's log format](../../001-pc-bootstrap/contracts/log-format.md). The line format,
levels, CRLF line endings, rotation (`session.log` and `session.prev.log`) and all 001 events
are unchanged. Fields are only added.

## Location

| Entrypoint / target | Current session log | Fallback |
|---------------------|---------------------|----------|
| ASI, Windows (001) | `<exe dir>\gtasamf\logs\session.log` | `%LOCALAPPDATA%\gtasamf\logs\` |
| Embedded, Windows | the same | the same |
| Embedded, Linux and macOS | `<user_dir>/gtasamf/logs/session.log` | none: logging disabled |

## Changed events

| Event | Change |
|-------|--------|
| `SESSION_START` | adds `entrypoint=asi\|embedded` and `target=<target>`. The embedded form has no core path |
| `DUPLICATE` | adds `entrypoint=<kind of the yielding entrypoint>` and `action="…"`. The embedded session logs `entrypoint=asi path=<asi path> action="ignored: the game embeds gtasamf"` |
| `BUILD_DETECTED` | the embedded form is `source=declared product=… version=… revision=… target=… class=supported\|refused`. The ASI form gains `source=exe-hash` and is otherwise unchanged |
| `STARTUP_OUTCOME` | the refusal reasons of the declared classification (data-model) |

## Example (sa_modern, Linux x86-64)

```text
2026-12-20T18:02:11.004 INFO  [loader] SESSION_START: loader=0.2.0 abi=1.1 entrypoint=embedded target=linux-x86_64 exe=/home/p/sa_modern/build/linux64/gta_sa pid=88120
2026-12-20T18:02:11.004 INFO  [loader] HANDSHAKE: loader_abi=1.1 core_abi=1.1 core=0.2.0 result=ok
2026-12-20T18:02:11.004 INFO  [core] CORE_START: core=0.2.0 abi=1.1 loader=0.2.0
2026-12-20T18:02:11.005 INFO  [core] BUILD_DETECTED: source=declared product=sa_modern version=v1.4.0 revision=458ff002d target=linux-x86_64 class=supported
2026-12-20T18:02:11.005 INFO  [core] STARTUP_OUTCOME: ready
2026-12-20T18:02:11.005 INFO  [loader] STARTUP_RESULT: code=0 (ready)
2026-12-20T18:09:40.771 INFO  [core] SHUTDOWN: state=ready
```
