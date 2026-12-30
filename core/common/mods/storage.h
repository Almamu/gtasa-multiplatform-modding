// gtasamf's files for mods (spec 006, research R5/R6, data-model.md "Settings
// and saved data"): the enabled states, each mod's settings and its saved data.
// Every write goes to a temporary file and is renamed over the old one, so a
// crash never leaves half a file.
#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gtasamf::mods {

// Where things live. The manager fills it from the platform: mods_dir = <game
// dir>/mods (retail) or <user dir>/mods (sa_modern); state_dir = gtasamf's own
// folder (gtasamf/, with 001's fallback).
struct StoragePaths {
  std::filesystem::path mods_dir;
  std::filesystem::path state_dir;

  std::filesystem::path enabled_file() const { return state_dir / "mods.ini"; }
  std::filesystem::path mod_data_dir(std::string_view id) const {
    return state_dir / "mod-data" / std::string(id);
  }
  std::filesystem::path settings_file(std::string_view id) const {
    return mod_data_dir(id) / "settings.ini";
  }
  std::filesystem::path data_file(std::string_view id) const {
    return mod_data_dir(id) / "data.bin";
  }
};

// Writes `bytes` to `path` through `path.tmp` and a rename. Creates the
// folders.
bool atomic_write(const std::filesystem::path &path, std::string_view bytes);

// gtasamf/mods.ini: [mods] <id> = enabled|disabled. Unknown or missing ids
// aren't in the map.
std::map<std::string, bool> load_enabled(const std::filesystem::path &file);
bool save_enabled(const std::filesystem::path &file,
                  const std::map<std::string, bool> &states);

// A mod's settings: names [A-Za-z0-9_.]{1,64}, values ≤ 1 KiB, at most 256
// settings.
class Settings {
public:
  static constexpr std::size_t kMaxSettings = 256;
  static constexpr std::size_t kMaxValue = 1024;

  enum class Set { Ok, BadName, TooLong, TooMany };

  bool load(const std::filesystem::path
                &file); // false (and empty) when the file is missing
  bool save(const std::filesystem::path &file) const;
  std::optional<std::string> get(std::string_view name) const;
  Set set(std::string_view name, std::string_view value);
  std::size_t size() const { return values_.size(); }
  bool dirty() const { return dirty_; }

private:
  std::map<std::string, std::string> values_;
  bool dirty_ = false;
};

// data.bin: "GSMD", u32 version (1), u32 length, u32 CRC-32, then the payload
// (≤ 1 MiB).
inline constexpr std::size_t kMaxSavedData = 1024 * 1024;

enum class DataRead { Ok, Missing, Damaged };
struct DataResult {
  DataRead status = DataRead::Missing;
  std::string bytes; // empty unless Ok
  std::optional<std::filesystem::path>
      moved; // where a damaged file was put aside
};
// A damaged file (bad header, length or checksum) is renamed data.bin.bad-<unix
// time> and reads as empty.
DataResult read_data(const std::filesystem::path &file, std::uint64_t now_unix);
bool write_data(const std::filesystem::path &file,
                std::string_view payload); // false over 1 MiB

std::uint32_t crc32(std::string_view bytes);

// Developer mode (research R16): GTASAMF_DEVMODE=1 in the environment, or
// `dev_mode = 1` in <state_dir>/gtasamf.ini (any section). Off otherwise.
bool dev_mode_requested(const std::filesystem::path &state_dir);

} // namespace gtasamf::mods
