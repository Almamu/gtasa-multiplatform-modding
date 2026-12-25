#include "common/mods/manifest.h"

#include <algorithm>
#include <cstring>

namespace gtasamf::mods {

const char* to_string(ModKind k)
{
    switch (k) {
    case ModKind::Compiled: return "compiled";
    case ModKind::Lua: return "lua";
    case ModKind::JavaScript: return "javascript";
    }
    return "?";
}

namespace {

std::string trim(std::string_view s)
{
    const char* ws = " \t\r\n";
    auto b = s.find_first_not_of(ws);
    if (b == std::string_view::npos) return {};
    auto e = s.find_last_not_of(ws);
    return std::string(s.substr(b, e - b + 1));
}

// A bounds-checked reader over the module's bytes.
struct Reader {
    const std::uint8_t* p;
    const std::uint8_t* end;
    bool ok = true;

    std::size_t left() const { return ok ? static_cast<std::size_t>(end - p) : 0; }
    std::uint8_t byte()
    {
        if (!ok || p >= end) {
            ok = false;
            return 0;
        }
        return *p++;
    }
    std::uint64_t leb()
    {
        std::uint64_t v = 0;
        for (int shift = 0; shift < 64; shift += 7) {
            std::uint8_t b = byte();
            v |= static_cast<std::uint64_t>(b & 0x7f) << shift;
            if (!(b & 0x80)) return v;
        }
        ok = false;
        return 0;
    }
    std::string str()
    {
        std::uint64_t n = leb();
        if (n > left()) {
            ok = false;
            return {};
        }
        std::string s(reinterpret_cast<const char*>(p), static_cast<std::size_t>(n));
        p += n;
        return s;
    }
    void skip(std::uint64_t n)
    {
        if (n > left()) ok = false;
        else p += n;
    }
};

char wamr_char(std::uint8_t valtype)
{
    switch (valtype) {
    case 0x7f: return 'i';
    case 0x7e: return 'I';
    case 0x7d: return 'f';
    case 0x7c: return 'F';
    default: return '?';
    }
}

void skip_limits(Reader& r, std::uint64_t* min)
{
    std::uint8_t flags = r.byte();
    std::uint64_t mn = r.leb();
    if (flags & 1) r.leb();
    if (min) *min = mn;
}

std::optional<std::vector<ScriptFile>> parse_files(const std::string& s)
{
    auto u32 = [&](std::size_t& at, std::uint32_t& out) {
        if (at + 4 > s.size()) return false;
        out = 0;
        for (int i = 0; i < 4; ++i) out |= static_cast<std::uint32_t>(static_cast<unsigned char>(s[at + i])) << (8 * i);
        at += 4;
        return true;
    };
    std::size_t at = 0;
    std::uint32_t count;
    if (!u32(at, count)) return std::nullopt;
    std::vector<ScriptFile> files;
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uint32_t pl, bl;
        if (!u32(at, pl) || at + pl > s.size()) return std::nullopt;
        std::string path = s.substr(at, pl);
        at += pl;
        if (!u32(at, bl) || at + bl > s.size()) return std::nullopt;
        if (path.empty() || path.front() == '/' || path.find("..") != std::string::npos) return std::nullopt;
        files.push_back({std::move(path), s.substr(at, bl)});
        at += bl;
    }
    if (at != s.size()) return std::nullopt;
    return files;
}

} // namespace

ModuleInfo read_module(const std::vector<std::uint8_t>& wasm)
{
    ModuleInfo info;
    static const std::uint8_t kHeader[8] = {0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00};
    if (wasm.size() < 8 || std::memcmp(wasm.data(), kHeader, 8) != 0) {
        info.error = "no WebAssembly header";
        return info;
    }
    Reader r{wasm.data() + 8, wasm.data() + wasm.size()};
    std::vector<std::string> types; // function types, WAMR form
    while (r.ok && r.left() > 0) {
        std::uint8_t id = r.byte();
        std::uint64_t size = r.leb();
        if (!r.ok || size > r.left()) {
            info.error = "a section runs past the end";
            return info;
        }
        Reader s{r.p, r.p + size};
        r.skip(size);
        switch (id) {
        case 0: { // custom
            std::string name = s.str();
            std::string payload(reinterpret_cast<const char*>(s.p), s.left());
            if (!s.ok) break;
            if (name == "gtasamf.api") info.api_section = info.api_section.value_or("") + payload;
            else if (name == "gtasamf.script") info.script_section = payload;
            else if (name == "gtasamf.files") {
                info.files = parse_files(payload);
                info.files_malformed = !info.files;
            } else if (name == "target_features") {
                Reader t{s.p, s.end};
                std::uint64_t n = t.leb();
                for (std::uint64_t i = 0; i < n && t.ok; ++i) {
                    char prefix = static_cast<char>(t.byte());
                    std::string feature = t.str();
                    if (t.ok) info.target_features.push_back(std::string(1, prefix) + feature);
                }
            }
            break;
        }
        case 1: { // types
            std::uint64_t n = s.leb();
            for (std::uint64_t i = 0; i < n && s.ok; ++i) {
                if (s.byte() != 0x60) {
                    s.ok = false;
                    break;
                }
                std::string sig = "(";
                std::uint64_t np = s.leb();
                for (std::uint64_t k = 0; k < np && s.ok; ++k) sig += wamr_char(s.byte());
                sig += ")";
                std::uint64_t nr = s.leb();
                for (std::uint64_t k = 0; k < nr && s.ok; ++k) sig += wamr_char(s.byte());
                types.push_back(sig);
            }
            break;
        }
        case 2: { // imports
            std::uint64_t n = s.leb();
            for (std::uint64_t i = 0; i < n && s.ok; ++i) {
                ModuleInfo::Import imp;
                imp.module = s.str();
                imp.name = s.str();
                std::uint8_t kind = s.byte();
                if (kind == 0x00) {
                    imp.kind = 'f';
                    std::uint64_t t = s.leb();
                    if (t < types.size()) imp.signature = types[t];
                } else if (kind == 0x01) {
                    imp.kind = 't';
                    s.byte();
                    skip_limits(s, nullptr);
                } else if (kind == 0x02) {
                    imp.kind = 'm';
                    std::uint64_t mn = 0;
                    skip_limits(s, &mn);
                    info.memory_min_pages = mn;
                } else if (kind == 0x03) {
                    imp.kind = 'g';
                    s.byte();
                    s.byte();
                } else if (kind == 0x04) {
                    imp.kind = 'x';
                    s.byte();
                    s.leb();
                    info.has_tag_section = true;
                } else {
                    s.ok = false;
                }
                info.imports.push_back(std::move(imp));
            }
            break;
        }
        case 5: { // memory
            std::uint64_t n = s.leb();
            if (n > 0 && s.ok) {
                std::uint64_t mn = 0;
                skip_limits(s, &mn);
                info.memory_min_pages = mn;
            }
            break;
        }
        case 10: info.has_functions = true; break;
        case 13: info.has_tag_section = true; break;
        default: break;
        }
        if (!s.ok) {
            info.error = "section " + std::to_string(id) + " is malformed";
            return info;
        }
    }
    if (!r.ok) {
        info.error = "truncated";
        return info;
    }
    info.valid = true;
    return info;
}

std::optional<ApiVersion> parse_api_version(std::string_view raw)
{
    // the first "M.m", then the rest must be copies of it
    std::size_t dot = raw.find('.');
    if (dot == 0 || dot == std::string_view::npos) return std::nullopt;
    std::size_t end = dot + 1;
    while (end < raw.size() && raw[end] >= '0' && raw[end] <= '9') ++end;
    if (end == dot + 1) return std::nullopt;
    // a repeat starts where the next major starts: digits until the next '.', so cut at the length of
    // one copy when the whole string is copies of the shortest prefix that parses
    for (std::size_t len = dot + 2; len <= raw.size(); ++len) {
        if (raw.size() % len != 0) continue;
        std::string_view one = raw.substr(0, len);
        bool all = true;
        for (std::size_t at = len; at < raw.size(); at += len)
            if (raw.substr(at, len) != one) {
                all = false;
                break;
            }
        if (!all) continue;
        std::size_t d = one.find('.');
        if (d == std::string_view::npos || d == 0 || d + 1 >= one.size()) continue;
        ApiVersion v;
        int* parts[2] = {&v.major, &v.minor};
        std::string_view pieces[2] = {one.substr(0, d), one.substr(d + 1)};
        bool ok = true;
        for (int i = 0; i < 2; ++i) {
            if (pieces[i].empty() || pieces[i].size() > 4) ok = false;
            int value = 0;
            for (char c : pieces[i]) {
                if (c < '0' || c > '9') ok = false;
                value = value * 10 + (c - '0');
            }
            *parts[i] = value;
        }
        if (ok) return v;
    }
    return std::nullopt;
}

bool api_compatible(ApiVersion mod, ApiVersion core)
{
    return mod.major == core.major && mod.minor <= core.minor;
}

bool valid_id(std::string_view id)
{
    if (id.empty() || id.size() > 64) return false;
    return std::all_of(id.begin(), id.end(), [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-';
    });
}

bool valid_setting_name(std::string_view name)
{
    if (name.empty() || name.size() > 64) return false;
    return std::all_of(name.begin(), name.end(), [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' ||
               c == '.';
    });
}

std::optional<ModIni> parse_ini(std::string_view text, std::string* error)
{
    ModIni ini;
    std::string section;
    std::size_t at = 0;
    while (at <= text.size()) {
        std::size_t nl = text.find('\n', at);
        std::string_view raw = text.substr(at, nl == std::string_view::npos ? std::string_view::npos : nl - at);
        at = nl == std::string_view::npos ? text.size() + 1 : nl + 1;
        if (raw.size() > 2048) { // room for a 1024-character description and its key
            if (error) *error = "a line is longer than 2 KiB";
            return std::nullopt;
        }
        std::string line = trim(raw);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            section = trim(std::string_view(line).substr(1, line.size() - 2));
            continue;
        }
        auto eq = line.find('=');
        if (section != "mod" || eq == std::string::npos) continue;
        std::string key = trim(std::string_view(line).substr(0, eq));
        std::string value = line.substr(eq + 1);
        auto c = value.find_first_of(";#");
        if (c != std::string::npos) value = value.substr(0, c);
        value = trim(value);
        if (key == "id") ini.id = value;
        else if (key == "name") ini.name = value;
        else if (key == "author") ini.author = value;
        else if (key == "version") ini.version = value;
        else if (key == "description") ini.description = value;
        else if (key == "homepage") ini.homepage = value;
        else if (key == "language") ini.language = value;
        else if (key == "entry") ini.entry = value;
        else if (key == "api") ini.api = value;
    }
    return ini;
}

namespace {

CheckResult fail(std::string reason)
{
    CheckResult r;
    r.reason = std::move(reason);
    return r;
}

std::string fmt_version(ApiVersion v) { return std::to_string(v.major) + "." + std::to_string(v.minor); }

// "language=lua\nentry=main.lua\n"
bool parse_script_section(const std::string& s, std::string& language, std::string& entry)
{
    std::size_t at = 0;
    while (at < s.size()) {
        std::size_t nl = s.find('\n', at);
        std::string line = s.substr(at, nl == std::string::npos ? std::string::npos : nl - at);
        at = nl == std::string::npos ? s.size() : nl + 1;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = trim(std::string_view(line).substr(0, eq)), v = trim(std::string_view(line).substr(eq + 1));
        if (k == "language") language = v;
        else if (k == "entry") entry = v;
    }
    return !language.empty() && !entry.empty();
}

std::optional<ModKind> language_kind(const std::string& l)
{
    if (l == "lua") return ModKind::Lua;
    if (l == "javascript") return ModKind::JavaScript;
    return std::nullopt;
}

bool has_file(const std::vector<ScriptFile>& files, const std::string& path)
{
    return std::any_of(files.begin(), files.end(), [&](const ScriptFile& f) { return f.path == path; });
}

} // namespace

CheckResult check_mod(const ModFolder& folder, ApiVersion core, const ImportLookup& imports, bool dev_mode)
{
    // mod.ini
    if (!folder.ini_text) return fail("no mod.ini");
    std::string err;
    auto ini = parse_ini(*folder.ini_text, &err);
    if (!ini) return fail("mod.ini: " + err);
    if (!valid_id(ini->id)) return fail("mod.ini: id is missing or invalid (1-64 of a-z 0-9 . _ -)");
    if (folder.folder_name != ini->id)
        return fail("the folder name (" + folder.folder_name + ") isn't the mod's id (" + ini->id + ")");
    if (ini->name.empty()) return fail("mod.ini: name is required");
    struct Field {
        const char* key;
        const std::string* value;
        std::size_t max;
    } fields[] = {{"name", &ini->name, 256},       {"author", &ini->author, 256},
                  {"version", &ini->version, 256}, {"homepage", &ini->homepage, 256},
                  {"description", &ini->description, 1024}};
    for (const Field& f : fields)
        if (f.value->size() > f.max)
            return fail(std::string("mod.ini: ") + f.key + " is longer than " + std::to_string(f.max) + " characters");

    CheckResult ok;
    ok.manifest.ini = *ini;

    // developer mode: loose scripts in src/ override everything else
    if (dev_mode && folder.loose && !folder.loose->empty()) {
        auto kind = language_kind(ini->language);
        auto api = parse_api_version(ini->api);
        if (!kind || ini->entry.empty() || !api)
            return fail("developer mode: mod.ini needs language, entry and api for loose scripts");
        if (!api_compatible(*api, core))
            return fail("targets host interface " + fmt_version(*api) + "; this gtasamf offers " + fmt_version(core));
        if (!has_file(*folder.loose, ini->entry))
            return fail("developer mode: the entry script " + ini->entry + " isn't in src/");
        ok.manifest.kind = *kind;
        ok.manifest.api = *api;
        ok.manifest.entry = ini->entry;
        ok.manifest.files = *folder.loose;
        ok.manifest.loose = true;
        ok.ok = true;
        return ok;
    }

    // mod.wasm
    if (!folder.wasm) return fail("no mod.wasm");
    if (folder.wasm_size > kMaxModuleBytes) return fail("mod.wasm is larger than 8 MiB");
    ModuleInfo info = read_module(*folder.wasm);
    if (!info.valid) return fail("mod.wasm isn't a WebAssembly module (" + info.error + ")");
    if (!info.api_section) return fail("no gtasamf.api section: not built against the gtasamf header");
    auto api = parse_api_version(*info.api_section);
    if (!api) return fail("the gtasamf.api section isn't a version");
    if (!api_compatible(*api, core))
        return fail("targets host interface " + fmt_version(*api) + "; this gtasamf offers " + fmt_version(core));
    ok.manifest.api = *api;

    if (info.script_section) { // a script mod: gtasamf-pack output
        std::string language, entry;
        parse_script_section(*info.script_section, language, entry);
        auto kind = language_kind(language);
        if (!kind) return fail("gtasamf.script: language must be lua or javascript");
        if (entry.empty()) return fail("gtasamf.script: no entry script");
        if (!info.files || info.files_malformed) return fail("gtasamf.files is missing or malformed");
        if (!has_file(*info.files, entry))
            return fail("gtasamf.script: the entry script " + entry + " isn't in gtasamf.files");
        ok.manifest.kind = *kind;
        ok.manifest.entry = entry;
        ok.manifest.files = *info.files;
        ok.ok = true;
        return ok;
    }

    // a compiled mod: the feature set, the imports, the memory
    static const char* kUnsupported[] = {"simd128", "relaxed-simd", "atomics", "exception-handling",
                                         "tail-call", "multimemory", "memory64", "gc",
                                         "extended-const"}; // reference-types are supported (Rust, clang >= 19)
    for (const std::string& f : info.target_features) {
        if (f.empty() || f[0] != '+') continue;
        std::string name = f.substr(1);
        for (const char* u : kUnsupported)
            if (name == u) return fail("uses a WebAssembly feature gtasamf doesn't support: " + name);
    }
    if (info.has_tag_section) return fail("uses exception handling, which compiled mods can't");
    for (const ModuleInfo::Import& imp : info.imports) {
        if (imp.module != "gtasamf")
            return fail("imports " + imp.module + "." + imp.name + ": mods may import only from gtasamf");
        if (imp.kind != 'f') return fail("imports gtasamf." + imp.name + " that isn't a function");
        auto want = imports ? imports(imp.name) : std::nullopt;
        if (!want) return fail("imports gtasamf." + imp.name + ", which the host interface doesn't define");
        if (*want != imp.signature)
            return fail("imports gtasamf." + imp.name + " as " + imp.signature + "; the host interface defines " + *want);
    }
    if (info.memory_min_pages && *info.memory_min_pages > kMaxMemoryPages)
        return fail("asks for " + std::to_string(*info.memory_min_pages) +
                    " pages of memory at start; the limit is 256 (16 MiB)");
    ok.manifest.kind = ModKind::Compiled;
    ok.manifest.wasm = *folder.wasm;
    ok.ok = true;
    return ok;
}

} // namespace gtasamf::mods
