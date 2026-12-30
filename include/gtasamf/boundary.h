/* Loader <-> core boundary ABI, v1.2
 * (specs/001-pc-bootstrap/contracts/loader-core-abi.md,
 * specs/002-sa-modern-embed/contracts/loader-core-abi-1.1.md and its 1.2
 * section). Shared by the entrypoints (cl 13.00 / any C++98 compiler) and the
 * core (C++20). Must compile as C89 and C++98: plain C types only, no
 * allocation crosses this boundary. */
#ifndef GTASAMF_BOUNDARY_H
#define GTASAMF_BOUNDARY_H

#include "gtasamf/types.h"
#include <stddef.h>

#ifndef GTASAMF_ABI_MAJOR
#define GTASAMF_ABI_MAJOR 1
#endif
#define GTASAMF_ABI_MINOR 2

#if defined(_WIN32)
#define GTASAMF_CDECL __cdecl
#else
#define GTASAMF_CDECL
#endif

/* Only the PC core DLL exports its query; the embedded core is linked into its
 * host. */
#if defined(GTASAMF_BUILDING_CORE) && defined(_WIN32) &&                       \
    !defined(GTASAMF_EMBEDDED)
#define GTASAMF_CORE_EXPORT __declspec(dllexport)
#else
#define GTASAMF_CORE_EXPORT
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Session-log levels (contracts/log-format.md): DEBUG, INFO, WARN, ERROR. */
enum gtasamf_log_level {
  GTASAMF_LOG_DEBUG = 0,
  GTASAMF_LOG_INFO = 1,
  GTASAMF_LOG_WARN = 2,
  GTASAMF_LOG_ERROR = 3
};

/* An embedding host's own logger (1.2). gtasamf calls it with each session-log
 * line it writes: level is a gtasamf_log_level, line is the line exactly as
 * session.log has it, UTF-8, without its CRLF, and valid only during the call.
 * It is called on the thread that logs the line, so it must be thread-safe,
 * must not block (queue the line) and must not call back into gtasamf. */
typedef void(GTASAMF_CDECL *gtasamf_host_log_fn)(void *user, gtasamf_i32 level,
                                                 const char *line);

/* Which entrypoint started the core (1.1). */
#define GTASAMF_ENTRYPOINT_ASI 0u
#define GTASAMF_ENTRYPOINT_EMBEDDED 1u

/* What an embedding host declares it is (1.1). Valid only during start(). */
typedef struct gtasamf_host_identity {
  gtasamf_u32 struct_size; /* sizeof(gtasamf_host_identity) as built by the
                              entrypoint */
  const char *product;     /* UTF-8, e.g. "sa_modern" */
  const char *version;     /* UTF-8, non-empty */
  const char *revision;    /* UTF-8, non-empty, source commit */
  const char *target;      /* UTF-8, the entrypoint's compile-time target */
} gtasamf_host_identity;

/* Filled by the loader; valid only during start(). The core copies what it
 * needs. */
typedef struct gtasamf_loader_info {
  gtasamf_u32
      struct_size; /* sizeof(gtasamf_loader_info) as built by the loader */
  gtasamf_u16 abi_major; /* loader's ABI */
  gtasamf_u16 abi_minor;
  const char *loader_version; /* semver, UTF-8 */
  const gtasamf_u16
      *loader_dir; /* UTF-16, directory holding the loader, no trailing slash */
  const gtasamf_u16
      *log_path; /* UTF-16 session log path, or NULL if logging is disabled */
  /* 1.1 */
  gtasamf_u32 entrypoint; /* GTASAMF_ENTRYPOINT_* */
  const gtasamf_host_identity
      *host; /* NULL unless entrypoint == GTASAMF_ENTRYPOINT_EMBEDDED */
  const char *log_path_utf8; /* UTF-8 session log path (Linux/macOS), or NULL */
  /* 1.2 */
  gtasamf_host_log_fn
      host_log; /* the host's logger, or NULL (always NULL from the ASI) */
  void *host_log_user; /* passed back to host_log as is */
} gtasamf_loader_info;

/* Static, read-only table returned by the core; valid until the core DLL is
 * unloaded. */
typedef struct gtasamf_core_api {
  gtasamf_u32 struct_size; /* sizeof(gtasamf_core_api) as built by the core */
  gtasamf_u16 abi_major;   /* core's ABI */
  gtasamf_u16 abi_minor;
  const char *core_version; /* semver, UTF-8, static storage */
  gtasamf_i32(GTASAMF_CDECL *start)(const gtasamf_loader_info *info);
  void(GTASAMF_CDECL *stop)(void);
} gtasamf_core_api;

/* Sizes of the v1.0 layouts: readers never touch fields past these unless
 * struct_size allows. */
#define GTASAMF_LOADER_INFO_V1_0_SIZE                                          \
  (offsetof(gtasamf_loader_info, log_path) + sizeof(const gtasamf_u16 *))
#define GTASAMF_LOADER_INFO_V1_1_SIZE                                          \
  (offsetof(gtasamf_loader_info, log_path_utf8) + sizeof(const char *))
#define GTASAMF_LOADER_INFO_V1_2_SIZE                                          \
  (offsetof(gtasamf_loader_info, host_log_user) + sizeof(void *))
#define GTASAMF_HOST_IDENTITY_V1_1_SIZE                                        \
  (offsetof(gtasamf_host_identity, target) + sizeof(const char *))
#define GTASAMF_CORE_API_V1_0_SIZE                                             \
  (offsetof(gtasamf_core_api, stop) + sizeof(void(GTASAMF_CDECL *)(void)))

/* Results of start(). Unknown values from a newer core are treated as FAILED.
 */
#define GTASAMF_START_READY 0
#define GTASAMF_START_REFUSED 1
#define GTASAMF_START_FAILED 2

/* The only symbol the loader looks up in the core. Never NULL, no side effects.
 */
#define GTASAMF_CORE_QUERY_NAME "gtasamf_core_query"
typedef const gtasamf_core_api *(GTASAMF_CDECL *gtasamf_core_query_fn)(
    gtasamf_u16 loader_abi_major, gtasamf_u16 loader_abi_minor);

GTASAMF_CORE_EXPORT const gtasamf_core_api *GTASAMF_CDECL
gtasamf_core_query(gtasamf_u16 loader_abi_major, gtasamf_u16 loader_abi_minor);

#ifdef __cplusplus
}
#endif

#endif /* GTASAMF_BOUNDARY_H */
