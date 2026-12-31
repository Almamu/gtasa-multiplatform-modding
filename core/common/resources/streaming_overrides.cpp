// Spec 008: archive entries from packs (research R2, R6).
#include "common/resources/streaming_overrides.h"
#include "common/resources/path_text.h"

#include <algorithm>
#include <cstring>
#include <fstream>

#include "common/resources/packs.h"

namespace gtasamf::resources {

CStreamingOverrides::CStreamingOverrides(CStreamingAccess &access)
    : m_Access(access) {
  m_Reader = std::thread([this] { ReaderMain(); });
}

CStreamingOverrides::~CStreamingOverrides() { Stop(); }

void CStreamingOverrides::Stop() {
  {
    std::lock_guard<std::mutex> lock(m_Mutex);
    if (m_bStopping && !m_Reader.joinable())
      return;
    m_bStopping = true;
  }
  m_Cv.notify_all();
  if (m_Reader.joinable())
    m_Reader.join();
}

uint32_t CStreamingOverrides::ReadPosition(int image, uint32_t posn) const {
  return (m_Access.ArchiveHandle(image) << 24) | (posn & 0xffffffu);
}

const CImgDirectory *CStreamingOverrides::Directory(int image) {
  auto it = m_Directories.find(image);
  if (it != m_Directories.end())
    return &it->second;
  std::optional<CImgDirectory> d =
      ReadImgDirectory(m_Access.ArchivePath(image));
  if (!d)
    return nullptr;
  return &m_Directories.emplace(image, std::move(*d)).first->second;
}

void CStreamingOverrides::BuildPredecessors() {
  const int count = m_Access.SlotCount();
  m_Pred.assign(size_t(count), -1);
  for (int i = 0; i < count; ++i) {
    const int next = m_Access.Slot(i).m_nNextOnCd;
    if (next >= 0 && next < count)
      m_Pred[size_t(next)] = i;
  }
}

void CStreamingOverrides::Unchain(int slot) {
  // a batched read spans a chain of entries assumed to sit one after another:
  // an overridden entry must be in none, so the link into it and the link out
  // of it both go
  if (size_t(slot) < m_Pred.size() && m_Pred[size_t(slot)] >= 0) {
    m_Access.SetNextOnCd(m_Pred[size_t(slot)], -1);
    m_Pred[size_t(slot)] = -1;
  }
  const int next = m_Access.Slot(slot).m_nNextOnCd;
  if (next >= 0 && size_t(next) < m_Pred.size())
    m_Pred[size_t(next)] = -1;
  m_Access.SetNextOnCd(slot, -1);
}

void CStreamingOverrides::Apply(int slot, const CRecord &r) {
  if (!m_Originals.count(slot)) {
    CStreamingSlot s = m_Access.Slot(slot);
    m_Originals[slot] = {s.m_nImage, s.m_nPosn, s.m_nSize, s.m_nNextOnCd};
  }
  m_Access.SetSlot(slot, r.m_nImage, r.m_nPosn, r.m_nSectors);
  Unchain(slot);
}

void CStreamingOverrides::Restore(int slot) {
  auto it = m_Originals.find(slot);
  if (it == m_Originals.end())
    return;
  const COriginal &o = it->second;
  m_Access.SetSlot(slot, o.m_nImage, o.m_nPosn, o.m_nSize);
  // the chain stays cut: a batch that's shorter is still right, only less
  // efficient
  m_Originals.erase(it);
}

namespace {

struct CWanted {
  int m_nSlot = -1;
  int m_nImage = 0;
  uint32_t m_nPosn = 0, m_nSectors = 0;
  std::filesystem::path m_File;
  std::string m_Key;
  uint64_t m_nOffset = 0;
};

} // namespace

void CStreamingOverrides::DirectoryLoaded(const CIndex *pIndex, int image) {
  const CImgDirectory *pDir = Directory(image);
  if (!pIndex || !pDir)
    return;
  BuildPredecessors();
  std::unordered_map<std::string, const CImgEntry *> byName;
  for (const CImgEntry &e : pDir->m_Entries)
    byName.emplace(e.m_Name, &e);
  // the slots this archive's entries went to (the first archive to register a
  // name keeps it)
  std::unordered_map<uint32_t, int> slotAt;
  const int count = m_Access.SlotCount();
  for (int i = 0; i < count; ++i) {
    CStreamingSlot s = m_Access.Slot(i);
    if (s.m_nImage == image && s.m_nSize != 0)
      slotAt.emplace(s.m_nPosn, i);
  }
  for (const auto &[key, f] : pIndex->m_Files) {
    // a name goes where the game put it: the slot of the first archive that has
    // it (research R2); spec 009's streamed IPLs too (research R2 of 009)
    if ((f.m_pFile->m_Kind != ASSET_NAMED && !IsStartOnly(key)) ||
        m_Matched.count(key))
      continue;
    auto e = byName.find(f.m_pFile->m_Entry);
    if (e == byName.end())
      continue; // another archive's, added (directories_done), or a loose file
    auto s = slotAt.find(e->second->m_nPosn);
    if (s == slotAt.end())
      continue; // an earlier archive's name, or not a streaming slot's
    CRecord r{s->second,           image,
              e->second->m_nPosn,  SectorsOf(f.m_pFile->m_nSize),
              f.m_pFile->m_Path,   key,
              f.m_pFile->m_nOffset};
    if (!Fits(r.m_nSectors)) {
      m_Problems.push_back({key, "too-big-until-restart"});
      continue;
    }
    Apply(r.m_nSlot, r);
    m_Records[ReadPosition(image, r.m_nPosn)] = r;
    m_Matched.insert(key);
  }
}

void CStreamingOverrides::DirectoriesDone(const CIndex *pIndex) {
  if (!pIndex)
    return;
  m_pKeptIndex = pIndex;
  BuildPredecessors();
  const int archives = m_Access.ArchiveCount();
  for (const auto &[key, f] : pIndex->m_Files) {
    const uint32_t sectors = SectorsOf(f.m_pFile->m_nSize);
    if (f.m_pFile->m_Kind == ASSET_ARCHIVE) {
      // an archive the game keeps apart: cuts.img never streams; player.img is
      // registered later (CClothes::Init), so its entries are matched when the
      // game first asks for one (kept_apart)
      if (f.m_pFile->m_Archive != "player.img")
        m_Problems.push_back({key, "unknown-archive"});
      continue;
    }
    // models and dictionaries, and (spec 009) streamed IPLs no archive has:
    // the PS2 map's own <name>_stream<n>.ipl, which its LODs need
    if ((f.m_pFile->m_Kind != ASSET_NAMED && !IsStartOnly(key)) ||
        m_Matched.count(key))
      continue;
    // added: a model or texture dictionary the game knows by name (its data
    // names it) that no archive has. A name nothing streams is a loose file's
    // (hud.txd) or unused: nothing to say.
    const int slot = m_Access.SlotForName(f.m_pFile->m_Entry);
    if (slot < 0 || m_Access.Slot(slot).m_nSize != 0)
      continue;
    const CImgDirectory *pDir =
        archives > 0 ? Directory(0) : nullptr; // added to the first archive
    if (!pDir)
      continue;
    uint32_t &next =
        m_NextAdded.try_emplace(0, pDir->m_nEndSector).first->second;
    CRecord r{
        slot, 0, next, sectors, f.m_pFile->m_Path, key, f.m_pFile->m_nOffset};
    next += sectors;
    ++m_nAdded;
    if (!Fits(r.m_nSectors)) {
      m_Problems.push_back({key, "too-big-until-restart"});
      continue;
    }
    Apply(slot, r);
    m_Records[ReadPosition(r.m_nImage, r.m_nPosn)] = r;
    m_Matched.insert(key);
  }
}

int CStreamingOverrides::Remap(const CIndex *pIndex) {
  m_pKeptIndex = pIndex;
  // what the new index wants for every slot of every directory read so far
  std::unordered_map<int, CWanted> want;
  std::unordered_map<uint32_t, CRecord> positional; // player.img-style entries
  if (pIndex) {
    std::set<std::string>
        chosen; // named keys given a slot: the first archive (by index) wins
    for (auto &[image, dir] : m_Directories) {
      std::string archive = NormalisePath(m_Access.ArchiveName(image));
      if (size_t slash = archive.rfind('/'); slash != std::string::npos)
        archive.erase(0, slash + 1);
      std::unordered_map<std::string, const CImgEntry *> byName;
      for (const CImgEntry &e : dir.m_Entries)
        byName.emplace(e.m_Name, &e);
      std::unordered_map<uint32_t, int> slotAt;
      for (const auto &[slot, o] : m_Originals)
        if (o.m_nImage == image && o.m_nSize)
          slotAt.emplace(o.m_nPosn, slot);
      const int count = m_Access.SlotCount();
      for (int i = 0; i < count; ++i) {
        CStreamingSlot s = m_Access.Slot(i);
        if (s.m_nImage == image && s.m_nSize != 0)
          slotAt.emplace(s.m_nPosn, i);
      }
      for (const auto &[key, f] : pIndex->m_Files) {
        const bool named = f.m_pFile->m_Kind == ASSET_NAMED;
        if (named ? chosen.count(key) != 0
                  : (f.m_pFile->m_Kind != ASSET_ARCHIVE ||
                     f.m_pFile->m_Archive != archive))
          continue;
        auto e = byName.find(f.m_pFile->m_Entry);
        if (e == byName.end())
          continue;
        auto s = slotAt.find(e->second->m_nPosn);
        const uint32_t sectors = SectorsOf(f.m_pFile->m_nSize);
        if (named) {
          if (s == slotAt.end())
            continue; // not where the game streams this name from
          chosen.insert(key);
          want[s->second] =
              CWanted{s->second,         image, e->second->m_nPosn,  sectors,
                      f.m_pFile->m_Path, key,   f.m_pFile->m_nOffset};
        } else if (s == slotAt.end()) {
          positional[ReadPosition(image, e->second->m_nPosn)] =
              CRecord{-1,
                      image,
                      e->second->m_nPosn,
                      sectors,
                      f.m_pFile->m_Path,
                      key,
                      f.m_pFile->m_nOffset};
        }
      }
    }
    // added entries (no archive has the name) stay while the index still has
    // the same file; new ones wait for the next start
    for (const auto &[at, r] : m_Records) {
      if (r.m_nSlot < 0 || chosen.count(r.m_Key) || want.count(r.m_nSlot))
        continue;
      const CIndexedFile *pF = pIndex->Find(r.m_Key);
      if (pF && pF->m_pFile->m_Path == r.m_File &&
          pF->m_pFile->m_nOffset == r.m_nOffset &&
          SectorsOf(pF->m_pFile->m_nSize) == r.m_nSectors)
        want[r.m_nSlot] =
            CWanted{r.m_nSlot, r.m_nImage, r.m_nPosn,  r.m_nSectors,
                    r.m_File,  r.m_Key,    r.m_nOffset};
    }
  }
  BuildPredecessors();
  int waiting = 0;
  // slots overridden now that the new index doesn't want, or wants with another
  // file
  std::vector<uint32_t> drop;
  for (auto &[at, r] : m_Records) {
    if (IsStartOnly(r.m_Key))
      continue; // a streamed IPL keeps the start's file (spec 009 FR-010)
    if (r.m_nSlot < 0) {
      drop.push_back(at);
      continue;
    }
    auto w = want.find(r.m_nSlot);
    if (w != want.end() && w->second.m_File == r.m_File &&
        w->second.m_nOffset == r.m_nOffset &&
        w->second.m_nSectors == r.m_nSectors) {
      want.erase(w);
      continue;
    }
    const int status = m_Access.Slot(r.m_nSlot).m_nStatus;
    if (status != STATUS_NOT_LOADED && status != STATUS_LOADED) {
      ++waiting;
      if (w != want.end())
        want.erase(w);
      continue;
    }
    if (w == want.end()) {
      Restore(r.m_nSlot);
      drop.push_back(at);
    }
  }
  for (uint32_t at : drop)
    m_Records.erase(at);
  for (auto &[slot, w] : want) {
    const int status = m_Access.Slot(slot).m_nStatus;
    if (status != STATUS_NOT_LOADED && status != STATUS_LOADED) {
      ++waiting;
      continue;
    }
    if (!Fits(w.m_nSectors)) {
      m_Problems.push_back({w.m_Key, "too-big-until-restart"});
      continue;
    }
    CRecord r{slot,     w.m_nImage, w.m_nPosn,  w.m_nSectors,
              w.m_File, w.m_Key,    w.m_nOffset};
    Apply(slot, r);
    m_Records[ReadPosition(w.m_nImage, w.m_nPosn)] = r;
  }
  for (auto &[at, r] : positional)
    m_Records[at] = r;
  m_Matched.clear();
  for (const auto &[at, r] : m_Records)
    m_Matched.insert(r.m_Key);
  return waiting;
}

bool CStreamingOverrides::Read(int channel, void *pBuffer, uint32_t posn,
                               uint32_t sectors) {
  auto it = m_Records.find(posn);
  if (it == m_Records.end()) {
    // a read past an archive's end, where only added entries are: one the
    // records don't have
    for (const auto &[image, next] : m_NextAdded) {
      if (!m_ReadFailed || (posn >> 24) != m_Access.ArchiveHandle(image) ||
          (posn & 0xffffffu) >= next)
        continue;
      const CImgDirectory *pDir = Directory(image);
      if (pDir && (posn & 0xffffffu) >= pDir->m_nEndSector)
        m_ReadFailed("key=\"?\" posn=" + std::to_string(posn) +
                     " sectors=" + std::to_string(sectors) + " records=" +
                     std::to_string(m_Records.size()) + " unrecorded=1");
    }
    return false;
  }
  {
    std::lock_guard<std::mutex> lock(m_Mutex);
    m_Channels[channel] = CHANNEL_BUSY;
    m_Jobs.push_back({channel, pBuffer, it->second.m_File, sectors,
                      it->second.m_nOffset, it->second.m_Key});
  }
  if (m_Served && m_ServedKeys.insert(it->second.m_Key).second)
    m_Served(it->second.m_Key);
  m_Cv.notify_all();
  return true;
}

std::optional<int> CStreamingOverrides::Status(int channel) {
  std::lock_guard<std::mutex> lock(m_Mutex);
  auto it = m_Channels.find(channel);
  if (it == m_Channels.end() || it->second == CHANNEL_IDLE)
    return std::nullopt;
  switch (it->second) {
  case CHANNEL_BUSY:
    return 255; // CDSTREAM_STATUS_READING
  case CHANNEL_FAILED:
    it->second = CHANNEL_IDLE;
    return 254; // CDSTREAM_STATUS_READ_ERROR, once
  default:
    it->second = CHANNEL_IDLE;
    return 0;
  }
}

std::optional<bool> CStreamingOverrides::Busy(int channel) {
  std::lock_guard<std::mutex> lock(m_Mutex);
  auto it = m_Channels.find(channel);
  if (it == m_Channels.end() || it->second == CHANNEL_IDLE)
    return std::nullopt;
  return it->second == CHANNEL_BUSY;
}

std::optional<int> CStreamingOverrides::Sync(int channel) {
  std::unique_lock<std::mutex> lock(m_Mutex);
  auto it = m_Channels.find(channel);
  if (it == m_Channels.end() || it->second == CHANNEL_IDLE)
    return std::nullopt;
  m_DoneCv.wait(lock, [&] { return it->second != CHANNEL_BUSY; });
  const int r = it->second == CHANNEL_FAILED ? 254 : 0;
  it->second = CHANNEL_IDLE;
  return r;
}

// A read of `sectors` fits the game's streaming buffer, growing it while that's
// still possible: a record must never ask the game to read more than its buffer
// holds.
bool CStreamingOverrides::Fits(uint32_t sectors) {
  return sectors <= m_Access.BufferSectors() || m_Access.GrowBuffer(sectors);
}

void CStreamingOverrides::KeptApart(int image) {
  if (!m_pKeptIndex || image < 0 || image >= m_Access.ArchiveCount() ||
      !m_KeptChecked.insert(image).second)
    return;
  std::string name = NormalisePath(m_Access.ArchiveName(image));
  if (size_t slash = name.rfind('/'); slash != std::string::npos)
    name.erase(0, slash + 1);
  if (name != "player.img")
    return;
  const CImgDirectory *pDir = Directory(image);
  if (!pDir)
    return;
  std::unordered_map<std::string, const CImgEntry *> byName;
  for (const CImgEntry &e : pDir->m_Entries)
    byName.emplace(e.m_Name, &e);
  for (const auto &[key, f] : m_pKeptIndex->m_Files) {
    if (f.m_pFile->m_Kind != ASSET_ARCHIVE || f.m_pFile->m_Archive != name)
      continue;
    auto e = byName.find(f.m_pFile->m_Entry);
    if (e == byName.end()) {
      m_Problems.push_back(
          {key, "added-unused"}); // new clothes need the clothes' own data
      continue;
    }
    // the game reads it into its streaming buffer: never more than that holds
    // (the buffer exists by now)
    if (!Fits(SectorsOf(f.m_pFile->m_nSize))) {
      m_Problems.push_back({key, "too-big-until-restart"});
      continue;
    }
    const uint32_t at = ReadPosition(image, e->second->m_nPosn);
    if (!m_Records.count(at))
      m_Records[at] = CRecord{-1,
                              image,
                              e->second->m_nPosn,
                              SectorsOf(f.m_pFile->m_nSize),
                              f.m_pFile->m_Path,
                              key,
                              f.m_pFile->m_nOffset};
  }
}

std::optional<uint32_t> CStreamingOverrides::RequestFileSize(uint32_t posn,
                                                             int image) {
  KeptApart(image);
  auto it = m_Records.find(ReadPosition(image, posn));
  if (it == m_Records.end())
    return std::nullopt;
  return it->second.m_nSectors;
}

void CStreamingOverrides::ReaderMain() {
  for (;;) {
    CJob job;
    {
      std::unique_lock<std::mutex> lock(m_Mutex);
      m_Cv.wait(lock, [&] { return m_bStopping || !m_Jobs.empty(); });
      if (m_Jobs.empty())
        return;
      job = std::move(m_Jobs.front());
      m_Jobs.pop_front();
    }
    const size_t capacity = size_t(job.m_nSectors) * SECTOR_BYTES;
    bool ok = false;
    std::ifstream f(job.m_File, std::ios::binary);
    if (f && job.m_nOffset)
      f.seekg(static_cast<std::streamoff>(job.m_nOffset));
    if (f) {
      f.read(static_cast<char *>(job.m_pBuffer),
             static_cast<std::streamsize>(capacity));
      const size_t got = static_cast<size_t>(f.gcount());
      std::memset(static_cast<char *>(job.m_pBuffer) + got, 0,
                  capacity - got); // whole sectors
      ok = got > 0;
    }
    {
      std::lock_guard<std::mutex> lock(m_Mutex);
      m_Channels[job.m_nChannel] = ok ? CHANNEL_DONE : CHANNEL_FAILED;
    }
    m_DoneCv.notify_all();
    m_Access.ReadCompleted(job.m_nChannel, ok);
    if (!ok && m_ReadFailed)
      m_ReadFailed("key=\"" + job.m_Key + "\" file=\"" +
                   Utf8(job.m_File.filename()) +
                   "\" offset=" + std::to_string(job.m_nOffset) +
                   " sectors=" + std::to_string(job.m_nSectors) +
                   " opened=" + (f.is_open() ? "1" : "0"));
  }
}

} // namespace gtasamf::resources
