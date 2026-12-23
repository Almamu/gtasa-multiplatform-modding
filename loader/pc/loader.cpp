// gtasamf.asi: the PC loader. Its only job is to bootstrap the core (constitution Principle II):
// rotate the session log, load gtasamf-core.dll next to itself, check the ABI and start it.
// It never modifies the game, and DllMain always returns TRUE so the game always starts (FR-020).
// C++98 for VS.NET 2002 (cl 13.00): no exceptions, no CRT stdio, kernel32 only.

#include <windows.h>

#include "abi_compat.h"
#include "gtasamf/boundary.h"
#include "gtasamf/embed.h"
#include "gtasamf_loader_version.h"
#include "log_line.h"
#include "win32_log.h"
#include "win32_paths.h"

#define PATH_CAP GTASAMF_PATH_CAP

static HMODULE g_core = NULL;
static const gtasamf_core_api* g_api = NULL;

static void log_text(int level, const char* event, const gtasamf_text* t)
{
    loader_log_write(level, event, t->buf);
}

static void append_abi(gtasamf_text* t, const char* key, gtasamf_u16 major, gtasamf_u16 minor)
{
    gtasamf_text_str(t, key);
    gtasamf_text_uint(t, major);
    gtasamf_text_str(t, ".");
    gtasamf_text_uint(t, minor);
}

static void log_load_failure(const WCHAR* core_path)
{
    DWORD code = GetLastError();
    WCHAR msg[256];
    msg[0] = 0;
    FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, code, 0, msg,
                   256, NULL);
    int n = 0;
    while (msg[n]) ++n;
    while (n > 0 && (msg[n - 1] == L'\r' || msg[n - 1] == L'\n' || msg[n - 1] == L' ' ||
                     msg[n - 1] == L'.'))
        msg[--n] = 0;
    gtasamf_text t;
    gtasamf_text_init(&t);
    gtasamf_text_str(&t, "path=");
    loader_text_wide(&t, core_path);
    gtasamf_text_str(&t, " error=");
    gtasamf_text_uint(&t, code);
    gtasamf_text_str(&t, " message=\"");
    loader_text_wide(&t, msg);
    gtasamf_text_str(&t, "\"");
    log_text(GTASAMF_LOG_ERROR, "CORE_LOAD_FAILED", &t);
}

static void reject_core(const char* event, const char* reason)
{
    loader_log_write(GTASAMF_LOG_ERROR, event, reason);
    FreeLibrary(g_core);
    g_core = NULL;
}

static void attach(HMODULE self)
{
    WCHAR loader_dir[PATH_CAP], game_dir[PATH_CAP], log_path[PATH_CAP], core_path[PATH_CAP];
    gtasamf_text t;

    // A game that embeds gtasamf (sa_modern) runs its own session: stand aside and let it record
    // the DUPLICATE (002 research R8). Nothing else is done: no mutex, no log, no core.
    gtasamf_embed_note_fn note =
        (gtasamf_embed_note_fn)GetProcAddress(GetModuleHandleW(NULL), GTASAMF_EMBED_NOTE_NAME);
    if (note) {
        WCHAR self_w[PATH_CAP];
        GetModuleFileNameW(self, self_w, PATH_CAP);
        gtasamf_text_init(&t);
        loader_text_wide(&t, self_w);
        note("asi", t.buf);
        return;
    }
    if (!win32_module_dir(self, loader_dir) || !win32_module_dir(NULL, game_dir)) return;

    // At most one loader per process starts the core (FR-005). Checked before rotating the log.
    if (!win32_take_session_mutex()) {
        win32_open_session_log(game_dir, log_path, false);
        loader_log_write(GTASAMF_LOG_WARN, "DUPLICATE",
                         "entrypoint=asi action=\"another gtasamf session runs in this process\"");
        loader_log_close();
        return;
    }

    win32_open_session_log(game_dir, log_path, true);
    WCHAR self_path[PATH_CAP], exe_path[PATH_CAP];
    GetModuleFileNameW(self, self_path, PATH_CAP);
    GetModuleFileNameW(NULL, exe_path, PATH_CAP);
    gtasamf_text_init(&t);
    gtasamf_text_str(&t, "loader=" GTASAMF_LOADER_VERSION);
    append_abi(&t, " abi=", GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR);
    gtasamf_text_str(&t, " entrypoint=asi target=pc-win32-x86 loader_path=");
    loader_text_wide(&t, self_path);
    gtasamf_text_str(&t, " exe=");
    loader_text_wide(&t, exe_path);
    gtasamf_text_str(&t, " pid=");
    gtasamf_text_uint(&t, GetCurrentProcessId());
    log_text(GTASAMF_LOG_INFO, "SESSION_START", &t);

    win32_wcopy(core_path, loader_dir);
    win32_wcat(core_path, L"\\gtasamf-core.dll");
    if (!win32_exists(core_path)) {
        gtasamf_text_init(&t);
        gtasamf_text_str(&t, "path=");
        loader_text_wide(&t, core_path);
        log_text(GTASAMF_LOG_ERROR, "CORE_NOT_FOUND", &t);
        return;
    }
    g_core = LoadLibraryW(core_path);
    if (!g_core) {
        log_load_failure(core_path);
        return;
    }
    gtasamf_core_query_fn query = (gtasamf_core_query_fn)GetProcAddress(g_core, GTASAMF_CORE_QUERY_NAME);
    if (!query) return reject_core("CORE_INVALID", "reason=\"missing export gtasamf_core_query\"");
    const gtasamf_core_api* api = query(GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR);
    if (!api) return reject_core("CORE_INVALID", "reason=\"gtasamf_core_query returned NULL\"");
    if (api->struct_size < GTASAMF_CORE_API_V1_0_SIZE)
        return reject_core("CORE_INVALID", "reason=\"core api struct_size too small\"");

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
        gtasamf_text_str(&t, abi == GTASAMF_ABI_LOADER_OUTDATED ? " action=\"update the loader\""
                                                                : " action=\"update the core\"");
        return reject_core("HANDSHAKE", t.buf);
    }
    log_text(GTASAMF_LOG_INFO, "HANDSHAKE", &t);

    gtasamf_loader_info info;
    info.struct_size = sizeof(info);
    info.abi_major = GTASAMF_ABI_MAJOR;
    info.abi_minor = GTASAMF_ABI_MINOR;
    info.loader_version = GTASAMF_LOADER_VERSION;
    info.loader_dir = (const gtasamf_u16*)loader_dir;
    info.log_path = log_path[0] ? (const gtasamf_u16*)log_path : NULL;
    info.entrypoint = GTASAMF_ENTRYPOINT_ASI;
    info.host = NULL;
    info.log_path_utf8 = NULL;
    info.host_log = NULL; // 1.2: no host logger in a retail game
    info.host_log_user = NULL;
    gtasamf_i32 rc = api->start(&info);
    g_api = api;

    static const char* const names[] = {"ready", "refused", "failed"};
    gtasamf_text_init(&t);
    gtasamf_text_str(&t, "code=");
    gtasamf_text_uint(&t, (gtasamf_u32)rc);
    gtasamf_text_str(&t, " (");
    gtasamf_text_str(&t, rc >= 0 && rc <= 2 ? names[rc] : "failed, unknown code");
    gtasamf_text_str(&t, ")");
    log_text(GTASAMF_LOG_INFO, "STARTUP_RESULT", &t);
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        attach(instance);
    } else if (reason == DLL_PROCESS_DETACH) {
        // At process exit the core has already detached (reverse load order): never call into it.
        if (!reserved && g_core) {
            if (g_api) g_api->stop();
            FreeLibrary(g_core);
            g_core = NULL;
            g_api = NULL;
        }
        if (!reserved) win32_release_session_mutex();
        loader_log_close();
    }
    return TRUE;
}
