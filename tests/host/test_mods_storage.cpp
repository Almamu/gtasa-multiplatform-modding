// 006 T011: gtasamf's files for mods (core/common/mods/storage): enabled states, settings, saved
// data, atomic writes.
#include "doctest.h"

#include <filesystem>
#include <fstream>
#include <random>
#include <string>

#include "common/mods/storage.h"

using namespace gtasamf::mods;
namespace fs = std::filesystem;

namespace {

struct TempDir {
    fs::path path;
    TempDir()
    {
        std::random_device rd;
        path = fs::temp_directory_path() / ("gtasamf-storage-" + std::to_string(rd()));
        fs::create_directories(path);
    }
    ~TempDir()
    {
        std::error_code ec;
        fs::remove_all(path, ec);
    }
};

std::string slurp(const fs::path& p)
{
    std::ifstream in(p, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)), {});
}

void spit(const fs::path& p, const std::string& s)
{
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << s;
}

} // namespace

TEST_CASE("paths: mods.ini and mod-data/<id>/ under gtasamf's folder")
{
    StoragePaths p{"/game/mods", "/game/gtasamf"};
    CHECK(p.enabled_file() == fs::path("/game/gtasamf/mods.ini"));
    CHECK(p.settings_file("my-mod") == fs::path("/game/gtasamf/mod-data/my-mod/settings.ini"));
    CHECK(p.data_file("my-mod") == fs::path("/game/gtasamf/mod-data/my-mod/data.bin"));
}

TEST_CASE("atomic writes: the file is replaced whole, no temporary left")
{
    TempDir t;
    fs::path f = t.path / "a" / "b.txt";
    REQUIRE(atomic_write(f, "one"));
    REQUIRE(atomic_write(f, "two"));
    CHECK(slurp(f) == "two");
    CHECK_FALSE(fs::exists(f.string() + ".tmp"));
}

TEST_CASE("enabled states: read and written, unknown values ignored")
{
    TempDir t;
    fs::path f = t.path / "gtasamf" / "mods.ini";
    CHECK(load_enabled(f).empty());
    REQUIRE(save_enabled(f, {{"a-mod", true}, {"b-mod", false}}));
    auto m = load_enabled(f);
    CHECK(m.size() == 2);
    CHECK(m["a-mod"]);
    CHECK_FALSE(m["b-mod"]);
    spit(f, "[mods]\nc-mod = maybe\nd-mod = disabled\n");
    m = load_enabled(f);
    CHECK(m.count("c-mod") == 0);
    CHECK(m.count("d-mod") == 1);
}

TEST_CASE("settings: names, value length, count, persistence")
{
    TempDir t;
    fs::path f = t.path / "settings.ini";
    Settings s;
    CHECK_FALSE(s.load(f));
    CHECK(s.set("Show.Tags", "1") == Settings::Set::Ok);
    CHECK(s.set("bad name", "1") == Settings::Set::BadName);
    CHECK(s.set(std::string(65, 'a'), "1") == Settings::Set::BadName);
    CHECK(s.set("long", std::string(1025, 'x')) == Settings::Set::TooLong);
    CHECK(s.set("max", std::string(1024, 'x')) == Settings::Set::Ok);
    CHECK(s.set("multi", "a\nb=c") == Settings::Set::Ok); // escaped on disk
    CHECK(s.dirty());
    REQUIRE(s.save(f));
    Settings r;
    REQUIRE(r.load(f));
    CHECK(r.get("Show.Tags") == "1");
    CHECK(r.get("max")->size() == 1024);
    CHECK(r.get("multi") == "a\nb=c");
    CHECK_FALSE(r.get("missing"));

    Settings many;
    for (int i = 0; i < 256; ++i) REQUIRE(many.set("k" + std::to_string(i), "v") == Settings::Set::Ok);
    CHECK(many.set("one_more", "v") == Settings::Set::TooMany);
    CHECK(many.set("k5", "changed") == Settings::Set::Ok); // replacing doesn't count
}

TEST_CASE("saved data: header, CRC, 1 MiB limit, damaged files put aside")
{
    TempDir t;
    fs::path f = t.path / "data.bin";
    CHECK(read_data(f, 100).status == DataRead::Missing);
    REQUIRE(write_data(f, "progress"));
    std::string raw = slurp(f);
    CHECK(raw.substr(0, 4) == "GSMD");
    auto r = read_data(f, 100);
    CHECK(r.status == DataRead::Ok);
    CHECK(r.bytes == "progress");

    CHECK(write_data(f, std::string(kMaxSavedData, 'x')));
    CHECK_FALSE(write_data(f, std::string(kMaxSavedData + 1, 'x')));

    write_data(f, "progress");
    raw = slurp(f);
    raw.back() ^= 0x01; // flip a payload bit: the CRC no longer matches
    spit(f, raw);
    auto bad = read_data(f, 1234);
    CHECK(bad.status == DataRead::Damaged);
    CHECK(bad.bytes.empty());
    REQUIRE(bad.moved);
    CHECK(bad.moved->filename() == "data.bin.bad-1234");
    CHECK(fs::exists(*bad.moved));
    CHECK_FALSE(fs::exists(f));

    spit(f, "XXXX");
    CHECK(read_data(f, 1235).status == DataRead::Damaged);
}

TEST_CASE("crc32: the standard polynomial")
{
    CHECK(crc32("123456789") == 0xCBF43926u);
    CHECK(crc32("") == 0u);
}
