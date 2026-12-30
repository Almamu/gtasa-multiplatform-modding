// 004 T007: the hook registry (core/common/hook_registry) over a fake patcher
// and a fake symbol lookup, per contracts/hook-registry.md. No game, no OS.
#include "doctest.h"

#include <map>
#include <string>
#include <vector>

#include "common/hook_registry.h"

using namespace gtasamf;

namespace {

// Game "memory": a few functions' first bytes, by address.
struct CFakePatcher : CCodePatcher {
  std::map<uint64_t, std::vector<uint8_t>> m_Mem;
  uint64_t m_nCodeLo = 0x401000, m_nCodeHi = 0x856000;
  bool m_bMainThread = true;
  std::string m_HookError; // returned by hook() when set
  bool m_bCorruptOnUnhook = false;
  std::vector<std::string> m_Calls;

  bool Read(uint64_t a, uint8_t *pOut, size_t n) override {
    auto it = m_Mem.find(a);
    if (it == m_Mem.end())
      return false;
    for (size_t i = 0; i < n; ++i)
      pOut[i] = i < it->second.size() ? it->second[i] : 0;
    return true;
  }
  bool IsCode(uint64_t a) override { return a >= m_nCodeLo && a < m_nCodeHi; }
  bool OnMainThread() override { return m_bMainThread; }
  std::string Hook(uint64_t a, void *, void **pTramp) override {
    m_Calls.push_back("hook " + std::to_string(a));
    if (!m_HookError.empty())
      return m_HookError;
    m_Mem[a][0] = 0xE9; // the jump MinHook writes
    if (pTramp)
      *pTramp = reinterpret_cast<void *>(0x1234);
    return {};
  }
  std::string Unhook(uint64_t a) override {
    m_Calls.push_back("unhook " + std::to_string(a));
    m_Mem[a][0] = m_Saved.count(a) ? m_Saved[a] : m_Mem[a][0];
    if (m_bCorruptOnUnhook)
      m_Mem[a][1] ^= 0xFF;
    return {};
  }
  std::map<uint64_t, uint8_t> m_Saved;
  void Put(uint64_t a, std::vector<uint8_t> bytes) {
    bytes.resize(HOOK_ORIGINAL_BYTES, 0x90);
    m_Saved[a] = bytes[0];
    m_Mem[a] = bytes;
  }
};

// The game's real first bytes (research R3).
const std::vector<uint8_t> INIT{0x56, 0x8b, 0x74, 0x24, 0x08, 0x56};
const std::vector<uint8_t> PROCESS{0x83, 0xec, 0x0c, 0x53, 0x56, 0x57};
const std::vector<uint8_t> SHUTDOWN{0x56, 0x57, 0xb9, 0x40, 0x42, 0xbb, 0x00};
const std::vector<uint8_t> RESTART{0x56, 0x57, 0x6a, 0x00, 0xe8,
                                   0x67, 0x45, 0x1f, 0x00};

int g_dummy;
void *D() { return &g_dummy; }
void *t0;
void *t1;
void *t2;
void *t3;

std::vector<CHookTargetSpec> Specs() {
  return {
      {HOOK_POINT_GAME_INIT, "?Initialise@CGame@@SA_NPBD@Z", D(), &t0},
      {HOOK_POINT_PER_FRAME, "?Process@CGame@@SAXXZ", D(), &t1},
      {HOOK_POINT_GAME_SHUTDOWN, "?Shutdown@CGame@@SA_NXZ", D(), &t2},
      {HOOK_POINT_GAME_SHUTDOWN, "?ShutDownForRestart@CGame@@SAXXZ", D(), &t3}};
}

std::map<std::string, CLookupResult> Found() {
  return {{"?Initialise@CGame@@SA_NPBD@Z", {LOOKUP_FOUND, 0x53bc80}},
          {"?Process@CGame@@SAXXZ", {LOOKUP_FOUND, 0x53bee0}},
          {"?Shutdown@CGame@@SA_NXZ", {LOOKUP_FOUND, 0x53c900}},
          {"?ShutDownForRestart@CGame@@SAXXZ", {LOOKUP_FOUND, 0x53c550}}};
}

SymbolLookup LookupFrom(const std::map<std::string, CLookupResult> &m) {
  return [m](std::string_view n) {
    auto it = m.find(std::string(n));
    return it == m.end() ? CLookupResult{LOOKUP_MISSING, 0} : it->second;
  };
}

CFakePatcher Game() {
  CFakePatcher p;
  p.Put(0x53bc80, INIT);
  p.Put(0x53bee0, PROCESS);
  p.Put(0x53c900, SHUTDOWN);
  p.Put(0x53c550, RESTART);
  return p;
}

} // namespace

TEST_CASE("all four targets install; points installed; owners recorded") {
  CFakePatcher p = Game();
  CHookRegistry r(p);
  r.InstallAll(Specs(), LookupFrom(Found()));
  REQUIRE(r.Targets().size() == 4);
  for (const auto &t : r.Targets()) {
    CHECK(t.m_State == TARGET_INSTALLED);
    CHECK(t.m_Owner == std::string("core/") + ToString(t.m_Point));
  }
  CHECK(r.Targets()[0].m_Original[0] == 0x56); // read before hooking
  CHECK(r.Targets()[3].m_nAddress == 0x53c550);
  CHECK(r.PointState(HOOK_POINT_GAME_INIT) == POINT_INSTALLED);
  CHECK(r.PointState(HOOK_POINT_GAME_SHUTDOWN) == POINT_INSTALLED);
  CHECK(t0 == reinterpret_cast<void *>(0x1234));

  auto line = FormatHookLine(r.Targets()[1]);
  CHECK(line.m_Level == LOG_LEVEL_INFO);
  CHECK(line.m_Event == "HOOK");
  CHECK(line.m_Message ==
        "point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ "
        "address=0x0053bee0 state=installed");
}

TEST_CASE("lookup refusals: missing, ambiguous, symbols unavailable; patcher "
          "never called") {
  auto m = Found();
  m["?Process@CGame@@SAXXZ"] = {LOOKUP_AMBIGUOUS, 0};
  m.erase("?Shutdown@CGame@@SA_NXZ");
  m["?Initialise@CGame@@SA_NPBD@Z"] = {LOOKUP_UNAVAILABLE, 0};
  CFakePatcher p = Game();
  CHookRegistry r(p);
  r.InstallAll(Specs(), LookupFrom(m));
  CHECK(r.Targets()[0].m_Reason == "symbols-unavailable");
  CHECK(r.Targets()[1].m_Reason == "ambiguous");
  CHECK(r.Targets()[2].m_Reason == "missing");
  CHECK(r.Targets()[3].m_State == TARGET_INSTALLED);
  for (int i = 0; i < 3; ++i)
    CHECK(r.Targets()[i].m_State == TARGET_REFUSED);
  CHECK(p.m_Calls.size() == 1); // only the fourth was hooked
  CHECK(r.PointState(HOOK_POINT_GAME_INIT) == POINT_UNAVAILABLE);
  CHECK(r.PointState(HOOK_POINT_GAME_SHUTDOWN) == POINT_PARTIAL);

  auto line = FormatHookLine(r.Targets()[1]);
  CHECK(line.m_Level == LOG_LEVEL_WARN);
  CHECK(line.m_Message ==
        "point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ "
        "state=refused reason=ambiguous");
}

TEST_CASE("already patched (E9, EB, CC), outside code, not main thread, "
          "MinHook refusals") {
  for (uint8_t first : {0xE9, 0xEB, 0xCC}) {
    CFakePatcher p = Game();
    p.Put(0x53bee0, {first, 0x00, 0x00, 0x00, 0x00});
    auto before = p.m_Mem[0x53bee0];
    CHookRegistry r(p);
    r.InstallAll(Specs(), LookupFrom(Found()));
    char want[32];
    std::snprintf(want, sizeof(want), "already-patched %02x", first);
    CHECK(r.Targets()[1].m_Reason == want);
    CHECK(p.m_Mem[0x53bee0] == before); // not one byte changed
  }
  {
    auto m = Found();
    m["?Process@CGame@@SAXXZ"] = {LOOKUP_FOUND, 0xb7cb4c}; // .data
    CFakePatcher p = Game();
    CHookRegistry r(p);
    r.InstallAll(Specs(), LookupFrom(m));
    CHECK(r.Targets()[1].m_Reason == "outside-code");
  }
  {
    CFakePatcher p = Game();
    p.m_bMainThread = false;
    CHookRegistry r(p);
    r.InstallAll(Specs(), LookupFrom(Found()));
    for (const auto &t : r.Targets())
      CHECK(t.m_Reason == "not-main-thread");
    CHECK(p.m_Calls.empty());
  }
  {
    CFakePatcher p = Game();
    p.m_HookError = "minhook MH_ERROR_UNSUPPORTED_FUNCTION";
    CHookRegistry r(p);
    r.InstallAll(Specs(), LookupFrom(Found()));
    CHECK(r.Targets()[0].m_Reason == "minhook MH_ERROR_UNSUPPORTED_FUNCTION");
    CHECK(r.PointState(HOOK_POINT_PER_FRAME) == POINT_UNAVAILABLE);
  }
}

TEST_CASE("a function already targeted by another point is refused "
          "(duplicate-target)") {
  auto s = Specs();
  s.push_back({HOOK_POINT_PER_FRAME, "?Initialise@CGame@@SA_NPBD@Z", D(), &t1});
  auto m = Found();
  CFakePatcher p = Game();
  CHookRegistry r(p);
  r.InstallAll(s, LookupFrom(m));
  CHECK(r.Targets()[0].m_State == TARGET_INSTALLED);
  CHECK(r.Targets()[4].m_State == TARGET_REFUSED);
  CHECK(r.Targets()[4].m_Reason == "duplicate-target");

  // two names at one address are one function too
  auto s2 = Specs();
  auto m2 = Found();
  m2["?Process@CGame@@SAXXZ"] = {LOOKUP_FOUND, 0x53bc80};
  CFakePatcher p2 = Game();
  CHookRegistry r2(p2);
  r2.InstallAll(s2, LookupFrom(m2));
  CHECK(r2.Targets()[1].m_Reason == "duplicate-target");
}

TEST_CASE("remove_all restores and checks the bytes; mismatch is "
          "restore-failed; idempotent") {
  CFakePatcher p = Game();
  CHookRegistry r(p);
  r.InstallAll(Specs(), LookupFrom(Found()));
  CHECK(p.m_Mem[0x53bc80][0] == 0xE9);
  r.RemoveAll();
  for (const auto &t : r.Targets())
    CHECK(t.m_State == TARGET_REMOVED);
  CHECK(p.m_Mem[0x53bc80][0] == 0x56);
  auto n = p.m_Calls.size();
  r.RemoveAll();
  CHECK(p.m_Calls.size() == n);

  CFakePatcher q = Game();
  CHookRegistry r2(q);
  r2.InstallAll(Specs(), LookupFrom(Found()));
  q.m_bCorruptOnUnhook = true;
  r2.RemoveAll();
  CHECK(r2.Targets()[0].m_State == TARGET_RESTORE_FAILED);
  auto line = FormatHookRemoved(r2.Targets()[0], -1);
  CHECK(line.m_Level == LOG_LEVEL_ERROR);
  CHECK(line.m_Event == "HOOK_REMOVED");
  CHECK(line.m_Message.find(" restored=no") != std::string::npos);
}

TEST_CASE(
    "fired counts and times per target; disabled points; HOOK_REMOVED fields") {
  CFakePatcher p = Game();
  CHookRegistry r(p);
  r.InstallAll(Specs(), LookupFrom(Found()));
  r.Fired(1, 3);
  r.Fired(1, 9);
  r.Fired(1, 0);
  CHECK(r.Targets()[1].m_nCalls == 3);
  CHECK(r.Targets()[1].m_nTotalUs == 12);
  CHECK(r.Targets()[1].m_nMaxUs == 9);
  CHECK_FALSE(r.Disabled(HOOK_POINT_PER_FRAME));
  r.Disable(HOOK_POINT_PER_FRAME);
  CHECK(r.Disabled(HOOK_POINT_PER_FRAME));
  r.RemoveAll();
  auto line = FormatHookRemoved(r.Targets()[1], 3);
  CHECK(line.m_Message ==
        "point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ "
        "calls=3 game_frames=3 avg_us=4 max_us=9 restored=yes");
  CHECK(FormatHookRemoved(r.Targets()[1], -1)
            .m_Message.find(" game_frames=unknown ") != std::string::npos);
  CHECK(FormatHookRemoved(r.Targets()[0], 3).m_Message.find("game_frames") ==
        std::string::npos);
}

TEST_CASE("005: after hooks install like before hooks; the kind is recorded "
          "and logged") {
  CFakePatcher p = Game();
  p.Put(0x53e530, {0x83, 0x3d, 0xa4, 0x67, 0xba, 0x00,
                   0x00}); // drawMenu's start (cmp [m_bMenuActive],0)
  CHookRegistry r(p);
  auto s = Specs();
  s.push_back({HOOK_POINT_GAME_INIT, "?drawMenu@@YAXXZ", D(), &t0, HOOK_AFTER});
  auto m = Found();
  m["?drawMenu@@YAXXZ"] = {LOOKUP_FOUND, 0x53e530};
  r.InstallAll(s, LookupFrom(m));
  REQUIRE(r.Targets().size() == 5);
  CHECK(r.Targets()[4].m_State == TARGET_INSTALLED);
  CHECK(r.Targets()[4].m_Kind == HOOK_AFTER);
  CHECK(r.Targets()[0].m_Kind == HOOK_BEFORE);
  CHECK(FormatHookLine(r.Targets()[4])
            .m_Message.find(" kind=after state=installed") !=
        std::string::npos);
  CHECK(FormatHookLine(r.Targets()[0]).m_Message.find("kind=") ==
        std::string::npos);
}

TEST_CASE("006: replace hooks install, log kind=replace and restore like the "
          "others (FR-023)") {
  CFakePatcher p = Game();
  p.Put(0x443950, {0x55, 0x8b, 0xec, 0x83, 0xe4,
                   0xf8}); // CGangWars::AddKillToProvocation's start
  CHookRegistry r(p);
  std::vector<CHookTargetSpec> s = {{HOOK_POINT_GANG_POLICY,
                                     "?AddKillToProvocation@CGangWars@@SAXH@Z",
                                     D(), &t0, HOOK_REPLACE}};
  std::map<std::string, CLookupResult> m;
  m["?AddKillToProvocation@CGangWars@@SAXH@Z"] = {LOOKUP_FOUND, 0x443950};
  r.InstallAll(s, LookupFrom(m));
  REQUIRE(r.Targets().size() == 1);
  CHECK(r.Targets()[0].m_State == TARGET_INSTALLED);
  CHECK(r.Targets()[0].m_Kind == HOOK_REPLACE);
  CHECK(FormatHookLine(r.Targets()[0]).m_Message ==
        "point=gang-policy owner=core/gang-policy "
        "function=?AddKillToProvocation@CGangWars@@SAXH@Z "
        "address=0x00443950 kind=replace state=installed");
  r.RemoveAll();
  CHECK(r.Targets()[0].m_State == TARGET_REMOVED);
  CHECK(ToString(HOOK_POINT_HUD_DRAW) == std::string("hud-draw"));
}
