// 008 T014, T034: the resource session: its log lines, the saved order, loose opens, mods' entries.
#include "doctest.h"

#include <string>
#include <vector>

#include "common/resources/resources_session.h"
#include "resources_fixture.h"

using namespace gtasamf;
using namespace gtasamf::resources;
using resources_test::Scratch;

namespace {

struct Logged {
    std::vector<std::pair<std::string, std::string>> lines;
    session::LogSink sink()
    {
        return [this](LogLevel, const char* e, const std::string& m) { lines.emplace_back(e, m); };
    }
    bool has(const std::string& event, const std::string& part) const
    {
        for (auto& [e, m] : lines)
            if (e == event && m.find(part) != std::string::npos) return true;
        return false;
    }
};

} // namespace

TEST_CASE("resource session: PACKS, PACK_FOUND, PACK_ORDER, PACK_CONFLICT; order saved; loose opens")
{
    Scratch s;
    s.write("game/resourcepacks/high/models/hud.txd", "high");
    s.write("game/resourcepacks/low/models/hud.txd", "low");
    s.write("game/resourcepacks/low/data/gta.dat", "data");
    s.write("game/mods/m1/resources/models/gta3.img/bmx.txd", "bmx");
    Logged log;
    session::Kinds kinds;
    kinds.loose = true;
    kinds.archives = false;
    kinds.unavailable = "archives:no-symbols";
    session::start({s.root / "game/resourcepacks", s.root / "game/gtasamf", s.root / "game"}, kinds,
                   {{"m1", "Mod One", "", "", "", s.root / "game/mods/m1/resources"}}, {"m1"}, log.sink());
    CHECK(log.has("PACKS", "found=3"));
    CHECK(log.has("PACKS", "kinds=loose"));
    CHECK(log.has("PACKS", "unavailable=\"archives:no-symbols\""));
    CHECK(log.has("PACK_FOUND", "id=high kind=pack"));
    CHECK(log.has("PACK_FOUND", "id=mod:m1 kind=mod name=\"Mod One\""));
    CHECK(log.has("PACK_PROBLEM", "id=low file=\"data/gta.dat\" problem=data-file-not-supported"));
    CHECK(log.has("PACK_ORDER", "order=\"high,low,mod:m1\" changed=start"));
    CHECK(log.has("PACK_CONFLICT", "key=\"models/hud.txd\" winner=high others=\"low\""));
    CHECK(std::filesystem::exists(s.root / "game/gtasamf/resourcepacks.ini"));

    auto p = session::open_path("models\\hud.txd", "rb");
    REQUIRE(p);
    CHECK(p->parent_path().parent_path().filename() == "high");

    // low first now: saved, and the loose file follows
    session::set_order({{"low", true}, {"high", true}, {"mod:m1", true}}, true);
    CHECK(log.has("PACK_ORDER", "order=\"low,high,mod:m1\" changed=ui applies=partly-at-restart"));
    CHECK_FALSE(session::change_note().empty());
    p = session::open_path("models\\hud.txd", "rb");
    REQUIRE(p);
    CHECK(p->parent_path().parent_path().filename() == "low");
    CHECK(load_list(s.root / "game/gtasamf/resourcepacks.ini")[0].id == "low");

    // the mod disabled: its entry stops counting
    REQUIRE(session::index()->find("models/gta3.img|bmx.txd"));
    session::mods_changed({{"m1", "Mod One", "", "", "", s.root / "game/mods/m1/resources"}}, {});
    CHECK_FALSE(session::index()->find("models/gta3.img|bmx.txd"));
    CHECK(log.has("PACK_ORDER", "order=\"low,high\" changed=mods"));
    session::mods_changed({{"m1", "Mod One", "", "", "", s.root / "game/mods/m1/resources"}}, {"m1"});
    CHECK(session::index()->find("models/gta3.img|bmx.txd"));
    session::stop();
    CHECK_FALSE(session::started());
    CHECK(session::index() == nullptr);
}
