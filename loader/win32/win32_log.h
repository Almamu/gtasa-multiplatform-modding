// Minimal append-only session log for the loader (C++98, kernel32 only, no CRT stdio).
// Works without the core (FR-004); shares the file with the core through separate handles.
#ifndef GTASAMF_LOADER_LOG_H
#define GTASAMF_LOADER_LOG_H

#include <windows.h>

#include "log_line.h"

bool loader_log_open(const WCHAR* path);
void loader_log_write(int level, const char* event, const char* message);
void loader_log_close();

// Appends a UTF-16 string to t as UTF-8.
void loader_text_wide(gtasamf_text* t, const WCHAR* w);

#endif
