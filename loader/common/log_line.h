// Loader log-line formatting and a small text builder (C++98, VC7-safe, no CRT stdio, no heap).
// Line format: contracts/log-format.md. Must match core/common/log_format byte for byte.
#ifndef GTASAMF_LOADER_LOG_LINE_H
#define GTASAMF_LOADER_LOG_LINE_H

#include "gtasamf/types.h"

enum gtasamf_log_level {
    GTASAMF_LOG_DEBUG = 0,
    GTASAMF_LOG_INFO = 1,
    GTASAMF_LOG_WARN = 2,
    GTASAMF_LOG_ERROR = 3
};

// Writes one complete line, "<time> <LEVEL> [<component>] <event>: <message>\r\n", into out.
// CR/LF inside message are escaped as the text \r and \n. The message is truncated so the line
// always ends in CRLF; out is NUL-terminated. Returns the line length, or 0 if cap < 3.
gtasamf_size gtasamf_format_log_line(char* out, gtasamf_size cap, const gtasamf_time* t,
                                     int level, const char* component, const char* event,
                                     const char* message);

// Fixed-capacity text builder; overflow is silently truncated.
struct gtasamf_text {
    char buf[768];
    gtasamf_size len;
};

void gtasamf_text_init(gtasamf_text* t);
void gtasamf_text_str(gtasamf_text* t, const char* s);
void gtasamf_text_uint(gtasamf_text* t, gtasamf_u32 v);
void gtasamf_text_hex(gtasamf_text* t, gtasamf_u32 v); // "0x" + 8 hex digits

#endif
