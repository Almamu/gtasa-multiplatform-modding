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
    CHECK(log.has("PACK_CONFLICT", "key=\"name|hud.txd\" winner=high others=\"low\""));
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
    REQUIRE(session::index()->find("name|bmx.txd"));
    session::mods_changed({{"m1", "Mod One", "", "", "", s.root / "game/mods/m1/resources"}}, {});
    CHECK_FALSE(session::index()->find("name|bmx.txd"));
    CHECK(log.has("PACK_ORDER", "order=\"low,high\" changed=mods"));
    session::mods_changed({{"m1", "Mod One", "", "", "", s.root / "game/mods/m1/resources"}}, {"m1"});
    CHECK(session::index()->find("name|bmx.txd"));
    session::stop();
    CHECK_FALSE(session::started());
    CHECK(session::index() == nullptr);
}

TEST_CASE("resource session: sounds and tracks kinds read the game's lookup files (PACK_AUDIO)")
{
    Scratch s;
    s.write("game/resourcepacks/p/models/hud.txd", "x");
    Logged log;
    session::Kinds kinds;
    kinds.sounds = kinds.tracks = true;
    session::start({s.root / "game/resourcepacks", s.root / "game/gtasamf", s.root / "game"}, kinds, {}, {}, log.sink());
    CHECK(log.has("PACK_AUDIO", "banks=0 tracks=0 cache=none"));
    REQUIRE(session::audio());
    CHECK(session::audio()->cache() == nullptr);
    session::stop();
    CHECK(session::audio() == nullptr);
}

TEST_CASE("resource session: a WAV track on an Ogg-only build is a problem")
{
    Scratch s;
    s.write("game/resourcepacks/p/audio/streams/CH/Track_001.wav", "RIFF");
    s.write("game/resourcepacks/p/audio/streams/CH/Track_002.ogg", "OggS");
    Logged log;
    session::Kinds kinds;
    kinds.tracks = kinds.tracks_ogg_only = true;
    session::start({s.root / "game/resourcepacks", s.root / "game/gtasamf", s.root / "game"}, kinds, {}, {}, log.sink());
    CHECK(log.has("PACK_PROBLEM", "file=\"Track_001.wav\" problem=track-format-not-supported"));
    CHECK_FALSE(log.has("PACK_PROBLEM", "Track_002.ogg"));
    session::stop();
}

TEST_CASE("resource session: modloader's mods are entries, unless modloader itself is installed")
{
    Scratch s;
    s.write("game/modloader/nsx/infernus.dff", "dff");
    s.write("game/modloader/nsx/nsx.cs", "cleo");
    session::Kinds kinds;
    kinds.archives = kinds.loose = true;
    session::Paths p{s.root / "game/resourcepacks", s.root / "game/gtasamf", s.root / "game"};
    p.modloader_dir = s.root / "game/modloader";
    {
        Logged log;
        session::start(p, kinds, {}, {}, log.sink());
        CHECK(log.has("PACKS", "modloader=used"));
        CHECK(log.has("PACK_FOUND", "id=modloader:nsx kind=modloader name=\"nsx\" files=1 enabled=1 position=1 not_served=1"));
        CHECK(session::index()->find("name|infernus.dff"));
        session::stop();
    }
    s.write("game/modloader.asi", "asi");
    {
        Logged log;
        session::start(p, kinds, {}, {}, log.sink());
        CHECK(log.has("PACKS", "found=0"));
        CHECK(log.has("PACKS", "modloader=skipped-modloader-installed"));
        session::stop();
    }
}

TEST_CASE("resource session: a pack's IDE files load once, lowest priority first, before the directories")
{
    Scratch s;
    s.write("game/resourcepacks/high/loader.txt", "IDE DATA/MAPS/high.ide\n");
    s.write("game/resourcepacks/high/high.ide", "txdp\nend\n");
    s.write("game/resourcepacks/low/loader.txt", "IDE low.ide\n");
    s.write("game/resourcepacks/low/low.ide", "txdp\nend\n");
    std::vector<std::string> loaded;
    session::Kinds kinds;
    kinds.archives = kinds.ide = true;
    kinds.load_ide = [&](const std::filesystem::path& f) {
        loaded.push_back(f.filename().string());
        return true;
    };
    Logged log;
    session::start({s.root / "game/resourcepacks", s.root / "game/gtasamf", s.root / "game"}, kinds, {}, {}, log.sink());
    CHECK(log.has("PACKS", "kinds=archives,ide"));
    session::directories_begin();
    session::directories_begin(); // once
    REQUIRE(loaded.size() == 2);
    CHECK(loaded[0] == "low.ide");
    CHECK(loaded[1] == "high.ide");
    CHECK(log.has("PACK_IDE", "id=high file=\"high.ide\" loaded=1"));
    session::stop();
}

TEST_CASE("resource session: the game opening the pack file it was handed isn't served again")
{
    Scratch s;
    s.write("game/resourcepacks/p/hud.txd", "hud");
    session::Kinds kinds;
    kinds.loose = true;
    Logged log;
    session::start({s.root / "game/resourcepacks", s.root / "game/gtasamf", s.root / "game"}, kinds, {}, {}, log.sink());
    auto p = session::open_path("models\\hud.txd", "rb");
    REQUIRE(p);
    CHECK_FALSE(session::open_path(p->string(), "rb"));
    session::stop();
}
