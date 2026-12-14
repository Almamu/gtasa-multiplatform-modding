#include "win32_paths.h"

#include "log_line.h"
#include "log_rotation.h"
#include "win32_log.h"

static HANDLE g_mutex = NULL;

void win32_wcopy(WCHAR* dst, const WCHAR* src)
{
    int i = 0;
    while (src[i] && i < GTASAMF_PATH_CAP - 1) {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = 0;
}

void win32_wcat(WCHAR* dst, const WCHAR* src)
{
    int i = 0;
    while (dst[i]) ++i;
    win32_wcopy(dst + i, src);
}

bool win32_module_dir(HMODULE m, WCHAR* out)
{
    DWORD n = GetModuleFileNameW(m, out, GTASAMF_PATH_CAP);
    if (n == 0 || n >= GTASAMF_PATH_CAP) return false;
    while (n > 0 && out[n - 1] != L'\\' && out[n - 1] != L'/') --n;
    if (n == 0) return false;
    out[n - 1] = 0;
    return true;
}

bool win32_exists(const WCHAR* path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

static bool open_log_in(const WCHAR* base, WCHAR* log_path, bool rotate)
{
    WCHAR prev[GTASAMF_PATH_CAP];
    win32_wcopy(log_path, base);
    win32_wcat(log_path, L"\\gtasamf");
    CreateDirectoryW(log_path, NULL);
    win32_wcat(log_path, L"\\logs");
    CreateDirectoryW(log_path, NULL);
    win32_wcopy(prev, log_path);
    win32_wcat(prev, L"\\session.prev.log");
    win32_wcat(log_path, L"\\session.log");
    if (rotate) {
        gtasamf_rotation_plan_t plan =
            gtasamf_rotation_plan(win32_exists(log_path), win32_exists(prev));
        for (int i = 0; i < plan.count; ++i) {
            if (plan.actions[i] == GTASAMF_ROT_DELETE_PREV) DeleteFileW(prev);
            else if (plan.actions[i] == GTASAMF_ROT_RENAME_CURRENT_TO_PREV) MoveFileW(log_path, prev);
        }
    }
    return loader_log_open(log_path);
}

void win32_open_session_log(const WCHAR* base_dir, WCHAR* log_path, bool rotate)
{
    WCHAR local[GTASAMF_PATH_CAP];
    if (open_log_in(base_dir, log_path, rotate)) return;
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", local, GTASAMF_PATH_CAP);
    if (n > 0 && n < GTASAMF_PATH_CAP && open_log_in(local, log_path, rotate)) return;
    log_path[0] = 0;
}

bool win32_take_session_mutex()
{
    WCHAR name[64];
    gtasamf_text t;
    gtasamf_text_init(&t);
    gtasamf_text_uint(&t, GetCurrentProcessId());
    win32_wcopy(name, L"Local\\gtasamf.loader.");
    int len = 0;
    while (name[len]) ++len;
    for (gtasamf_size i = 0; i <= t.len; ++i) name[len + i] = (WCHAR)t.buf[i];
    HANDLE m = CreateMutexW(NULL, FALSE, name);
    if (m && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(m);
        return false;
    }
    g_mutex = m;
    return true;
}

void win32_release_session_mutex()
{
    if (g_mutex) CloseHandle(g_mutex);
    g_mutex = NULL;
}
