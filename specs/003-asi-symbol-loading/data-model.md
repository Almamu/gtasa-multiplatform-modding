# Data Model: Symbols File Loading on the ASI Path

Entities from [spec.md](./spec.md) (Key Entities), with the rules from
[research.md](./research.md) and [contracts/](./contracts/).

## BuildLine

What the file says it is for (first non-empty line).

| Field | Type | Rule |
|---|---|---|
| exe | text | logged only (R3) |
| arch | text | logged only |
| format | text | logged only |
| base | unsigned 64-bit | from `base 0x…` |
| placement | `fixed` \| `relocatable` | required |
| sha256 | 32 bytes | required, 64 hex digits; must equal the running exe's (FR-005) |
| revision | text, optional | from `, revision <value>`; logged as `none` when absent (R11) |
| raw | text | the line after `# `, logged as `build="…"` |

Unknown `, key value` fields are ignored; a repeated key is damaged.

## Symbol

| Field | Type | Rule |
|---|---|---|
| name | bytes, 1–1024 | the linker's name, no space/tab/control bytes; compared byte for byte |
| address | unsigned 64-bit | as written in the file (hex, 1–16 digits) |

Identical (name, address) lines are one symbol. A name with ≥ 2 addresses is ambiguous.

## SymbolsFile (parser output)

`BuildLine` + the list of `Symbol`s, or a `ParseError { kind, line (0 if none), detail }`
(`kind` ∈ `too_large`, `no_build_line`, `bad_build_line`, `bad_line`, `no_symbols`). Pure: no OS
access.

## ImageRange

`{ base, size }` of the running main module (`GetModuleHandleW(NULL)`, PE `SizeOfImage`).

## SymbolTable

What the core holds after loading.

| Field | Type | Notes |
|---|---|---|
| state | `loaded` \| `unavailable` | |
| reason | `missing` \| `unreadable` \| `mismatch` \| `damaged` | when unavailable |
| names | one contiguous byte buffer | linker names only (R6) |
| entries | sorted array `{name offset, name length, process address, ambiguous flag}` | sorted by name, then address |
| symbol_count, ambiguous_count | integers | logged |
| build | `BuildLine` | logged |
| load_ms | integer | read + parse + sort + checks |

Memory (R6): ≤ 4 MiB for real files (up to 35,000 symbols); for any accepted file, at most the
names' bytes plus 24 bytes a symbol. Released on `stop`.

## LookupResult

`found(address)` \| `missing` \| `ambiguous` \| `unavailable` ([contracts/symbol-lookup.md](./contracts/symbol-lookup.md)).

## State transitions

```text
(core start, supported build) ──load──► loaded ──stop──► released (lookups: unavailable)
                              └─fails─► unavailable(reason) ──stop──► released
(refused / unknown build, or embedded core) ─────────────► never loaded (lookups: unavailable)
(exception / SEH while loading) ─► 001 guard: STARTUP_OUTCOME failed; table unavailable
```

Loading never changes the start-up outcome of a supported build: it stays `ready` unless a fault
escapes (R7).
