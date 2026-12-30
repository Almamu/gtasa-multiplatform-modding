// Spec 009: the data-file cache (research R4).
#include "common/resources/data_cache.h"

#include <chrono>
#include <fstream>
#include <iterator>
#include <system_error>

#include "common/resources/path_text.h"
#include "common/sha256.h"

namespace gtasamf::resources {
namespace fs = std::filesystem;

CDataCache::CDataCache(fs::path dir, std::string version)
    : m_Dir(std::move(dir)), m_Version(std::move(version)) {}

std::string CDataCache::Listing(const std::vector<fs::path> &inputs,
                                const std::string &order) const {
  std::string listing = "version\t" + m_Version + "\norder\t" + order + "\n";
  for (const fs::path &p : inputs) {
    std::error_code ec;
    const auto size = fs::file_size(p, ec);
    const auto time = fs::last_write_time(p, ec);
    std::ifstream in(p, std::ios::binary);
    CSha256 sha;
    char buf[64 * 1024];
    while (in.read(buf, sizeof buf) || in.gcount() > 0)
      sha.Update(buf, static_cast<size_t>(in.gcount()));
    listing += "input\t" + Utf8Generic(p) + "\t" +
               std::to_string(ec ? 0 : size) + "\t" +
               std::to_string(time.time_since_epoch().count()) + "\t" +
               ToHex(sha.Finish()) + "\n";
  }
  return listing;
}

bool CDataCache::WriteFile(const fs::path &path, const std::string &text) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  fs::path temp = path;
  temp += ".tmp";
  {
    std::ofstream out(temp, std::ios::binary | std::ios::trunc);
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    if (!out)
      return false;
  }
  fs::rename(temp, path, ec);
  return !ec;
}

std::optional<fs::path> CDataCache::Find(const std::string &name,
                                         const std::vector<fs::path> &inputs,
                                         const std::string &order) const {
  const fs::path file = m_Dir / FromUtf8(name);
  fs::path listing = file;
  listing += ".listing";
  std::ifstream in(listing, std::ios::binary);
  const std::string stored{std::istreambuf_iterator<char>(in),
                           std::istreambuf_iterator<char>()};
  std::error_code ec;
  if (stored.empty() || stored != Listing(inputs, order) ||
      !fs::is_regular_file(file, ec))
    return std::nullopt;
  return file;
}

std::optional<fs::path> CDataCache::Store(const std::string &name,
                                          const std::vector<fs::path> &inputs,
                                          const std::string &order,
                                          const std::string &text) const {
  const fs::path file = m_Dir / FromUtf8(name);
  fs::path listing = file;
  listing += ".listing";
  if (!WriteFile(file, text) || !WriteFile(listing, Listing(inputs, order)))
    return std::nullopt;
  return file;
}

} // namespace gtasamf::resources
