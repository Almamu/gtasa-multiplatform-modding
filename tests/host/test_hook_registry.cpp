// 004 T007: the hook registry (core/common/hook_registry) over a fake patcher and a fake symbol
// lookup, per contracts/hook-registry.md. No game, no OS.
#include "doctest.h"

#include <map>
#include <string>
#include <vector>

#include "common/hook_registry.h"

using namespace gtasamf;

namespace {

// Game "memory": a few functions' first bytes, by address.
struct FakePatcher : CodePatcher {
    std::map<std::uint64_t, std::vector<std::uint8_t>> mem;
    std::uint64_t code_lo = 0x401000, code_hi = 0x856000;
    bool main_thread = true;
    std::string hook_error;      // returned by hook() when set
    bool corrupt_on_unhook = false;
    std::vector<std::string> calls;

    bool read(std::uint64_t a, std::uint8_t* out, std::size_t n) override
    {
        auto it = mem.find(a);
        if (it == mem.end()) return false;
        for (std::size_t i = 0; i < n; ++i) out[i] = i < it->second.size() ? it->second[i] : 0;
        return true;
    }
    bool is_code(std::uint64_t a) override { return a >= code_lo && a < code_hi; }
    bool on_main_thread() override { return main_thread; }
    std::string hook(std::uint64_t a, void*, void** tramp) override
    {
        calls.push_back("hook " + std::to_string(a));
        if (!hook_error.empty()) return hook_error;
        mem[a][0] = 0xE9; // the jump MinHook writes
        if (tramp) *tramp = reinterpret_cast<void*>(0x1234);
        return {};
    }
    std::string unhook(std::uint64_t a) override
    {
        calls.push_back("unhook " + std::to_string(a));
        mem[a][0] = saved.count(a) ? saved[a] : mem[a][0];
        if (corrupt_on_unhook) mem[a][1] ^= 0xFF;
        return {};
    }
    std::map<std::uint64_t, std::uint8_t> saved;
    void put(std::uint64_t a, std::vector<std::uint8_t> bytes)
    {
        bytes.resize(kHookOriginalBytes, 0x90);
        saved[a] = bytes[0];
        mem[a] = bytes;
    }
};

// The game's real first bytes (research R3).
const std::vector<std::uint8_t> kInit{0x56, 0x8b, 0x74, 0x24, 0x08, 0x56};
const std::vector<std::uint8_t> kProcess{0x83, 0xec, 0x0c, 0x53, 0x56, 0x57};
const std::vector<std::uint8_t> kShutdown{0x56, 0x57, 0xb9, 0x40, 0x42, 0xbb, 0x00};
const std::vector<std::uint8_t> kRestart{0x56, 0x57, 0x6a, 0x00, 0xe8, 0x67, 0x45, 0x1f, 0x00};

int g_dummy;
void* d() { return &g_dummy; }
void* t0;
void* t1;
void* t2;
void* t3;

std::vector<HookTargetSpec> specs()
{
    return {{HookPointId::GameInit, "?Initialise@CGame@@SA_NPBD@Z", d(), &t0},
            {HookPointId::PerFrame, "?Process@CGame@@SAXXZ", d(), &t1},
            {HookPointId::GameShutdown, "?Shutdown@CGame@@SA_NXZ", d(), &t2},
            {HookPointId::GameShutdown, "?ShutDownForRestart@CGame@@SAXXZ", d(), &t3}};
}

std::map<std::string, LookupResult> found()
{
    return {{"?Initialise@CGame@@SA_NPBD@Z", {LookupStatus::Found, 0x53bc80}},
            {"?Process@CGame@@SAXXZ", {LookupStatus::Found, 0x53bee0}},
            {"?Shutdown@CGame@@SA_NXZ", {LookupStatus::Found, 0x53c900}},
            {"?ShutDownForRestart@CGame@@SAXXZ", {LookupStatus::Found, 0x53c550}}};
}

SymbolLookup lookup_from(std::map<std::string, LookupResult> m)
{
    return [m](std::string_view n) {
        auto it = m.find(std::string(n));
        return it == m.end() ? LookupResult{LookupStatus::Missing, 0} : it->second;
    };
}

FakePatcher game()
{
    FakePatcher p;
    p.put(0x53bc80, kInit);
    p.put(0x53bee0, kProcess);
    p.put(0x53c900, kShutdown);
    p.put(0x53c550, kRestart);
    return p;
}

} // namespace

TEST_CASE("all four targets install; points installed; owners recorded")
{
    FakePatcher p = game();
    HookRegistry r(p);
    r.install_all(specs(), lookup_from(found()));
    REQUIRE(r.targets().size() == 4);
    for (const auto& t : r.targets()) {
        CHECK(t.state == TargetState::Installed);
        CHECK(t.owner == std::string("core/") + to_string(t.point));
    }
    CHECK(r.targets()[0].original[0] == 0x56); // read before hooking
    CHECK(r.targets()[3].address == 0x53c550);
    CHECK(r.point_state(HookPointId::GameInit) == PointState::Installed);
    CHECK(r.point_state(HookPointId::GameShutdown) == PointState::Installed);
    CHECK(t0 == reinterpret_cast<void*>(0x1234));

    auto line = format_hook_line(r.targets()[1]);
    CHECK(line.level == LogLevel::Info);
    CHECK(line.event == "HOOK");
    CHECK(line.message == "point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ "
                          "address=0x0053bee0 state=installed");
}

TEST_CASE("lookup refusals: missing, ambiguous, symbols unavailable; patcher never called")
{
    auto m = found();
    m["?Process@CGame@@SAXXZ"] = {LookupStatus::Ambiguous, 0};
    m.erase("?Shutdown@CGame@@SA_NXZ");
    m["?Initialise@CGame@@SA_NPBD@Z"] = {LookupStatus::Unavailable, 0};
    FakePatcher p = game();
    HookRegistry r(p);
    r.install_all(specs(), lookup_from(m));
    CHECK(r.targets()[0].reason == "symbols-unavailable");
    CHECK(r.targets()[1].reason == "ambiguous");
    CHECK(r.targets()[2].reason == "missing");
    CHECK(r.targets()[3].state == TargetState::Installed);
    for (int i = 0; i < 3; ++i) CHECK(r.targets()[i].state == TargetState::Refused);
    CHECK(p.calls.size() == 1); // only the fourth was hooked
    CHECK(r.point_state(HookPointId::GameInit) == PointState::Unavailable);
    CHECK(r.point_state(HookPointId::GameShutdown) == PointState::Partial);

    auto line = format_hook_line(r.targets()[1]);
    CHECK(line.level == LogLevel::Warn);
    CHECK(line.message == "point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ "
                          "state=refused reason=ambiguous");
}

TEST_CASE("already patched (E9, EB, CC), outside code, not main thread, MinHook refusals")
{
    for (std::uint8_t first : {0xE9, 0xEB, 0xCC}) {
        FakePatcher p = game();
        p.put(0x53bee0, {first, 0x00, 0x00, 0x00, 0x00});
        auto before = p.mem[0x53bee0];
        HookRegistry r(p);
        r.install_all(specs(), lookup_from(found()));
        char want[32];
        std::snprintf(want, sizeof(want), "already-patched %02x", first);
        CHECK(r.targets()[1].reason == want);
        CHECK(p.mem[0x53bee0] == before); // not one byte changed
    }
    {
        auto m = found();
        m["?Process@CGame@@SAXXZ"] = {LookupStatus::Found, 0xb7cb4c}; // .data
        FakePatcher p = game();
        HookRegistry r(p);
        r.install_all(specs(), lookup_from(m));
        CHECK(r.targets()[1].reason == "outside-code");
    }
    {
        FakePatcher p = game();
        p.main_thread = false;
        HookRegistry r(p);
        r.install_all(specs(), lookup_from(found()));
        for (const auto& t : r.targets()) CHECK(t.reason == "not-main-thread");
        CHECK(p.calls.empty());
    }
    {
        FakePatcher p = game();
        p.hook_error = "minhook MH_ERROR_UNSUPPORTED_FUNCTION";
        HookRegistry r(p);
        r.install_all(specs(), lookup_from(found()));
        CHECK(r.targets()[0].reason == "minhook MH_ERROR_UNSUPPORTED_FUNCTION");
        CHECK(r.point_state(HookPointId::PerFrame) == PointState::Unavailable);
    }
}

TEST_CASE("a function already targeted by another point is refused (duplicate-target)")
{
    auto s = specs();
    s.push_back({HookPointId::PerFrame, "?Initialise@CGame@@SA_NPBD@Z", d(), &t1});
    auto m = found();
    FakePatcher p = game();
    HookRegistry r(p);
    r.install_all(s, lookup_from(m));
    CHECK(r.targets()[0].state == TargetState::Installed);
    CHECK(r.targets()[4].state == TargetState::Refused);
    CHECK(r.targets()[4].reason == "duplicate-target");

    // two names at one address are one function too
    auto s2 = specs();
    auto m2 = found();
    m2["?Process@CGame@@SAXXZ"] = {LookupStatus::Found, 0x53bc80};
    FakePatcher p2 = game();
    HookRegistry r2(p2);
    r2.install_all(s2, lookup_from(m2));
    CHECK(r2.targets()[1].reason == "duplicate-target");
}

TEST_CASE("remove_all restores and checks the bytes; mismatch is restore-failed; idempotent")
{
    FakePatcher p = game();
    HookRegistry r(p);
    r.install_all(specs(), lookup_from(found()));
    CHECK(p.mem[0x53bc80][0] == 0xE9);
    r.remove_all();
    for (const auto& t : r.targets()) CHECK(t.state == TargetState::Removed);
    CHECK(p.mem[0x53bc80][0] == 0x56);
    auto n = p.calls.size();
    r.remove_all();
    CHECK(p.calls.size() == n);

    FakePatcher q = game();
    HookRegistry r2(q);
    r2.install_all(specs(), lookup_from(found()));
    q.corrupt_on_unhook = true;
    r2.remove_all();
    CHECK(r2.targets()[0].state == TargetState::RestoreFailed);
    auto line = format_hook_removed(r2.targets()[0], -1);
    CHECK(line.level == LogLevel::Error);
    CHECK(line.event == "HOOK_REMOVED");
    CHECK(line.message.find(" restored=no") != std::string::npos);
}

TEST_CASE("fired counts and times per target; disabled points; HOOK_REMOVED fields")
{
    FakePatcher p = game();
    HookRegistry r(p);
    r.install_all(specs(), lookup_from(found()));
    r.fired(1, 3);
    r.fired(1, 9);
    r.fired(1, 0);
    CHECK(r.targets()[1].calls == 3);
    CHECK(r.targets()[1].total_us == 12);
    CHECK(r.targets()[1].max_us == 9);
    CHECK_FALSE(r.disabled(HookPointId::PerFrame));
    r.disable(HookPointId::PerFrame);
    CHECK(r.disabled(HookPointId::PerFrame));
    r.remove_all();
    auto line = format_hook_removed(r.targets()[1], 3);
    CHECK(line.message == "point=per-frame owner=core/per-frame function=?Process@CGame@@SAXXZ "
                          "calls=3 game_frames=3 avg_us=4 max_us=9 restored=yes");
    CHECK(format_hook_removed(r.targets()[1], -1).message.find(" game_frames=unknown ") !=
          std::string::npos);
    CHECK(format_hook_removed(r.targets()[0], 3).message.find("game_frames") == std::string::npos);
}

TEST_CASE("005: after hooks install like before hooks; the kind is recorded and logged")
{
    FakePatcher p = game();
    p.put(0x53e530, {0x83, 0x3d, 0xa4, 0x67, 0xba, 0x00, 0x00}); // drawMenu's start (cmp [m_bMenuActive],0)
    HookRegistry r(p);
    auto s = specs();
    s.push_back({HookPointId::GameInit, "?drawMenu@@YAXXZ", d(), &t0, HookKind::After});
    auto m = found();
    m["?drawMenu@@YAXXZ"] = {LookupStatus::Found, 0x53e530};
    r.install_all(s, lookup_from(m));
    REQUIRE(r.targets().size() == 5);
    CHECK(r.targets()[4].state == TargetState::Installed);
    CHECK(r.targets()[4].kind == HookKind::After);
    CHECK(r.targets()[0].kind == HookKind::Before);
    CHECK(format_hook_line(r.targets()[4]).message.find(" kind=after state=installed") !=
          std::string::npos);
    CHECK(format_hook_line(r.targets()[0]).message.find("kind=") == std::string::npos);
}

TEST_CASE("006: replace hooks install, log kind=replace and restore like the others (FR-023)")
{
    FakePatcher p = game();
    p.put(0x443950, {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8}); // CGangWars::AddKillToProvocation's start
    HookRegistry r(p);
    std::vector<HookTargetSpec> s = {{HookPointId::GangPolicy, "?AddKillToProvocation@CGangWars@@SAXH@Z", d(),
                                      &t0, HookKind::Replace}};
    std::map<std::string, LookupResult> m;
    m["?AddKillToProvocation@CGangWars@@SAXH@Z"] = {LookupStatus::Found, 0x443950};
    r.install_all(s, lookup_from(m));
    REQUIRE(r.targets().size() == 1);
    CHECK(r.targets()[0].state == TargetState::Installed);
    CHECK(r.targets()[0].kind == HookKind::Replace);
    CHECK(format_hook_line(r.targets()[0]).message ==
          "point=gang-policy owner=core/gang-policy function=?AddKillToProvocation@CGangWars@@SAXH@Z "
          "address=0x00443950 kind=replace state=installed");
    r.remove_all();
    CHECK(r.targets()[0].state == TargetState::Removed);
    CHECK(to_string(HookPointId::HudDraw) == std::string("hud-draw"));
}
