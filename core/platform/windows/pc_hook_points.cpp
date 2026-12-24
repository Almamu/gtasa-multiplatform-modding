// The PC's hook points (specs/004-asi-symbol-hooks research R1, contracts/hook-registry.md): the
// game functions behind each lifecycle phase, by their linker names in PC 1.0's symbols file
// (Principle III: build knowledge stays in the PC backend), and one typed detour per target. Each
// detour's signature is the decomp's declaration of its target: static members of CGame, cdecl.
#include "hook_dispatch.h"

namespace gtasamf::pc {
namespace {

// spec index == target index: the detours pass it to dispatch()
enum : std::size_t { kInitialise, kProcess, kShutdown, kShutDownForRestart };

using InitialiseFn = bool(__cdecl*)(const char* datFile); // bool CGame::Initialise(const char*)
using ProcessFn = void(__cdecl*)();                         // void CGame::Process()
using ShutdownFn = bool(__cdecl*)();                        // bool CGame::Shutdown()
using RestartFn = void(__cdecl*)();                         // void CGame::ShutDownForRestart()

InitialiseFn g_initialise = nullptr;
ProcessFn g_process = nullptr;
ShutdownFn g_shutdown = nullptr;
RestartFn g_restart = nullptr;

bool __cdecl initialise_detour(const char* datFile)
{
    dispatch(kInitialise);
    return g_initialise(datFile);
}

void __cdecl process_detour()
{
    dispatch(kProcess);
    g_process();
}

bool __cdecl shutdown_detour()
{
    dispatch(kShutdown);
    return g_shutdown();
}

void __cdecl restart_detour()
{
    dispatch(kShutDownForRestart);
    g_restart();
}

} // namespace

const char* const kFrameCounterSymbol = "?m_FrameCounter@CTimer@@2IA";

std::vector<HookTargetSpec> pc_hook_specs()
{
    return {
        {HookPointId::GameInit, "?Initialise@CGame@@SA_NPBD@Z",
         reinterpret_cast<void*>(&initialise_detour), reinterpret_cast<void**>(&g_initialise)},
        {HookPointId::PerFrame, "?Process@CGame@@SAXXZ", reinterpret_cast<void*>(&process_detour),
         reinterpret_cast<void**>(&g_process)},
        {HookPointId::GameShutdown, "?Shutdown@CGame@@SA_NXZ",
         reinterpret_cast<void*>(&shutdown_detour), reinterpret_cast<void**>(&g_shutdown)},
        {HookPointId::GameShutdown, "?ShutDownForRestart@CGame@@SAXXZ",
         reinterpret_cast<void*>(&restart_detour), reinterpret_cast<void**>(&g_restart)},
    };
}

} // namespace gtasamf::pc
