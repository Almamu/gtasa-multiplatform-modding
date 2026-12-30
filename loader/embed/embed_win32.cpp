// Windows half of the embed glue: the 001 log location and mutex
// (loader/win32), and the export an ASI loader looks for in the game exe (002
// research R8). kernel32 only, no CRT stdio.

#define GTASAMF_EMBED_EXPORT_NOTE // embed.h declares
                                  // gtasamf_embed_note_entrypoint dllexport
#include <windows.h>

#include "embed_platform.h"
#include "win32_log.h"
#include "win32_paths.h"

void embed_note_entrypoint(const char *kind, const char *path); // embed.cpp

static WCHAR g_exe_dir[GTASAMF_PATH_CAP];
static WCHAR g_log_w[GTASAMF_PATH_CAP];
static char g_log_utf8[GTASAMF_PATH_CAP * 3];

bool embed_take_session_guard() { return win32_take_session_mutex(); }

bool embed_open_log(
    const gtasamf_embed_host * /*host: Windows uses the exe's folder*/,
    bool rotate) {
  g_log_w[0] = 0;
  g_log_utf8[0] = 0;
  if (!win32_module_dir(NULL, g_exe_dir))
    return false;
  win32_open_session_log(g_exe_dir, g_log_w, rotate);
  if (!g_log_w[0])
    return false;
  if (WideCharToMultiByte(CP_UTF8, 0, g_log_w, -1, g_log_utf8,
                          sizeof(g_log_utf8), NULL, NULL) <= 0)
    g_log_utf8[0] = 0;
  return true;
}

void embed_log_time(gtasamf_time *t) { loader_log_time(t); }
void embed_log_append(const char *line, gtasamf_size n) {
  loader_log_append(line, n);
}

void embed_log_close() { loader_log_close(); }

const gtasamf_u16 *embed_log_path_w() {
  return g_log_w[0] ? (const gtasamf_u16 *)g_log_w : 0;
}
const char *embed_log_path_utf8() { return g_log_utf8[0] ? g_log_utf8 : 0; }
const gtasamf_u16 *embed_exe_dir_w() {
  return g_exe_dir[0] ? (const gtasamf_u16 *)g_exe_dir : 0;
}

void embed_append_exe_path(gtasamf_text *t) {
  WCHAR exe[GTASAMF_PATH_CAP];
  DWORD n = GetModuleFileNameW(NULL, exe, GTASAMF_PATH_CAP);
  if (n == 0 || n >= GTASAMF_PATH_CAP)
    return;
  loader_text_wide(t, exe);
}

gtasamf_u32 embed_pid() { return (gtasamf_u32)GetCurrentProcessId(); }

// Exported from the host exe. kernel32 work only, no allocation: safe under the
// loader lock.
extern "C" void GTASAMF_CDECL gtasamf_embed_note_entrypoint(const char *kind,
                                                            const char *path) {
  embed_note_entrypoint(kind, path);
}
