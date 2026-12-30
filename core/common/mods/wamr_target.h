/* Force-included into WAMR's sources (core/CMakeLists.txt, gtasamf_add_wamr):
 * WAMR's BUILD_TARGET_* from the compiler's own architecture macros, so one
 * compile is right for every architecture, including both halves of a macOS
 * universal build (spec 006, research R1). */
#ifndef GTASAMF_WAMR_TARGET_H
#define GTASAMF_WAMR_TARGET_H
#if defined(__x86_64__) || defined(_M_X64) || defined(_M_AMD64)
#define BUILD_TARGET_X86_64 1
#define BUILD_TARGET "X86_64"
#elif defined(__i386__) || defined(_M_IX86)
#define BUILD_TARGET_X86_32 1
#define BUILD_TARGET "X86_32"
#elif defined(__aarch64__) || defined(_M_ARM64)
#define BUILD_TARGET_AARCH64 1
#define BUILD_TARGET "AARCH64"
#else
#error                                                                         \
    "gtasamf: WAMR target architecture not handled (core/common/mods/wamr_target.h)"
#endif
#endif
