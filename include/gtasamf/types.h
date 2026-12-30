/* Project fixed-width types. Must compile as C89 and C++98 under cl 13.00 (no <stdint.h>). */
#ifndef GTASAMF_TYPES_H
#define GTASAMF_TYPES_H

typedef unsigned char gtasamf_u8;
typedef unsigned short gtasamf_u16;
typedef unsigned int gtasamf_u32;
typedef signed short gtasamf_i16;
typedef signed int gtasamf_i32;
#if defined(_MSC_VER)
typedef unsigned __int64 gtasamf_u64;
#else
__extension__ typedef unsigned long long gtasamf_u64;
#endif

/* Unsigned integer the width of a pointer. */
#if defined(_WIN64) || defined(__LP64__)
typedef gtasamf_u64 gtasamf_size;
#else
typedef gtasamf_u32 gtasamf_size;
#endif

/* Local wall-clock time (Win32 SYSTEMTIME without the weekday). */
typedef struct gtasamf_time {
    gtasamf_u16 year;
    gtasamf_u16 month;
    gtasamf_u16 day;
    gtasamf_u16 hour;
    gtasamf_u16 minute;
    gtasamf_u16 second;
    gtasamf_u16 millisecond;
} gtasamf_time;

typedef char gtasamf_check_u8[(sizeof(gtasamf_u8) == 1) ? 1 : -1];
typedef char gtasamf_check_u16[(sizeof(gtasamf_u16) == 2) ? 1 : -1];
typedef char gtasamf_check_u32[(sizeof(gtasamf_u32) == 4) ? 1 : -1];
typedef char gtasamf_check_i32[(sizeof(gtasamf_i32) == 4) ? 1 : -1];
typedef char gtasamf_check_u64[(sizeof(gtasamf_u64) == 8) ? 1 : -1];
typedef char gtasamf_check_size[(sizeof(gtasamf_size) == sizeof(void*)) ? 1 : -1];

#endif /* GTASAMF_TYPES_H */
