// Spec 009: merged and generated data files kept between runs (research R4,
// data-model.md "Cache listing"): <dir>/<file name> and a listing beside it of
// its inputs (path, size, modification time, a content hash), the order and
// gtasamf's version. Reused only when all of them match; never the game's
// folder; safe to delete.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace gtasamf::resources {

class CDataCache {
public:
  CDataCache(std::filesystem::path dir, std::string version);

  // The cached file for `name` (lower case, "handling.cfg") made from these
  // inputs in this order, or nothing.
  std::optional<std::filesystem::path>
  Find(const std::string &name,
       const std::vector<std::filesystem::path> &inputs,
       const std::string &order) const;
  // Writes `text` for `name` with its listing (a temporary file, then a
  // rename); the cached file, or nothing if it couldn't be written.
  std::optional<std::filesystem::path>
  Store(const std::string &name,
        const std::vector<std::filesystem::path> &inputs,
        const std::string &order, const std::string &text) const;

private:
  std::string Listing(const std::vector<std::filesystem::path> &inputs,
                      const std::string &order) const;
  static bool WriteFile(const std::filesystem::path &path,
                        const std::string &text);

  std::filesystem::path m_Dir;
  std::string m_Version;
};

} // namespace gtasamf::resources
