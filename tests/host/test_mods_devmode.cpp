// 006 T029: developer mode (research R16): GTASAMF_DEVMODE=1 or dev_mode = 1 in
// gtasamf/gtasamf.ini; src/ overrides the packed scripts, a folder without
// mod.wasm loads from src/, MODS dev_mode=on (WARN), MOD_LOADED source=loose;
// loose scripts are ignored when it's off.
#include "doctest.h"

#include <cstdlib>
#include <fstream>

#include "common/mods/storage.h"
#include "mods_fixture.h"

using namespace mods_test;

namespace {

const char *kIni = "[mod]\nid = dev-lua\nname = Dev\nlanguage = lua\nentry = "
                   "main.lua\napi = 1.0\n";

void Write(const fs::path &p, const std::string &text) {
  fs::create_directories(p.parent_path());
  std::ofstream(p, std::ios::binary) << text;
}

void LooseMod(const fs::path &mods, const std::string &says) {
  Write(mods / "dev-lua" / "mod.ini", kIni);
  Write(mods / "dev-lua" / "src" / "main.lua",
        "function on_loaded() gtasamf.log(gtasamf.LOG_INFO, '" + says +
            "') end\n");
}

void SetEnv(const char *pV) {
#if defined(_WIN32)
  _putenv_s("GTASAMF_DEVMODE", v ? v : "");
#else
  if (pV)
    setenv("GTASAMF_DEVMODE", pV, 1);
  else
    unsetenv("GTASAMF_DEVMODE");
#endif
}

} // namespace

TEST_CASE(
    "devmode: requested by gtasamf.ini or GTASAMF_DEVMODE=1, off otherwise") {
  CModsFixture f;
  SetEnv(nullptr);
  fs::path state = f.m_Root / "gtasamf";
  CHECK_FALSE(DevModeRequested(state));
  Write(state / "gtasamf.ini", "[gtasamf]\n; a comment\ndev_mode = 0\n");
  CHECK_FALSE(DevModeRequested(state));
  Write(state / "gtasamf.ini", "[gtasamf]\ndev_mode = 1\n");
  CHECK(DevModeRequested(state));
  Write(state / "gtasamf.ini", "");
  SetEnv("1");
  CHECK(DevModeRequested(state));
  SetEnv("0");
  CHECK_FALSE(DevModeRequested(state));
  SetEnv(nullptr);
}

TEST_CASE("devmode: on, a folder with only src/ loads its loose scripts") {
  CModsFixture f;
  LooseMod(f.m_Root / "mods", "loose scripts");
  REQUIRE(f.Start(true));
  auto mods = f.Events("MODS");
  REQUIRE(mods.size() == 1);
  CHECK(mods[0].m_Level == LOG_LEVEL_WARN);
  CHECK(mods[0].m_Message.find("dev_mode=on") != std::string::npos);
  CHECK(f.Has("MOD_FOUND", "id=dev-lua"));
  CHECK(f.Has("MOD_LOADED", "source=loose"));
  CHECK(f.ModLog("dev-lua") == std::vector<std::string>{"loose scripts"});
}

TEST_CASE("devmode: off, loose scripts are ignored") {
  CModsFixture f;
  LooseMod(f.m_Root / "mods", "loose scripts");
  REQUIRE(f.Start(false));
  CHECK(f.Has("MODS", "dev_mode=off"));
  CHECK(f.Has("MOD_REJECTED", "id=dev-lua reason=\"no mod.wasm\""));
}

TEST_CASE("devmode: src/ overrides a packed mod's scripts only when on") {
  for (bool on : {true, false}) {
    CModsFixture f;
    f.Install("conformance-lua");
    Write(
        f.m_Root / "mods" / "conformance-lua" / "src" / "main.lua",
        "function on_loaded() gtasamf.log(gtasamf.LOG_INFO, 'from src') end\n");
    REQUIRE(f.Start(on));
    auto log = f.ModLog("conformance-lua");
    REQUIRE_FALSE(log.empty());
    if (on) {
      CHECK(f.Has("MOD_LOADED", "id=conformance-lua"));
      CHECK(f.Has("MOD_LOADED", "source=loose"));
      CHECK(log == std::vector<std::string>{"from src"});
    } else {
      CHECK(f.Has("MOD_LOADED", "source=module"));
      CHECK(log[0] ==
            "conformance-lua on_loaded api_minor=1"); // the packed script
    }
  }
}

TEST_CASE("devmode: a script error faults the mod with Lua's message") {
  CModsFixture f;
  Write(f.m_Root / "mods" / "dev-lua" / "mod.ini", kIni);
  Write(f.m_Root / "mods" / "dev-lua" / "src" / "main.lua",
        "function on_frame() local t = nil; return t.x end\n");
  REQUIRE(f.Start(true));
  f.RunFrames(2);
  auto faults = f.Events("MOD_FAULT");
  REQUIRE(faults.size() == 1);
  CHECK(faults[0].m_Message.find("id=dev-lua in=gtasamf_on_frame "
                                 "fault=\"main.lua:1: attempt to index") !=
        std::string::npos);
  CHECK(f.m_Manager.Find("dev-lua")->m_State == MOD_STATE_FAILED);
}

#include "common/ui/ui_mods_window.h"

TEST_CASE("devmode: the Mods window marks loose scripts") {
  CModsFixture f;
  LooseMod(f.m_Root / "mods", "x");
  REQUIRE(f.Start(true));
  auto rows = gtasamf::ui::ModsRows(f.m_Manager);
  REQUIRE(rows.size() == 1);
  CHECK(rows[0].m_bLoose);
  CHECK(rows[0].m_State == "running");
}
