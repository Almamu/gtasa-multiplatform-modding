// The embed glue: how a host game that links gtasamf starts and stops it (contracts/embed-api.md,
// data-model.md EmbedSession). Like the ASI loader, it only bootstraps the core (constitution
// Principle II): log rotation, the one-session check, the handshake, start and stop.
// C++98 within the loader baseline: no exceptions, no RTTI, no heap.

#include <stdlib.h>

#include "abi_compat.h"
#include "embed_platform.h"
#include "embed_target.h"
#include "gtasamf/boundary.h"
#include "gtasamf/embed.h"
#include "log_line.h"

#ifndef GTASAMF_LOADER_VERSION
#define GTASAMF_LOADER_VERSION "0.0.0"
#endif

enum embed_state { EMBED_IDLE, EMBED_RUNNING, EMBED_STOPPED };

static embed_state g_state = EMBED_IDLE;
static gtasamf_i32 g_result = GTASAMF_START_FAILED;
static const gtasamf_core_api* g_api = 0; // set once start() was called

// 005: the host's RenderWare table, handed to the embedded core (core/common/ui/ui_embed.cpp) before
// it starts; the loader <-> core boundary is unchanged.
extern "C" void gtasamf_ui_embed_set_rw(const gtasamf_embed_rw* rw);
// 006: the host's game table, the same way (core/common/ui/ui_embed.cpp).
extern "C" void gtasamf_ui_embed_set_game(const gtasamf_embed_game* game);
static bool g_log_open = false;
static gtasamf_host_log_fn g_host_log = 0; // the host's logger (1.2), from start to the end of stop
static void* g_host_log_user = 0;

// Entrypoints that stood aside before the session started (US3); logged after SESSION_START.
#define EMBED_MAX_NOTES 4
static char g_note_text[EMBED_MAX_NOTES][512];
static int g_note_count = 0;
static gtasamf_u32 g_notes_dropped = 0;

// Every line the glue logs: appended to session.log (when open) and handed to the host's logger,
// the same text without its CRLF. Written at once: the glue logs only at start and for a DUPLICATE.
static void glue_log(int level, const char* event, const char* message)
{
    gtasamf_time time;
    embed_log_time(&time);
    char line[1024];
    gtasamf_size n = gtasamf_format_log_line(line, sizeof(line), &time, level, "loader", event, message);
    embed_log_append(line, n);
    if (g_host_log && n >= 2) {
        line[n - 2] = 0;
        g_host_log(g_host_log_user, level, line);
    }
}

static void log_text(int level, const char* event, const gtasamf_text* t)
{
    glue_log(level, event, t->buf);
}

static void append_abi(gtasamf_text* t, const char* key, gtasamf_u16 major, gtasamf_u16 minor)
{
    gtasamf_text_str(t, key);
    gtasamf_text_uint(t, major);
    gtasamf_text_str(t, ".");
    gtasamf_text_uint(t, minor);
}

static void format_note(gtasamf_text* t, const char* kind, const char* path)
{
    gtasamf_text_init(t);
    gtasamf_text_str(t, "entrypoint=");
    gtasamf_text_str(t, kind ? kind : "?");
    gtasamf_text_str(t, " path=");
    gtasamf_text_str(t, path ? path : "?");
    gtasamf_text_str(t, " action=\"ignored: the game embeds gtasamf\"");
}

static void copy_text(char* dst, gtasamf_size cap, const char* src)
{
    gtasamf_size i = 0;
    for (; src[i] && i + 1 < cap; ++i) dst[i] = src[i];
    dst[i] = 0;
}

// Called by the Windows export (embed_win32.cpp) when an ASI loader stands aside.
void embed_note_entrypoint(const char* kind, const char* path)
{
    gtasamf_text t;
    format_note(&t, kind, path);
    if (g_state == EMBED_RUNNING && (g_log_open || g_host_log)) {
        log_text(GTASAMF_LOG_WARN, "DUPLICATE", &t);
    } else if (g_state == EMBED_IDLE && g_note_count < EMBED_MAX_NOTES) {
        copy_text(g_note_text[g_note_count++], sizeof(g_note_text[0]), t.buf);
    } else if (g_state == EMBED_IDLE) {
        ++g_notes_dropped;
    }
}

static void flush_notes()
{
    for (int i = 0; i < g_note_count; ++i)
        glue_log(GTASAMF_LOG_WARN, "DUPLICATE", g_note_text[i]);
    if (g_notes_dropped) {
        gtasamf_text t;
        gtasamf_text_init(&t);
        gtasamf_text_str(&t, "entrypoint=? dropped=");
        gtasamf_text_uint(&t, g_notes_dropped);
        log_text(GTASAMF_LOG_WARN, "DUPLICATE", &t);
    }
    g_note_count = 0;
    g_notes_dropped = 0;
}

static const char* field(const gtasamf_embed_host* host, const char* value)
{
    return host && value ? value : "";
}

static gtasamf_i32 finish(gtasamf_i32 rc)
{
    g_result = rc;
    return rc;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_start(const gtasamf_embed_host* host)
{
    if (g_state != EMBED_IDLE) return g_result;
    if (host && host->struct_size < GTASAMF_EMBED_HOST_V1_SIZE) host = 0;
    if (host && host->struct_size >= GTASAMF_EMBED_HOST_V2_SIZE && host->log) {
        g_host_log = host->log;
        g_host_log_user = host->log_user;
    }
    g_state = EMBED_RUNNING;
    atexit(gtasamf_embed_stop);

    gtasamf_text t;
    if (!embed_take_session_guard()) {
        // Another entrypoint runs the session: append to its log, never rotate it (as 001).
        g_state = EMBED_STOPPED;
        bool opened = embed_open_log(host, false);
        glue_log(GTASAMF_LOG_WARN, "DUPLICATE",
                 "entrypoint=embedded action=\"another gtasamf session runs in this process\"");
        if (opened) embed_log_close();
        g_host_log = 0;
        return finish(GTASAMF_START_REFUSED);
    }

    g_log_open = embed_open_log(host, true);
    gtasamf_text_init(&t);
    gtasamf_text_str(&t, "loader=" GTASAMF_LOADER_VERSION);
    append_abi(&t, " abi=", GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR);
    gtasamf_text_str(&t, " entrypoint=embedded target=" GTASAMF_EMBED_TARGET " exe=");
    embed_append_exe_path(&t);
    gtasamf_text_str(&t, " pid=");
    gtasamf_text_uint(&t, embed_pid());
    log_text(GTASAMF_LOG_INFO, "SESSION_START", &t);
    flush_notes();

    // Linked in, so the core can't be missing; the handshake still runs and is logged (FR-002).
    const gtasamf_core_api* api = gtasamf_core_query(GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR);
    if (!api || api->struct_size < GTASAMF_CORE_API_V1_0_SIZE) {
        glue_log(GTASAMF_LOG_ERROR, "CORE_INVALID", "reason=\"bad core api table\"");
        return finish(GTASAMF_START_FAILED);
    }
    gtasamf_abi_result abi =
        gtasamf_abi_check(GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR, api->abi_major, api->abi_minor);
    gtasamf_text_init(&t);
    append_abi(&t, "loader_abi=", GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR);
    append_abi(&t, " core_abi=", api->abi_major, api->abi_minor);
    gtasamf_text_str(&t, " core=");
    gtasamf_text_str(&t, api->core_version);
    gtasamf_text_str(&t, " result=");
    gtasamf_text_str(&t, gtasamf_abi_result_name(abi));
    if (abi != GTASAMF_ABI_OK) {
        log_text(GTASAMF_LOG_ERROR, "HANDSHAKE", &t);
        return finish(GTASAMF_START_FAILED);
    }
    log_text(GTASAMF_LOG_INFO, "HANDSHAKE", &t);

    gtasamf_host_identity identity;
    identity.struct_size = sizeof(identity);
    identity.product = field(host, host ? host->product : 0);
    identity.version = field(host, host ? host->version : 0);
#if defined(GTASAMF_TEST_EMPTY_REVISION)
    identity.revision = "";
#else
    identity.revision = field(host, host ? host->revision : 0);
#endif
    identity.target = GTASAMF_EMBED_TARGET;

    gtasamf_loader_info info;
    info.struct_size = sizeof(info);
    info.abi_major = GTASAMF_ABI_MAJOR;
    info.abi_minor = GTASAMF_ABI_MINOR;
    info.loader_version = GTASAMF_LOADER_VERSION;
    info.loader_dir = embed_exe_dir_w();
    info.log_path = g_log_open ? embed_log_path_w() : 0;
    info.entrypoint = GTASAMF_ENTRYPOINT_EMBEDDED;
    info.host = host ? &identity : 0;
    info.log_path_utf8 = g_log_open ? embed_log_path_utf8() : 0;
    info.host_log = g_host_log;
    info.host_log_user = g_host_log_user;

    gtasamf_ui_embed_set_rw(host && host->struct_size >= GTASAMF_EMBED_HOST_V3_SIZE ? host->rw : 0);
    gtasamf_ui_embed_set_game(host && host->struct_size >= GTASAMF_EMBED_HOST_V4_SIZE ? host->game : 0);
    g_api = api;
    gtasamf_i32 rc = api->start(&info);

    static const char* const names[] = {"ready", "refused", "failed"};
    gtasamf_text_init(&t);
    gtasamf_text_str(&t, "code=");
    gtasamf_text_uint(&t, (gtasamf_u32)rc);
    gtasamf_text_str(&t, " (");
    gtasamf_text_str(&t, rc >= 0 && rc <= 2 ? names[rc] : "failed, unknown code");
    gtasamf_text_str(&t, ")");
    log_text(GTASAMF_LOG_INFO, "STARTUP_RESULT", &t);
    return finish(rc >= 0 && rc <= 2 ? rc : GTASAMF_START_FAILED);
}

extern "C" void GTASAMF_CDECL gtasamf_embed_stop(void)
{
    if (g_state != EMBED_RUNNING) return;
    g_state = EMBED_STOPPED;
    if (g_api) g_api->stop(); // writes the core's last lines before it returns
    g_api = 0;
    embed_log_close();
    g_log_open = false;
    g_host_log = 0; // never called once stop has returned
}
