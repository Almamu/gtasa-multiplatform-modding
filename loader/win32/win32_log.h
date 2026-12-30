// Minimal append-only session log for the Windows entrypoints (C++98, kernel32
// only, no CRT stdio). Shared by the ASI loader (loader/pc) and the embed glue
// (loader/embed). Works without the core (FR-004); shares the file with the
// core through separate handles.
#ifndef GTASAMF_WIN32_LOG_H
#define GTASAMF_WIN32_LOG_H

#include <windows.h>

#include "log_line.h"

bool loader_log_open(const WCHAR *path);
void loader_log_write(int level, const char *event, const char *message);
// The two halves of loader_log_write, for the embed glue (which also hands the
// line to its host).
void loader_log_time(gtasamf_time *t);
void loader_log_append(const char *line, gtasamf_size n);
void loader_log_close();

// Appends a UTF-16 string to t as UTF-8.
void loader_text_wide(gtasamf_text *t, const WCHAR *w);

#endif
