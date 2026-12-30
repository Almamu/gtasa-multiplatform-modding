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

std::string read_fixture() {
  std::ifstream f(GTASAMF_SYMBOLS_FIXTURE, std::ios::binary);
  REQUIRE(f.good());
  std::ostringstream s;
  s << f.rdbuf();
  return s.str();
}

const SymbolsFile &ok(const std::variant<SymbolsFile, ParseError> &r) {
  if (auto *e = std::get_if<ParseError>(&r))
    FAIL("unexpected parse error: line " << e->line << " " << e->detail);
  return std::get<SymbolsFile>(r);
}

ParseError err(const std::variant<SymbolsFile, ParseError> &r) {
  REQUIRE(std::holds_alternative<ParseError>(r));
  return std::get<ParseError>(r);
}

std::string with_build(const std::string &rest) {
  return std::string(kBuild) + "\n" + rest;
}

} // namespace

TEST_CASE("the decomp's real output parses") {
  std::string text = read_fixture();
  auto r = parse_symbols_file(text);
  const SymbolsFile &f = ok(r);
  CHECK(f.build.exe == "gta_sa.exe");
  CHECK(f.build.arch == "i386");
  CHECK(f.build.format == "PE");
  CHECK(f.build.base == 0x400000);
  CHECK(f.build.placement == Placement::Fixed);
  CHECK(to_hex(f.build.sha256) ==
        "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419");
  REQUIRE(f.build.revision.has_value());
  CHECK(*f.build.revision == "ea41f44e753c5fc22fce41bf5ec6ef0f038582de");
  CHECK(f.build.raw.substr(0, 20) == "gta_sa.exe i386 PE, ");
  CHECK(f.symbols.size() == 350);
  CHECK(f.symbols.front().name == "MD5Init");
  CHECK(f.symbols.front().address == 0x401000);
  CHECK(f.symbols.front().line == 2);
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
  auto r = parse_symbols_file(text);
  const SymbolsFile &f = ok(r);
  REQUIRE(f.symbols.size() == 4);
  CHECK(f.symbols[0].line == 6);
  CHECK(f.symbols[1].name == "?ms_lodDistScale@CRenderer@@1MA");
  CHECK(f.symbols[1].address == 0x8cd800);
  CHECK(f.symbols[2].address == 1);
  CHECK(f.symbols[3].address == 0xffffffffu);
  CHECK(f.symbols[3].name == "sixteen");
  CHECK_FALSE(f.build.revision.has_value());
}

TEST_CASE(
    "build line: revision recorded, unknown fields ignored, relocatable") {
  // the parse result points into its input: keep the input alive while the
  // result is used
  const std::string text =
      std::string(kBuild) + ", revision abc-dirty, foo bar\n00401000 x\n";
  auto r = parse_symbols_file(text);
  const SymbolsFile &f = ok(r);
  REQUIRE(f.build.revision.has_value());
  CHECK(*f.build.revision == "abc-dirty");

  auto r2 = parse_symbols_file(
      "# my game.exe x86_64 PE, base 0x140000000, relocatable, sha256 "
      "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419, foo "
      "bar, revision r1\n"
      "0000000140001000 x\n");
  const SymbolsFile &g = ok(r2);
  CHECK(g.build.exe == "my game.exe");
  CHECK(g.build.placement == Placement::Relocatable);
  CHECK(g.build.base == 0x140000000ull);
  CHECK(*g.build.revision == "r1");
}

TEST_CASE("rejected: the build line") {
  CHECK(err(parse_symbols_file("")).kind == ParseErrorKind::NoBuildLine);
  CHECK(err(parse_symbols_file("\n \n")).kind == ParseErrorKind::NoBuildLine);
  CHECK(err(parse_symbols_file("00401000 x\n")).kind ==
        ParseErrorKind::BadBuildLine);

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
  for (const char *b : bad) {
    ParseError e = err(parse_symbols_file(b));
    CHECK_MESSAGE(e.kind == ParseErrorKind::BadBuildLine, b);
    CHECK(e.line == 1);
  }

  // "A key given twice is damaged"
  CHECK(err(parse_symbols_file(std::string(kBuild) +
                               ", revision a, revision b\n0 x\n"))
            .kind == ParseErrorKind::BadBuildLine);
  CHECK(
      err(parse_symbols_file(std::string(kBuild) + ", base 0x1\n0 x\n")).kind ==
      ParseErrorKind::BadBuildLine);
  CHECK(
      err(parse_symbols_file(std::string(kBuild) + ", revision\n0 x\n")).kind ==
      ParseErrorKind::BadBuildLine);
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
  for (const char *b : bad) {
    ParseError e = err(parse_symbols_file(
        with_build(std::string("00401000 ok\n") + b + "\n")));
    CHECK_MESSAGE(e.kind == ParseErrorKind::BadLine, b);
    CHECK_MESSAGE(e.line == 3, b);
  }

  std::string control = with_build("00401000 a\x01"
                                   "b\n");
  CHECK(err(parse_symbols_file(control)).kind == ParseErrorKind::BadLine);
  std::string del = with_build("00401000 a\x7f\n");
  CHECK(err(parse_symbols_file(del)).kind == ParseErrorKind::BadLine);
  std::string cr_inside = with_build("00401000 a\rb\n");
  CHECK(err(parse_symbols_file(cr_inside)).kind == ParseErrorKind::BadLine);

  std::string name1024(kSymbolNameMaxBytes, 'n');
  ok(parse_symbols_file(with_build("00401000 " + name1024 + "\n")));
  ParseError e =
      err(parse_symbols_file(with_build("00401000 " + name1024 + "n\n")));
  CHECK(e.kind == ParseErrorKind::BadLine);
  CHECK(e.line == 2);
}

TEST_CASE("rejected: no symbols, and too large") {
  CHECK(err(parse_symbols_file(std::string(kBuild) + "\n")).kind ==
        ParseErrorKind::NoSymbols);
  CHECK(err(parse_symbols_file(with_build("# only comments\n\n"))).kind ==
        ParseErrorKind::NoSymbols);

  std::string big(kSymbolsFileMaxBytes + 1, '\n');
  ParseError e = err(parse_symbols_file(big));
  CHECK(e.kind == ParseErrorKind::TooLarge);
  CHECK(e.detail == "larger than 16 MiB");
  std::string just(kSymbolsFileMaxBytes, '\n');
  CHECK(err(parse_symbols_file(just)).kind == ParseErrorKind::NoBuildLine);
}

TEST_CASE("non-ASCII bytes in names are kept as they are") {
  const std::string text = with_build("00401000 caf\xC3\xA9\n");
  auto r = parse_symbols_file(text);
  CHECK(ok(r).symbols[0].name == "caf\xC3\xA9");
}

TEST_CASE(
    "keys: a symbol line's key: field, after the readable column or alone") {
  const std::string text =
      with_build("0053bc80 ?Initialise@CGame@@SA_NPBD@Z\tpublic: static bool "
                 "__cdecl CGame::Initialise(char const *)"
                 "\tkey:CGame::Initialise(char const*)\n"
                 "008e48d8 "
                 "?ms_files@CStreaming@@0PAUCStreamingFile@@A\tkey:CStreaming::"
                 "ms_files\r\n"
                 "00401000 MD5Init\tkey:MD5Init\n"
                 "00402000 NoKey\treadable only\n");
  const auto parsed = parse_symbols_file(text);
  const SymbolsFile &f = ok(parsed);
  REQUIRE(f.symbols.size() == 4);
  CHECK(f.symbols[0].name == "?Initialise@CGame@@SA_NPBD@Z");
  CHECK(f.symbols[0].key == "CGame::Initialise(char const*)");
  CHECK(f.symbols[1].key == "CStreaming::ms_files");
  CHECK(f.symbols[2].key == "MD5Init");
  CHECK(f.symbols[3].key.empty());
  CHECK(std::holds_alternative<ParseError>(
      parse_symbols_file(with_build("00401000 Bad\tkey:\n"))));
}
