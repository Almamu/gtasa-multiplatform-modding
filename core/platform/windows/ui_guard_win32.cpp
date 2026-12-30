#include "ui_guard_win32.h"

#include <windows.h>

namespace gtasamf::pc {
namespace {

bool CppCall(void (*pFn)(void *), void *pArg) {
  try {
    pFn(pArg);
    return true;
  } catch (...) {
    return false;
  }
}

} // namespace

// In a frame without C++ objects, as __try requires.
int SehGuard(void (*pFn)(void *), void *pArg, unsigned long *pCode) {
  __try {
    return CppCall(pFn, pArg) ? 0 : 1;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *pCode = GetExceptionCode();
    return 2;
  }
}

} // namespace gtasamf::pc
