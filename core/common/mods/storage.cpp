#include "common/mods/storage.h"

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <system_error>

#include "common/mods/manifest.h" // valid_setting_name

namespace gtasamf::mods {

namespace fs = std::filesystem;

namespace {

std::string Trim(std::string_view s) {
  const char *pWs = " \t\r\n";
  auto b = s.find_first_not_of(pWs);
  if (b == std::string_view::npos)
    return {};
  auto e = s.find_last_not_of(pWs);
  return std::string(s.substr(b, e - b + 1));
}

std::optional<std::string> Slurp(const fs::path &p) {
  std::ifstream in(p, std::ios::binary);
  if (!in)
    return std::nullopt;
  std::ostringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

// settings.ini values are escaped so any text survives: \\ \n \r
std::string Escape(std::string_view v) {
  std::string out;
  for (char c : v) {
    if (c == '\\')
      out += "\\\\";
    else if (c == '\n')
      out += "\\n";
    else if (c == '\r')
      out += "\\r";
    else
      out += c;
  }
  return out;
}

std::string Unescape(std::string_view v) {
  std::string out;
  for (size_t i = 0; i < v.size(); ++i) {
    if (v[i] == '\\' && i + 1 < v.size()) {
      char n = v[++i];
      out += n == 'n' ? '\n' : n == 'r' ? '\r' : n;
    } else {
      out += v[i];
    }
  }
  return out;
}

void PutU32(std::string &s, uint32_t v) {
  for (int i = 0; i < 4; ++i)
    s += static_cast<char>(v >> (8 * i));
}

uint32_t GetU32(std::string_view s, size_t at) {
  uint32_t v = 0;
  for (int i = 0; i < 4; ++i)
    v |= static_cast<uint32_t>(static_cast<unsigned char>(s[at + i]))
         << (8 * i);
  return v;
}

} // namespace

size_t CStoragePaths::AdoptState(const fs::path &from) const {
  std::error_code ec;
  if (from.empty() || fs::equivalent(from, m_StateDir, ec) ||
      !fs::is_directory(from, ec))
    return 0;
  size_t copied = 0;
  // the state, not the logs (the host decides where those go)
  for (const char *pName : {"mods.ini", "resourcepacks.ini", "mod-data",
                            "provenance.tsv", "cache"}) {
    const fs::path src = from / pName, dst = m_StateDir / pName;
    if (!fs::exists(src, ec) || fs::exists(dst, ec))
      continue;
    fs::create_directories(m_StateDir, ec);
    fs::copy(src, dst, fs::copy_options::recursive, ec);
    if (!ec)
      ++copied;
  }
  return copied;
}

bool CStoragePaths::StateWritable() const {
  std::error_code ec;
  fs::create_directories(m_StateDir, ec);
  const fs::path probe = m_StateDir / ".write-test";
  {
    std::ofstream f(probe, std::ios::binary | std::ios::trunc);
    if (!f)
      return false;
  }
  fs::remove(probe, ec);
  return true;
}

bool AtomicWrite(const fs::path &path, std::string_view bytes) {
  std::error_code ec;
  if (path.has_parent_path())
    fs::create_directories(path.parent_path(), ec);
  fs::path tmp = path;
  tmp += ".tmp";
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out)
      return false;
    out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    out.flush();
    if (!out)
      return false;
  }
  fs::rename(tmp, path, ec); // replaces the old file (POSIX rename; MoveFileEx
                             // with REPLACE_EXISTING)
  if (ec) {
    fs::remove(tmp, ec);
    return false;
  }
  return true;
}

std::map<std::string, bool> LoadEnabled(const fs::path &file) {
  std::map<std::string, bool> out;
  auto text = Slurp(file);
  if (!text)
    return out;
  std::istringstream in(*text);
  std::string line, section;
  while (std::getline(in, line)) {
    line = Trim(line);
    if (line.empty() || line[0] == ';' || line[0] == '#')
      continue;
    if (line.front() == '[' && line.back() == ']') {
      section = Trim(std::string_view(line).substr(1, line.size() - 2));
      continue;
    }
    auto eq = line.find('=');
    if (section != "mods" || eq == std::string::npos)
      continue;
    std::string id = Trim(std::string_view(line).substr(0, eq));
    std::string v = Trim(std::string_view(line).substr(eq + 1));
    if (!ValidId(id))
      continue;
    if (v == "enabled")
      out[id] = true;
    else if (v == "disabled")
      out[id] = false;
  }
  return out;
}

bool SaveEnabled(const fs::path &file,
                 const std::map<std::string, bool> &states) {
  std::string text = "; gtasamf: which mods are enabled (the Mods window "
                     "writes this)\n[mods]\n";
  for (const auto &[id, on] : states)
    text += id + " = " + (on ? "enabled" : "disabled") + "\n";
  return AtomicWrite(file, text);
}

bool CSettings::Load(const fs::path &file) {
  m_Values.clear();
  m_bDirty = false;
  auto text = Slurp(file);
  if (!text)
    return false;
  std::istringstream in(*text);
  std::string line;
  while (std::getline(in, line)) {
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    if (line.empty() || line[0] == ';' || line[0] == '[')
      continue;
    auto eq = line.find('=');
    if (eq == std::string::npos)
      continue;
    std::string name = Trim(std::string_view(line).substr(0, eq));
    std::string value = Unescape(std::string_view(line).substr(eq + 1));
    if (!ValidSettingName(name) || value.size() > MAX_VALUE ||
        m_Values.size() >= MAX_SETTINGS)
      continue;
    m_Values[name] = value;
  }
  return true;
}

bool CSettings::Save(const fs::path &file) const {
  std::string text = "; this mod's settings (gtasamf)\n";
  for (const auto &[k, v] : m_Values)
    text += k + "=" + Escape(v) + "\n";
  return AtomicWrite(file, text);
}

std::optional<std::string> CSettings::Get(std::string_view name) const {
  auto it = m_Values.find(std::string(name));
  if (it == m_Values.end())
    return std::nullopt;
  return it->second;
}

CSettings::eSet CSettings::Set(std::string_view name, std::string_view value) {
  if (!ValidSettingName(name))
    return SET_BAD_NAME;
  if (value.size() > MAX_VALUE)
    return SET_TOO_LONG;
  auto it = m_Values.find(std::string(name));
  if (it == m_Values.end() && m_Values.size() >= MAX_SETTINGS)
    return SET_TOO_MANY;
  if (it == m_Values.end() || it->second != value) {
    m_Values[std::string(name)] = std::string(value);
    m_bDirty = true;
  }
  return SET_OK;
}

uint32_t Crc32(std::string_view bytes) {
  uint32_t c = 0xFFFFFFFFu;
  for (unsigned char b : bytes) {
    c ^= b;
    for (int k = 0; k < 8; ++k)
      c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
  }
  return ~c;
}

CDataResult ReadData(const fs::path &file, uint64_t nowUnix) {
  CDataResult r;
  auto raw = Slurp(file);
  if (!raw)
    return r;
  const std::string &s = *raw;
  bool good =
      s.size() >= 16 && s.compare(0, 4, "GSMD") == 0 && GetU32(s, 4) == 1;
  if (good) {
    uint32_t len = GetU32(s, 8);
    good = len <= MAX_SAVED_DATA && s.size() == 16u + len &&
           GetU32(s, 12) == Crc32(std::string_view(s).substr(16));
  }
  if (good) {
    r.m_Status = DATA_READ_OK;
    r.m_Bytes = s.substr(16);
    return r;
  }
  r.m_Status = DATA_READ_DAMAGED;
  fs::path aside = file;
  aside += ".bad-" + std::to_string(nowUnix);
  std::error_code ec;
  fs::rename(file, aside, ec);
  if (!ec)
    r.m_Moved = aside;
  return r;
}

bool WriteData(const fs::path &file, std::string_view payload) {
  if (payload.size() > MAX_SAVED_DATA)
    return false;
  std::string s = "GSMD";
  PutU32(s, 1);
  PutU32(s, static_cast<uint32_t>(payload.size()));
  PutU32(s, Crc32(payload));
  s.append(payload);
  return AtomicWrite(file, s);
}

bool DevModeRequested(const fs::path &stateDir) {
  if (const char *pEnv = std::getenv("GTASAMF_DEVMODE");
      pEnv && std::string_view(pEnv) == "1")
    return true;
  auto text = Slurp(stateDir / "gtasamf.ini");
  if (!text)
    return false;
  std::istringstream in(*text);
  std::string line;
  while (std::getline(in, line)) {
    line = Trim(line);
    if (line.empty() || line[0] == ';' || line[0] == '#')
      continue;
    auto eq = line.find('=');
    if (eq == std::string::npos)
      continue;
    if (Trim(std::string_view(line).substr(0, eq)) == "dev_mode")
      return Trim(std::string_view(line).substr(eq + 1)) == "1";
  }
  return false;
}

} // namespace gtasamf::mods
