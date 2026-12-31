// 008 T005, T007, T009, T011: packs, the priority list, the index and IMG
// directories.
#include "doctest.h"

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <thread>

#include "common/resources/img_directory.h"
#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "common/resources/path_text.h"
#include "common/resources/priority_list.h"
#include "resources_fixture.h"

using namespace gtasamf::resources;
using resources_test::CScratch;

namespace {

const CAssetFile *FileWith(const CEntry &e, const std::string &key) {
  for (const CAssetFile &f : e.m_Files)
    if (f.m_Key == key)
      return &f;
  return nullptr;
}
bool HasProblem(const CEntry &e, const std::string &file,
                const std::string &problem) {
  for (const CProblem &p : e.m_Problems)
    if (p.m_File == file && p.m_Problem == problem)
      return true;
  return false;
}

} // namespace

TEST_CASE("packs: discovery, pack.ini, classification by name, kept-apart "
          "archives, audio, problems") {
  CScratch s;
  s.Write("resourcepacks/b-cars/pack.ini",
          "[pack]\nname = Car Pack\nauthor = someone\nversion = 1.2\n");
  s.Write("resourcepacks/b-cars/models/gta3.img/Infernus.TXD",
          "car"); // an .img folder: still by name
  s.Write("resourcepacks/b-cars/anything/kitchen.dff", "dff"); // any folder
  s.Write("resourcepacks/b-cars/Models/HUD.txd", "hud"); // a loose file's name
  s.Write("resourcepacks/b-cars/player.img/coach.dff",
          "coach"); // clothes: kept apart
  s.Write("resourcepacks/b-cars/anim/cuts.img/intro1a.ifp",
          "cut"); // cutscenes: kept apart
  s.Write("resourcepacks/b-cars/player.img/averyveryverylongname1.dff", "x");
  s.Write("resourcepacks/b-cars/audio/sfx/GENRL/Bank_003/sound_012.wav", "wav");
  s.Write("resourcepacks/b-cars/My Sounds/SCRIPT/Bank_7/sound_1.ogg",
          "ogg"); // anywhere, plain numbers
  s.Write("resourcepacks/b-cars/loose/Bank_2/sound_5.wav",
          "wav"); // no pak: GENRL, warned
  s.Write("resourcepacks/b-cars/radio/CH/Track_004.ogg", "ogg");
  s.Write("resourcepacks/b-cars/music/Track_001.ogg",
          "ogg");                                        // not a stream pak
  s.Write("resourcepacks/b-cars/data/main.scm", "data"); // left out (spec 009)
  s.Write("resourcepacks/b-cars/readme.txt", "hi");
  s.Write("resourcepacks/b-cars/other/INFERNUS.txd",
          "dup"); // the same name twice
  s.Write("resourcepacks/a-plain/models/fonts.txd", "fonts");
  s.Write("mods/achievements/resources/bmx.txd", "bmx");
  std::vector<CEntry> found = Discover(
      s.m_Root / "resourcepacks", {{"achievements", "Achievements", "", "", "",
                                    s.m_Root / "mods/achievements/resources"},
                                   {"nores", "No resources", "", "", "",
                                    s.m_Root / "mods/nores/resources"}});
  REQUIRE(found.size() == 3);
  CHECK(found[0].m_Id == "a-plain");
  CHECK(found[0].m_Name == "a-plain"); // no pack.ini: the folder's name
  CHECK(found[1].m_Id == "b-cars");
  CHECK(found[1].m_Name == "Car Pack");
  CHECK(found[1].m_Author == "someone");
  CHECK(found[2].m_Id == "mod:achievements");
  CHECK(found[2].m_bIsMod);
  CHECK(found[2].m_Name == "Achievements");

  const CEntry &cars = found[1];
  const CAssetFile *pInf = FileWith(cars, "name|infernus.txd");
  REQUIRE(pInf);
  CHECK(pInf->m_Kind == ASSET_NAMED);
  CHECK(pInf->m_Entry == "infernus.txd");
  CHECK(FileWith(cars, "name|kitchen.dff"));
  REQUIRE(FileWith(cars, "name|hud.txd"));
  const CAssetFile *pCoach = FileWith(cars, "player.img|coach.dff");
  REQUIRE(pCoach);
  CHECK(pCoach->m_Kind == ASSET_ARCHIVE);
  CHECK(pCoach->m_Archive == "player.img");
  CHECK(FileWith(cars, "cuts.img|intro1a.ifp"));
  CHECK(HasProblem(cars, "player.img/averyveryverylongname1.dff",
                   "name-too-long"));
  const CAssetFile *pSnd = FileWith(cars, "sfx|genrl|3|12");
  REQUIRE(pSnd);
  CHECK(pSnd->m_Kind == ASSET_SOUND);
  CHECK(pSnd->m_nBank == 3);
  CHECK(pSnd->m_nSound == 12);
  CHECK(FileWith(cars, "sfx|script|7|1"));
  CHECK(FileWith(cars, "sfx|genrl|2|5"));
  CHECK(HasProblem(cars, "loose/Bank_2/sound_5.wav", "pak-assumed-genrl"));
  const CAssetFile *pTrk = FileWith(cars, "stream|ch|4");
  REQUIRE(pTrk);
  CHECK(pTrk->m_nTrack == 4);
  CHECK(HasProblem(cars, "music/Track_001.ogg", "unknown-file"));
  CHECK(HasProblem(cars, "data/main.scm", "data-file-not-supported"));
  CHECK_FALSE(
      HasProblem(cars, "readme.txt",
                 "unknown-file")); // readmes (and loader lines) aren't problems
  // the same name twice: the first in byte-wise path order is used (models/...
  // before other/)
  CHECK(HasProblem(cars, "other/INFERNUS.txd", "duplicate"));
  CHECK(pInf->m_nSize == 3);
  CHECK(cars.m_Files.size() ==
        9); // 4 named, coach, the cutscene entry, 3 sounds, 1 track
  CHECK(NamedKey("MODELS\\HUD.TXD") == "name|hud.txd");
  CHECK(NamedKey("fonts.txd") == "name|fonts.txd");
}

TEST_CASE("packs: modloader's folder, modloader.ini's priority and ignores") {
  CScratch s;
  s.Write("modloader/modloader.ini",
          "[Folder.Config]\nProfile = Mine\n[Profiles.Mine.Priority]\nHD "
          "Cars=80\nOld=0\n"
          "[Profiles.Mine.IgnoreMods]\nskip*\n[Profiles.Default.Priority]\nnsx="
          "99 ; another profile's\n");
  s.Write("modloader/nsx/infernus.dff", "dff");
  s.Write("modloader/nsx/another folder/infernus.txd", "txd");
  s.Write("modloader/nsx/nsx.cs", "cleo");        // not served: counted
  s.Write("modloader/nsx/data/main.scm", "data"); // not served: counted
  s.Write("modloader/HD Cars/cars.img/bmx.txd", "bmx");
  s.Write("modloader/Old/a.txd", "a");
  s.Write("modloader/skipme/b.txd", "b");
  s.Write("modloader/.data/plugins/x.dll", "x"); // modloader's own
  s.Write("modloader/loose.dff", "x");           // not in a mod folder
  std::vector<CEntry> found =
      Discover(s.m_Root / "none", {}, s.m_Root / "modloader");
  REQUIRE(found.size() == 4);
  CHECK(found[0].m_Id == "modloader:HD Cars"); // priority 80 first
  CHECK(found[0].m_nModloaderPriority == 80);
  CHECK(found[1].m_Id ==
        "modloader:nsx"); // 50 (the other profile's 99 doesn't apply)
  CHECK(found[1].m_bIsModloader);
  CHECK(found[1].m_Files.size() == 2);
  CHECK(found[1].m_nNotServed == 2);
  CHECK(found[1].m_Problems.empty());
  CHECK(found[2].m_bModloaderIgnored); // Old=0 and skip* are off
  CHECK(found[3].m_bModloaderIgnored);
  std::vector<CListItem> order = MergeList({}, found);
  CHECK(order[0].m_bEnabled);
  CHECK_FALSE(order[2].m_bEnabled);
  CHECK_FALSE(order[3].m_bEnabled);

  // no modloader.ini: modloader's default ignores _ignore
  CScratch t;
  t.Write("modloader/_ignore/a.txd", "a");
  t.Write("modloader/m/a.txd", "a");
  auto f2 = Discover(t.m_Root / "none", {}, t.m_Root / "modloader");
  REQUIRE(f2.size() == 2);
  CHECK(f2[0].m_Id == "modloader:m");
  CHECK(f2[1].m_Id == "modloader:_ignore"); // priority 0: last, and off
  CHECK(f2[1].m_bModloaderIgnored);
}

TEST_CASE("packs: normalised paths") {
  CHECK(NormalisePath("MODELS\\HUD.TXD") == "models/hud.txd");
  CHECK(NormalisePath("./models//coll/peds.col") == "models/coll/peds.col");
  CHECK(NormalisePath("/anim/ped.ifp") == "anim/ped.ifp");
}

TEST_CASE("priority list: saved order, new entries at the bottom, vanished "
          "ones dropped") {
  CScratch s;
  const auto ini = s.m_Root / "gtasamf/resourcepacks.ini";
  CHECK(LoadList(ini).empty());
  std::vector<CEntry> found(4);
  found[0].m_Id = "a";
  found[1].m_Id = "b";
  found[2].m_Id = "c";
  found[3].m_Id = "mod:x";
  std::vector<CListItem> first = MergeList({}, found);
  REQUIRE(first.size() == 4);
  CHECK(first[0].m_Id == "a");
  CHECK(first[3].m_Id == "mod:x");
  CHECK(first[2].m_bEnabled);
  std::vector<CListItem> mine = {{"c", true}, {"gone", true}, {"a", false}};
  REQUIRE(SaveList(ini, mine));
  std::vector<CListItem> loaded = LoadList(ini);
  REQUIRE(loaded.size() == 3);
  CHECK(loaded[2].m_Id == "a");
  CHECK_FALSE(loaded[2].m_bEnabled);
  std::vector<CListItem> merged = MergeList(loaded, found);
  REQUIRE(merged.size() == 4);
  CHECK(merged[0].m_Id == "c"); // the saved order first
  CHECK(merged[1].m_Id == "a");
  CHECK_FALSE(merged[1].m_bEnabled);
  CHECK(merged[2].m_Id == "b"); // new: enabled, at the bottom, in folder order
  CHECK(merged[2].m_bEnabled);
  CHECK(merged[3].m_Id == "mod:x");
}

TEST_CASE("index: the highest enabled entry wins; conflicts; counts") {
  CScratch s;
  s.Write("p/high/models/gta3.img/infernus.txd", "high");
  s.Write("p/high/models/hud.txd", "h");
  s.Write("p/low/cars/infernus.txd",
          "low!"); // another folder, the same name: one key
  s.Write("p/low/bmx.txd", "bmx");
  s.Write("p/low/vehicle.txd", "veh");
  s.Write("p/off/bmx.txd", "off");
  std::vector<CEntry> found = Discover(s.m_Root / "p", {});
  auto idx = BuildIndex(found, {{"high", true}, {"off", false}, {"low", true}});
  REQUIRE(idx->m_Entries.size() == 3);
  const CIndexedFile *pInf = idx->Find("name|infernus.txd");
  REQUIRE(pInf);
  CHECK(idx->m_Entries[size_t(pInf->m_nEntry)].m_Id == "high");
  CHECK(idx->Find("name|vehicle.txd")->m_pFile->m_nSize == 3);
  CHECK(idx->m_Entries[size_t(idx->Find("name|bmx.txd")->m_nEntry)].m_Id ==
        "low"); // "off" is off
  REQUIRE(idx->m_Conflicts.size() == 1);
  CHECK(idx->m_Conflicts[0].m_Key == "name|infernus.txd");
  CHECK(idx->m_Entries[size_t(idx->m_Conflicts[0].m_nWinner)].m_Id == "high");
  CHECK(idx->m_State[2].m_nFiles == 3);
  CHECK(idx->m_State[2].m_nInUse == 2);
  REQUIRE(idx->m_State[2].m_Overridden.size() == 1);
  CHECK_FALSE(idx->m_State[1].m_bEnabled);
  CHECK(idx->m_State[1].m_nInUse == 0);
}

TEST_CASE("index: 10,000 files build fast; readers never see a torn index") {
  std::vector<CEntry> entries(10);
  for (int e = 0; e < 10; ++e) {
    entries[size_t(e)].m_Id = "p" + std::to_string(e);
    for (int i = 0; i < 1000; ++i) {
      CAssetFile f;
      f.m_Entry = "e" + std::to_string(e * 1000 + i) + ".txd";
      f.m_Key = "name|" + f.m_Entry;
      entries[size_t(e)].m_Files.push_back(f);
    }
  }
  std::vector<CListItem> order;
  order.reserve(10);
  for (int e = 0; e < 10; ++e)
    order.push_back({"p" + std::to_string(e), true});
  auto t0 = std::chrono::steady_clock::now();
  auto idx = BuildIndex(entries, order);
  const double ms = std::chrono::duration<double, std::milli>(
                        std::chrono::steady_clock::now() - t0)
                        .count();
  MESSAGE("10,000 files indexed in " << ms << " ms");
  CHECK(idx->m_Files.size() == 10000);
  CHECK(ms < 1000.0);

  CIndexHolder holder;
  holder.Publish(idx);
  std::atomic<bool> stop{false};
  std::atomic<long> reads{0}, bad{0};
  std::vector<std::thread> readers;
  readers.reserve(4);
  for (int r = 0; r < 4; ++r)
    readers.emplace_back([&] {
      while (!stop) {
        const CIndex *pCur = holder.Current();
        if (!pCur || pCur->m_Files.size() != 10000 ||
            !pCur->Find("name|e42.txd"))
          ++bad;
        ++reads;
      }
    });
  for (int i = 0; i < 20; ++i)
    holder.Publish(BuildIndex(entries, order));
  stop = true;
  for (auto &t : readers)
    t.join();
  CHECK(reads > 0);
  CHECK(bad == 0);
  holder.Clear();
  CHECK(holder.Current() == nullptr);
}

TEST_CASE("IMG directories: VER2 entries, sizes, names; damage rejected") {
  CScratch s;
  auto img =
      s.Write("gta3.img", resources_test::MakeImg({{"Infernus.txd", 1, 3},
                                                   {"bmx.dff", 4, 2},
                                                   {"peds.col", 6, 1}}));
  auto d = ReadImgDirectory(img);
  REQUIRE(d);
  REQUIRE(d->m_Entries.size() == 3);
  CHECK(d->m_Entries[0].m_Name == "infernus.txd");
  CHECK(d->m_Entries[0].m_nPosn == 1);
  CHECK(d->m_Entries[0].m_nSize == 3);
  CHECK(d->m_nEndSector == 7);
  CHECK_FALSE(ReadImgDirectory(s.Write("bad.img", "VER1....")));
  CHECK_FALSE(
      ReadImgDirectory(s.Write("short.img", std::string("VER2\x05\0\0\0", 8))));
}

TEST_CASE("packs: .img archives in a pack, loader lines, IDE files, which file "
          "wins inside a pack") {
  using resources_test::MakeImg;
  CScratch s;
  s.Write("p/x/models/gta3.img",
          MakeImg({{"infernus.txd", 1, 1}, {"bmx.dff", 2, 2}}));
  s.Write("p/x/models/rosa_a.img", MakeImg({{"infernus.txd", 1, 1},
                                            {"newone.txd", 2, 1},
                                            {"notes.txt", 3, 1}}));
  s.Write("p/x/models/player.img", MakeImg({{"coach.dff", 1, 1}}));
  s.Write("p/x/cars/bmx.dff", "loose"); // a loose file beats archives
  s.Write("p/x/loader.txt",
          "IMG DATA/MAPS/rosa_a.IMG\r\nIDE DATA\\MAPS\\txdp.ide\n");
  s.Write("p/x/data/maps/txdp.ide", "txdp\na51, countn2_gene\nend\n");
  s.Write("p/x/data/maps/other.ide", "objs\nend\n"); // a data file (spec 009)
  s.Write("p/x/broken.img", "VER1");
  auto found = Discover(s.m_Root / "p", {});
  REQUIRE(found.size() == 1);
  const CEntry &e = found[0];
  CHECK(e.m_nArchives == 3);
  const CAssetFile *pInf = FileWith(e, "name|infernus.txd");
  REQUIRE(pInf);
  CHECK(pInf->m_bInArchive);
  CHECK(pInf->m_Path.filename() ==
        "gta3.img"); // gta3.img before an IMG line's
                     // archive, as the game registers
  CHECK(pInf->m_nOffset == 2048);
  CHECK(pInf->m_nSize == 2048);
  const CAssetFile *pAdded = FileWith(e, "name|newone.txd");
  REQUIRE(pAdded);
  CHECK(pAdded->m_Path.filename() == "rosa_a.img");
  CHECK(pAdded->m_nOffset == 2 * 2048);
  const CAssetFile *pBmx = FileWith(e, "name|bmx.dff");
  REQUIRE(pBmx);
  CHECK_FALSE(pBmx->m_bInArchive);
  CHECK(pBmx->m_nSize == 5);
  const CAssetFile *pCoach = FileWith(e, "player.img|coach.dff");
  REQUIRE(pCoach);
  CHECK(pCoach->m_Kind == ASSET_ARCHIVE);
  CHECK(pCoach->m_bInArchive);
  CHECK_FALSE(FileWith(e, "name|notes.txt")); // not a visual entry
  CHECK(e.m_nArchiveShadowed == 2); // rosa_a's infernus.txd, gta3.img's bmx.dff
  // spec 009: .ide files are data files by name; the loader lines are kept
  const CAssetFile *pTxdp = FileWith(e, "name|txdp.ide");
  REQUIRE(pTxdp);
  CHECK(pTxdp->m_Kind == ASSET_DATA);
  REQUIRE(FileWith(e, "name|other.ide"));
  CHECK(e.m_IdeLines == std::vector<std::string>{"txdp.ide"});
  CHECK(HasProblem(e, "broken.img", "archive-unreadable"));
  CHECK(e.m_Problems.size() == 1);
}

// A real modloader folder, when GTASAMF_REAL_MODLOADER_DIR names one
// (quickstart R8's offline check): what discovery makes of it, and how long it
// takes. Skipped otherwise.
TEST_CASE("packs: a real modloader folder (GTASAMF_REAL_MODLOADER_DIR)") {
  const char *pDir = std::getenv("GTASAMF_REAL_MODLOADER_DIR");
  if (!pDir || !*pDir)
    return;
  const auto t0 = std::chrono::steady_clock::now();
  std::vector<CEntry> found = Discover({}, {}, pDir);
  std::vector<CListItem> order = MergeList({}, found);
  auto idx = BuildIndex(found, order);
  const double ms = std::chrono::duration<double, std::milli>(
                        std::chrono::steady_clock::now() - t0)
                        .count();
  MESSAGE("discovered and indexed in " << ms << " ms; " << idx->m_Files.size()
                                       << " keys");
  for (size_t i = 0; i < found.size(); ++i) {
    const CEntry &e = found[i];
    size_t named = 0, archive = 0, sounds = 0, ides = 0, inImg = 0;
    for (const CAssetFile &f : e.m_Files) {
      named += f.m_Kind == ASSET_NAMED;
      archive += f.m_Kind == ASSET_ARCHIVE;
      sounds += f.m_Kind == ASSET_SOUND || f.m_Kind == ASSET_TRACK;
      ides += f.m_Kind == ASSET_DATA;
      inImg += f.m_bInArchive;
    }
    MESSAGE(e.m_Id << ": priority=" << e.m_nModloaderPriority << " on="
                   << order[i].m_bEnabled << " files=" << e.m_Files.size()
                   << " named=" << named << " player.img=" << archive
                   << " audio=" << sounds << " ide=" << ides
                   << " in_archives=" << inImg << " archives=" << e.m_nArchives
                   << " shadowed_in_archives=" << e.m_nArchiveShadowed
                   << " not_served=" << e.m_nNotServed
                   << " problems=" << e.m_Problems.size());
    for (size_t p = 0; p < e.m_Problems.size() && p < 10; ++p)
      MESSAGE("  " << e.m_Problems[p].m_File << ": "
                   << e.m_Problems[p].m_Problem);
  }
  for (size_t c = 0; c < idx->m_Conflicts.size() && c < 5; ++c)
    MESSAGE("conflict " << idx->m_Conflicts[c].m_Key);
  MESSAGE(idx->m_Conflicts.size() << " keys in more than one entry");
}

TEST_CASE("packs: file names outside the ANSI code page don't stop discovery "
          "(kept as UTF-8)") {
  // U+251C U+00BA: what Windows tar made of "licença" on the laptop; no
  // Windows-1252 spelling, so path::string() threw there and the core failed to
  // start (2026-12-30)
  const std::string odd = "\xE2\x94\x9C\xC2\xBA";
  CScratch s;
  auto put = [&](const std::string &relUtf8) {
    const std::filesystem::path p = s.m_Root / FromUtf8(relUtf8);
    std::filesystem::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << "x";
  };
  put("modloader/m" + odd + "/acordo de licen" + odd + "a.txt");
  put("modloader/m" + odd + "/tex" + odd + ".txd");
  put("p/pack" + odd + "/hud.txd");
  std::vector<CEntry> found;
  CHECK_NOTHROW(found = Discover(s.m_Root / "p", {}, s.m_Root / "modloader"));
  REQUIRE(found.size() == 2);
  CHECK(found[0].m_Id == "pack" + odd);
  CHECK(found[1].m_Id == "modloader:m" + odd);
  CHECK(FileWith(found[1], "name|tex" + odd + ".txd"));
  CHECK(found[1].m_nNotServed == 1);
  CHECK(Utf8(FromUtf8("a/" + odd)) == "a/" + odd);
}
