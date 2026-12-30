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

struct DispatchContext {
  HookRegistry *registry = nullptr;
  // The point's work (the core logs PHASE lines; tests record calls). May throw
  // or fault.
  void (*work)(HookPointId point, std::size_t target, void *user) = nullptr;
  // A fault in the work: called once per point, after which the point is
  // disabled.
  void (*fault)(HookPointId point, const char *what, void *user) = nullptr;
  void *user = nullptr;
  // CTimer::m_FrameCounter in the running game (research R8), or null.
  const volatile std::uint32_t *frame_counter = nullptr;
};

// Detours do nothing but call through while no context is set.
void set_dispatch(DispatchContext *ctx);
void dispatch(std::size_t target);

// The frame counter's increase over per-frame's calls (last - first + 1), or -1
// when unknown.
long long game_frames();

// The PC's hook points (pc_hook_points.cpp): spec index == target index ==
// detour's dispatch id.
std::vector<HookTargetSpec> pc_hook_specs();
extern const char *const kFrameCounterSymbol;

} // namespace gtasamf::pc
