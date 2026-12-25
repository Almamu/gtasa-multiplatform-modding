/* gtasamf guest runtime (see gtasamf_rt.h). Freestanding: clang provides only stdint/stddef/stdarg. */
#include "gtasamf_rt.h"

#include <gtasamf/mod/gtasamf.h>

/* ---- memory ------------------------------------------------------------------------------------
 * A first-fit free list of blocks, each with a header holding its size (payload bytes, a multiple
 * of 8) and whether it's free. New space comes from the end of the heap (__heap_base onwards),
 * growing the memory a page at a time. Freed neighbours are merged when walking the list. */

extern unsigned char __heap_base;

typedef struct block {
    size_t size;          /* payload bytes */
    size_t free;          /* 1 free, 0 used */
    struct block* next;   /* next block in address order */
    size_t pad;           /* keeps the payload 16-byte aligned on wasm32 */
} block;

static block* g_first = 0;
static block* g_last = 0;
static unsigned char* g_brk = 0; /* end of the blocks */

#define WASM_PAGE 65536u

static size_t align8(size_t n) { return (n + 7u) & ~(size_t)7u; }

static int ensure(unsigned char* end)
{
    size_t have = __builtin_wasm_memory_size(0) * WASM_PAGE;
    if ((size_t)end <= have) return 1;
    size_t need = (size_t)end - have;
    size_t pages = (need + WASM_PAGE - 1) / WASM_PAGE;
    return __builtin_wasm_memory_grow(0, pages) != (size_t)-1;
}

void* malloc(size_t size)
{
    if (size == 0) size = 1;
    size = align8(size);
    if (!g_brk) g_brk = (unsigned char*)(((size_t)&__heap_base + 15u) & ~(size_t)15u);
    for (block* b = g_first; b; b = b->next) {
        while (b->free && b->next && b->next->free) { /* merge free neighbours */
            if (b->next == g_last) g_last = b;
            b->size += sizeof(block) + b->next->size;
            b->next = b->next->next;
        }
        if (b->free && b->size >= size) {
            if (b->size >= size + sizeof(block) + 16) { /* split */
                block* rest = (block*)((unsigned char*)(b + 1) + size);
                rest->size = b->size - size - sizeof(block);
                rest->free = 1;
                rest->next = b->next;
                if (g_last == b) g_last = rest;
                b->next = rest;
                b->size = size;
            }
            b->free = 0;
            return b + 1;
        }
    }
    unsigned char* end = g_brk + sizeof(block) + size;
    if (!ensure(end)) return 0;
    block* b = (block*)g_brk;
    b->size = size;
    b->free = 0;
    b->next = 0;
    if (g_last) g_last->next = b;
    else g_first = b;
    g_last = b;
    g_brk = end;
    return b + 1;
}

void free(void* ptr)
{
    if (ptr) ((block*)ptr - 1)->free = 1;
}

void* calloc(size_t count, size_t size)
{
    if (size && count > (size_t)-1 / size) return 0;
    void* p = malloc(count * size);
    if (p) memset(p, 0, count * size);
    return p;
}

void* realloc(void* ptr, size_t size)
{
    if (!ptr) return malloc(size);
    block* b = (block*)ptr - 1;
    if (b->size >= size) return ptr;
    void* n = malloc(size);
    if (!n) return 0;
    memcpy(n, ptr, b->size);
    free(ptr);
    return n;
}

/* Exported for hosts that need to place data in the mod's memory (language runtimes' loaders). */
GTASAMF_EXPORT("gtasamf_alloc") void* gtasamf_alloc(uint32_t size) { return malloc(size); }

/* ---- mem* / str* -------------------------------------------------------------------------------- */

void* memcpy(void* dst, const void* src, size_t n)
{
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;
    while (n--) *d++ = *s++;
    return dst;
}

void* memmove(void* dst, const void* src, size_t n)
{
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;
    if (d < s) {
        while (n--) *d++ = *s++;
    } else {
        d += n;
        s += n;
        while (n--) *--d = *--s;
    }
    return dst;
}

void* memset(void* dst, int c, size_t n)
{
    unsigned char* d = (unsigned char*)dst;
    while (n--) *d++ = (unsigned char)c;
    return dst;
}

int memcmp(const void* a, const void* b, size_t n)
{
    const unsigned char* x = (const unsigned char*)a;
    const unsigned char* y = (const unsigned char*)b;
    for (; n; --n, ++x, ++y)
        if (*x != *y) return *x < *y ? -1 : 1;
    return 0;
}

size_t strlen(const char* s)
{
    size_t n = 0;
    while (s[n]) ++n;
    return n;
}

int strcmp(const char* a, const char* b)
{
    while (*a && *a == *b) ++a, ++b;
    return (unsigned char)*a - (unsigned char)*b;
}

int strncmp(const char* a, const char* b, size_t n)
{
    for (; n; --n, ++a, ++b) {
        if (*a != *b) return (unsigned char)*a - (unsigned char)*b;
        if (!*a) return 0;
    }
    return 0;
}

char* strncpy(char* dst, const char* src, size_t n)
{
    size_t i = 0;
    for (; i < n && src[i]; ++i) dst[i] = src[i];
    for (; i < n; ++i) dst[i] = 0;
    return dst;
}

/* ---- formatting --------------------------------------------------------------------------------- */

typedef struct {
    char* buf;
    size_t size;
    size_t len;
} out_t;

static void put(out_t* o, char c)
{
    if (o->len + 1 < o->size) o->buf[o->len] = c;
    ++o->len;
}

static void put_padded(out_t* o, const char* s, size_t n, int width, int left, char pad)
{
    int fill = width > (int)n ? width - (int)n : 0;
    if (!left)
        while (fill-- > 0) put(o, pad);
    for (size_t i = 0; i < n; ++i) put(o, s[i]);
    if (left)
        while (fill-- > 0) put(o, ' ');
}

static size_t utoa(unsigned long long v, unsigned base, int upper, char* tmp)
{
    const char* digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    char rev[24];
    size_t n = 0;
    do {
        rev[n++] = digits[v % base];
        v /= base;
    } while (v);
    for (size_t i = 0; i < n; ++i) tmp[i] = rev[n - 1 - i];
    return n;
}

int vsnprintf(char* buf, size_t size, const char* fmt, va_list ap)
{
    out_t o = {buf, size, 0};
    for (; *fmt; ++fmt) {
        if (*fmt != '%') {
            put(&o, *fmt);
            continue;
        }
        ++fmt;
        int left = 0, width = 0, prec = -1;
        char pad = ' ';
        for (;; ++fmt) {
            if (*fmt == '-') left = 1;
            else if (*fmt == '0') pad = '0';
            else break;
        }
        while (*fmt >= '0' && *fmt <= '9') width = width * 10 + (*fmt++ - '0');
        if (*fmt == '.') {
            prec = 0;
            ++fmt;
            while (*fmt >= '0' && *fmt <= '9') prec = prec * 10 + (*fmt++ - '0');
        }
        int lng = 0;
        while (*fmt == 'l' || *fmt == 'z') {
            ++lng;
            ++fmt;
        }
        char tmp[64];
        size_t n = 0;
        switch (*fmt) {
        case 'd':
        case 'i': {
            long long v = lng >= 2 ? va_arg(ap, long long) : lng == 1 ? va_arg(ap, long) : va_arg(ap, int);
            unsigned long long u = v < 0 ? 0ull - (unsigned long long)v : (unsigned long long)v;
            if (v < 0) tmp[n++] = '-';
            n += utoa(u, 10, 0, tmp + n);
            put_padded(&o, tmp, n, width, left, pad);
            break;
        }
        case 'u':
        case 'x':
        case 'X': {
            unsigned long long v = lng >= 2 ? va_arg(ap, unsigned long long)
                                 : lng == 1 ? va_arg(ap, unsigned long)
                                            : va_arg(ap, unsigned);
            n = utoa(v, *fmt == 'u' ? 10 : 16, *fmt == 'X', tmp);
            put_padded(&o, tmp, n, width, left, pad);
            break;
        }
        case 'p': {
            tmp[0] = '0';
            tmp[1] = 'x';
            n = 2 + utoa((size_t)va_arg(ap, void*), 16, 0, tmp + 2);
            put_padded(&o, tmp, n, width, left, ' ');
            break;
        }
        case 'c':
            tmp[0] = (char)va_arg(ap, int);
            put_padded(&o, tmp, 1, width, left, ' ');
            break;
        case 's': {
            const char* s = va_arg(ap, const char*);
            if (!s) s = "(null)";
            size_t len = strlen(s);
            if (prec >= 0 && (size_t)prec < len) len = (size_t)prec;
            put_padded(&o, s, len, width, left, ' ');
            break;
        }
        case 'f': {
            double v = va_arg(ap, double);
            if (prec < 0) prec = 6;
            if (prec > 9) prec = 9;
            if (v != v) {
                put_padded(&o, "nan", 3, width, left, ' ');
                break;
            }
            if (v < 0) {
                tmp[n++] = '-';
                v = -v;
            }
            double scale = 1;
            for (int i = 0; i < prec; ++i) scale *= 10;
            unsigned long long whole = (unsigned long long)v;
            unsigned long long frac = (unsigned long long)((v - (double)whole) * scale + 0.5);
            if ((double)frac >= scale) {
                ++whole;
                frac = 0;
            }
            n += utoa(whole, 10, 0, tmp + n);
            if (prec > 0) {
                tmp[n++] = '.';
                char f[24];
                size_t fn = utoa(frac, 10, 0, f);
                for (size_t i = fn; i < (size_t)prec; ++i) tmp[n++] = '0';
                for (size_t i = 0; i < fn; ++i) tmp[n++] = f[i];
            }
            put_padded(&o, tmp, n, width, left, pad);
            break;
        }
        case '%':
            put(&o, '%');
            break;
        case 0:
            --fmt;
            break;
        default:
            put(&o, '%');
            put(&o, *fmt);
            break;
        }
    }
    if (size) buf[o.len < size ? o.len : size - 1] = 0;
    return (int)o.len;
}

int snprintf(char* buf, size_t size, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, size, fmt, ap);
    va_end(ap);
    return n;
}

int gtasamf_logf(int32_t level, const char* fmt, ...)
{
    char line[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    if (n < 0) return GTASAMF_E_ARG;
    if ((size_t)n >= sizeof line) n = (int)sizeof line - 1;
    return gtasamf_log(level, line, (uint32_t)n);
}
