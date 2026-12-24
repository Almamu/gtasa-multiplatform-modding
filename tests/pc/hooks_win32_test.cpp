// 004 T010, T016, T018, T020: entry hooks through the real patcher (hook_patch_win32, MinHook) and
// dispatcher, in a real Windows x86 process, without the game. The test exe plays the game: its
// executable section ".hktst" holds small functions whose first bytes are exactly the game's four
// targets' (research R3), so MinHook relocates the same instructions it will in gta_sa.exe.
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstring>
#include <stdexcept>
#include <thread>
#include <vector>
#include <windows.h>

#include "hook_dispatch.h"
#include "hook_patch_win32.h"

using namespace gtasamf;
using namespace gtasamf::pc;

#pragma section(".hktst", read, execute)

// CGame::Initialise's start: push esi; mov esi,[esp+8] | then mov eax,esi; inc eax; pop esi; ret
__declspec(allocate(".hktst")) unsigned char f_init[16] = {
    0x56, 0x8b, 0x74, 0x24, 0x08, 0x8b, 0xc6, 0x40, 0x5e, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};
// CGame::Process's start: sub esp,0Ch; push ebx; push esi | pop esi; pop ebx; add esp,0Ch;
// mov eax,42; ret
__declspec(allocate(".hktst")) unsigned char f_proc[16] = {
    0x83, 0xec, 0x0c, 0x53, 0x56, 0x5e, 0x5b, 0x83, 0xc4, 0x0c, 0xb8, 0x2a, 0x00, 0x00, 0x00, 0xc3};
// CGame::Shutdown's start: push esi; push edi; mov ecx,11223344h | mov eax,ecx; pop edi; pop esi; ret
__declspec(allocate(".hktst")) unsigned char f_shut[16] = {
    0x56, 0x57, 0xb9, 0x44, 0x33, 0x22, 0x11, 0x8b, 0xc1, 0x5f, 0x5e, 0xc3, 0x90, 0x90, 0x90, 0x90};
// CGame::ShutDownForRestart's start: push esi; push edi; push 0; call rel32 (to the helper at +16)
// | add esp,4; pop edi; pop esi; ret.  Helper: mov eax,[esp+4]; add eax,7; ret  → returns 7
__declspec(allocate(".hktst")) unsigned char f_restart[24] = {
    0x56, 0x57, 0x6a, 0x00, 0xe8, 0x07, 0x00, 0x00, 0x00, 0x83, 0xc4, 0x04, 0x5f, 0x5e, 0xc3, 0x90,
    0x8b, 0x44, 0x24, 0x04, 0x83, 0xc0, 0x07, 0xc3};
// Already patched by "another tool": a leading jmp (to the next instruction), and an int3
__declspec(allocate(".hktst")) unsigned char f_jmp[16] = {
    0xe9, 0x00, 0x00, 0x00, 0x00, 0xb8, 0x05, 0x00, 0x00, 0x00, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90};
__declspec(allocate(".hktst")) unsigned char f_int3[16] = {
    0xcc, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};

volatile std::uint32_t g_data = 0; // in .data: not code
volatile std::uint32_t g_frames = 100;

namespace {

using IntFn = int(__cdecl*)(int);
using VoidIntFn = int(__cdecl*)();

IntFn o_init;
VoidIntFn o_proc, o_shut, o_restart, o_jmp;

int __cdecl d_init(int x) { dispatch(0); return o_init(x); }
int __cdecl d_proc() { dispatch(1); return o_proc(); }
int __cdecl d_shut() { dispatch(2); return o_shut(); }
int __cdecl d_restart() { dispatch(3); return o_restart(); }
int __cdecl d_jmp() { dispatch(4); return o_jmp(); }

std::uint64_t addr(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }

std::vector<HookTargetSpec> four()
{
    return {{HookPointId::GameInit, "init", reinterpret_cast<void*>(&d_init), reinterpret_cast<void**>(&o_init)},
            {HookPointId::PerFrame, "proc", reinterpret_cast<void*>(&d_proc), reinterpret_cast<void**>(&o_proc)},
            {HookPointId::GameShutdown, "shut", reinterpret_cast<void*>(&d_shut), reinterpret_cast<void**>(&o_shut)},
            {HookPointId::GameShutdown, "restart", reinterpret_cast<void*>(&d_restart), reinterpret_cast<void**>(&o_restart)}};
}

SymbolLookup lookup()
{
    return [](std::string_view n) -> LookupResult {
        if (n == "init") return {LookupStatus::Found, addr(f_init)};
        if (n == "proc") return {LookupStatus::Found, addr(f_proc)};
        if (n == "shut") return {LookupStatus::Found, addr(f_shut)};
        if (n == "restart") return {LookupStatus::Found, addr(f_restart)};
        if (n == "jmp") return {LookupStatus::Found, addr(f_jmp)};
        if (n == "int3") return {LookupStatus::Found, addr(f_int3)};
        if (n == "data") return {LookupStatus::Found, addr(const_cast<std::uint32_t*>(&g_data))};
        return {LookupStatus::Missing, 0};
    };
}

struct Recorder {
    std::vector<int> points;
    int throw_on = -1;  // point id whose work throws
    int fault_on = -1;  // point id whose work faults (SEH)
    std::vector<std::string> faults;
};

void work(HookPointId p, std::size_t, void* user)
{
    auto* r = static_cast<Recorder*>(user);
    r->points.push_back(static_cast<int>(p));
    if (static_cast<int>(p) == r->throw_on) throw std::runtime_error("work threw");
    if (static_cast<int>(p) == r->fault_on) *static_cast<volatile int*>(nullptr) = 1;
}

void fault(HookPointId p, const char* what, void* user)
{
    static_cast<Recorder*>(user)->faults.push_back(std::string(to_string(p)) + " " + what);
}

std::vector<unsigned char> bytes(const unsigned char* f, std::size_t n = 16)
{
    return std::vector<unsigned char>(f, f + n);
}

} // namespace

TEST_CASE("the four real starts are hooked: dispatch first, results unchanged, every call counted")
{
    const auto before_init = bytes(f_init), before_restart = bytes(f_restart);
    Win32CodePatcher patcher(GetCurrentThreadId());
    HookRegistry reg(patcher);
    Recorder rec;
    DispatchContext ctx{&reg, &work, &fault, &rec, &g_frames};
    set_dispatch(&ctx);
    reg.install_all(four(), lookup());
    for (const auto& t : reg.targets())
        CHECK_MESSAGE(t.state == TargetState::Installed, t.name << ": " << t.reason);
    CHECK(f_init[0] == 0xe9); // MinHook's jump

    CHECK(reinterpret_cast<IntFn>(&f_init[0])(41) == 42);
    CHECK(reinterpret_cast<VoidIntFn>(&f_proc[0])() == 42);
    CHECK(reinterpret_cast<VoidIntFn>(&f_shut[0])() == 0x11223344);
    CHECK(reinterpret_cast<VoidIntFn>(&f_restart[0])() == 7); // the relocated call still lands
    CHECK(rec.points == std::vector<int>{0, 1, 2, 2});

    for (int i = 0; i < 1000; ++i) {
        ++g_frames; // the "game" advances its frame counter before each update, as CTimer does
        reinterpret_cast<VoidIntFn>(&f_proc[0])();
    }
    CHECK(reg.targets()[1].calls == 1001);
    CHECK(game_frames() == 1001);

    reg.remove_all();
    set_dispatch(nullptr);
    patcher.shutdown();
    CHECK(bytes(f_init) == before_init);
    CHECK(bytes(f_restart) == before_restart);
}

TEST_CASE("refused: already patched, outside code, not the main thread; bytes unchanged")
{
    const auto before_jmp = bytes(f_jmp), before_int3 = bytes(f_int3);
    {
        Win32CodePatcher patcher(GetCurrentThreadId());
        HookRegistry reg(patcher);
        reg.install_all({{HookPointId::GameInit, "jmp", reinterpret_cast<void*>(&d_jmp), reinterpret_cast<void**>(&o_jmp)},
                         {HookPointId::PerFrame, "int3", reinterpret_cast<void*>(&d_proc), reinterpret_cast<void**>(&o_proc)},
                         {HookPointId::GameShutdown, "data", reinterpret_cast<void*>(&d_shut), reinterpret_cast<void**>(&o_shut)}},
                        lookup());
        CHECK(reg.targets()[0].reason == "already-patched e9");
        CHECK(reg.targets()[1].reason == "already-patched cc");
        CHECK(reg.targets()[2].reason == "outside-code");
        CHECK(bytes(f_jmp) == before_jmp);
        CHECK(bytes(f_int3) == before_int3);
        CHECK(reinterpret_cast<VoidIntFn>(&f_jmp[0])() == 5);
    }
    {
        const DWORD main = GetCurrentThreadId();
        std::vector<HookTarget> result;
        std::thread other([&] {
            Win32CodePatcher patcher(main);
            HookRegistry reg(patcher);
            reg.install_all(four(), lookup());
            result = reg.targets();
        });
        other.join();
        for (const auto& t : result) CHECK(t.reason == "not-main-thread");
        CHECK(f_init[0] == 0x56);
    }
}

TEST_CASE("a fault in a point's work is contained: logged once, point disabled, original still runs")
{
    Win32CodePatcher patcher(GetCurrentThreadId());
    HookRegistry reg(patcher);
    Recorder rec;
    rec.throw_on = static_cast<int>(HookPointId::GameInit);
    rec.fault_on = static_cast<int>(HookPointId::PerFrame);
    DispatchContext ctx{&reg, &work, &fault, &rec, nullptr};
    set_dispatch(&ctx);
    reg.install_all(four(), lookup());

    CHECK(reinterpret_cast<IntFn>(&f_init[0])(1) == 2);
    CHECK(reinterpret_cast<IntFn>(&f_init[0])(2) == 3);
    CHECK(reinterpret_cast<VoidIntFn>(&f_proc[0])() == 42);
    CHECK(reinterpret_cast<VoidIntFn>(&f_proc[0])() == 42);
    REQUIRE(rec.faults.size() == 2);
    CHECK(rec.faults[0] == "game-init exception");
    CHECK(rec.faults[1] == "per-frame seh 0xc0000005");
    CHECK(reg.disabled(HookPointId::GameInit));
    CHECK(reg.disabled(HookPointId::PerFrame));
    CHECK(rec.points == std::vector<int>{0, 1}); // each faulting work ran once
    CHECK(reg.targets()[0].calls == 2);          // still counted
    CHECK(game_frames() == -1);                  // no frame counter given

    reg.remove_all();
    set_dispatch(nullptr);
    patcher.shutdown();
}

TEST_CASE("removal restores the first bytes exactly and the detour no longer runs")
{
    const auto b1 = bytes(f_init), b2 = bytes(f_proc), b3 = bytes(f_shut), b4 = bytes(f_restart, 24);
    Win32CodePatcher patcher(GetCurrentThreadId());
    HookRegistry reg(patcher);
    Recorder rec;
    DispatchContext ctx{&reg, &work, &fault, &rec, nullptr};
    set_dispatch(&ctx);
    reg.install_all(four(), lookup());
    reg.remove_all();
    for (const auto& t : reg.targets()) CHECK(t.state == TargetState::Removed);
    CHECK(bytes(f_init) == b1);
    CHECK(bytes(f_proc) == b2);
    CHECK(bytes(f_shut) == b3);
    CHECK(bytes(f_restart, 24) == b4);
    CHECK(reinterpret_cast<IntFn>(&f_init[0])(9) == 10);
    CHECK(rec.points.empty());
    reg.remove_all(); // idempotent
    set_dispatch(nullptr);
    patcher.shutdown();
}
