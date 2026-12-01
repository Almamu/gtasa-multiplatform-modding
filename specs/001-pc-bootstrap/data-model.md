# Data Model: PC Bootstrap

All entities live in memory for one game session. The only persisted data is the log files and
the build catalog, which is compiled in.

## AbiVersion

| Field | Type | Rules |
|-------|------|-------|
| major | u16 | Bumped on any incompatible boundary change |
| minor | u16 | Bumped on append-only additions |

**Compatibility(loader L, core C)** → `ok` \| `loader-outdated` \| `core-outdated`. The rule is
in [contracts/loader-core-abi.md](./contracts/loader-core-abi.md). It is a pure function and is
host-tested.

## LoaderInfo / CoreApi

The boundary structs, defined in [contracts/loader-core-abi.md](./contracts/loader-core-abi.md).
Validation: `struct_size` ≥ the v1.0 size, and version fields are present.

## BuildFingerprint

| Field | Type | Rules |
|-------|------|-------|
| platform | enum | `pc-win32-x86` in this feature (fixed when the core is compiled) |
| sha256 | 32 bytes | SHA-256 of the executable file on disk |
| pe_timestamp, image_size | u32 | Extra information for the log only; never used to classify |
| hash_ms | u32 | Time taken to hash, logged to support SC-004 |

## BuildCatalogEntry

| Field | Type | Rules |
|-------|------|-------|
| sha256 | 32 bytes | Unique |
| platform | enum | Must match the fingerprint's platform for a hit |
| name | string | Non-empty |
| classification | enum | `supported` \| `unsupported` |
| source | string | Where the hash comes from (constitution Principle III) |

The format is in [contracts/build-catalog-format.md](./contracts/build-catalog-format.md).

## BuildClassification

The result of `classify(fingerprint, catalog)`:

- `supported(entry)`: same platform and hash found with `supported`
- `unsupported(entry)`: hash found with `unsupported`
- `unknown`: no row matches

A pure function, host-tested.

## CoreState (state machine)

```text
            start()                          detection ok + supported
 LOADED ──────────────► DETECTING ─────────────────────────────► READY
                           │  unknown/unsupported                    │
                           ├──────────────────────────► REFUSED      │
                           │  error (I/O, exception)                 │
                           └──────────────────────────► FAILED       │
 READY / REFUSED / FAILED ── stop() or process detach ──► STOPPED ◄──┘
```

- `start()` is accepted only in `LOADED`. A second call returns the current outcome and does
  nothing else.
- Neither `REFUSED` nor `FAILED` ever modifies game memory (FR-013). In this feature, `READY`
  doesn't either (FR-014).
- Each transition writes a log event (see [contracts/log-format.md](./contracts/log-format.md)).

## LoaderOutcome

One of: `LOADED_READY`, `LOADED_REFUSED`, `LOADED_FAILED`, `DUPLICATE`, `CORE_NOT_FOUND`,
`CORE_LOAD_FAILED`, `CORE_INVALID`, `ABI_MISMATCH_LOADER_OUTDATED`, `ABI_MISMATCH_CORE_OUTDATED`.
Every outcome leaves the game running (FR-020).

## LogEntry

| Field | Type | Rules |
|-------|------|-------|
| timestamp | local time, ms | |
| level | enum | DEBUG / INFO / WARN / ERROR |
| component | enum | loader / core |
| event | identifier | From the required-events list |
| message | UTF-8 text | No line breaks (they are escaped) |

Formatting is a pure function and is host-tested. Writing goes through a platform log sink.
