#include "log_line.h"

namespace {

struct writer {
    char* out;
    gtasamf_size cap;
    gtasamf_size len;
};

void put(writer* w, char c)
{
    if (w->len < w->cap) w->out[w->len++] = c;
}

void put_str(writer* w, const char* s)
{
    while (s && *s) put(w, *s++);
}

void put_num(writer* w, unsigned v, int width)
{
    char digits[10];
    int n = 0;
    do {
        digits[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v && n < 10);
    while (n < width) digits[n++] = '0';
    while (n) put(w, digits[--n]);
}

const char* level_name(int level)
{
    switch (level) {
    case GTASAMF_LOG_DEBUG: return "DEBUG";
    case GTASAMF_LOG_INFO: return "INFO ";
    case GTASAMF_LOG_WARN: return "WARN ";
    default: return "ERROR";
    }
}

} // namespace

gtasamf_size gtasamf_format_log_line(char* out, gtasamf_size cap, const gtasamf_time* t,
                                     int level, const char* component, const char* event,
                                     const char* message)
{
    if (!out || cap < 3) return 0;
    writer w;
    w.out = out;
    w.cap = cap - 3; // room for CR, LF and NUL
    w.len = 0;
    put_num(&w, t->year, 4);
    put(&w, '-');
    put_num(&w, t->month, 2);
    put(&w, '-');
    put_num(&w, t->day, 2);
    put(&w, 'T');
    put_num(&w, t->hour, 2);
    put(&w, ':');
    put_num(&w, t->minute, 2);
    put(&w, ':');
    put_num(&w, t->second, 2);
    put(&w, '.');
    put_num(&w, t->millisecond, 3);
    put(&w, ' ');
    put_str(&w, level_name(level));
    put_str(&w, " [");
    put_str(&w, component);
    put_str(&w, "] ");
    put_str(&w, event);
    put_str(&w, ": ");
    for (const char* m = message; m && *m; ++m) {
        if (*m == '\r') put_str(&w, "\\r");
        else if (*m == '\n') put_str(&w, "\\n");
        else put(&w, *m);
    }
    out[w.len++] = '\r';
    out[w.len++] = '\n';
    out[w.len] = '\0';
    return w.len;
}

void gtasamf_text_init(gtasamf_text* t)
{
    t->len = 0;
    t->buf[0] = '\0';
}

void gtasamf_text_str(gtasamf_text* t, const char* s)
{
    while (s && *s && t->len + 1 < sizeof(t->buf)) t->buf[t->len++] = *s++;
    t->buf[t->len] = '\0';
}

void gtasamf_text_uint(gtasamf_text* t, gtasamf_u32 v)
{
    char digits[11];
    int n = 0;
    do {
        digits[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v);
    char s[11];
    int i = 0;
    while (n) s[i++] = digits[--n];
    s[i] = '\0';
    gtasamf_text_str(t, s);
}

void gtasamf_text_hex(gtasamf_text* t, gtasamf_u32 v)
{
    static const char hex[] = "0123456789abcdef";
    char s[11];
    s[0] = '0';
    s[1] = 'x';
    for (int i = 0; i < 8; ++i) s[2 + i] = hex[(v >> (28 - 4 * i)) & 0xF];
    s[10] = '\0';
    gtasamf_text_str(t, s);
}
