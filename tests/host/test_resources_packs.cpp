// 008 T005, T007, T009, T011: packs, the priority list, the index and IMG directories.
#include "doctest.h"

#include <atomic>
#include <chrono>
#include <thread>

#include "common/resources/img_directory.h"
#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "common/resources/priority_list.h"
#include "resources_fixture.h"

using namespace gtasamf::resources;
using resources_test::Scratch;

namespace {

const AssetFile* file_with(const Entry& e, const std::string& key)
{
    for (const AssetFile& f : e.files)
        if (f.key == key) return &f;
    return nullptr;
}
bool has_problem(const Entry& e, const std::string& file, const std::string& problem)
{
    for (const Problem& p : e.problems)
        if (p.file == file && p.problem == problem) return true;
    return false;
}

} // namespace

TEST_CASE("packs: discovery, pack.ini, classification and problems")
{
    Scratch s;
    s.write("resourcepacks/b-cars/pack.ini", "[pack]\nname = Car Pack\nauthor = someone\nversion = 1.2\n");
    s.write("resourcepacks/b-cars/models/gta3.img/Infernus.TXD", "car");
    s.write("resourcepacks/b-cars/models/gta_int.img/kitchen.dff", "dff");
    s.write("resourcepacks/b-cars/Models/HUD.txd", "hud");
    s.write("resourcepacks/b-cars/audio/sfx/GENRL/Bank_003/sound_012.wav", "wav");
    s.write("resourcepacks/b-cars/audio/streams/CH/Track_004.ogg", "ogg");
    s.write("resourcepacks/b-cars/data/handling.cfg", "data");
    s.write("resourcepacks/b-cars/readme.txt", "hi");
    s.write("resourcepacks/b-cars/models/gta3.img/averyveryverylongname1.txd", "x");
    s.write("resourcepacks/b-cars/models/gta3.img/INFERNUS.txd", "dup");
    s.write("resourcepacks/a-plain/models/fonts.txd", "fonts");
    s.write("mods/achievements/resources/models/gta3.img/bmx.txd", "bmx");
    std::vector<Entry> found = discover(s.root / "resourcepacks",
                                        {{"achievements", "Achievements", "", "", "", s.root / "mods/achievements/resources"},
                                         {"nores", "No resources", "", "", "", s.root / "mods/nores/resources"}});
    REQUIRE(found.size() == 3);
    CHECK(found[0].id == "a-plain");
    CHECK(found[0].name == "a-plain"); // no pack.ini: the folder's name
    CHECK(found[1].id == "b-cars");
    CHECK(found[1].name == "Car Pack");
    CHECK(found[1].author == "someone");
    CHECK(found[2].id == "mod:achievements");
    CHECK(found[2].is_mod);
    CHECK(found[2].name == "Achievements");

    const Entry& cars = found[1];
    const AssetFile* inf = file_with(cars, "models/gta3.img|infernus.txd");
    REQUIRE(inf);
    CHECK(inf->kind == AssetKind::Archive);
    CHECK(inf->archive == "models/gta3.img");
    CHECK(inf->entry == "infernus.txd");
    CHECK(inf->size == 3);
    CHECK(file_with(cars, "models/gta_int.img|kitchen.dff"));
    const AssetFile* hud = file_with(cars, "models/hud.txd");
    REQUIRE(hud);
    CHECK(hud->kind == AssetKind::Loose);
    const AssetFile* snd = file_with(cars, "sfx|genrl|3|12");
    REQUIRE(snd);
    CHECK(snd->kind == AssetKind::Sound);
    CHECK(snd->bank == 3);
    CHECK(snd->sound == 12);
    const AssetFile* trk = file_with(cars, "stream|ch|4");
    REQUIRE(trk);
    CHECK(trk->track == 4);
    CHECK(has_problem(cars, "data/handling.cfg", "data-file-not-supported"));
    CHECK(has_problem(cars, "readme.txt", "unknown-file"));
    CHECK(has_problem(cars, "models/gta3.img/averyveryverylongname1.txd", "name-too-long"));
    // INFERNUS.txd and Infernus.TXD are one key: the first in byte-wise path order is used. A
    // case-insensitive filesystem (macOS's default) holds them as one file: no duplicate there.
    std::size_t spellings = 0;
    for (const auto& e : std::filesystem::directory_iterator(s.root / "resourcepacks/b-cars/models/gta3.img"))
        spellings += e.path().stem().string().size() == 8 && e.path().extension().string().size() == 4;
    if (spellings == 2) CHECK(has_problem(cars, "models/gta3.img/Infernus.TXD", "duplicate"));
    else CHECK_FALSE(has_problem(cars, "models/gta3.img/Infernus.TXD", "duplicate"));
    CHECK(cars.files.size() == 5);
}

TEST_CASE("packs: normalised paths")
{
    CHECK(normalise_path("MODELS\\HUD.TXD") == "models/hud.txd");
    CHECK(normalise_path("./models//coll/peds.col") == "models/coll/peds.col");
    CHECK(normalise_path("/anim/ped.ifp") == "anim/ped.ifp");
}

TEST_CASE("priority list: saved order, new entries at the bottom, vanished ones dropped")
{
    Scratch s;
    const auto ini = s.root / "gtasamf/resourcepacks.ini";
    CHECK(load_list(ini).empty());
    std::vector<Entry> found(4);
    found[0].id = "a";
    found[1].id = "b";
    found[2].id = "c";
    found[3].id = "mod:x";
    std::vector<ListItem> first = merge_list({}, found);
    REQUIRE(first.size() == 4);
    CHECK(first[0].id == "a");
    CHECK(first[3].id == "mod:x");
    CHECK(first[2].enabled);
    std::vector<ListItem> mine = {{"c", true}, {"gone", true}, {"a", false}};
    REQUIRE(save_list(ini, mine));
    std::vector<ListItem> loaded = load_list(ini);
    REQUIRE(loaded.size() == 3);
    CHECK(loaded[2].id == "a");
    CHECK_FALSE(loaded[2].enabled);
    std::vector<ListItem> merged = merge_list(loaded, found);
    REQUIRE(merged.size() == 4);
    CHECK(merged[0].id == "c"); // the saved order first
    CHECK(merged[1].id == "a");
    CHECK_FALSE(merged[1].enabled);
    CHECK(merged[2].id == "b"); // new: enabled, at the bottom, in folder order
    CHECK(merged[2].enabled);
    CHECK(merged[3].id == "mod:x");
}

TEST_CASE("index: the highest enabled entry wins; conflicts; counts")
{
    Scratch s;
    s.write("p/high/models/gta3.img/infernus.txd", "high");
    s.write("p/high/models/hud.txd", "h");
    s.write("p/low/models/gta3.img/infernus.txd", "low!");
    s.write("p/low/models/gta3.img/bmx.txd", "bmx");
    s.write("p/low/models/gta_int.img/infernus.txd", "int"); // the same name in another archive
    s.write("p/off/models/gta3.img/bmx.txd", "off");
    std::vector<Entry> found = discover(s.root / "p", {});
    auto idx = build_index(found, {{"high", true}, {"off", false}, {"low", true}});
    REQUIRE(idx->entries.size() == 3);
    const IndexedFile* inf = idx->find("models/gta3.img|infernus.txd");
    REQUIRE(inf);
    CHECK(idx->entries[std::size_t(inf->entry)].id == "high");
    CHECK(idx->find("models/gta_int.img|infernus.txd")->file->size == 3);
    CHECK(idx->entries[std::size_t(idx->find("models/gta3.img|bmx.txd")->entry)].id == "low"); // "off" is off
    REQUIRE(idx->conflicts.size() == 1);
    CHECK(idx->conflicts[0].key == "models/gta3.img|infernus.txd");
    CHECK(idx->entries[std::size_t(idx->conflicts[0].winner)].id == "high");
    CHECK(idx->state[2].files == 3);
    CHECK(idx->state[2].in_use == 2);
    REQUIRE(idx->state[2].overridden.size() == 1);
    CHECK_FALSE(idx->state[1].enabled);
    CHECK(idx->state[1].in_use == 0);
}

TEST_CASE("index: 10,000 files build fast; readers never see a torn index")
{
    std::vector<Entry> entries(10);
    for (int e = 0; e < 10; ++e) {
        entries[std::size_t(e)].id = "p" + std::to_string(e);
        for (int i = 0; i < 1000; ++i) {
            AssetFile f;
            f.kind = AssetKind::Archive;
            f.archive = "models/gta3.img";
            f.entry = "e" + std::to_string(e * 1000 + i) + ".txd";
            f.key = f.archive + "|" + f.entry;
            entries[std::size_t(e)].files.push_back(f);
        }
    }
    std::vector<ListItem> order;
    for (int e = 0; e < 10; ++e) order.push_back({"p" + std::to_string(e), true});
    auto t0 = std::chrono::steady_clock::now();
    auto idx = build_index(entries, order);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    MESSAGE("10,000 files indexed in " << ms << " ms");
    CHECK(idx->files.size() == 10000);
    CHECK(ms < 1000.0);

    IndexHolder holder;
    holder.publish(idx);
    std::atomic<bool> stop{false};
    std::atomic<long> reads{0}, bad{0};
    std::vector<std::thread> readers;
    for (int r = 0; r < 4; ++r)
        readers.emplace_back([&] {
            while (!stop) {
                const Index* cur = holder.current();
                if (!cur || cur->files.size() != 10000 || !cur->find("models/gta3.img|e42.txd")) ++bad;
                ++reads;
            }
        });
    for (int i = 0; i < 20; ++i) holder.publish(build_index(entries, order));
    stop = true;
    for (auto& t : readers) t.join();
    CHECK(reads > 0);
    CHECK(bad == 0);
    holder.clear();
    CHECK(holder.current() == nullptr);
}

TEST_CASE("IMG directories: VER2 entries, sizes, names; damage rejected")
{
    Scratch s;
    auto img = s.write("gta3.img", resources_test::make_img({{"Infernus.txd", 1, 3}, {"bmx.dff", 4, 2}, {"peds.col", 6, 1}}));
    auto d = read_img_directory(img);
    REQUIRE(d);
    REQUIRE(d->entries.size() == 3);
    CHECK(d->entries[0].name == "infernus.txd");
    CHECK(d->entries[0].posn == 1);
    CHECK(d->entries[0].size == 3);
    CHECK(d->end_sector == 7);
    CHECK_FALSE(read_img_directory(s.write("bad.img", "VER1....")));
    CHECK_FALSE(read_img_directory(s.write("short.img", std::string("VER2\x05\0\0\0", 8))));
}
