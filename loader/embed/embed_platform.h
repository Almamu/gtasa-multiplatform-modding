// The platform half of the embed glue (embed_win32.cpp / embed_posix.cpp).
// C++98.
#ifndef GTASAMF_EMBED_PLATFORM_H
#define GTASAMF_EMBED_PLATFORM_H

#include "gtasamf/embed.h"
#include "log_line.h"

// One session per process (Windows: the 001 mutex, shared with the ASI loader;
// POSIX: always true).
bool embed_take_session_guard();

// Chooses the session log (contracts/log-format-delta.md), rotating it when
// asked, and opens it for the glue's own lines. Returns false (logging
// disabled) when no location can be written.
bool embed_open_log(const gtasamf_embed_host *host, bool rotate);
void embed_log_time(gtasamf_time *t); // local time, for the line's timestamp
void embed_log_append(const char *line,
                      gtasamf_size n); // one formatted line; nothing if closed
void embed_log_close();

// The chosen log path for the core: UTF-16 on Windows (NULL elsewhere), UTF-8
// everywhere it is open (NULL when logging is disabled).
const gtasamf_u16 *embed_log_path_w();
const char *embed_log_path_utf8();
const gtasamf_u16 *
embed_exe_dir_w(); // Windows: the exe's folder; NULL elsewhere

void embed_append_exe_path(gtasamf_text *t);
gtasamf_u32 embed_pid();

#endif
