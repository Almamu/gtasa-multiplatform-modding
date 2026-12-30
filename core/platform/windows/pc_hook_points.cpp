// The PC's hook points (specs/004-asi-symbol-hooks research R1,
// contracts/hook-registry.md): the game functions behind each lifecycle phase,
// by their linker names in PC 1.0's symbols file (Principle III: build
// knowledge stays in the PC backend), and one typed detour per target. Each
// detour's signature is the decomp's declaration of its target: static members
// of CGame, cdecl.
#include "hook_dispatch.h"

namespace gtasamf::pc {
namespace {

// spec index == target index: the detours pass it to dispatch()
enum : std::size_t {
  kInitialise,
  kProcess,
  kShutdown,
  kShutDownForRestart,
  kDrawMenu,
  kUpdatePads,
  kHudDraw
};

using InitialiseFn =
    bool(__cdecl *)(const char *datFile); // bool CGame::Initialise(const char*)
using ProcessFn = void(__cdecl *)();      // void CGame::Process()
using ShutdownFn = bool(__cdecl *)();     // bool CGame::Shutdown()
using RestartFn = void(__cdecl *)();      // void CGame::ShutDownForRestart()

InitialiseFn g_initialise = nullptr;
ProcessFn g_process = nullptr;
ShutdownFn g_shutdown = nullptr;
RestartFn g_restart = nullptr;

// 005: after-hooks: the game's function first, then the core
// void CMenuManager::DrawFrontEnd(), thiscall: drawMenu() itself is inlined
// into Idle and FrontendIdle in PC 1.0 and never called, so the menu point is
// what it calls when the menu is active
using DrawMenuFn = void(__thiscall *)(void *self);
using UpdatePadsFn = void(__cdecl *)(); // void CPad::UpdatePads()
DrawMenuFn g_draw_menu = nullptr;
UpdatePadsFn g_update_pads = nullptr;
// 006: void CHud::Draw(), cdecl: after it, the mods' notifications in play
using HudDrawFn = void(__cdecl *)();
HudDrawFn g_hud_draw = nullptr;

bool __cdecl initialise_detour(const char *datFile) {
  dispatch(kInitialise);
  return g_initialise(datFile);
}

void __cdecl process_detour() {
  dispatch(kProcess);
  g_process();
}

bool __cdecl shutdown_detour() {
  dispatch(kShutdown);
  return g_shutdown();
}

void __cdecl restart_detour() {
  dispatch(kShutDownForRestart);
  g_restart();
}

void __fastcall draw_menu_detour(void *self, void * /*edx*/) {
  g_draw_menu(self);
  dispatch(kDrawMenu);
}

void __cdecl update_pads_detour() {
  g_update_pads();
  dispatch(kUpdatePads);
}

void __cdecl hud_draw_detour() {
  g_hud_draw();
  dispatch(kHudDraw);
}

} // namespace

const char *const kFrameCounterSymbol =
    GTASAMF_SYMBOL("CTimer::m_FrameCounter", "?m_FrameCounter@CTimer@@2IA");

std::vector<HookTargetSpec> pc_hook_specs() {
  return {
      {HookPointId::GameInit,
       GTASAMF_SYMBOL("CGame::Initialise(char const*)",
                      "?Initialise@CGame@@SA_NPBD@Z"),
       reinterpret_cast<void *>(&initialise_detour),
       reinterpret_cast<void **>(&g_initialise)},
      {HookPointId::PerFrame,
       GTASAMF_SYMBOL("CGame::Process()", "?Process@CGame@@SAXXZ"),
       reinterpret_cast<void *>(&process_detour),
       reinterpret_cast<void **>(&g_process)},
      {HookPointId::GameShutdown,
       GTASAMF_SYMBOL("CGame::Shutdown()", "?Shutdown@CGame@@SA_NXZ"),
       reinterpret_cast<void *>(&shutdown_detour),
       reinterpret_cast<void **>(&g_shutdown)},
      {HookPointId::GameShutdown,
       GTASAMF_SYMBOL("CGame::ShutDownForRestart()",
                      "?ShutDownForRestart@CGame@@SAXXZ"),
       reinterpret_cast<void *>(&restart_detour),
       reinterpret_cast<void **>(&g_restart)},
      {HookPointId::Menu,
       GTASAMF_SYMBOL("CMenuManager::DrawFrontEnd()",
                      "?DrawFrontEnd@CMenuManager@@QAEXXZ"),
       reinterpret_cast<void *>(&draw_menu_detour),
       reinterpret_cast<void **>(&g_draw_menu), HookKind::After},
      {HookPointId::Input,
       GTASAMF_SYMBOL("CPad::UpdatePads()", "?UpdatePads@CPad@@SAXXZ"),
       reinterpret_cast<void *>(&update_pads_detour),
       reinterpret_cast<void **>(&g_update_pads), HookKind::After},
      {HookPointId::HudDraw,
       GTASAMF_SYMBOL("CHud::Draw()", "?Draw@CHud@@SAXXZ"),
       reinterpret_cast<void *>(&hud_draw_detour),
       reinterpret_cast<void **>(&g_hud_draw), HookKind::After},
  };
}

} // namespace gtasamf::pc
