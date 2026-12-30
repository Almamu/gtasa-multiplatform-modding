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
enum : size_t {
  INITIALISE,
  PROCESS,
  SHUTDOWN,
  SHUT_DOWN_FOR_RESTART,
  DRAW_MENU,
  UPDATE_PADS,
  HUD_DRAW
};

using InitialiseFn = bool(__cdecl *)(
    const char *pDatFile);            // bool CGame::Initialise(const char*)
using ProcessFn = void(__cdecl *)();  // void CGame::Process()
using ShutdownFn = bool(__cdecl *)(); // bool CGame::Shutdown()
using RestartFn = void(__cdecl *)();  // void CGame::ShutDownForRestart()

InitialiseFn g_initialise = nullptr;
ProcessFn g_process = nullptr;
ShutdownFn g_shutdown = nullptr;
RestartFn g_restart = nullptr;

// 005: after-hooks: the game's function first, then the core
// void CMenuManager::DrawFrontEnd(), thiscall: drawMenu() itself is inlined
// into Idle and FrontendIdle in PC 1.0 and never called, so the menu point is
// what it calls when the menu is active
using DrawMenuFn = void(__thiscall *)(void *pSelf);
using UpdatePadsFn = void(__cdecl *)(); // void CPad::UpdatePads()
DrawMenuFn g_draw_menu = nullptr;
UpdatePadsFn g_update_pads = nullptr;
// 006: void CHud::Draw(), cdecl: after it, the mods' notifications in play
using HudDrawFn = void(__cdecl *)();
HudDrawFn g_hud_draw = nullptr;

bool __cdecl InitialiseDetour(const char *pDatFile) {
  Dispatch(INITIALISE);
  return g_initialise(pDatFile);
}

void __cdecl ProcessDetour() {
  Dispatch(PROCESS);
  g_process();
}

bool __cdecl ShutdownDetour() {
  Dispatch(SHUTDOWN);
  return g_shutdown();
}

void __cdecl RestartDetour() {
  Dispatch(SHUT_DOWN_FOR_RESTART);
  g_restart();
}

void __fastcall DrawMenuDetour(void *pSelf, void * /*edx*/) {
  g_draw_menu(pSelf);
  Dispatch(DRAW_MENU);
}

void __cdecl UpdatePadsDetour() {
  g_update_pads();
  Dispatch(UPDATE_PADS);
}

void __cdecl HudDrawDetour() {
  g_hud_draw();
  Dispatch(HUD_DRAW);
}

} // namespace

const char *const FRAME_COUNTER_SYMBOL =
    GTASAMF_SYMBOL("CTimer::m_FrameCounter", "?m_FrameCounter@CTimer@@2IA");

std::vector<CHookTargetSpec> PcHookSpecs() {
  return {
      {HOOK_POINT_GAME_INIT,
       GTASAMF_SYMBOL("CGame::Initialise(char const*)",
                      "?Initialise@CGame@@SA_NPBD@Z"),
       reinterpret_cast<void *>(&InitialiseDetour),
       reinterpret_cast<void **>(&g_initialise)},
      {HOOK_POINT_PER_FRAME,
       GTASAMF_SYMBOL("CGame::Process()", "?Process@CGame@@SAXXZ"),
       reinterpret_cast<void *>(&ProcessDetour),
       reinterpret_cast<void **>(&g_process)},
      {HOOK_POINT_GAME_SHUTDOWN,
       GTASAMF_SYMBOL("CGame::Shutdown()", "?Shutdown@CGame@@SA_NXZ"),
       reinterpret_cast<void *>(&ShutdownDetour),
       reinterpret_cast<void **>(&g_shutdown)},
      {HOOK_POINT_GAME_SHUTDOWN,
       GTASAMF_SYMBOL("CGame::ShutDownForRestart()",
                      "?ShutDownForRestart@CGame@@SAXXZ"),
       reinterpret_cast<void *>(&RestartDetour),
       reinterpret_cast<void **>(&g_restart)},
      {HOOK_POINT_MENU,
       GTASAMF_SYMBOL("CMenuManager::DrawFrontEnd()",
                      "?DrawFrontEnd@CMenuManager@@QAEXXZ"),
       reinterpret_cast<void *>(&DrawMenuDetour),
       reinterpret_cast<void **>(&g_draw_menu), HOOK_AFTER},
      {HOOK_POINT_INPUT,
       GTASAMF_SYMBOL("CPad::UpdatePads()", "?UpdatePads@CPad@@SAXXZ"),
       reinterpret_cast<void *>(&UpdatePadsDetour),
       reinterpret_cast<void **>(&g_update_pads), HOOK_AFTER},
      {HOOK_POINT_HUD_DRAW, GTASAMF_SYMBOL("CHud::Draw()", "?Draw@CHud@@SAXXZ"),
       reinterpret_cast<void *>(&HudDrawDetour),
       reinterpret_cast<void **>(&g_hud_draw), HOOK_AFTER},
  };
}

} // namespace gtasamf::pc
