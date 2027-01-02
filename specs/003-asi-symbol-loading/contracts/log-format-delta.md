# Contract: Session Log Format (003 delta)

Extends [001's log format](../../001-pc-bootstrap/contracts/log-format.md) and
[002's delta](../../002-sa-modern-embed/contracts/log-format-delta.md). Line format, levels,
rotation and every existing event are unchanged; one event is added (and one test-only event).
Since spec 010 the `SYMBOLS` event can also report a game manifest load — see
[010's delta](../../010-modding-manifest/contracts/log-format-delta.md) for the per-source field
meanings and which file a result came from.

## New events

| Event | Source | Level | When |
|---|---|---|---|
| `SYMBOLS` | core | INFO (loaded) / WARN (unavailable) | ASI path, `supported` build only: once, after `BUILD_DETECTED` and before `STARTUP_OUTCOME` |
| `SYMBOLS_PROBE` | core | INFO / ERROR | only in a core built with `GTASAMF_TEST_SYMBOL_PROBE=ON`, after a loaded `SYMBOLS` |

Not logged for refused or unknown builds (no file is read), nor by the embedded core.

### `SYMBOLS` fields

Loaded:

```text
state=loaded path=<UTF-8 path> symbols=<n> ambiguous=<n> build="<the build line after '# '>" revision=<value|none> load_ms=<n>
```

Unavailable (exactly one reason):

```text
state=unavailable reason=missing path=<path>
state=unavailable reason=unreadable path=<path> error=<Windows error code>
state=unavailable reason=mismatch path=<path> file_sha256=<hex> exe_sha256=<hex>
state=unavailable reason=damaged path=<path> [line=<n>] detail="<what>"
```

### `SYMBOLS_PROBE` fields

```text
<name>=<value>[,<value>…] expected=<value>[,…] <ok|mismatch>   (one event per datum)
```

## Example (PC 1.0, symbols loaded)

```text
2026-12-24T10:00:00.120 INFO  [core] BUILD_DETECTED: source=exe-hash platform=pc-win32-x86 sha256=23343eaa…2419 class=supported name="PC 1.0 US (compact)" … hash_ms=112
2026-12-24T10:00:00.141 INFO  [core] SYMBOLS: state=loaded path=C:\Games\GTA San Andreas\gta_sa.symbols.txt symbols=24927 ambiguous=50 build="gta_sa.exe i386 PE, base 0x400000, fixed, sha256 23343eaa…2419" revision=none load_ms=21
2026-12-24T10:00:00.141 INFO  [core] STARTUP_OUTCOME: ready
```

## Example (file missing)

```text
2026-12-24T10:00:00.122 WARN  [core] SYMBOLS: state=unavailable reason=missing path=C:\Games\GTA San Andreas\gta_sa.symbols.txt
2026-12-24T10:00:00.122 INFO  [core] STARTUP_OUTCOME: ready
```
