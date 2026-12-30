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
