// T026: build classification against a fixture catalog, plus the built-in PC
// catalog.
#include "doctest.h"

#include <fstream>
#include <sstream>
#include <string>

#include "common/build_catalog.h"

using namespace gtasamf;

namespace {

std::string ReadFile(const std::string &path) {
  std::ifstream in(path, std::ios::binary);
  std::ostringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

Sha256Digest DigestOf(char hexDigit) {
  int v = hexDigit - '0';
  Sha256Digest d;
  d.fill(static_cast<uint8_t>(v * 16 + v));
  return d;
}

} // namespace

TEST_CASE("classify against the fixture catalog") {
  CParsedCatalog cat =
      ParseCatalogTsv(ReadFile(GTASAMF_TEST_DATA_DIR "/test_catalog.tsv"));
  REQUIRE_MESSAGE(cat.m_bOk, cat.m_Error);
  REQUIRE(cat.m_Entries.size() == 2);

  CBuildMatch supported =
      Classify(DigestOf('1'), PLATFORM_PC_WIN32_X86, cat.m_Entries);
  CHECK(supported.m_Kind == CBuildMatch::MATCH_SUPPORTED);
  REQUIRE(supported.m_pEntry);
  CHECK(std::string(supported.m_pEntry->m_pName) == "Test Supported");

  CBuildMatch unsupported =
      Classify(DigestOf('2'), PLATFORM_PC_WIN32_X86, cat.m_Entries);
  CHECK(unsupported.m_Kind == CBuildMatch::MATCH_UNSUPPORTED);
  REQUIRE(unsupported.m_pEntry);
  CHECK(std::string(unsupported.m_pEntry->m_pName) == "Test Unsupported");

  CBuildMatch unknown =
      Classify(DigestOf('3'), PLATFORM_PC_WIN32_X86, cat.m_Entries);
  CHECK(unknown.m_Kind == CBuildMatch::MATCH_UNKNOWN);
  CHECK(unknown.m_pEntry == nullptr);
}

TEST_CASE("a matching hash on another platform is unknown") {
  // Only one platform exists today: model "another platform" with a catalog row
  // whose platform differs from the one asked for by flipping the enum value.
  CParsedCatalog cat =
      ParseCatalogTsv(ReadFile(GTASAMF_TEST_DATA_DIR "/test_catalog.tsv"));
  REQUIRE(cat.m_bOk);
  cat.m_Entries[0].m_Platform = static_cast<ePlatform>(1);
  CHECK(Classify(DigestOf('1'), PLATFORM_PC_WIN32_X86, cat.m_Entries).m_Kind ==
        CBuildMatch::MATCH_UNKNOWN);
}

TEST_CASE("parser rejects the same malformed catalogs as the generator") {
  for (const char *pBad :
       {"bad_hash", "bad_dup", "bad_class", "bad_platform", "bad_columns"}) {
    CParsedCatalog cat = ParseCatalogTsv(
        ReadFile(std::string(GTASAMF_TEST_DATA_DIR "/") + pBad + ".tsv"));
    CHECK_MESSAGE(!cat.m_bOk, pBad);
  }
}

TEST_CASE("built-in PC catalog supports the gtasa-pc-matching compact exe") {
  Sha256Digest compact{};
  const char *pHex =
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";
  for (int i = 0; i < 32; ++i)
    compact[i] = static_cast<uint8_t>(
        std::stoi(std::string(pHex + 2 * i, 2), nullptr, 16));
  CBuildMatch m = Classify(compact, PLATFORM_PC_WIN32_X86, BuiltinCatalog());
  CHECK(m.m_Kind == CBuildMatch::MATCH_SUPPORTED);
  REQUIRE(m.m_pEntry);
  CHECK(std::string(m.m_pEntry->m_pName) == "PC 1.0 US (compact)");
  CHECK(std::string(ToString(m.m_Kind)) == "supported");
  CHECK(std::string(ToString(PLATFORM_PC_WIN32_X86)) == "pc-win32-x86");
}
