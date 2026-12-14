/* The target this code is compiled for (specs/002-sa-modern-embed/data-model.md, Target).
 * C89/C++98. core/common/target.h maps the same macros: tests/host/test_target.cpp checks both. */
#ifndef GTASAMF_EMBED_TARGET_H
#define GTASAMF_EMBED_TARGET_H

#if defined(_WIN32)
#  if defined(_WIN64)
#    define GTASAMF_EMBED_TARGET "windows-x64"
#  else
#    define GTASAMF_EMBED_TARGET "windows-x86"
#  endif
#elif defined(__APPLE__)
#  if defined(__aarch64__) || defined(__arm64__)
#    define GTASAMF_EMBED_TARGET "macos-arm64"
#  elif defined(__x86_64__)
#    define GTASAMF_EMBED_TARGET "macos-x86_64"
#  endif
#elif defined(__linux__)
#  if defined(__i386__)
#    define GTASAMF_EMBED_TARGET "linux-i386"
#  elif defined(__x86_64__)
#    define GTASAMF_EMBED_TARGET "linux-x86_64"
#  elif defined(__aarch64__)
#    define GTASAMF_EMBED_TARGET "linux-aarch64"
#  endif
#endif

#ifndef GTASAMF_EMBED_TARGET
#error "gtasamf: unsupported target"
#endif

#endif
