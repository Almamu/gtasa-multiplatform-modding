/* gtasamf guest runtime for compiled mods (spec 006, research R3): the small
 * freestanding C library a mod built with clang --target=wasm32 needs, with no
 * WASI and no system access. Link sdk/runtime/gtasamf_rt.c into the mod
 * (sdk/cmake/GtasamfMod.cmake does). */
#ifndef GTASAMF_RT_H
#define GTASAMF_RT_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Memory: a free-list allocator over the module's heap, growing its memory as
 * needed (up to the core's limit; past it, NULL). */
void *malloc(size_t size);
void *calloc(size_t count, size_t size);
void *realloc(void *ptr, size_t size);
void free(void *ptr);

void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
int memcmp(const void *a, const void *b, size_t n);

size_t strlen(const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
char *strncpy(char *dst, const char *src, size_t n);

/* Formats %d %i %u %x %X %c %s %f (fixed, default 6 digits, precision with
 * %.Nf) %p %%, with width, '-' and '0' flags and the 'l'/'ll'/'z' length
 * modifiers. Returns the length it would have written, as C99. */
int vsnprintf(char *buf, size_t size, const char *fmt, va_list ap);
int snprintf(char *buf, size_t size, const char *fmt, ...);

/* gtasamf_log with printf-style formatting (up to 512 bytes a line). */
int gtasamf_logf(int32_t level, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* GTASAMF_RT_H */
