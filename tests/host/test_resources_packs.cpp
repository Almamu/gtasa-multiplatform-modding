// 008 T005, T007, T009, T011: packs, the priority list, the index and IMG directories.
#include "doctest.h"

#include <atomic>
#include <fstream>
#include <cstdlib>
#include <chrono>
#include <thread>

#include "common/resources/img_directory.h"
#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "common/resources/path_text.h"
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

TEST_CASE("packs: discovery, pack.ini, classification by name, kept-apart archives, audio, problems")
{
    Scratch s;
    s.write("resourcepacks/b-cars/pack.ini", "[pack]\nname = Car Pack\nauthor = someone\nversion = 1.2\n");
    s.write("resourcepacks/b-cars/models/gta3.img/Infernus.TXD", "car");    // an .img folder: still by name
    s.write("resourcepacks/b-cars/anything/kitchen.dff", "dff");            // any folder
    s.write("resourcepacks/b-cars/Models/HUD.txd", "hud");                  // a loose file's name
    s.write("resourcepacks/b-cars/player.img/coach.dff", "coach");          // clothes: kept apart
    s.write("resourcepacks/b-cars/anim/cuts.img/intro1a.ifp", "cut");       // cutscenes: kept apart
    s.write("resourcepacks/b-cars/player.img/averyveryverylongname1.dff", "x");
    s.write("resourcepacks/b-cars/audio/sfx/GENRL/Bank_003/sound_012.wav", "wav");
    s.write("resourcepacks/b-cars/My Sounds/SCRIPT/Bank_7/sound_1.ogg", "ogg"); // anywhere, plain numbers
    s.write("resourcepacks/b-cars/loose/Bank_2/sound_5.wav", "wav");        // no pak: GENRL, warned
    s.write("resourcepacks/b-cars/radio/CH/Track_004.ogg", "ogg");
    s.write("resourcepacks/b-cars/music/Track_001.ogg", "ogg");             // not a stream pak
    s.write("resourcepacks/b-cars/data/handling.cfg", "data");
    s.write("resourcepacks/b-cars/readme.txt", "hi");
    s.write("resourcepacks/b-cars/other/INFERNUS.txd", "dup");              // the same name twice
    s.write("resourcepacks/a-plain/models/fonts.txd", "fonts");
    s.write("mods/achievements/resources/bmx.txd", "bmx");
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
    const AssetFile* inf = file_with(cars, "name|infernus.txd");
    REQUIRE(inf);
    CHECK(inf->kind == AssetKind::Named);
    CHECK(inf->entry == "infernus.txd");
    CHECK(file_with(cars, "name|kitchen.dff"));
    REQUIRE(file_with(cars, "name|hud.txd"));
    const AssetFile* coach = file_with(cars, "player.img|coach.dff");
    REQUIRE(coach);
    CHECK(coach->kind == AssetKind::Archive);
    CHECK(coach->archive == "player.img");
    CHECK(file_with(cars, "cuts.img|intro1a.ifp"));
    CHECK(has_problem(cars, "player.img/averyveryverylongname1.dff", "name-too-long"));
    const AssetFile* snd = file_with(cars, "sfx|genrl|3|12");
    REQUIRE(snd);
    CHECK(snd->kind == AssetKind::Sound);
    CHECK(snd->bank == 3);
    CHECK(snd->sound == 12);
    CHECK(file_with(cars, "sfx|script|7|1"));
    CHECK(file_with(cars, "sfx|genrl|2|5"));
    CHECK(has_problem(cars, "loose/Bank_2/sound_5.wav", "pak-assumed-genrl"));
    const AssetFile* trk = file_with(cars, "stream|ch|4");
    REQUIRE(trk);
    CHECK(trk->track == 4);
    CHECK(has_problem(cars, "music/Track_001.ogg", "unknown-file"));
    CHECK(has_problem(cars, "data/handling.cfg", "data-file-not-supported"));
    CHECK_FALSE(has_problem(cars, "readme.txt", "unknown-file")); // readmes (and loader lines) aren't problems
    // the same name twice: the first in byte-wise path order is used (models/... before other/)
    CHECK(has_problem(cars, "other/INFERNUS.txd", "duplicate"));
    CHECK(inf->size == 3);
    CHECK(cars.files.size() == 9); // 4 named, coach, the cutscene entry, 3 sounds, 1 track
    CHECK(named_key("MODELS\\HUD.TXD") == "name|hud.txd");
    CHECK(named_key("fonts.txd") == "name|fonts.txd");
}

TEST_CASE("packs: modloader's folder, modloader.ini's priority and ignores")
{
    Scratch s;
    s.write("modloader/modloader.ini",
            "[Folder.Config]\nProfile = Mine\n[Profiles.Mine.Priority]\nHD Cars=80\nOld=0\n"
            "[Profiles.Mine.IgnoreMods]\nskip*\n[Profiles.Default.Priority]\nnsx=99 ; another profile's\n");
    s.write("modloader/nsx/infernus.dff", "dff");
    s.write("modloader/nsx/another folder/infernus.txd", "txd");
    s.write("modloader/nsx/nsx.cs", "cleo");                  // not served: counted
    s.write("modloader/nsx/data/handling.cfg", "data");      // not served: counted
    s.write("modloader/HD Cars/cars.img/bmx.txd", "bmx");
    s.write("modloader/Old/a.txd", "a");
    s.write("modloader/skipme/b.txd", "b");
    s.write("modloader/.data/plugins/x.dll", "x");           // modloader's own
    s.write("modloader/loose.dff", "x");                     // not in a mod folder
    std::vector<Entry> found = discover(s.root / "none", {}, s.root / "modloader");
    REQUIRE(found.size() == 4);
    CHECK(found[0].id == "modloader:HD Cars"); // priority 80 first
    CHECK(found[0].modloader_priority == 80);
    CHECK(found[1].id == "modloader:nsx");     // 50 (the other profile's 99 doesn't apply)
    CHECK(found[1].is_modloader);
    CHECK(found[1].files.size() == 2);
    CHECK(found[1].not_served == 2);
    CHECK(found[1].problems.empty());
    CHECK(found[2].modloader_ignored);         // Old=0 and skip* are off
    CHECK(found[3].modloader_ignored);
    std::vector<ListItem> order = merge_list({}, found);
    CHECK(order[0].enabled);
    CHECK_FALSE(order[2].enabled);
    CHECK_FALSE(order[3].enabled);

    // no modloader.ini: modloader's default ignores _ignore
    Scratch t;
    t.write("modloader/_ignore/a.txd", "a");
    t.write("modloader/m/a.txd", "a");
    auto f2 = discover(t.root / "none", {}, t.root / "modloader");
    REQUIRE(f2.size() == 2);
    CHECK(f2[0].id == "modloader:m");
    CHECK(f2[1].id == "modloader:_ignore"); // priority 0: last, and off
    CHECK(f2[1].modloader_ignored);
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
    s.write("p/low/cars/infernus.txd", "low!"); // another folder, the same name: one key
    s.write("p/low/bmx.txd", "bmx");
    s.write("p/low/vehicle.txd", "veh");
    s.write("p/off/bmx.txd", "off");
    std::vector<Entry> found = discover(s.root / "p", {});
    auto idx = build_index(found, {{"high", true}, {"off", false}, {"low", true}});
    REQUIRE(idx->entries.size() == 3);
    const IndexedFile* inf = idx->find("name|infernus.txd");
    REQUIRE(inf);
    CHECK(idx->entries[std::size_t(inf->entry)].id == "high");
    CHECK(idx->find("name|vehicle.txd")->file->size == 3);
    CHECK(idx->entries[std::size_t(idx->find("name|bmx.txd")->entry)].id == "low"); // "off" is off
    REQUIRE(idx->conflicts.size() == 1);
    CHECK(idx->conflicts[0].key == "name|infernus.txd");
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
            f.entry = "e" + std::to_string(e * 1000 + i) + ".txd";
            f.key = "name|" + f.entry;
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
                if (!cur || cur->files.size() != 10000 || !cur->find("name|e42.txd")) ++bad;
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

TEST_CASE("packs: .img archives in a pack, loader lines, IDE files, which file wins inside a pack")
{
    using resources_test::make_img;
    Scratch s;
    s.write("p/x/models/gta3.img", make_img({{"infernus.txd", 1, 1}, {"bmx.dff", 2, 2}}));
    s.write("p/x/models/rosa_a.img", make_img({{"infernus.txd", 1, 1}, {"newone.txd", 2, 1}, {"notes.txt", 3, 1}}));
    s.write("p/x/models/player.img", make_img({{"coach.dff", 1, 1}}));
    s.write("p/x/cars/bmx.dff", "loose");                                   // a loose file beats archives
    s.write("p/x/loader.txt", "IMG DATA/MAPS/rosa_a.IMG\r\nIDE DATA\\MAPS\\txdp.ide\n");
    s.write("p/x/data/maps/txdp.ide", "txdp\na51, countn2_gene\nend\n");
    s.write("p/x/data/maps/other.ide", "objs\nend\n");                      // no loader line names it
    s.write("p/x/broken.img", "VER1");
    auto found = discover(s.root / "p", {});
    REQUIRE(found.size() == 1);
    const Entry& e = found[0];
    CHECK(e.archives == 3);
    const AssetFile* inf = file_with(e, "name|infernus.txd");
    REQUIRE(inf);
    CHECK(inf->in_archive);
    CHECK(inf->path.filename() == "gta3.img"); // gta3.img before an IMG line's archive, as the game registers
    CHECK(inf->offset == 2048);
    CHECK(inf->size == 2048);
    const AssetFile* added = file_with(e, "name|newone.txd");
    REQUIRE(added);
    CHECK(added->path.filename() == "rosa_a.img");
    CHECK(added->offset == 2 * 2048);
    const AssetFile* bmx = file_with(e, "name|bmx.dff");
    REQUIRE(bmx);
    CHECK_FALSE(bmx->in_archive);
    CHECK(bmx->size == 5);
    const AssetFile* coach = file_with(e, "player.img|coach.dff");
    REQUIRE(coach);
    CHECK(coach->kind == AssetKind::Archive);
    CHECK(coach->in_archive);
    CHECK_FALSE(file_with(e, "name|notes.txt")); // not a visual entry
    CHECK(e.archive_shadowed == 2);              // rosa_a's infernus.txd, gta3.img's bmx.dff
    bool ide = false;
    for (const AssetFile& f : e.files) ide |= f.kind == AssetKind::Ide && f.entry == "txdp.ide";
    CHECK(ide);
    CHECK(has_problem(e, "data/maps/other.ide", "data-file-not-supported"));
    CHECK(has_problem(e, "broken.img", "archive-unreadable"));
    CHECK(e.problems.size() == 2);
}

// A real modloader folder, when GTASAMF_REAL_MODLOADER_DIR names one (quickstart R8's offline check):
// what discovery makes of it, and how long it takes. Skipped otherwise.
TEST_CASE("packs: a real modloader folder (GTASAMF_REAL_MODLOADER_DIR)")
{
    const char* dir = std::getenv("GTASAMF_REAL_MODLOADER_DIR");
    if (!dir || !*dir) return;
    const auto t0 = std::chrono::steady_clock::now();
    std::vector<Entry> found = discover({}, {}, dir);
    std::vector<ListItem> order = merge_list({}, found);
    auto idx = build_index(found, order);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    MESSAGE("discovered and indexed in " << ms << " ms; " << idx->files.size() << " keys");
    for (std::size_t i = 0; i < found.size(); ++i) {
        const Entry& e = found[i];
        std::size_t named = 0, archive = 0, sounds = 0, ides = 0, in_img = 0;
        for (const AssetFile& f : e.files) {
            named += f.kind == AssetKind::Named;
            archive += f.kind == AssetKind::Archive;
            sounds += f.kind == AssetKind::Sound || f.kind == AssetKind::Track;
            ides += f.kind == AssetKind::Ide;
            in_img += f.in_archive;
        }
        MESSAGE(e.id << ": priority=" << e.modloader_priority << " on=" << order[i].enabled << " files=" << e.files.size()
                     << " named=" << named << " player.img=" << archive << " audio=" << sounds << " ide=" << ides
                     << " in_archives=" << in_img << " archives=" << e.archives << " shadowed_in_archives="
                     << e.archive_shadowed << " not_served=" << e.not_served << " problems=" << e.problems.size());
        for (std::size_t p = 0; p < e.problems.size() && p < 10; ++p)
            MESSAGE("  " << e.problems[p].file << ": " << e.problems[p].problem);
    }
    for (std::size_t c = 0; c < idx->conflicts.size() && c < 5; ++c) MESSAGE("conflict " << idx->conflicts[c].key);
    MESSAGE(idx->conflicts.size() << " keys in more than one entry");
}

TEST_CASE("packs: file names outside the ANSI code page don't stop discovery (kept as UTF-8)")
{
    // U+251C U+00BA: what Windows tar made of "licença" on the laptop; no Windows-1252 spelling, so
    // path::string() threw there and the core failed to start (2026-12-30)
    const std::string odd = "\xE2\x94\x9C\xC2\xBA";
    Scratch s;
    auto put = [&](const std::string& rel_utf8) {
        const std::filesystem::path p = s.root / from_utf8(rel_utf8);
        std::filesystem::create_directories(p.parent_path());
        std::ofstream(p, std::ios::binary) << "x";
    };
    put("modloader/m" + odd + "/acordo de licen" + odd + "a.txt");
    put("modloader/m" + odd + "/tex" + odd + ".txd");
    put("p/pack" + odd + "/hud.txd");
    std::vector<Entry> found;
    CHECK_NOTHROW(found = discover(s.root / "p", {}, s.root / "modloader"));
    REQUIRE(found.size() == 2);
    CHECK(found[0].id == "pack" + odd);
    CHECK(found[1].id == "modloader:m" + odd);
    CHECK(file_with(found[1], "name|tex" + odd + ".txd"));
    CHECK(found[1].not_served == 1);
    CHECK(utf8(from_utf8("a/" + odd)) == "a/" + odd);
}
