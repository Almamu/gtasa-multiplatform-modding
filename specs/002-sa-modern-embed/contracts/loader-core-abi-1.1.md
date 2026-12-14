# Contract: Loader ↔ Core Boundary ABI 1.1 (delta)

This extends [001's ABI 1.0 contract](../../001-pc-bootstrap/contracts/loader-core-abi.md). Every
1.0 rule still applies: `__cdecl`, C types only, caller-owned memory, `struct_size`-gated
append-only growth, the compatibility rule, and no throwing across the boundary.

`GTASAMF_ABI_MINOR` becomes `1`. `GTASAMF_ABI_MAJOR` stays `1`.

## gtasamf_loader_info: appended fields

```c
#define GTASAMF_ENTRYPOINT_ASI      0u
#define GTASAMF_ENTRYPOINT_EMBEDDED 1u

typedef struct gtasamf_host_identity {
    gtasamf_u32 struct_size;   /* sizeof(gtasamf_host_identity) as built by the entrypoint */
    const char* product;       /* UTF-8, e.g. "sa_modern" */
    const char* version;       /* UTF-8, non-empty */
    const char* revision;      /* UTF-8, non-empty, source commit */
    const char* target;        /* UTF-8, entrypoint's compile-time target (data-model: Target) */
} gtasamf_host_identity;

typedef struct gtasamf_loader_info {
    /* ... v1.0 fields unchanged: struct_size, abi_major, abi_minor, loader_version,
       loader_dir, log_path ... */
    gtasamf_u32 entrypoint;                    /* 1.1: GTASAMF_ENTRYPOINT_* */
    const gtasamf_host_identity* host;         /* 1.1: NULL unless entrypoint == EMBEDDED */
    const char* log_path_utf8;                 /* 1.1: UTF-8 log path, or NULL */
} gtasamf_loader_info;

#define GTASAMF_LOADER_INFO_V1_1_SIZE \
    (offsetof(gtasamf_loader_info, log_path_utf8) + sizeof(const char*))
```

- **Lifetime**: all new pointers are valid only during `start()`, like the 1.0 fields. The core
  copies the strings.
- **Field meanings by platform**:
  - `loader_dir` and `log_path` (UTF-16) are Windows-only. On Linux and macOS they are NULL.
  - On Windows, the embed glue sets both `log_path` and `log_path_utf8`, and the core uses
    `log_path`.
  - The log path to use is chosen per platform. Windows uses `log_path` if the struct carries
    it and it is non-NULL. Other platforms use `log_path_utf8`. If the chosen path is NULL,
    logging is disabled.

## How each core variant reads it

| Variant | `struct_size` < V1_1 | `entrypoint` = ASI | `entrypoint` = EMBEDDED |
|---------|----------------------|--------------------|-------------------------|
| `gtasamf-core.dll` (ASI) | 1.0 behaviour (fingerprint) | 1.0 behaviour | **ignored**: still fingerprints. `host` is never read |
| `gtasamf_embed` (embedded) | `FAILED`, "embedded core needs ABI 1.1 info" | `REFUSED`, "no identity from an embedding host" | classify `host` (data-model: DeclaredClassification) |

## Embedded linking

- In `gtasamf_embed`, `gtasamf_core_query` is an ordinary external C function that the glue calls
  directly. It is not exported from the host executable.
- The handshake still runs and is logged, even though it can't fail in a consistent build.
