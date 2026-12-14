// Linux/macOS half of the embed glue: the session log under the host's per-user folder
// (<user_dir>/gtasamf/logs, research R9), C stdio appends. No second fallback: user_dir already
// is the per-user location, so an unusable one disables logging.

#define _POSIX_C_SOURCE 200809L
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#endif

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

#include "embed_platform.h"
#include "log_rotation.h"

#define EMBED_PATH_CAP 4096

static FILE* g_log = 0;
static char g_log_path[EMBED_PATH_CAP];

bool embed_take_session_guard() { return true; } // no ASI loaders off Windows

static bool append(char* dst, const char* src)
{
    size_t n = strlen(dst), m = strlen(src);
    if (n + m + 1 > EMBED_PATH_CAP) return false;
    memcpy(dst + n, src, m + 1);
    return true;
}

static bool make_dir(const char* path)
{
    if (mkdir(path, 0755) == 0 || errno == EEXIST) {
        struct stat st;
        return stat(path, &st) == 0 && S_ISDIR(st.st_mode) && access(path, W_OK | X_OK) == 0;
    }
    return false;
}

static bool file_exists(const char* path)
{
    struct stat st;
    return stat(path, &st) == 0;
}

bool embed_open_log(const gtasamf_embed_host* host, bool rotate)
{
    char prev[EMBED_PATH_CAP];
    g_log_path[0] = 0;
    if (!host || !host->user_dir || !host->user_dir[0]) return false;
    char dir[EMBED_PATH_CAP];
    dir[0] = 0;
    if (!append(dir, host->user_dir) || !append(dir, "/gtasamf") || !make_dir(dir) ||
        !append(dir, "/logs") || !make_dir(dir))
        return false;
    prev[0] = 0;
    if (!append(g_log_path, dir) || !append(g_log_path, "/session.log") || !append(prev, dir) ||
        !append(prev, "/session.prev.log")) {
        g_log_path[0] = 0;
        return false;
    }
    if (rotate) {
        gtasamf_rotation_plan_t plan =
            gtasamf_rotation_plan(file_exists(g_log_path), file_exists(prev));
        for (int i = 0; i < plan.count; ++i) {
            if (plan.actions[i] == GTASAMF_ROT_DELETE_PREV) remove(prev);
            else if (plan.actions[i] == GTASAMF_ROT_RENAME_CURRENT_TO_PREV) rename(g_log_path, prev);
        }
    }
    g_log = fopen(g_log_path, "ab");
    if (!g_log) g_log_path[0] = 0;
    return g_log != 0;
}

void embed_log_write(int level, const char* event, const char* message)
{
    if (!g_log) return;
    struct timeval tv;
    gettimeofday(&tv, 0);
    time_t secs = tv.tv_sec;
    struct tm lt;
    localtime_r(&secs, &lt);
    gtasamf_time t;
    t.year = (gtasamf_u16)(lt.tm_year + 1900);
    t.month = (gtasamf_u16)(lt.tm_mon + 1);
    t.day = (gtasamf_u16)lt.tm_mday;
    t.hour = (gtasamf_u16)lt.tm_hour;
    t.minute = (gtasamf_u16)lt.tm_min;
    t.second = (gtasamf_u16)lt.tm_sec;
    t.millisecond = (gtasamf_u16)(tv.tv_usec / 1000);
    char line[1024];
    gtasamf_size n = gtasamf_format_log_line(line, sizeof(line), &t, level, "loader", event, message);
    fwrite(line, 1, n, g_log);
    fflush(g_log); // the core appends to the same file through its own stream
}

void embed_log_close()
{
    if (g_log) fclose(g_log);
    g_log = 0;
}

const gtasamf_u16* embed_log_path_w() { return 0; }
const char* embed_log_path_utf8() { return g_log_path[0] ? g_log_path : 0; }
const gtasamf_u16* embed_exe_dir_w() { return 0; }

void embed_append_exe_path(gtasamf_text* t)
{
    char exe[EMBED_PATH_CAP];
#if defined(__APPLE__)
    uint32_t size = sizeof(exe);
    if (_NSGetExecutablePath(exe, &size) != 0) return;
#else
    ssize_t n = readlink("/proc/self/exe", exe, sizeof(exe) - 1);
    if (n <= 0) return;
    exe[n] = 0;
#endif
    gtasamf_text_str(t, exe);
}

gtasamf_u32 embed_pid() { return (gtasamf_u32)getpid(); }
