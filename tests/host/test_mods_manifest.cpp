// 006 T010: mod.ini, the module reader and the checks (core/common/mods/manifest), with modules
// assembled byte by byte here, so no wasm toolchain is needed.
#include "doctest.h"

#include <cstring>
#include <string>
#include <vector>

#include "common/mods/manifest.h"

using namespace gtasamf::mods;

namespace {

using Bytes = std::vector<std::uint8_t>;

void leb(Bytes& b, std::uint64_t v)
{
    do {
        std::uint8_t c = v & 0x7f;
        v >>= 7;
        b.push_back(v ? (c | 0x80) : c);
    } while (v);
}
void name(Bytes& b, const std::string& s)
{
    leb(b, s.size());
    b.insert(b.end(), s.begin(), s.end());
}
void section(Bytes& m, std::uint8_t id, const Bytes& body)
{
    m.push_back(id);
    leb(m, body.size());
    m.insert(m.end(), body.begin(), body.end());
}
void custom(Bytes& m, const std::string& n, const std::string& payload)
{
    Bytes body;
    name(body, n);
    body.insert(body.end(), payload.begin(), payload.end());
    section(m, 0, body);
}
std::string u32(std::uint32_t v)
{
    std::string s(4, '\0');
    for (int i = 0; i < 4; ++i) s[i] = static_cast<char>(v >> (8 * i));
    return s;
}

// A module builder: types, function imports, a memory, a code section, custom sections.
struct Mod {
    std::vector<std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>> types; // params, results
    struct Imp {
        std::string module, name;
        std::uint32_t type;
    };
    std::vector<Imp> imports;
    std::optional<std::uint32_t> memory_min;
    bool code = true;
    bool tags = false;
    std::vector<std::pair<std::string, std::string>> customs;

    std::uint32_t type(std::vector<std::uint8_t> p, std::vector<std::uint8_t> r)
    {
        types.push_back({std::move(p), std::move(r)});
        return static_cast<std::uint32_t>(types.size() - 1);
    }
    Bytes build() const
    {
        Bytes m = {0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00};
        Bytes t;
        leb(t, types.size() + 1);
        for (auto& [p, r] : types) {
            t.push_back(0x60);
            leb(t, p.size());
            t.insert(t.end(), p.begin(), p.end());
            leb(t, r.size());
            t.insert(t.end(), r.begin(), r.end());
        }
        t.push_back(0x60); // the code section's function: () -> ()
        t.push_back(0);
        t.push_back(0);
        section(m, 1, t);
        if (!imports.empty()) {
            Bytes s;
            leb(s, imports.size());
            for (auto& i : imports) {
                name(s, i.module);
                name(s, i.name);
                s.push_back(0x00);
                leb(s, i.type);
            }
            section(m, 2, s);
        }
        if (code) {
            Bytes f;
            leb(f, 1);
            leb(f, types.size());
            section(m, 3, f);
        }
        if (memory_min) {
            Bytes s;
            leb(s, 1);
            s.push_back(0x00);
            leb(s, *memory_min);
            section(m, 5, s);
        }
        if (tags) {
            Bytes s;
            leb(s, 0);
            section(m, 13, s);
        }
        if (code) {
            Bytes c;
            leb(c, 1);
            leb(c, 2);
            c.push_back(0); // no locals
            c.push_back(0x0b);
            section(m, 10, c);
        }
        for (auto& [n, p] : customs) custom(m, n, p);
        return m;
    }
};

constexpr std::uint8_t I32 = 0x7f, F32 = 0x7d, I64 = 0x7e;

ImportLookup table()
{
    return [](std::string_view n) -> std::optional<std::string> {
        if (n == "log") return std::string("(iii)i");
        if (n == "player_position") return std::string("(i)i");
        return std::nullopt;
    };
}

const char* kIni = "[mod]\nid = test-mod\nname = Test Mod\nauthor = someone\nversion = 1.0\n";

ModFolder compiled(Bytes wasm, std::string ini = kIni, std::string folder = "test-mod")
{
    ModFolder f;
    f.folder_name = folder;
    f.ini_text = ini;
    f.wasm_size = wasm.size();
    f.wasm = std::move(wasm);
    return f;
}

Mod good_mod()
{
    Mod m;
    m.imports.push_back({"gtasamf", "log", m.type({I32, I32, I32}, {I32})});
    m.memory_min = 2;
    m.customs.push_back({"gtasamf.api", "1.0"});
    return m;
}

std::string files_section(const std::vector<std::pair<std::string, std::string>>& files)
{
    std::string s = u32(static_cast<std::uint32_t>(files.size()));
    for (auto& [p, b] : files) s += u32(static_cast<std::uint32_t>(p.size())) + p + u32(static_cast<std::uint32_t>(b.size())) + b;
    return s;
}

ModFolder script(std::string language = "lua", std::string entry = "main.lua",
                 std::vector<std::pair<std::string, std::string>> files = {{"main.lua", "print(1)"}})
{
    Mod m;
    m.code = false;
    m.customs.push_back({"gtasamf.api", "1.0"});
    m.customs.push_back({"gtasamf.script", "language=" + language + "\nentry=" + entry + "\n"});
    m.customs.push_back({"gtasamf.files", files_section(files)});
    return compiled(m.build());
}

const ApiVersion kCore{1, 0};

} // namespace

TEST_CASE("mod.ini: the [mod] section, comments, required fields")
{
    std::string err;
    auto ini = parse_ini("; a comment\n[other]\nid = nope\n[mod]\nid = my-mod ; trailing\nname = My Mod\n"
                         "description = Does things.\n",
                         &err);
    REQUIRE(ini);
    CHECK(ini->id == "my-mod");
    CHECK(ini->name == "My Mod");
    CHECK(ini->description == "Does things.");
    CHECK(ini->author.empty());
}

TEST_CASE("ids and setting names")
{
    CHECK(valid_id("collectibles-on-radar"));
    CHECK(valid_id("a.b_c-1"));
    CHECK_FALSE(valid_id(""));
    CHECK_FALSE(valid_id("Upper"));
    CHECK_FALSE(valid_id("sp ace"));
    CHECK_FALSE(valid_id(std::string(65, 'a')));
    CHECK(valid_id(std::string(64, 'a')));
    CHECK(valid_setting_name("Show.Tags_2"));
    CHECK_FALSE(valid_setting_name("bad name"));
    CHECK_FALSE(valid_setting_name(std::string(65, 'x')));
}

TEST_CASE("the api version: M.m, repeats of one string accepted, compatibility")
{
    auto v = parse_api_version("1.0");
    REQUIRE(v);
    CHECK(v->major == 1);
    CHECK(v->minor == 0);
    CHECK(parse_api_version("1.01.01.0"));
    CHECK_FALSE(parse_api_version("1.01.1"));
    CHECK_FALSE(parse_api_version("x"));
    CHECK_FALSE(parse_api_version(""));
    CHECK(api_compatible({1, 0}, {1, 0}));
    CHECK(api_compatible({1, 0}, {1, 3}));
    CHECK_FALSE(api_compatible({1, 4}, {1, 3}));
    CHECK_FALSE(api_compatible({2, 0}, {1, 0}));
}

TEST_CASE("a good compiled mod passes, with its facts read")
{
    auto r = check_mod(compiled(good_mod().build()), kCore, table(), false);
    CHECK_MESSAGE(r.ok, r.reason);
    CHECK(r.manifest.kind == ModKind::Compiled);
    CHECK(r.manifest.ini.id == "test-mod");
    CHECK(r.manifest.api.major == 1);
    CHECK_FALSE(r.manifest.wasm.empty());
    ModuleInfo info = read_module(good_mod().build());
    REQUIRE(info.valid);
    REQUIRE(info.imports.size() == 1);
    CHECK(info.imports[0].signature == "(iii)i");
    CHECK(info.memory_min_pages == 2u);
}

TEST_CASE("the checks, in order, each with its reason")
{
    // folder name = id
    CHECK(check_mod(compiled(good_mod().build(), kIni, "other"), kCore, table(), false).reason ==
          "the folder name (other) isn't the mod's id (test-mod)");
    // mod.ini
    ModFolder no_ini = compiled(good_mod().build());
    no_ini.ini_text.reset();
    CHECK(check_mod(no_ini, kCore, table(), false).reason == "no mod.ini");
    CHECK(check_mod(compiled(good_mod().build(), "[mod]\nname = x\n"), kCore, table(), false).reason ==
          "mod.ini: id is missing or invalid (1-64 of a-z 0-9 . _ -)");
    CHECK(check_mod(compiled(good_mod().build(), "[mod]\nid = test-mod\n"), kCore, table(), false).reason ==
          "mod.ini: name is required");
    CHECK(check_mod(compiled(good_mod().build(), std::string(kIni) + "author = " + std::string(257, 'a') + "\n"),
                    kCore, table(), false)
              .reason == "mod.ini: author is longer than 256 characters");
    CHECK(check_mod(compiled(good_mod().build(), std::string(kIni) + "description = " + std::string(1025, 'a') + "\n"),
                    kCore, table(), false)
              .reason == "mod.ini: description is longer than 1024 characters");
    // mod.wasm
    ModFolder no_wasm = compiled(good_mod().build());
    no_wasm.wasm.reset();
    CHECK(check_mod(no_wasm, kCore, table(), false).reason == "no mod.wasm");
    ModFolder big = compiled(good_mod().build());
    big.wasm_size = kMaxModuleBytes + 1;
    CHECK(check_mod(big, kCore, table(), false).reason == "mod.wasm is larger than 8 MiB");
    CHECK(check_mod(compiled(Bytes{1, 2, 3, 4}), kCore, table(), false).reason.rfind("mod.wasm isn't a WebAssembly module", 0) == 0);
    // the version section
    Mod no_api = good_mod();
    no_api.customs.clear();
    CHECK(check_mod(compiled(no_api.build()), kCore, table(), false).reason ==
          "no gtasamf.api section: not built against the gtasamf header");
    Mod v2 = good_mod();
    v2.customs = {{"gtasamf.api", "2.0"}};
    CHECK(check_mod(compiled(v2.build()), kCore, table(), false).reason ==
          "targets host interface 2.0; this gtasamf offers 1.0");
}

TEST_CASE("compiled mods: the feature set, the imports, the memory minimum")
{
    Mod simd = good_mod();
    simd.customs.push_back({"target_features", std::string("\x01+\x07simd128", 10)});
    CHECK(check_mod(compiled(simd.build()), kCore, table(), false).reason ==
          "uses a WebAssembly feature gtasamf doesn't support: simd128");
    Mod eh = good_mod();
    eh.tags = true;
    CHECK(check_mod(compiled(eh.build()), kCore, table(), false).reason ==
          "uses exception handling, which compiled mods can't");
    Mod wasi = good_mod();
    wasi.imports.push_back({"wasi_snapshot_preview1", "fd_write", wasi.type({I32, I32, I32, I32}, {I32})});
    CHECK(check_mod(compiled(wasi.build()), kCore, table(), false).reason ==
          "imports wasi_snapshot_preview1.fd_write: mods may import only from gtasamf");
    Mod unknown = good_mod();
    unknown.imports.push_back({"gtasamf", "no_such_function", unknown.type({}, {I32})});
    CHECK(check_mod(compiled(unknown.build()), kCore, table(), false).reason ==
          "imports gtasamf.no_such_function, which the host interface doesn't define");
    Mod wrongsig = good_mod();
    wrongsig.imports.push_back({"gtasamf", "player_position", wrongsig.type({F32, I64}, {I32})});
    CHECK(check_mod(compiled(wrongsig.build()), kCore, table(), false).reason ==
          "imports gtasamf.player_position as (fI)i; the host interface defines (i)i");
    Mod hog = good_mod();
    hog.memory_min = 257;
    CHECK(check_mod(compiled(hog.build()), kCore, table(), false).reason ==
          "asks for 257 pages of memory at start; the limit is 256 (16 MiB)");
}

TEST_CASE("script mods: language and entry from the module, the entry in the files")
{
    auto r = check_mod(script(), kCore, table(), false);
    CHECK_MESSAGE(r.ok, r.reason);
    CHECK(r.manifest.kind == ModKind::Lua);
    CHECK(r.manifest.entry == "main.lua");
    REQUIRE(r.manifest.files.size() == 1);
    CHECK(r.manifest.files[0].bytes == "print(1)");
    CHECK(check_mod(script("javascript", "main.js", {{"main.js", "1"}}), kCore, table(), false).manifest.kind ==
          ModKind::JavaScript);
    CHECK(check_mod(script("python"), kCore, table(), false).reason ==
          "gtasamf.script: language must be lua or javascript");
    CHECK(check_mod(script("lua", "missing.lua"), kCore, table(), false).reason ==
          "gtasamf.script: the entry script missing.lua isn't in gtasamf.files");
}

TEST_CASE("developer mode: src/ overrides the packed scripts, and loads without mod.wasm")
{
    std::string dev_ini = std::string(kIni) + "language = lua\nentry = main.lua\napi = 1.0\n";
    ModFolder f = script();
    f.ini_text = dev_ini;
    f.loose = std::vector<ScriptFile>{{"main.lua", "print(2)"}};
    auto on = check_mod(f, kCore, table(), true);
    REQUIRE_MESSAGE(on.ok, on.reason);
    CHECK(on.manifest.loose);
    CHECK(on.manifest.files[0].bytes == "print(2)");
    auto off = check_mod(f, kCore, table(), false);
    REQUIRE(off.ok);
    CHECK_FALSE(off.manifest.loose);
    CHECK(off.manifest.files[0].bytes == "print(1)");

    ModFolder only_src;
    only_src.folder_name = "test-mod";
    only_src.ini_text = dev_ini;
    only_src.loose = std::vector<ScriptFile>{{"main.lua", "print(3)"}};
    CHECK(check_mod(only_src, kCore, table(), true).ok);
    CHECK(check_mod(only_src, kCore, table(), false).reason == "no mod.wasm");
    ModFolder no_keys = only_src;
    no_keys.ini_text = kIni;
    CHECK(check_mod(no_keys, kCore, table(), true).reason ==
          "developer mode: mod.ini needs language, entry and api for loose scripts");
}
