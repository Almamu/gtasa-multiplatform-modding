// Spec 008: finding packs and classifying their files (contracts/pack-format.md).
#include "common/resources/packs.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <map>
#include <sstream>
#include <system_error>

namespace gtasamf::resources {
namespace fs = std::filesystem;
namespace {

std::string lower(std::string_view s)
{
    std::string out(s);
    for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

bool ends_with(std::string_view s, std::string_view tail)
{
    return s.size() >= tail.size() && s.substr(s.size() - tail.size()) == tail;
}

std::string_view trim(std::string_view s)
{
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);
    return s;
}

constexpr std::string_view kVisual[] = {".dff", ".txd", ".col", ".ifp"};
constexpr std::string_view kData[] = {".dat", ".ide", ".ipl", ".cfg", ".zon", ".scm", ".rrr", ".gxt", ".fxp", ".fxs"};

bool is_visual(std::string_view name)
{
    for (std::string_view e : kVisual)
        if (ends_with(name, e)) return true;
    return false;
}
bool is_data(std::string_view name)
{
    for (std::string_view e : kData)
        if (ends_with(name, e)) return true;
    return false;
}

// "Bank_003" → 3 (prefix compared without case), else 0
int numbered(std::string_view part, std::string_view prefix)
{
    if (part.size() <= prefix.size() || lower(part.substr(0, prefix.size())) != lower(prefix)) return 0;
    int n = 0;
    for (char c : part.substr(prefix.size())) {
        if (c < '0' || c > '9' || n > 99999) return 0;
        n = n * 10 + (c - '0');
    }
    return n;
}

std::string stem_of(std::string_view name)
{
    std::size_t dot = name.rfind('.');
    return std::string(dot == std::string_view::npos ? name : name.substr(0, dot));
}

// Classifies one file of a pack by its path relative to the pack ('/'-separated, original case).
// Returns the asset, or nothing with the problem to report (empty problem: silently ignored).
std::optional<AssetFile> classify(const std::string& rel, std::string& problem)
{
    const std::string low = lower(rel);
    if (low == "pack.ini") return std::nullopt;
    std::vector<std::string> parts;
    std::size_t start = 0;
    for (std::size_t i = 0; i <= low.size(); ++i)
        if (i == low.size() || low[i] == '/') {
            parts.push_back(low.substr(start, i - start));
            start = i + 1;
        }
    const std::string& name = parts.back();
    AssetFile a;

    // audio: audio/sfx/<pak>/bank_nnn/sound_nnn.(wav|ogg), audio/streams/<pak>/track_nnn.(ogg|wav)
    if (parts.size() >= 2 && parts[0] == "audio") {
        const bool audio_ext = ends_with(name, ".wav") || ends_with(name, ".ogg");
        if (parts.size() == 5 && parts[1] == "sfx" && audio_ext) {
            a.kind = AssetKind::Sound;
            a.pak = parts[2];
            a.bank = numbered(parts[3], "bank_");
            a.sound = numbered(stem_of(name), "sound_");
            if (a.bank > 0 && a.sound > 0) {
                a.key = "sfx|" + a.pak + "|" + std::to_string(a.bank) + "|" + std::to_string(a.sound);
                return a;
            }
        }
        if (parts.size() == 4 && parts[1] == "streams" && audio_ext) {
            a.kind = AssetKind::Track;
            a.pak = parts[2];
            a.track = numbered(stem_of(name), "track_");
            if (a.track > 0) {
                a.key = "stream|" + a.pak + "|" + std::to_string(a.track);
                return a;
            }
        }
        problem = "unknown-file";
        return std::nullopt;
    }
    if (is_data(name)) {
        problem = "data-file-not-supported";
        return std::nullopt;
    }
    if (!is_visual(name)) {
        problem = "unknown-file";
        return std::nullopt;
    }
    // an archive entry: the parent folder is named like an archive (…/x.img/name)
    if (parts.size() >= 2 && ends_with(parts[parts.size() - 2], ".img")) {
        std::size_t dot = name.rfind('.');
        if (name.size() > 23 || dot > 20) {
            problem = "name-too-long";
            return std::nullopt;
        }
        a.kind = AssetKind::Archive;
        a.entry = name;
        a.archive = low.substr(0, low.size() - name.size() - 1);
        a.key = a.archive + "|" + a.entry;
        return a;
    }
    a.kind = AssetKind::Loose;
    a.key = low;
    return a;
}

} // namespace

std::string normalise_path(std::string_view path)
{
    std::string out;
    out.reserve(path.size());
    for (char c : path) out.push_back(c == '\\' ? '/' : static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    while (out.rfind("./", 0) == 0) out.erase(0, 2);
    while (!out.empty() && out.front() == '/') out.erase(0, 1);
    std::string squeezed; // "a//b" → "a/b"
    for (char c : out)
        if (!(c == '/' && !squeezed.empty() && squeezed.back() == '/')) squeezed.push_back(c);
    return squeezed;
}

bool parse_pack_ini(std::string_view text, Entry& entry)
{
    std::string section;
    std::map<std::string, std::string> kv;
    std::istringstream in{std::string(text)};
    std::string line;
    bool first = true;
    while (std::getline(in, line)) {
        if (first && line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3);
        first = false;
        std::string_view l = trim(line);
        if (l.empty() || l.front() == ';' || l.front() == '#') continue;
        if (l.front() == '[') {
            if (l.back() != ']') return false;
            section = lower(trim(l.substr(1, l.size() - 2)));
            continue;
        }
        std::size_t eq = l.find('=');
        if (eq == std::string_view::npos) return false;
        if (section == "pack") kv[lower(trim(l.substr(0, eq)))] = std::string(trim(l.substr(eq + 1)));
    }
    auto take = [&](const char* key, std::size_t limit, std::string& out) {
        auto it = kv.find(key);
        if (it != kv.end() && !it->second.empty()) out = it->second.substr(0, limit);
    };
    take("name", 64, entry.name);
    take("author", 256, entry.author);
    take("version", 32, entry.version);
    take("description", 1024, entry.description);
    return true;
}

void scan(Entry& entry)
{
    entry.files.clear();
    entry.problems.clear();
    std::error_code ec;
    std::vector<std::pair<std::string, fs::path>> found; // relative path, file
    for (fs::recursive_directory_iterator it(entry.folder, fs::directory_options::skip_permission_denied, ec), end;
         !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        found.emplace_back(fs::relative(it->path(), entry.folder, ec).generic_string(), it->path());
    }
    std::sort(found.begin(), found.end()); // byte-wise path order: the first of two same keys wins
    std::map<std::string, bool> seen;
    for (const auto& [rel, path] : found) {
        if (lower(rel) == "pack.ini") {
            std::ifstream f(path, std::ios::binary);
            std::ostringstream s;
            s << f.rdbuf();
            if (s.str().size() <= 16 * 1024) parse_pack_ini(s.str(), entry);
            continue;
        }
        std::string problem;
        std::optional<AssetFile> a = classify(rel, problem);
        if (!a) {
            if (!problem.empty()) entry.problems.push_back({rel, problem});
            continue;
        }
        if (seen.count(a->key)) {
            entry.problems.push_back({rel, "duplicate"});
            continue;
        }
        seen[a->key] = true;
        a->path = path;
        a->size = static_cast<std::uint64_t>(fs::file_size(path, ec));
        entry.files.push_back(std::move(*a));
    }
}

std::vector<Entry> discover(const fs::path& packs_dir, const std::vector<ModResources>& mods)
{
    std::vector<Entry> out;
    std::error_code ec;
    std::vector<fs::path> folders;
    for (fs::directory_iterator it(packs_dir, ec), end; !ec && it != end; it.increment(ec))
        if (it->is_directory(ec)) folders.push_back(it->path());
    std::sort(folders.begin(), folders.end());
    for (const fs::path& f : folders) {
        Entry e;
        e.id = f.filename().string();
        e.folder = f;
        e.name = e.id;
        scan(e);
        out.push_back(std::move(e));
    }
    for (const ModResources& m : mods) {
        if (!fs::is_directory(m.resources, ec)) continue;
        Entry e;
        e.id = "mod:" + m.id;
        e.is_mod = true;
        e.folder = m.resources;
        e.name = m.name.empty() ? m.id : m.name;
        e.author = m.author;
        e.version = m.version;
        e.description = m.description;
        scan(e);
        out.push_back(std::move(e));
    }
    return out;
}

} // namespace gtasamf::resources
