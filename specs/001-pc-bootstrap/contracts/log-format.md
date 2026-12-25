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

UTF-8 text, CRLF line endings, one entry per line. Lines are appended whole, and never split or
interleaved with another's (since gtasamf#4, the core's lines logged while the game runs are
written by a thread of the log's own, several whole lines per append; each line's timestamp is
still the moment it was logged):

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
| `LOG_DROPPED` | core | WARN | `lines=<n>`: lines the log's full queue dropped before this one (gtasamf#4) |

## Example (supported build)

Since 002 (ABI 1.1), `SESSION_START` also carries `entrypoint=` and `target=`, `BUILD_DETECTED` starts with
`source=`, and `DUPLICATE` carries `entrypoint=` and `action=`. See
[002's additions](../../002-sa-modern-embed/contracts/log-format-delta.md).

Since 003, a supported build on the ASI path also logs one `SYMBOLS` line (the game's symbols
file, loaded or why not) between `BUILD_DETECTED` and `STARTUP_OUTCOME`. See
[003's additions](../../003-asi-symbol-loading/contracts/log-format-delta.md).

Since 004, that build also logs one `HOOK` line per lifecycle hook after `SYMBOLS`, `PHASE` lines as
the game reaches game-init, per-frame (first call) and game-shutdown, and one `HOOK_REMOVED` line per
hook before `SHUTDOWN`. See [004's additions](../../004-asi-symbol-hooks/contracts/log-format-delta.md).

Since 005, a session also logs one `UI` line (the menu notice and UI available, or why not): on the
ASI path after the `HOOK` lines, on sa_modern before `STARTUP_OUTCOME`; then `UI_OPEN`, `UI_CLOSE`
and `UI_PANEL_FAULT` as they happen, and `UI_STATS` before `SHUTDOWN`. See
[005's additions](../../005-pause-menu-ui/contracts/log-format-delta.md).

Since 006, a session also logs the mod runtime: one `MODS` line after `UI` (available, the
languages, developer mode, how many mod folders), `MOD_CAPABILITY`, and per mod `MOD_FOUND`, then
`MOD_LOADED` or `MOD_REJECTED`; in play `MOD_LOG`, `MOD_ENABLED`/`MOD_DISABLED` and `MOD_FAULT` as
they happen; at the end `MOD_UNLOADED` and `MOD_STATS` before `SHUTDOWN`. `HOOK` lines gain
`kind=replace` for the gang-war policy. See
[006's additions](../../006-wasm-mod-runtime/contracts/log-format-delta.md).

```text
2026-12-01T19:25:03.120 INFO  [loader] SESSION_START: loader=0.1.0 abi=1.0 entrypoint=asi target=pc-win32-x86 exe=C:\Games\GTASA\gta_sa.exe pid=4120
2026-12-01T19:25:03.124 INFO  [loader] HANDSHAKE: loader_abi=1.0 core_abi=1.0 core=0.1.0 result=ok
2026-12-01T19:25:03.125 INFO  [core] CORE_START: core=0.1.0 abi=1.0
2026-12-01T19:25:03.241 INFO  [core] BUILD_DETECTED: source=exe-hash platform=pc-win32-x86 sha256=23343eaa…2419 class=supported name="PC 1.0 US (compact)" hash_ms=112
2026-12-01T19:25:03.241 INFO  [core] STARTUP_OUTCOME: ready
2026-12-01T19:25:03.242 INFO  [loader] STARTUP_RESULT: code=0 (ready)
2026-12-01T19:31:47.008 INFO  [core] SHUTDOWN: state=ready
```
