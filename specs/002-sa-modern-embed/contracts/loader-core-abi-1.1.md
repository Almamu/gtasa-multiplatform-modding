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

## ABI 1.2: the host's logger (gtasamf#4)

`GTASAMF_ABI_MINOR` becomes `2`. Two fields are appended to `gtasamf_loader_info`, and the log
levels move from the loader's `log_line.h` to `boundary.h`:

```c
enum gtasamf_log_level { GTASAMF_LOG_DEBUG = 0, GTASAMF_LOG_INFO = 1, GTASAMF_LOG_WARN = 2,
                         GTASAMF_LOG_ERROR = 3 };
typedef void (GTASAMF_CDECL *gtasamf_host_log_fn)(void* user, gtasamf_i32 level, const char* line);

typedef struct gtasamf_loader_info {
    /* ... 1.0 and 1.1 fields unchanged ... */
    gtasamf_host_log_fn host_log;   /* 1.2: the host's logger, or NULL */
    void* host_log_user;            /* 1.2: passed back to host_log */
} gtasamf_loader_info;

#define GTASAMF_LOADER_INFO_V1_2_SIZE \
    (offsetof(gtasamf_loader_info, host_log_user) + sizeof(void*))
```

- **Who sets it**: the embed glue, from `gtasamf_embed_host.log`. The ASI loader always passes
  NULL.
- **Lifetime**: unlike the other pointers, `host_log` and `host_log_user` stay valid until
  `stop()` returns. The core calls `host_log` with each line it logs, from `start()` to the end
  of `stop()`, and never after.
- **Readers**: a core reads the fields only when `struct_size >= GTASAMF_LOADER_INFO_V1_2_SIZE`.
  A 1.2 core started by a 1.1 loader has no host logger and is otherwise unchanged.
- **Compatibility**: the 1.0 rule. A 1.2 loader needs a 1.2 core (`core-outdated` otherwise); a
  1.2 core accepts 1.0 and 1.1 loaders.
