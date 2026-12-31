// Spec 009: data files served where the game opens them (research R1), at
// start only (FR-010), FR-004's unnamed files, the host's check (FR-008) and
// its queries (FR-009).
#include "doctest.h"

#include <string>
#include <vector>

#include "common/resources/data_kinds.h"
#include "common/resources/provenance.h"
#include "common/resources/resources_session.h"
#include "common/ui/ui_resource_packs.h"
#include "resources_fixture.h"

using namespace gtasamf::resources;
using resources_test::CScratch;
namespace fs = std::filesystem;

namespace {

struct CLogged {
  std::vector<std::pair<std::string, std::string>> m_Lines;
  session::LogSink Sink() {
    return [this](gtasamf::eLogLevel, const char *pE, const std::string &m) {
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

session::CPaths Paths(const CScratch &s) {
  return {s.m_Root / "game/resourcepacks", s.m_Root / "game/gtasamf",
          s.m_Root / "game"};
}

session::CKinds DataKinds() {
  session::CKinds k;
  k.m_bLoose = k.m_bData = true;
  return k;
}

} // namespace

TEST_CASE("data kinds: which names are data files, and how they combine") {
  CHECK(CDataKinds::RuleOf("lan.ide") == DATA_RULE_MERGE);
  CHECK(CDataKinds::RuleOf("handling.cfg") == DATA_RULE_MERGE);
  CHECK(CDataKinds::RuleOf("carcols.dat") == DATA_RULE_MERGE);
  CHECK(CDataKinds::RuleOf("object.dat") == DATA_RULE_MERGE);
  CHECK(CDataKinds::RuleOf("gta.dat") == DATA_RULE_OVERRIDE);
  CHECK(CDataKinds::RuleOf("timecyc.dat") == DATA_RULE_OVERRIDE);
  CHECK(CDataKinds::RuleOf("lan.ipl") == DATA_RULE_OVERRIDE);
  CHECK(CDataKinds::RuleOf("map.zon") == DATA_RULE_OVERRIDE);
  CHECK(CDataKinds::RuleOf("main.scm") == DATA_RULE_NONE);
  CHECK(CDataKinds::RuleOf("nodes12.dat") == DATA_RULE_NONE);
  CHECK(CDataKinds::RuleOf("infernus.txd") == DATA_RULE_NONE);
  CHECK(CDataKinds::IsNeverOpened("map.zon"));
}

TEST_CASE("data files: one entry's file served whole where the game opens it; "
          "none: the game's; never for writing") {
  CScratch s;
  s.Write("game/data/handling.cfg", "game\n");
  s.Write("game/resourcepacks/p/whatever/handling.cfg", "pack\n");
  CLogged log;
  session::Start(Paths(s), DataKinds(), {}, {}, log.Sink());
  CHECK(log.Has("PACKS", "kinds=loose,data"));
  CHECK(log.Has("DATA_FILE", "key=\"name|handling.cfg\" from=entry ids=\"p\""));
  auto a = session::OpenPath("DATA\\HANDLING.CFG", "rb");
  REQUIRE(a);
  CHECK(CScratch::Read(*a) == "pack\n");
  auto b = session::OpenPath("data/handling.cfg", "r");
  REQUIRE(b);
  CHECK(*b == *a);
  CHECK_FALSE(session::OpenPath("DATA\\HANDLING.CFG", "wb"));
  CHECK_FALSE(session::OpenPath("DATA\\TIMECYC.DAT", "rb")); // no entry has it
  CHECK_FALSE(session::OpenPath(a->string(), "rb")); // already the pack's file
  session::Stop();
}

TEST_CASE("data files: two entries' copies merged through the cache; the "
          "second start hits it") {
  CScratch s;
  s.Write("game/data/handling.cfg",
          "LANDSTAL 1700 1 1\r\nINFERNUS 1400 1 1\r\n;the end\r\n");
  s.Write("game/resourcepacks/a/handling.cfg",
          "LANDSTAL 1700 1 1\r\nINFERNUS 1500 1 1\r\n");
  s.Write("game/resourcepacks/b/handling.cfg",
          "LANDSTAL 1900 1 1\r\nINFERNUS 1400 1 1\r\n");
  for (const char *pCache : {"built", "hit"}) {
    CLogged log;
    session::Start(Paths(s), DataKinds(), {}, {}, log.Sink());
    CHECK(log.Has("DATA_FILE", std::string("key=\"name|handling.cfg\" "
                                           "from=merge ids=\"a,b\" cache=") +
                                   pCache));
    auto p = session::OpenPath("DATA\\HANDLING.CFG", "rb");
    REQUIRE(p);
    CHECK(CScratch::Read(*p) ==
          "LANDSTAL 1900 1 1\r\nINFERNUS 1500 1 1\r\n;the end\r\n");
    std::vector<std::string> ids;
    CHECK(session::DataSource("DATA\\HANDLING.CFG", ids) == 2);
    CHECK(ids == std::vector<std::string>{"a", "b"});
    session::Stop();
  }
}

TEST_CASE("data files: what the start served stays while the order changes "
          "(FR-010)") {
  CScratch s;
  s.Write("game/resourcepacks/a/timecyc.dat", "a\n");
  s.Write("game/resourcepacks/b/timecyc.dat", "b\n");
  CLogged log;
  session::Start(Paths(s), DataKinds(), {}, {}, log.Sink());
  auto first = session::OpenPath("DATA\\TIMECYC.DAT", "rb");
  REQUIRE(first);
  CHECK(CScratch::Read(*first) == "a\n");
  session::SetOrder({{"b", true}, {"a", true}}, true);
  auto again = session::OpenPath("DATA\\TIMECYC.DAT", "rb");
  REQUIRE(again);
  CHECK(CScratch::Read(*again) == "a\n");
  session::Stop();
}

TEST_CASE("data files: a new .ide nothing names isn't loaded; a loader line "
          "names one; a .zon is unused") {
  CScratch s;
  s.Write("game/data/gta.dat", "IDE DATA\\MAPS\\LA\\LAN.IDE\r\n");
  s.Write("game/data/maps/la/lan.ide", "objs\nend\n");
  s.Write("game/resourcepacks/p/lan.ide", "objs\nend\n"); // the game has it
  s.Write("game/resourcepacks/p/orphan.ide", "objs\nend\n");
  s.Write("game/resourcepacks/p/named.ide", "objs\nend\n");
  s.Write("game/resourcepacks/p/lines.txt", "IDE data/named.ide\n");
  s.Write("game/resourcepacks/p/map.zon", "zone\n");
  CLogged log;
  session::Start(Paths(s), DataKinds(), {}, {}, log.Sink());
  CHECK(log.Has("DATA_NOT_LOADED", "id=p file=\"orphan.ide\""));
  CHECK(log.Has("DATA_UNUSED", "id=p file=\"map.zon\""));
  CHECK_FALSE(session::OpenPath("DATA\\GTASAMF\\orphan.ide", "rb"));
  CHECK(session::OpenPath("DATA\\GTASAMF\\named.ide", "rb"));
  CHECK(session::OpenPath("DATA\\MAPS\\LA\\LAN.IDE", "rb"));
  CHECK(log.Has("DATA_GTA_DAT", "from=generated ide_lines=1 ipl_lines=0"));
  bool notLoaded = false;
  for (const session::CDataFileState &d : session::DataFiles("p"))
    notLoaded |= d.m_Key == "name|orphan.ide" && d.m_State == "not-loaded";
  CHECK(notLoaded);
  session::Stop();
}

TEST_CASE("data files: a binary .ipl is the archives', not opened by path") {
  CScratch s;
  s.Write("game/resourcepacks/p/lan_stream0.ipl", std::string("bnry\0\0", 6));
  s.Write("game/resourcepacks/p/lan.ipl", "inst\nend\n");
  s.Write("game/data/maps/lan.ipl", "inst\nend\n");
  CLogged log;
  session::Start(Paths(s), DataKinds(), {}, {}, log.Sink());
  CHECK_FALSE(session::OpenPath("DATA\\MAPS\\LAN_STREAM0.IPL", "rb"));
  CHECK(session::OpenPath("DATA\\MAPS\\LAN.IPL", "rb"));
  REQUIRE(session::Index()->Find("name|lan_stream0.ipl"));
  session::Stop();
}

TEST_CASE("host check: a refused entry serves nothing that start, with its "
          "reason; the queries (FR-008, FR-009)") {
  CScratch s;
  s.Write("game/data/gta.dat", "IDE DATA\\VEHICLES.IDE\r\n");
  s.Write("game/resourcepacks/ps2/pack.ini",
          "[pack]\nname = PS2 disc\nversion = 1.03\n");
  s.Write("game/resourcepacks/ps2/data/gta.dat", "IDE DATA\\PS2.IDE\r\n");
  s.Write("game/resourcepacks/ps2/hud.txd", "ps2");
  s.Write("game/resourcepacks/mixed/data/gta.dat", "mixed\r\n");
  s.Write("game/resourcepacks/mixed/hud.txd", "mixed");
  session::CKinds k = DataKinds();
  std::vector<std::string> checked;
  k.m_CheckEntry = [&](const CEntry &e, std::string &reason) {
    checked.push_back(e.m_Id);
    if (e.m_Id == "mixed") {
      reason = "PC and PS2 files mixed";
      return false;
    }
    return true;
  };
  CLogged log;
  session::Start(Paths(s), k, {}, {}, log.Sink());
  CHECK(checked.size() == 2);
  CHECK(log.Has("PACK_REFUSED", "id=mixed reason=\"PC and PS2 files mixed\""));
  CHECK(session::RefusedReason("mixed") == "PC and PS2 files mixed");
  CHECK(session::RefusedReason("ps2").empty());
  // the refused entry is first in folder order; nothing of it is served
  auto dat = session::OpenPath("DATA\\GTA.DAT", "r");
  REQUIRE(dat);
  CHECK(CScratch::Read(*dat) == "IDE DATA\\PS2.IDE\r\n");
  auto hud = session::OpenPath("models\\hud.txd", "rb");
  REQUIRE(hud);
  CHECK(CScratch::Read(*hud) == "ps2");
  std::vector<std::string> ids;
  CHECK(session::DataSource("DATA\\GTA.DAT", ids) == 1);
  CHECK(ids == std::vector<std::string>{"ps2"});
  CHECK(session::DataSource("vehicles.ide", ids) == -1); // the game has none
  CHECK(session::DataSource("nothing.ide", ids) == -1);
  const std::vector<session::CEntryInfo> used = session::EntriesInUse();
  REQUIRE(used.size() == 1);
  CHECK(used[0].m_Id == "ps2");
  CHECK(used[0].m_Name == "PS2 disc");
  CHECK(used[0].m_Version == "1.03");
  // the saved list keeps the refused entry on
  bool mixedOn = false;
  for (const CListItem &i : session::Order())
    mixedOn |= i.m_Id == "mixed" && i.m_bEnabled;
  CHECK(mixedOn);
  session::Stop();
}

TEST_CASE("data files: a modloader mod's are served and no longer counted "
          "as not served; a mod's only while it's on (US4)") {
  CScratch s;
  s.Write("game/data/handling.cfg", "INFERNUS 1400 1 1\n");
  s.Write("game/modloader/vehicles/data/handling.cfg", "INFERNUS 1600 1 1\n");
  s.Write("game/modloader/vehicles/data/main.scm", "script"); // not served
  s.Write("game/mods/m1/resources/timecyc.dat", "mod's\n");
  session::CPaths p = Paths(s);
  p.m_ModloaderDir = s.m_Root / "game/modloader";
  const std::vector<CModResources> mods{
      {"m1", "Mod One", "", "", "", s.m_Root / "game/mods/m1/resources"}};
  {
    CLogged log;
    session::Start(p, DataKinds(), mods, {}, log.Sink()); // m1 not running
    CHECK(log.Has("PACK_FOUND", "id=modloader:vehicles kind=modloader"));
    CHECK(log.Has("PACK_FOUND", "not_served=1"));
    auto h = session::OpenPath("DATA\\HANDLING.CFG", "rb");
    REQUIRE(h);
    CHECK(CScratch::Read(*h) == "INFERNUS 1600 1 1\n");
    CHECK_FALSE(session::OpenPath("DATA\\TIMECYC.DAT", "rb"));
    session::Stop();
  }
  {
    CLogged log;
    session::Start(p, DataKinds(), mods, {"m1"}, log.Sink()); // m1 running
    auto t = session::OpenPath("DATA\\TIMECYC.DAT", "rb");
    REQUIRE(t);
    CHECK(CScratch::Read(*t) == "mod's\n");
    session::Stop();
  }
}

TEST_CASE("missing from this save: the list per load, with the entry that "
          "last provided each name, remembered across sessions") {
  CScratch s;
  s.Write("game/resourcepacks/cars/pack.ini", "[pack]\nname = Car Pack\n");
  s.Write("game/resourcepacks/cars/supergt2.dff", "dff");
  s.Write("game/resourcepacks/cars/supergt2.txd", "txd");
  {
    CLogged log;
    session::Start(Paths(s), DataKinds(), {}, {}, log.Sink());
    session::Stop();
  }
  // the pack is gone; a save still names its car
  std::filesystem::remove_all(s.m_Root / "game/resourcepacks/cars");
  CLogged log;
  session::Start(Paths(s), DataKinds(), {}, {}, log.Sink());
  session::MissingBegin();
  session::MissingReport("vehicle", "SUPERGT2", "garage");
  session::MissingReport("object", "nothere", "map");
  auto items = gtasamf::ui::SortedMissing(session::Missing());
  REQUIRE(items.size() == 2);
  CHECK(items[0].m_Kind == "object");
  CHECK_FALSE(items[0].m_LastProvider);
  CHECK(items[1].m_Name == "SUPERGT2");
  REQUIRE(items[1].m_LastProvider);
  CHECK(items[1].m_LastProvider->m_Id == "cars");
  CHECK(items[1].m_LastProvider->m_Name == "Car Pack");
  CHECK(log.Has("SAVE_MISSING", "kind=\"vehicle\" name=\"SUPERGT2\" "
                                "where=\"garage\" last=\"cars\""));
  CHECK(log.Has("SAVE_MISSING", "name=\"nothere\" where=\"map\" last=none"));
  session::MissingBegin(); // the next load starts a new list
  CHECK(session::Missing().empty());
  session::Stop();
  CHECK(session::Missing().empty()); // after stop: nothing
}

TEST_CASE("provenance: the highest entry provides a name; a name no entry has "
          "any more keeps its last provider") {
  CScratch s;
  s.Write("packs/high/x.dff", "h");
  s.Write("packs/low/x.dff", "l");
  s.Write("packs/low/y.dff", "l");
  auto idx = BuildIndex(Discover(s.m_Root / "packs", {}),
                        {{"high", true}, {"low", true}});
  CProvenance p;
  CHECK(p.Update(*idx));
  CHECK(p.Find("X")->m_Id == "high");
  CHECK(p.Find("y.dff")->m_Id == "low");
  CHECK_FALSE(p.Update(*idx)); // nothing new
  REQUIRE(p.Save(s.m_Root / "state/provenance.tsv"));
  CProvenance q;
  q.Load(s.m_Root / "state/provenance.tsv");
  CHECK(q.Size() == 2);
  auto none = BuildIndex({}, {});
  CHECK_FALSE(q.Update(*none));
  CHECK(q.Find("y")->m_Id == "low");
}
