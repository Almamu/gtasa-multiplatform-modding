// 003 T005, T019: the symbols file parser (core/common/symbols_file) against
// contracts/symbols-file-format.md, from a sample of the decomp's real output
// (research R10).
#include "doctest.h"

#include <fstream>
#include <sstream>
#include <string>
#include <variant>

#include "common/symbols_file.h"

using namespace gtasamf;

namespace {

const char *kBuild =
    "# gta_sa.exe i386 PE, base 0x400000, fixed, sha256 "
    "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";

std::string ReadFixture() {
  std::ifstream f(GTASAMF_SYMBOLS_FIXTURE, std::ios::binary);
  REQUIRE(f.good());
  std::ostringstream s;
  s << f.rdbuf();
  return s.str();
}

const CSymbolsFile &Ok(const std::variant<CSymbolsFile, CParseError> &r) {
  if (auto *pE = std::get_if<CParseError>(&r))
    FAIL("unexpected parse error: line " << pE->m_nLine << " " << pE->m_Detail);
  return std::get<CSymbolsFile>(r);
}

CParseError Err(const std::variant<CSymbolsFile, CParseError> &r) {
  REQUIRE(std::holds_alternative<CParseError>(r));
  return std::get<CParseError>(r);
}

std::string WithBuild(const std::string &rest) {
  return std::string(kBuild) + "\n" + rest;
}

} // namespace

TEST_CASE("the decomp's real output parses") {
  std::string text = ReadFixture();
  auto r = ParseSymbolsFile(text);
  const CSymbolsFile &f = Ok(r);
  CHECK(f.m_Build.m_Exe == "gta_sa.exe");
  CHECK(f.m_Build.m_Arch == "i386");
  CHECK(f.m_Build.m_Format == "PE");
  CHECK(f.m_Build.m_nBase == 0x400000);
  CHECK(f.m_Build.m_Placement == PLACEMENT_FIXED);
  CHECK(ToHex(f.m_Build.m_Sha256) ==
        "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419");
  REQUIRE(f.m_Build.m_Revision.has_value());
  CHECK(*f.m_Build.m_Revision == "ea41f44e753c5fc22fce41bf5ec6ef0f038582de");
  CHECK(f.m_Build.m_Raw.substr(0, 20) == "gta_sa.exe i386 PE, ");
  CHECK(f.m_Symbols.size() == 350);
  CHECK(f.m_Symbols.front().m_Name == "MD5Init");
  CHECK(f.m_Symbols.front().m_nAddress == 0x401000);
  CHECK(f.m_Symbols.front().m_nLine == 2);
}

TEST_CASE("tolerated: CRLF, BOM, leading empty lines, comments, case, widths, "
          "readable column") {
  std::string text = "\xEF\xBB\xBF\r\n  \t\r\n" + std::string(kBuild) +
                     "\r\n"
                     "# a comment\r\n"
                     "\r\n"
                     "00401000 MD5Init\r\n"
                     "8CD800 ?ms_lodDistScale@CRenderer@@1MA\tprotected: "
                     "static float CRenderer::ms_lodDistScale\r\n"
                     "1 one\n"
                     "00000000ffffffff sixteen";
  auto r = ParseSymbolsFile(text);
  const CSymbolsFile &f = Ok(r);
  REQUIRE(f.m_Symbols.size() == 4);
  CHECK(f.m_Symbols[0].m_nLine == 6);
  CHECK(f.m_Symbols[1].m_Name == "?ms_lodDistScale@CRenderer@@1MA");
  CHECK(f.m_Symbols[1].m_nAddress == 0x8cd800);
  CHECK(f.m_Symbols[2].m_nAddress == 1);
  CHECK(f.m_Symbols[3].m_nAddress == 0xffffffffu);
  CHECK(f.m_Symbols[3].m_Name == "sixteen");
  CHECK_FALSE(f.m_Build.m_Revision.has_value());
}

TEST_CASE(
    "build line: revision recorded, unknown fields ignored, relocatable") {
  // the parse result points into its input: keep the input alive while the
  // result is used
  const std::string text =
      std::string(kBuild) + ", revision abc-dirty, foo bar\n00401000 x\n";
  auto r = ParseSymbolsFile(text);
  const CSymbolsFile &f = Ok(r);
  REQUIRE(f.m_Build.m_Revision.has_value());
  CHECK(*f.m_Build.m_Revision == "abc-dirty");

  auto r2 = ParseSymbolsFile(
      "# my game.exe x86_64 PE, base 0x140000000, relocatable, sha256 "
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419, foo "
      "bar, revision r1\n"
      "0000000140001000 x\n");
  const CSymbolsFile &g = Ok(r2);
  CHECK(g.m_Build.m_Exe == "my game.exe");
  CHECK(g.m_Build.m_Placement == PLACEMENT_RELOCATABLE);
  CHECK(g.m_Build.m_nBase == 0x140000000ull);
  CHECK(*g.m_Build.m_Revision == "r1");
}

TEST_CASE("rejected: the build line") {
  CHECK(Err(ParseSymbolsFile("")).m_Kind == PARSE_ERROR_NO_BUILD_LINE);
  CHECK(Err(ParseSymbolsFile("\n \n")).m_Kind == PARSE_ERROR_NO_BUILD_LINE);
  CHECK(Err(ParseSymbolsFile("00401000 x\n")).m_Kind ==
        PARSE_ERROR_BAD_BUILD_LINE);

  const char *bad[] = {
      "# gta_sa.exe i386 PE, base 0x400000, fixed\n0 x\n", // no sha256
      "# gta_sa.exe i386 PE, fixed, sha256 "
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419"
      "\n0 x\n",
      "# gta_sa.exe i386 PE, base 0x400000, moving, sha256 "
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419"
      "\n0 x\n",
      "# gta_sa.exe i386 PE, base 0x400000, fixed, sha256 23343eaa\n0 "
      "x\n", // short hash
      "# gta_sa.exe i386 PE, base 400000, fixed, sha256 "
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419"
      "\n0 x\n",
      "#gta_sa.exe i386 PE, base 0x400000, fixed, sha256 "
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419"
      "\n0 x\n",
      "# i386, base 0x400000, fixed, sha256 "
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419"
      "\n0 x\n",
  };
  for (const char *pB : bad) {
    CParseError e = Err(ParseSymbolsFile(pB));
    CHECK_MESSAGE(e.m_Kind == PARSE_ERROR_BAD_BUILD_LINE, pB);
    CHECK(e.m_nLine == 1);
  }

  // "A key given twice is damaged"
  CHECK(Err(ParseSymbolsFile(std::string(kBuild) +
                             ", revision a, revision b\n0 x\n"))
            .m_Kind == PARSE_ERROR_BAD_BUILD_LINE);
  CHECK(
      Err(ParseSymbolsFile(std::string(kBuild) + ", base 0x1\n0 x\n")).m_Kind ==
      PARSE_ERROR_BAD_BUILD_LINE);
  CHECK(
      Err(ParseSymbolsFile(std::string(kBuild) + ", revision\n0 x\n")).m_Kind ==
      PARSE_ERROR_BAD_BUILD_LINE);
}

TEST_CASE("rejected: symbol lines, with their line number") {
  const char *bad[] = {
      "0x401000 MD5Init",          // 0x prefix
      "00000000000401000 MD5Init", // 17 digits
      "00401000  MD5Init",         // two spaces
      "00401000",                  // no name
      "00401000 ",                 // empty name
      "00401000\tMD5Init",         // tab instead of the space
      "0040100g MD5Init",          // not hex
      "00401000 MD5 Init",         // a space in the name
      " 00401000 MD5Init",         // leading space
  };
  for (const char *pB : bad) {
    CParseError e = Err(
        ParseSymbolsFile(WithBuild(std::string("00401000 ok\n") + pB + "\n")));
    CHECK_MESSAGE(e.m_Kind == PARSE_ERROR_BAD_LINE, pB);
    CHECK_MESSAGE(e.m_nLine == 3, pB);
  }

  std::string control = WithBuild("00401000 a\x01"
                                  "b\n");
  CHECK(Err(ParseSymbolsFile(control)).m_Kind == PARSE_ERROR_BAD_LINE);
  std::string del = WithBuild("00401000 a\x7f\n");
  CHECK(Err(ParseSymbolsFile(del)).m_Kind == PARSE_ERROR_BAD_LINE);
  std::string crInside = WithBuild("00401000 a\rb\n");
  CHECK(Err(ParseSymbolsFile(crInside)).m_Kind == PARSE_ERROR_BAD_LINE);

  std::string name1024(SYMBOL_NAME_MAX_BYTES, 'n');
  Ok(ParseSymbolsFile(WithBuild("00401000 " + name1024 + "\n")));
  CParseError e =
      Err(ParseSymbolsFile(WithBuild("00401000 " + name1024 + "n\n")));
  CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
  CHECK(e.m_nLine == 2);
}

TEST_CASE("rejected: no symbols, and too large") {
  CHECK(Err(ParseSymbolsFile(std::string(kBuild) + "\n")).m_Kind ==
        PARSE_ERROR_NO_SYMBOLS);
  CHECK(Err(ParseSymbolsFile(WithBuild("# only comments\n\n"))).m_Kind ==
        PARSE_ERROR_NO_SYMBOLS);

  std::string big(SYMBOLS_FILE_MAX_BYTES + 1, '\n');
  CParseError e = Err(ParseSymbolsFile(big));
  CHECK(e.m_Kind == PARSE_ERROR_TOO_LARGE);
  CHECK(e.m_Detail == "larger than 16 MiB");
  std::string just(SYMBOLS_FILE_MAX_BYTES, '\n');
  CHECK(Err(ParseSymbolsFile(just)).m_Kind == PARSE_ERROR_NO_BUILD_LINE);
}

TEST_CASE("non-ASCII bytes in names are kept as they are") {
  const std::string text = WithBuild("00401000 caf\xC3\xA9\n");
  auto r = ParseSymbolsFile(text);
  CHECK(Ok(r).m_Symbols[0].m_Name == "caf\xC3\xA9");
}

TEST_CASE(
    "keys: a symbol line's key: field, after the readable column or alone") {
  const std::string text =
      WithBuild("0053bc80 ?Initialise@CGame@@SA_NPBD@Z\tpublic: static bool "
                "__cdecl CGame::Initialise(char const *)"
                "\tkey:CGame::Initialise(char const*)\n"
                "008e48d8 "
                "?ms_files@CStreaming@@0PAUCStreamingFile@@A\tkey:CStreaming::"
                "ms_files\r\n"
                "00401000 MD5Init\tkey:MD5Init\n"
                "00402000 NoKey\treadable only\n");
  const auto parsed = ParseSymbolsFile(text);
  const CSymbolsFile &f = Ok(parsed);
  REQUIRE(f.m_Symbols.size() == 4);
  CHECK(f.m_Symbols[0].m_Name == "?Initialise@CGame@@SA_NPBD@Z");
  CHECK(f.m_Symbols[0].m_Key == "CGame::Initialise(char const*)");
  CHECK(f.m_Symbols[1].m_Key == "CStreaming::ms_files");
  CHECK(f.m_Symbols[2].m_Key == "MD5Init");
  CHECK(f.m_Symbols[3].m_Key.empty());
  CHECK(std::holds_alternative<CParseError>(
      ParseSymbolsFile(WithBuild("00401000 Bad\tkey:\n"))));
}
