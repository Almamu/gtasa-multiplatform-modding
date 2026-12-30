// Spec 008: the priority list and resourcepacks.ini.
#include "common/resources/priority_list.h"

#include <fstream>
#include <map>
#include <set>
#include <sstream>

namespace gtasamf::resources {

std::vector<CListItem> LoadList(const std::filesystem::path &ini) {
  std::vector<CListItem> out;
  std::ifstream f(ini, std::ios::binary);
  if (!f)
    return out;
  std::string line, section;
  std::map<long, CListItem> byPos;
  while (std::getline(f, line)) {
    while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
      line.pop_back();
    if (line.empty() || line[0] == ';' || line[0] == '#')
      continue;
    if (line[0] == '[') {
      section = line;
      continue;
    }
    if (section != "[order]")
      continue;
    // "<position> = <id>, on|off"
    size_t eq = line.find('='), comma = line.rfind(',');
    if (eq == std::string::npos || comma == std::string::npos || comma < eq)
      continue;
    long pos = std::strtol(line.substr(0, eq).c_str(), nullptr, 10);
    std::string id = line.substr(eq + 1, comma - eq - 1);
    std::string state = line.substr(comma + 1);
    auto trim = [](std::string s) {
      while (!s.empty() && s.front() == ' ')
        s.erase(0, 1);
      while (!s.empty() && s.back() == ' ')
        s.pop_back();
      return s;
    };
    id = trim(id);
    state = trim(state);
    if (id.empty() || pos <= 0 || byPos.count(pos))
      continue;
    byPos[pos] = {id, state != "off"};
  }
  std::set<std::string> seen;
  for (auto &[pos, item] : byPos)
    if (seen.insert(item.m_Id).second)
      out.push_back(item);
  return out;
}

bool SaveList(const std::filesystem::path &ini,
              const std::vector<CListItem> &items) {
  std::ostringstream s;
  s << "; gtasamf's resource packs, highest priority first (spec 008). Written "
       "by gtasamf on each change.\n";
  s << "[order]\n";
  int n = 1;
  for (const CListItem &i : items)
    s << n++ << " = " << i.m_Id << ", " << (i.m_bEnabled ? "on" : "off")
      << "\n";
  std::error_code ec;
  std::filesystem::create_directories(ini.parent_path(), ec);
  std::filesystem::path tmp = ini;
  tmp += ".tmp";
  {
    std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
    if (!f)
      return false;
    f << s.str();
    if (!f)
      return false;
  }
  std::filesystem::rename(tmp, ini, ec);
  return !ec;
}

std::vector<CListItem> MergeList(const std::vector<CListItem> &saved,
                                 const std::vector<CEntry> &found) {
  std::set<std::string> present;
  for (const CEntry &e : found)
    present.insert(e.m_Id);
  std::vector<CListItem> out;
  std::set<std::string> listed;
  for (const CListItem &i : saved)
    if (present.count(i.m_Id) && listed.insert(i.m_Id).second)
      out.push_back(i);
  for (const CEntry &e : found)
    if (!listed.count(e.m_Id)) {
      out.push_back(
          {e.m_Id,
           !e.m_bModloaderIgnored}); // new: on, unless modloader.ini ignores it
      listed.insert(e.m_Id);
    }
  return out;
}

} // namespace gtasamf::resources
