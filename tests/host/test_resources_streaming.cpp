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
using resources_test::FakeStreaming;
using resources_test::Scratch;

namespace {

// gta3.img (image 0, handle 3) with three entries chained a → b → c; player.img
// (image 1, handle 4, no slots: read by position); slot 3 is a model the data
// names but no archive has.
struct World {
  Scratch s;
  FakeStreaming game;
  World() {
    auto gta3 =
        s.write("game/models/gta3.img",
                resources_test::make_img(
                    {{"a.txd", 1, 2}, {"b.dff", 3, 2}, {"c.col", 5, 1}}));
    auto player = s.write("game/models/player.img",
                          resources_test::make_img({{"torso.dff", 1, 1}}));
    game.archives = {{"MODELS\\GTA3.IMG", gta3, 3},
                     {"MODELS\\PLAYER.IMG", player, 4}};
    game.slots.resize(4);
    game.slots[0] = {0, 1, 2, 0, 1};
    game.slots[1] = {0, 3, 2, 0, 2};
    game.slots[2] = {0, 5, 1, 0, -1};
    game.slots[3] = {0, 0, 0, 0, -1};
    game.by_name = {{"new.dff", 3}};
  }
  std::shared_ptr<const Index> index(const std::vector<std::string> &files,
                                     const std::string &pack = "p") {
    for (const std::string &f : files)
      s.write("packs/" + pack + "/" + f, std::string(5000, 'P'));
    auto found = discover(s.root / "packs", {});
    std::vector<ListItem> order;
    for (auto &e : found)
      order.push_back({e.id, true});
    return build_index(found, order);
  }
};

} // namespace

TEST_CASE("streaming: an overridden entry keeps its place, grows, leaves its "
          "chain, reads from the pack") {
  World w;
  auto idx = w.index({"cars/b.dff", "zzz.txd"}); // by name: any folder
  StreamingOverrides o(w.game);
  o.directory_loaded(idx.get(), 0);
  o.directories_done(idx.get());
  // b keeps gta3.img and sector 3, now 3 sectors (5000 bytes); the link into it
  // (from a) and out of it are cut, so no batch spans it
  CHECK(w.game.slots[1].image == 0);
  CHECK(w.game.slots[1].posn == 3);
  CHECK(w.game.slots[1].size == 3);
  CHECK(w.game.slots[0].next_on_cd == -1);
  CHECK(w.game.slots[1].next_on_cd == -1);
  CHECK(w.game.slots[0].size == 2); // a untouched
  CHECK(w.game.buffer == 16);
  // zzz.txd: no archive has it and nothing streams that name (a loose file's,
  // or unused): no problem
  CHECK(o.problems().empty());
  CHECK(w.game.slots[3].size == 0);

  // a read at b's position is the pack's file, zero-padded to whole sectors
  std::vector<char> buf(3 * 2048, 'x');
  REQUIRE(o.read(0, buf.data(), (3u << 24) | 3u, 3));
  CHECK(o.sync(0) == 0);
  CHECK(buf[0] == 'P');
  CHECK(buf[4999] == 'P');
  CHECK(buf[5000] == '\0');
  CHECK(buf[3 * 2048 - 1] == '\0');
  CHECK_FALSE(o.status(0).has_value()); // idle again: the game's own
  // any other read is the game's
  CHECK_FALSE(o.read(0, buf.data(), (3u << 24) | 1u, 2));
  CHECK_FALSE(o.status(1).has_value());
}

TEST_CASE("streaming: status while reading, a missing file fails once, the "
          "buffer grows for a big file") {
  World w;
  w.s.write("packs/p/models/gta3.img/a.txd", std::string(40 * 2048, 'B'));
  auto found = discover(w.s.root / "packs", {});
  auto idx = build_index(found, {{"p", true}});
  StreamingOverrides o(w.game);
  o.directory_loaded(idx.get(), 0);
  CHECK(w.game.buffer == 40);
  std::vector<char> buf(40 * 2048);
  REQUIRE(o.read(1, buf.data(), (3u << 24) | 1u, 40));
  std::optional<int> st;
  for (int i = 0; i < 2000 && (st = o.status(1)) && *st == 255; ++i)
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  CHECK((!st || *st == 0)); // done (0), or already reported done and idle
  std::filesystem::remove(w.s.root / "packs/p/models/gta3.img/a.txd");
  REQUIRE(o.read(1, buf.data(), (3u << 24) | 1u, 40));
  CHECK(o.sync(1) == 254);
}

TEST_CASE(
    "streaming: player.img by position; added entries past the archive's end") {
  World w;
  auto idx = w.index({"models/player.img/torso.dff", "new.dff"});
  StreamingOverrides o(w.game);
  o.directory_loaded(idx.get(), 0); // the game loads gta3.img's directory only
  o.directories_done(idx.get());
  CHECK(o.request_file_size(1, 1) == 3u); // player.img's torso: the pack's size
  CHECK_FALSE(o.request_file_size(2, 1).has_value());
  // new.dff went to slot 3 at gta3.img's end (sector 6)
  CHECK(w.game.slots[3].image == 0);
  CHECK(w.game.slots[3].posn == 6);
  CHECK(w.game.slots[3].size == 3);
  std::vector<char> buf(3 * 2048);
  CHECK(o.read(0, buf.data(), (3u << 24) | 6u, 3));
  CHECK(o.sync(0) == 0);
  CHECK(o.problems().empty());
}

TEST_CASE("streaming: live remap only touches slots not being loaded; the "
          "game's size comes back") {
  World w;
  auto idx = w.index({"models/gta3.img/b.dff"});
  StreamingOverrides o(w.game);
  o.directory_loaded(idx.get(), 0);
  CHECK(w.game.slots[1].size == 3);
  // the pack turned off while b is loading: it waits
  w.game.slots[1].status = 3;
  auto none = build_index({}, {});
  CHECK(o.remap(none.get()) == 1);
  CHECK(w.game.slots[1].size == 3);
  // loaded now: the game's own size comes back, the reads are the game's
  w.game.slots[1].status = 1;
  CHECK(o.remap(none.get()) == 0);
  CHECK(w.game.slots[1].size == 2);
  std::vector<char> buf(3 * 2048);
  CHECK_FALSE(o.read(0, buf.data(), (3u << 24) | 3u, 2));
  // and on again
  CHECK(o.remap(idx.get()) == 0);
  CHECK(w.game.slots[1].size == 3);
  // a bigger file can't come in live when the buffer can't grow
  w.game.can_grow = false;
  auto big = w.index({"models/gta3.img/c.col"}, "q");
  w.s.write("packs/q/models/gta3.img/c.col", std::string(100 * 2048, 'Q'));
  auto found = discover(w.s.root / "packs", {});
  auto idx2 = build_index(found, {{"q", true}, {"p", true}});
  o.remap(idx2.get());
  bool deferred = false;
  for (auto &p : o.problems())
    deferred |= p.problem == "too-big-until-restart";
  CHECK(deferred);
  CHECK(w.game.slots[2].size == 1);
}

TEST_CASE("loose files: a visual path under the game folder, read only") {
  Scratch s;
  s.write("packs/p/textures/HUD.txd", "hud"); // by name: serves models/hud.txd
  auto found = discover(s.root / "packs", {});
  auto idx = build_index(found, {{"p", true}});
  const auto root = s.root / "game";
  CHECK(loose_substitute(idx.get(), "MODELS\\HUD.TXD", "rb", root, root));
  CHECK(loose_substitute(idx.get(), "hud.txd", "rb", root,
                         root / "models")); // after SetDir("MODELS")
  CHECK(loose_substitute(idx.get(), (root / "models/hud.txd").string(), "r",
                         root, root / "anim"));
  CHECK_FALSE(loose_substitute(idx.get(), "MODELS\\HUD.TXD", "wb", root, root));
  CHECK_FALSE(
      loose_substitute(idx.get(), "MODELS\\GTA3.IMG", "rb", root, root));
  CHECK_FALSE(
      loose_substitute(idx.get(), "..\\elsewhere\\hud.txd", "rb", root, root));
  CHECK_FALSE(loose_substitute(idx.get(), "MODELS\\FONTS.TXD", "rb", root,
                               root)); // a name the pack hasn't got
  CHECK(loose_key("MODELS\\COLL\\PEDS.COL", root, root) ==
        "models/coll/peds.col");
}

TEST_CASE("streaming: a name goes to the first archive that has it, as the "
          "game resolves it") {
  Scratch s;
  FakeStreaming game;
  auto gta3 = s.write("game/models/gta3.img",
                      resources_test::make_img({{"a.txd", 1, 1}}));
  auto inter =
      s.write("game/models/gta_int.img",
              resources_test::make_img({{"a.txd", 1, 1}, {"d.txd", 2, 1}}));
  game.archives = {{"MODELS\\GTA3.IMG", gta3, 1},
                   {"MODELS\\GTA_INT.IMG", inter, 2}};
  game.slots.resize(2);
  game.slots[0] = {0, 1, 1, 0, -1}; // a.txd: gta3.img registered it first
  game.slots[1] = {1, 2, 1, 0, -1}; // d.txd: only gta_int.img has it
  s.write("packs/p/a.txd", std::string(5000, 'A'));
  s.write("packs/p/deep/folder/D.TXD", std::string(5000, 'D'));
  auto idx = build_index(discover(s.root / "packs", {}), {{"p", true}});
  StreamingOverrides o(game);
  o.directory_loaded(idx.get(), 0);
  o.directory_loaded(idx.get(), 1);
  o.directories_done(idx.get());
  CHECK(game.slots[0].image == 0);
  CHECK(game.slots[0].size == 3);
  CHECK(game.slots[1].image == 1);
  CHECK(game.slots[1].size == 3);
  std::vector<char> buf(3 * 2048);
  CHECK(o.read(0, buf.data(), (1u << 24) | 1u,
               3)); // gta3.img's a.txd: the pack's
  CHECK(o.sync(0) == 0);
  CHECK(buf[0] == 'A');
  CHECK_FALSE(o.read(0, buf.data(), (2u << 24) | 1u,
                     1)); // gta_int.img's a.txd: never read, the game's
  CHECK(o.read(0, buf.data(), (2u << 24) | 2u, 3));
  CHECK(o.sync(0) == 0);
  CHECK(buf[0] == 'D');
  CHECK(o.overridden_count() == 2);
  CHECK(o.problems().empty());
}

TEST_CASE(
    "streaming: an entry of an archive in a pack is read from inside it") {
  World w;
  // the pack's archive: b.dff at its sector 2 for 3 sectors (filled with 'b'),
  // after a's
  w.s.write("packs/p/mine.img",
            resources_test::make_img({{"a.txd", 1, 1}, {"b.dff", 2, 3}}));
  auto idx = build_index(discover(w.s.root / "packs", {}), {{"p", true}});
  StreamingOverrides o(w.game);
  o.directory_loaded(idx.get(), 0);
  o.directories_done(idx.get());
  CHECK(w.game.slots[1].size == 3);
  std::vector<char> buf(3 * 2048, 'x');
  REQUIRE(o.read(0, buf.data(), (3u << 24) | 3u, 3));
  CHECK(o.sync(0) == 0);
  CHECK(buf[0] == 'b');
  CHECK(buf[3 * 2048 - 1] == 'b'); // the whole entry, nothing of the next
  REQUIRE(o.read(0, buf.data(), (3u << 24) | 1u,
                 1)); // a.txd: 1 sector from sector 1
  CHECK(o.sync(0) == 0);
  CHECK(buf[0] == 'a');
}

TEST_CASE("streaming: player.img's entries are matched when the game registers "
          "it late and asks for one") {
  Scratch s;
  FakeStreaming game;
  auto gta3 = s.write("game/models/gta3.img",
                      resources_test::make_img({{"a.txd", 1, 1}}));
  auto player = s.write("game/models/player.img",
                        resources_test::make_img({{"torso.dff", 1, 1}}));
  game.archives = {{"MODELS\\GTA3.IMG", gta3, 3}};
  game.slots.resize(1);
  game.slots[0] = {0, 1, 1, 0, -1};
  s.write("packs/p/player.img/torso.dff", std::string(5000, 'T'));
  auto idx = build_index(discover(s.root / "packs", {}), {{"p", true}});
  StreamingOverrides o(game);
  o.directory_loaded(idx.get(), 0);
  o.directories_done(idx.get());
  CHECK(o.problems().empty()); // not unknown: player.img isn't registered yet
  game.archives.push_back({"MODELS\\PLAYER.IMG", player, 4}); // CClothes::Init
  CHECK(o.request_file_size(1, 1) == 3u);
  std::vector<char> buf(3 * 2048);
  CHECK(o.read(0, buf.data(), (4u << 24) | 1u, 3));
  CHECK(o.sync(0) == 0);
  CHECK(buf[0] == 'T');
}

TEST_CASE("streaming: a late player.img entry bigger than the allocated buffer "
          "is refused, never overrun") {
  Scratch s;
  FakeStreaming game;
  auto gta3 = s.write("game/models/gta3.img",
                      resources_test::make_img({{"a.txd", 1, 1}}));
  auto player = s.write("game/models/player.img",
                        resources_test::make_img({{"torso.dff", 1, 1}}));
  game.archives = {{"MODELS\\GTA3.IMG", gta3, 3}};
  game.slots.resize(1);
  game.slots[0] = {0, 1, 1, 0, -1};
  s.write("packs/p/player.img/torso.dff", std::string(100 * 2048, 'T'));
  auto idx = build_index(discover(s.root / "packs", {}), {{"p", true}});
  StreamingOverrides o(game);
  o.directory_loaded(idx.get(), 0);
  o.directories_done(idx.get());
  game.can_grow = false; // the game allocated its buffer (CStreaming::Init2)
                         // before CClothes::Init
  game.archives.push_back({"MODELS\\PLAYER.IMG", player, 4});
  CHECK_FALSE(
      o.request_file_size(1, 1).has_value()); // the game's own size and file
  std::vector<char> buf(2048);
  CHECK_FALSE(o.read(0, buf.data(), (4u << 24) | 1u, 1));
  REQUIRE(o.problems().size() == 1);
  CHECK(o.problems()[0].problem == "too-big-until-restart");
}
