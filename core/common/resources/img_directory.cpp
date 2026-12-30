// Spec 008: reading an IMG archive's directory (W Core/Directory.h:10-16: posn
// u32, size u16, realSize u16, name[24]; the game uses realSize when it's
// non-zero, Core/FileLoader_overlay.cpp:2384).
#include "common/resources/img_directory.h"

#include <cctype>
#include <cstring>
#include <fstream>

namespace gtasamf::resources {
namespace {

uint32_t U32(const uint8_t *p_) {
  return p_[0] | (p_[1] << 8) | (p_[2] << 16) | (uint32_t(p_[3]) << 24);
}
uint16_t U16(const uint8_t *p_) {
  return static_cast<uint16_t>(p_[0] | (p_[1] << 8));
}

constexpr uint32_t MAX_ENTRIES = 65536;

} // namespace

std::optional<CImgDirectory> ParseImgDirectory(const uint8_t *pBytes,
                                               size_t size) {
  if (size < 8 || std::memcmp(pBytes, "VER2", 4) != 0)
    return std::nullopt;
  const uint32_t count = U32(pBytes + 4);
  if (count > MAX_ENTRIES || size < 8 + size_t(count) * 32)
    return std::nullopt;
  CImgDirectory d;
  d.m_Entries.reserve(count);
  for (uint32_t i = 0; i < count; ++i) {
    const uint8_t *pE = pBytes + 8 + size_t(i) * 32;
    CImgEntry entry;
    entry.m_nPosn = U32(pE);
    const uint16_t streamSize = U16(pE + 4), realSize = U16(pE + 6);
    entry.m_nSize = realSize ? realSize : streamSize;
    const char *pName = reinterpret_cast<const char *>(pE + 8);
    size_t len = 0;
    while (len < 24 && pName[len] != '\0')
      ++len;
    entry.m_Name.assign(pName, len);
    for (char &c : entry.m_Name)
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (entry.m_nPosn + entry.m_nSize > d.m_nEndSector)
      d.m_nEndSector = entry.m_nPosn + entry.m_nSize;
    d.m_Entries.push_back(std::move(entry));
  }
  return d;
}

std::optional<CImgDirectory>
ReadImgDirectory(const std::filesystem::path &archive) {
  std::ifstream f(archive, std::ios::binary);
  if (!f)
    return std::nullopt;
  uint8_t head[8];
  if (!f.read(reinterpret_cast<char *>(head), 8))
    return std::nullopt;
  if (std::memcmp(head, "VER2", 4) != 0)
    return std::nullopt;
  const uint32_t count = U32(head + 4);
  if (count > MAX_ENTRIES)
    return std::nullopt;
  std::vector<uint8_t> bytes(8 + size_t(count) * 32);
  std::memcpy(bytes.data(), head, 8);
  if (!f.read(reinterpret_cast<char *>(bytes.data() + 8),
              std::streamsize(count) * 32))
    return std::nullopt;
  return ParseImgDirectory(bytes.data(), bytes.size());
}

} // namespace gtasamf::resources
