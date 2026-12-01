/* Loader <-> core boundary ABI, v1.0 (specs/001-pc-bootstrap/contracts/loader-core-abi.md).
 * Shared by the loader (cl 13.00, C++98) and the core (clang-cl/MSVC, C++20).
 * Must compile as C89 and C++98: plain C types only, no allocation crosses this boundary. */
#ifndef GTASAMF_BOUNDARY_H
#define GTASAMF_BOUNDARY_H

#include <stddef.h>
#include "gtasamf/types.h"

#ifndef GTASAMF_ABI_MAJOR
#define GTASAMF_ABI_MAJOR 1
#endif
#define GTASAMF_ABI_MINOR 0

#if defined(_WIN32)
#define GTASAMF_CDECL __cdecl
#else
#define GTASAMF_CDECL
#endif

#if defined(GTASAMF_BUILDING_CORE) && defined(_WIN32)
#define GTASAMF_CORE_EXPORT __declspec(dllexport)
#else
#define GTASAMF_CORE_EXPORT
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Filled by the loader; valid only during start(). The core copies what it needs. */
typedef struct gtasamf_loader_info {
    gtasamf_u32 struct_size;         /* sizeof(gtasamf_loader_info) as built by the loader */
    gtasamf_u16 abi_major;           /* loader's ABI */
    gtasamf_u16 abi_minor;
    const char* loader_version;      /* semver, UTF-8 */
    const gtasamf_u16* loader_dir;   /* UTF-16, directory holding the loader, no trailing slash */
    const gtasamf_u16* log_path;     /* UTF-16 session log path, or NULL if logging is disabled */
} gtasamf_loader_info;

/* Static, read-only table returned by the core; valid until the core DLL is unloaded. */
typedef struct gtasamf_core_api {
    gtasamf_u32 struct_size;         /* sizeof(gtasamf_core_api) as built by the core */
    gtasamf_u16 abi_major;           /* core's ABI */
    gtasamf_u16 abi_minor;
    const char* core_version;        /* semver, UTF-8, static storage */
    gtasamf_i32 (GTASAMF_CDECL *start)(const gtasamf_loader_info* info);
    void (GTASAMF_CDECL *stop)(void);
} gtasamf_core_api;

/* Sizes of the v1.0 layouts: readers never touch fields past these unless struct_size allows. */
#define GTASAMF_LOADER_INFO_V1_0_SIZE \
    (offsetof(gtasamf_loader_info, log_path) + sizeof(const gtasamf_u16*))
#define GTASAMF_CORE_API_V1_0_SIZE \
    (offsetof(gtasamf_core_api, stop) + sizeof(void (GTASAMF_CDECL *)(void)))

/* Results of start(). Unknown values from a newer core are treated as FAILED. */
#define GTASAMF_START_READY 0
#define GTASAMF_START_REFUSED 1
#define GTASAMF_START_FAILED 2

/* The only symbol the loader looks up in the core. Never NULL, no side effects. */
#define GTASAMF_CORE_QUERY_NAME "gtasamf_core_query"
typedef const gtasamf_core_api* (GTASAMF_CDECL *gtasamf_core_query_fn)(
    gtasamf_u16 loader_abi_major, gtasamf_u16 loader_abi_minor);

GTASAMF_CORE_EXPORT const gtasamf_core_api* GTASAMF_CDECL gtasamf_core_query(
    gtasamf_u16 loader_abi_major, gtasamf_u16 loader_abi_minor);

#ifdef __cplusplus
}
#endif

#endif /* GTASAMF_BOUNDARY_H */
