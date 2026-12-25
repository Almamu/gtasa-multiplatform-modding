// 006 T029: developer mode (research R16): GTASAMF_DEVMODE=1 or dev_mode = 1 in gtasamf/gtasamf.ini;
// src/ overrides the packed scripts, a folder without mod.wasm loads from src/, MODS dev_mode=on
// (WARN), MOD_LOADED source=loose; loose scripts are ignored when it's off.
#include "doctest.h"

#include <cstdlib>
#include <fstream>

#include "common/mods/storage.h"
#include "mods_fixture.h"

using namespace mods_test;

namespace {

const char* kIni = "[mod]\nid = dev-lua\nname = Dev\nlanguage = lua\nentry = main.lua\napi = 1.0\n";

void write(const fs::path& p, const std::string& text)
{
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << text;
}

void loose_mod(const fs::path& mods, const std::string& says)
{
    write(mods / "dev-lua" / "mod.ini", kIni);
    write(mods / "dev-lua" / "src" / "main.lua", "function on_loaded() gtasamf.log(gtasamf.LOG_INFO, '" + says + "') end\n");
}

void set_env(const char* v)
{
#if defined(_WIN32)
    _putenv_s("GTASAMF_DEVMODE", v ? v : "");
#else
    if (v) setenv("GTASAMF_DEVMODE", v, 1);
    else unsetenv("GTASAMF_DEVMODE");
#endif
}

} // namespace

TEST_CASE("devmode: requested by gtasamf.ini or GTASAMF_DEVMODE=1, off otherwise")
{
    ModsFixture f;
    set_env(nullptr);
    fs::path state = f.root / "gtasamf";
    CHECK_FALSE(dev_mode_requested(state));
    write(state / "gtasamf.ini", "[gtasamf]\n; a comment\ndev_mode = 0\n");
    CHECK_FALSE(dev_mode_requested(state));
    write(state / "gtasamf.ini", "[gtasamf]\ndev_mode = 1\n");
    CHECK(dev_mode_requested(state));
    write(state / "gtasamf.ini", "");
    set_env("1");
    CHECK(dev_mode_requested(state));
    set_env("0");
    CHECK_FALSE(dev_mode_requested(state));
    set_env(nullptr);
}

TEST_CASE("devmode: on, a folder with only src/ loads its loose scripts")
{
    ModsFixture f;
    loose_mod(f.root / "mods", "loose scripts");
    REQUIRE(f.start(true));
    auto mods = f.events("MODS");
    REQUIRE(mods.size() == 1);
    CHECK(mods[0].level == LogLevel::Warn);
    CHECK(mods[0].message.find("dev_mode=on") != std::string::npos);
    CHECK(f.has("MOD_FOUND", "id=dev-lua"));
    CHECK(f.has("MOD_LOADED", "source=loose"));
    CHECK(f.mod_log("dev-lua") == std::vector<std::string>{"loose scripts"});
}

TEST_CASE("devmode: off, loose scripts are ignored")
{
    ModsFixture f;
    loose_mod(f.root / "mods", "loose scripts");
    REQUIRE(f.start(false));
    CHECK(f.has("MODS", "dev_mode=off"));
    CHECK(f.has("MOD_REJECTED", "id=dev-lua reason=\"no mod.wasm\""));
}

TEST_CASE("devmode: src/ overrides a packed mod's scripts only when on")
{
    for (bool on : {true, false}) {
        ModsFixture f;
        f.install("conformance-lua");
        write(f.root / "mods" / "conformance-lua" / "src" / "main.lua",
              "function on_loaded() gtasamf.log(gtasamf.LOG_INFO, 'from src') end\n");
        REQUIRE(f.start(on));
        auto log = f.mod_log("conformance-lua");
        REQUIRE_FALSE(log.empty());
        if (on) {
            CHECK(f.has("MOD_LOADED", "id=conformance-lua"));
            CHECK(f.has("MOD_LOADED", "source=loose"));
            CHECK(log == std::vector<std::string>{"from src"});
        } else {
            CHECK(f.has("MOD_LOADED", "source=module"));
            CHECK(log[0] == "conformance-lua on_loaded api_minor=0"); // the packed script
        }
    }
}

TEST_CASE("devmode: a script error faults the mod with Lua's message")
{
    ModsFixture f;
    write(f.root / "mods" / "dev-lua" / "mod.ini", kIni);
    write(f.root / "mods" / "dev-lua" / "src" / "main.lua", "function on_frame() local t = nil; return t.x end\n");
    REQUIRE(f.start(true));
    f.run_frames(2);
    auto faults = f.events("MOD_FAULT");
    REQUIRE(faults.size() == 1);
    CHECK(faults[0].message.find("id=dev-lua in=gtasamf_on_frame fault=\"main.lua:1: attempt to index") !=
          std::string::npos);
    CHECK(f.manager.find("dev-lua")->state == ModState::Failed);
}

#include "common/ui/ui_mods_window.h"

TEST_CASE("devmode: the Mods window marks loose scripts")
{
    ModsFixture f;
    loose_mod(f.root / "mods", "x");
    REQUIRE(f.start(true));
    auto rows = gtasamf::ui::mods_rows(f.manager);
    REQUIRE(rows.size() == 1);
    CHECK(rows[0].loose);
    CHECK(rows[0].state == "running");
}
