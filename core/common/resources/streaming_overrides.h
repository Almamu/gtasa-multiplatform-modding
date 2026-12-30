// Archive entries served from packs (spec 008, research R2/R6, data-model.md
// "Streaming override"). No stand-in archive: an overridden entry keeps its
// archive and position; its size becomes the pack file's and it's taken out of
// the game's batched reads (unchained on both sides); a read at its (archive,
// position) is served from the pack file on the core's own reader thread. Added
// entries get positions past their archive's end.
//
// Main thread: directory_loaded, directories_done, remap, read (the game's
// streaming code calls CdStreamRead on the main thread), status, sync,
// request_file_size. The reader thread only reads.
#pragma once

#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "common/resources/img_directory.h"
#include "common/resources/index.h"
#include "common/resources/resource_backend.h"

namespace gtasamf::resources {

struct CStreamingProblem {
  std::string m_Key;     // "models/gta3.img|infernus.txd"
  std::string m_Problem; // shadowed | added-unused | unknown-archive |
                         // too-big-until-restart
};

class CStreamingOverrides {
public:
  explicit CStreamingOverrides(CStreamingAccess &access);
  // A read the core couldn't make (the reader thread calls it): "key=...
  // file=... offset=... sectors=... got=..."
  void OnReadFailed(std::function<void(const std::string &)> report) {
    m_ReadFailed = std::move(report);
  }
  // The first read of each recorded entry (the game's thread that calls
  // CdStreamRead): its key
  void OnServed(std::function<void(const std::string &)> report) {
    m_Served = std::move(report);
  }
  ~CStreamingOverrides();

  // After the game loaded archive `image`'s directory
  // (CStreaming::LoadCdDirectory(char const*,int), after). Applies the index's
  // entries for that archive.
  void DirectoryLoaded(const CIndex *pIndex, int image);
  // After every archive's directory (CStreaming::LoadCdDirectory(), after):
  // added entries.
  void DirectoriesDone(const CIndex *pIndex);
  // A new index while the game runs (research R6): slots not being loaded
  // follow it; the others wait for the next remap. Returns how many slots
  // couldn't switch yet.
  int Remap(const CIndex *pIndex);

  // CdStreamRead(channel, buffer, posn, sectors): true if it was a recorded
  // position (queued to the reader); false: the game's own read.
  bool Read(int channel, void *pBuffer, uint32_t posn, uint32_t sectors);
  // CdStreamGetStatus / CdStreamSync for a channel the core is reading for;
  // nothing otherwise.
  std::optional<int> Status(int channel);
  std::optional<int> Sync(int channel);
  // Whether the core's read on `channel` is still going (true) or done with its
  // result not yet taken (false); nothing when the channel isn't the core's.
  // Takes nothing (sa_modern's CdStreamWait).
  std::optional<bool> Busy(int channel);
  // CStreaming::RequestFile(index, posn, size, image, flags): the recorded size
  // for a player.img entry. (The first request for an archive the game
  // registered late, player.img, matches the packs' entries of it.)
  std::optional<uint32_t> RequestFileSize(uint32_t posn, int image);

  const std::vector<CStreamingProblem> &Problems() const { return m_Problems; }
  size_t OverriddenCount() const { return m_Records.size(); }
  size_t AddedCount() const {
    return m_nAdded;
  } // names no archive has, placed past an archive's end

  void Stop(); // joins the reader

private:
  struct CRecord {
    int m_nSlot =
        -1; // -1: not a streaming slot (player.img's are read by position)
    int m_nImage = 0;
    uint32_t m_nPosn = 0, m_nSectors = 0;
    std::filesystem::path m_File;
    std::string m_Key;
    uint64_t m_nOffset =
        0; // the first byte in `file` (an entry of an archive in a pack)
  };
  struct COriginal {
    int m_nImage = 0;
    uint32_t m_nPosn = 0, m_nSize = 0;
    int m_nNextOnCd = -1;
  };
  struct CJob {
    int m_nChannel;
    void *m_pBuffer;
    std::filesystem::path m_File;
    uint32_t m_nSectors;
    uint64_t m_nOffset;
    std::string m_Key;
  };
  enum eChannel { CHANNEL_IDLE, CHANNEL_BUSY, CHANNEL_DONE, CHANNEL_FAILED };

  const CImgDirectory *Directory(int image);
  void BuildPredecessors(); // who links to whom on CD, once per pass
  void Unchain(int slot);
  void Apply(int slot, const CRecord &r);
  void Restore(int slot);
  void ReaderMain();
  void KeptApart(int image); // the index's entries of a kept-apart archive, by
                             // position, once per archive
  bool Fits(uint32_t sectors);
  static uint32_t SectorsOf(uint64_t bytes) {
    return uint32_t((bytes + SECTOR_BYTES - 1) / SECTOR_BYTES);
  }
  uint32_t ReadPosition(int image, uint32_t posn) const;
  // A key whose file is set at start and kept (spec 009 FR-010): the streamed
  // IPLs, data the game reads once.
  static bool IsStartOnly(const std::string &key) {
    return key.size() > 4 && key.compare(key.size() - 4, 4, ".ipl") == 0;
  }

  CStreamingAccess &m_Access;
  std::map<int, CImgDirectory> m_Directories; // by image
  std::unordered_map<uint32_t, CRecord>
      m_Records; // by read position (handle << 24 | posn)
  std::unordered_map<int, COriginal>
      m_Originals; // slots the core changed: the game's own values
  std::map<int, uint32_t>
      m_NextAdded;         // per image: the next free sector past its end
  std::vector<int> m_Pred; // per slot: the slot whose next on CD it is, or -1
  std::vector<CStreamingProblem> m_Problems;
  std::set<std::string> m_Matched; // named keys applied to an archive's slot
  size_t m_nAdded = 0;
  std::function<void(const std::string &)> m_ReadFailed;
  std::function<void(const std::string &)> m_Served;
  std::set<std::string> m_ServedKeys; // keys reported once
  const CIndex *m_pKeptIndex =
      nullptr; // the latest index (snapshots live until the session stops)
  std::set<int> m_KeptChecked; // archives kept_apart has looked at

  std::mutex m_Mutex;
  std::condition_variable m_Cv, m_DoneCv;
  std::deque<CJob> m_Jobs;
  std::map<int, eChannel> m_Channels;
  bool m_bStopping = false;
  std::thread m_Reader;
};

} // namespace gtasamf::resources
