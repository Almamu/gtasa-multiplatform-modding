// Shared by the 008 resource tests: a scratch folder with packs, mods'
// resources/ and IMG archives written on the fly (no committed binaries), and a
// fake streaming table.
#pragma once

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <random>
#include <string>
#include <vector>

#include "common/resources/resource_backend.h"

namespace resources_test {

namespace fs = std::filesystem;

struct CScratch {
  fs::path m_Root;
  CScratch() {
    std::random_device rd;
    m_Root = fs::temp_directory_path() /
             ("gtasamf-res-" + std::to_string(rd()) + std::to_string(rd()));
    fs::create_directories(m_Root);
  }
  ~CScratch() {
    std::error_code ec;
    fs::remove_all(m_Root, ec);
  }
  fs::path Write(const std::string &rel, const std::string &bytes) {
    fs::path p = m_Root / rel;
    fs::create_directories(p.parent_path());
    std::ofstream f(p, std::ios::binary);
    f << bytes;
    return p;
  }
  static std::string Read(const fs::path &p) {
    std::ifstream f(p, std::ios::binary);
    return {std::istreambuf_iterator<char>(f),
            std::istreambuf_iterator<char>()};
  }
};

struct CImgSpec {
  std::string m_Name;
  uint32_t m_nPosn, m_nSize;
};

// A VER2 archive: the directory, then each entry's sectors filled with its
// first letter.
inline std::string MakeImg(const std::vector<CImgSpec> &entries) {
  std::string out = "VER2";
  auto u32 = [&](uint32_t v) {
    for (int i = 0; i < 4; ++i)
      out.push_back(char((v >> (8 * i)) & 0xff));
  };
  auto u16 = [&](uint16_t v) {
    out.push_back(char(v & 0xff));
    out.push_back(char(v >> 8));
  };
  u32(uint32_t(entries.size()));
  uint32_t end = 0;
  for (const CImgSpec &e : entries) {
    u32(e.m_nPosn);
    u16(uint16_t(e.m_nSize));
    u16(0);
    char name[24] = {};
    // name is zeroed and at most 23 bytes go in: the directory's 24 keep a
    // terminator NOLINTNEXTLINE(bugprone-not-null-terminated-result)
    std::memcpy(name, e.m_Name.data(), std::min<size_t>(e.m_Name.size(), 23));
    out.append(name, 24);
    end = std::max(end, e.m_nPosn + e.m_nSize);
  }
  out.resize(size_t(end) * 2048, '\0');
  for (const CImgSpec &e : entries)
    std::memset(&out[size_t(e.m_nPosn) * 2048], e.m_Name[0],
                size_t(e.m_nSize) * 2048);
  return out;
}

// The game's streaming table and archives, in memory.
struct CFakeStreaming : gtasamf::resources::CStreamingAccess {
  struct CArchive {
    std::string m_Name;
    fs::path m_Path;
    uint32_t m_nHandle;
  };
  std::vector<CArchive> m_Archives;
  std::vector<gtasamf::resources::CStreamingSlot> m_Slots;
  uint32_t m_nBuffer = 16;
  bool m_bCanGrow = true;
  std::vector<std::pair<std::string, int>> m_ByName;

  int ArchiveCount() const override { return int(m_Archives.size()); }
  std::string ArchiveName(int i) const override {
    return m_Archives[size_t(i)].m_Name;
  }
  fs::path ArchivePath(int i) const override {
    return m_Archives[size_t(i)].m_Path;
  }
  uint32_t ArchiveHandle(int i) const override {
    return m_Archives[size_t(i)].m_nHandle;
  }
  int SlotCount() const override { return int(m_Slots.size()); }
  gtasamf::resources::CStreamingSlot Slot(int i) const override {
    return m_Slots[size_t(i)];
  }
  void SetSlot(int i, int image, uint32_t posn, uint32_t size) override {
    m_Slots[size_t(i)].m_nImage = image;
    m_Slots[size_t(i)].m_nPosn = posn;
    m_Slots[size_t(i)].m_nSize = size;
  }
  void SetNextOnCd(int i, int next) override {
    m_Slots[size_t(i)].m_nNextOnCd = next;
  }
  uint32_t BufferSectors() const override { return m_nBuffer; }
  bool GrowBuffer(uint32_t s) override {
    if (!m_bCanGrow)
      return false;
    m_nBuffer = std::max(m_nBuffer, s);
    return true;
  }
  int SlotForName(std::string_view n) const override {
    for (auto &[name, slot] : m_ByName)
      if (name == n)
        return slot;
    return -1;
  }
};

} // namespace resources_test
