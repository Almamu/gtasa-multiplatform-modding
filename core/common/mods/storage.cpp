#include "common/mods/storage.h"

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <system_error>

#include "common/mods/manifest.h" // valid_setting_name

namespace gtasamf::mods {

namespace fs = std::filesystem;

namespace {

std::string trim(std::string_view s)
{
    const char* ws = " \t\r\n";
    auto b = s.find_first_not_of(ws);
    if (b == std::string_view::npos) return {};
    auto e = s.find_last_not_of(ws);
    return std::string(s.substr(b, e - b + 1));
}

std::optional<std::string> slurp(const fs::path& p)
{
    std::ifstream in(p, std::ios::binary);
    if (!in) return std::nullopt;
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// settings.ini values are escaped so any text survives: \\ \n \r
std::string escape(std::string_view v)
{
    std::string out;
    for (char c : v) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else out += c;
    }
    return out;
}

std::string unescape(std::string_view v)
{
    std::string out;
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (v[i] == '\\' && i + 1 < v.size()) {
            char n = v[++i];
            out += n == 'n' ? '\n' : n == 'r' ? '\r' : n;
        } else {
            out += v[i];
        }
    }
    return out;
}

void put_u32(std::string& s, std::uint32_t v)
{
    for (int i = 0; i < 4; ++i) s += static_cast<char>(v >> (8 * i));
}

std::uint32_t get_u32(std::string_view s, std::size_t at)
{
    std::uint32_t v = 0;
    for (int i = 0; i < 4; ++i) v |= static_cast<std::uint32_t>(static_cast<unsigned char>(s[at + i])) << (8 * i);
    return v;
}

} // namespace

bool atomic_write(const fs::path& path, std::string_view bytes)
{
    std::error_code ec;
    if (path.has_parent_path()) fs::create_directories(path.parent_path(), ec);
    fs::path tmp = path;
    tmp += ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        out.flush();
        if (!out) return false;
    }
    fs::rename(tmp, path, ec); // replaces the old file (POSIX rename; MoveFileEx with REPLACE_EXISTING)
    if (ec) {
        fs::remove(tmp, ec);
        return false;
    }
    return true;
}

std::map<std::string, bool> load_enabled(const fs::path& file)
{
    std::map<std::string, bool> out;
    auto text = slurp(file);
    if (!text) return out;
    std::istringstream in(*text);
    std::string line, section;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            section = trim(std::string_view(line).substr(1, line.size() - 2));
            continue;
        }
        auto eq = line.find('=');
        if (section != "mods" || eq == std::string::npos) continue;
        std::string id = trim(std::string_view(line).substr(0, eq));
        std::string v = trim(std::string_view(line).substr(eq + 1));
        if (!valid_id(id)) continue;
        if (v == "enabled") out[id] = true;
        else if (v == "disabled") out[id] = false;
    }
    return out;
}

bool save_enabled(const fs::path& file, const std::map<std::string, bool>& states)
{
    std::string text = "; gtasamf: which mods are enabled (the Mods window writes this)\n[mods]\n";
    for (const auto& [id, on] : states) text += id + " = " + (on ? "enabled" : "disabled") + "\n";
    return atomic_write(file, text);
}

bool Settings::load(const fs::path& file)
{
    values_.clear();
    dirty_ = false;
    auto text = slurp(file);
    if (!text) return false;
    std::istringstream in(*text);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == ';' || line[0] == '[') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string name = trim(std::string_view(line).substr(0, eq));
        std::string value = unescape(std::string_view(line).substr(eq + 1));
        if (!valid_setting_name(name) || value.size() > kMaxValue || values_.size() >= kMaxSettings) continue;
        values_[name] = value;
    }
    return true;
}

bool Settings::save(const fs::path& file) const
{
    std::string text = "; this mod's settings (gtasamf)\n";
    for (const auto& [k, v] : values_) text += k + "=" + escape(v) + "\n";
    return atomic_write(file, text);
}

std::optional<std::string> Settings::get(std::string_view name) const
{
    auto it = values_.find(std::string(name));
    if (it == values_.end()) return std::nullopt;
    return it->second;
}

Settings::Set Settings::set(std::string_view name, std::string_view value)
{
    if (!valid_setting_name(name)) return Set::BadName;
    if (value.size() > kMaxValue) return Set::TooLong;
    auto it = values_.find(std::string(name));
    if (it == values_.end() && values_.size() >= kMaxSettings) return Set::TooMany;
    if (it == values_.end() || it->second != value) {
        values_[std::string(name)] = std::string(value);
        dirty_ = true;
    }
    return Set::Ok;
}

std::uint32_t crc32(std::string_view bytes)
{
    std::uint32_t c = 0xFFFFFFFFu;
    for (unsigned char b : bytes) {
        c ^= b;
        for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return ~c;
}

DataResult read_data(const fs::path& file, std::uint64_t now_unix)
{
    DataResult r;
    auto raw = slurp(file);
    if (!raw) return r;
    const std::string& s = *raw;
    bool good = s.size() >= 16 && s.compare(0, 4, "GSMD") == 0 && get_u32(s, 4) == 1;
    if (good) {
        std::uint32_t len = get_u32(s, 8);
        good = len <= kMaxSavedData && s.size() == 16u + len && get_u32(s, 12) == crc32(std::string_view(s).substr(16));
    }
    if (good) {
        r.status = DataRead::Ok;
        r.bytes = s.substr(16);
        return r;
    }
    r.status = DataRead::Damaged;
    fs::path aside = file;
    aside += ".bad-" + std::to_string(now_unix);
    std::error_code ec;
    fs::rename(file, aside, ec);
    if (!ec) r.moved = aside;
    return r;
}

bool write_data(const fs::path& file, std::string_view payload)
{
    if (payload.size() > kMaxSavedData) return false;
    std::string s = "GSMD";
    put_u32(s, 1);
    put_u32(s, static_cast<std::uint32_t>(payload.size()));
    put_u32(s, crc32(payload));
    s.append(payload);
    return atomic_write(file, s);
}

bool dev_mode_requested(const fs::path& state_dir)
{
    if (const char* env = std::getenv("GTASAMF_DEVMODE"); env && std::string_view(env) == "1") return true;
    auto text = slurp(state_dir / "gtasamf.ini");
    if (!text) return false;
    std::istringstream in(*text);
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        if (trim(std::string_view(line).substr(0, eq)) == "dev_mode") return trim(std::string_view(line).substr(eq + 1)) == "1";
    }
    return false;
}

} // namespace gtasamf::mods
