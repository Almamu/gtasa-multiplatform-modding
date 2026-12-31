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
// dir>/mods and state_dir = <game dir>/gtasamf, on retail and (since 0.7.3) on
// embedded builds, whose game dir is the host's game_dir.
struct CStoragePaths {
  std::filesystem::path m_ModsDir;
  std::filesystem::path m_StateDir;

  std::filesystem::path EnabledFile() const { return m_StateDir / "mods.ini"; }
  std::filesystem::path ModDataDir(std::string_view id) const {
    return m_StateDir / "mod-data" / std::string(id);
  }
  std::filesystem::path SettingsFile(std::string_view id) const {
    return ModDataDir(id) / "settings.ini";
  }
  std::filesystem::path DataFile(std::string_view id) const {
    return ModDataDir(id) / "data.bin";
  }

  // Copies gtasamf's state from `from` (the folder a version before 0.7.3 kept
  // it in, the user folder on embedded builds) into m_StateDir, once: each file
  // or folder only if m_StateDir hasn't got it, so the state never lives in two
  // places. Returns how many were copied.
  size_t AdoptState(const std::filesystem::path &from) const;
  // Whether m_StateDir can be written (a read-only game folder can't: packs and
  // mods are read, the order and on/off aren't saved).
  bool StateWritable() const;
};

// Writes `bytes` to `path` through `path.tmp` and a rename. Creates the
// folders.
bool AtomicWrite(const std::filesystem::path &path, std::string_view bytes);

// gtasamf/mods.ini: [mods] <id> = enabled|disabled. Unknown or missing ids
// aren't in the map.
std::map<std::string, bool> LoadEnabled(const std::filesystem::path &file);
bool SaveEnabled(const std::filesystem::path &file,
                 const std::map<std::string, bool> &states);

// A mod's settings: names [A-Za-z0-9_.]{1,64}, values ≤ 1 KiB, at most 256
// settings.
class CSettings {
public:
  static constexpr size_t MAX_SETTINGS = 256;
  static constexpr size_t MAX_VALUE = 1024;

  enum eSet { SET_OK, SET_BAD_NAME, SET_TOO_LONG, SET_TOO_MANY };

  bool Load(const std::filesystem::path
                &file); // false (and empty) when the file is missing
  bool Save(const std::filesystem::path &file) const;
  std::optional<std::string> Get(std::string_view name) const;
  eSet Set(std::string_view name, std::string_view value);
  size_t Size() const { return m_Values.size(); }
  bool Dirty() const { return m_bDirty; }

private:
  std::map<std::string, std::string> m_Values;
  bool m_bDirty = false;
};

// data.bin: "GSMD", u32 version (1), u32 length, u32 CRC-32, then the payload
// (≤ 1 MiB).
inline constexpr size_t MAX_SAVED_DATA = 1024 * 1024;

enum eDataRead { DATA_READ_OK, DATA_READ_MISSING, DATA_READ_DAMAGED };
struct CDataResult {
  eDataRead m_Status = DATA_READ_MISSING;
  std::string m_Bytes; // empty unless Ok
  std::optional<std::filesystem::path>
      m_Moved; // where a damaged file was put aside
};
// A damaged file (bad header, length or checksum) is renamed data.bin.bad-<unix
// time> and reads as empty.
CDataResult ReadData(const std::filesystem::path &file, uint64_t nowUnix);
bool WriteData(const std::filesystem::path &file,
               std::string_view payload); // false over 1 MiB

uint32_t Crc32(std::string_view bytes);

// Developer mode (research R16): GTASAMF_DEVMODE=1 in the environment, or
// `dev_mode = 1` in <state_dir>/gtasamf.ini (any section). Off otherwise.
bool DevModeRequested(const std::filesystem::path &stateDir);

} // namespace gtasamf::mods
