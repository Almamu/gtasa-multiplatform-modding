// Spec 008: the priority list and resourcepacks.ini.
#include "common/resources/priority_list.h"

#include <fstream>
#include <map>
#include <set>
#include <sstream>

namespace gtasamf::resources {

std::vector<ListItem> load_list(const std::filesystem::path& ini)
{
    std::vector<ListItem> out;
    std::ifstream f(ini, std::ios::binary);
    if (!f) return out;
    std::string line, section;
    std::map<long, ListItem> by_pos;
    while (std::getline(f, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line[0] == '[') {
            section = line;
            continue;
        }
        if (section != "[order]") continue;
        // "<position> = <id>, on|off"
        std::size_t eq = line.find('='), comma = line.rfind(',');
        if (eq == std::string::npos || comma == std::string::npos || comma < eq) continue;
        long pos = std::strtol(line.substr(0, eq).c_str(), nullptr, 10);
        std::string id = line.substr(eq + 1, comma - eq - 1);
        std::string state = line.substr(comma + 1);
        auto trim = [](std::string s) {
            while (!s.empty() && s.front() == ' ') s.erase(0, 1);
            while (!s.empty() && s.back() == ' ') s.pop_back();
            return s;
        };
        id = trim(id);
        state = trim(state);
        if (id.empty() || pos <= 0 || by_pos.count(pos)) continue;
        by_pos[pos] = {id, state != "off"};
    }
    std::set<std::string> seen;
    for (auto& [pos, item] : by_pos)
        if (seen.insert(item.id).second) out.push_back(item);
    return out;
}

bool save_list(const std::filesystem::path& ini, const std::vector<ListItem>& items)
{
    std::ostringstream s;
    s << "; gtasamf's resource packs, highest priority first (spec 008). Written by gtasamf on each change.\n";
    s << "[order]\n";
    int n = 1;
    for (const ListItem& i : items) s << n++ << " = " << i.id << ", " << (i.enabled ? "on" : "off") << "\n";
    std::error_code ec;
    std::filesystem::create_directories(ini.parent_path(), ec);
    const std::filesystem::path tmp = ini.string() + ".tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        if (!f) return false;
        f << s.str();
        if (!f) return false;
    }
    std::filesystem::rename(tmp, ini, ec);
    return !ec;
}

std::vector<ListItem> merge_list(const std::vector<ListItem>& saved, const std::vector<Entry>& found)
{
    std::set<std::string> present;
    for (const Entry& e : found) present.insert(e.id);
    std::vector<ListItem> out;
    std::set<std::string> listed;
    for (const ListItem& i : saved)
        if (present.count(i.id) && listed.insert(i.id).second) out.push_back(i);
    for (const Entry& e : found)
        if (!listed.count(e.id)) {
            out.push_back({e.id, !e.modloader_ignored}); // new: on, unless modloader.ini ignores it
            listed.insert(e.id);
        }
    return out;
}

} // namespace gtasamf::resources
