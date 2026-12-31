// Spec 009: the data-file cache (research R4).
#include "common/resources/data_cache.h"

#include <chrono>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <system_error>

#include "common/resources/path_text.h"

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
    // a content hash, 64-bit FNV-1a: it only has to tell a changed file
    // (the embedded core has no SHA-256, core/CMakeLists.txt)
    std::ifstream in(p, std::ios::binary);
    uint64_t hash = 14695981039346656037ull;
    char buf[64 * 1024];
    while (in.read(buf, sizeof buf) || in.gcount() > 0)
      for (std::streamsize i = 0; i < in.gcount(); ++i)
        hash = (hash ^ static_cast<unsigned char>(buf[i])) * 1099511628211ull;
    listing += "input\t" + Utf8Generic(p) + "\t" +
               std::to_string(ec ? 0 : size) + "\t" +
               // libc++ counts file time in a 128-bit integer
               std::to_string(
                   static_cast<long long>(time.time_since_epoch().count())) +
               "\t" + std::to_string(hash) + "\n";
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
  fs::path file = m_Dir / FromUtf8(name); // not const: returned by move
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
  fs::path file = m_Dir / FromUtf8(name); // not const: returned by move
  fs::path listing = file;
  listing += ".listing";
  if (!WriteFile(file, text) || !WriteFile(listing, Listing(inputs, order)))
    return std::nullopt;
  return file;
}

} // namespace gtasamf::resources
