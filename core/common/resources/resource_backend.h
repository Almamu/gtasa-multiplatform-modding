// What a build gives the resource layer (spec 008, research R10,
// contracts/embed-resources.md): the game's streaming table and archives for
// archive entries; the rest of the points come in as calls (loose opens,
// sounds, tracks). Retail implements it over named data (pc_resources.cpp),
// sa_modern over its game table (embed_resource_backend.cpp), host tests with a
// fake.
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

namespace gtasamf::resources {

struct CStreamingSlot {
  int m_nImage = 0;
  uint32_t m_nPosn = 0; // sectors from the archive's start
  uint32_t m_nSize = 0; // sectors; 0 = no position
  int m_nStatus = 0; // STRINFO_NOTLOADED 0, LOADED 1, LOADREQUESTED 2, LOADING
                     // 3, LARGEFILE 4
  int m_nNextOnCd = -1;
};

inline constexpr uint32_t SECTOR_BYTES = 2048;
inline constexpr int STATUS_NOT_LOADED = 0, STATUS_LOADED = 1;

class CStreamingAccess {
public:
  virtual ~CStreamingAccess() = default;

  // the archives the game registered (ms_files): their names as the game spells
  // them
  // ("MODELS\GTA3.IMG"), the file to read their directory from, and the read
  // handle (the top byte of a CdStreamRead position)
  virtual int ArchiveCount() const = 0;
  virtual std::string ArchiveName(int image) const = 0;
  virtual std::filesystem::path ArchivePath(int image) const = 0;
  virtual uint32_t ArchiveHandle(int image) const = 0;

  virtual int SlotCount() const = 0;
  virtual CStreamingSlot Slot(int index) const = 0;
  virtual void SetSlot(int index, int image, uint32_t posn, uint32_t size) = 0;
  virtual void SetNextOnCd(int index, int next) = 0;

  // the streaming buffer's size in sectors (the largest entry; one channel's
  // half), and growing it before the game allocates it (true if it was still
  // possible)
  virtual uint32_t BufferSectors() const = 0;
  virtual bool GrowBuffer(uint32_t sectors) = 0;

  // the streaming slot of a model or texture dictionary the game knows by name
  // but no archive has (added entries, FR-003), or -1
  virtual int SlotForName(std::string_view entryName) const = 0;
  // A read the core made for `channel` finished (the reader thread), for a
  // CdStream that waits on completions; polling builds ignore it.
  virtual void ReadCompleted(int /*channel*/, bool /*ok*/) {}
};

} // namespace gtasamf::resources
