// Spec 008: reading an IMG archive's directory (W Core/Directory.h:10-16: posn
// u32, size u16, realSize u16, name[24]; the game uses realSize when it's
// non-zero, Core/FileLoader_overlay.cpp:2384).
#include "common/resources/img_directory.h"

#include <cctype>
#include <cstring>
#include <fstream>

namespace gtasamf::resources {
namespace {

uint32_t u32(const uint8_t *p) {
  return p[0] | (p[1] << 8) | (p[2] << 16) | (uint32_t(p[3]) << 24);
}
uint16_t u16(const uint8_t *p) {
  return static_cast<uint16_t>(p[0] | (p[1] << 8));
}

constexpr uint32_t kMaxEntries = 65536;

} // namespace

std::optional<ImgDirectory> parse_img_directory(const uint8_t *bytes,
                                                size_t size) {
  if (size < 8 || std::memcmp(bytes, "VER2", 4) != 0)
    return std::nullopt;
  const uint32_t count = u32(bytes + 4);
  if (count > kMaxEntries || size < 8 + size_t(count) * 32)
    return std::nullopt;
  ImgDirectory d;
  d.entries.reserve(count);
  for (uint32_t i = 0; i < count; ++i) {
    const uint8_t *e = bytes + 8 + size_t(i) * 32;
    ImgEntry entry;
    entry.posn = u32(e);
    const uint16_t stream_size = u16(e + 4), real_size = u16(e + 6);
    entry.size = real_size ? real_size : stream_size;
    const char *name = reinterpret_cast<const char *>(e + 8);
    size_t len = 0;
    while (len < 24 && name[len] != '\0')
      ++len;
    entry.name.assign(name, len);
    for (char &c : entry.name)
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (entry.posn + entry.size > d.end_sector)
      d.end_sector = entry.posn + entry.size;
    d.entries.push_back(std::move(entry));
  }
  return d;
}

std::optional<ImgDirectory>
read_img_directory(const std::filesystem::path &archive) {
  std::ifstream f(archive, std::ios::binary);
  if (!f)
    return std::nullopt;
  uint8_t head[8];
  if (!f.read(reinterpret_cast<char *>(head), 8))
    return std::nullopt;
  if (std::memcmp(head, "VER2", 4) != 0)
    return std::nullopt;
  const uint32_t count = u32(head + 4);
  if (count > kMaxEntries)
    return std::nullopt;
  std::vector<uint8_t> bytes(8 + size_t(count) * 32);
  std::memcpy(bytes.data(), head, 8);
  if (!f.read(reinterpret_cast<char *>(bytes.data() + 8),
              std::streamsize(count) * 32))
    return std::nullopt;
  return parse_img_directory(bytes.data(), bytes.size());
}

} // namespace gtasamf::resources
