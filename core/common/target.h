// The target the core is compiled for (data-model.md, Target). An embedding host's declared
// target must equal it. Mirrors loader/embed/embed_target.h (checked by test_target.cpp).
#pragma once

namespace gtasamf {

constexpr const char* core_target()
{
#if defined(_WIN32)
#if defined(_WIN64)
    return "windows-x64";
#else
    return "windows-x86";
#endif
#elif defined(__APPLE__)
#if defined(__aarch64__) || defined(__arm64__)
    return "macos-arm64";
#elif defined(__x86_64__)
    return "macos-x86_64";
#else
#error "gtasamf: unsupported target"
#endif
#elif defined(__linux__)
#if defined(__i386__)
    return "linux-i386";
#elif defined(__x86_64__)
    return "linux-x86_64";
#elif defined(__aarch64__)
    return "linux-aarch64";
#else
#error "gtasamf: unsupported target"
#endif
#else
#error "gtasamf: unsupported target"
#endif
}

} // namespace gtasamf
