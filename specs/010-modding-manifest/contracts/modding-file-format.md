# Contract: Game Manifest (what the core reads)

The game manifest is the game build's own output (the plugin SDK's game-manifest spec v1,
`sa_modern_plugin_sdk/docs/game-manifest-spec.md`; written by gtasa-windows-matching's
`tools/game_manifest.py` and sa_modern's exporter, reference revision `7e0046c96`). gtasamf never
writes or ships one. This contract is what the core **reads** since spec 010: the spec's
`[manifest]`, `[abi]` and `[symbols]` sections, plus the tolerances below. The layout sections are
skipped (spec 010, FR-008).

## Location

`<directory of the running exe>\<exe file name without its extension>.modding.txt`
(`gta_sa.exe` → `gta_sa.modding.txt`). No configuration (FR-002). Preferred over the legacy
`<…>.symbols.txt` under spec 010's soft fallback (FR-005).

## Grammar (the consumed subset)

```text
file        = { line }
line        = empty-line | comment-line | section-line | setting-line | record-line
empty-line  = { SP | HTAB } EOL
comment-line= "#" { any-byte-but-EOL } EOL           ; full-line comments only
section-line= "[" 1*64 section-char { section-char } "]" EOL
setting-line= key "=" value EOL                       ; inside [manifest] and [abi]
record-line = "symbol" 1*SP symbol-attr { 1*SP symbol-attr } EOL   ; inside [symbols]
symbol-attr = attr-key "=" attr-value
attr-value  = quoted-string | bare-word
quoted-string = '"' { escaped-char | any-byte-but-'"'-or-'\\' } '"'
escaped-char= "\\" ( "\\" | '"' | "n" | "t" )
key, attr-key, section-char, bare-word = 1*( any byte but SP, HTAB, "=", CR, LF )
EOL         = LF | CR LF | end of file
```

- Strings are UTF-8; the escapes are exactly `\\`, `\"`, `\n`, `\t` (the v1 spec's set). Any
  other escape, an unterminated string or a control character (< 0x20 except as escaped, 0x7F) in
  a string is damaged.
- `rva`, `image_base` are `0x` hexadecimal; `relocatable` is `true` or `false`.
- Section and key names are case-sensitive.

## Sections the core consumes

### `[manifest]` — singleton keys, each at most once

| Key | Required | Read as |
|---|---|---|
| `format_version` | yes | must be `1`; anything else is damaged (`unsupported format_version`) |
| `build_id` | yes | 64 hexadecimal characters, the exe's SHA-256 (FR-006) |
| `generator` | no | logged (the `build=` field, with `target_triple`) |
| `target_triple` | no | logged (the `build=` field, with `generator`) |
| `source_revision` | no | logged (the `revision=` field; absent → `none`) |

Other keys (`generator_version`, `game`, `debug_info`, `symbols_complete`, `layout_complete`,
future ones) are accepted and ignored. A consumed key given twice is damaged.

### `[abi]` — singleton keys, each at most once

| Key | Required | Read as |
|---|---|---|
| `image_base` | yes | `0x` hexadecimal; the base RVAs are relative to |
| `relocatable` | yes | `true`/`false`; the address semantics (FR-009) |

Other keys (`os`, `arch`, `exe_format`, `pointer_size`, `endian`, …) are accepted and ignored. A
consumed key given twice is damaged.

### `[symbols]` — repeated `symbol` records

```text
symbol rva=0x16e210 name="?FindPlayerPed@@YAPAVCPlayerPed@@H@Z" kind=unknown section=".text"
symbol rva=0x1000 name="_MD5Init" kind=unknown section=".text" key="MD5Init"
```

- Required attributes: `rva` (`0x` hexadecimal) and `name` (a quoted string). A record without
  either, with a malformed value, or with an attribute without `=` is damaged, with its line.
- `key` (a quoted string), when present, is the symbol's stable lookup key: it indexes the same
  address as `name` (FR-010), exactly like the legacy file's `key:` field. A `key` equal to the
  `name` indexes once.
- Every other attribute (`kind`, `size`, `binding`, `visibility`, `section`, `type`, `owner`,
  `access`, `readable`, future ones) is accepted and ignored. An attribute may appear twice; the
  first `rva`/`name`/`key` wins and the repeats are ignored (a repeated *singleton section key*
  is damaged; a repeated record attribute is not).
- Sections may appear in any order and repeat; `symbol` records count only inside `[symbols]`.

### Everything else

- Other sections (`[type …]`, `[function …]`, `[vtable …]`, `[global …]`, unknown ones): their
  lines are skipped without validation, up to the next section line.
- Inside a consumed section, a line that is none of blank, comment, section, `key=value` or
  (in `[symbols]`) a `symbol` record is damaged, with its line.
- A `symbol` record outside `[symbols]` is damaged (it is a record line in a section that has no
  records).

## Acceptance

The file is used only if **all** hold; otherwise none of it is used (FR-007), and spec 010's
fallback tries the legacy file:

| Check | Failure reason (log) |
|---|---|
| exists | `missing` (with `path=`) |
| can be opened and read | `unreadable` (with the Windows error) |
| ≤ 16 MiB | `damaged detail="larger than 16 MiB"` |
| has `[manifest]` with `format_version=1` and a valid `build_id` | `damaged line=<n> detail="…"` |
| `build_id` = running exe's SHA-256 | `mismatch file_sha256=… exe_sha256=…` |
| has `[abi]` with valid `image_base` and `relocatable` | `damaged line=<n> detail="…"` |
| has `[symbols]` with at least one valid record, and every consumed line matches the grammar | `damaged line=<n> detail="…"` |
| every address (after FR-009's adjustment) in `[module base, base + SizeOfImage)` | `damaged line=<n> detail="address outside the image"` |

## Meaning

- Every address in the file is an **RVA**, relative to `image_base` (the v1 spec's address
  semantics):
  - `relocatable=true`: runtime address = actual module base + RVA.
  - `relocatable=false`: runtime address = `image_base` + RVA.
- Identical records (same name and RVA) are one symbol. A name or key at ≥ 2 different RVAs is
  **ambiguous**. An RVA may carry several names.
- `build_id` is the exe's SHA-256, so the mismatch check is 003's FR-005 with the manifest's
  identity in place of the build line's.

## Keys

The v1 spec's optional `key` attribute is the same idea as the legacy file's `key:` field (003's
contract, Keys): a stable lookup name that doesn't change when a member's access, `static`,
`virtual`, return type or calling convention does. The core names the symbols it needs by
`GTASAMF_SYMBOL(key, decorated)` and looks the key up first, the decorated linker name second —
so a manifest without keys (the decomp's current export) resolves by the decorated name, and one
with keys keeps working when a decompilation tidying renames a decorated symbol. A key at two
RVAs is ambiguous, as a name is.
