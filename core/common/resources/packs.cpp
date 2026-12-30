// Spec 008: finding packs and classifying their files
// (contracts/pack-format.md).
#include "common/resources/packs.h"
#include "common/resources/data_kinds.h"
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

std::string Lower(std::string_view s) {
  std::string out(s);
  for (char &c : out)
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return out;
}

bool EndsWith(std::string_view s, std::string_view tail) {
  return s.size() >= tail.size() && s.substr(s.size() - tail.size()) == tail;
}

std::string_view Trim(std::string_view s) {
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t'))
    s.remove_prefix(1);
  while (!s.empty() &&
         (s.back() == ' ' || s.back() == '\t' || s.back() == '\r'))
    s.remove_suffix(1);
  return s;
}

constexpr std::string_view VISUAL[] = {".dff", ".txd", ".col", ".ifp"};
constexpr std::string_view DATA[] = {".dat", ".ide", ".ipl", ".cfg", ".zon",
                                     ".scm", ".rrr", ".gxt", ".fxp", ".fxs"};

bool IsVisual(std::string_view name) {
  for (std::string_view e : VISUAL)
    if (EndsWith(name, e))
      return true;
  return false;
}
bool IsData(std::string_view name) {
  for (std::string_view e : DATA)
    if (EndsWith(name, e))
      return true;
  return false;
}

// "Bank_003" → 3 (prefix compared without case), else 0
int Numbered(std::string_view part, std::string_view prefix) {
  if (part.size() <= prefix.size() ||
      Lower(part.substr(0, prefix.size())) != Lower(prefix))
    return 0;
  int n = 0;
  for (char c : part.substr(prefix.size())) {
    if (c < '0' || c > '9' || n > 99999)
      return 0;
    n = n * 10 + (c - '0');
  }
  return n;
}

std::string StemOf(std::string_view name) {
  size_t dot = name.rfind('.');
  return std::string(dot == std::string_view::npos ? name
                                                   : name.substr(0, dot));
}

// The game's sound paks (audio/SFX) and stream paks (audio/streams), as
// modloader recognises them.
constexpr std::string_view SFX_PAKS[] = {"feet",   "genrl",  "pain_a",
                                         "script", "spc_ea", "spc_fa",
                                         "spc_ga", "spc_na", "spc_pa"};
constexpr std::string_view STREAM_PAKS[] = {
    "aa", "adverts", "ambience", "beats", "ch", "co", "cr", "cutscene",
    "ds", "hc",      "mh",       "mr",    "nj", "re", "rg", "tk"};

template <size_t N>
bool OneOf(std::string_view s, const std::string_view (&list)[N]) {
  for (std::string_view x : list)
    if (s == x)
      return true;
  return false;
}

// Classifies one file of an entry by its path relative to the entry
// ('/'-separated, original case). Returns the asset (with `warning` set for a
// problem that doesn't stop it), or nothing with the problem to report (empty
// problem: silently ignored).
std::optional<CAssetFile> Classify(const std::string &rel, std::string &problem,
                                   std::string &warning) {
  const std::string low = Lower(rel);
  if (low == "pack.ini")
    return std::nullopt;
  std::vector<std::string> parts;
  size_t start = 0;
  for (size_t i = 0; i <= low.size(); ++i)
    if (i == low.size() || low[i] == '/') {
      parts.push_back(low.substr(start, i - start));
      start = i + 1;
    }
  const std::string &name = parts.back();
  const std::string parent =
      parts.size() >= 2 ? parts[parts.size() - 2] : std::string();
  CAssetFile a;

  // audio, by the last folders' names wherever they are
  // (audio/sfx/GENRL/Bank_003/sound_012.wav or My
  // Sounds/GENRL/Bank_3/sound_12.wav): <pak>/bank_n/sound_n.(wav|ogg),
  // <pak>/track_n.(ogg|wav)
  if (EndsWith(name, ".wav") || EndsWith(name, ".ogg")) {
    a.m_nBank = Numbered(parent, "bank_");
    a.m_nSound = Numbered(StemOf(name), "sound_");
    if (a.m_nBank > 0 && a.m_nSound > 0) {
      a.m_Kind = ASSET_SOUND;
      a.m_Pak = parts.size() >= 3 ? parts[parts.size() - 3] : std::string();
      if (!OneOf(a.m_Pak,
                 SFX_PAKS)) { // modloader's rule: GENRL, with a warning
        a.m_Pak = "genrl";
        warning = "pak-assumed-genrl";
      }
      a.m_Key = "sfx|" + a.m_Pak + "|" + std::to_string(a.m_nBank) + "|" +
                std::to_string(a.m_nSound);
      return a;
    }
    a.m_nTrack = Numbered(StemOf(name), "track_");
    if (a.m_nTrack > 0 && OneOf(parent, STREAM_PAKS)) {
      a.m_Kind = ASSET_TRACK;
      a.m_Pak = parent;
      a.m_Key = "stream|" + a.m_Pak + "|" + std::to_string(a.m_nTrack);
      return a;
    }
    problem = "unknown-file";
    return std::nullopt;
  }
  if (IsData(name)) {
    // spec 009: a data file by its name, where the game opens (or streams) it;
    // the kinds it leaves out stay reported
    if (CDataKinds::RuleOf(name) == DATA_RULE_NONE) {
      problem = "data-file-not-supported";
      return std::nullopt;
    }
    a.m_Kind = ASSET_DATA;
    a.m_Entry = name;
    a.m_Key = "name|" + name;
    return a;
  }
  if (!IsVisual(name)) {
    problem = "unknown-file";
    return std::nullopt;
  }
  // the archives the game keeps apart from its name lookup: their entries go in
  // a folder named like them (player.img/coach.dff: clothes; cuts.img:
  // cutscenes)
  const bool player = parent == "player.img" || parent == "player_img";
  if (player || parent == "cuts.img") {
    size_t dot = name.rfind('.');
    if (name.size() > 23 || dot > 20) {
      problem = "name-too-long";
      return std::nullopt;
    }
    a.m_Kind = ASSET_ARCHIVE;
    a.m_Entry = name;
    a.m_Archive = player ? "player.img" : "cuts.img";
    a.m_Key = a.m_Archive + "|" + a.m_Entry;
    return a;
  }
  // anything else by its name (any folder, an x.img folder included): the slot
  // the game gives that name, or a loose file of that name
  a.m_Kind = ASSET_NAMED;
  a.m_Entry = name;
  a.m_Key = "name|" + name;
  return a;
}

// '*' and '?' wildcards, both sides lower case
bool Wildcard(std::string_view pattern, std::string_view s) {
  size_t p = 0, i = 0, star = std::string_view::npos, mark = 0;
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
  while (p < pattern.size() && pattern[p] == '*')
    ++p;
  return p == pattern.size();
}

} // namespace

std::string NormalisePath(std::string_view path) {
  std::string out;
  out.reserve(path.size());
  for (char c : path)
    out.push_back(c == '\\' ? '/'
                            : static_cast<char>(
                                  std::tolower(static_cast<unsigned char>(c))));
  while (out.rfind("./", 0) == 0)
    out.erase(0, 2);
  while (!out.empty() && out.front() == '/')
    out.erase(0, 1);
  std::string squeezed; // "a//b" → "a/b"
  for (char c : out)
    if (!(c == '/' && !squeezed.empty() && squeezed.back() == '/'))
      squeezed.push_back(c);
  return squeezed;
}

bool ParsePackIni(std::string_view text, CEntry &entry) {
  std::string section;
  std::map<std::string, std::string> kv;
  std::istringstream in{std::string(text)};
  std::string line;
  bool first = true;
  while (std::getline(in, line)) {
    if (first && line.rfind("\xEF\xBB\xBF", 0) == 0)
      line.erase(0, 3);
    first = false;
    std::string_view l = Trim(line);
    if (l.empty() || l.front() == ';' || l.front() == '#')
      continue;
    if (l.front() == '[') {
      if (l.back() != ']')
        return false;
      section = Lower(Trim(l.substr(1, l.size() - 2)));
      continue;
    }
    size_t eq = l.find('=');
    if (eq == std::string_view::npos)
      return false;
    if (section == "pack")
      kv[Lower(Trim(l.substr(0, eq)))] = std::string(Trim(l.substr(eq + 1)));
  }
  auto take = [&](const char *pKey, size_t limit, std::string &out) {
    auto it = kv.find(pKey);
    if (it != kv.end() && !it->second.empty())
      out = it->second.substr(0, limit);
  };
  take("name", 64, entry.m_Name);
  take("author", 256, entry.m_Author);
  take("version", 32, entry.m_Version);
  take("description", 1024, entry.m_Description);
  return true;
}

namespace {

std::string ReadText(const fs::path &p, size_t limit) {
  std::ifstream f(p, std::ios::binary);
  std::string s(limit + 1, '\0');
  f.read(s.data(), static_cast<std::streamsize>(s.size()));
  s.resize(static_cast<size_t>(f.gcount()));
  return s.size() > limit ? std::string() : s;
}

std::string FileNameOf(std::string_view path) {
  const std::string n = NormalisePath(path);
  const size_t slash = n.rfind('/');
  return slash == std::string::npos ? n : n.substr(slash + 1);
}

// modloader's loader lines in a .txt file ("IMG DATA/MAPS/x.IMG", "IDE
// DATA/MAPS/x.ide", "IPL DATA/MAPS/x.ipl"): the file names they give, in order
void LoaderLines(const std::string &text, std::vector<std::string> &img,
                 std::vector<std::string> &ide,
                 std::vector<std::string> &ipl) {
  std::istringstream in(text);
  std::string line;
  while (std::getline(in, line)) {
    std::string_view l = Trim(line);
    if (l.size() < 5 || (l[3] != ' ' && l[3] != '\t'))
      continue;
    const std::string tag = Lower(l.substr(0, 3));
    const std::string target = FileNameOf(Trim(l.substr(4)));
    if (target.empty())
      continue;
    if (tag == "img" && EndsWith(target, ".img"))
      img.push_back(target);
    if (tag == "ide" && EndsWith(target, ".ide"))
      ide.push_back(target);
    if (tag == "ipl" && EndsWith(target, ".ipl"))
      ipl.push_back(target);
  }
}

struct CCandidate {
  CAssetFile m_File;
  std::string m_Rel; // the file (for an archive's entry: the archive), for the
                     // order and problems
  int m_nRank = 0;   // 0: a loose file; then archives: gta3.img, gta_int.img,
                     // IMG-line order, others
};

} // namespace

void Scan(CEntry &entry) {
  entry.m_Files.clear();
  entry.m_Problems.clear();
  entry.m_nNotServed = entry.m_nArchives = entry.m_nArchiveShadowed = 0;
  std::error_code ec;
  std::vector<std::pair<std::string, fs::path>> found; // relative path, file
  for (fs::recursive_directory_iterator it(
           entry.m_Folder, fs::directory_options::skip_permission_denied, ec),
       end;
       !ec && it != end; it.increment(ec)) {
    if (!it->is_regular_file(ec))
      continue;
    found.emplace_back(
        Utf8Generic(fs::relative(it->path(), entry.m_Folder, ec)), it->path());
  }
  std::sort(
      found.begin(),
      found.end()); // byte-wise path order: the first of two same keys wins

  // the loader lines first: they say which .ide files load and the archives'
  // order
  std::vector<std::string> imgLines;
  entry.m_IdeLines.clear();
  entry.m_IplLines.clear();
  for (const auto &[rel, path] : found)
    if (EndsWith(Lower(rel), ".txt"))
      LoaderLines(ReadText(path, 256 * 1024), imgLines, entry.m_IdeLines,
                  entry.m_IplLines);
  auto archiveRank = [&](const std::string &name) {
    if (name == "gta3.img")
      return 1; // the order the game registers them in: the first keeps a name
    if (name == "gta_int.img")
      return 2;
    for (size_t i = 0; i < imgLines.size(); ++i)
      if (imgLines[i] == name)
        return 3 + int(i);
    return 1000;
  };

  std::vector<CCandidate> cands;
  auto notServed = [&](const std::string &rel, const std::string &problem) {
    // a modloader mod holds much gtasamf doesn't serve (scripts, data,
    // readmes): counted
    if (entry.m_bIsModloader &&
        (problem == "unknown-file" || problem == "data-file-not-supported"))
      ++entry.m_nNotServed;
    else if (!problem.empty())
      entry.m_Problems.push_back({rel, problem});
  };
  for (const auto &[rel, path] : found) {
    const std::string low = Lower(rel);
    if (low == "pack.ini") {
      const std::string text = ReadText(path, 16 * 1024);
      if (!text.empty())
        ParsePackIni(text, entry);
      continue;
    }
    const std::string name = FileNameOf(low);
    if (EndsWith(low, ".txt")) { // readmes and loader lines: nothing to serve
      if (entry.m_bIsModloader)
        ++entry.m_nNotServed;
      continue;
    }
    if (EndsWith(low, ".img")) {
      // an archive: its entries by name, served from inside it (player.img's
      // kept apart)
      std::optional<CImgDirectory> dir = ReadImgDirectory(path);
      if (!dir) {
        entry.m_Problems.push_back({rel, "archive-unreadable"});
        continue;
      }
      ++entry.m_nArchives;
      const bool player = name == "player.img" || name == "player_img.img";
      for (const CImgEntry &e : dir->m_Entries) {
        // visual entries, and (spec 009) the streamed IPLs
        const bool ipl = !player && EndsWith(e.m_Name, ".ipl");
        if (e.m_Name.empty() || e.m_nSize == 0 || (!IsVisual(e.m_Name) && !ipl))
          continue;
        CCandidate c;
        c.m_File.m_Kind = player ? ASSET_ARCHIVE
                          : ipl  ? ASSET_DATA
                                 : ASSET_NAMED;
        c.m_File.m_Entry = e.m_Name;
        c.m_File.m_Archive = player ? "player.img" : std::string();
        c.m_File.m_Key = (player ? "player.img|" : "name|") + e.m_Name;
        c.m_File.m_Path = path;
        c.m_File.m_nOffset = uint64_t(e.m_nPosn) * 2048;
        c.m_File.m_nSize = uint64_t(e.m_nSize) * 2048;
        c.m_File.m_bInArchive = true;
        c.m_Rel = rel;
        c.m_nRank = archiveRank(name);
        cands.push_back(std::move(c));
      }
      continue;
    }
    std::string problem, warning;
    std::optional<CAssetFile> a = Classify(rel, problem, warning);
    if (!a) {
      notServed(rel, problem);
      continue;
    }
    if (!warning.empty())
      entry.m_Problems.push_back({rel, warning});
    a->m_Path = path;
    a->m_nSize = static_cast<uint64_t>(fs::file_size(path, ec));
    cands.push_back({std::move(*a), rel, 0});
  }
  // loose files before archives' entries (modloader's rule), then the archives
  // in the game's order; the path order within each
  std::stable_sort(cands.begin(), cands.end(),
                   [](const CCandidate &a, const CCandidate &b) {
                     return a.m_nRank < b.m_nRank;
                   });
  std::map<std::string, bool> seen;
  for (CCandidate &c : cands) {
    if (seen.count(c.m_File.m_Key)) {
      if (c.m_File.m_bInArchive)
        ++entry.m_nArchiveShadowed; // common in a big archive pack: counted
      else
        entry.m_Problems.push_back({c.m_Rel, "duplicate"});
      continue;
    }
    seen[c.m_File.m_Key] = true;
    entry.m_Files.push_back(std::move(c.m_File));
  }
}

std::vector<CEntry> Discover(const fs::path &packsDir,
                             const std::vector<CModResources> &mods,
                             const fs::path &modloaderDir) {
  std::vector<CEntry> out;
  std::error_code ec;
  std::vector<fs::path> folders;
  for (fs::directory_iterator it(packsDir, ec), end; !ec && it != end;
       it.increment(ec))
    if (it->is_directory(ec))
      folders.push_back(it->path());
  std::sort(folders.begin(), folders.end());
  for (const fs::path &f : folders) {
    CEntry e;
    e.m_Id = Utf8(f.filename());
    e.m_Folder = f;
    e.m_Name = e.m_Id;
    Scan(e);
    out.push_back(std::move(e));
  }
  for (const CModResources &m : mods) {
    if (!fs::is_directory(m.m_Resources, ec))
      continue;
    CEntry e;
    e.m_Id = "mod:" + m.m_Id;
    e.m_bIsMod = true;
    e.m_Folder = m.m_Resources;
    e.m_Name = m.m_Name.empty() ? m.m_Id : m.m_Name;
    e.m_Author = m.m_Author;
    e.m_Version = m.m_Version;
    e.m_Description = m.m_Description;
    Scan(e);
    out.push_back(std::move(e));
  }
  if (!modloaderDir.empty() && fs::is_directory(modloaderDir, ec)) {
    CModloaderConfig cfg;
    {
      std::ifstream f(modloaderDir / "modloader.ini", std::ios::binary);
      if (f) {
        std::ostringstream s;
        s << f.rdbuf();
        cfg = ParseModloaderIni(s.str());
      } else {
        cfg.m_Ignore.push_back("_ignore"); // modloader's own default
      }
    }
    std::vector<CEntry> ml;
    for (fs::directory_iterator it(modloaderDir, ec), end; !ec && it != end;
         it.increment(ec)) {
      if (!it->is_directory(ec))
        continue; // files right in modloader/ aren't a mod's (modloader too)
      const std::string folder = Utf8(it->path().filename());
      if (folder.empty() || folder.front() == '.')
        continue; // .data, .profiles: modloader's own
      CEntry e;
      e.m_Id = "modloader:" + folder;
      e.m_bIsModloader = true;
      e.m_Folder = it->path();
      e.m_Name = folder;
      e.m_nModloaderPriority = cfg.PriorityOf(Lower(folder));
      e.m_bModloaderIgnored = e.m_nModloaderPriority == 0;
      Scan(e);
      ml.push_back(std::move(e));
    }
    std::sort(ml.begin(), ml.end(), [](const CEntry &a, const CEntry &b) {
      return a.m_nModloaderPriority != b.m_nModloaderPriority
                 ? a.m_nModloaderPriority > b.m_nModloaderPriority
                 : a.m_Id < b.m_Id;
    });
    for (CEntry &e : ml)
      out.push_back(std::move(e));
  }
  return out;
}

int CModloaderConfig::PriorityOf(const std::string &mod) const {
  if (m_bIgnoreAll)
    return 0;
  bool included = false;
  for (const std::string &w : m_Include)
    if (Wildcard(w, mod))
      included = true;
  if (m_bExcludeAll && !included)
    return 0;
  for (const std::string &w : m_Ignore)
    if (Wildcard(w, mod))
      return 0;
  for (const auto &[name, p] : m_Priority)
    if (name == mod)
      return p;
  return 50;
}

CModloaderConfig ParseModloaderIni(std::string_view text) {
  // [Folder.Config] Profile = X; [Profiles.X.Config], [Profiles.X.Priority]
  // name = n, [Profiles.X.IgnoreMods] and [Profiles.X.IncludeMods] one wildcard
  // per line
  std::vector<std::pair<std::string, std::vector<std::string>>> sections;
  std::istringstream in{std::string(text)};
  std::string line;
  bool first = true;
  while (std::getline(in, line)) {
    if (first && line.rfind("\xEF\xBB\xBF", 0) == 0)
      line.erase(0, 3);
    first = false;
    std::string_view l = Trim(line);
    if (size_t c = l.find(';'); c != std::string_view::npos)
      l = Trim(l.substr(0, c));
    if (l.empty() || l.front() == '#')
      continue;
    if (l.front() == '[' && l.back() == ']') {
      sections.push_back({Lower(Trim(l.substr(1, l.size() - 2))), {}});
      continue;
    }
    if (!sections.empty())
      sections.back().second.emplace_back(l);
  }
  auto kv = [](const std::string &l, std::string &k, std::string &v) {
    size_t eq = l.find('=');
    if (eq == std::string::npos)
      return false;
    k = Lower(Trim(std::string_view(l).substr(0, eq)));
    v = Lower(Trim(std::string_view(l).substr(eq + 1)));
    return true;
  };
  std::string profile = "default";
  for (auto &[name, lines] : sections)
    if (name == "folder.config")
      for (const std::string &l : lines) {
        std::string k, v;
        if (kv(l, k, v) && k == "profile" && !v.empty())
          profile = v;
      }
  CModloaderConfig cfg;
  const std::string base = "profiles." + profile + ".";
  for (auto &[name, lines] : sections) {
    if (name.rfind(base, 0) != 0)
      continue;
    const std::string part = name.substr(base.size());
    for (const std::string &l : lines) {
      std::string k, v;
      if (part == "config" && kv(l, k, v)) {
        if (k == "ignoreallmods")
          cfg.m_bIgnoreAll = v == "true" || v == "1";
        if (k == "excludeallmods")
          cfg.m_bExcludeAll = v == "true" || v == "1";
      } else if (part == "priority" && kv(l, k, v)) {
        int p = std::atoi(v.c_str());
        cfg.m_Priority.emplace_back(k, std::clamp(p, 0, 100));
      } else if (part == "ignoremods") {
        cfg.m_Ignore.push_back(Lower(l));
      } else if (part == "includemods") {
        cfg.m_Include.push_back(Lower(l));
      }
    }
  }
  return cfg;
}

std::string NamedKey(std::string_view path) {
  const std::string n = NormalisePath(path);
  const size_t slash = n.rfind('/');
  return "name|" + (slash == std::string::npos ? n : n.substr(slash + 1));
}

} // namespace gtasamf::resources
