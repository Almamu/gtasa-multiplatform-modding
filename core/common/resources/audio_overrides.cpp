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

uint32_t U32(const uint8_t *p_) {
  return p_[0] | (p_[1] << 8) | (p_[2] << 16) | (uint32_t(p_[3]) << 24);
}

std::vector<uint8_t> ReadAll(const fs::path &p) {
  std::ifstream f(p, std::ios::binary);
  return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)),
                              std::istreambuf_iterator<char>());
}

std::vector<std::string> Names(const std::vector<uint8_t> &b, size_t stride) {
  std::vector<std::string> out;
  for (size_t at = 0; at + stride <= b.size(); at += stride) {
    std::string n;
    for (size_t i = 0; i < 12 && b[at + i] != 0; ++i)
      n.push_back(char(std::tolower(b[at + i])));
    out.push_back(n);
  }
  return out;
}

// Each entry's (pak, 1-based number in its pak's file order)
template <typename Place>
std::vector<Place> Places(const std::vector<uint8_t> &lookup,
                          const std::vector<std::string> &paks) {
  struct CItem {
    size_t m_nIndex;
    uint8_t m_nPak;
    uint32_t m_nOffset;
  };
  std::vector<CItem> items;
  for (size_t at = 0, i = 0; at + 12 <= lookup.size(); at += 12, ++i)
    items.push_back({i, lookup[at], U32(&lookup[at + 4])});
  std::vector<Place> out(items.size());
  std::vector<CItem> sorted = items;
  std::stable_sort(sorted.begin(), sorted.end(),
                   [](const CItem &a, const CItem &b) {
                     return a.m_nPak != b.m_nPak ? a.m_nPak < b.m_nPak
                                                 : a.m_nOffset < b.m_nOffset;
                   });
  std::map<uint8_t, int> count;
  for (const CItem &it : sorted) {
    out[it.m_nIndex].m_Pak =
        it.m_nPak < paks.size() ? paks[it.m_nPak] : std::string();
    out[it.m_nIndex].m_nNumber = ++count[it.m_nPak];
  }
  return out;
}

} // namespace

void CAudioKeys::LoadBytes(const std::vector<uint8_t> &pakFiles,
                           const std::vector<uint8_t> &bankLookup,
                           const std::vector<uint8_t> &streamPaks,
                           const std::vector<uint8_t> &trackLookup) {
  m_Banks = Places<CPlace>(bankLookup, Names(pakFiles, 52));
  m_Tracks = Places<CPlace>(trackLookup, Names(streamPaks, 16));
}

void CAudioKeys::Load(const fs::path &config) {
  LoadBytes(ReadAll(config / "PakFiles.dat"), ReadAll(config / "BankLkup.dat"),
            ReadAll(config / "StrmPaks.dat"), ReadAll(config / "TrakLkup.dat"));
}

std::string CAudioKeys::SoundKey(int bank, int sound) const {
  if (bank < 0 || size_t(bank) >= m_Banks.size() || sound < 0 ||
      m_Banks[size_t(bank)].m_Pak.empty())
    return {};
  const CPlace &p = m_Banks[size_t(bank)];
  return "sfx|" + p.m_Pak + "|" + std::to_string(p.m_nNumber) + "|" +
         std::to_string(sound + 1);
}

std::string CAudioKeys::TrackKey(int track) const {
  if (track < 0 || size_t(track) >= m_Tracks.size() ||
      m_Tracks[size_t(track)].m_Pak.empty())
    return {};
  const CPlace &p = m_Tracks[size_t(track)];
  return "stream|" + p.m_Pak + "|" + std::to_string(p.m_nNumber);
}

// --- the track cache
// -------------------------------------------------------------------------------

CTrackCache::CTrackCache(fs::path dir, uint64_t capBytes,
                         std::function<void(const std::string &)> log)
    : m_Dir(std::move(dir)), m_nCap(capBytes), m_Log(std::move(log)) {
  std::error_code ec;
  fs::create_directories(m_Dir, ec);
  m_Thread = std::thread([this] { Worker(); });
}

CTrackCache::~CTrackCache() {
  {
    std::lock_guard<std::mutex> lock(m_Mutex);
    m_bStopping = true;
  }
  m_Cv.notify_all();
  if (m_Thread.joinable())
    m_Thread.join();
}

fs::path CTrackCache::CachedName(const fs::path &source) const {
  std::error_code ec;
  const auto size = fs::file_size(source, ec);
  const auto time = fs::last_write_time(source, ec).time_since_epoch().count();
  const size_t h = std::hash<std::string>{}(
      Utf8Generic(source) + "|" + std::to_string(size) + "|" +
      std::to_string(static_cast<long long>(time)));
  char name[32];
  std::snprintf(name, sizeof name, "%016llx.wav",
                static_cast<unsigned long long>(h));
  return m_Dir / name;
}

std::optional<fs::path> CTrackCache::Get(const fs::path &source) {
  fs::path cached = CachedName(source); // not const: returned by move
  std::error_code ec;
  if (fs::exists(cached, ec)) {
    fs::last_write_time(cached, fs::file_time_type::clock::now(),
                        ec); // recently used
    return cached;
  }
  Prepare(source);
  return std::nullopt;
}

void CTrackCache::Prepare(const fs::path &source) {
  std::error_code ec;
  if (fs::exists(CachedName(source), ec))
    return;
  {
    std::lock_guard<std::mutex> lock(m_Mutex);
    if (!m_Queued.emplace(Utf8Generic(source), true).second)
      return;
    m_Queue.push_back(source);
  }
  m_Cv.notify_all();
}

void CTrackCache::WaitIdle() {
  std::unique_lock<std::mutex> lock(m_Mutex);
  m_IdleCv.wait(lock, [&] { return m_Queue.empty() && !m_bBusy; });
}

void CTrackCache::Trim() {
  std::error_code ec;
  std::vector<std::pair<fs::file_time_type, fs::path>> files;
  uint64_t total = 0;
  for (fs::directory_iterator it(m_Dir, ec), end; !ec && it != end;
       it.increment(ec)) {
    if (it->path().extension() != ".wav")
      continue;
    total += it->file_size(ec);
    files.emplace_back(it->last_write_time(ec), it->path());
  }
  std::sort(files.begin(), files.end());
  for (auto &[time, path] : files) {
    if (total <= m_nCap)
      break;
    const auto size = fs::file_size(path, ec);
    if (fs::remove(path, ec))
      total -= size;
  }
}

void CTrackCache::Worker() {
  for (;;) {
    fs::path source;
    {
      std::unique_lock<std::mutex> lock(m_Mutex);
      m_bBusy = false;
      m_IdleCv.notify_all();
      m_Cv.wait(lock, [&] { return m_bStopping || !m_Queue.empty(); });
      if (m_bStopping)
        return;
      source = m_Queue.front();
      m_Queue.pop_front();
      m_bBusy = true;
    }
    const auto t0 = std::chrono::steady_clock::now();
    std::string error;
    std::optional<CPcm> pcm = DecodeAudioFile(source, &error);
    if (pcm) {
      const std::vector<uint8_t> wav = EncodeWav(ToStereo(*pcm));
      const fs::path cached = CachedName(source);
      fs::path tmp = cached;
      tmp += ".tmp";
      {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        f.write(reinterpret_cast<const char *>(wav.data()),
                static_cast<std::streamsize>(wav.size()));
      }
      std::error_code ec;
      fs::rename(tmp, cached, ec);
      Trim();
      const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                          std::chrono::steady_clock::now() - t0)
                          .count();
      if (m_Log)
        m_Log("file=\"" + Utf8Generic(source) + "\" ms=" + std::to_string(ms) +
              " bytes=" + std::to_string(wav.size()));
    } else if (m_Log) {
      m_Log("file=\"" + Utf8Generic(source) +
            "\" problem=undecodable detail=\"" + error + "\"");
    }
    std::lock_guard<std::mutex> lock(m_Mutex);
    m_Queued.erase(Utf8Generic(source));
  }
}

// --- the overrides
// ---------------------------------------------------------------------------------

CAudioOverrides::CAudioOverrides(
    CAudioKeys keys, std::unique_ptr<CTrackCache> cache,
    std::function<void(const std::string &)> problem)
    : m_Keys(std::move(keys)), m_Cache(std::move(cache)),
      m_Problem(std::move(problem)) {}

const CPcm *CAudioOverrides::Sound(const CIndex *pIndex, int bank, int sound) {
  if (!pIndex)
    return nullptr;
  const std::string key = m_Keys.SoundKey(bank, sound);
  if (key.empty())
    return nullptr;
  const CIndexedFile *pF = pIndex->Find(key);
  if (!pF)
    return nullptr;
  std::lock_guard<std::mutex> lock(m_Mutex);
  const std::string path = Utf8Generic(pF->m_pFile->m_Path);
  auto it = m_Sounds.find(path);
  if (it == m_Sounds.end()) {
    std::string error;
    std::optional<CPcm> pcm = DecodeAudioFile(pF->m_pFile->m_Path, &error);
    if (pcm && pcm->m_nRate > 65535)
      error = "rate over 65535 Hz";
    else if (pcm && pcm->m_Samples.empty())
      error = "no samples";
    std::unique_ptr<CPcm> mono;
    if (pcm && error.empty())
      mono = std::make_unique<CPcm>(ToMono(*pcm));
    else if (m_Problem)
      m_Problem("id=" + pIndex->m_Entries[size_t(pF->m_nEntry)].m_Id +
                " key=\"" + pF->m_pFile->m_Key + "\" file=\"" +
                Utf8(pF->m_pFile->m_Path.filename()) +
                "\" problem=undecodable detail=\"" + error + "\"");
    it = m_Sounds.emplace(path, std::move(mono))
             .first; // a failure is kept too: decoded once
  }
  if (it->second)
    NoteServed(key, "sound");
  return it->second.get();
}

std::optional<fs::path> CAudioOverrides::Track(const CIndex *pIndex,
                                               int track) {
  if (!pIndex || !m_Cache)
    return std::nullopt;
  const std::string key = m_Keys.TrackKey(track);
  if (key.empty())
    return std::nullopt;
  const CIndexedFile *pF = pIndex->Find(key);
  if (!pF)
    return std::nullopt;
  std::optional<fs::path> wav = m_Cache->Get(pF->m_pFile->m_Path);
  if (wav)
    NoteServed(key, "track");
  return wav;
}

std::optional<fs::path> CAudioOverrides::TrackSource(const CIndex *pIndex,
                                                     int track) {
  if (!pIndex)
    return std::nullopt;
  const std::string key = m_Keys.TrackKey(track);
  if (key.empty())
    return std::nullopt;
  const CIndexedFile *pF = pIndex->Find(key);
  if (!pF)
    return std::nullopt;
  NoteServed(key, "track");
  return pF->m_pFile->m_Path;
}

int CAudioOverrides::LoopStart(const CPcm &replacement, int original) {
  if (replacement.m_nLoopStart >= 0 && replacement.m_nLoopStart <= 32767 &&
      size_t(replacement.m_nLoopStart) < replacement.Frames())
    return int(replacement.m_nLoopStart);
  return original == -1 ? -1 : 0;
}

void CAudioOverrides::Prepare(const CIndex *pIndex) {
  if (!pIndex || !m_Cache)
    return;
  for (const auto &[key, f] : pIndex->m_Files)
    if (f.m_pFile->m_Kind == ASSET_TRACK)
      m_Cache->Prepare(f.m_pFile->m_Path);
}

} // namespace gtasamf::resources

namespace gtasamf::resources {

void CAudioOverrides::NoteServed(const std::string &key, const char *pKind) {
  if (!m_Served)
    return;
  std::lock_guard<std::mutex> lock(m_ServedMutex);
  if (m_ServedKeys.insert(key).second)
    m_Served(key, pKind);
}

} // namespace gtasamf::resources
