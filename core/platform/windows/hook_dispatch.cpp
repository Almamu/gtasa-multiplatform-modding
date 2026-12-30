#include "hook_dispatch.h"

#include <windows.h>

namespace gtasamf::pc {
namespace {

CDispatchContext *g_ctx = nullptr;
thread_local bool t_in_dispatch =
    false; // a hooked function called from the framework's own code
bool g_have_first = false;
uint32_t g_first = 0, g_last = 0;

// C++ exceptions: false when the work threw.
bool RunCpp(CDispatchContext *pCtx, eHookPointId point, size_t target) {
  try {
    pCtx->m_pWork(point, target, pCtx->m_pUser);
    return true;
  } catch (...) {
    return false;
  }
}

// SEH faults, in a frame without C++ objects as __try requires: 0 ok, 1 threw,
// 2 faulted.
int RunGuarded(CDispatchContext *pCtx, eHookPointId point, size_t target,
               unsigned long *pCode) {
  __try {
    return RunCpp(pCtx, point, target) ? 0 : 1;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *pCode = GetExceptionCode();
    return 2;
  }
}

uint64_t MicrosSince(const LARGE_INTEGER &t0) {
  LARGE_INTEGER t1, f;
  QueryPerformanceCounter(&t1);
  QueryPerformanceFrequency(&f);
  return static_cast<uint64_t>((t1.QuadPart - t0.QuadPart) * 1000000 /
                               f.QuadPart);
}

} // namespace

void SetDispatch(CDispatchContext *pCtx) {
  g_ctx = pCtx;
  g_have_first = false;
  g_first = g_last = 0;
}

void Dispatch(size_t target) {
  CDispatchContext *pCtx = g_ctx;
  if (!pCtx || !pCtx->m_pRegistry || t_in_dispatch)
    return;
  if (target >= pCtx->m_pRegistry->Targets().size())
    return;
  t_in_dispatch = true;
  LARGE_INTEGER t0;
  QueryPerformanceCounter(&t0);

  const eHookPointId point = pCtx->m_pRegistry->Targets()[target].m_Point;
  if (point == HOOK_POINT_PER_FRAME && pCtx->m_pFrameCounter) {
    const uint32_t v = *pCtx->m_pFrameCounter;
    if (!g_have_first) {
      g_first = v;
      g_have_first = true;
    }
    g_last = v;
  }
  if (pCtx->m_pWork && !pCtx->m_pRegistry->Disabled(point)) {
    unsigned long code = 0;
    const int r = RunGuarded(pCtx, point, target, &code);
    if (r != 0) {
      pCtx->m_pRegistry->Disable(
          point); // research R7: once, then the point's work stops
      if (pCtx->m_pFault) {
        char what[48];
        if (r == 1)
          lstrcpyA(what, "exception");
        else
          wsprintfA(what, "seh 0x%08lx", code);
        pCtx->m_pFault(point, what, pCtx->m_pUser);
      }
    }
  }
  pCtx->m_pRegistry->Fired(target, MicrosSince(t0));
  t_in_dispatch = false;
}

long long GameFrames() {
  if (!g_ctx || !g_ctx->m_pFrameCounter || !g_have_first)
    return -1;
  return static_cast<long long>(g_last - g_first) + 1;
}

} // namespace gtasamf::pc
