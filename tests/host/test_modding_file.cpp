// 010 T003: the game manifest parser (core/common/modding_file) against
// contracts/modding-file-format.md, from a sample of the decomp's real output.
#include "doctest.h"

#include <fstream>
#include <sstream>
#include <string>
#include <variant>

#include "common/modding_file.h"

using namespace gtasamf;

namespace {

const char *kBuildId =
    "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";

// A minimal valid manifest: the consumed keys, one symbol record.
std::string Minimal() {
  return std::string("[manifest]\n") +
         "format_version=1\n"
         "generator=\"test\"\n"
         "target_triple=\"i386-pc-windows-msvc\"\n"
         "build_id=\"" +
         kBuildId +
         "\"\n"
         "source_revision=\"abc123\"\n"
         "\n"
         "[abi]\n"
         "relocatable=false\n"
         "image_base=0x400000\n"
         "\n"
         "[symbols]\n"
         "symbol rva=0x1000 name=\"?FindPlayerPed@@YAPAVCPlayerPed@@H@Z\" "
         "kind=unknown\n";
}

std::string ReadFixture() {
  std::ifstream f(GTASAMF_MODDING_FIXTURE, std::ios::binary);
  REQUIRE(f.good());
  std::ostringstream s;
  s << f.rdbuf();
  return s.str();
}

const CModdingManifest &
Ok(const std::variant<CModdingManifest, CParseError> &r) {
  if (auto *pE = std::get_if<CParseError>(&r))
    FAIL("unexpected parse error: line " << pE->m_nLine << " " << pE->m_Detail);
  return std::get<CModdingManifest>(r);
}

CParseError Err(const std::variant<CModdingManifest, CParseError> &r) {
  REQUIRE(std::holds_alternative<CParseError>(r));
  return std::get<CParseError>(r);
}

} // namespace

TEST_CASE("the decomp's real output parses") {
  std::string text = ReadFixture();
  auto r = ParseModdingFile(text);
  const CModdingManifest &f = Ok(r);
  CHECK(ToHex(f.m_BuildId) == kBuildId);
  CHECK(f.m_Generator == "gtasa-pc-matching");
  CHECK(f.m_TargetTriple == "i386-pc-windows-msvc");
  CHECK(f.m_SourceRevision == "7e0046c968d25a32f5c5fb56305fc1db06096066-dirty");
  CHECK(f.m_nImageBase == 0x400000);
  CHECK(!f.m_bRelocatable);
  CHECK(f.m_Symbols.size() == 480);
  CHECK(f.m_Symbols.front().m_Name == "$$$00001");
  CHECK(f.m_Symbols.front().m_nRva == 0x421894);
  CHECK(f.m_Symbols.front().m_nLine == 28);
  CHECK(f.m_Symbols.front().m_Key.empty());
  // a name the core looks up, with its real RVA
  bool found = false;
  for (const CModdingSymbol &s : f.m_Symbols)
    if (s.m_Name == "?FindPlayerPed@@YAPAVCPlayerPed@@H@Z") {
      CHECK(s.m_nRva == 0x16e210);
      CHECK(s.m_nLine == 314);
      found = true;
    }
  CHECK(found);
}

TEST_CASE("tolerated: CRLF, BOM, comments, any section order, unknown keys and "
          "attributes, skipped sections, keys, escapes, repeated sections") {
  std::string text =
      "\xEF\xBB\xBF[symbols]\r\n"
      "# a comment\r\n"
      "\r\n"
      "symbol rva=0x2000 name=\"plain\" kind=function size=42 "
      "binding=global future_attribute=\"a b\"\r\n"
      "symbol rva=0x1000 name=\"with\\ttab and \\\"quote\\\" and "
      "\\\\backslash\\nnewline\" key=\"Stable\\tKey\"\r\n"
      "[type t0]\r\n"
      "kind=class\r\n"
      "this line is not validated at all ===\r\n"
      "[manifest]\r\n"
      "format_version=1\r\n"
      "build_id=\"" +
      std::string(kBuildId) +
      "\"\r\n"
      "unknown_key=whatever at all\r\n"
      "[abi]\r\n"
      "image_base=0x400000\r\n"
      "relocatable=true\r\n"
      "pointer_size=4\r\n"
      "[symbols]\r\n"
      "symbol rva=0x3000 name=\"second\" \r\n";
  auto r = ParseModdingFile(text);
  const CModdingManifest &f = Ok(r);
  CHECK(f.m_bRelocatable);
  CHECK(f.m_Generator.empty());
  CHECK(f.m_SourceRevision.empty());
  REQUIRE(f.m_Symbols.size() == 3);
  CHECK(f.m_Symbols[0].m_Name == "plain");
  CHECK(f.m_Symbols[0].m_nRva == 0x2000);
  CHECK(f.m_Symbols[0].m_nLine == 4);
  CHECK(f.m_Symbols[1].m_Name ==
        "with\ttab and \"quote\" and \\backslash\nnewline");
  CHECK(f.m_Symbols[1].m_Key == "Stable\tKey");
  CHECK(f.m_Symbols[2].m_Name == "second");
  CHECK(f.m_Symbols[2].m_nLine == 18);
}

TEST_CASE("tolerated: a consumed key's value may be bare where a string is "
          "expected, and quoted where a word is") {
  std::string text = "[manifest]\n"
                     "format_version=\"1\"\n"
                     "build_id=" +
                     std::string(kBuildId) +
                     "\n"
                     "generator=bare\n"
                     "[abi]\n"
                     "image_base=\"0x400000\"\n"
                     "relocatable=\"false\"\n"
                     "[symbols]\n"
                     "symbol rva=\"0x1000\" name=bare\n";
  auto r = ParseModdingFile(text);
  const CModdingManifest &f = Ok(r);
  CHECK(f.m_Generator == "bare");
  CHECK(f.m_nImageBase == 0x400000);
  CHECK(!f.m_bRelocatable);
  REQUIRE(f.m_Symbols.size() == 1);
  CHECK(f.m_Symbols[0].m_Name == "bare");
  CHECK(f.m_Symbols[0].m_nRva == 0x1000);
}

TEST_CASE("damaged: identity and abi blocks") {
  SUBCASE("no sections at all") {
    auto e = Err(ParseModdingFile("# only a comment\n\n"));
    CHECK(e.m_Kind == PARSE_ERROR_NO_BUILD_LINE);
    CHECK(e.m_nLine == 0);
  }
  SUBCASE("no format_version") {
    std::string text = Minimal();
    text.erase(text.find("format_version=1\n"),
               std::string("format_version=1\n").size());
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_NO_BUILD_LINE);
    CHECK(e.m_Detail.find("format_version") != std::string::npos);
  }
  SUBCASE("no build_id") {
    std::string text = Minimal();
    size_t at = text.find("build_id=");
    text.erase(at, text.find('\n', at) - at + 1);
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_NO_BUILD_LINE);
    CHECK(e.m_Detail.find("build_id") != std::string::npos);
  }
  SUBCASE("format_version is not 1") {
    std::string text = Minimal();
    text.replace(text.find("format_version=1"),
                 std::string("format_version=1").size(), "format_version=2");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_BUILD_LINE);
    CHECK(e.m_nLine == 2);
  }
  SUBCASE("format_version given twice") {
    std::string text = Minimal();
    text.insert(text.find("generator="), "format_version=1\n");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_BUILD_LINE);
    CHECK(e.m_nLine == 3);
  }
  SUBCASE("build_id is not 64 hex digits") {
    std::string text = Minimal();
    text.replace(text.find(kBuildId), 64, "xyz");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_BUILD_LINE);
    CHECK(e.m_nLine == 5);
  }
  SUBCASE("no image_base") {
    std::string text = Minimal();
    size_t at = text.find("image_base=");
    text.erase(at, text.find('\n', at) - at + 1);
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_NO_BUILD_LINE);
    CHECK(e.m_Detail.find("image_base") != std::string::npos);
  }
  SUBCASE("relocatable is not a boolean") {
    std::string text = Minimal();
    text.replace(text.find("relocatable=false"),
                 std::string("relocatable=false").size(), "relocatable=yes");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_BUILD_LINE);
    CHECK(e.m_nLine == 9);
  }
  SUBCASE("image_base is not hex") {
    std::string text = Minimal();
    text.replace(text.find("image_base=0x400000"),
                 std::string("image_base=0x400000").size(),
                 "image_base=400000");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_BUILD_LINE);
    CHECK(e.m_nLine == 10);
  }
}

TEST_CASE("damaged: records and lines") {
  SUBCASE("no symbol records") {
    std::string text = Minimal();
    size_t at = text.find("symbol rva=");
    text.erase(at);
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_NO_SYMBOLS);
  }
  SUBCASE("a record without rva") {
    std::string text = Minimal();
    text.replace(text.find("rva=0x1000 "), std::string("rva=0x1000 ").size(),
                 "");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("a record without name") {
    std::string text = Minimal();
    size_t at = text.find("name=");
    text.erase(at, text.find('\n', at) - at);
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("an rva that is not 0x hex") {
    std::string text = Minimal();
    text.replace(text.find("rva=0x1000"), std::string("rva=0x1000").size(),
                 "rva=1000");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("an unterminated string") {
    std::string text = Minimal();
    text.replace(text.find("H@Z\""), 4, "H@Z");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("a bad escape") {
    std::string text = Minimal();
    text.replace(text.find("?FindPlayerPed"), 14, "?Find\\rPlayerPed");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("a raw control character in a string") {
    std::string text = Minimal();
    text.replace(text.find("?FindPlayerPed"), 14, "?Find\x01PlayerPed");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("bytes after a closing quote") {
    std::string text = Minimal();
    text.replace(text.find("kind=unknown"), std::string("kind=unknown").size(),
                 "kind=\"x\"tail");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("an attribute without =") {
    std::string text = Minimal();
    text.replace(text.find("kind=unknown"), std::string("kind=unknown").size(),
                 "kind");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
  SUBCASE("a symbol record outside [symbols]") {
    std::string text = Minimal();
    size_t at = text.find("[symbols]\n");
    text.insert(at, "symbol rva=0x1 name=\"x\"\n");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
  }
  SUBCASE("a junk line inside [manifest]") {
    std::string text = Minimal();
    text.insert(text.find("generator="), "this is not a setting\n");
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 3);
  }
  SUBCASE("a setting outside any section") {
    auto e = Err(ParseModdingFile("format_version=1\n"));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 1);
  }
  SUBCASE("a malformed section line") {
    auto e = Err(ParseModdingFile("[manifest\nformat_version=1\n"));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 1);
  }
  SUBCASE("a name longer than 1024 bytes") {
    std::string text = Minimal();
    text.replace(text.find("?FindPlayerPed@@YAPAVCPlayerPed@@H@Z"), 36,
                 std::string(1025, 'a'));
    auto e = Err(ParseModdingFile(text));
    CHECK(e.m_Kind == PARSE_ERROR_BAD_LINE);
    CHECK(e.m_nLine == 13);
  }
}

TEST_CASE("damaged: larger than 16 MiB") {
  std::string text(SYMBOLS_FILE_MAX_BYTES + 1, ' ');
  auto e = Err(ParseModdingFile(text));
  CHECK(e.m_Kind == PARSE_ERROR_TOO_LARGE);
  CHECK(e.m_nLine == 0);
}
