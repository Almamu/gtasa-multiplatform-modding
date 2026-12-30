// What runs when a hooked game function is called (specs/004-asi-symbol-hooks
// research R6–R8): detours call dispatch(target), which times the call, keeps
// the game's frame counter for per-frame, runs the point's work inside a C++
// and SEH guard, and counts it in the registry. Detours then call the original.
// Called on the game's main thread only (research R4).
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "common/hook_registry.h"

namespace gtasamf::pc {

struct CDispatchContext {
  CHookRegistry *m_pRegistry = nullptr;
  // The point's work (the core logs PHASE lines; tests record calls). May throw
  // or fault.
  void (*m_pWork)(eHookPointId point, size_t target, void *pUser) = nullptr;
  // A fault in the work: called once per point, after which the point is
  // disabled.
  void (*m_pFault)(eHookPointId point, const char *pWhat,
                   void *pUser) = nullptr;
  void *m_pUser = nullptr;
  // CTimer::m_FrameCounter in the running game (research R8), or null.
  const volatile uint32_t *m_pFrameCounter = nullptr;
};

// Detours do nothing but call through while no context is set.
void SetDispatch(CDispatchContext *pCtx);
void Dispatch(size_t target);

// The frame counter's increase over per-frame's calls (last - first + 1), or -1
// when unknown.
long long GameFrames();

// The PC's hook points (pc_hook_points.cpp): spec index == target index ==
// detour's dispatch id.
std::vector<CHookTargetSpec> PcHookSpecs();
extern const char *const FRAME_COUNTER_SYMBOL;

} // namespace gtasamf::pc
