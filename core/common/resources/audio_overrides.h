// Packs' sounds and tracks (spec 008, research R4/R5,
// contracts/pack-format.md). The game names a sound by its global bank ID and
// its index in the bank, a track by its global track ID; a pack names them as
// audio/sfx/<PAK>/Bank_NNN/sound_NNN and audio/streams/<PAK>/Track_NNN
// (Android's scheme, 1-based, the bank and track numbered in their pak's file
// order). The game's lookup files say which is which (reading them is fine:
// FR-002a forbids only overriding data files).
#pragma once

#include <condition_variable>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <thread>
#include <vector>

#include "common/resources/audio_decode.h"
#include "common/resources/index.h"

namespace gtasamf::resources {

// audio/CONFIG's PakFiles.dat + BankLkup.dat (sounds) and StrmPaks.dat +
// TrakLkup.dat (tracks).
class CAudioKeys {
public:
  // Reads the four files from `config` (the game's audio/CONFIG folder);
  // missing ones leave that half empty.
  void Load(const std::filesystem::path &config);
  // From the files' bytes (tests).
  void LoadBytes(const std::vector<uint8_t> &pakFiles,
                 const std::vector<uint8_t> &bankLookup,
                 const std::vector<uint8_t> &streamPaks,
                 const std::vector<uint8_t> &trackLookup);

  // "sfx|genrl|3|12" for the game's bank 42 and sound 11 (0-based), or empty
  // for an unknown bank
  std::string SoundKey(int bank, int sound) const;
  // "stream|ch|4" for the game's track 1234, or empty
  std::string TrackKey(int track) const;

  size_t Banks() const { return m_Banks.size(); }
  size_t Tracks() const { return m_Tracks.size(); }

private:
  struct CPlace {
    std::string m_Pak; // lower case
    int m_nNumber = 0; // 1-based, in its pak's file order
  };
  std::vector<CPlace> m_Banks, m_Tracks;
};

// The cache of decoded tracks (gtasamf/cache/audio/): a pack's track decoded
// once to a 16-bit stereo WAV the game's own WAV decoder plays, named by a hash
// of the source's path, size and time. Decoded in the background; capped, the
// oldest removed first.
class CTrackCache {
public:
  CTrackCache(std::filesystem::path dir, uint64_t capBytes,
              std::function<void(const std::string &)> log);
  ~CTrackCache();

  // The cached WAV for a pack's track, or nothing if it isn't decoded (yet);
  // queues it then.
  std::optional<std::filesystem::path> Get(const std::filesystem::path &source);
  void Prepare(
      const std::filesystem::path &source); // queue it (the index was rebuilt)
  void WaitIdle();                          // tests

private:
  std::filesystem::path CachedName(const std::filesystem::path &source) const;
  void Worker();
  void Trim();

  std::filesystem::path m_Dir;
  uint64_t m_nCap;
  std::function<void(const std::string &)> m_Log;
  std::mutex m_Mutex;
  std::condition_variable m_Cv, m_IdleCv;
  std::deque<std::filesystem::path> m_Queue;
  std::map<std::string, bool> m_Queued;
  bool m_bBusy = false, m_bStopping = false;
  std::thread m_Thread;
};

// What the game's audio points ask: a replacement sound's PCM (kept for the
// session: the game keeps reading a looping sound's buffer) and a replacement
// track's WAV.
class CAudioOverrides {
public:
  // `problem`: a pack file that can't be used ("file=\"...\" detail=\"...\""),
  // logged as PACK_PROBLEM undecodable
  CAudioOverrides(CAudioKeys keys, std::unique_ptr<CTrackCache> cache,
                  std::function<void(const std::string &)> problem = {});

  // CAEMP3BankLoader::GetSoundBuffer / GetLoopOffset: the game's bank and sound
  // (0-based); nothing when no pack replaces it or it can't be decoded. Main
  // thread.
  const CPcm *Sound(const CIndex *pIndex, int bank, int sound);
  // CAETrackLoader::GetDataStream: the cached WAV for the game's track, or
  // nothing. The stream thread.
  std::optional<std::filesystem::path> Track(const CIndex *pIndex, int track);
  // The pack's own file for the game's track (a build whose decoder reads it as
  // is: PC's Vorbis). Any thread.
  std::optional<std::filesystem::path> TrackSource(const CIndex *pIndex,
                                                   int track);
  // The loop start (in frames) to give the game for a replacement: its smpl
  // loop if it has one that fits the game's 16-bit field, else from the start
  // if the game's sound looped (`original` != -1), else -1.
  static int LoopStart(const CPcm &replacement, int original);
  // A new index: tracks queued for decoding.
  void Prepare(const CIndex *pIndex);

  const CAudioKeys &Keys() const { return m_Keys; }
  CTrackCache *Cache() { return m_Cache.get(); }
  // The first time each pack sound or track is handed to the game (PACK_SERVED,
  // debug).
  void OnServed(std::function<void(const std::string &, const char *)> report) {
    m_Served = std::move(report);
  }

private:
  CAudioKeys m_Keys;
  std::unique_ptr<CTrackCache> m_Cache;
  std::function<void(const std::string &)> m_Problem;
  std::function<void(const std::string &, const char *)> m_Served; // key, kind
  std::set<std::string> m_ServedKeys;
  std::mutex m_ServedMutex;
  void NoteServed(const std::string &key, const char *pKind);
  std::mutex m_Mutex;
  std::map<std::string, std::unique_ptr<CPcm>>
      m_Sounds; // by file path: decoded once, kept
};

} // namespace gtasamf::resources
