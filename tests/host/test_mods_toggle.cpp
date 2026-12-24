// 006 T032: turning mods on and off during play (research R12, spec clarification A).
#include "doctest.h"

#include <fstream>

#include "common/mods/storage.h"
#include "mods_fixture.h"

using namespace mods_test;

namespace {

void strict(ModsFixture& f, const std::string& id)
{
    fs::create_directories(f.root / "gtasamf" / "mod-data" / id);
    std::ofstream(f.root / "gtasamf" / "mod-data" / id / "settings.ini") << "conformance.strict=1\n";
    f.game.position = Vec3{1, 2, 3};
    f.game.status = PlayerStatus{100, 0, 0, 0};
    f.game.zones = {ZoneInfo{}, ZoneInfo{}};
}

} // namespace

TEST_CASE("toggle: off during a game unloads the mod and removes all it made")
{
    ModsFixture f;
    f.install("conformance-c");
    strict(f, "conformance-c");
    REQUIRE(f.start());
    f.run_frames(3);
    const OwnerId owner = 0;
    REQUIRE(f.game.blips.size() == 1);               // the kept blip
    REQUIRE(f.manager.pages().count(owner) == 1);
    REQUIRE(f.manager.textures().count(owner) == 1);
    REQUIRE(f.manager.debug_entries().count(owner) == 5);
    REQUIRE(f.manager.notifications().size() == 1);
    REQUIRE(f.game.policy != GangPolicy::game_default());

    REQUIRE(f.manager.set_enabled("conformance-c", false));
    CHECK(f.has("MOD_LOG", "id=conformance-c DONE conformance-c")); // on_unloading ran
    CHECK(f.has("MOD_UNLOADED", "id=conformance-c"));
    CHECK(f.has("MOD_DISABLED", "id=conformance-c by=player"));
    CHECK(f.game.blips.empty());
    CHECK(f.manager.pages().count(owner) == 0);
    CHECK(f.manager.textures().count(owner) == 0);
    CHECK(f.manager.debug_entries().count(owner) == 0);
    CHECK(f.manager.notifications().empty());
    CHECK(f.game.policy == GangPolicy::game_default());
    CHECK(f.manager.find("conformance-c")->state == ModState::Disabled);
    CHECK(load_enabled(f.root / "gtasamf" / "mods.ini").at("conformance-c") == false);

    const auto frames = f.manager.find("conformance-c")->stats[static_cast<int>(Event::Frame)].calls;
    f.run_frames(3);
    CHECK(f.manager.find("conformance-c")->stats[static_cast<int>(Event::Frame)].calls == frames); // no events
    std::string why;
    CHECK_FALSE(f.manager.set_enabled("conformance-c", false, &why));
    CHECK(why == "already off");
}

TEST_CASE("toggle: on during a game sends on_loaded, then on_game_start(1)")
{
    ModsFixture f;
    f.install("test-lifecycle");
    std::ofstream(f.root / "gtasamf" / "mods.ini") << "[mods]\ntest-lifecycle = disabled\n";
    REQUIRE(f.start());
    f.run_frames(5);
    CHECK(f.mod_log("test-lifecycle").empty());

    REQUIRE(f.manager.set_enabled("test-lifecycle", true));
    CHECK(f.has("MOD_ENABLED", "id=test-lifecycle by=player"));
    CHECK(f.has("MOD_LOADED", "id=test-lifecycle"));
    auto log = f.mod_log("test-lifecycle");
    REQUIRE(log.size() == 3);
    CHECK(log[0].rfind("on_loaded", 0) == 0);
    CHECK(log[2].rfind("on_game_start mid_game=1 running=1", 0) == 0);
    f.run_frames(100);
    CHECK(f.mod_log("test-lifecycle").back() == "on_frame n=100 dt_ms=33");
    CHECK(load_enabled(f.root / "gtasamf" / "mods.ini").at("test-lifecycle") == true);
    std::string why;
    CHECK_FALSE(f.manager.set_enabled("test-lifecycle", true, &why));
    CHECK(why == "already on");
}

TEST_CASE("toggle: on in the menu sends on_loaded only; the next game starts it normally")
{
    ModsFixture f;
    f.install("test-lifecycle");
    REQUIRE(f.start());
    REQUIRE(f.manager.set_enabled("test-lifecycle", false));
    REQUIRE(f.manager.set_enabled("test-lifecycle", true));
    CHECK(f.mod_log("test-lifecycle").size() == 5); // loaded twice (2 lines each) + on_unloading
    f.run_frames(1);
    CHECK(f.mod_log("test-lifecycle").back().rfind("on_game_start mid_game=0", 0) == 0);
}

TEST_CASE("toggle: the states survive a restart; a new mod is on by default (FR-009)")
{
    ModsFixture f;
    f.install("test-lifecycle");
    f.install("conformance-c");
    REQUIRE(f.start());
    REQUIRE(f.manager.set_enabled("conformance-c", false));
    f.manager.stop();

    f.lines.clear();
    f.install("conformance-cpp"); // new since the last session
    REQUIRE(f.start());
    CHECK(f.manager.find("conformance-c")->state == ModState::Disabled);
    CHECK(f.manager.find("conformance-cpp")->state == ModState::Running);
    CHECK(f.manager.find("test-lifecycle")->state == ModState::Running);
    CHECK_FALSE(f.has("MOD_LOADED", "id=conformance-c "));
}

TEST_CASE("toggle: a mod that failed its checks can't be turned on; unknown ids are refused")
{
    ModsFixture f;
    fs::create_directories(f.root / "mods" / "broken");
    std::ofstream(f.root / "mods" / "broken" / "mod.ini") << "[mod]\nid = broken\nname = Broken\n";
    REQUIRE(f.start());
    std::string why;
    CHECK_FALSE(f.manager.set_enabled("broken", true, &why));
    CHECK(why == "the mod failed its checks");
    CHECK_FALSE(f.manager.set_enabled("nope", true, &why));
    CHECK(why == "no such mod");
}

// ---- T034: the Mods window's rows -------------------------------------------------------------

#include "common/ui/ui_mods_window.h"

TEST_CASE("Mods window rows: details, kind, state, toggles")
{
    ModsFixture f;
    f.install("test-lifecycle");
    f.install("conformance-lua");
    fs::create_directories(f.root / "mods" / "broken");
    std::ofstream(f.root / "mods" / "broken" / "mod.ini") << "[mod]\nid = broken\nname = Broken\n";
    REQUIRE(f.start());
    REQUIRE(f.manager.set_enabled("conformance-lua", false));

    auto rows = gtasamf::ui::mods_rows(f.manager);
    REQUIRE(rows.size() == 3);
    CHECK(rows[0].id == "broken");
    CHECK(rows[0].state == "failed: no mod.wasm");
    CHECK_FALSE(rows[0].can_toggle);
    CHECK(rows[1].id == "conformance-lua");
    CHECK(rows[1].name == "Conformance (Lua)");
    CHECK(rows[1].kind == "Lua");
    CHECK(rows[1].state == "off");
    CHECK_FALSE(rows[1].on);
    CHECK(rows[1].can_toggle);
    CHECK(rows[2].name == "Lifecycle test");
    CHECK(rows[2].author == "gtasamf");
    CHECK(rows[2].version == "1.0");
    CHECK(rows[2].kind == "compiled");
    CHECK(rows[2].state == "running");
    CHECK(rows[2].on);
    CHECK_FALSE(rows[2].loose);
}

#include "common/ui/ui_notifications.h"

TEST_CASE("toasts: three at a time, each timed from when it shows; the rest wait")
{
    ModsFixture f;
    f.install("test-hostapi", "toasty");
    std::ofstream(f.root / "mods" / "toasty" / "mod.ini") << "[mod]\nid = toasty\nname = toasty\n";
    fs::create_directories(f.root / "gtasamf" / "mod-data" / "toasty");
    std::ofstream(f.root / "gtasamf" / "mod-data" / "toasty" / "settings.ini") << "scenario=limits\n";
    f.game.position = Vec3{};
    REQUIRE(f.start());
    f.run_frames(1); // queues 8 two-second toasts
    auto& q = f.manager.notifications();
    REQUIRE(q.size() == 8);
    gtasamf::ui::update_toasts(f.manager);
    int started = 0;
    for (const Notification& n : q) started += n.until_ms != 0;
    CHECK(started == gtasamf::ui::kVisibleToasts);
    CHECK(q[0].until_ms >= f.manager.now_ms() + 1900);
    CHECK(q[3].until_ms == 0);
}
