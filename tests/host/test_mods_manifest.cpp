// 006 T010: mod.ini, the module reader and the checks
// (core/common/mods/manifest), with modules assembled byte by byte here, so no
// wasm toolchain is needed.
#include "doctest.h"

#include <cstring>
#include <string>
#include <utility>
#include <vector>

#include "common/mods/manifest.h"

using namespace gtasamf::mods;

namespace {

using Bytes = std::vector<uint8_t>;

void Leb(Bytes &b, uint64_t v) {
  do {
    uint8_t c = v & 0x7f;
    v >>= 7;
    b.push_back(v ? (c | 0x80) : c);
  } while (v);
}
void Name(Bytes &b, const std::string &s) {
  Leb(b, s.size());
  b.insert(b.end(), s.begin(), s.end());
}
void Section(Bytes &m, uint8_t id, const Bytes &body) {
  m.push_back(id);
  Leb(m, body.size());
  m.insert(m.end(), body.begin(), body.end());
}
void Custom(Bytes &m, const std::string &n, const std::string &payload) {
  Bytes body;
  Name(body, n);
  body.insert(body.end(), payload.begin(), payload.end());
  Section(m, 0, body);
}
std::string U32(uint32_t v) {
  std::string s(4, '\0');
  for (int i = 0; i < 4; ++i)
    s[i] = static_cast<char>(v >> (8 * i));
  return s;
}

// A module builder: types, function imports, a memory, a code section, custom
// sections.
struct CMod {
  std::vector<std::pair<std::vector<uint8_t>, std::vector<uint8_t>>>
      m_Types; // params, results
  struct CImp {
    std::string m_Module, m_Name;
    uint32_t m_nType;
  };
  std::vector<CImp> m_Imports;
  std::optional<uint32_t> m_MemoryMin;
  bool m_bCode = true;
  bool m_bTags = false;
  std::vector<std::pair<std::string, std::string>> m_Customs;

  uint32_t Type(std::vector<uint8_t> p, std::vector<uint8_t> r) {
    m_Types.push_back({std::move(p), std::move(r)});
    return static_cast<uint32_t>(m_Types.size() - 1);
  }
  Bytes Build() const {
    Bytes m = {0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00};
    Bytes t;
    Leb(t, m_Types.size() + 1);
    for (auto &[p, r] : m_Types) {
      t.push_back(0x60);
      Leb(t, p.size());
      t.insert(t.end(), p.begin(), p.end());
      Leb(t, r.size());
      t.insert(t.end(), r.begin(), r.end());
    }
    t.push_back(0x60); // the code section's function: () -> ()
    t.push_back(0);
    t.push_back(0);
    Section(m, 1, t);
    if (!m_Imports.empty()) {
      Bytes s;
      Leb(s, m_Imports.size());
      for (auto &i : m_Imports) {
        Name(s, i.m_Module);
        Name(s, i.m_Name);
        s.push_back(0x00);
        Leb(s, i.m_nType);
      }
      Section(m, 2, s);
    }
    if (m_bCode) {
      Bytes f;
      Leb(f, 1);
      Leb(f, m_Types.size());
      Section(m, 3, f);
    }
    if (m_MemoryMin) {
      Bytes s;
      Leb(s, 1);
      s.push_back(0x00);
      Leb(s, *m_MemoryMin);
      Section(m, 5, s);
    }
    if (m_bTags) {
      Bytes s;
      Leb(s, 0);
      Section(m, 13, s);
    }
    if (m_bCode) {
      Bytes c;
      Leb(c, 1);
      Leb(c, 2);
      c.push_back(0); // no locals
      c.push_back(0x0b);
      Section(m, 10, c);
    }
    for (auto &[n, p] : m_Customs)
      Custom(m, n, p);
    return m;
  }
};

constexpr uint8_t I32 = 0x7f, F32 = 0x7d, I64 = 0x7e;

ImportLookup Table() {
  return [](std::string_view n) -> std::optional<std::string> {
    if (n == "log")
      return std::string("(iii)i");
    if (n == "player_position")
      return std::string("(i)i");
    return std::nullopt;
  };
}

const char *kIni =
    "[mod]\nid = test-mod\nname = Test Mod\nauthor = someone\nversion = 1.0\n";

CModFolder Compiled(Bytes wasm, const std::string &ini = kIni,
                    std::string folder = "test-mod") {
  CModFolder f;
  f.m_FolderName = std::move(folder);
  f.m_IniText = ini;
  f.m_nWasmSize = wasm.size();
  f.m_Wasm = std::move(wasm);
  return f;
}

CMod GoodMod() {
  CMod m;
  m.m_Imports.push_back({"gtasamf", "log", m.Type({I32, I32, I32}, {I32})});
  m.m_MemoryMin = 2;
  m.m_Customs.push_back({"gtasamf.api", "1.0"});
  return m;
}

std::string
FilesSection(const std::vector<std::pair<std::string, std::string>> &files) {
  std::string s = U32(static_cast<uint32_t>(files.size()));
  for (auto &[p, b] : files)
    s.append(U32(static_cast<uint32_t>(p.size())))
        .append(p)
        .append(U32(static_cast<uint32_t>(b.size())))
        .append(b);
  return s;
}

CModFolder
Script(const std::string &language = "lua",
       const std::string &entry = "main.lua",
       const std::vector<std::pair<std::string, std::string>> &files = {
           {"main.lua", "print(1)"}}) {
  CMod m;
  m.m_bCode = false;
  m.m_Customs.push_back({"gtasamf.api", "1.0"});
  m.m_Customs.push_back(
      {"gtasamf.script", "language=" + language + "\nentry=" + entry + "\n"});
  m.m_Customs.push_back({"gtasamf.files", FilesSection(files)});
  return Compiled(m.Build());
}

const CApiVersion CORE{1, 0};

} // namespace

TEST_CASE("mod.ini: the [mod] section, comments, required fields") {
  std::string err;
  auto ini = ParseIni("; a comment\n[other]\nid = nope\n[mod]\nid = my-mod ; "
                      "trailing\nname = My Mod\n"
                      "description = Does things.\n",
                      &err);
  REQUIRE(ini);
  CHECK(ini->m_Id == "my-mod");
  CHECK(ini->m_Name == "My Mod");
  CHECK(ini->m_Description == "Does things.");
  CHECK(ini->m_Author.empty());
}

TEST_CASE("ids and setting names") {
  CHECK(ValidId("collectibles-on-radar"));
  CHECK(ValidId("a.b_c-1"));
  CHECK_FALSE(ValidId(""));
  CHECK_FALSE(ValidId("Upper"));
  CHECK_FALSE(ValidId("sp ace"));
  CHECK_FALSE(ValidId(std::string(65, 'a')));
  CHECK(ValidId(std::string(64, 'a')));
  CHECK(ValidSettingName("Show.Tags_2"));
  CHECK_FALSE(ValidSettingName("bad name"));
  CHECK_FALSE(ValidSettingName(std::string(65, 'x')));
}

TEST_CASE(
    "the api version: M.m, repeats of one string accepted, compatibility") {
  auto v = ParseApiVersion("1.0");
  REQUIRE(v);
  CHECK(v->m_nMajor == 1);
  CHECK(v->m_nMinor == 0);
  CHECK(ParseApiVersion("1.01.01.0"));
  CHECK_FALSE(ParseApiVersion("1.01.1"));
  CHECK_FALSE(ParseApiVersion("x"));
  CHECK_FALSE(ParseApiVersion(""));
  CHECK(ApiCompatible({1, 0}, {1, 0}));
  CHECK(ApiCompatible({1, 0}, {1, 3}));
  CHECK_FALSE(ApiCompatible({1, 4}, {1, 3}));
  CHECK_FALSE(ApiCompatible({2, 0}, {1, 0}));
}

TEST_CASE("a good compiled mod passes, with its facts read") {
  auto r = CheckMod(Compiled(GoodMod().Build()), CORE, Table(), false);
  CHECK_MESSAGE(r.m_bOk, r.m_Reason);
  CHECK(r.m_Manifest.m_Kind == MOD_KIND_COMPILED);
  CHECK(r.m_Manifest.m_Ini.m_Id == "test-mod");
  CHECK(r.m_Manifest.m_Api.m_nMajor == 1);
  CHECK_FALSE(r.m_Manifest.m_Wasm.empty());
  CModuleInfo info = ReadModule(GoodMod().Build());
  REQUIRE(info.m_bValid);
  REQUIRE(info.m_Imports.size() == 1);
  CHECK(info.m_Imports[0].m_Signature == "(iii)i");
  CHECK(info.m_MemoryMinPages == 2u);
}

TEST_CASE("the checks, in order, each with its reason") {
  // folder name = id
  CHECK(
      CheckMod(Compiled(GoodMod().Build(), kIni, "other"), CORE, Table(), false)
          .m_Reason == "the folder name (other) isn't the mod's id (test-mod)");
  // mod.ini
  CModFolder noIni = Compiled(GoodMod().Build());
  noIni.m_IniText.reset();
  CHECK(CheckMod(noIni, CORE, Table(), false).m_Reason == "no mod.ini");
  CHECK(CheckMod(Compiled(GoodMod().Build(), "[mod]\nname = x\n"), CORE,
                 Table(), false)
            .m_Reason ==
        "mod.ini: id is missing or invalid (1-64 of a-z 0-9 . _ -)");
  CHECK(CheckMod(Compiled(GoodMod().Build(), "[mod]\nid = test-mod\n"), CORE,
                 Table(), false)
            .m_Reason == "mod.ini: name is required");
  CHECK(CheckMod(Compiled(GoodMod().Build(), std::string(kIni) + "author = " +
                                                 std::string(257, 'a') + "\n"),
                 CORE, Table(), false)
            .m_Reason == "mod.ini: author is longer than 256 characters");
  CHECK(CheckMod(Compiled(GoodMod().Build(),
                          std::string(kIni) +
                              "description = " + std::string(1025, 'a') + "\n"),
                 CORE, Table(), false)
            .m_Reason == "mod.ini: description is longer than 1024 characters");
  // mod.wasm
  CModFolder noWasm = Compiled(GoodMod().Build());
  noWasm.m_Wasm.reset();
  CHECK(CheckMod(noWasm, CORE, Table(), false).m_Reason == "no mod.wasm");
  CModFolder big = Compiled(GoodMod().Build());
  big.m_nWasmSize = MAX_MODULE_BYTES + 1;
  CHECK(CheckMod(big, CORE, Table(), false).m_Reason ==
        "mod.wasm is larger than 8 MiB");
  CHECK(CheckMod(Compiled(Bytes{1, 2, 3, 4}), CORE, Table(), false)
            .m_Reason.rfind("mod.wasm isn't a WebAssembly module", 0) == 0);
  // the version section
  CMod noApi = GoodMod();
  noApi.m_Customs.clear();
  CHECK(CheckMod(Compiled(noApi.Build()), CORE, Table(), false).m_Reason ==
        "no gtasamf.api section: not built against the gtasamf header");
  CMod v2 = GoodMod();
  v2.m_Customs = {{"gtasamf.api", "2.0"}};
  CHECK(CheckMod(Compiled(v2.Build()), CORE, Table(), false).m_Reason ==
        "targets host interface 2.0; this gtasamf offers 1.0");
}

TEST_CASE("compiled mods: the feature set, the imports, the memory minimum") {
  CMod simd = GoodMod();
  simd.m_Customs.push_back(
      {"target_features", std::string("\x01+\x07simd128", 10)});
  CHECK(CheckMod(Compiled(simd.Build()), CORE, Table(), false).m_Reason ==
        "uses a WebAssembly feature gtasamf doesn't support: simd128");
  CMod eh = GoodMod();
  eh.m_bTags = true;
  CHECK(CheckMod(Compiled(eh.Build()), CORE, Table(), false).m_Reason ==
        "uses exception handling, which compiled mods can't");
  CMod wasi = GoodMod();
  wasi.m_Imports.push_back({"wasi_snapshot_preview1", "fd_write",
                            wasi.Type({I32, I32, I32, I32}, {I32})});
  CHECK(CheckMod(Compiled(wasi.Build()), CORE, Table(), false).m_Reason ==
        "imports wasi_snapshot_preview1.fd_write: mods may import only from "
        "gtasamf");
  CMod unknown = GoodMod();
  unknown.m_Imports.push_back(
      {"gtasamf", "no_such_function", unknown.Type({}, {I32})});
  CHECK(CheckMod(Compiled(unknown.Build()), CORE, Table(), false).m_Reason ==
        "imports gtasamf.no_such_function, which the host interface doesn't "
        "define");
  CMod wrongsig = GoodMod();
  wrongsig.m_Imports.push_back(
      {"gtasamf", "player_position", wrongsig.Type({F32, I64}, {I32})});
  CHECK(CheckMod(Compiled(wrongsig.Build()), CORE, Table(), false).m_Reason ==
        "imports gtasamf.player_position as (fI)i; the host interface defines "
        "(i)i");
  CMod hog = GoodMod();
  hog.m_MemoryMin = 257;
  CHECK(CheckMod(Compiled(hog.Build()), CORE, Table(), false).m_Reason ==
        "asks for 257 pages of memory at start; the limit is 256 (16 MiB)");
}

TEST_CASE(
    "script mods: language and entry from the module, the entry in the files") {
  auto r = CheckMod(Script(), CORE, Table(), false);
  CHECK_MESSAGE(r.m_bOk, r.m_Reason);
  CHECK(r.m_Manifest.m_Kind == MOD_KIND_LUA);
  CHECK(r.m_Manifest.m_Entry == "main.lua");
  REQUIRE(r.m_Manifest.m_Files.size() == 1);
  CHECK(r.m_Manifest.m_Files[0].m_Bytes == "print(1)");
  CHECK(CheckMod(Script("javascript", "main.js", {{"main.js", "1"}}), CORE,
                 Table(), false)
            .m_Manifest.m_Kind == MOD_KIND_JAVA_SCRIPT);
  CHECK(CheckMod(Script("python"), CORE, Table(), false).m_Reason ==
        "gtasamf.script: language must be lua or javascript");
  CHECK(CheckMod(Script("lua", "missing.lua"), CORE, Table(), false).m_Reason ==
        "gtasamf.script: the entry script missing.lua isn't in gtasamf.files");
}

TEST_CASE("developer mode: src/ overrides the packed scripts, and loads "
          "without mod.wasm") {
  std::string devIni =
      std::string(kIni) + "language = lua\nentry = main.lua\napi = 1.0\n";
  CModFolder f = Script();
  f.m_IniText = devIni;
  f.m_Loose = std::vector<CScriptFile>{{"main.lua", "print(2)"}};
  auto on = CheckMod(f, CORE, Table(), true);
  REQUIRE_MESSAGE(on.m_bOk, on.m_Reason);
  CHECK(on.m_Manifest.m_bLoose);
  CHECK(on.m_Manifest.m_Files[0].m_Bytes == "print(2)");
  auto off = CheckMod(f, CORE, Table(), false);
  REQUIRE(off.m_bOk);
  CHECK_FALSE(off.m_Manifest.m_bLoose);
  CHECK(off.m_Manifest.m_Files[0].m_Bytes == "print(1)");

  CModFolder onlySrc;
  onlySrc.m_FolderName = "test-mod";
  onlySrc.m_IniText = devIni;
  onlySrc.m_Loose = std::vector<CScriptFile>{{"main.lua", "print(3)"}};
  CHECK(CheckMod(onlySrc, CORE, Table(), true).m_bOk);
  CHECK(CheckMod(onlySrc, CORE, Table(), false).m_Reason == "no mod.wasm");
  CModFolder noKeys = onlySrc;
  noKeys.m_IniText = kIni;
  CHECK(CheckMod(noKeys, CORE, Table(), true).m_Reason ==
        "developer mode: mod.ini needs language, entry and api for loose "
        "scripts");
}
