// 003 T006: the symbol table and its lookup (core/common/symbol_table), per data-model.md and
// contracts/symbol-lookup.md.
#include "doctest.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <variant>

#include "common/symbol_table.h"

using namespace gtasamf;

namespace {

const char* kShaHex = "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";

Sha256Digest digest(const char* hex)
{
    Sha256Digest d{};
    for (int i = 0; i < 32; ++i) {
        unsigned v = 0;
        std::sscanf(hex + 2 * i, "%2x", &v);
        d[i] = static_cast<std::uint8_t>(v);
    }
    return d;
}

const Sha256Digest kSha = digest(kShaHex);
// Retail 1.0's image: the fixture's last symbol is rwFPUCtrl at 0x00caf000.
const ImageRange kImage{0x400000, 0x8b0000};

std::string read_fixture()
{
    std::ifstream f(GTASAMF_SYMBOLS_FIXTURE, std::ios::binary);
    REQUIRE(f.good());
    std::ostringstream s;
    s << f.rdbuf();
    return s.str();
}

SymbolsFile parse(const std::string& text)
{
    auto r = parse_symbols_file(text);
    REQUIRE(std::holds_alternative<SymbolsFile>(r));
    return std::get<SymbolsFile>(r);
}

std::string file(const char* placement, const char* base, const std::string& lines)
{
    return std::string("# t.exe i386 PE, base ") + base + ", " + placement + ", sha256 " + kShaHex +
           "\n" + lines;
}

} // namespace

TEST_CASE("the fixture loads, with its counts")
{
    std::string text = read_fixture();
    SymbolTable t = SymbolTable::build(parse(text), kImage, kSha);
    REQUIRE(t.loaded());
    CHECK(t.symbol_count() == 350);
    CHECK(t.ambiguous_count() == 4); // half, INF, DblMax, ?SetCompAlphaCB@@...
    CHECK(t.revision() == "ea41f44e753c5fc22fce41bf5ec6ef0f038582de");
    CHECK(t.build_line().rfind("gta_sa.exe i386 PE, base 0x400000, fixed, sha256 ", 0) == 0);

    LookupResult r = t.lookup("?ms_lodDistScale@CRenderer@@1MA");
    CHECK(r.status == LookupStatus::Found);
    CHECK(r.address == 0x8cd800);
    CHECK(t.lookup("?gfFireFrequencyVariations@@3PAMA").address == 0x8ae598);
    CHECK(t.lookup("?ms_iAcquaintanceScanPeriod@CPedAcquaintanceScanner@@2HA").address == 0x8d2358);
    CHECK(t.lookup("MD5Init").address == 0x401000);
    CHECK(t.lookup("rwFPUCtrl").address == 0xcaf000);
    CHECK(t.lookup("INF").status == LookupStatus::Ambiguous);
    CHECK(t.lookup("half").status == LookupStatus::Ambiguous);
    CHECK(t.lookup("NoSuchSymbol").status == LookupStatus::Missing);
}

TEST_CASE("lookup: byte-exact, ambiguity, duplicates, several names at one address")
{
    std::string text = file("fixed", "0x400000",
                            "00401000 Alpha\n"
                            "00401000 Alpha\n"           // identical line: one symbol
                            "00401000 AlphaAlias\n"      // another name at the same address
                            "00402000 Twice\n"
                            "00403000 Twice\n"           // same name, other address: ambiguous
                            "00404000 Twice\n"
                            "00405000 caf\xC3\xA9\n");
    SymbolTable t = SymbolTable::build(parse(text), kImage, kSha);
    REQUIRE(t.loaded());
    CHECK(t.symbol_count() == 6);
    CHECK(t.ambiguous_count() == 1);

    CHECK(t.lookup("Alpha").status == LookupStatus::Found);
    CHECK(t.lookup("AlphaAlias").address == 0x401000);
    LookupResult amb = t.lookup("Twice");
    CHECK(amb.status == LookupStatus::Ambiguous);
    CHECK(amb.address == 0);
    CHECK(t.lookup("alpha").status == LookupStatus::Missing);   // case-sensitive
    CHECK(t.lookup("Alpha ").status == LookupStatus::Missing);  // no trimming
    CHECK(t.lookup("Alph").status == LookupStatus::Missing);
    CHECK(t.lookup("").status == LookupStatus::Missing);
    CHECK(t.lookup("caf\xC3\xA9").address == 0x405000);
}

TEST_CASE("fixed and relocatable addresses")
{
    SymbolTable f = SymbolTable::build(parse(file("fixed", "0x400000", "00401000 A\n")), kImage, kSha);
    CHECK(f.lookup("A").address == 0x401000);

    // relocatable: moved by (actual base - the build line's base)
    ImageRange moved{0x10000000, 0x100000};
    SymbolTable r =
        SymbolTable::build(parse(file("relocatable", "0x400000", "00401000 A\n")), moved, kSha);
    REQUIRE(r.loaded());
    CHECK(r.lookup("A").address == 0x10001000);

    // relocatable, loaded below its base
    ImageRange below{0x300000, 0x100000};
    SymbolTable b =
        SymbolTable::build(parse(file("relocatable", "0x400000", "00401000 A\n")), below, kSha);
    CHECK(b.lookup("A").address == 0x301000);

    // a fixed file is never moved, so it's out of range where the image isn't at its base
    SymbolTable n = SymbolTable::build(parse(file("fixed", "0x400000", "00401000 A\n")), moved, kSha);
    CHECK_FALSE(n.loaded());
    CHECK(n.reason() == SymbolsReason::Damaged);
}

TEST_CASE("an address outside the image is damaged, with its line")
{
    ImageRange small{0x400000, 0x2000};
    std::string text = file("fixed", "0x400000",
                            "00400000 First\n"
                            "00401fff Last\n"
                            "\n"
                            "00402000 Past\n");
    SymbolTable t = SymbolTable::build(parse(text), small, kSha);
    CHECK_FALSE(t.loaded());
    CHECK(t.reason() == SymbolsReason::Damaged);
    CHECK(t.line() == 5);
    CHECK(t.detail() == "address outside the image");
    CHECK(t.lookup("First").status == LookupStatus::Unavailable);

    SymbolTable below = SymbolTable::build(parse(file("fixed", "0x400000", "003fffff Before\n")),
                                           small, kSha);
    CHECK(below.reason() == SymbolsReason::Damaged);
    CHECK(below.line() == 2);
}

TEST_CASE("a build line for another exe is a mismatch, with both hashes")
{
    Sha256Digest other = kSha;
    other[0] ^= 0xff;
    SymbolTable t = SymbolTable::build(parse(file("fixed", "0x400000", "00401000 A\n")), kImage, other);
    CHECK_FALSE(t.loaded());
    CHECK(t.reason() == SymbolsReason::Mismatch);
    CHECK(to_hex(t.file_sha256()) == kShaHex);
    CHECK(t.exe_sha256() == other);
    CHECK(t.lookup("A").status == LookupStatus::Unavailable);
}

TEST_CASE("unavailable tables and release()")
{
    SymbolTable none;
    CHECK(none.lookup("A").status == LookupStatus::Unavailable);
    CHECK(none.reason() == SymbolsReason::NotLoaded);

    SymbolTable m = SymbolTable::unavailable(SymbolsReason::Missing);
    CHECK(m.lookup("A").status == LookupStatus::Unavailable);
    CHECK(std::string(to_string(m.reason())) == "missing");

    SymbolTable t = SymbolTable::build(parse(file("fixed", "0x400000", "00401000 A\n")), kImage, kSha);
    REQUIRE(t.lookup("A").status == LookupStatus::Found);
    t.release();
    CHECK(t.lookup("A").status == LookupStatus::Unavailable);
    CHECK(t.symbol_count() == 0);
}

TEST_CASE("memory: 35,000 symbols stay within 4 MiB (research R6)")
{
    std::string lines;
    char buf[96];
    for (int i = 0; i < 35000; ++i) {
        // decorated names of a typical length (~40 bytes)
        std::snprintf(buf, sizeof(buf), "%08x ?Function%05d@CSomeGameClass@@QAEXPAX@Z\n",
                      0x401000 + i * 16, i);
        lines += buf;
    }
    SymbolTable t = SymbolTable::build(parse(file("fixed", "0x400000", lines)), kImage, kSha);
    REQUIRE(t.loaded());
    CHECK(t.symbol_count() == 35000);
    CHECK(t.memory_bytes() <= 4u * 1024u * 1024u);
}

TEST_CASE("keys: found by key or decorated name; GTASAMF_SYMBOL tries the key first")
{
    std::string text = file("fixed", "0x400000",
                            "00401000 ?ms_files@CStreaming@@0PAUCStreamingFile@@A\tkey:CStreaming::ms_files\n"
                            "00402000 ?Initialise@CGame@@SA_NPBD@Z\tpublic: static bool __cdecl x\tkey:CGame::Initialise(char const*)\n"
                            "00403000 ?Old@@YAXXZ\n");
    SymbolTable t = SymbolTable::build(parse(text), kImage, kSha);
    REQUIRE(t.loaded());
    CHECK(t.lookup("CStreaming::ms_files").address == 0x401000);
    CHECK(t.lookup("?ms_files@CStreaming@@0PAUCStreamingFile@@A").address == 0x401000);
    CHECK(t.lookup("CGame::Initialise(char const*)").address == 0x402000);
    // the decomp made ms_files public: the decorated name in code is stale, the key still finds it
    CHECK(t.lookup(GTASAMF_SYMBOL("CStreaming::ms_files", "?ms_files@CStreaming@@2PAUCStreamingFile@@A")).address ==
          0x401000);
    // a file without keys: the decorated name finds it
    CHECK(t.lookup(GTASAMF_SYMBOL("Old()", "?Old@@YAXXZ")).address == 0x403000);
    CHECK(t.lookup(GTASAMF_SYMBOL("Nope()", "?Nope@@YAXXZ")).status == LookupStatus::Missing);
    CHECK(symbol_display(GTASAMF_SYMBOL("CStreaming::ms_files", "?x")) == "CStreaming::ms_files");
    CHECK(symbol_display("plain") == "plain");
}
