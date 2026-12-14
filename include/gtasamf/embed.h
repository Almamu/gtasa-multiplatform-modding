/* Embed API: how a host game that links gtasamf (sa_modern) starts and stops it.
 * specs/002-sa-modern-embed/contracts/embed-api.md. Must compile as C89 and C++98. */
#ifndef GTASAMF_EMBED_H
#define GTASAMF_EMBED_H

#include "gtasamf/boundary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct gtasamf_embed_host {
    gtasamf_u32 struct_size;   /* sizeof(gtasamf_embed_host) as built by the host */
    const char* product;       /* UTF-8, "sa_modern" */
    const char* version;       /* UTF-8, the host's release version */
    const char* revision;      /* UTF-8, the host's source commit */
    const char* user_dir;      /* UTF-8 per-user data folder: required on Linux/macOS, ignored on
                                  Windows (may be NULL) */
} gtasamf_embed_host;

#define GTASAMF_EMBED_HOST_V1_SIZE \
    (offsetof(gtasamf_embed_host, user_dir) + sizeof(const char*))

/* Starts the framework once per process: GTASAMF_START_READY / _REFUSED / _FAILED. Never throws,
 * aborts or shows UI; a second call returns the first result. Call it from the thread that runs
 * the game's entry function, before the game's own initialisation. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_start(const gtasamf_embed_host* host);

/* Stops the framework. Idempotent, safe without a prior start; also registered with atexit(). */
void GTASAMF_CDECL gtasamf_embed_stop(void);

#if defined(_WIN32)
/* Exported from the host executable. An ASI loader (ABI >= 1.1) that finds it calls it and stands
 * aside: the embedded session records the DUPLICATE. Safe under the Windows loader lock. */
#if defined(GTASAMF_EMBED_EXPORT_NOTE)
__declspec(dllexport)
#endif
void GTASAMF_CDECL gtasamf_embed_note_entrypoint(const char* kind, const char* path);
#define GTASAMF_EMBED_NOTE_NAME "gtasamf_embed_note_entrypoint"
typedef void (GTASAMF_CDECL *gtasamf_embed_note_fn)(const char* kind, const char* path);
#endif

#ifdef __cplusplus
}
#endif

#endif /* GTASAMF_EMBED_H */
