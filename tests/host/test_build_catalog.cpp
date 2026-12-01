// T026: build classification against a fixture catalog, plus the built-in PC catalog.
#include "doctest.h"

#include <fstream>
#include <sstream>
#include <string>

#include "common/build_catalog.h"

using namespace gtasamf;

namespace {

std::string read_file(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

Sha256Digest digest_of(char hex_digit)
{
    int v = hex_digit - '0';
    Sha256Digest d;
    d.fill(static_cast<std::uint8_t>(v * 16 + v));
    return d;
}

} // namespace

TEST_CASE("classify against the fixture catalog")
{
    ParsedCatalog cat = parse_catalog_tsv(read_file(GTASAMF_TEST_DATA_DIR "/test_catalog.tsv"));
    REQUIRE_MESSAGE(cat.ok, cat.error);
    REQUIRE(cat.entries.size() == 2);

    BuildMatch supported = classify(digest_of('1'), Platform::PcWin32X86, cat.entries);
    CHECK(supported.kind == BuildMatch::Supported);
    REQUIRE(supported.entry);
    CHECK(std::string(supported.entry->name) == "Test Supported");

    BuildMatch unsupported = classify(digest_of('2'), Platform::PcWin32X86, cat.entries);
    CHECK(unsupported.kind == BuildMatch::Unsupported);
    REQUIRE(unsupported.entry);
    CHECK(std::string(unsupported.entry->name) == "Test Unsupported");

    BuildMatch unknown = classify(digest_of('3'), Platform::PcWin32X86, cat.entries);
    CHECK(unknown.kind == BuildMatch::Unknown);
    CHECK(unknown.entry == nullptr);
}

TEST_CASE("a matching hash on another platform is unknown")
{
    // Only one platform exists today: model "another platform" with a catalog row whose
    // platform differs from the one asked for by flipping the enum value.
    ParsedCatalog cat = parse_catalog_tsv(read_file(GTASAMF_TEST_DATA_DIR "/test_catalog.tsv"));
    REQUIRE(cat.ok);
    cat.entries[0].platform = static_cast<Platform>(1);
    CHECK(classify(digest_of('1'), Platform::PcWin32X86, cat.entries).kind == BuildMatch::Unknown);
}

TEST_CASE("parser rejects the same malformed catalogs as the generator")
{
    for (const char* bad : {"bad_hash", "bad_dup", "bad_class", "bad_platform", "bad_columns"}) {
        ParsedCatalog cat =
            parse_catalog_tsv(read_file(std::string(GTASAMF_TEST_DATA_DIR "/") + bad + ".tsv"));
        CHECK_MESSAGE(!cat.ok, bad);
    }
}

TEST_CASE("built-in PC catalog supports the gtasa-pc-matching compact exe")
{
    Sha256Digest compact{};
    const char* hex = "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";
    for (int i = 0; i < 32; ++i)
        compact[i] = static_cast<std::uint8_t>(std::stoi(std::string(hex + 2 * i, 2), nullptr, 16));
    BuildMatch m = classify(compact, Platform::PcWin32X86, builtin_catalog());
    CHECK(m.kind == BuildMatch::Supported);
    REQUIRE(m.entry);
    CHECK(std::string(m.entry->name) == "PC 1.0 US (compact)");
    CHECK(std::string(to_string(m.kind)) == "supported");
    CHECK(std::string(to_string(Platform::PcWin32X86)) == "pc-win32-x86");
}
