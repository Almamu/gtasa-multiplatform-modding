// The UI's guard on Windows (specs/005-pause-menu-ui T023): a panel's draw runs
// inside C++ and SEH handlers, as 004's dispatcher runs a point's work. Shared
// by the PC DLL and the embedded Windows core.
#pragma once

namespace gtasamf::pc {

// ui::UiGuard: 0 ran, 1 threw (C++), 2 faulted (SEH; *code = the exception
// code).
int SehGuard(void (*pFn)(void *), void *pArg, unsigned long *pCode);

} // namespace gtasamf::pc
