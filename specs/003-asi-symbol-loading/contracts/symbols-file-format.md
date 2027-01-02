# Contract: Symbols File (what the core accepts)

The symbols file is the game build's own output (gtasa-windows-matching's and sa_modern's
`tools/linksymbols.py`, documented in their README, "Modding: the symbols file"; reference
revision `2e96fa9bc6f8`). gtasamf never writes or ships one. This contract is what the core
**reads**: the decomp's format, plus the tolerances of [research R2](../research.md).

Since spec 010 the core prefers the SDK v1 game manifest (`<exe>.modding.txt`,
[010's contract](../../010-modding-manifest/contracts/modding-file-format.md)) and reads this
legacy file only as the fallback under [010's soft fallback](../../010-modding-manifest/spec.md)
(FR-005); everything below is unchanged for that fallback.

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
symbol-line = address SP name { HTAB field } EOL
field       = key-field | readable
key-field   = "key:" 1*1024 key-byte          ; see Keys
key-byte    = any byte but HTAB, CR, LF
readable    = { any byte but HTAB, CR, LF }  ; the demangled form; ignored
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
- The readable column is ignored. A `key:` field gives the symbol's key (see Keys); lookups find a
  symbol by its linker name or its key.

Example (from the decomp's README):

```text
# gta_sa.exe i386 PE, base 0x400000, fixed, sha256 23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419
00401000 MD5Init
0053bc80 ?Initialise@CGame@@SA_NPBD@Z	public: static bool __cdecl CGame::Initialise(char const *)	key:CGame::Initialise(char const*)
008cd800 ?ms_lodDistScale@CRenderer@@1MA	protected: static float CRenderer::ms_lodDistScale	key:CRenderer::ms_lodDistScale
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

## Keys

A decorated name changes with things that don't change the symbol: cl encodes a member's access (a
public static datum is `@@2`, a private one `@@0`; a public method `QAE`, a private one `AAE`), its
`static` or `virtual`, the return type and the calling convention. A decompilation tidying a header
(making a member public) would rename a symbol the core uses, and the capability would go unavailable.
So each symbol line may carry a **key**, written by the decompilation's exporter (gtasa-windows-matching
`tools/symbolkey.py`; gtasa-android-matching and gtasa-ps2-matching follow the same rule), and the core
names the symbols it needs by key, with the decorated name as a fallback for files without keys
(`GTASAMF_SYMBOL(key, decorated)`, core/common/symbol_table.h).

**The rule**, applied to the demangled form (llvm-undname for cl's names, llvm-cxxfilt for Itanium's):

1. Left out: the access (`public: ` `protected: ` `private: `), `static `, `virtual `, the return
   type, the calling convention (`__cdecl` `__stdcall` `__thiscall` `__fastcall` `__vectorcall`
   `__clrcall`), `__ptr64`, and the `class ` `struct ` `union ` `enum ` keywords in types.
2. `(void)` is `()`; cl's `__int64` is `long long` (`unsigned __int64`: `unsigned long long`).
3. Spaces: one, and only between two characters that can be in a name (letters, digits, `_`).
4. A datum is its qualified name; a function its qualified name, `(`, its parameters, `)`, then
   ` const` for a const method. An `operator` name keeps its own spelling (`operator new`).
5. No key: cl's special names (`` `vftable' ``, deleting destructors, `` `string' ``...) and
   Itanium's (`vtable for`, `typeinfo for`, `guard variable for`, thunks); a name the demangler
   can't read. One key names one address: where the rule gives one key for several (Itanium's
   constructor and destructor variants), the complete-object one (C1, D1) keeps it, else none.
6. A C name (not decorated) is its own key.

| Linker name | Key |
|---|---|
| `?LoadCdDirectory@CStreaming@@SAXPBDH@Z` | `CStreaming::LoadCdDirectory(char const*,int)` |
| `_ZN10CStreaming15LoadCdDirectoryEPKci` | `CStreaming::LoadCdDirectory(char const*,int)` |
| `?ms_files@CStreaming@@0PAUCStreamingFile@@A` | `CStreaming::ms_files` |
| `?Magnitude@CVector@@QBEMXZ` | `CVector::Magnitude() const` |
| `??2@YAPAXI@Z` | `operator new(unsigned int)` |
| `RwStreamOpen` | `RwStreamOpen` |

A key is a name for lookups: the same rules apply (a key at two addresses is ambiguous). A key still
changes when a parameter's real type does (an `int` becoming `unsigned int`); that's a different
function to the core, and the capability is reported unavailable until the core is updated.
