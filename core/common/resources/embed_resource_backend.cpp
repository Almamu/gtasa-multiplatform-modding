// Spec 008 on sa_modern (contracts/embed-resources.md): the host's table and
// the core entries.
#include "common/resources/embed_resource_backend.h"
#include "common/resources/path_text.h"

#include <cctype>
#include <cstring>
#include <set>
#include <string>
#include <vector>

namespace gtasamf::resources::embed {
namespace fs = std::filesystem;
namespace {

gtasamf_embed_resources g_table;
bool g_have = false;

bool ArchivesComplete(const gtasamf_embed_resources &t) {
  return t.archive_count && t.archive_name && t.archive_handle &&
         t.slot_count && t.slot_get && t.slot_set && t.slot_set_next_on_cd &&
         t.buffer_sectors && t.buffer_grow && t.slot_for_name;
}

std::string Lower(std::string s) {
  for (char &c : s)
    c = char(std::tolower(static_cast<unsigned char>(c)));
  return s;
}

class CEmbedStreaming final : public CStreamingAccess {
public:
  int ArchiveCount() const override { return g_table.archive_count(); }
  std::string ArchiveName(int image) const override {
    const char *pN = g_table.archive_name(image);
    return pN ? pN : "";
  }
  fs::path ArchivePath(int image) const override {
    return ResolveNoCase(GameDir().value_or(fs::current_path()),
                         ArchiveName(image));
  }
  uint32_t ArchiveHandle(int image) const override {
    return g_table.archive_handle(image);
  }
  int SlotCount() const override { return g_table.slot_count(); }
  CStreamingSlot Slot(int index) const override {
    CStreamingSlot s;
    gtasamf_i32 image = 0, status = 0, next = -1;
    gtasamf_u32 posn = 0, size = 0;
    g_table.slot_get(index, &image, &posn, &size, &status, &next);
    s.m_nImage = image;
    s.m_nPosn = posn;
    s.m_nSize = size;
    s.m_nStatus = status;
    s.m_nNextOnCd = next;
    return s;
  }
  void SetSlot(int index, int image, uint32_t posn, uint32_t size) override {
    g_table.slot_set(index, image, posn, size);
  }
  void SetNextOnCd(int index, int next) override {
    g_table.slot_set_next_on_cd(index, next);
  }
  uint32_t BufferSectors() const override { return g_table.buffer_sectors(); }
  bool GrowBuffer(uint32_t sectors) override {
    return g_table.buffer_grow(sectors) != 0;
  }
  int SlotForName(std::string_view entry) const override {
    const std::string n(entry);
    return g_table.slot_for_name(n.c_str());
  }
  void ReadCompleted(int channel, bool ok) override {
    if (g_table.cd_complete)
      g_table.cd_complete(channel, ok ? 0 : 1);
  }
};
CEmbedStreaming g_streaming;

gtasamf_i32 CopyOutImpl(const std::string &s, char *pOut, gtasamf_u32 cap) {
  if (!pOut || cap == 0 || s.size() + 1 > cap)
    return 0;
  std::memcpy(pOut, s.c_str(), s.size() + 1);
  return 1;
}

} // namespace

std::string Utf8Of(const fs::path &p) { return Utf8(p); }

gtasamf_i32 CopyPath(const fs::path &p, char *pOut, gtasamf_u32 cap) {
  return CopyOutImpl(Utf8Of(p), pOut, cap);
}

namespace {} // namespace

void SetTable(const gtasamf_embed_resources *pTable) {
  std::memset(&g_table, 0, sizeof g_table);
  g_have = pTable && pTable->struct_size >= sizeof(gtasamf_u32);
  // an older host's smaller table: its missing members stay NULL
  if (g_have)
    std::memcpy(&g_table, pTable,
                pTable->struct_size < sizeof g_table ? pTable->struct_size
                                                     : sizeof g_table);
}

session::CKinds Kinds() {
  session::CKinds k;
  if (!g_have) {
    k.m_Unavailable =
        "archives:no-table,loose:no-table,sounds:no-table,tracks:no-table";
    return k;
  }
  std::string why;
  auto off = [&](const char *pKindReason) {
    why += (why.empty() ? "" : ",") + std::string(pKindReason);
  };
  k.m_bArchives = ArchivesComplete(g_table);
  if (!k.m_bArchives)
    off("archives:not-in-table");
  k.m_bLoose = (g_table.calls & GTASAMF_EMBED_RES_LOOSE) != 0;
  if (!k.m_bLoose)
    off("loose:not-called");
  k.m_bSounds = (g_table.calls & GTASAMF_EMBED_RES_SOUNDS) != 0;
  if (!k.m_bSounds)
    off("sounds:not-called");
  k.m_bTracks = (g_table.calls & GTASAMF_EMBED_RES_TRACKS) != 0;
  if (!k.m_bTracks)
    off("tracks:not-called");
  k.m_bTracksAsWav =
      k.m_bTracks && (g_table.calls & GTASAMF_EMBED_RES_TRACKS_WAV) != 0;
  k.m_bTracksOggOnly =
      k.m_bTracks &&
      !k.m_bTracksAsWav; // the pack's file as is: the build's Vorbis decoder
  // spec 009: data files at the open point; streamed IPLs with the archives
  // (load_ide is no longer called: IDE loader lines are in the generated
  // gta.dat)
  k.m_bData = k.m_bLoose;
  if (!k.m_bData)
    off("data:needs-loose");
  k.m_bIpl = k.m_bArchives;
  if (!k.m_bIpl)
    off("ipl:needs-archives");
  // the host's check before an entry is used (spec 009 FR-008)
  if (g_table.check_entry)
    k.m_CheckEntry = [](const CEntry &entry, std::string &reason) {
      std::vector<std::string> rel;
      std::set<std::string> seen;
      std::error_code ec;
      for (const CAssetFile &f : entry.m_Files) {
        const std::string r =
            Utf8Generic(fs::relative(f.m_Path, entry.m_Folder, ec));
        if (seen.insert(r).second) // an archive's entries share its file
          rel.push_back(r);
      }
      std::vector<const char *> files;
      for (const std::string &r : rel)
        files.push_back(r.c_str());
      char buf[256] = {};
      const std::string folder = Utf8Of(entry.m_Folder);
      const gtasamf_i32 ok = g_table.check_entry(
          folder.c_str(), files.data(), static_cast<gtasamf_u32>(files.size()),
          buf, sizeof buf);
      buf[sizeof buf - 1] = '\0';
      reason = buf;
      // a reason cut by the buffer ends at a character's boundary
      size_t end = reason.size();
      size_t lead = end;
      while (lead > 0 &&
             (static_cast<unsigned char>(reason[lead - 1]) & 0xC0) == 0x80)
        --lead;
      if (lead > 0) {
        const unsigned char c = static_cast<unsigned char>(reason[lead - 1]);
        const size_t need = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1;
        if (end - (lead - 1) < need)
          reason.resize(lead - 1);
      }
      return ok != 0;
    };
  k.m_Unavailable = why;
  return k;
}

CStreamingAccess *Streaming() {
  return g_have && ArchivesComplete(g_table) ? &g_streaming : nullptr;
}

std::optional<fs::path> GameDir() {
  if (!g_have || !g_table.game_dir || !*g_table.game_dir)
    return std::nullopt;
  const char *pD = g_table.game_dir;
  return fs::path(
      std::u8string(reinterpret_cast<const char8_t *>(pD),
                    reinterpret_cast<const char8_t *>(pD) + std::strlen(pD)));
}

fs::path ResolveNoCase(const fs::path &root, const std::string &relative) {
  std::string rel = relative;
  for (char &c : rel)
    if (c == '\\')
      c = '/';
  fs::path at = root;
  size_t start = 0;
  while (start <= rel.size()) {
    size_t slash = rel.find('/', start);
    if (slash == std::string::npos)
      slash = rel.size();
    const std::string part = rel.substr(start, slash - start);
    start = slash + 1;
    if (part.empty()) {
      if (slash == rel.size())
        break;
      continue;
    }
    std::error_code ec;
    fs::path next = at / part;
    if (!fs::exists(next, ec)) {
      const std::string want = Lower(part);
      for (fs::directory_iterator it(at, ec), end; !ec && it != end;
           it.increment(ec))
        if (Lower(Utf8(it->path().filename())) == want) {
          next = it->path();
          break;
        }
    }
    at = next;
    if (slash == rel.size())
      break;
  }
  return at;
}

} // namespace gtasamf::resources::embed

// --- the core entries (include/gtasamf/embed.h, spec 008)
// ------------------------------------------

namespace rs = gtasamf::resources::session;

extern "C" void GTASAMF_CDECL
gtasamf_embed_cd_directory_loaded(gtasamf_i32 image) {
  rs::DirectoryLoaded(image);
}

extern "C" void GTASAMF_CDECL gtasamf_embed_cd_directories_begin(void) {
  rs::DirectoriesBegin();
}

extern "C" void GTASAMF_CDECL gtasamf_embed_cd_directories_done(void) {
  rs::DirectoriesDone();
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_read(
    gtasamf_i32 channel, void *pBuffer, gtasamf_u32 posn, gtasamf_u32 sectors) {
  gtasamf::resources::CStreamingOverrides *pO = rs::Streaming();
  return pO && pBuffer && pO->Read(channel, pBuffer, posn, sectors) ? 1 : 0;
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_cd_status(gtasamf_i32 channel, gtasamf_i32 *pResult) {
  gtasamf::resources::CStreamingOverrides *pO = rs::Streaming();
  if (!pO || !pResult)
    return 0;
  std::optional<int> s = pO->Status(channel);
  if (!s)
    return 0;
  *pResult = *s;
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_cd_sync(gtasamf_i32 channel, gtasamf_i32 *pResult) {
  gtasamf::resources::CStreamingOverrides *pO = rs::Streaming();
  if (!pO || !pResult)
    return 0;
  std::optional<int> s = pO->Sync(channel);
  if (!s)
    return 0;
  *pResult = *s;
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_cd_busy(gtasamf_i32 channel) {
  gtasamf::resources::CStreamingOverrides *pO = rs::Streaming();
  if (!pO)
    return -1;
  std::optional<bool> b = pO->Busy(channel);
  return b ? (*b ? 1 : 0) : -1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_request_file_size(
    gtasamf_u32 posn, gtasamf_i32 image, gtasamf_i32 *pSize) {
  gtasamf::resources::CStreamingOverrides *pO = rs::Streaming();
  if (!pO || !pSize)
    return 0;
  std::optional<uint32_t> s = pO->RequestFileSize(posn, image);
  if (!s)
    return 0;
  *pSize = static_cast<gtasamf_i32>(*s);
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_open_path(const char *pPath,
                                                             const char *pMode,
                                                             char *pOut,
                                                             gtasamf_u32 cap) {
  if (!pPath || !pMode || !rs::Started() || !rs::Kinds().m_bLoose)
    return 0;
  std::optional<std::filesystem::path> p = rs::OpenPath(pPath, pMode);
  return p ? gtasamf::resources::embed::CopyPath(*p, pOut, cap) : 0;
}

namespace {
// The strings gtasamf_embed_entries hands out, kept until the next start
struct CEntryStrings {
  std::string m_Id, m_Folder, m_Name, m_Version;
};
std::vector<CEntryStrings> g_entry_strings;
std::vector<std::string> g_source_ids;
} // namespace

extern "C" gtasamf_u32 GTASAMF_CDECL
gtasamf_embed_entries(gtasamf_embed_entry *pOut, gtasamf_u32 cap) {
  if (!rs::Started())
    return 0;
  const std::vector<rs::CEntryInfo> used = rs::EntriesInUse();
  g_entry_strings.clear();
  for (const rs::CEntryInfo &e : used)
    g_entry_strings.push_back(
        {e.m_Id, gtasamf::resources::Utf8(e.m_Folder), e.m_Name, e.m_Version});
  for (gtasamf_u32 i = 0; pOut && i < cap && i < g_entry_strings.size(); ++i) {
    gtasamf_embed_entry &o = pOut[i];
    if (o.struct_size < sizeof(gtasamf_embed_entry))
      continue; // a host built with a smaller struct: nothing it can't hold
    o.id = g_entry_strings[i].m_Id.c_str();
    o.folder = g_entry_strings[i].m_Folder.c_str();
    o.name = g_entry_strings[i].m_Name.c_str();
    o.version = g_entry_strings[i].m_Version.c_str();
  }
  return static_cast<gtasamf_u32>(g_entry_strings.size());
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_data_source(const char *pFile, const char **pIds, gtasamf_u32 cap,
                          gtasamf_u32 *pCount) {
  if (pCount)
    *pCount = 0;
  if (!pFile || !rs::Started())
    return -1;
  const int from = rs::DataSource(pFile, g_source_ids);
  if (pCount)
    *pCount = static_cast<gtasamf_u32>(g_source_ids.size());
  for (gtasamf_u32 i = 0; pIds && i < cap && i < g_source_ids.size(); ++i)
    pIds[i] = g_source_ids[i].c_str();
  return from;
}

extern "C" void GTASAMF_CDECL gtasamf_embed_missing_begin(void) {
  rs::MissingBegin();
}

extern "C" void GTASAMF_CDECL gtasamf_embed_missing_report(const char *pKind,
                                                           const char *pName,
                                                           const char *pWhere) {
  if (!pName || !*pName)
    return;
  rs::MissingReport(pKind ? pKind : "", pName, pWhere ? pWhere : "");
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_sound(
    gtasamf_i32 bank, gtasamf_i32 sound, gtasamf_i32 originalLoop,
    const gtasamf_i16 **pPcm, gtasamf_u32 *pSamples, gtasamf_u32 *pRate,
    gtasamf_i32 *pLoopStart) {
  gtasamf::resources::CAudioOverrides *pA = rs::Audio();
  if (!pA || !pPcm || !pSamples || !pRate || !pLoopStart ||
      !rs::Kinds().m_bSounds)
    return 0;
  const gtasamf::resources::CPcm *p_ = pA->Sound(rs::Index(), bank, sound);
  if (!p_)
    return 0;
  *pPcm = p_->m_Samples.data();
  *pSamples = static_cast<gtasamf_u32>(p_->m_Samples.size());
  *pRate = p_->m_nRate;
  *pLoopStart =
      gtasamf::resources::CAudioOverrides::LoopStart(*p_, originalLoop);
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_track(gtasamf_u32 track,
                                                         char *pOut,
                                                         gtasamf_u32 cap) {
  gtasamf::resources::CAudioOverrides *pA = rs::Audio();
  if (!pA || !rs::Started())
    return 0;
  const rs::CKinds k = rs::Kinds();
  if (!k.m_bTracks)
    return 0;
  std::optional<std::filesystem::path> p;
  if (k.m_bTracksAsWav) {
    p = pA->Track(rs::Index(), static_cast<int>(track));
  } else {
    p = pA->TrackSource(rs::Index(), static_cast<int>(track));
    if (p) { // played as is by the build's Vorbis decoder: Ogg only (a WAV was
             // logged at start)
      std::string ext = gtasamf::resources::Utf8(p->extension());
      for (char &c : ext)
        c = char(std::tolower(static_cast<unsigned char>(c)));
      if (ext != ".ogg")
        p.reset();
    }
  }
  return p ? gtasamf::resources::embed::CopyPath(*p, pOut, cap) : 0;
}
