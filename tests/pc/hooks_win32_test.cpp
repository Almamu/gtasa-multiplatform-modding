// 004 T010, T016, T018, T020: entry hooks through the real patcher
// (hook_patch_win32, MinHook) and dispatcher, in a real Windows x86 process,
// without the game. The test exe plays the game: its executable section
// ".hktst" holds small functions whose first bytes are exactly the game's four
// targets' (research R3), so MinHook relocates the same instructions it will in
// gta_sa.exe.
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

// CGame::Initialise's start: push esi; mov esi,[esp+8] | then mov eax,esi; inc
// eax; pop esi; ret
__declspec(allocate(".hktst")) unsigned char f_init[16] = {
    0x56, 0x8b, 0x74, 0x24, 0x08, 0x8b, 0xc6, 0x40,
    0x5e, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};
// CGame::Process's start: sub esp,0Ch; push ebx; push esi | pop esi; pop ebx;
// add esp,0Ch; mov eax,42; ret
__declspec(allocate(".hktst")) unsigned char f_proc[16] = {
    0x83, 0xec, 0x0c, 0x53, 0x56, 0x5e, 0x5b, 0x83,
    0xc4, 0x0c, 0xb8, 0x2a, 0x00, 0x00, 0x00, 0xc3};
// CGame::Shutdown's start: push esi; push edi; mov ecx,11223344h | mov eax,ecx;
// pop edi; pop esi; ret
__declspec(allocate(".hktst")) unsigned char f_shut[16] = {
    0x56, 0x57, 0xb9, 0x44, 0x33, 0x22, 0x11, 0x8b,
    0xc1, 0x5f, 0x5e, 0xc3, 0x90, 0x90, 0x90, 0x90};
// CGame::ShutDownForRestart's start: push esi; push edi; push 0; call rel32 (to
// the helper at +16) | add esp,4; pop edi; pop esi; ret.  Helper: mov
// eax,[esp+4]; add eax,7; ret  → returns 7
__declspec(allocate(".hktst")) unsigned char f_restart[24] = {
    0x56, 0x57, 0x6a, 0x00, 0xe8, 0x07, 0x00, 0x00, 0x00, 0x83, 0xc4, 0x04,
    0x5f, 0x5e, 0xc3, 0x90, 0x8b, 0x44, 0x24, 0x04, 0x83, 0xc0, 0x07, 0xc3};
// Already patched by "another tool": a leading jmp (to the next instruction),
// and an int3
__declspec(allocate(".hktst")) unsigned char f_jmp[16] = {
    0xe9, 0x00, 0x00, 0x00, 0x00, 0xb8, 0x05, 0x00,
    0x00, 0x00, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90};
__declspec(allocate(".hktst")) unsigned char f_int3[16] = {
    0xcc, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
    0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};
// 005: an after-target, CGame::Process's start again, returning 43
__declspec(allocate(".hktst")) unsigned char f_after[16] = {
    0x83, 0xec, 0x0c, 0x53, 0x56, 0x5e, 0x5b, 0x83,
    0xc4, 0x0c, 0xb8, 0x2b, 0x00, 0x00, 0x00, 0xc3};
// 006: a replace-target, CGangWars::AddKillToProvocation-like: push esi; mov
// esi,[esp+8] | then mov eax,esi; inc eax; pop esi; ret (returns x+1)
__declspec(allocate(".hktst")) unsigned char f_replace[16] = {
    0x56, 0x8b, 0x74, 0x24, 0x08, 0x8b, 0xc6, 0x40,
    0x5e, 0xc3, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};

volatile uint32_t g_data = 0; // in .data: not code
volatile uint32_t g_frames = 100;

namespace {

using IntFn = int(__cdecl *)(int);
using VoidIntFn = int(__cdecl *)();

IntFn o_init;
VoidIntFn o_proc, o_shut, o_restart, o_jmp;

int __cdecl DInit(int x) {
  Dispatch(0);
  return o_init(x);
}
int __cdecl DProc() {
  Dispatch(1);
  return o_proc();
}
int __cdecl DShut() {
  Dispatch(2);
  return o_shut();
}
int __cdecl DRestart() {
  Dispatch(3);
  return o_restart();
}
int __cdecl DJmp() {
  Dispatch(4);
  return o_jmp();
}

uint64_t Addr(const void *p_) { return reinterpret_cast<uintptr_t>(p_); }

std::vector<CHookTargetSpec> Four() {
  return {{HOOK_POINT_GAME_INIT, "init", reinterpret_cast<void *>(&DInit),
           reinterpret_cast<void **>(&o_init)},
          {HOOK_POINT_PER_FRAME, "proc", reinterpret_cast<void *>(&DProc),
           reinterpret_cast<void **>(&o_proc)},
          {HOOK_POINT_GAME_SHUTDOWN, "shut", reinterpret_cast<void *>(&DShut),
           reinterpret_cast<void **>(&o_shut)},
          {HOOK_POINT_GAME_SHUTDOWN, "restart",
           reinterpret_cast<void *>(&DRestart),
           reinterpret_cast<void **>(&o_restart)}};
}

SymbolLookup Lookup() {
  return [](std::string_view n) -> CLookupResult {
    if (n == "init")
      return {LOOKUP_FOUND, Addr(f_init)};
    if (n == "proc")
      return {LOOKUP_FOUND, Addr(f_proc)};
    if (n == "shut")
      return {LOOKUP_FOUND, Addr(f_shut)};
    if (n == "restart")
      return {LOOKUP_FOUND, Addr(f_restart)};
    if (n == "jmp")
      return {LOOKUP_FOUND, Addr(f_jmp)};
    if (n == "int3")
      return {LOOKUP_FOUND, Addr(f_int3)};
    if (n == "after")
      return {LOOKUP_FOUND, Addr(f_after)};
    if (n == "replace")
      return {LOOKUP_FOUND, Addr(f_replace)};
    if (n == "data")
      return {LOOKUP_FOUND, Addr(const_cast<uint32_t *>(&g_data))};
    return {LOOKUP_MISSING, 0};
  };
}

struct CRecorder {
  std::vector<int> m_Points;
  int m_nThrowOn = -1; // point id whose work throws
  int m_nFaultOn = -1; // point id whose work faults (SEH)
  std::vector<std::string> m_Faults;
};

void Work(eHookPointId p, size_t, void *pUser) {
  auto *pR = static_cast<CRecorder *>(pUser);
  pR->m_Points.push_back(static_cast<int>(p));
  if (static_cast<int>(p) == pR->m_nThrowOn)
    throw std::runtime_error("work threw");
  if (static_cast<int>(p) == pR->m_nFaultOn)
    *static_cast<volatile int *>(nullptr) = 1;
}

void Fault(eHookPointId p, const char *pWhat, void *pUser) {
  static_cast<CRecorder *>(pUser)->m_Faults.push_back(std::string(ToString(p)) +
                                                      " " + pWhat);
}

std::vector<unsigned char> Bytes(const unsigned char *pF, size_t n = 16) {
  return std::vector<unsigned char>(pF, pF + n);
}

} // namespace

TEST_CASE("the four real starts are hooked: dispatch first, results unchanged, "
          "every call counted") {
  const auto beforeInit = Bytes(f_init), beforeRestart = Bytes(f_restart);
  CWin32CodePatcher patcher(GetCurrentThreadId());
  CHookRegistry reg(patcher);
  CRecorder rec;
  CDispatchContext ctx{&reg, &Work, &Fault, &rec, &g_frames};
  SetDispatch(&ctx);
  reg.InstallAll(Four(), Lookup());
  for (const auto &t : reg.Targets())
    CHECK_MESSAGE(t.m_State == TARGET_INSTALLED,
                  t.m_Name << ": " << t.m_Reason);
  CHECK(f_init[0] == 0xe9); // MinHook's jump

  CHECK(reinterpret_cast<IntFn>(&f_init[0])(41) == 42);
  CHECK(reinterpret_cast<VoidIntFn>(&f_proc[0])() == 42);
  CHECK(reinterpret_cast<VoidIntFn>(&f_shut[0])() == 0x11223344);
  CHECK(reinterpret_cast<VoidIntFn>(&f_restart[0])() ==
        7); // the relocated call still lands
  CHECK(rec.m_Points == std::vector<int>{0, 1, 2, 2});

  for (int i = 0; i < 1000; ++i) {
    ++g_frames; // the "game" advances its frame counter before each update, as
                // CTimer does
    reinterpret_cast<VoidIntFn>(&f_proc[0])();
  }
  CHECK(reg.Targets()[1].m_nCalls == 1001);
  CHECK(GameFrames() == 1001);

  reg.RemoveAll();
  SetDispatch(nullptr);
  patcher.Shutdown();
  CHECK(Bytes(f_init) == beforeInit);
  CHECK(Bytes(f_restart) == beforeRestart);
}

TEST_CASE("refused: already patched, outside code, not the main thread; bytes "
          "unchanged") {
  const auto beforeJmp = Bytes(f_jmp), beforeInt3 = Bytes(f_int3);
  {
    CWin32CodePatcher patcher(GetCurrentThreadId());
    CHookRegistry reg(patcher);
    reg.InstallAll(
        {{HOOK_POINT_GAME_INIT, "jmp", reinterpret_cast<void *>(&DJmp),
          reinterpret_cast<void **>(&o_jmp)},
         {HOOK_POINT_PER_FRAME, "int3", reinterpret_cast<void *>(&DProc),
          reinterpret_cast<void **>(&o_proc)},
         {HOOK_POINT_GAME_SHUTDOWN, "data", reinterpret_cast<void *>(&DShut),
          reinterpret_cast<void **>(&o_shut)}},
        Lookup());
    CHECK(reg.Targets()[0].m_Reason == "already-patched e9");
    CHECK(reg.Targets()[1].m_Reason == "already-patched cc");
    CHECK(reg.Targets()[2].m_Reason == "outside-code");
    CHECK(Bytes(f_jmp) == beforeJmp);
    CHECK(Bytes(f_int3) == beforeInt3);
    CHECK(reinterpret_cast<VoidIntFn>(&f_jmp[0])() == 5);
  }
  {
    const DWORD main = GetCurrentThreadId();
    std::vector<CHookTarget> result;
    std::thread other([&] {
      CWin32CodePatcher patcher(main);
      CHookRegistry reg(patcher);
      reg.InstallAll(Four(), Lookup());
      result = reg.Targets();
    });
    other.join();
    for (const auto &t : result)
      CHECK(t.m_Reason == "not-main-thread");
    CHECK(f_init[0] == 0x56);
  }
}

TEST_CASE("a fault in a point's work is contained: logged once, point "
          "disabled, original still runs") {
  CWin32CodePatcher patcher(GetCurrentThreadId());
  CHookRegistry reg(patcher);
  CRecorder rec;
  rec.m_nThrowOn = static_cast<int>(HOOK_POINT_GAME_INIT);
  rec.m_nFaultOn = static_cast<int>(HOOK_POINT_PER_FRAME);
  CDispatchContext ctx{&reg, &Work, &Fault, &rec, nullptr};
  SetDispatch(&ctx);
  reg.InstallAll(Four(), Lookup());

  CHECK(reinterpret_cast<IntFn>(&f_init[0])(1) == 2);
  CHECK(reinterpret_cast<IntFn>(&f_init[0])(2) == 3);
  CHECK(reinterpret_cast<VoidIntFn>(&f_proc[0])() == 42);
  CHECK(reinterpret_cast<VoidIntFn>(&f_proc[0])() == 42);
  REQUIRE(rec.m_Faults.size() == 2);
  CHECK(rec.m_Faults[0] == "game-init exception");
  CHECK(rec.m_Faults[1] == "per-frame seh 0xc0000005");
  CHECK(reg.Disabled(HOOK_POINT_GAME_INIT));
  CHECK(reg.Disabled(HOOK_POINT_PER_FRAME));
  CHECK(rec.m_Points == std::vector<int>{0, 1}); // each faulting work ran once
  CHECK(reg.Targets()[0].m_nCalls == 2);         // still counted
  CHECK(GameFrames() == -1);                     // no frame counter given

  reg.RemoveAll();
  SetDispatch(nullptr);
  patcher.Shutdown();
}

TEST_CASE(
    "removal restores the first bytes exactly and the detour no longer runs") {
  const auto b1 = Bytes(f_init), b2 = Bytes(f_proc), b3 = Bytes(f_shut),
             b4 = Bytes(f_restart, 24);
  CWin32CodePatcher patcher(GetCurrentThreadId());
  CHookRegistry reg(patcher);
  CRecorder rec;
  CDispatchContext ctx{&reg, &Work, &Fault, &rec, nullptr};
  SetDispatch(&ctx);
  reg.InstallAll(Four(), Lookup());
  reg.RemoveAll();
  for (const auto &t : reg.Targets())
    CHECK(t.m_State == TARGET_REMOVED);
  CHECK(Bytes(f_init) == b1);
  CHECK(Bytes(f_proc) == b2);
  CHECK(Bytes(f_shut) == b3);
  CHECK(Bytes(f_restart, 24) == b4);
  CHECK(reinterpret_cast<IntFn>(&f_init[0])(9) == 10);
  CHECK(rec.m_Points.empty());
  reg.RemoveAll(); // idempotent
  SetDispatch(nullptr);
  patcher.Shutdown();
}

// ---- 005 T022
// ----------------------------------------------------------------------------------

namespace {

VoidIntFn o_after;
volatile int g_after_result =
    0; // what the original returned, set by the detour before dispatch
int g_seen_by_work = -1;

// After kind: the game's function first, then the core (pc_hook_points.cpp's
// menu and input detours)
int __cdecl DAfter() {
  const int r = o_after();
  g_after_result = r;
  Dispatch(0);
  return r;
}

void AfterWork(eHookPointId, size_t, void *) {
  g_seen_by_work = g_after_result;
}

} // namespace

TEST_CASE("005: an after-hook through MinHook runs the original before the "
          "core's work") {
  CWin32CodePatcher patcher(GetCurrentThreadId());
  CHookRegistry reg(patcher);
  CDispatchContext ctx{&reg, &AfterWork, nullptr, nullptr, nullptr};
  SetDispatch(&ctx);
  reg.InstallAll({{HOOK_POINT_MENU, "after", reinterpret_cast<void *>(&DAfter),
                   reinterpret_cast<void **>(&o_after), HOOK_AFTER}},
                 Lookup());
  REQUIRE(reg.Targets()[0].m_State == TARGET_INSTALLED);
  CHECK(reg.Targets()[0].m_Kind == HOOK_AFTER);
  CHECK(FormatHookLine(reg.Targets()[0]).m_Message.find("kind=after") !=
        std::string::npos);
  g_after_result = 0;
  CHECK(reinterpret_cast<VoidIntFn>(&f_after[0])() == 43);
  CHECK(g_seen_by_work == 43); // the original had run when the work ran
  CHECK(reg.Targets()[0].m_nCalls == 1);
  reg.RemoveAll();
  SetDispatch(nullptr);
  patcher.Shutdown();
  CHECK(f_after[0] == 0x83);
}

namespace {

// A fake RenderWare for the UI: rasters in memory, draws counted.
std::vector<unsigned char> g_pixels;
int g_draws = 0;
void *RwCreate(int w, int h, int, int) {
  g_pixels.assign(static_cast<size_t>(w) * h * 4, 0);
  return &g_pixels;
}
unsigned char *RwLock(void *, int, int) { return g_pixels.data(); }
void RwUnlock(void *) {}
void RwDestroy(void *) {}
int RwStride(void *) { return 0; }
int RwSet(int, void *) { return 1; }
int RwDraw(int, void *, int, unsigned short *, int) { return ++g_draws, 1; }
float RwOne() { return 1.0f; }
void RwWrite(void *, float, float, float, float, uint32_t, float, float) {}

} // namespace

TEST_CASE("005: a panel that faults (access violation) is contained by the SEH "
          "guard, disabled, logged once") {
  ui::CUiRwApi api;
  api.m_pRasterCreate = &RwCreate;
  api.m_pRasterLock = &RwLock;
  api.m_pRasterUnlock = &RwUnlock;
  api.m_pRasterDestroy = &RwDestroy;
  api.m_pRasterStride = &RwStride;
  api.m_pRenderStateSet = &RwSet;
  api.m_pIm2dRenderIndexed = &RwDraw;
  api.m_pNearScreenZ = &RwOne;
  api.m_pRecipNearZ = &RwOne;
  api.m_nVertexSize = 28;
  api.m_pWriteVertex = &RwWrite;

  const ui::CPadLayout l = ui::CPadLayout::PcLineage();
  std::vector<unsigned char> kb(l.m_nKbSize), oldKb(l.m_nKbSize),
      mouse(l.m_nMouseSize), oldMouse(l.m_nMouseSize);
  std::vector<std::string> log;
  uint64_t now = 0;
  ui::CUi u;
  REQUIRE(u.Init(
      api, l, {"0.3.0", "abc", "test"},
      [&](eLogLevel, const char *e, const std::string &m) {
        log.push_back(std::string(e) + ": " + m);
      },
      [&] { return now += 100; }, &SehGuard));
  int good = 0, bad = 0;
  u.RegisterPanel("core/test", "Faults", [&] {
    ++bad;
    ImGui::Begin("faulting");
    *static_cast<volatile int *>(nullptr) = 1;
  });
  u.RegisterPanel("core/test", "Good", [&] { ++good; });

  auto frame = [&](bool f10) {
    oldKb = kb;
    const int16_t v = f10 ? 255 : 0;
    std::memcpy(kb.data() + l.m_nF1 + 9 * 2, &v, 2);
    u.AfterUpdatePads(kb.data(), oldKb.data(), mouse.data(), oldMouse.data(),
                      640, 480);
    u.AfterDrawMenu(true, 9);
  };
  frame(false);
  frame(true); // opens
  frame(false);
  frame(false);
  REQUIRE(u.Open());
  CHECK(bad == 1);
  CHECK(good >= 2);
  int faults = 0;
  for (const auto &l : log)
    faults += l == "UI_PANEL_FAULT: panel=\"Faults\" owner=core/test fault=seh "
                   "0xc0000005 action=disabled";
  CHECK(faults == 1);
  CHECK(u.Available());
  u.Shutdown();
}

// ---- 006 T044a
// ---------------------------------------------------------------------------------

namespace {

IntFn o_replace; // filled by MinHook; a replace detour never calls it
CHookRegistry *g_replace_reg = nullptr;

// Replace kind: the core's version runs instead of the game's
// (pc_gang_wars.cpp's detours)
int __cdecl DReplace(int x) {
  if (g_replace_reg)
    g_replace_reg->Fired(0, 1);
  return x * 100;
}

} // namespace

TEST_CASE("006: a replace hook through MinHook runs instead of the original; "
          "removal restores it") {
  const auto before = Bytes(f_replace);
  CHECK(reinterpret_cast<IntFn>(&f_replace[0])(4) == 5);
  CWin32CodePatcher patcher(GetCurrentThreadId());
  CHookRegistry reg(patcher);
  g_replace_reg = &reg;
  reg.InstallAll(
      {{HOOK_POINT_PER_FRAME, "replace", reinterpret_cast<void *>(&DReplace),
        reinterpret_cast<void **>(&o_replace), HOOK_REPLACE}},
      Lookup());
  REQUIRE(reg.Targets()[0].m_State == TARGET_INSTALLED);
  CHECK(reg.Targets()[0].m_Kind == HOOK_REPLACE);
  CHECK(FormatHookLine(reg.Targets()[0]).m_Message.find("kind=replace") !=
        std::string::npos);
  CHECK(f_replace[0] == 0xe9);
  CHECK(reinterpret_cast<IntFn>(&f_replace[0])(4) ==
        400); // the replacement's result
  CHECK(reinterpret_cast<IntFn>(&f_replace[0])(7) == 700);
  CHECK(reg.Targets()[0].m_nCalls == 2);
  reg.RemoveAll();
  g_replace_reg = nullptr;
  patcher.Shutdown();
  CHECK(Bytes(f_replace) == before);
  CHECK(reinterpret_cast<IntFn>(&f_replace[0])(4) == 5); // the original again
}
