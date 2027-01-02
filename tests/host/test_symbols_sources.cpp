// 010 T007: the soft-fallback decision between the game manifest and the
// legacy symbols file (core/common/symbols_sources.h, spec 010 FR-005).
#include "doctest.h"

#include <cstdio>
#include <string>

#include "common/symbols_sources.h"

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

// A loaded table (one symbol, Alpha at 0x401000).
CSymbolTable LoadedTable() {
  const std::string text =
      std::string("# t.exe i386 PE, base 0x400000, fixed, sha256 ") + kShaHex +
      "\n00401000 Alpha\n";
  auto r = ParseSymbolsFile(text);
  REQUIRE(std::holds_alternative<CSymbolsFile>(r));
  CSymbolTable t =
      CSymbolTable::Build(std::get<CSymbolsFile>(r),
                          CImageRange{0x400000, 0x8b0000}, Digest(kShaHex));
  REQUIRE(t.Loaded());
  return t;
}

// A load result for the file at `path`: loaded, or unavailable with `reason`.
CSymbolsLoad Load(const char *pPath, bool bLoaded,
                  eSymbolsReason reason = SYMBOLS_NOT_LOADED) {
  CSymbolsLoad l;
  l.m_bApplicable = true;
  l.m_Path = pPath;
  l.m_Table =
      bLoaded ? LoadedTable() : CSymbolTable::Unavailable(reason, "detail", 7);
  return l;
}

const char *kModding = "C:\\game\\gta_sa.modding.txt";
const char *kLegacy = "C:\\game\\gta_sa.symbols.txt";

} // namespace

TEST_CASE("a clean manifest wins, whatever the legacy file did") {
  CSymbolsLoad r = SelectSymbolsLoad(Load(kModding, true), Load(kLegacy, true));
  CHECK(r.m_Path == kModding);
  CHECK(r.m_Table.Loaded());
  CHECK(r.m_Table.Lookup("Alpha").m_nAddress == 0x401000);

  r = SelectSymbolsLoad(Load(kModding, true),
                        Load(kLegacy, false, SYMBOLS_DAMAGED));
  CHECK(r.m_Path == kModding);
  CHECK(r.m_Table.Loaded());
}

TEST_CASE("a failed manifest falls back to a clean legacy file") {
  for (eSymbolsReason reason : {SYMBOLS_MISSING, SYMBOLS_UNREADABLE,
                                SYMBOLS_DAMAGED, SYMBOLS_MISMATCH}) {
    CSymbolsLoad r =
        SelectSymbolsLoad(Load(kModding, false, reason), Load(kLegacy, true));
    CHECK(r.m_Path == kLegacy);
    CHECK(r.m_Table.Loaded());
    CHECK(r.m_Table.Lookup("Alpha").m_nAddress == 0x401000);
  }
}

TEST_CASE("neither loads: the story of the preferred file that exists") {
  SUBCASE("a damaged manifest and no legacy file: the manifest's damage") {
    CSymbolsLoad r = SelectSymbolsLoad(Load(kModding, false, SYMBOLS_DAMAGED),
                                       Load(kLegacy, false, SYMBOLS_MISSING));
    CHECK(r.m_Path == kModding);
    CHECK(r.m_Table.Reason() == SYMBOLS_DAMAGED);
    CHECK(r.m_Table.Line() == 7);
  }
  SUBCASE("no manifest and a damaged legacy file: the legacy file's damage") {
    CSymbolsLoad r = SelectSymbolsLoad(Load(kModding, false, SYMBOLS_MISSING),
                                       Load(kLegacy, false, SYMBOLS_DAMAGED));
    CHECK(r.m_Path == kLegacy);
    CHECK(r.m_Table.Reason() == SYMBOLS_DAMAGED);
  }
  SUBCASE("a mismatched manifest and a damaged legacy file: the manifest's") {
    CSymbolsLoad r = SelectSymbolsLoad(Load(kModding, false, SYMBOLS_MISMATCH),
                                       Load(kLegacy, false, SYMBOLS_DAMAGED));
    CHECK(r.m_Path == kModding);
    CHECK(r.m_Table.Reason() == SYMBOLS_MISMATCH);
  }
  SUBCASE("both damaged: the manifest's, as the preferred source") {
    CSymbolsLoad r = SelectSymbolsLoad(Load(kModding, false, SYMBOLS_DAMAGED),
                                       Load(kLegacy, false, SYMBOLS_DAMAGED));
    CHECK(r.m_Path == kModding);
    CHECK(r.m_Table.Reason() == SYMBOLS_DAMAGED);
  }
  SUBCASE("neither file: missing, with the manifest's path") {
    CSymbolsLoad r = SelectSymbolsLoad(Load(kModding, false, SYMBOLS_MISSING),
                                       Load(kLegacy, false, SYMBOLS_MISSING));
    CHECK(r.m_Path == kModding);
    CHECK(r.m_Table.Reason() == SYMBOLS_MISSING);
  }
}
