// Spec 008: packs' sounds and tracks (research R4, R5). Lookup file layouts
// from gtasa-windows-matching (Audio/AEBankLoader.h, AETrackLoader.h):
// PakFiles.dat 52-byte entries (name[12], 10 sectors), BankLkup.dat and
// TrakLkup.dat 12-byte entries (pak u8 + 3 pad, offset u32, bytes u32),
// StrmPaks.dat 16-byte entries (name[12], sector u32).
#include "common/resources/audio_overrides.h"
#include "common/resources/path_text.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <functional>

namespace gtasamf::resources {
namespace fs = std::filesystem;
namespace {

std::uint32_t u32(const std::uint8_t *p) {
  return p[0] | (p[1] << 8) | (p[2] << 16) | (std::uint32_t(p[3]) << 24);
}

std::vector<std::uint8_t> read_all(const fs::path &p) {
  std::ifstream f(p, std::ios::binary);
  return std::vector<std::uint8_t>((std::istreambuf_iterator<char>(f)),
                                   std::istreambuf_iterator<char>());
}

std::vector<std::string> names(const std::vector<std::uint8_t> &b,
                               std::size_t stride) {
  std::vector<std::string> out;
  for (std::size_t at = 0; at + stride <= b.size(); at += stride) {
    std::string n;
    for (std::size_t i = 0; i < 12 && b[at + i] != 0; ++i)
      n.push_back(char(std::tolower(b[at + i])));
    out.push_back(n);
  }
  return out;
}

// Each entry's (pak, 1-based number in its pak's file order)
template <typename Place>
std::vector<Place> places(const std::vector<std::uint8_t> &lookup,
                          const std::vector<std::string> &paks) {
  struct Item {
    std::size_t index;
    std::uint8_t pak;
    std::uint32_t offset;
  };
  std::vector<Item> items;
  for (std::size_t at = 0, i = 0; at + 12 <= lookup.size(); at += 12, ++i)
    items.push_back({i, lookup[at], u32(&lookup[at + 4])});
  std::vector<Place> out(items.size());
  std::vector<Item> sorted = items;
  std::stable_sort(
      sorted.begin(), sorted.end(), [](const Item &a, const Item &b) {
        return a.pak != b.pak ? a.pak < b.pak : a.offset < b.offset;
      });
  std::map<std::uint8_t, int> count;
  for (const Item &it : sorted) {
    out[it.index].pak = it.pak < paks.size() ? paks[it.pak] : std::string();
    out[it.index].number = ++count[it.pak];
  }
  return out;
}

} // namespace

void AudioKeys::load_bytes(const std::vector<std::uint8_t> &pak_files,
                           const std::vector<std::uint8_t> &bank_lookup,
                           const std::vector<std::uint8_t> &stream_paks,
                           const std::vector<std::uint8_t> &track_lookup) {
  banks_ = places<Place>(bank_lookup, names(pak_files, 52));
  tracks_ = places<Place>(track_lookup, names(stream_paks, 16));
}

void AudioKeys::load(const fs::path &config) {
  load_bytes(
      read_all(config / "PakFiles.dat"), read_all(config / "BankLkup.dat"),
      read_all(config / "StrmPaks.dat"), read_all(config / "TrakLkup.dat"));
}

std::string AudioKeys::sound_key(int bank, int sound) const {
  if (bank < 0 || std::size_t(bank) >= banks_.size() || sound < 0 ||
      banks_[std::size_t(bank)].pak.empty())
    return {};
  const Place &p = banks_[std::size_t(bank)];
  return "sfx|" + p.pak + "|" + std::to_string(p.number) + "|" +
         std::to_string(sound + 1);
}

std::string AudioKeys::track_key(int track) const {
  if (track < 0 || std::size_t(track) >= tracks_.size() ||
      tracks_[std::size_t(track)].pak.empty())
    return {};
  const Place &p = tracks_[std::size_t(track)];
  return "stream|" + p.pak + "|" + std::to_string(p.number);
}

// --- the track cache
// -------------------------------------------------------------------------------

TrackCache::TrackCache(fs::path dir, std::uint64_t cap_bytes,
                       std::function<void(const std::string &)> log)
    : dir_(std::move(dir)), cap_(cap_bytes), log_(std::move(log)) {
  std::error_code ec;
  fs::create_directories(dir_, ec);
  thread_ = std::thread([this] { worker(); });
}

TrackCache::~TrackCache() {
  {
    std::lock_guard<std::mutex> lock(mutex_);
    stopping_ = true;
  }
  cv_.notify_all();
  if (thread_.joinable())
    thread_.join();
}

fs::path TrackCache::cached_name(const fs::path &source) const {
  std::error_code ec;
  const auto size = fs::file_size(source, ec);
  const auto time = fs::last_write_time(source, ec).time_since_epoch().count();
  const std::size_t h = std::hash<std::string>{}(
      utf8_generic(source) + "|" + std::to_string(size) + "|" +
      std::to_string(static_cast<long long>(time)));
  char name[32];
  std::snprintf(name, sizeof name, "%016llx.wav",
                static_cast<unsigned long long>(h));
  return dir_ / name;
}

std::optional<fs::path> TrackCache::get(const fs::path &source) {
  const fs::path cached = cached_name(source);
  std::error_code ec;
  if (fs::exists(cached, ec)) {
    fs::last_write_time(cached, fs::file_time_type::clock::now(),
                        ec); // recently used
    return cached;
  }
  prepare(source);
  return std::nullopt;
}

void TrackCache::prepare(const fs::path &source) {
  std::error_code ec;
  if (fs::exists(cached_name(source), ec))
    return;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!queued_.emplace(utf8_generic(source), true).second)
      return;
    queue_.push_back(source);
  }
  cv_.notify_all();
}

void TrackCache::wait_idle() {
  std::unique_lock<std::mutex> lock(mutex_);
  idle_cv_.wait(lock, [&] { return queue_.empty() && !busy_; });
}

void TrackCache::trim() {
  std::error_code ec;
  std::vector<std::pair<fs::file_time_type, fs::path>> files;
  std::uint64_t total = 0;
  for (fs::directory_iterator it(dir_, ec), end; !ec && it != end;
       it.increment(ec)) {
    if (it->path().extension() != ".wav")
      continue;
    total += it->file_size(ec);
    files.emplace_back(it->last_write_time(ec), it->path());
  }
  std::sort(files.begin(), files.end());
  for (auto &[time, path] : files) {
    if (total <= cap_)
      break;
    const auto size = fs::file_size(path, ec);
    if (fs::remove(path, ec))
      total -= size;
  }
}

void TrackCache::worker() {
  for (;;) {
    fs::path source;
    {
      std::unique_lock<std::mutex> lock(mutex_);
      busy_ = false;
      idle_cv_.notify_all();
      cv_.wait(lock, [&] { return stopping_ || !queue_.empty(); });
      if (stopping_)
        return;
      source = queue_.front();
      queue_.pop_front();
      busy_ = true;
    }
    const auto t0 = std::chrono::steady_clock::now();
    std::string error;
    std::optional<Pcm> pcm = decode_audio_file(source, &error);
    if (pcm) {
      const std::vector<std::uint8_t> wav = encode_wav(to_stereo(*pcm));
      const fs::path cached = cached_name(source);
      fs::path tmp = cached;
      tmp += ".tmp";
      {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        f.write(reinterpret_cast<const char *>(wav.data()),
                static_cast<std::streamsize>(wav.size()));
      }
      std::error_code ec;
      fs::rename(tmp, cached, ec);
      trim();
      const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                          std::chrono::steady_clock::now() - t0)
                          .count();
      if (log_)
        log_("file=\"" + utf8_generic(source) + "\" ms=" + std::to_string(ms) +
             " bytes=" + std::to_string(wav.size()));
    } else if (log_) {
      log_("file=\"" + utf8_generic(source) +
           "\" problem=undecodable detail=\"" + error + "\"");
    }
    std::lock_guard<std::mutex> lock(mutex_);
    queued_.erase(utf8_generic(source));
  }
}

// --- the overrides
// ---------------------------------------------------------------------------------

AudioOverrides::AudioOverrides(AudioKeys keys,
                               std::unique_ptr<TrackCache> cache,
                               std::function<void(const std::string &)> problem)
    : keys_(std::move(keys)), cache_(std::move(cache)),
      problem_(std::move(problem)) {}

const Pcm *AudioOverrides::sound(const Index *index, int bank, int sound) {
  if (!index)
    return nullptr;
  const std::string key = keys_.sound_key(bank, sound);
  if (key.empty())
    return nullptr;
  const IndexedFile *f = index->find(key);
  if (!f)
    return nullptr;
  std::lock_guard<std::mutex> lock(mutex_);
  const std::string path = utf8_generic(f->file->path);
  auto it = sounds_.find(path);
  if (it == sounds_.end()) {
    std::string error;
    std::optional<Pcm> pcm = decode_audio_file(f->file->path, &error);
    if (pcm && pcm->rate > 65535)
      error = "rate over 65535 Hz";
    else if (pcm && pcm->samples.empty())
      error = "no samples";
    std::unique_ptr<Pcm> mono;
    if (pcm && error.empty())
      mono = std::make_unique<Pcm>(to_mono(*pcm));
    else if (problem_)
      problem_("id=" + index->entries[std::size_t(f->entry)].id + " key=\"" +
               f->file->key + "\" file=\"" + utf8(f->file->path.filename()) +
               "\" problem=undecodable detail=\"" + error + "\"");
    it = sounds_.emplace(path, std::move(mono))
             .first; // a failure is kept too: decoded once
  }
  if (it->second)
    note_served(key, "sound");
  return it->second.get();
}

std::optional<fs::path> AudioOverrides::track(const Index *index, int track) {
  if (!index || !cache_)
    return std::nullopt;
  const std::string key = keys_.track_key(track);
  if (key.empty())
    return std::nullopt;
  const IndexedFile *f = index->find(key);
  if (!f)
    return std::nullopt;
  std::optional<fs::path> wav = cache_->get(f->file->path);
  if (wav)
    note_served(key, "track");
  return wav;
}

std::optional<fs::path> AudioOverrides::track_source(const Index *index,
                                                     int track) {
  if (!index)
    return std::nullopt;
  const std::string key = keys_.track_key(track);
  if (key.empty())
    return std::nullopt;
  const IndexedFile *f = index->find(key);
  if (!f)
    return std::nullopt;
  note_served(key, "track");
  return f->file->path;
}

int AudioOverrides::loop_start(const Pcm &replacement, int original) {
  if (replacement.loop_start >= 0 && replacement.loop_start <= 32767 &&
      std::size_t(replacement.loop_start) < replacement.frames())
    return int(replacement.loop_start);
  return original == -1 ? -1 : 0;
}

void AudioOverrides::prepare(const Index *index) {
  if (!index || !cache_)
    return;
  for (const auto &[key, f] : index->files)
    if (f.file->kind == AssetKind::Track)
      cache_->prepare(f.file->path);
}

} // namespace gtasamf::resources

namespace gtasamf::resources {

void AudioOverrides::note_served(const std::string &key, const char *kind) {
  if (!served_)
    return;
  std::lock_guard<std::mutex> lock(served_mutex_);
  if (served_keys_.insert(key).second)
    served_(key, kind);
}

} // namespace gtasamf::resources
