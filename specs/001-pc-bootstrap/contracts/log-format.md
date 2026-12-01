# Contract: Session Log Format

## Location and retention

| File | Meaning |
|------|---------|
| `<game dir>\gtasamf\logs\session.log` | Current session |
| `<game dir>\gtasamf\logs\session.prev.log` | Previous session (replaced at each start) |
| `%LOCALAPPDATA%\gtasamf\logs\…` | Fallback when the game directory is not writable |

`<game dir>` is the directory of the running game executable. The loader creates the directories,
rotates the files, and passes the chosen `session.log` path to the core
(`gtasamf_loader_info.log_path`). If neither location is writable, logging is disabled, and both
sides continue normally.

## Line format

UTF-8 text, CRLF line endings, one entry per line, written with one append per entry:

```text
<timestamp> <LEVEL> [<component>] <event>: <message>
```

- `timestamp`: local time, `YYYY-MM-DDTHH:MM:SS.mmm`
- `LEVEL`: `DEBUG` | `INFO ` | `WARN ` | `ERROR` (padded to 5 characters)
- `component`: `loader` | `core`
- `event`: a stable, upper-snake identifier that tools and tests can match (list below)
- `message`: free text for humans, with key=value details

## Required events

| Event | Component | Level | Details |
|-------|-----------|-------|---------|
| `SESSION_START` | loader | INFO | loader version, ABI, loader path, exe path, pid |
| `DUPLICATE` | loader | WARN | other instance detected |
| `CORE_NOT_FOUND` | loader | ERROR | path searched |
| `CORE_LOAD_FAILED` | loader | ERROR | path, GetLastError, system message |
| `CORE_INVALID` | loader | ERROR | missing export / struct size |
| `HANDSHAKE` | loader | INFO / ERROR | loader ABI, core ABI, core version, result (`ok` / `loader-outdated` / `core-outdated`) |
| `CORE_START` | core | INFO | core version, ABI |
| `BUILD_DETECTED` | core | INFO / WARN | platform, sha256, classification, name (if known), PE timestamp / size (extra info only), hashing time in ms |
| `STARTUP_OUTCOME` | core | INFO / WARN / ERROR | `ready` / `refused` / `failed`, reason |
| `STARTUP_RESULT` | loader | INFO | code received from `start` |
| `SHUTDOWN` | core | INFO | the state the core was in |

## Example (supported build)

```text
2026-12-01T19:25:03.120 INFO  [loader] SESSION_START: loader=0.1.0 abi=1.0 exe=C:\Games\GTASA\gta_sa.exe pid=4120
2026-12-01T19:25:03.124 INFO  [loader] HANDSHAKE: loader_abi=1.0 core_abi=1.0 core=0.1.0 result=ok
2026-12-01T19:25:03.125 INFO  [core] CORE_START: core=0.1.0 abi=1.0
2026-12-01T19:25:03.241 INFO  [core] BUILD_DETECTED: platform=pc-win32-x86 sha256=23343eaa…2419 class=supported name="PC 1.0 US (compact)" hash_ms=112
2026-12-01T19:25:03.241 INFO  [core] STARTUP_OUTCOME: ready
2026-12-01T19:25:03.242 INFO  [loader] STARTUP_RESULT: code=0 (ready)
2026-12-01T19:31:47.008 INFO  [core] SHUTDOWN: state=ready
```
