# Contract: Symbol Lookup (core-internal)

The lookup later core features use to find game functions and data by name (FR-009, FR-010). It
is **internal to the core**: not part of the loader↔core ABI, not part of the host interface, and
never reachable by mods (Principle VII: mods never receive game addresses).

## Operation

`lookup(name) → result`

| Result | When | Address |
|---|---|---|
| `found` | the table is loaded and lists `name` at exactly one address | the address in the running process (after R4's adjustment) |
| `missing` | the table is loaded and doesn't list `name` | none |
| `ambiguous` | the table is loaded and lists `name` at two or more addresses | none |
| `unavailable` | no table: the file was missing, unreadable, mismatched or damaged; the build wasn't `supported`; the core is the embedded variant; or the core has stopped | none |

- `name` is compared byte for byte with the file's linker name: case-sensitive, no trimming, no
  demangling.
- No result other than `found` carries an address, and there is no fallback address (FR-010).
- Looking up reads only the table, never game memory (FR-011).
- Valid from the end of `start` until `stop` begins. After `stop`, every lookup is `unavailable`
  and the table is released.
- Called on the thread that called `start` (no locking in this feature; later features that look
  up from other threads document their rule then, Principle IV).

## Capability rule (Principle III)

A later feature whose symbol isn't `found` reports its capability as unavailable on that build.
In this feature, the `SYMBOLS` log line is the report: `state=unavailable` means every
symbol-dependent capability is unavailable.
