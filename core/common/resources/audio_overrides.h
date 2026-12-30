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
class AudioKeys {
public:
  // Reads the four files from `config` (the game's audio/CONFIG folder);
  // missing ones leave that half empty.
  void load(const std::filesystem::path &config);
  // From the files' bytes (tests).
  void load_bytes(const std::vector<std::uint8_t> &pak_files,
                  const std::vector<std::uint8_t> &bank_lookup,
                  const std::vector<std::uint8_t> &stream_paks,
                  const std::vector<std::uint8_t> &track_lookup);

  // "sfx|genrl|3|12" for the game's bank 42 and sound 11 (0-based), or empty
  // for an unknown bank
  std::string sound_key(int bank, int sound) const;
  // "stream|ch|4" for the game's track 1234, or empty
  std::string track_key(int track) const;

  std::size_t banks() const { return banks_.size(); }
  std::size_t tracks() const { return tracks_.size(); }

private:
  struct Place {
    std::string pak; // lower case
    int number = 0;  // 1-based, in its pak's file order
  };
  std::vector<Place> banks_, tracks_;
};

// The cache of decoded tracks (gtasamf/cache/audio/): a pack's track decoded
// once to a 16-bit stereo WAV the game's own WAV decoder plays, named by a hash
// of the source's path, size and time. Decoded in the background; capped, the
// oldest removed first.
class TrackCache {
public:
  TrackCache(std::filesystem::path dir, std::uint64_t cap_bytes,
             std::function<void(const std::string &)> log);
  ~TrackCache();

  // The cached WAV for a pack's track, or nothing if it isn't decoded (yet);
  // queues it then.
  std::optional<std::filesystem::path> get(const std::filesystem::path &source);
  void prepare(
      const std::filesystem::path &source); // queue it (the index was rebuilt)
  void wait_idle();                         // tests

private:
  std::filesystem::path cached_name(const std::filesystem::path &source) const;
  void worker();
  void trim();

  std::filesystem::path dir_;
  std::uint64_t cap_;
  std::function<void(const std::string &)> log_;
  std::mutex mutex_;
  std::condition_variable cv_, idle_cv_;
  std::deque<std::filesystem::path> queue_;
  std::map<std::string, bool> queued_;
  bool busy_ = false, stopping_ = false;
  std::thread thread_;
};

// What the game's audio points ask: a replacement sound's PCM (kept for the
// session: the game keeps reading a looping sound's buffer) and a replacement
// track's WAV.
class AudioOverrides {
public:
  // `problem`: a pack file that can't be used ("file=\"...\" detail=\"...\""),
  // logged as PACK_PROBLEM undecodable
  AudioOverrides(AudioKeys keys, std::unique_ptr<TrackCache> cache,
                 std::function<void(const std::string &)> problem = {});

  // CAEMP3BankLoader::GetSoundBuffer / GetLoopOffset: the game's bank and sound
  // (0-based); nothing when no pack replaces it or it can't be decoded. Main
  // thread.
  const Pcm *sound(const Index *index, int bank, int sound);
  // CAETrackLoader::GetDataStream: the cached WAV for the game's track, or
  // nothing. The stream thread.
  std::optional<std::filesystem::path> track(const Index *index, int track);
  // The pack's own file for the game's track (a build whose decoder reads it as
  // is: PC's Vorbis). Any thread.
  std::optional<std::filesystem::path> track_source(const Index *index,
                                                    int track);
  // The loop start (in frames) to give the game for a replacement: its smpl
  // loop if it has one that fits the game's 16-bit field, else from the start
  // if the game's sound looped (`original` != -1), else -1.
  static int loop_start(const Pcm &replacement, int original);
  // A new index: tracks queued for decoding.
  void prepare(const Index *index);

  const AudioKeys &keys() const { return keys_; }
  TrackCache *cache() { return cache_.get(); }
  // The first time each pack sound or track is handed to the game (PACK_SERVED,
  // debug).
  void
  on_served(std::function<void(const std::string &, const char *)> report) {
    served_ = std::move(report);
  }

private:
  AudioKeys keys_;
  std::unique_ptr<TrackCache> cache_;
  std::function<void(const std::string &)> problem_;
  std::function<void(const std::string &, const char *)> served_; // key, kind
  std::set<std::string> served_keys_;
  std::mutex served_mutex_;
  void note_served(const std::string &key, const char *kind);
  std::mutex mutex_;
  std::map<std::string, std::unique_ptr<Pcm>>
      sounds_; // by file path: decoded once, kept
};

} // namespace gtasamf::resources
