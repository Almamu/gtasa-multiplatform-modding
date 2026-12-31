// 006 T011: gtasamf's files for mods (core/common/mods/storage): enabled
// states, settings, saved data, atomic writes.
#include "doctest.h"

#include <filesystem>
#include <fstream>
#include <random>
#include <string>

#include "common/mods/storage.h"

using namespace gtasamf::mods;
namespace fs = std::filesystem;

namespace {

struct CTempDir {
  fs::path m_Path;
  CTempDir() {
    std::random_device rd;
    m_Path =
        fs::temp_directory_path() / ("gtasamf-storage-" + std::to_string(rd()));
    fs::create_directories(m_Path);
  }
  ~CTempDir() {
    std::error_code ec;
    fs::remove_all(m_Path, ec);
  }
};

std::string Slurp(const fs::path &p) {
  std::ifstream in(p, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(in)), {});
}

void Spit(const fs::path &p, const std::string &s) {
  fs::create_directories(p.parent_path());
  std::ofstream(p, std::ios::binary) << s;
}

} // namespace

TEST_CASE("paths: mods.ini and mod-data/<id>/ under gtasamf's folder") {
  CStoragePaths p{"/game/mods", "/game/gtasamf"};
  CHECK(p.EnabledFile() == fs::path("/game/gtasamf/mods.ini"));
  CHECK(p.SettingsFile("my-mod") ==
        fs::path("/game/gtasamf/mod-data/my-mod/settings.ini"));
  CHECK(p.DataFile("my-mod") ==
        fs::path("/game/gtasamf/mod-data/my-mod/data.bin"));
}

TEST_CASE("atomic writes: the file is replaced whole, no temporary left") {
  CTempDir t;
  fs::path f = t.m_Path / "a" / "b.txt";
  REQUIRE(AtomicWrite(f, "one"));
  REQUIRE(AtomicWrite(f, "two"));
  CHECK(Slurp(f) == "two");
  CHECK_FALSE(fs::exists(f.string() + ".tmp"));
}

TEST_CASE("enabled states: read and written, unknown values ignored") {
  CTempDir t;
  fs::path f = t.m_Path / "gtasamf" / "mods.ini";
  CHECK(LoadEnabled(f).empty());
  REQUIRE(SaveEnabled(f, {{"a-mod", true}, {"b-mod", false}}));
  auto m = LoadEnabled(f);
  CHECK(m.size() == 2);
  CHECK(m["a-mod"]);
  CHECK_FALSE(m["b-mod"]);
  Spit(f, "[mods]\nc-mod = maybe\nd-mod = disabled\n");
  m = LoadEnabled(f);
  CHECK(m.count("c-mod") == 0);
  CHECK(m.count("d-mod") == 1);
}

TEST_CASE("settings: names, value length, count, persistence") {
  CTempDir t;
  fs::path f = t.m_Path / "settings.ini";
  CSettings s;
  CHECK_FALSE(s.Load(f));
  CHECK(s.Set("Show.Tags", "1") == CSettings::SET_OK);
  CHECK(s.Set("bad name", "1") == CSettings::SET_BAD_NAME);
  CHECK(s.Set(std::string(65, 'a'), "1") == CSettings::SET_BAD_NAME);
  CHECK(s.Set("long", std::string(1025, 'x')) == CSettings::SET_TOO_LONG);
  CHECK(s.Set("max", std::string(1024, 'x')) == CSettings::SET_OK);
  CHECK(s.Set("multi", "a\nb=c") == CSettings::SET_OK); // escaped on disk
  CHECK(s.Dirty());
  REQUIRE(s.Save(f));
  CSettings r;
  REQUIRE(r.Load(f));
  CHECK(r.Get("Show.Tags") == "1");
  CHECK(r.Get("max")->size() == 1024);
  CHECK(r.Get("multi") == "a\nb=c");
  CHECK_FALSE(r.Get("missing"));

  CSettings many;
  for (int i = 0; i < 256; ++i)
    REQUIRE(many.Set("k" + std::to_string(i), "v") == CSettings::SET_OK);
  CHECK(many.Set("one_more", "v") == CSettings::SET_TOO_MANY);
  CHECK(many.Set("k5", "changed") ==
        CSettings::SET_OK); // replacing doesn't count
}

TEST_CASE("saved data: header, CRC, 1 MiB limit, damaged files put aside") {
  CTempDir t;
  fs::path f = t.m_Path / "data.bin";
  CHECK(ReadData(f, 100).m_Status == DATA_READ_MISSING);
  REQUIRE(WriteData(f, "progress"));
  std::string raw = Slurp(f);
  CHECK(raw.substr(0, 4) == "GSMD");
  auto r = ReadData(f, 100);
  CHECK(r.m_Status == DATA_READ_OK);
  CHECK(r.m_Bytes == "progress");

  CHECK(WriteData(f, std::string(MAX_SAVED_DATA, 'x')));
  CHECK_FALSE(WriteData(f, std::string(MAX_SAVED_DATA + 1, 'x')));

  WriteData(f, "progress");
  raw = Slurp(f);
  raw.back() ^= 0x01; // flip a payload bit: the CRC no longer matches
  Spit(f, raw);
  auto bad = ReadData(f, 1234);
  CHECK(bad.m_Status == DATA_READ_DAMAGED);
  CHECK(bad.m_Bytes.empty());
  REQUIRE(bad.m_Moved);
  CHECK(bad.m_Moved->filename() == "data.bin.bad-1234");
  CHECK(fs::exists(*bad.m_Moved));
  CHECK_FALSE(fs::exists(f));

  Spit(f, "XXXX");
  CHECK(ReadData(f, 1235).m_Status == DATA_READ_DAMAGED);
}

TEST_CASE("crc32: the standard polynomial") {
  CHECK(Crc32("123456789") == 0xCBF43926u);
  CHECK(Crc32("") == 0u);
}

TEST_CASE("storage: the state a version before kept in the user folder is "
          "copied into the game folder once (0.7.3)") {
  CTempDir t;
  const fs::path user = t.m_Path / "user/gtasamf", game = t.m_Path / "game";
  fs::create_directories(user / "mod-data/m1");
  std::ofstream(user / "mods.ini") << "[mods]\nm1 = disabled\n";
  std::ofstream(user / "resourcepacks.ini") << "old order\n";
  std::ofstream(user / "mod-data/m1/settings.ini") << "x = 1\n";
  fs::create_directories(game / "gtasamf");
  std::ofstream(game / "gtasamf/resourcepacks.ini") << "game's order\n";
  const CStoragePaths paths{game / "mods", game / "gtasamf"};
  CHECK(paths.AdoptState(user) == 2); // mods.ini and mod-data
  CHECK(LoadEnabled(paths.EnabledFile()).at("m1") == false);
  CHECK(fs::exists(paths.SettingsFile("m1")));
  std::ifstream order(game / "gtasamf/resourcepacks.ini");
  std::string line;
  std::getline(order, line);
  CHECK(line == "game's order");      // the game folder's own copy is kept
  CHECK(paths.AdoptState(user) == 0); // once
  CHECK(paths.AdoptState(game / "gtasamf") == 0); // the same folder: nothing
}

TEST_CASE("storage: a read-only state folder isn't writable") {
  CTempDir t;
  const CStoragePaths paths{t.m_Path / "mods", t.m_Path / "gtasamf"};
  CHECK(paths.StateWritable());
  fs::permissions(t.m_Path / "gtasamf",
                  fs::perms::owner_read | fs::perms::owner_exec);
  const bool root = std::ofstream(t.m_Path / "gtasamf" / "x").good();
  if (!root) // root writes anyway: nothing to check then
    CHECK_FALSE(paths.StateWritable());
  fs::permissions(t.m_Path / "gtasamf", fs::perms::owner_all);
}
