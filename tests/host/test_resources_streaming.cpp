// 008 T015, T016, T026: archive entries and loose files from packs, against a
// fake streaming table.
#include "doctest.h"

#include <chrono>
#include <cstring>
#include <thread>

#include "common/resources/loose_files.h"
#include "common/resources/streaming_overrides.h"
#include "resources_fixture.h"

using namespace gtasamf::resources;
using resources_test::CFakeStreaming;
using resources_test::CScratch;

namespace {

// gta3.img (image 0, handle 3) with three entries chained a → b → c; player.img
// (image 1, handle 4, no slots: read by position); slot 3 is a model the data
// names but no archive has.
struct CWorld {
  CScratch m_S;
  CFakeStreaming m_Game;
  CWorld() {
    auto gta3 =
        m_S.Write("game/models/gta3.img",
                  resources_test::MakeImg(
                      {{"a.txd", 1, 2}, {"b.dff", 3, 2}, {"c.col", 5, 1}}));
    auto player = m_S.Write("game/models/player.img",
                            resources_test::MakeImg({{"torso.dff", 1, 1}}));
    m_Game.m_Archives = {{"MODELS\\GTA3.IMG", gta3, 3},
                         {"MODELS\\PLAYER.IMG", player, 4}};
    m_Game.m_Slots.resize(4);
    m_Game.m_Slots[0] = {0, 1, 2, 0, 1};
    m_Game.m_Slots[1] = {0, 3, 2, 0, 2};
    m_Game.m_Slots[2] = {0, 5, 1, 0, -1};
    m_Game.m_Slots[3] = {0, 0, 0, 0, -1};
    m_Game.m_ByName = {{"new.dff", 3}};
  }
  std::shared_ptr<const CIndex> Index(const std::vector<std::string> &files,
                                      const std::string &pack = "p") {
    for (const std::string &f : files)
      m_S.Write(std::string("packs/").append(pack).append("/").append(f),
                std::string(5000, 'P'));
    auto found = Discover(m_S.m_Root / "packs", {});
    std::vector<CListItem> order;
    order.reserve(found.size());
    for (auto &e : found)
      order.push_back({e.m_Id, true});
    return BuildIndex(found, order);
  }
};

} // namespace

TEST_CASE("streaming: an overridden entry keeps its place, grows, leaves its "
          "chain, reads from the pack") {
  CWorld w;
  auto idx = w.Index({"cars/b.dff", "zzz.txd"}); // by name: any folder
  CStreamingOverrides o(w.m_Game);
  o.DirectoryLoaded(idx.get(), 0);
  o.DirectoriesDone(idx.get());
  // b keeps gta3.img and sector 3, now 3 sectors (5000 bytes); the link into it
  // (from a) and out of it are cut, so no batch spans it
  CHECK(w.m_Game.m_Slots[1].m_nImage == 0);
  CHECK(w.m_Game.m_Slots[1].m_nPosn == 3);
  CHECK(w.m_Game.m_Slots[1].m_nSize == 3);
  CHECK(w.m_Game.m_Slots[0].m_nNextOnCd == -1);
  CHECK(w.m_Game.m_Slots[1].m_nNextOnCd == -1);
  CHECK(w.m_Game.m_Slots[0].m_nSize == 2); // a untouched
  CHECK(w.m_Game.m_nBuffer == 16);
  // zzz.txd: no archive has it and nothing streams that name (a loose file's,
  // or unused): no problem
  CHECK(o.Problems().empty());
  CHECK(w.m_Game.m_Slots[3].m_nSize == 0);

  // a read at b's position is the pack's file, zero-padded to whole sectors
  std::vector<char> buf(3 * 2048, 'x');
  REQUIRE(o.Read(0, buf.data(), (3u << 24) | 3u, 3));
  CHECK(o.Sync(0) == 0);
  CHECK(buf[0] == 'P');
  CHECK(buf[4999] == 'P');
  CHECK(buf[5000] == '\0');
  CHECK(buf[3 * 2048 - 1] == '\0');
  CHECK_FALSE(o.Status(0).has_value()); // idle again: the game's own
  // any other read is the game's
  CHECK_FALSE(o.Read(0, buf.data(), (3u << 24) | 1u, 2));
  CHECK_FALSE(o.Status(1).has_value());
}

TEST_CASE("streaming: status while reading, a missing file fails once, the "
          "buffer grows for a big file") {
  CWorld w;
  w.m_S.Write("packs/p/models/gta3.img/a.txd", std::string(40 * 2048, 'B'));
  auto found = Discover(w.m_S.m_Root / "packs", {});
  auto idx = BuildIndex(found, {{"p", true}});
  CStreamingOverrides o(w.m_Game);
  o.DirectoryLoaded(idx.get(), 0);
  CHECK(w.m_Game.m_nBuffer == 40);
  std::vector<char> buf(40 * 2048);
  REQUIRE(o.Read(1, buf.data(), (3u << 24) | 1u, 40));
  std::optional<int> st;
  for (int i = 0; i < 2000 && (st = o.Status(1)) && *st == 255; ++i)
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  CHECK((!st || *st == 0)); // done (0), or already reported done and idle
  std::filesystem::remove(w.m_S.m_Root / "packs/p/models/gta3.img/a.txd");
  REQUIRE(o.Read(1, buf.data(), (3u << 24) | 1u, 40));
  CHECK(o.Sync(1) == 254);
}

TEST_CASE(
    "streaming: player.img by position; added entries past the archive's end") {
  CWorld w;
  auto idx = w.Index({"models/player.img/torso.dff", "new.dff"});
  CStreamingOverrides o(w.m_Game);
  o.DirectoryLoaded(idx.get(), 0); // the game loads gta3.img's directory only
  o.DirectoriesDone(idx.get());
  CHECK(o.RequestFileSize(1, 1) == 3u); // player.img's torso: the pack's size
  CHECK_FALSE(o.RequestFileSize(2, 1).has_value());
  // new.dff went to slot 3 at gta3.img's end (sector 6)
  CHECK(w.m_Game.m_Slots[3].m_nImage == 0);
  CHECK(w.m_Game.m_Slots[3].m_nPosn == 6);
  CHECK(w.m_Game.m_Slots[3].m_nSize == 3);
  std::vector<char> buf(3 * 2048);
  CHECK(o.Read(0, buf.data(), (3u << 24) | 6u, 3));
  CHECK(o.Sync(0) == 0);
  CHECK(o.Problems().empty());
}

TEST_CASE("streaming: live remap only touches slots not being loaded; the "
          "game's size comes back") {
  CWorld w;
  auto idx = w.Index({"models/gta3.img/b.dff"});
  CStreamingOverrides o(w.m_Game);
  o.DirectoryLoaded(idx.get(), 0);
  CHECK(w.m_Game.m_Slots[1].m_nSize == 3);
  // the pack turned off while b is loading: it waits
  w.m_Game.m_Slots[1].m_nStatus = 3;
  auto none = BuildIndex({}, {});
  CHECK(o.Remap(none.get()) == 1);
  CHECK(w.m_Game.m_Slots[1].m_nSize == 3);
  // loaded now: the game's own size comes back, the reads are the game's
  w.m_Game.m_Slots[1].m_nStatus = 1;
  CHECK(o.Remap(none.get()) == 0);
  CHECK(w.m_Game.m_Slots[1].m_nSize == 2);
  std::vector<char> buf(3 * 2048);
  CHECK_FALSE(o.Read(0, buf.data(), (3u << 24) | 3u, 2));
  // and on again
  CHECK(o.Remap(idx.get()) == 0);
  CHECK(w.m_Game.m_Slots[1].m_nSize == 3);
  // a bigger file can't come in live when the buffer can't grow
  w.m_Game.m_bCanGrow = false;
  auto big = w.Index({"models/gta3.img/c.col"}, "q");
  w.m_S.Write("packs/q/models/gta3.img/c.col", std::string(100 * 2048, 'Q'));
  auto found = Discover(w.m_S.m_Root / "packs", {});
  auto idx2 = BuildIndex(found, {{"q", true}, {"p", true}});
  o.Remap(idx2.get());
  bool deferred = false;
  for (auto &p : o.Problems())
    deferred |= p.m_Problem == "too-big-until-restart";
  CHECK(deferred);
  CHECK(w.m_Game.m_Slots[2].m_nSize == 1);
}

TEST_CASE("loose files: a visual path under the game folder, read only") {
  CScratch s;
  s.Write("packs/p/textures/HUD.txd", "hud"); // by name: serves models/hud.txd
  auto found = Discover(s.m_Root / "packs", {});
  auto idx = BuildIndex(found, {{"p", true}});
  const auto root = s.m_Root / "game";
  CHECK(LooseSubstitute(idx.get(), "MODELS\\HUD.TXD", "rb", root, root));
  CHECK(LooseSubstitute(idx.get(), "hud.txd", "rb", root,
                        root / "models")); // after SetDir("MODELS")
  CHECK(LooseSubstitute(idx.get(), (root / "models/hud.txd").string(), "r",
                        root, root / "anim"));
  CHECK_FALSE(LooseSubstitute(idx.get(), "MODELS\\HUD.TXD", "wb", root, root));
  CHECK_FALSE(LooseSubstitute(idx.get(), "MODELS\\GTA3.IMG", "rb", root, root));
  CHECK_FALSE(
      LooseSubstitute(idx.get(), "..\\elsewhere\\hud.txd", "rb", root, root));
  CHECK_FALSE(LooseSubstitute(idx.get(), "MODELS\\FONTS.TXD", "rb", root,
                              root)); // a name the pack hasn't got
  CHECK(LooseKey("MODELS\\COLL\\PEDS.COL", root, root) ==
        "models/coll/peds.col");
}

TEST_CASE("streaming: a name goes to the first archive that has it, as the "
          "game resolves it") {
  CScratch s;
  CFakeStreaming game;
  auto gta3 = s.Write("game/models/gta3.img",
                      resources_test::MakeImg({{"a.txd", 1, 1}}));
  auto inter =
      s.Write("game/models/gta_int.img",
              resources_test::MakeImg({{"a.txd", 1, 1}, {"d.txd", 2, 1}}));
  game.m_Archives = {{"MODELS\\GTA3.IMG", gta3, 1},
                     {"MODELS\\GTA_INT.IMG", inter, 2}};
  game.m_Slots.resize(2);
  game.m_Slots[0] = {0, 1, 1, 0, -1}; // a.txd: gta3.img registered it first
  game.m_Slots[1] = {1, 2, 1, 0, -1}; // d.txd: only gta_int.img has it
  s.Write("packs/p/a.txd", std::string(5000, 'A'));
  s.Write("packs/p/deep/folder/D.TXD", std::string(5000, 'D'));
  auto idx = BuildIndex(Discover(s.m_Root / "packs", {}), {{"p", true}});
  CStreamingOverrides o(game);
  o.DirectoryLoaded(idx.get(), 0);
  o.DirectoryLoaded(idx.get(), 1);
  o.DirectoriesDone(idx.get());
  CHECK(game.m_Slots[0].m_nImage == 0);
  CHECK(game.m_Slots[0].m_nSize == 3);
  CHECK(game.m_Slots[1].m_nImage == 1);
  CHECK(game.m_Slots[1].m_nSize == 3);
  std::vector<char> buf(3 * 2048);
  CHECK(o.Read(0, buf.data(), (1u << 24) | 1u,
               3)); // gta3.img's a.txd: the pack's
  CHECK(o.Sync(0) == 0);
  CHECK(buf[0] == 'A');
  CHECK_FALSE(o.Read(0, buf.data(), (2u << 24) | 1u,
                     1)); // gta_int.img's a.txd: never read, the game's
  CHECK(o.Read(0, buf.data(), (2u << 24) | 2u, 3));
  CHECK(o.Sync(0) == 0);
  CHECK(buf[0] == 'D');
  CHECK(o.OverriddenCount() == 2);
  CHECK(o.Problems().empty());
}

TEST_CASE(
    "streaming: an entry of an archive in a pack is read from inside it") {
  CWorld w;
  // the pack's archive: b.dff at its sector 2 for 3 sectors (filled with 'b'),
  // after a's
  w.m_S.Write("packs/p/mine.img",
              resources_test::MakeImg({{"a.txd", 1, 1}, {"b.dff", 2, 3}}));
  auto idx = BuildIndex(Discover(w.m_S.m_Root / "packs", {}), {{"p", true}});
  CStreamingOverrides o(w.m_Game);
  o.DirectoryLoaded(idx.get(), 0);
  o.DirectoriesDone(idx.get());
  CHECK(w.m_Game.m_Slots[1].m_nSize == 3);
  std::vector<char> buf(3 * 2048, 'x');
  REQUIRE(o.Read(0, buf.data(), (3u << 24) | 3u, 3));
  CHECK(o.Sync(0) == 0);
  CHECK(buf[0] == 'b');
  CHECK(buf[3 * 2048 - 1] == 'b'); // the whole entry, nothing of the next
  REQUIRE(o.Read(0, buf.data(), (3u << 24) | 1u,
                 1)); // a.txd: 1 sector from sector 1
  CHECK(o.Sync(0) == 0);
  CHECK(buf[0] == 'a');
}

TEST_CASE("streaming: player.img's entries are matched when the game registers "
          "it late and asks for one") {
  CScratch s;
  CFakeStreaming game;
  auto gta3 = s.Write("game/models/gta3.img",
                      resources_test::MakeImg({{"a.txd", 1, 1}}));
  auto player = s.Write("game/models/player.img",
                        resources_test::MakeImg({{"torso.dff", 1, 1}}));
  game.m_Archives = {{"MODELS\\GTA3.IMG", gta3, 3}};
  game.m_Slots.resize(1);
  game.m_Slots[0] = {0, 1, 1, 0, -1};
  s.Write("packs/p/player.img/torso.dff", std::string(5000, 'T'));
  auto idx = BuildIndex(Discover(s.m_Root / "packs", {}), {{"p", true}});
  CStreamingOverrides o(game);
  o.DirectoryLoaded(idx.get(), 0);
  o.DirectoriesDone(idx.get());
  CHECK(o.Problems().empty()); // not unknown: player.img isn't registered yet
  game.m_Archives.push_back(
      {"MODELS\\PLAYER.IMG", player, 4}); // CClothes::Init
  CHECK(o.RequestFileSize(1, 1) == 3u);
  std::vector<char> buf(3 * 2048);
  CHECK(o.Read(0, buf.data(), (4u << 24) | 1u, 3));
  CHECK(o.Sync(0) == 0);
  CHECK(buf[0] == 'T');
}

TEST_CASE("streaming: a late player.img entry bigger than the allocated buffer "
          "is refused, never overrun") {
  CScratch s;
  CFakeStreaming game;
  auto gta3 = s.Write("game/models/gta3.img",
                      resources_test::MakeImg({{"a.txd", 1, 1}}));
  auto player = s.Write("game/models/player.img",
                        resources_test::MakeImg({{"torso.dff", 1, 1}}));
  game.m_Archives = {{"MODELS\\GTA3.IMG", gta3, 3}};
  game.m_Slots.resize(1);
  game.m_Slots[0] = {0, 1, 1, 0, -1};
  s.Write("packs/p/player.img/torso.dff", std::string(100 * 2048, 'T'));
  auto idx = BuildIndex(Discover(s.m_Root / "packs", {}), {{"p", true}});
  CStreamingOverrides o(game);
  o.DirectoryLoaded(idx.get(), 0);
  o.DirectoriesDone(idx.get());
  game.m_bCanGrow = false; // the game allocated its buffer (CStreaming::Init2)
                           // before CClothes::Init
  game.m_Archives.push_back({"MODELS\\PLAYER.IMG", player, 4});
  CHECK_FALSE(
      o.RequestFileSize(1, 1).has_value()); // the game's own size and file
  std::vector<char> buf(2048);
  CHECK_FALSE(o.Read(0, buf.data(), (4u << 24) | 1u, 1));
  REQUIRE(o.Problems().size() == 1);
  CHECK(o.Problems()[0].m_Problem == "too-big-until-restart");
}

TEST_CASE("streaming: a pack's streamed IPL replaces the archive's entry by "
          "name and keeps it through a live remap (spec 009 FR-010)") {
  CScratch s;
  auto gta3 = s.Write(
      "game/models/gta3.img",
      resources_test::MakeImg({{"a.txd", 1, 2}, {"lan_stream0.ipl", 3, 1}}));
  CFakeStreaming game;
  game.m_Archives = {{"MODELS\\GTA3.IMG", gta3, 3}};
  game.m_Slots.resize(2);
  game.m_Slots[0] = {0, 1, 2, 0, -1};
  game.m_Slots[1] = {0, 3, 1, 0, -1}; // the IPL's slot
  s.Write("packs/p/maps/lan_stream0.ipl", "bnry" + std::string(4996, 'I'));
  auto found = Discover(s.m_Root / "packs", {});
  auto idx = BuildIndex(found, {{"p", true}});
  CStreamingOverrides o(game);
  o.DirectoryLoaded(idx.get(), 0);
  CHECK(game.m_Slots[1].m_nSize == 3); // the pack's file, three sectors
  // the pack turned off while the game runs: the IPL keeps the start's file
  auto off = BuildIndex(Discover(s.m_Root / "packs", {}), {{"p", false}});
  CHECK(o.Remap(off.get()) == 0);
  CHECK(game.m_Slots[1].m_nSize == 3);
  std::vector<char> buf(3 * 2048);
  REQUIRE(o.Read(0, buf.data(), (3u << 24) | 3u, 3));
  CHECK(o.Sync(0) == 0);
  CHECK(buf[0] == 'b');
}

TEST_CASE("streaming: a pack's streamed IPL no archive has is added, past the "
          "archive's end (spec 009: the PS2 map's own)") {
  CScratch s;
  auto gta3 = s.Write("game/models/gta3.img",
                      resources_test::MakeImg({{"a.txd", 1, 2}}));
  CFakeStreaming game;
  game.m_Archives = {{"MODELS\\GTA3.IMG", gta3, 3}};
  game.m_Slots.resize(2);
  game.m_Slots[0] = {0, 1, 2, 0, -1};
  game.m_Slots[1] = {0, 0, 0, 0, -1};       // the IPL slot the host made
  game.m_ByName = {{"lan_stream3.ipl", 1}}; // its slot_for_name answer
  s.Write("packs/p/lan_stream3.ipl", "bnry" + std::string(4996, 'I'));
  auto idx = BuildIndex(Discover(s.m_Root / "packs", {}), {{"p", true}});
  CStreamingOverrides o(game);
  o.DirectoryLoaded(idx.get(), 0);
  o.DirectoriesDone(idx.get());
  CHECK(o.AddedCount() == 1);
  CHECK(game.m_Slots[1].m_nSize == 3);
  CHECK(game.m_Slots[1].m_nPosn >= 3); // past gta3.img's last sector
}
