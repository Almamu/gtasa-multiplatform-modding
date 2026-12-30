#include "common/mods/manifest.h"

#include <algorithm>
#include <cstring>

namespace gtasamf::mods {

const char *ToString(eModKind k) {
  switch (k) {
  case MOD_KIND_COMPILED:
    return "compiled";
  case MOD_KIND_LUA:
    return "lua";
  case MOD_KIND_JAVA_SCRIPT:
    return "javascript";
  }
  return "?";
}

namespace {

std::string Trim(std::string_view s) {
  const char *pWs = " \t\r\n";
  auto b = s.find_first_not_of(pWs);
  if (b == std::string_view::npos)
    return {};
  auto e = s.find_last_not_of(pWs);
  return std::string(s.substr(b, e - b + 1));
}

// A bounds-checked reader over the module's bytes.
struct CReader {
  const uint8_t *m_pP;
  const uint8_t *m_pEnd;
  bool m_bOk = true;

  size_t Left() const { return m_bOk ? static_cast<size_t>(m_pEnd - m_pP) : 0; }
  uint8_t Byte() {
    if (!m_bOk || m_pP >= m_pEnd) {
      m_bOk = false;
      return 0;
    }
    return *m_pP++;
  }
  uint64_t Leb() {
    uint64_t v = 0;
    for (int shift = 0; shift < 64; shift += 7) {
      uint8_t b = Byte();
      v |= static_cast<uint64_t>(b & 0x7f) << shift;
      if (!(b & 0x80))
        return v;
    }
    m_bOk = false;
    return 0;
  }
  std::string Str() {
    uint64_t n = Leb();
    if (n > Left()) {
      m_bOk = false;
      return {};
    }
    std::string s(reinterpret_cast<const char *>(m_pP), static_cast<size_t>(n));
    m_pP += n;
    return s;
  }
  void Skip(uint64_t n) {
    if (n > Left())
      m_bOk = false;
    else
      m_pP += n;
  }
};

char WamrChar(uint8_t valtype) {
  switch (valtype) {
  case 0x7f:
    return 'i';
  case 0x7e:
    return 'I';
  case 0x7d:
    return 'f';
  case 0x7c:
    return 'F';
  default:
    return '?';
  }
}

void SkipLimits(CReader &r, uint64_t *pMin) {
  uint8_t flags = r.Byte();
  uint64_t mn = r.Leb();
  if (flags & 1)
    r.Leb();
  if (pMin)
    *pMin = mn;
}

std::optional<std::vector<CScriptFile>> ParseFiles(const std::string &s) {
  auto u32 = [&](size_t &at, uint32_t &out) {
    if (at + 4 > s.size())
      return false;
    out = 0;
    for (int i = 0; i < 4; ++i)
      out |= static_cast<uint32_t>(static_cast<unsigned char>(s[at + i]))
             << (8 * i);
    at += 4;
    return true;
  };
  size_t at = 0;
  uint32_t count;
  if (!u32(at, count))
    return std::nullopt;
  std::vector<CScriptFile> files;
  for (uint32_t i = 0; i < count; ++i) {
    uint32_t pl, bl;
    if (!u32(at, pl) || at + pl > s.size())
      return std::nullopt;
    std::string path = s.substr(at, pl);
    at += pl;
    if (!u32(at, bl) || at + bl > s.size())
      return std::nullopt;
    if (path.empty() || path.front() == '/' ||
        path.find("..") != std::string::npos)
      return std::nullopt;
    files.push_back({std::move(path), s.substr(at, bl)});
    at += bl;
  }
  if (at != s.size())
    return std::nullopt;
  return files;
}

} // namespace

CModuleInfo ReadModule(const std::vector<uint8_t> &wasm) {
  CModuleInfo info;
  static const uint8_t kHeader[8] = {0x00, 0x61, 0x73, 0x6d,
                                     0x01, 0x00, 0x00, 0x00};
  if (wasm.size() < 8 || std::memcmp(wasm.data(), kHeader, 8) != 0) {
    info.m_Error = "no WebAssembly header";
    return info;
  }
  CReader r{wasm.data() + 8, wasm.data() + wasm.size()};
  std::vector<std::string> types; // function types, WAMR form
  while (r.m_bOk && r.Left() > 0) {
    uint8_t id = r.Byte();
    uint64_t size = r.Leb();
    if (!r.m_bOk || size > r.Left()) {
      info.m_Error = "a section runs past the end";
      return info;
    }
    CReader s{r.m_pP, r.m_pP + size};
    r.Skip(size);
    switch (id) {
    case 0: { // custom
      std::string name = s.Str();
      std::string payload(reinterpret_cast<const char *>(s.m_pP), s.Left());
      if (!s.m_bOk)
        break;
      if (name == "gtasamf.api")
        info.m_ApiSection = info.m_ApiSection.value_or("") + payload;
      else if (name == "gtasamf.script")
        info.m_ScriptSection = payload;
      else if (name == "gtasamf.files") {
        info.m_Files = ParseFiles(payload);
        info.m_bFilesMalformed = !info.m_Files;
      } else if (name == "target_features") {
        CReader t{s.m_pP, s.m_pEnd};
        uint64_t n = t.Leb();
        for (uint64_t i = 0; i < n && t.m_bOk; ++i) {
          char prefix = static_cast<char>(t.Byte());
          std::string feature = t.Str();
          if (t.m_bOk)
            info.m_TargetFeatures.push_back(std::string(1, prefix) + feature);
        }
      }
      break;
    }
    case 1: { // types
      uint64_t n = s.Leb();
      for (uint64_t i = 0; i < n && s.m_bOk; ++i) {
        if (s.Byte() != 0x60) {
          s.m_bOk = false;
          break;
        }
        std::string sig = "(";
        uint64_t np = s.Leb();
        for (uint64_t k = 0; k < np && s.m_bOk; ++k)
          sig += WamrChar(s.Byte());
        sig += ")";
        uint64_t nr = s.Leb();
        for (uint64_t k = 0; k < nr && s.m_bOk; ++k)
          sig += WamrChar(s.Byte());
        types.push_back(sig);
      }
      break;
    }
    case 2: { // imports
      uint64_t n = s.Leb();
      for (uint64_t i = 0; i < n && s.m_bOk; ++i) {
        CModuleInfo::CImport imp;
        imp.m_Module = s.Str();
        imp.m_Name = s.Str();
        uint8_t kind = s.Byte();
        if (kind == 0x00) {
          imp.m_cKind = 'f';
          uint64_t t = s.Leb();
          if (t < types.size())
            imp.m_Signature = types[t];
        } else if (kind == 0x01) {
          imp.m_cKind = 't';
          s.Byte();
          SkipLimits(s, nullptr);
        } else if (kind == 0x02) {
          imp.m_cKind = 'm';
          uint64_t mn = 0;
          SkipLimits(s, &mn);
          info.m_MemoryMinPages = mn;
        } else if (kind == 0x03) {
          imp.m_cKind = 'g';
          s.Byte();
          s.Byte();
        } else if (kind == 0x04) {
          imp.m_cKind = 'x';
          s.Byte();
          s.Leb();
          info.m_bHasTagSection = true;
        } else {
          s.m_bOk = false;
        }
        info.m_Imports.push_back(std::move(imp));
      }
      break;
    }
    case 5: { // memory
      uint64_t n = s.Leb();
      if (n > 0 && s.m_bOk) {
        uint64_t mn = 0;
        SkipLimits(s, &mn);
        info.m_MemoryMinPages = mn;
      }
      break;
    }
    case 10:
      info.m_bHasFunctions = true;
      break;
    case 13:
      info.m_bHasTagSection = true;
      break;
    default:
      break;
    }
    if (!s.m_bOk) {
      info.m_Error = "section " + std::to_string(id) + " is malformed";
      return info;
    }
  }
  if (!r.m_bOk) {
    info.m_Error = "truncated";
    return info;
  }
  info.m_bValid = true;
  return info;
}

std::optional<CApiVersion> ParseApiVersion(std::string_view raw) {
  // the first "M.m", then the rest must be copies of it
  size_t dot = raw.find('.');
  if (dot == 0 || dot == std::string_view::npos)
    return std::nullopt;
  size_t end = dot + 1;
  while (end < raw.size() && raw[end] >= '0' && raw[end] <= '9')
    ++end;
  if (end == dot + 1)
    return std::nullopt;
  // a repeat starts where the next major starts: digits until the next '.', so
  // cut at the length of one copy when the whole string is copies of the
  // shortest prefix that parses
  for (size_t len = dot + 2; len <= raw.size(); ++len) {
    if (raw.size() % len != 0)
      continue;
    std::string_view one = raw.substr(0, len);
    bool all = true;
    for (size_t at = len; at < raw.size(); at += len)
      if (raw.substr(at, len) != one) {
        all = false;
        break;
      }
    if (!all)
      continue;
    size_t d = one.find('.');
    if (d == std::string_view::npos || d == 0 || d + 1 >= one.size())
      continue;
    CApiVersion v;
    int *parts[2] = {&v.m_nMajor, &v.m_nMinor};
    std::string_view pieces[2] = {one.substr(0, d), one.substr(d + 1)};
    bool ok = true;
    for (int i = 0; i < 2; ++i) {
      if (pieces[i].empty() || pieces[i].size() > 4)
        ok = false;
      int value = 0;
      for (char c : pieces[i]) {
        if (c < '0' || c > '9')
          ok = false;
        value = value * 10 + (c - '0');
      }
      *parts[i] = value;
    }
    if (ok)
      return v;
  }
  return std::nullopt;
}

bool ApiCompatible(CApiVersion mod, CApiVersion core) {
  return mod.m_nMajor == core.m_nMajor && mod.m_nMinor <= core.m_nMinor;
}

bool ValidId(std::string_view id) {
  if (id.empty() || id.size() > 64)
    return false;
  return std::all_of(id.begin(), id.end(), [](char c) {
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' ||
           c == '_' || c == '-';
  });
}

bool ValidSettingName(std::string_view name) {
  if (name.empty() || name.size() > 64)
    return false;
  return std::all_of(name.begin(), name.end(), [](char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_' || c == '.';
  });
}

std::optional<CModIni> ParseIni(std::string_view text, std::string *pError) {
  CModIni ini;
  std::string section;
  size_t at = 0;
  while (at <= text.size()) {
    size_t nl = text.find('\n', at);
    std::string_view raw = text.substr(
        at, nl == std::string_view::npos ? std::string_view::npos : nl - at);
    at = nl == std::string_view::npos ? text.size() + 1 : nl + 1;
    if (raw.size() >
        2048) { // room for a 1024-character description and its key
      if (pError)
        *pError = "a line is longer than 2 KiB";
      return std::nullopt;
    }
    std::string line = Trim(raw);
    if (line.empty() || line[0] == ';' || line[0] == '#')
      continue;
    if (line.front() == '[' && line.back() == ']') {
      section = Trim(std::string_view(line).substr(1, line.size() - 2));
      continue;
    }
    auto eq = line.find('=');
    if (section != "mod" || eq == std::string::npos)
      continue;
    std::string key = Trim(std::string_view(line).substr(0, eq));
    std::string value = line.substr(eq + 1);
    auto c = value.find_first_of(";#");
    if (c != std::string::npos)
      value = value.substr(0, c);
    value = Trim(value);
    if (key == "id")
      ini.m_Id = value;
    else if (key == "name")
      ini.m_Name = value;
    else if (key == "author")
      ini.m_Author = value;
    else if (key == "version")
      ini.m_Version = value;
    else if (key == "description")
      ini.m_Description = value;
    else if (key == "homepage")
      ini.m_Homepage = value;
    else if (key == "language")
      ini.m_Language = value;
    else if (key == "entry")
      ini.m_Entry = value;
    else if (key == "api")
      ini.m_Api = value;
  }
  return ini;
}

namespace {

CCheckResult Fail(std::string reason) {
  CCheckResult r;
  r.m_Reason = std::move(reason);
  return r;
}

std::string FmtVersion(CApiVersion v) {
  return std::to_string(v.m_nMajor) + "." + std::to_string(v.m_nMinor);
}

// "language=lua\nentry=main.lua\n"
bool ParseScriptSection(const std::string &s, std::string &language,
                        std::string &entry) {
  size_t at = 0;
  while (at < s.size()) {
    size_t nl = s.find('\n', at);
    std::string line =
        s.substr(at, nl == std::string::npos ? std::string::npos : nl - at);
    at = nl == std::string::npos ? s.size() : nl + 1;
    auto eq = line.find('=');
    if (eq == std::string::npos)
      continue;
    std::string k = Trim(std::string_view(line).substr(0, eq)),
                v = Trim(std::string_view(line).substr(eq + 1));
    if (k == "language")
      language = v;
    else if (k == "entry")
      entry = v;
  }
  return !language.empty() && !entry.empty();
}

std::optional<eModKind> LanguageKind(const std::string &l) {
  if (l == "lua")
    return MOD_KIND_LUA;
  if (l == "javascript")
    return MOD_KIND_JAVA_SCRIPT;
  return std::nullopt;
}

bool HasFile(const std::vector<CScriptFile> &files, const std::string &path) {
  return std::any_of(files.begin(), files.end(),
                     [&](const CScriptFile &f) { return f.m_Path == path; });
}

} // namespace

CCheckResult CheckMod(const CModFolder &folder, CApiVersion core,
                      const ImportLookup &imports, bool devMode) {
  // mod.ini
  if (!folder.m_IniText)
    return Fail("no mod.ini");
  std::string err;
  auto ini = ParseIni(*folder.m_IniText, &err);
  if (!ini)
    return Fail("mod.ini: " + err);
  if (!ValidId(ini->m_Id))
    return Fail("mod.ini: id is missing or invalid (1-64 of a-z 0-9 . _ -)");
  if (folder.m_FolderName != ini->m_Id)
    return Fail("the folder name (" + folder.m_FolderName +
                ") isn't the mod's id (" + ini->m_Id + ")");
  if (ini->m_Name.empty())
    return Fail("mod.ini: name is required");
  struct CField {
    const char *m_pKey;
    const std::string *m_pValue;
    size_t m_nMax;
  } fields[] = {{"name", &ini->m_Name, 256},
                {"author", &ini->m_Author, 256},
                {"version", &ini->m_Version, 256},
                {"homepage", &ini->m_Homepage, 256},
                {"description", &ini->m_Description, 1024}};
  for (const CField &f : fields)
    if (f.m_pValue->size() > f.m_nMax)
      return Fail(std::string("mod.ini: ") + f.m_pKey + " is longer than " +
                  std::to_string(f.m_nMax) + " characters");

  CCheckResult ok;
  ok.m_Manifest.m_Ini = *ini;

  // developer mode: loose scripts in src/ override everything else
  if (devMode && folder.m_Loose && !folder.m_Loose->empty()) {
    auto kind = LanguageKind(ini->m_Language);
    auto api = ParseApiVersion(ini->m_Api);
    if (!kind || ini->m_Entry.empty() || !api)
      return Fail("developer mode: mod.ini needs language, entry and api for "
                  "loose scripts");
    if (!ApiCompatible(*api, core))
      return Fail("targets host interface " + FmtVersion(*api) +
                  "; this gtasamf offers " + FmtVersion(core));
    if (!HasFile(*folder.m_Loose, ini->m_Entry))
      return Fail("developer mode: the entry script " + ini->m_Entry +
                  " isn't in src/");
    ok.m_Manifest.m_Kind = *kind;
    ok.m_Manifest.m_Api = *api;
    ok.m_Manifest.m_Entry = ini->m_Entry;
    ok.m_Manifest.m_Files = *folder.m_Loose;
    ok.m_Manifest.m_bLoose = true;
    ok.m_bOk = true;
    return ok;
  }

  // mod.wasm
  if (!folder.m_Wasm)
    return Fail("no mod.wasm");
  if (folder.m_nWasmSize > MAX_MODULE_BYTES)
    return Fail("mod.wasm is larger than 8 MiB");
  CModuleInfo info = ReadModule(*folder.m_Wasm);
  if (!info.m_bValid)
    return Fail("mod.wasm isn't a WebAssembly module (" + info.m_Error + ")");
  if (!info.m_ApiSection)
    return Fail("no gtasamf.api section: not built against the gtasamf header");
  auto api = ParseApiVersion(*info.m_ApiSection);
  if (!api)
    return Fail("the gtasamf.api section isn't a version");
  if (!ApiCompatible(*api, core))
    return Fail("targets host interface " + FmtVersion(*api) +
                "; this gtasamf offers " + FmtVersion(core));
  ok.m_Manifest.m_Api = *api;

  if (info.m_ScriptSection) { // a script mod: gtasamf-pack output
    std::string language, entry;
    ParseScriptSection(*info.m_ScriptSection, language, entry);
    auto kind = LanguageKind(language);
    if (!kind)
      return Fail("gtasamf.script: language must be lua or javascript");
    if (entry.empty())
      return Fail("gtasamf.script: no entry script");
    if (!info.m_Files || info.m_bFilesMalformed)
      return Fail("gtasamf.files is missing or malformed");
    if (!HasFile(*info.m_Files, entry))
      return Fail("gtasamf.script: the entry script " + entry +
                  " isn't in gtasamf.files");
    ok.m_Manifest.m_Kind = *kind;
    ok.m_Manifest.m_Entry = entry;
    ok.m_Manifest.m_Files = *info.m_Files;
    ok.m_bOk = true;
    return ok;
  }

  // a compiled mod: the feature set, the imports, the memory
  static const char *kUnsupported[] = {
      "simd128",       "relaxed-simd", "atomics",  "exception-handling",
      "tail-call",     "multimemory",  "memory64", "gc",
      "extended-const"}; // reference-types are supported (Rust, clang >= 19)
  for (const std::string &f : info.m_TargetFeatures) {
    if (f.empty() || f[0] != '+')
      continue;
    std::string name = f.substr(1);
    for (const char *pU : kUnsupported)
      if (name == pU)
        return Fail("uses a WebAssembly feature gtasamf doesn't support: " +
                    name);
  }
  if (info.m_bHasTagSection)
    return Fail("uses exception handling, which compiled mods can't");
  for (const CModuleInfo::CImport &imp : info.m_Imports) {
    if (imp.m_Module != "gtasamf")
      return Fail("imports " + imp.m_Module + "." + imp.m_Name +
                  ": mods may import only from gtasamf");
    if (imp.m_cKind != 'f')
      return Fail("imports gtasamf." + imp.m_Name + " that isn't a function");
    auto want = imports ? imports(imp.m_Name) : std::nullopt;
    if (!want)
      return Fail("imports gtasamf." + imp.m_Name +
                  ", which the host interface doesn't define");
    if (*want != imp.m_Signature)
      return Fail("imports gtasamf." + imp.m_Name + " as " + imp.m_Signature +
                  "; the host interface defines " + *want);
  }
  if (info.m_MemoryMinPages && *info.m_MemoryMinPages > MAX_MEMORY_PAGES)
    return Fail("asks for " + std::to_string(*info.m_MemoryMinPages) +
                " pages of memory at start; the limit is 256 (16 MiB)");
  ok.m_Manifest.m_Kind = MOD_KIND_COMPILED;
  ok.m_Manifest.m_Wasm = *folder.m_Wasm;
  ok.m_bOk = true;
  return ok;
}

} // namespace gtasamf::mods
