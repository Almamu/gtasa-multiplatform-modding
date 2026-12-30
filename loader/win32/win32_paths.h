// Win32 helpers shared by the Windows entrypoints (C++98, kernel32 only):
// paths, the session log location and rotation (contracts/log-format.md), and
// the one-session-per-process mutex.
#ifndef GTASAMF_WIN32_PATHS_H
#define GTASAMF_WIN32_PATHS_H

#include <windows.h>

#define GTASAMF_PATH_CAP 1024

void win32_wcopy(WCHAR *dst, const WCHAR *src);
void win32_wcat(WCHAR *dst, const WCHAR *src);

// Directory of a module (NULL: the exe), without the trailing backslash.
bool win32_module_dir(HMODULE m, WCHAR *out);
bool win32_exists(const WCHAR *path);

// Opens <base>\gtasamf\logs\session.log through win32_log, rotating the
// previous session first when asked; base_dir first, then %LOCALAPPDATA%.
// log_path is left empty if both fail.
void win32_open_session_log(const WCHAR *base_dir, WCHAR *log_path,
                            bool rotate);

// Takes Local\gtasamf.loader.<pid>. Returns false if another entrypoint of this
// process holds it.
bool win32_take_session_mutex();
void win32_release_session_mutex();

#endif
