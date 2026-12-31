// 008 T014, T034: the resource session: its log lines, the saved order, loose
// opens, mods' entries.
#include "doctest.h"

#include <string>
#include <vector>

#include "common/resources/resources_session.h"
#include "resources_fixture.h"

using namespace gtasamf;
using namespace gtasamf::resources;
using resources_test::CScratch;

namespace {

struct CLogged {
  std::vector<std::pair<std::string, std::string>> m_Lines;
  session::LogSink Sink() {
    return [this](eLogLevel, const char *pE, const std::string &m) {
      m_Lines.emplace_back(pE, m);
    };
  }
  bool Has(const std::string &event, const std::string &part) const {
    for (auto &[e, m] : m_Lines)
      if (e == event && m.find(part) != std::string::npos)
        return true;
    return false;
  }
};

} // namespace

TEST_CASE("resource session: PACKS, PACK_FOUND, PACK_ORDER, PACK_CONFLICT; "
          "order saved; loose opens") {
  CScratch s;
  s.Write("game/resourcepacks/high/models/hud.txd", "high");
  s.Write("game/resourcepacks/low/models/hud.txd", "low");
  s.Write("game/resourcepacks/low/data/main.scm",
          "data"); // left out (spec 009)
  s.Write("game/mods/m1/resources/models/gta3.img/bmx.txd", "bmx");
  CLogged log;
  session::CKinds kinds;
  kinds.m_bLoose = true;
  kinds.m_bArchives = false;
  kinds.m_Unavailable = "archives:no-symbols";
  session::Start(
      {s.m_Root / "game/resourcepacks", s.m_Root / "game/gtasamf",
       s.m_Root / "game"},
      kinds,
      {{"m1", "Mod One", "", "", "", s.m_Root / "game/mods/m1/resources"}},
      {"m1"}, log.Sink());
  CHECK(log.Has("PACKS", "found=3"));
  CHECK(log.Has("PACKS", "kinds=loose"));
  CHECK(log.Has("PACKS", "unavailable=\"archives:no-symbols\""));
  CHECK(log.Has("PACK_FOUND", "id=high kind=pack"));
  CHECK(log.Has("PACK_FOUND", "id=mod:m1 kind=mod name=\"Mod One\""));
  CHECK(
      log.Has("PACK_PROBLEM",
              "id=low file=\"data/main.scm\" problem=data-file-not-supported"));
  CHECK(log.Has("PACK_ORDER", "order=\"high,low,mod:m1\" changed=start"));
  CHECK(log.Has("PACK_CONFLICT",
                "key=\"name|hud.txd\" winner=high others=\"low\""));
  CHECK(std::filesystem::exists(s.m_Root / "game/gtasamf/resourcepacks.ini"));

  auto p = session::OpenPath("models\\hud.txd", "rb");
  REQUIRE(p);
  CHECK(p->parent_path().parent_path().filename() == "high");

  // low first now: saved, and the loose file follows
  session::SetOrder({{"low", true}, {"high", true}, {"mod:m1", true}}, true);
  CHECK(log.Has(
      "PACK_ORDER",
      "order=\"low,high,mod:m1\" changed=ui applies=partly-at-restart"));
  CHECK_FALSE(session::ChangeNote().empty());
  p = session::OpenPath("models\\hud.txd", "rb");
  REQUIRE(p);
  CHECK(p->parent_path().parent_path().filename() == "low");
  CHECK(LoadList(s.m_Root / "game/gtasamf/resourcepacks.ini")[0].m_Id == "low");

  // the mod disabled: its entry stops counting
  REQUIRE(session::Index()->Find("name|bmx.txd"));
  session::ModsChanged(
      {{"m1", "Mod One", "", "", "", s.m_Root / "game/mods/m1/resources"}}, {});
  CHECK_FALSE(session::Index()->Find("name|bmx.txd"));
  CHECK(log.Has("PACK_ORDER", "order=\"low,high\" changed=mods"));
  session::ModsChanged(
      {{"m1", "Mod One", "", "", "", s.m_Root / "game/mods/m1/resources"}},
      {"m1"});
  CHECK(session::Index()->Find("name|bmx.txd"));
  session::Stop();
  CHECK_FALSE(session::Started());
  CHECK(session::Index() == nullptr);
}

TEST_CASE("resource session: sounds and tracks kinds read the game's lookup "
          "files (PACK_AUDIO)") {
  CScratch s;
  s.Write("game/resourcepacks/p/models/hud.txd", "x");
  CLogged log;
  session::CKinds kinds;
  kinds.m_bSounds = kinds.m_bTracks = true;
  session::Start({s.m_Root / "game/resourcepacks", s.m_Root / "game/gtasamf",
                  s.m_Root / "game"},
                 kinds, {}, {}, log.Sink());
  CHECK(log.Has("PACK_AUDIO", "banks=0 tracks=0 cache=none"));
  REQUIRE(session::Audio());
  CHECK(session::Audio()->Cache() == nullptr);
  session::Stop();
  CHECK(session::Audio() == nullptr);
}

TEST_CASE("resource session: a WAV track on an Ogg-only build is a problem") {
  CScratch s;
  s.Write("game/resourcepacks/p/audio/streams/CH/Track_001.wav", "RIFF");
  s.Write("game/resourcepacks/p/audio/streams/CH/Track_002.ogg", "OggS");
  CLogged log;
  session::CKinds kinds;
  kinds.m_bTracks = kinds.m_bTracksOggOnly = true;
  session::Start({s.m_Root / "game/resourcepacks", s.m_Root / "game/gtasamf",
                  s.m_Root / "game"},
                 kinds, {}, {}, log.Sink());
  CHECK(log.Has("PACK_PROBLEM",
                "file=\"Track_001.wav\" problem=track-format-not-supported"));
  CHECK_FALSE(log.Has("PACK_PROBLEM", "Track_002.ogg"));
  session::Stop();
}

TEST_CASE("resource session: modloader's mods are entries, unless modloader "
          "itself is installed") {
  CScratch s;
  s.Write("game/modloader/nsx/infernus.dff", "dff");
  s.Write("game/modloader/nsx/nsx.cs", "cleo");
  session::CKinds kinds;
  kinds.m_bArchives = kinds.m_bLoose = true;
  session::CPaths p{s.m_Root / "game/resourcepacks", s.m_Root / "game/gtasamf",
                    s.m_Root / "game"};
  p.m_ModloaderDir = s.m_Root / "game/modloader";
  {
    CLogged log;
    session::Start(p, kinds, {}, {}, log.Sink());
    CHECK(log.Has("PACKS", "modloader=used"));
    CHECK(log.Has("PACK_FOUND", "id=modloader:nsx kind=modloader name=\"nsx\" "
                                "files=1 enabled=1 position=1 not_served=1"));
    CHECK(session::Index()->Find("name|infernus.dff"));
    session::Stop();
  }
  s.Write("game/modloader.asi", "asi");
  {
    CLogged log;
    session::Start(p, kinds, {}, {}, log.Sink());
    CHECK(log.Has("PACKS", "found=0"));
    CHECK(log.Has("PACKS", "modloader=skipped-modloader-installed"));
    session::Stop();
  }
}

TEST_CASE("resource session: IDE loader lines go into the generated gta.dat, "
          "lowest priority first (spec 009 research R5)") {
  CScratch s;
  s.Write("game/data/gta.dat",
          "IDE DATA\\VEHICLES.IDE\r\nIPL DATA\\MAPS\\A.IPL\r\n");
  s.Write("game/resourcepacks/high/loader.txt", "IDE DATA/MAPS/high.ide\n");
  s.Write("game/resourcepacks/high/high.ide", "txdp\nend\n");
  s.Write("game/resourcepacks/low/loader.txt", "IDE low.ide\n");
  s.Write("game/resourcepacks/low/low.ide", "txdp\nend\n");
  session::CKinds kinds;
  kinds.m_bArchives = kinds.m_bLoose = kinds.m_bData = true;
  CLogged log;
  session::Start({s.m_Root / "game/resourcepacks", s.m_Root / "game/gtasamf",
                  s.m_Root / "game"},
                 kinds, {}, {}, log.Sink());
  CHECK(log.Has("PACKS", "kinds=archives,loose,data"));
  CHECK(log.Has("DATA_GTA_DAT", "from=generated ide_lines=2 ipl_lines=0"));
  auto dat = session::OpenPath("DATA\\GTA.DAT", "r");
  REQUIRE(dat);
  CHECK(s.Read(*dat) == "IDE DATA\\VEHICLES.IDE\r\n"
                        "IDE DATA\\GTASAMF\\low.ide\r\n"
                        "IDE DATA\\GTASAMF\\high.ide\r\n"
                        "IPL DATA\\MAPS\\A.IPL\r\n");
  auto high = session::OpenPath("DATA\\GTASAMF\\high.ide", "rb");
  REQUIRE(high);
  CHECK(high->filename() == "high.ide");
  session::DirectoriesBegin(); // spec 008's loading point: nothing now
  session::Stop();
}

TEST_CASE("resource session: the game opening the pack file it was handed "
          "isn't served again") {
  CScratch s;
  s.Write("game/resourcepacks/p/hud.txd", "hud");
  session::CKinds kinds;
  kinds.m_bLoose = true;
  CLogged log;
  session::Start({s.m_Root / "game/resourcepacks", s.m_Root / "game/gtasamf",
                  s.m_Root / "game"},
                 kinds, {}, {}, log.Sink());
  auto p = session::OpenPath("models\\hud.txd", "rb");
  REQUIRE(p);
  CHECK_FALSE(session::OpenPath(p->string(), "rb"));
  session::Stop();
}
