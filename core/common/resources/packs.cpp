// Spec 008: finding packs and classifying their files (contracts/pack-format.md).
#include "common/resources/packs.h"
#include "common/resources/path_text.h"

#include "common/resources/img_directory.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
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

// The game's sound paks (audio/SFX) and stream paks (audio/streams), as modloader recognises them.
constexpr std::string_view kSfxPaks[] = {"feet", "genrl", "pain_a", "script", "spc_ea",
                                         "spc_fa", "spc_ga", "spc_na", "spc_pa"};
constexpr std::string_view kStreamPaks[] = {"aa", "adverts", "ambience", "beats", "ch", "co", "cr", "cutscene",
                                            "ds", "hc", "mh", "mr", "nj", "re", "rg", "tk"};

template <std::size_t N>
bool one_of(std::string_view s, const std::string_view (&list)[N])
{
    for (std::string_view x : list)
        if (s == x) return true;
    return false;
}

// Classifies one file of an entry by its path relative to the entry ('/'-separated, original case).
// Returns the asset (with `warning` set for a problem that doesn't stop it), or nothing with the
// problem to report (empty problem: silently ignored).
std::optional<AssetFile> classify(const std::string& rel, std::string& problem, std::string& warning)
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
    const std::string parent = parts.size() >= 2 ? parts[parts.size() - 2] : std::string();
    AssetFile a;

    // audio, by the last folders' names wherever they are (audio/sfx/GENRL/Bank_003/sound_012.wav or
    // My Sounds/GENRL/Bank_3/sound_12.wav): <pak>/bank_n/sound_n.(wav|ogg), <pak>/track_n.(ogg|wav)
    if (ends_with(name, ".wav") || ends_with(name, ".ogg")) {
        a.bank = numbered(parent, "bank_");
        a.sound = numbered(stem_of(name), "sound_");
        if (a.bank > 0 && a.sound > 0) {
            a.kind = AssetKind::Sound;
            a.pak = parts.size() >= 3 ? parts[parts.size() - 3] : std::string();
            if (!one_of(a.pak, kSfxPaks)) { // modloader's rule: GENRL, with a warning
                a.pak = "genrl";
                warning = "pak-assumed-genrl";
            }
            a.key = "sfx|" + a.pak + "|" + std::to_string(a.bank) + "|" + std::to_string(a.sound);
            return a;
        }
        a.track = numbered(stem_of(name), "track_");
        if (a.track > 0 && one_of(parent, kStreamPaks)) {
            a.kind = AssetKind::Track;
            a.pak = parent;
            a.key = "stream|" + a.pak + "|" + std::to_string(a.track);
            return a;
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
    // the archives the game keeps apart from its name lookup: their entries go in a folder named
    // like them (player.img/coach.dff: clothes; cuts.img: cutscenes)
    const bool player = parent == "player.img" || parent == "player_img";
    if (player || parent == "cuts.img") {
        std::size_t dot = name.rfind('.');
        if (name.size() > 23 || dot > 20) {
            problem = "name-too-long";
            return std::nullopt;
        }
        a.kind = AssetKind::Archive;
        a.entry = name;
        a.archive = player ? "player.img" : "cuts.img";
        a.key = a.archive + "|" + a.entry;
        return a;
    }
    // anything else by its name (any folder, an x.img folder included): the slot the game gives that
    // name, or a loose file of that name
    a.kind = AssetKind::Named;
    a.entry = name;
    a.key = "name|" + name;
    return a;
}

// '*' and '?' wildcards, both sides lower case
bool wildcard(std::string_view pattern, std::string_view s)
{
    std::size_t p = 0, i = 0, star = std::string_view::npos, mark = 0;
    while (i < s.size()) {
        if (p < pattern.size() && (pattern[p] == '?' || pattern[p] == s[i])) {
            ++p;
            ++i;
        } else if (p < pattern.size() && pattern[p] == '*') {
            star = p++;
            mark = i;
        } else if (star != std::string_view::npos) {
            p = star + 1;
            i = ++mark;
        } else {
            return false;
        }
    }
    while (p < pattern.size() && pattern[p] == '*') ++p;
    return p == pattern.size();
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

namespace {

std::string read_text(const fs::path& p, std::size_t limit)
{
    std::ifstream f(p, std::ios::binary);
    std::string s(limit + 1, '\0');
    f.read(s.data(), static_cast<std::streamsize>(s.size()));
    s.resize(static_cast<std::size_t>(f.gcount()));
    return s.size() > limit ? std::string() : s;
}

std::string file_name_of(std::string_view path)
{
    const std::string n = normalise_path(path);
    const std::size_t slash = n.rfind('/');
    return slash == std::string::npos ? n : n.substr(slash + 1);
}

// modloader's loader lines in a .txt file ("IMG DATA/MAPS/x.IMG", "IDE DATA/MAPS/x.ide"): the file names
// they give, in order
void loader_lines(const std::string& text, std::vector<std::string>& img, std::vector<std::string>& ide)
{
    std::istringstream in(text);
    std::string line;
    while (std::getline(in, line)) {
        std::string_view l = trim(line);
        if (l.size() < 5 || (l[3] != ' ' && l[3] != '\t')) continue;
        const std::string tag = lower(l.substr(0, 3));
        const std::string target = file_name_of(trim(l.substr(4)));
        if (target.empty()) continue;
        if (tag == "img" && ends_with(target, ".img")) img.push_back(target);
        if (tag == "ide" && ends_with(target, ".ide")) ide.push_back(target);
    }
}

struct Candidate {
    AssetFile file;
    std::string rel;    // the file (for an archive's entry: the archive), for the order and problems
    int rank = 0;       // 0: a loose file; then archives: gta3.img, gta_int.img, IMG-line order, others
};

} // namespace

void scan(Entry& entry)
{
    entry.files.clear();
    entry.problems.clear();
    entry.not_served = entry.archives = entry.archive_shadowed = 0;
    std::error_code ec;
    std::vector<std::pair<std::string, fs::path>> found; // relative path, file
    for (fs::recursive_directory_iterator it(entry.folder, fs::directory_options::skip_permission_denied, ec), end;
         !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        found.emplace_back(utf8_generic(fs::relative(it->path(), entry.folder, ec)), it->path());
    }
    std::sort(found.begin(), found.end()); // byte-wise path order: the first of two same keys wins

    // the loader lines first: they say which .ide files load and the archives' order
    std::vector<std::string> img_lines, ide_lines;
    for (const auto& [rel, path] : found)
        if (ends_with(lower(rel), ".txt")) loader_lines(read_text(path, 256 * 1024), img_lines, ide_lines);
    auto archive_rank = [&](const std::string& name) {
        if (name == "gta3.img") return 1; // the order the game registers them in: the first keeps a name
        if (name == "gta_int.img") return 2;
        for (std::size_t i = 0; i < img_lines.size(); ++i)
            if (img_lines[i] == name) return 3 + int(i);
        return 1000;
    };

    std::vector<Candidate> cands;
    auto not_served = [&](const std::string& rel, const std::string& problem) {
        // a modloader mod holds much gtasamf doesn't serve (scripts, data, readmes): counted
        if (entry.is_modloader && (problem == "unknown-file" || problem == "data-file-not-supported"))
            ++entry.not_served;
        else if (!problem.empty())
            entry.problems.push_back({rel, problem});
    };
    for (const auto& [rel, path] : found) {
        const std::string low = lower(rel);
        if (low == "pack.ini") {
            const std::string text = read_text(path, 16 * 1024);
            if (!text.empty()) parse_pack_ini(text, entry);
            continue;
        }
        const std::string name = file_name_of(low);
        if (ends_with(low, ".txt")) { // readmes and loader lines: nothing to serve
            if (entry.is_modloader) ++entry.not_served;
            continue;
        }
        if (ends_with(low, ".ide")) {
            if (std::find(ide_lines.begin(), ide_lines.end(), name) == ide_lines.end()) {
                not_served(rel, "data-file-not-supported"); // only IDE files a loader line names
                continue;
            }
            Candidate c;
            c.file.kind = AssetKind::Ide;
            c.file.entry = name;
            c.file.key = "ide|" + entry.id + "|" + low; // each entry's own: they all load
            c.file.path = path;
            c.file.size = static_cast<std::uint64_t>(fs::file_size(path, ec));
            c.rel = rel;
            cands.push_back(std::move(c));
            continue;
        }
        if (ends_with(low, ".img")) {
            // an archive: its entries by name, served from inside it (player.img's kept apart)
            std::optional<ImgDirectory> dir = read_img_directory(path);
            if (!dir) {
                entry.problems.push_back({rel, "archive-unreadable"});
                continue;
            }
            ++entry.archives;
            const bool player = name == "player.img" || name == "player_img.img";
            for (const ImgEntry& e : dir->entries) {
                if (e.name.empty() || e.size == 0 || !is_visual(e.name)) continue;
                Candidate c;
                c.file.kind = player ? AssetKind::Archive : AssetKind::Named;
                c.file.entry = e.name;
                c.file.archive = player ? "player.img" : std::string();
                c.file.key = (player ? "player.img|" : "name|") + e.name;
                c.file.path = path;
                c.file.offset = std::uint64_t(e.posn) * 2048;
                c.file.size = std::uint64_t(e.size) * 2048;
                c.file.in_archive = true;
                c.rel = rel;
                c.rank = archive_rank(name);
                cands.push_back(std::move(c));
            }
            continue;
        }
        std::string problem, warning;
        std::optional<AssetFile> a = classify(rel, problem, warning);
        if (!a) {
            not_served(rel, problem);
            continue;
        }
        if (!warning.empty()) entry.problems.push_back({rel, warning});
        a->path = path;
        a->size = static_cast<std::uint64_t>(fs::file_size(path, ec));
        cands.push_back({std::move(*a), rel, 0});
    }
    // loose files before archives' entries (modloader's rule), then the archives in the game's order;
    // the path order within each
    std::stable_sort(cands.begin(), cands.end(), [](const Candidate& a, const Candidate& b) { return a.rank < b.rank; });
    std::map<std::string, bool> seen;
    for (Candidate& c : cands) {
        if (seen.count(c.file.key)) {
            if (c.file.in_archive) ++entry.archive_shadowed; // common in a big archive pack: counted
            else entry.problems.push_back({c.rel, "duplicate"});
            continue;
        }
        seen[c.file.key] = true;
        entry.files.push_back(std::move(c.file));
    }
}

std::vector<Entry> discover(const fs::path& packs_dir, const std::vector<ModResources>& mods, const fs::path& modloader_dir)
{
    std::vector<Entry> out;
    std::error_code ec;
    std::vector<fs::path> folders;
    for (fs::directory_iterator it(packs_dir, ec), end; !ec && it != end; it.increment(ec))
        if (it->is_directory(ec)) folders.push_back(it->path());
    std::sort(folders.begin(), folders.end());
    for (const fs::path& f : folders) {
        Entry e;
        e.id = utf8(f.filename());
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
    if (!modloader_dir.empty() && fs::is_directory(modloader_dir, ec)) {
        ModloaderConfig cfg;
        {
            std::ifstream f(modloader_dir / "modloader.ini", std::ios::binary);
            if (f) {
                std::ostringstream s;
                s << f.rdbuf();
                cfg = parse_modloader_ini(s.str());
            } else {
                cfg.ignore.push_back("_ignore"); // modloader's own default
            }
        }
        std::vector<Entry> ml;
        for (fs::directory_iterator it(modloader_dir, ec), end; !ec && it != end; it.increment(ec)) {
            if (!it->is_directory(ec)) continue; // files right in modloader/ aren't a mod's (modloader too)
            const std::string folder = utf8(it->path().filename());
            if (folder.empty() || folder.front() == '.') continue; // .data, .profiles: modloader's own
            Entry e;
            e.id = "modloader:" + folder;
            e.is_modloader = true;
            e.folder = it->path();
            e.name = folder;
            e.modloader_priority = cfg.priority_of(lower(folder));
            e.modloader_ignored = e.modloader_priority == 0;
            scan(e);
            ml.push_back(std::move(e));
        }
        std::sort(ml.begin(), ml.end(), [](const Entry& a, const Entry& b) {
            return a.modloader_priority != b.modloader_priority ? a.modloader_priority > b.modloader_priority
                                                                : a.id < b.id;
        });
        for (Entry& e : ml) out.push_back(std::move(e));
    }
    return out;
}

int ModloaderConfig::priority_of(const std::string& mod) const
{
    if (ignore_all) return 0;
    bool included = false;
    for (const std::string& w : include)
        if (wildcard(w, mod)) included = true;
    if (exclude_all && !included) return 0;
    for (const std::string& w : ignore)
        if (wildcard(w, mod)) return 0;
    for (const auto& [name, p] : priority)
        if (name == mod) return p;
    return 50;
}

ModloaderConfig parse_modloader_ini(std::string_view text)
{
    // [Folder.Config] Profile = X; [Profiles.X.Config], [Profiles.X.Priority] name = n,
    // [Profiles.X.IgnoreMods] and [Profiles.X.IncludeMods] one wildcard per line
    std::vector<std::pair<std::string, std::vector<std::string>>> sections;
    std::istringstream in{std::string(text)};
    std::string line;
    bool first = true;
    while (std::getline(in, line)) {
        if (first && line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3);
        first = false;
        std::string_view l = trim(line);
        if (std::size_t c = l.find(';'); c != std::string_view::npos) l = trim(l.substr(0, c));
        if (l.empty() || l.front() == '#') continue;
        if (l.front() == '[' && l.back() == ']') {
            sections.push_back({lower(trim(l.substr(1, l.size() - 2))), {}});
            continue;
        }
        if (!sections.empty()) sections.back().second.emplace_back(l);
    }
    auto kv = [](const std::string& l, std::string& k, std::string& v) {
        std::size_t eq = l.find('=');
        if (eq == std::string::npos) return false;
        k = lower(trim(std::string_view(l).substr(0, eq)));
        v = lower(trim(std::string_view(l).substr(eq + 1)));
        return true;
    };
    std::string profile = "default";
    for (auto& [name, lines] : sections)
        if (name == "folder.config")
            for (const std::string& l : lines) {
                std::string k, v;
                if (kv(l, k, v) && k == "profile" && !v.empty()) profile = v;
            }
    ModloaderConfig cfg;
    const std::string base = "profiles." + profile + ".";
    for (auto& [name, lines] : sections) {
        if (name.rfind(base, 0) != 0) continue;
        const std::string part = name.substr(base.size());
        for (const std::string& l : lines) {
            std::string k, v;
            if (part == "config" && kv(l, k, v)) {
                if (k == "ignoreallmods") cfg.ignore_all = v == "true" || v == "1";
                if (k == "excludeallmods") cfg.exclude_all = v == "true" || v == "1";
            } else if (part == "priority" && kv(l, k, v)) {
                int p = std::atoi(v.c_str());
                cfg.priority.emplace_back(k, std::clamp(p, 0, 100));
            } else if (part == "ignoremods") {
                cfg.ignore.push_back(lower(l));
            } else if (part == "includemods") {
                cfg.include.push_back(lower(l));
            }
        }
    }
    return cfg;
}

std::string named_key(std::string_view path)
{
    const std::string n = normalise_path(path);
    const std::size_t slash = n.rfind('/');
    return "name|" + (slash == std::string::npos ? n : n.substr(slash + 1));
}

} // namespace gtasamf::resources
