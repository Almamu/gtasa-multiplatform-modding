// gtasamf.asi: the PC loader. Its only job is to bootstrap the core (constitution Principle II):
// rotate the session log, load gtasamf-core.dll next to itself, check the ABI and start it.
// It never modifies the game, and DllMain always returns TRUE so the game always starts (FR-020).
// C++98 for VS.NET 2002 (cl 13.00): no exceptions, no CRT stdio, kernel32 only.

#include <windows.h>

#include "abi_compat.h"
#include "gtasamf/boundary.h"
#include "gtasamf_loader_version.h"
#include "log_line.h"
#include "log_rotation.h"
#include "loader_log.h"

#define PATH_CAP 1024

static HMODULE g_core = NULL;
static const gtasamf_core_api* g_api = NULL;
static HANDLE g_mutex = NULL;

static void wcopy(WCHAR* dst, const WCHAR* src)
{
    int i = 0;
    while (src[i] && i < PATH_CAP - 1) {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = 0;
}

static void wcat(WCHAR* dst, const WCHAR* src)
{
    int i = 0;
    while (dst[i]) ++i;
    wcopy(dst + i, src);
}

// Directory part of a module's path, without the trailing backslash.
static bool module_dir(HMODULE m, WCHAR* out)
{
    DWORD n = GetModuleFileNameW(m, out, PATH_CAP);
    if (n == 0 || n >= PATH_CAP) return false;
    while (n > 0 && out[n - 1] != L'\\' && out[n - 1] != L'/') --n;
    if (n == 0) return false;
    out[n - 1] = 0;
    return true;
}

static bool exists(const WCHAR* path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

// Opens <base>\gtasamf\logs\session.log, rotating the previous session first when asked.
static bool open_log_in(const WCHAR* base, WCHAR* log_path, bool rotate)
{
    WCHAR prev[PATH_CAP];
    wcopy(log_path, base);
    wcat(log_path, L"\\gtasamf");
    CreateDirectoryW(log_path, NULL);
    wcat(log_path, L"\\logs");
    CreateDirectoryW(log_path, NULL);
    wcopy(prev, log_path);
    wcat(prev, L"\\session.prev.log");
    wcat(log_path, L"\\session.log");
    if (rotate) {
        gtasamf_rotation_plan_t plan = gtasamf_rotation_plan(exists(log_path), exists(prev));
        for (int i = 0; i < plan.count; ++i) {
            if (plan.actions[i] == GTASAMF_ROT_DELETE_PREV) DeleteFileW(prev);
            else if (plan.actions[i] == GTASAMF_ROT_RENAME_CURRENT_TO_PREV) MoveFileW(log_path, prev);
        }
    }
    return loader_log_open(log_path);
}

// Game directory first, then %LOCALAPPDATA% (FR-019). Leaves log_path empty if both fail.
static void open_log(const WCHAR* game_dir, WCHAR* log_path, bool rotate)
{
    WCHAR local[PATH_CAP];
    if (open_log_in(game_dir, log_path, rotate)) return;
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", local, PATH_CAP);
    if (n > 0 && n < PATH_CAP && open_log_in(local, log_path, rotate)) return;
    log_path[0] = 0;
}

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
    WCHAR mutex_name[64];
    gtasamf_text t;
    if (!module_dir(self, loader_dir) || !module_dir(NULL, game_dir)) return;

    // At most one loader per process starts the core (FR-005). Checked before rotating the log.
    gtasamf_text_init(&t);
    gtasamf_text_uint(&t, GetCurrentProcessId());
    wcopy(mutex_name, L"Local\\gtasamf.loader.");
    int len = 0;
    while (mutex_name[len]) ++len;
    for (gtasamf_size i = 0; i <= t.len; ++i) mutex_name[len + i] = (WCHAR)t.buf[i];
    g_mutex = CreateMutexW(NULL, FALSE, mutex_name);
    if (g_mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = NULL;
        open_log(game_dir, log_path, false);
        loader_log_write(GTASAMF_LOG_WARN, "DUPLICATE",
                         "another gtasamf loader is already active in this process");
        loader_log_close();
        return;
    }

    open_log(game_dir, log_path, true);
    WCHAR self_path[PATH_CAP], exe_path[PATH_CAP];
    GetModuleFileNameW(self, self_path, PATH_CAP);
    GetModuleFileNameW(NULL, exe_path, PATH_CAP);
    gtasamf_text_init(&t);
    gtasamf_text_str(&t, "loader=" GTASAMF_LOADER_VERSION);
    append_abi(&t, " abi=", GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR);
    gtasamf_text_str(&t, " loader_path=");
    loader_text_wide(&t, self_path);
    gtasamf_text_str(&t, " exe=");
    loader_text_wide(&t, exe_path);
    gtasamf_text_str(&t, " pid=");
    gtasamf_text_uint(&t, GetCurrentProcessId());
    log_text(GTASAMF_LOG_INFO, "SESSION_START", &t);

    wcopy(core_path, loader_dir);
    wcat(core_path, L"\\gtasamf-core.dll");
    if (!exists(core_path)) {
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
        if (!reserved && g_mutex) CloseHandle(g_mutex);
        loader_log_close();
    }
    return TRUE;
}
