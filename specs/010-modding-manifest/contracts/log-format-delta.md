# Contract: Session Log Format (010 delta)

Extends [001's log format](../../001-pc-bootstrap/contracts/log-format.md), [003's
delta](../../003-asi-symbol-loading/contracts/log-format-delta.md) and every delta after them.
Line format, levels, rotation and every existing event are unchanged; the `SYMBOLS` event gains
one source and its field meanings gain a per-source mapping. No event is added or renamed.

## `SYMBOLS` fields by source file

The event's shape is 003's; which file the result came from shows in `path=`. The fields' meaning
when the result came from the **game manifest** (`*.modding.txt`, spec 010):

| Field | Legacy `*.symbols.txt` (003) | Game manifest `*.modding.txt` (010) |
|---|---|---|
| `state=loaded … build="…"` | the build line after `# ` | `<generator> <target_triple>` from `[manifest]` (either part omitted when the key is absent; both absent → `build="modding format_version=1"`) |
| `revision=` | the build line's `revision` key | `[manifest]`'s `source_revision`, else `none` |
| `state=unavailable reason=mismatch file_sha256=…` | the build line's sha256 | `[manifest]`'s `build_id` |
| `path=` | the legacy file's path | the manifest's path |

All other fields (`symbols=`, `ambiguous=`, `load_ms=`, `reason=`, `line=`, `detail=`, `error=`)
are exactly 003's, for either source.

## Which file a result came from (soft fallback, FR-005)

1. The manifest is tried first. When it loads, the event reports it.
2. When it doesn't load (missing, unreadable, damaged, mismatch), the legacy file is tried; when
   it loads, the event reports it.
3. When neither loads, the event reports the **manifest's** failure when the manifest file exists
   (reason other than `missing`), else the legacy file's failure. With neither file present, the
   reported `path=` is the manifest's (the preferred source).

## Example (PC 1.0, manifest loaded)

```text
2027-01-03T10:00:00.120 INFO  [core] BUILD_DETECTED: source=exe-hash platform=pc-win32-x86 sha256=23343eaa…2419 class=supported name="PC 1.0 US (compact)" … hash_ms=112
2027-01-03T10:00:00.141 INFO  [core] SYMBOLS: state=loaded path=C:\Games\GTA San Andreas\gta_sa.modding.txt symbols=35904 ambiguous=118 build="gtasa-pc-matching i386-pc-windows-msvc" revision=7e0046c968d25a32f5c5fb56305fc1db06096066 load_ms=34
2027-01-03T10:00:00.141 INFO  [core] STARTUP_OUTCOME: ready
```

## Example (damaged manifest, legacy fallback loaded)

```text
2027-01-03T10:00:00.122 INFO  [core] SYMBOLS: state=loaded path=C:\Games\GTA San Andreas\gta_sa.symbols.txt symbols=24927 ambiguous=50 build="gta_sa.exe i386 PE, base 0x400000, fixed, sha256 23343eaa…2419" revision=ea41f44e…582de load_ms=21
```

## Example (damaged manifest, no legacy file)

```text
2027-01-03T10:00:00.122 WARN  [core] SYMBOLS: state=unavailable reason=damaged path=C:\Games\GTA San Andreas\gta_sa.modding.txt line=7 detail="symbol record without rva"
```
