# Contract: Loader ↔ Core Boundary ABI (v1.0)

> Extended to 1.1 by feature 002 (append-only: entrypoint kind, a host's declared identity, a UTF-8
> log path): [002-sa-modern-embed/contracts/loader-core-abi-1.1.md](../../002-sa-modern-embed/contracts/loader-core-abi-1.1.md).

**Header**: `include/gtasamf/boundary.h`. One header shared by the loader (VC7, C++98 dialect) and
the core (clang-cl/MSVC, C++20). It MUST compile as C89 and as C++98 under cl 13.00. Types come
from `include/gtasamf/types.h` (project-provided fixed-width integers, per the constitution).

## Rules

- **Calling convention**: every function and function pointer is `__cdecl`, written explicitly.
- **Data**: C-compatible only. That means fixed-width integers, `const char*` (UTF-8, NUL-
  terminated), `const gtasamf_u16*` (UTF-16, NUL-terminated, for Windows paths), and plain
  structs. No C++ types, no exceptions, no RTTI.
- **Ownership**: all pointers crossing the boundary point to memory owned by the side that
  provided them, valid for the duration documented below. Neither side frees or keeps the other's
  allocations beyond that.
- **Struct growth**: every struct starts with `struct_size` (bytes). Fields are only ever
  appended (a MINOR ABI change). A reader MUST NOT access fields beyond the `struct_size` it was
  given.
- **Compatibility**: the loader (requiring `L.major`, `L.minor`) and the core (implementing
  `C.major`, `C.minor`) are compatible **if and only if** `L.major == C.major && C.minor >=
  L.minor`. Otherwise, the log reports which side is outdated:
  - `C.major > L.major` → **loader outdated**
  - `C.major < L.major` → **core outdated**
  - `C.major == L.major && C.minor < L.minor` → **core outdated**
- **Errors**: functions never throw or raise across the boundary. The core catches everything
  internally (C++ exceptions and SEH) and returns a status code.

## Exported symbol (core DLL)

```c
/* The only export the loader looks up: GetProcAddress(core, "gtasamf_core_query") */
const gtasamf_core_api* __cdecl gtasamf_core_query(gtasamf_u16 loader_abi_major,
                                                   gtasamf_u16 loader_abi_minor);
```

- Returns a pointer to a static, read-only `gtasamf_core_api`. It is always non-NULL, even when
  incompatible, so the loader can log the core's version. The pointer is valid until the core DLL
  is unloaded.
- It has no side effects: no logging, no I/O, no allocation. It is safe to call under the loader
  lock.

## Types

```c
#define GTASAMF_ABI_MAJOR 1
#define GTASAMF_ABI_MINOR 0

typedef struct gtasamf_core_api {
    gtasamf_u32 struct_size;          /* sizeof(gtasamf_core_api) as built by the core */
    gtasamf_u16 abi_major;            /* core's implemented ABI */
    gtasamf_u16 abi_minor;
    const char* core_version;         /* semver, UTF-8, static storage */
    gtasamf_i32 (__cdecl *start)(const gtasamf_loader_info* info);
    void        (__cdecl *stop)(void);
} gtasamf_core_api;

typedef struct gtasamf_loader_info {
    gtasamf_u32 struct_size;          /* sizeof(gtasamf_loader_info) as built by the loader */
    gtasamf_u16 abi_major;            /* loader's ABI (same values passed to query) */
    gtasamf_u16 abi_minor;
    const char* loader_version;       /* semver, UTF-8 */
    const gtasamf_u16* loader_dir;    /* UTF-16 directory containing the loader, no trailing slash */
    const gtasamf_u16* log_path;      /* UTF-16 full path of the session log the loader opened,
                                         or NULL if logging is disabled */
} gtasamf_loader_info;               /* valid only during the start() call; the core copies
                                         what it needs */
```

## `start` result codes (`gtasamf_i32`)

| Code | Name | Meaning | Loader action |
|------|------|---------|---------------|
| 0 | `GTASAMF_START_READY` | Supported build detected, core ready | Keep core loaded |
| 1 | `GTASAMF_START_REFUSED` | Build unknown or unsupported; nothing modified | Keep core loaded (inactive, so it can log shutdown) |
| 2 | `GTASAMF_START_FAILED` | Internal failure (e.g. could not read exe) | Keep core loaded (inactive) |
| other | | Unknown code from a newer core | Treated as `FAILED` and logged |

On every outcome, the core has already written its own log entries with the reason. The loader
logs only the code it received.

## Lifecycle sequence

```text
ASI loader → LoadLibrary(gtasamf.asi)
  loader DllMain(PROCESS_ATTACH)
    rotate log; log "loader <ver> abi <M.m>"
    duplicate mutex exists?             → log DUPLICATE, return TRUE
    LoadLibraryW(<loader_dir>\gtasamf-core.dll)  fail → log CORE_NOT_FOUND / CORE_LOAD_FAILED, return TRUE
    GetProcAddress("gtasamf_core_query")         fail → log CORE_INVALID, FreeLibrary, return TRUE
    api = query(M, m); check struct_size ≥ v1.0 size and compatibility
                                        incompatible → log ABI_MISMATCH (both versions, who's outdated),
                                                       FreeLibrary, return TRUE
    rc = api->start(&info)              → log outcome code
    return TRUE                          (the loader never fails its own DllMain: the game must continue)

Process exit: core DllMain(PROCESS_DETACH, reserved≠NULL) → core logs "shutdown"
              loader DllMain(PROCESS_DETACH, reserved≠NULL) → logs nothing from the core, no calls into it
Explicit unload: loader DllMain(PROCESS_DETACH, reserved=NULL) → api->stop(); FreeLibrary(core)
```

## Loader-side outcome codes (logged, not crossing the ABI)

`LOADED_READY`, `LOADED_REFUSED`, `LOADED_FAILED`, `DUPLICATE`, `CORE_NOT_FOUND`,
`CORE_LOAD_FAILED` (with the `GetLastError` value and its system message), `CORE_INVALID` (export
missing or `struct_size` too small), `ABI_MISMATCH_LOADER_OUTDATED`,
`ABI_MISMATCH_CORE_OUTDATED`.
