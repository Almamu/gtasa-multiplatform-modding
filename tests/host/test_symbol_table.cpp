// 003 T006: the symbol table and its lookup (core/common/symbol_table), per
// data-model.md and contracts/symbol-lookup.md.
#include "doctest.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <variant>

#include "common/symbol_table.h"

using namespace gtasamf;

namespace {

const char *kShaHex =
    "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";

Sha256Digest Digest(const char *pHex) {
  Sha256Digest d{};
  for (int i = 0; i < 32; ++i) {
    unsigned v = 0;
    std::sscanf(pHex + 2 * i, "%2x", &v);
    d[i] = static_cast<uint8_t>(v);
  }
  return d;
}

const Sha256Digest SHA = Digest(kShaHex);
// Retail 1.0's image: the fixture's last symbol is rwFPUCtrl at 0x00caf000.
const CImageRange IMAGE{0x400000, 0x8b0000};

std::string ReadFixture() {
  std::ifstream f(GTASAMF_SYMBOLS_FIXTURE, std::ios::binary);
  REQUIRE(f.good());
  std::ostringstream s;
  s << f.rdbuf();
  return s.str();
}

CSymbolsFile Parse(const std::string &text) {
  auto r = ParseSymbolsFile(text);
  REQUIRE(std::holds_alternative<CSymbolsFile>(r));
  return std::get<CSymbolsFile>(r);
}

std::string File(const char *pPlacement, const char *pBase,
                 const std::string &lines) {
  return std::string("# t.exe i386 PE, base ") + pBase + ", " + pPlacement +
         ", sha256 " + kShaHex + "\n" + lines;
}

} // namespace

TEST_CASE("the fixture loads, with its counts") {
  std::string text = ReadFixture();
  CSymbolTable t = CSymbolTable::Build(Parse(text), IMAGE, SHA);
  REQUIRE(t.Loaded());
  CHECK(t.SymbolCount() == 350);
  CHECK(t.AmbiguousCount() == 4); // half, INF, DblMax, ?SetCompAlphaCB@@...
  CHECK(t.Revision() == "ea41f44e753c5fc22fce41bf5ec6ef0f038582de");
  CHECK(t.BuildLine().rfind("gta_sa.exe i386 PE, base 0x400000, fixed, sha256 ",
                            0) == 0);

  CLookupResult r = t.Lookup("?ms_lodDistScale@CRenderer@@1MA");
  CHECK(r.m_Status == LOOKUP_FOUND);
  CHECK(r.m_nAddress == 0x8cd800);
  CHECK(t.Lookup("?gfFireFrequencyVariations@@3PAMA").m_nAddress == 0x8ae598);
  CHECK(t.Lookup("?ms_iAcquaintanceScanPeriod@CPedAcquaintanceScanner@@2HA")
            .m_nAddress == 0x8d2358);
  CHECK(t.Lookup("MD5Init").m_nAddress == 0x401000);
  CHECK(t.Lookup("rwFPUCtrl").m_nAddress == 0xcaf000);
  CHECK(t.Lookup("INF").m_Status == LOOKUP_AMBIGUOUS);
  CHECK(t.Lookup("half").m_Status == LOOKUP_AMBIGUOUS);
  CHECK(t.Lookup("NoSuchSymbol").m_Status == LOOKUP_MISSING);
}

TEST_CASE(
    "lookup: byte-exact, ambiguity, duplicates, several names at one address") {
  std::string text =
      File("fixed", "0x400000",
           "00401000 Alpha\n"
           "00401000 Alpha\n"      // identical line: one symbol
           "00401000 AlphaAlias\n" // another name at the same address
           "00402000 Twice\n"
           "00403000 Twice\n" // same name, other address: ambiguous
           "00404000 Twice\n"
           "00405000 caf\xC3\xA9\n");
  CSymbolTable t = CSymbolTable::Build(Parse(text), IMAGE, SHA);
  REQUIRE(t.Loaded());
  CHECK(t.SymbolCount() == 6);
  CHECK(t.AmbiguousCount() == 1);

  CHECK(t.Lookup("Alpha").m_Status == LOOKUP_FOUND);
  CHECK(t.Lookup("AlphaAlias").m_nAddress == 0x401000);
  CLookupResult amb = t.Lookup("Twice");
  CHECK(amb.m_Status == LOOKUP_AMBIGUOUS);
  CHECK(amb.m_nAddress == 0);
  CHECK(t.Lookup("alpha").m_Status == LOOKUP_MISSING);  // case-sensitive
  CHECK(t.Lookup("Alpha ").m_Status == LOOKUP_MISSING); // no trimming
  CHECK(t.Lookup("Alph").m_Status == LOOKUP_MISSING);
  CHECK(t.Lookup("").m_Status == LOOKUP_MISSING);
  CHECK(t.Lookup("caf\xC3\xA9").m_nAddress == 0x405000);
}

TEST_CASE("fixed and relocatable addresses") {
  CSymbolTable f = CSymbolTable::Build(
      Parse(File("fixed", "0x400000", "00401000 A\n")), IMAGE, SHA);
  CHECK(f.Lookup("A").m_nAddress == 0x401000);

  // relocatable: moved by (actual base - the build line's base)
  CImageRange moved{0x10000000, 0x100000};
  CSymbolTable r = CSymbolTable::Build(
      Parse(File("relocatable", "0x400000", "00401000 A\n")), moved, SHA);
  REQUIRE(r.Loaded());
  CHECK(r.Lookup("A").m_nAddress == 0x10001000);

  // relocatable, loaded below its base
  CImageRange below{0x300000, 0x100000};
  CSymbolTable b = CSymbolTable::Build(
      Parse(File("relocatable", "0x400000", "00401000 A\n")), below, SHA);
  CHECK(b.Lookup("A").m_nAddress == 0x301000);

  // a fixed file is never moved, so it's out of range where the image isn't at
  // its base
  CSymbolTable n = CSymbolTable::Build(
      Parse(File("fixed", "0x400000", "00401000 A\n")), moved, SHA);
  CHECK_FALSE(n.Loaded());
  CHECK(n.Reason() == SYMBOLS_DAMAGED);
}

TEST_CASE("an address outside the image is damaged, with its line") {
  CImageRange small{0x400000, 0x2000};
  std::string text = File("fixed", "0x400000",
                          "00400000 First\n"
                          "00401fff Last\n"
                          "\n"
                          "00402000 Past\n");
  CSymbolTable t = CSymbolTable::Build(Parse(text), small, SHA);
  CHECK_FALSE(t.Loaded());
  CHECK(t.Reason() == SYMBOLS_DAMAGED);
  CHECK(t.Line() == 5);
  CHECK(t.Detail() == "address outside the image");
  CHECK(t.Lookup("First").m_Status == LOOKUP_UNAVAILABLE);

  CSymbolTable below = CSymbolTable::Build(
      Parse(File("fixed", "0x400000", "003fffff Before\n")), small, SHA);
  CHECK(below.Reason() == SYMBOLS_DAMAGED);
  CHECK(below.Line() == 2);
}

TEST_CASE("a build line for another exe is a mismatch, with both hashes") {
  Sha256Digest other = SHA;
  other[0] ^= 0xff;
  CSymbolTable t = CSymbolTable::Build(
      Parse(File("fixed", "0x400000", "00401000 A\n")), IMAGE, other);
  CHECK_FALSE(t.Loaded());
  CHECK(t.Reason() == SYMBOLS_MISMATCH);
  CHECK(ToHex(t.FileSha256()) == kShaHex);
  CHECK(t.ExeSha256() == other);
  CHECK(t.Lookup("A").m_Status == LOOKUP_UNAVAILABLE);
}

TEST_CASE("unavailable tables and release()") {
  CSymbolTable none;
  CHECK(none.Lookup("A").m_Status == LOOKUP_UNAVAILABLE);
  CHECK(none.Reason() == SYMBOLS_NOT_LOADED);

  CSymbolTable m = CSymbolTable::Unavailable(SYMBOLS_MISSING);
  CHECK(m.Lookup("A").m_Status == LOOKUP_UNAVAILABLE);
  CHECK(std::string(ToString(m.Reason())) == "missing");

  CSymbolTable t = CSymbolTable::Build(
      Parse(File("fixed", "0x400000", "00401000 A\n")), IMAGE, SHA);
  REQUIRE(t.Lookup("A").m_Status == LOOKUP_FOUND);
  t.Release();
  CHECK(t.Lookup("A").m_Status == LOOKUP_UNAVAILABLE);
  CHECK(t.SymbolCount() == 0);
}

TEST_CASE("memory: 35,000 symbols stay within 4 MiB (research R6)") {
  std::string lines;
  char buf[96];
  for (int i = 0; i < 35000; ++i) {
    // decorated names of a typical length (~40 bytes)
    std::snprintf(buf, sizeof(buf),
                  "%08x ?Function%05d@CSomeGameClass@@QAEXPAX@Z\n",
                  0x401000 + i * 16, i);
    lines += buf;
  }
  CSymbolTable t =
      CSymbolTable::Build(Parse(File("fixed", "0x400000", lines)), IMAGE, SHA);
  REQUIRE(t.Loaded());
  CHECK(t.SymbolCount() == 35000);
  CHECK(t.MemoryBytes() <= 4u * 1024u * 1024u);
}

TEST_CASE("keys: found by key or decorated name; GTASAMF_SYMBOL tries the key "
          "first") {
  std::string text = File(
      "fixed", "0x400000",
      "00401000 "
      "?ms_files@CStreaming@@0PAUCStreamingFile@@A\tkey:CStreaming::ms_files\n"
      "00402000 ?Initialise@CGame@@SA_NPBD@Z\tpublic: static bool __cdecl "
      "x\tkey:CGame::Initialise(char const*)\n"
      "00403000 ?Old@@YAXXZ\n");
  CSymbolTable t = CSymbolTable::Build(Parse(text), IMAGE, SHA);
  REQUIRE(t.Loaded());
  CHECK(t.Lookup("CStreaming::ms_files").m_nAddress == 0x401000);
  CHECK(t.Lookup("?ms_files@CStreaming@@0PAUCStreamingFile@@A").m_nAddress ==
        0x401000);
  CHECK(t.Lookup("CGame::Initialise(char const*)").m_nAddress == 0x402000);
  // the decomp made ms_files public: the decorated name in code is stale, the
  // key still finds it
  CHECK(t.Lookup(GTASAMF_SYMBOL("CStreaming::ms_files",
                                "?ms_files@CStreaming@@2PAUCStreamingFile@@A"))
            .m_nAddress == 0x401000);
  // a file without keys: the decorated name finds it
  CHECK(t.Lookup(GTASAMF_SYMBOL("Old()", "?Old@@YAXXZ")).m_nAddress ==
        0x403000);
  CHECK(t.Lookup(GTASAMF_SYMBOL("Nope()", "?Nope@@YAXXZ")).m_Status ==
        LOOKUP_MISSING);
  CHECK(SymbolDisplay(GTASAMF_SYMBOL("CStreaming::ms_files", "?x")) ==
        "CStreaming::ms_files");
  CHECK(SymbolDisplay("plain") == "plain");
}

// ---- 010 T005: the table built from a game manifest ------------------------

namespace {

std::string ReadModdingFixture() {
  std::ifstream f(GTASAMF_MODDING_FIXTURE, std::ios::binary);
  REQUIRE(f.good());
  std::ostringstream s;
  s << f.rdbuf();
  return s.str();
}

CModdingManifest ParseModding(const std::string &text) {
  auto r = ParseModdingFile(text);
  REQUIRE(std::holds_alternative<CModdingManifest>(r));
  return std::get<CModdingManifest>(r);
}

// [manifest] keys 2-6, [abi] 7, its keys 8-9, [symbols] 10, first record 11.
std::string ModdingFile(const std::string &manifestKeys,
                        const std::string &abiKeys,
                        const std::string &records) {
  return "[manifest]\n" + manifestKeys + "[abi]\n" + abiKeys + "[symbols]\n" +
         records;
}

std::string StdManifestKeys() {
  return std::string("format_version=1\n") +
         "generator=\"test\"\n"
         "target_triple=\"i386-pc-windows-msvc\"\n"
         "build_id=\"" +
         kShaHex +
         "\"\n"
         "source_revision=\"rev1\"\n";
}

std::string StdAbiKeys() { return "relocatable=false\nimage_base=0x400000\n"; }

} // namespace

TEST_CASE("the manifest fixture loads, with its counts") {
  CSymbolTable t =
      CSymbolTable::Build(ParseModding(ReadModdingFixture()), IMAGE, SHA);
  REQUIRE(t.Loaded());
  CHECK(t.SymbolCount() == 480);
  CHECK(t.AmbiguousCount() == 7);
  CHECK(t.Revision() == "7e0046c968d25a32f5c5fb56305fc1db06096066-dirty");
  CHECK(t.BuildLine() == "gtasa-pc-matching i386-pc-windows-msvc");
  // fixed: the address is image_base + rva
  CHECK(t.Lookup("?FindPlayerPed@@YAPAVCPlayerPed@@H@Z").m_nAddress ==
        0x400000 + 0x16e210);
  CHECK(t.Lookup("?Players@CWorld@@2PAVCPlayerInfo@@A").m_nAddress ==
        0x400000 + 0x77cd98);
  CHECK(t.Lookup("$$$00001").m_Status == LOOKUP_AMBIGUOUS);
  CHECK(t.Lookup("?GetFXMatEnvTexture@@YAPAURwTexture@@PAURpMaterial@@@Z")
            .m_Status == LOOKUP_AMBIGUOUS);
  CHECK(t.Lookup("NoSuchSymbol").m_Status == LOOKUP_MISSING);
}

TEST_CASE("manifest: the build_id check, and RVA addressing") {
  const std::string records = "symbol rva=0x1000 name=\"Alpha\"\n";
  const CModdingManifest m =
      ParseModding(ModdingFile(StdManifestKeys(), StdAbiKeys(), records));

  SUBCASE("a build_id that isn't the running exe's is a mismatch") {
    const Sha256Digest other = Digest(
        "0000000000000000000000000000000000000000000000000000000000000000");
    CSymbolTable t = CSymbolTable::Build(m, IMAGE, other);
    CHECK(!t.Loaded());
    CHECK(t.Reason() == SYMBOLS_MISMATCH);
    CHECK(ToHex(t.FileSha256()) == kShaHex);
    CHECK(ToHex(t.ExeSha256()) == ToHex(other));
    // the identity is still logged
    CHECK(t.BuildLine() == "test i386-pc-windows-msvc");
    CHECK(t.Revision() == "rev1");
    CHECK(t.Lookup("Alpha").m_Status == LOOKUP_UNAVAILABLE);
  }
  SUBCASE("relocatable: the address is the actual base + rva") {
    const CModdingManifest rel = ParseModding(ModdingFile(
        StdManifestKeys(), "relocatable=true\nimage_base=0x400000\n", records));
    const CImageRange moved{0x500000, 0x8b0000};
    CSymbolTable t = CSymbolTable::Build(rel, moved, SHA);
    REQUIRE(t.Loaded());
    CHECK(t.Lookup("Alpha").m_nAddress == 0x501000);
  }
  SUBCASE("fixed: image_base + rva, checked against the running image") {
    // a fixed manifest whose image_base isn't the actual base lands outside
    // the image: damaged, with the record's line
    const CImageRange moved{0x500000, 0x8b0000};
    CSymbolTable t = CSymbolTable::Build(m, moved, SHA);
    CHECK(!t.Loaded());
    CHECK(t.Reason() == SYMBOLS_DAMAGED);
    CHECK(t.Line() == 11);
    CHECK(t.Detail() == "address outside the image");
  }
  SUBCASE("an rva outside the image is damaged, with the record's line") {
    const CModdingManifest far = ParseModding(ModdingFile(
        StdManifestKeys(), StdAbiKeys(), "symbol rva=0xffffff name=\"Far\"\n"));
    CSymbolTable t = CSymbolTable::Build(far, IMAGE, SHA);
    CHECK(!t.Loaded());
    CHECK(t.Reason() == SYMBOLS_DAMAGED);
    CHECK(t.Line() == 11);
  }
}

TEST_CASE("manifest: keys index the address, and GTASAMF_SYMBOL tries the key "
          "first") {
  const CModdingManifest m = ParseModding(ModdingFile(
      StdManifestKeys(), StdAbiKeys(),
      "symbol rva=0x1000 name=\"?Dec@@YAXXZ\" key=\"Stable::Name\"\n"
      "symbol rva=0x2000 name=\"?Other@@YAXXZ\" key=\"Stable::Name\"\n"
      "symbol rva=0x3000 name=\"?Plain@@YAXXZ\"\n"
      "symbol rva=0x4000 name=\"?Same@@YAXXZ\" key=\"?Same@@YAXXZ\"\n"));
  CSymbolTable t = CSymbolTable::Build(m, IMAGE, SHA);
  REQUIRE(t.Loaded());
  // the key at two RVAs is ambiguous, like a name
  CHECK(t.Lookup("Stable::Name").m_Status == LOOKUP_AMBIGUOUS);
  CHECK(t.Lookup("?Dec@@YAXXZ").m_nAddress == 0x401000);
  CHECK(t.Lookup("?Plain@@YAXXZ").m_nAddress == 0x403000);
  // a key equal to the name indexes once
  CHECK(t.SymbolCount() == 6);
  // GTASAMF_SYMBOL: the key first, the decorated name as the fallback
  CHECK(t.Lookup(GTASAMF_SYMBOL("Stable::Name", "?Dec@@YAXXZ")).m_Status ==
        LOOKUP_AMBIGUOUS);
  CHECK(t.Lookup(GTASAMF_SYMBOL("Nope()", "?Plain@@YAXXZ")).m_nAddress ==
        0x403000);
}

TEST_CASE("manifest: the logged identity comes from [manifest]") {
  const std::string records = "symbol rva=0x1000 name=\"Alpha\"\n";
  const std::string keys = StdManifestKeys();

  SUBCASE("generator and target_triple") {
    CSymbolTable t = CSymbolTable::Build(
        ParseModding(ModdingFile(keys, StdAbiKeys(), records)), IMAGE, SHA);
    CHECK(t.BuildLine() == "test i386-pc-windows-msvc");
    CHECK(t.Revision() == "rev1");
  }
  SUBCASE("only the generator") {
    std::string k = keys;
    k.erase(k.find("target_triple="),
            std::string("target_triple=\"i386-pc-windows-msvc\"\n").size());
    CSymbolTable t = CSymbolTable::Build(
        ParseModding(ModdingFile(k, StdAbiKeys(), records)), IMAGE, SHA);
    CHECK(t.BuildLine() == "test");
  }
  SUBCASE("neither: the format names itself") {
    std::string k = keys;
    k.erase(k.find("generator="), std::string("generator=\"test\"\n").size());
    k.erase(k.find("target_triple="),
            std::string("target_triple=\"i386-pc-windows-msvc\"\n").size());
    k.erase(k.find("source_revision="),
            std::string("source_revision=\"rev1\"\n").size());
    CSymbolTable t = CSymbolTable::Build(
        ParseModding(ModdingFile(k, StdAbiKeys(), records)), IMAGE, SHA);
    CHECK(t.BuildLine() == "modding format_version=1");
    CHECK(t.Revision().empty());
  }
}

TEST_CASE(
    "manifest: a C name keeps its COFF underscore, and GTASAMF_SYMBOL "
    "falls back to the raw linker spelling (pc_resources' RwStreamOpen)") {
  // spec 010: the legacy file strips the COFF leading underscore of C names,
  // the game manifest keeps the raw linker name. A lookup named for the legacy
  // spelling must still resolve from a manifest through the macro's fallback.
  const CModdingManifest m =
      ParseModding(ModdingFile(StdManifestKeys(), StdAbiKeys(),
                               "symbol rva=0x5000 name=\"_RwStreamOpen\"\n"
                               "symbol rva=0x6000 name=\"_fopen\"\n"));
  CSymbolTable t = CSymbolTable::Build(m, IMAGE, SHA);
  REQUIRE(t.Loaded());
  CHECK(t.Lookup("RwStreamOpen").m_Status == LOOKUP_MISSING);
  CHECK(t.Lookup(GTASAMF_SYMBOL("RwStreamOpen", "_RwStreamOpen")).m_nAddress ==
        0x405000);
  CHECK(t.Lookup(GTASAMF_SYMBOL("fopen", "_fopen")).m_nAddress == 0x406000);
  CHECK(SymbolDisplay(GTASAMF_SYMBOL("RwStreamOpen", "_RwStreamOpen")) ==
        "RwStreamOpen");
}
