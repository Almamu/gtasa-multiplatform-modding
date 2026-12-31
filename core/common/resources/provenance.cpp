// Which entry last provided each model name (gtasamf/provenance.tsv).
#include "common/resources/provenance.h"

#include <cctype>
#include <fstream>
#include <set>
#include <system_error>

namespace gtasamf::resources {
namespace fs = std::filesystem;

std::string CProvenance::Key(std::string_view name) {
  std::string k(name);
  const size_t dot = k.rfind('.');
  if (dot != std::string::npos && k.compare(dot, std::string::npos, ".dff") == 0)
    k.erase(dot);
  for (char &c : k)
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return k;
}

void CProvenance::Load(const fs::path &path) {
  m_Names.clear();
  std::ifstream in(path, std::ios::binary);
  std::string line;
  // name <TAB> entry id <TAB> entry name
  while (std::getline(in, line)) {
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    const size_t a = line.find('\t');
    const size_t b = a == std::string::npos ? a : line.find('\t', a + 1);
    if (b == std::string::npos || a == 0)
      continue;
    m_Names[Key(line.substr(0, a))] = {line.substr(a + 1, b - a - 1),
                                       line.substr(b + 1)};
  }
}

bool CProvenance::Update(const CIndex &index) {
  bool changed = false;
  std::set<std::string> seen; // names a higher entry already gave this start
  for (size_t e = 0; e < index.m_Entries.size(); ++e) {
    if (!index.m_State[e].m_bEnabled)
      continue;
    const CEntry &en = index.m_Entries[e];
    const CProvider who{en.m_Id,
                        en.m_Name.empty() ? en.m_Id : en.m_Name};
    for (const CAssetFile &f : en.m_Files) {
      if (f.m_Kind != ASSET_NAMED || f.m_Entry.size() < 5 ||
          f.m_Entry.compare(f.m_Entry.size() - 4, 4, ".dff") != 0)
        continue;
      const std::string k = Key(f.m_Entry);
      if (!seen.insert(k).second)
        continue;
      auto it = m_Names.find(k);
      if (it == m_Names.end() || it->second.m_Id != who.m_Id ||
          it->second.m_Name != who.m_Name) {
        m_Names[k] = who;
        changed = true;
      }
    }
  }
  return changed;
}

bool CProvenance::Save(const fs::path &path) const {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  fs::path temp = path;
  temp += ".tmp";
  {
    std::ofstream out(temp, std::ios::binary | std::ios::trunc);
    for (const auto &[name, who] : m_Names)
      out << name << '\t' << who.m_Id << '\t' << who.m_Name << '\n';
    if (!out)
      return false;
  }
  fs::rename(temp, path, ec);
  return !ec;
}

std::optional<CProvider> CProvenance::Find(std::string_view name) const {
  auto it = m_Names.find(Key(name));
  if (it == m_Names.end())
    return std::nullopt;
  return it->second;
}

} // namespace gtasamf::resources
