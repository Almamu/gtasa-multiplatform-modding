// gtasamf-pack: packs a script mod's folder into its mod.wasm (spec 006, research R16;
// contracts/mod-package.md "Script mods"). The module has no functions, only three custom sections:
//   gtasamf.api     the host interface version ("1.0")
//   gtasamf.script  "language=<lua|javascript>\nentry=<path>\n"
//   gtasamf.files   u32 count, then per file: u32 path length, path, u32 size, the bytes (little endian)
// C++17, no dependencies, so script authors need no WebAssembly toolchain.
//
// usage: gtasamf-pack <scripts folder> --ini <mod.ini> --language lua|javascript --entry <path>
//                     -o <mod.wasm>
// (--language and --entry default to mod.ini's `language` and `entry` keys.)

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "gtasamf/mod/gtasamf.h" // GTASAMF_API_VERSION_STRING

namespace fs = std::filesystem;

namespace {

constexpr std::uint64_t kMaxTotal = 8u * 1024 * 1024; // the mod.wasm limit (data-model.md)

[[noreturn]] void die(const std::string& msg)
{
    std::fprintf(stderr, "gtasamf-pack: %s\n", msg.c_str());
    std::exit(1);
}

std::string trim(std::string s)
{
    const char* ws = " \t\r\n";
    s.erase(0, s.find_first_not_of(ws));
    s.erase(s.find_last_not_of(ws) + 1);
    return s;
}

// The [mod] section of mod.ini (key = value, ';' or '#' comments).
std::map<std::string, std::string> read_ini(const fs::path& p)
{
    std::ifstream in(p);
    if (!in) die("can't read " + p.string());
    std::map<std::string, std::string> kv;
    std::string line, section;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            section = trim(line.substr(1, line.size() - 2));
            continue;
        }
        auto eq = line.find('=');
        if (section != "mod" || eq == std::string::npos) continue;
        std::string value = line.substr(eq + 1);
        auto c = value.find_first_of(";#");
        if (c != std::string::npos) value = value.substr(0, c);
        kv[trim(line.substr(0, eq))] = trim(value);
    }
    return kv;
}

bool valid_id(const std::string& id)
{
    if (id.empty() || id.size() > 64) return false;
    return std::all_of(id.begin(), id.end(), [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-';
    });
}

void leb(std::vector<std::uint8_t>& out, std::uint64_t v)
{
    do {
        std::uint8_t b = v & 0x7f;
        v >>= 7;
        out.push_back(v ? (b | 0x80) : b);
    } while (v);
}

void u32le(std::vector<std::uint8_t>& out, std::uint32_t v)
{
    for (int i = 0; i < 4; ++i) out.push_back(static_cast<std::uint8_t>(v >> (8 * i)));
}

void custom_section(std::vector<std::uint8_t>& module, const std::string& name,
                    const std::vector<std::uint8_t>& payload)
{
    std::vector<std::uint8_t> body;
    leb(body, name.size());
    body.insert(body.end(), name.begin(), name.end());
    body.insert(body.end(), payload.begin(), payload.end());
    module.push_back(0); // custom section id
    leb(module, body.size());
    module.insert(module.end(), body.begin(), body.end());
}

} // namespace

int main(int argc, char** argv)
{
    fs::path folder, ini, out;
    std::string language, entry;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto next = [&](const char* what) -> std::string {
            if (i + 1 >= argc) die(std::string("missing value for ") + what);
            return argv[++i];
        };
        if (a == "-o") out = next("-o");
        else if (a == "--ini") ini = next("--ini");
        else if (a == "--language") language = next("--language");
        else if (a == "--entry") entry = next("--entry");
        else if (a == "-h" || a == "--help") {
            std::puts("usage: gtasamf-pack <scripts folder> --ini <mod.ini> [--language lua|javascript] "
                      "[--entry <path>] -o <mod.wasm>");
            return 0;
        } else if (folder.empty()) folder = a;
        else die("unexpected argument: " + a);
    }
    if (folder.empty() || out.empty()) die("usage: gtasamf-pack <folder> --ini <mod.ini> -o <mod.wasm>");
    if (ini.empty()) ini = folder / "mod.ini";

    auto kv = read_ini(ini);
    if (!valid_id(kv["id"])) die("mod.ini: id must be 1-64 of [a-z0-9._-]");
    if (kv["name"].empty()) die("mod.ini: name is required");
    if (language.empty()) language = kv["language"];
    if (entry.empty()) entry = kv["entry"];
    if (language != "lua" && language != "javascript") die("language must be lua or javascript");
    if (entry.empty()) die("an entry script is required (--entry or mod.ini entry)");

    // the scripts: every regular file under the folder, by relative path with '/'
    std::vector<std::pair<std::string, std::vector<std::uint8_t>>> files;
    std::uint64_t total = 0;
    const fs::path root = fs::weakly_canonical(folder);
    if (!fs::is_directory(root)) die("not a folder: " + folder.string());
    for (auto& e : fs::recursive_directory_iterator(root)) {
        if (!e.is_regular_file()) continue;
        fs::path canon = fs::weakly_canonical(e.path());
        auto rel = canon.lexically_relative(root);
        std::string r = rel.generic_string();
        if (r.empty() || r.rfind("..", 0) == 0 || rel.is_absolute()) die("file outside the folder: " + r);
        if (canon == fs::weakly_canonical(ini)) continue; // mod.ini isn't a script
        std::ifstream in(canon, std::ios::binary);
        std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(in)), {});
        total += bytes.size() + r.size() + 8;
        if (total > kMaxTotal) die("the scripts exceed 8 MiB");
        files.emplace_back(r, std::move(bytes));
    }
    std::sort(files.begin(), files.end());
    if (std::none_of(files.begin(), files.end(), [&](auto& f) { return f.first == entry; }))
        die("the entry script " + entry + " isn't in the folder");

    std::vector<std::uint8_t> module = {0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00};
    const std::string api = GTASAMF_API_VERSION_STRING;
    custom_section(module, "gtasamf.api", std::vector<std::uint8_t>(api.begin(), api.end()));
    const std::string script = "language=" + language + "\nentry=" + entry + "\n";
    custom_section(module, "gtasamf.script", std::vector<std::uint8_t>(script.begin(), script.end()));
    std::vector<std::uint8_t> table;
    u32le(table, static_cast<std::uint32_t>(files.size()));
    for (auto& [path, bytes] : files) {
        u32le(table, static_cast<std::uint32_t>(path.size()));
        table.insert(table.end(), path.begin(), path.end());
        u32le(table, static_cast<std::uint32_t>(bytes.size()));
        table.insert(table.end(), bytes.begin(), bytes.end());
    }
    custom_section(module, "gtasamf.files", table);

    std::ofstream o(out, std::ios::binary);
    if (!o) die("can't write " + out.string());
    o.write(reinterpret_cast<const char*>(module.data()), static_cast<std::streamsize>(module.size()));
    std::printf("gtasamf-pack: %s: %s, %zu file(s), entry %s, %zu bytes\n", out.string().c_str(),
                language.c_str(), files.size(), entry.c_str(), module.size());
    return 0;
}
