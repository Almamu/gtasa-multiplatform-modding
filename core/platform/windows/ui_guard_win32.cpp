#include "ui_guard_win32.h"

#include <windows.h>

namespace gtasamf::pc {
namespace {

bool cpp_call(void (*fn)(void*), void* arg)
{
    try {
        fn(arg);
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace

// In a frame without C++ objects, as __try requires.
int seh_guard(void (*fn)(void*), void* arg, unsigned long* code)
{
    __try {
        return cpp_call(fn, arg) ? 0 : 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        *code = GetExceptionCode();
        return 2;
    }
}

} // namespace gtasamf::pc
