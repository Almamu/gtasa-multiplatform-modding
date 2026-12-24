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

#include "common/ui/ui.h"
#include "hook_dispatch.h"
#include "hook_patch_win32.h"
#include "imgui.h"
#include "ui_guard_win32.h"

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
// 005: an after-target, CGame::Process's start again, returning 43
__declspec(allocate(".hktst")) unsigned char f_after[16] = {
    0x83, 0xec, 0x0c, 0x53, 0x56, 0x5e, 0x5b, 0x83, 0xc4, 0x0c, 0xb8, 0x2b, 0x00, 0x00, 0x00, 0xc3};
// 006: a replace-target, CGangWars::AddKillToProvocation-like: push esi; mov esi,[esp+8] | then
// mov eax,esi; inc eax; pop esi; ret (returns x+1)
__declspec(allocate(".hktst")) unsigned char f_replace[16] = {
    0x56, 0x8b, 0x74, 0x24, 0x08, 0x8b, 0xc6, 0x40, 0x5e, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};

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
        if (n == "after") return {LookupStatus::Found, addr(f_after)};
        if (n == "replace") return {LookupStatus::Found, addr(f_replace)};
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

// ---- 005 T022 ----------------------------------------------------------------------------------

namespace {

VoidIntFn o_after;
volatile int g_after_result = 0; // what the original returned, set by the detour before dispatch
int g_seen_by_work = -1;

// After kind: the game's function first, then the core (pc_hook_points.cpp's menu and input detours)
int __cdecl d_after()
{
    const int r = o_after();
    g_after_result = r;
    dispatch(0);
    return r;
}

void after_work(HookPointId, std::size_t, void*) { g_seen_by_work = g_after_result; }

} // namespace

TEST_CASE("005: an after-hook through MinHook runs the original before the core's work")
{
    Win32CodePatcher patcher(GetCurrentThreadId());
    HookRegistry reg(patcher);
    DispatchContext ctx{&reg, &after_work, nullptr, nullptr, nullptr};
    set_dispatch(&ctx);
    reg.install_all({{HookPointId::Menu, "after", reinterpret_cast<void*>(&d_after),
                      reinterpret_cast<void**>(&o_after), HookKind::After}},
                    lookup());
    REQUIRE(reg.targets()[0].state == TargetState::Installed);
    CHECK(reg.targets()[0].kind == HookKind::After);
    CHECK(format_hook_line(reg.targets()[0]).message.find("kind=after") != std::string::npos);
    g_after_result = 0;
    CHECK(reinterpret_cast<VoidIntFn>(&f_after[0])() == 43);
    CHECK(g_seen_by_work == 43); // the original had run when the work ran
    CHECK(reg.targets()[0].calls == 1);
    reg.remove_all();
    set_dispatch(nullptr);
    patcher.shutdown();
    CHECK(f_after[0] == 0x83);
}

namespace {

// A fake RenderWare for the UI: rasters in memory, draws counted.
std::vector<unsigned char> g_pixels;
int g_draws = 0;
void* rw_create(int w, int h, int, int)
{
    g_pixels.assign(static_cast<std::size_t>(w) * h * 4, 0);
    return &g_pixels;
}
unsigned char* rw_lock(void*, int, int) { return g_pixels.data(); }
void rw_unlock(void*) {}
void rw_destroy(void*) {}
int rw_stride(void*) { return 0; }
int rw_set(int, void*) { return 1; }
int rw_draw(int, void*, int, unsigned short*, int) { return ++g_draws, 1; }
float rw_one() { return 1.0f; }
void rw_write(void*, float, float, float, float, std::uint32_t, float, float) {}

} // namespace

TEST_CASE("005: a panel that faults (access violation) is contained by the SEH guard, disabled, logged once")
{
    ui::UiRwApi api;
    api.raster_create = &rw_create;
    api.raster_lock = &rw_lock;
    api.raster_unlock = &rw_unlock;
    api.raster_destroy = &rw_destroy;
    api.raster_stride = &rw_stride;
    api.render_state_set = &rw_set;
    api.im2d_render_indexed = &rw_draw;
    api.near_screen_z = &rw_one;
    api.recip_near_z = &rw_one;
    api.vertex_size = 28;
    api.write_vertex = &rw_write;

    const ui::PadLayout L = ui::PadLayout::pc_lineage();
    std::vector<unsigned char> kb(L.kb_size), old_kb(L.kb_size), mouse(L.mouse_size), old_mouse(L.mouse_size);
    std::vector<std::string> log;
    std::uint64_t now = 0;
    ui::Ui u;
    REQUIRE(u.init(
        api, L, {"0.3.0", "abc", "test"},
        [&](LogLevel, const char* e, const std::string& m) { log.push_back(std::string(e) + ": " + m); },
        [&] { return now += 100; }, &seh_guard));
    int good = 0, bad = 0;
    u.register_panel("core/test", "Faults", [&] {
        ++bad;
        ImGui::Begin("faulting");
        *static_cast<volatile int*>(nullptr) = 1;
    });
    u.register_panel("core/test", "Good", [&] { ++good; });

    auto frame = [&](bool f10) {
        old_kb = kb;
        const std::int16_t v = f10 ? 255 : 0;
        std::memcpy(kb.data() + L.f1 + 9 * 2, &v, 2);
        u.after_update_pads(kb.data(), old_kb.data(), mouse.data(), old_mouse.data(), 640, 480);
        u.after_draw_menu(true, 9);
    };
    frame(false);
    frame(true); // opens
    frame(false);
    frame(false);
    REQUIRE(u.open());
    CHECK(bad == 1);
    CHECK(good >= 2);
    int faults = 0;
    for (const auto& l : log)
        faults += l == "UI_PANEL_FAULT: panel=\"Faults\" owner=core/test fault=seh 0xc0000005 action=disabled";
    CHECK(faults == 1);
    CHECK(u.available());
    u.shutdown();
}

// ---- 006 T044a ---------------------------------------------------------------------------------

namespace {

IntFn o_replace;          // filled by MinHook; a replace detour never calls it
HookRegistry* g_replace_reg = nullptr;

// Replace kind: the core's version runs instead of the game's (pc_gang_wars.cpp's detours)
int __cdecl d_replace(int x)
{
    if (g_replace_reg) g_replace_reg->fired(0, 1);
    return x * 100;
}

} // namespace

TEST_CASE("006: a replace hook through MinHook runs instead of the original; removal restores it")
{
    const auto before = bytes(f_replace);
    CHECK(reinterpret_cast<IntFn>(&f_replace[0])(4) == 5);
    Win32CodePatcher patcher(GetCurrentThreadId());
    HookRegistry reg(patcher);
    g_replace_reg = &reg;
    reg.install_all({{HookPointId::PerFrame, "replace", reinterpret_cast<void*>(&d_replace),
                      reinterpret_cast<void**>(&o_replace), HookKind::Replace}},
                    lookup());
    REQUIRE(reg.targets()[0].state == TargetState::Installed);
    CHECK(reg.targets()[0].kind == HookKind::Replace);
    CHECK(format_hook_line(reg.targets()[0]).message.find("kind=replace") != std::string::npos);
    CHECK(f_replace[0] == 0xe9);
    CHECK(reinterpret_cast<IntFn>(&f_replace[0])(4) == 400); // the replacement's result
    CHECK(reinterpret_cast<IntFn>(&f_replace[0])(7) == 700);
    CHECK(reg.targets()[0].calls == 2);
    reg.remove_all();
    g_replace_reg = nullptr;
    patcher.shutdown();
    CHECK(bytes(f_replace) == before);
    CHECK(reinterpret_cast<IntFn>(&f_replace[0])(4) == 5); // the original again
}
