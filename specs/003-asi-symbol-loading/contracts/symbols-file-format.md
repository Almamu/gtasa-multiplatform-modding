# Contract: Symbols File (what the core accepts)

The symbols file is the game build's own output (gtasa-windows-matching's and sa_modern's
`tools/linksymbols.py`, documented in their README, "Modding: the symbols file"; reference
revision `2e96fa9bc6f8`). gtasamf never writes or ships one. This contract is what the core
**reads**: the decomp's format, plus the tolerances of [research R2](../research.md).

## Location

`<directory of the running exe>\<exe file name without its extension>.symbols.txt`
(`gta_sa.exe` → `gta_sa.symbols.txt`). No configuration (FR-002).

## Grammar

```text
file        = [BOM] { empty-line } build-line { line }
BOM         = EF BB BF                       ; skipped, only at byte 0
line        = ( empty-line | comment-line | symbol-line )
empty-line  = { SP | HTAB } EOL
comment-line= "#" { any-byte-but-EOL } EOL   ; "#" in the first column
symbol-line = address SP name [ HTAB { any-byte-but-EOL } ] EOL
address     = 1*16 HEXDIG                    ; either case, no "0x"
name        = 1*1024 name-byte               ; not SP, HTAB, CR, LF, or a byte < 0x20 or 0x7F
build-line  = "# " exe SP arch SP format "," SP "base" SP "0x" 1*16 HEXDIG
              "," SP placement "," SP "sha256" SP 64 HEXDIG
              { "," SP key SP value } EOL
placement   = "fixed" | "relocatable"
key, value  = 1*( any byte but SP, ",", CR, LF )
EOL         = LF | CR LF | end of file
```

- `exe`, `arch`, `format` (e.g. `gta_sa.exe i386 PE`) are logged, not checked (R3).
- Known extra field: `revision <value>` (gtasa-windows-matching#46, sa_modern#5810), logged.
  Other keys are ignored. A key given twice is damaged.
- The readable column after the tab is ignored; lookups use the linker name only.

Example (from the decomp's README):

```text
# gta_sa.exe i386 PE, base 0x400000, fixed, sha256 23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419
00401000 MD5Init
0053bc80 ?Initialise@CGame@@SA_NPBD@Z	public: static bool __cdecl CGame::Initialise(char const *)
008cd800 ?ms_lodDistScale@CRenderer@@1MA	protected: static float CRenderer::ms_lodDistScale
```

## Acceptance

The file is used only if **all** hold; otherwise none of it is used (FR-006):

| Check | Failure reason (log) |
|---|---|
| exists | `missing` (with `path=`) |
| can be opened and read | `unreadable` (with the Windows error) |
| ≤ 16 MiB | `damaged detail="larger than 16 MiB"` |
| has a valid build line | `damaged line=<n> detail="build line …"` |
| build line's sha256 = running exe's | `mismatch file_sha256=… exe_sha256=…` |
| every other line matches the grammar | `damaged line=<n> detail="…"` |
| at least one symbol line | `damaged detail="no symbols"` |
| every address (after R4's adjustment) in `[module base, base + SizeOfImage)` | `damaged line=<n> detail="address outside the image"` |

## Meaning

- `fixed`: an address is the address in the process.
- `relocatable`: an address moves by `actual module base - base`.
- Identical lines are one symbol. A name at ≥ 2 different addresses is **ambiguous**. An address
  may carry several names.
