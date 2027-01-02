// Spec 008 on retail PC 1.0 (research R2, R3; contracts/embed-resources.md).
// Layouts from gtasa-windows-matching: CStreamingInfo
// (Renderer/Streaming.h:68-104, 0x14 bytes), CStreamingFile
// (Streaming.h:107-112), CdStream's positions (IOP/cdstream/CdStream.h: the
// handle in the top 8 bits).
#include "pc_resources.h"

#include "common/resources/path_text.h"

#include <cctype>
#include <cstdint>
#include <cstring>
#include <string>

namespace gtasamf::pc {
namespace {

namespace rs = resources::session;

// --- the targets (contracts/embed-resources.md)
// ---------------------------------------------------
const char *const LOAD_CD_DIRECTORY_FILE =
    GTASAMF_SYMBOL("CStreaming::LoadCdDirectory(char const*,int)",
                   "?LoadCdDirectory@CStreaming@@SAXPBDH@Z");
const char *const LOAD_CD_DIRECTORY = GTASAMF_SYMBOL(
    "CStreaming::LoadCdDirectory()", "?LoadCdDirectory@CStreaming@@SAXXZ");
const char *const CD_STREAM_READ =
    GTASAMF_SYMBOL("CdStreamRead(int,void*,unsigned int,unsigned int)",
                   "?CdStreamRead@@YAHHPAXII@Z");
const char *const CD_STREAM_GET_STATUS =
    GTASAMF_SYMBOL("CdStreamGetStatus(int)", "?CdStreamGetStatus@@YAHH@Z");
const char *const CD_STREAM_SYNC =
    GTASAMF_SYMBOL("CdStreamSync(int)", "?CdStreamSync@@YAHH@Z");
const char *const REQUEST_FILE =
    GTASAMF_SYMBOL("CStreaming::RequestFile(int,int,int,int,int)",
                   "?RequestFile@CStreaming@@SAXHHHHH@Z");
// C names spell differently in the two symbols sources (spec 010): the legacy
// file strips the COFF leading underscore, the game manifest keeps the raw
// linker name. The key is the legacy spelling, the fallback the manifest's.
const char *const RW_STREAM_OPEN =
    GTASAMF_SYMBOL("RwStreamOpen", "_RwStreamOpen");
// the game's statically linked fopen: CFileMgr::OpenFile is `return
// fopen(...)`, compiled to a tail jump (its first byte E9, nothing to hook
// there), so the opens it makes are caught where they land
const char *const OPEN_FILE = GTASAMF_SYMBOL("fopen", "_fopen");
// data
const char *const INFO_FOR_MODEL =
    GTASAMF_SYMBOL("CStreaming::ms_aInfoForModel",
                   "?ms_aInfoForModel@CStreaming@@2PAVCStreamingInfo@@A");
const char *const FILES = GTASAMF_SYMBOL(
    "CStreaming::ms_files", "?ms_files@CStreaming@@0PAUCStreamingFile@@A");
const char *const BUFFER_SIZE =
    GTASAMF_SYMBOL("CStreaming::ms_streamingBufferSize",
                   "?ms_streamingBufferSize@CStreaming@@0HA");
const char *const BUFFER =
    GTASAMF_SYMBOL("CStreaming::ms_pStreamingBuffer",
                   "?ms_pStreamingBuffer@CStreaming@@0PAPADA");
const char *const GET_MODEL_INFO =
    GTASAMF_SYMBOL("CModelInfo::GetModelInfo(char const*,int*)",
                   "?GetModelInfo@CModelInfo@@SAPAVCBaseModelInfo@@PBDPAH@Z");
const char *const FIND_TXD_SLOT = GTASAMF_SYMBOL(
    "CTxdStore::FindTxdSlot(char const*)", "?FindTxdSlot@CTxdStore@@SAHPBD@Z");
// spec 009: a streamed IPL no archive has (the PS2 map's) gets an IPL slot, as
// CStreaming::LoadCdDirectory gives one (Core/FileLoader_overlay.cpp:2352).
// Optional: without it, such IPLs aren't served.
const char *const ADD_IPL_SLOT = GTASAMF_SYMBOL(
    "CIplStore::AddIplSlot(char const*)", "?AddIplSlot@CIplStore@@SAHPBD@Z");
// sounds (Audio/AEPCBankLoader.cpp) and tracks (Audio/AEPCTrackLoader.cpp,
// AEDataStream.cpp)
const char *const GET_SOUND_BUFFER =
    GTASAMF_SYMBOL("CAEMP3BankLoader::GetSoundBuffer(unsigned "
                   "short,short,unsigned int*,unsigned short*)",
                   "?GetSoundBuffer@CAEMP3BankLoader@@QAEPAXGFPAIPAG@Z");
const char *const GET_LOOP_OFFSET =
    GTASAMF_SYMBOL("CAEMP3BankLoader::GetLoopOffset(unsigned short,short)",
                   "?GetLoopOffset@CAEMP3BankLoader@@QAEHGF@Z");
const char *const GET_DATA_STREAM =
    GTASAMF_SYMBOL("CAETrackLoader::GetDataStream(unsigned int)",
                   "?GetDataStream@CAETrackLoader@@QAEPAVCAEDataStream@@I@Z");
const char *const DATA_STREAM_CTOR =
    GTASAMF_SYMBOL("CAEDataStream::CAEDataStream(int,char*,int,int,bool)",
                   "??0CAEDataStream@@QAE@HPADHH_N@Z");
const char *const DATA_STREAM_INIT = GTASAMF_SYMBOL(
    "CAEDataStream::Initialise()", "?Initialise@CAEDataStream@@QAE_NXZ");
const char *const NEW =
    GTASAMF_SYMBOL("operator new(unsigned int)", "??2@YAPAXI@Z");
const char *const NEW_ARRAY =
    GTASAMF_SYMBOL("operator new[](unsigned int)", "??_U@YAPAXI@Z");

constexpr int SLOTS = 26316;    // RESOURCE_ID_LISTS 26312 + 4 (Streaming.h:35)
constexpr int TXD_BASE = 20000; // RESOURCE_ID_TXD (Streaming.h:28)
constexpr int IPL_BASE = 25255; // RESOURCE_ID_IPL (Streaming.h:30)
constexpr int FILE_SLOTS = 8;   // NUM_STREAMING_FILES (Streaming.h:45)
constexpr int RW_STREAM_FILE_NAME = 2,
              RW_STREAM_READ = 1; // RwStreamType, RwStreamAccessType

#pragma pack(push, 1)
struct CStreamingInfo { // CStreamingInfo
  int16_t m_nNext, m_nPrev, m_nNextOnCd;
  uint8_t m_nFlags, m_nImage;
  uint32_t m_nPosn, m_nSize;
  uint8_t m_nStatus;
  uint8_t m_aPad[3];
};
#pragma pack(pop)
static_assert(sizeof(CStreamingInfo) == 0x14, "CStreamingInfo is 0x14 bytes");
struct CStreamingFile { // CStreamingFile
  char m_aName[40];
  bool m_bReg;
  int32_t m_nLsn;
};
static_assert(sizeof(CStreamingFile) == 48, "CStreamingFile is 48 bytes");

CStreamingInfo *g_info = nullptr;
CStreamingFile *g_files = nullptr;
int32_t *g_buffer_size = nullptr;
char **g_buffer = nullptr;
using GetModelInfoFn = void *(__cdecl *)(const char *pName, int *pIndex);
using FindTxdSlotFn = int(__cdecl *)(const char *pName);
GetModelInfoFn g_get_model_info = nullptr;
FindTxdSlotFn g_find_txd_slot = nullptr;
using AddIplSlotFn = int(__cdecl *)(const char *pName);
AddIplSlotFn g_add_ipl_slot = nullptr;
std::filesystem::path g_root;

class CPcStreaming : public resources::CStreamingAccess {
public:
  int ArchiveCount() const override {
    int n = 0;
    while (n < FILE_SLOTS && g_files[n].m_aName[0] != '\0')
      ++n;
    return n;
  }
  std::string ArchiveName(int i) const override {
    return std::string(g_files[i].m_aName, strnlen(g_files[i].m_aName, 40));
  }
  std::filesystem::path ArchivePath(int i) const override {
    std::string n = ArchiveName(i);
    for (char &c : n)
      if (c == '\\')
        c = '/';
    return g_root / n;
  }
  uint32_t ArchiveHandle(int i) const override {
    return static_cast<uint32_t>(g_files[i].m_nLsn) >> 24;
  }
  int SlotCount() const override { return SLOTS; }
  resources::CStreamingSlot Slot(int i) const override {
    const CStreamingInfo &s = g_info[i];
    return {s.m_nImage, s.m_nPosn, s.m_nSize, s.m_nStatus, s.m_nNextOnCd};
  }
  void SetSlot(int i, int image, uint32_t posn, uint32_t size) override {
    g_info[i].m_nImage = static_cast<uint8_t>(image);
    g_info[i].m_nPosn = posn;
    g_info[i].m_nSize = size;
  }
  void SetNextOnCd(int i, int next) override {
    g_info[i].m_nNextOnCd = static_cast<int16_t>(next);
  }
  uint32_t BufferSectors() const override {
    return static_cast<uint32_t>(*g_buffer_size);
  }
  bool GrowBuffer(uint32_t sectors) override {
    if (g_buffer[0] != nullptr)
      return false; // allocated (CStreaming::Init2): only at the next start
    if (static_cast<int32_t>(sectors) > *g_buffer_size)
      *g_buffer_size = static_cast<int32_t>(sectors);
    return true;
  }
  int SlotForName(std::string_view entry) const override {
    const size_t dot = entry.rfind('.');
    if (dot == std::string_view::npos)
      return -1;
    const std::string stem(entry.substr(0, dot));
    const std::string_view ext = entry.substr(dot);
    if (ext == ".dff" && g_get_model_info) {
      int index = -1;
      return g_get_model_info(stem.c_str(), &index) ? index : -1;
    }
    if (ext == ".txd" && g_find_txd_slot) {
      const int slot = g_find_txd_slot(stem.c_str());
      return slot >= 0 ? TXD_BASE + slot : -1;
    }
    // spec 009: asked only for a name no archive has (DirectoriesDone), so the
    // IPL store hasn't got it: a new slot, as the game makes for an archive's
    if (ext == ".ipl" && g_add_ipl_slot) {
      const int slot = g_add_ipl_slot(stem.c_str());
      return slot >= 0 ? IPL_BASE + slot : -1;
    }
    return -1; // collisions, animations...: the game registers those slots only
               // from archives
  }
};
CPcStreaming g_streaming;

// --- detours: each signature is the decomp's declaration of its target (cdecl
// statics) ------------
using LoadCdDirectoryFileFn = void(__cdecl *)(const char *, int);
using LoadCdDirectoryFn = void(__cdecl *)();
using CdStreamReadFn = int(__cdecl *)(int, void *, unsigned int, unsigned int);
using CdStreamStatusFn = int(__cdecl *)(int);
using RequestFileFn = void(__cdecl *)(int, int, int, int, int);
using RwStreamOpenFn = void *(__cdecl *)(int, int, const void *);
using OpenFileFn =
    void *(__cdecl *)(const char *,
                      const char *); // FILE* fopen(const char*, const char*)
LoadCdDirectoryFileFn g_load_cd_directory_file = nullptr;
LoadCdDirectoryFn g_load_cd_directory = nullptr;
CdStreamReadFn g_cd_stream_read = nullptr;
CdStreamStatusFn g_cd_stream_get_status = nullptr;
CdStreamStatusFn g_cd_stream_sync = nullptr;
RequestFileFn g_request_file = nullptr;
RwStreamOpenFn g_rw_stream_open = nullptr;
OpenFileFn g_open_file = nullptr;

// after: the game registered the archive's entries, then the core applies the
// packs' (research R2)
void __cdecl LoadCdDirectoryFileDetour(const char *pName, int image) {
  g_load_cd_directory_file(pName, image);
  rs::DirectoryLoaded(image);
}
// before and after: the packs' IDE files go in first (the game read gta.dat's;
// the directories need their texture parents), then the game reads the
// directories and the core adjusts the slots
void __cdecl LoadCdDirectoryDetour() {
  rs::DirectoriesBegin();
  g_load_cd_directory();
  rs::DirectoriesDone();
}
// before: a read at a recorded position is the core's, any other the game's
int __cdecl CdStreamReadDetour(int channel, void *pBuffer, unsigned int posn,
                               unsigned int size) {
  if (resources::CStreamingOverrides *pO = rs::Streaming())
    if (pO->Read(channel, pBuffer, posn, size))
      return 1;
  return g_cd_stream_read(channel, pBuffer, posn, size);
}
int __cdecl CdStreamGetStatusDetour(int channel) {
  if (resources::CStreamingOverrides *pO = rs::Streaming())
    if (std::optional<int> s = pO->Status(channel))
      return *s;
  return g_cd_stream_get_status(channel);
}
int __cdecl CdStreamSyncDetour(int channel) {
  if (resources::CStreamingOverrides *pO = rs::Streaming())
    if (std::optional<int> s = pO->Sync(channel))
      return *s;
  return g_cd_stream_sync(channel);
}
// before: player.img entries a pack replaces take the pack file's size
void __cdecl RequestFileDetour(int index, int posn, int size, int image,
                               int flags) {
  if (resources::CStreamingOverrides *pO = rs::Streaming())
    if (std::optional<uint32_t> s =
            pO->RequestFileSize(static_cast<uint32_t>(posn), image))
      size = static_cast<int>(*s);
  g_request_file(index, posn, size, image, flags);
}
// before: a loose visual file a pack replaces opens the pack's
void *__cdecl RwStreamOpenDetour(int type, int access, const void *pData) {
  if (type == RW_STREAM_FILE_NAME && access == RW_STREAM_READ && pData)
    if (std::optional<std::filesystem::path> p =
            rs::OpenPath(static_cast<const char *>(pData), "rb"))
      if (std::optional<std::string> s =
              resources::Ansi(*p)) // no ANSI spelling: the game's file
        return g_rw_stream_open(type, access, s->c_str());
  return g_rw_stream_open(type, access, pData);
}
void *__cdecl OpenFileDetour(const char *pPath, const char *pMode) {
  if (pPath && pMode)
    if (std::optional<std::filesystem::path> p = rs::OpenPath(pPath, pMode))
      if (std::optional<std::string> s =
              resources::Ansi(*p)) // no ANSI spelling: the game's file
        return g_open_file(s->c_str(), pMode);
  return g_open_file(pPath, pMode);
}

// --- sounds: the game's bank slot (tBankSlot, Audio/AEBankLoader.h: Bank at
// 16, 4820 bytes; the loader has no vtable, m_pBankSlotData first) names the
// bank; a pack's sound is handed over as 16-bit mono PCM -----------
constexpr size_t BANK_SLOT_BYTES = 20 + 400 * 12, BANK_SLOT_BANK = 16;
constexpr size_t DATA_STREAM_BYTES =
    0x28; // CAEDataStream (Audio/AEDataStream.h)
using GetSoundBufferFn = void *(__thiscall *)(void *, uint16_t, int16_t,
                                              uint32_t *, uint16_t *);
using GetLoopOffsetFn = int(__thiscall *)(void *, uint16_t, int16_t);
using GetDataStreamFn = void *(__thiscall *)(void *, unsigned int);
using DataStreamCtorFn = void *(__thiscall *)(void *, int, char *, int, int,
                                              bool);
using DataStreamInitFn = bool(__thiscall *)(void *);
using NewFn = void *(__cdecl *)(unsigned int);
GetSoundBufferFn g_get_sound_buffer = nullptr;
GetLoopOffsetFn g_get_loop_offset = nullptr;
GetDataStreamFn g_get_data_stream = nullptr;
DataStreamCtorFn g_data_stream_ctor = nullptr;
DataStreamInitFn g_data_stream_init = nullptr;
NewFn g_new = nullptr, g_new_array = nullptr;

const resources::CPcm *Replacement(void *pLoader, uint16_t sound,
                                   int16_t slot) {
  resources::CAudioOverrides *pA = rs::Audio();
  if (!pA || slot < 0)
    return nullptr;
  const uint8_t *pSlots = *static_cast<uint8_t *const *>(pLoader);
  if (!pSlots)
    return nullptr;
  const int16_t bank = *reinterpret_cast<const int16_t *>(
      pSlots + size_t(slot) * BANK_SLOT_BYTES + BANK_SLOT_BANK);
  return pA->Sound(rs::Index(), bank, sound);
}

// after: the game found its sound; a pack's replaces it
void *__fastcall GetSoundBufferDetour(void *pSelf, void * /*edx*/,
                                      uint16_t sound, int16_t slot,
                                      uint32_t *pBytes, uint16_t *pFreq) {
  void *pBuffer = g_get_sound_buffer(pSelf, sound, slot, pBytes, pFreq);
  if (!pBuffer)
    return pBuffer;
  if (const resources::CPcm *p_ = Replacement(pSelf, sound, slot)) {
    *pBytes = static_cast<uint32_t>(p_->m_Samples.size() * 2);
    *pFreq = static_cast<uint16_t>(p_->m_nRate);
    return const_cast<int16_t *>(p_->m_Samples.data());
  }
  return pBuffer;
}
int __fastcall GetLoopOffsetDetour(void *pSelf, void * /*edx*/, uint16_t sound,
                                   int16_t slot) {
  const int original = g_get_loop_offset(pSelf, sound, slot);
  if (const resources::CPcm *p_ = Replacement(pSelf, sound, slot))
    return resources::CAudioOverrides::LoopStart(*p_, original);
  return original;
}

// before: a pack's Ogg Vorbis track is streamed as is, unencrypted from its
// start, as user tracks are (CAEStreamThread::Service plays game tracks with
// CAEVorbisDecoder only, so a WAV track is the game's)
void *__fastcall GetDataStreamDetour(void *pSelf, void * /*edx*/,
                                     unsigned int track) {
  if (resources::CAudioOverrides *pA = rs::Audio())
    if (std::optional<std::filesystem::path> src =
            pA->TrackSource(rs::Index(), int(track))) {
      std::string ext = resources::Utf8(src->extension());
      for (char &c : ext)
        c = char(std::tolower(static_cast<unsigned char>(c)));
      std::error_code ec;
      const auto size = std::filesystem::file_size(*src, ec);
      const std::optional<std::string> ansiName =
          resources::Ansi(*src); // CAEDataStream opens it narrow
      if (ext == ".ogg" && !ec && size > 0 && size < 0x7fffffff && ansiName) {
        const std::string &s = *ansiName;
        char *pName = static_cast<char *>(g_new_array(
            static_cast<unsigned int>(s.size() + 1))); // the stream's delete[]
        std::memcpy(pName, s.c_str(), s.size() + 1);
        void *pStream = g_data_stream_ctor(g_new(DATA_STREAM_BYTES), int(track),
                                           pName, 0, int(size), false);
        if (g_data_stream_init(pStream))
          return pStream;
        // not opened: the game's track instead (the stream's 40 bytes are left,
        // a rare case)
      }
    }
  return g_get_data_stream(pSelf, track);
}

template <typename T> T *DataAt(const CSymbolTable &t, const char *pName) {
  CLookupResult r = t.Lookup(pName);
  return r.m_Status == LOOKUP_FOUND
             ? reinterpret_cast<T *>(static_cast<uintptr_t>(r.m_nAddress))
             : nullptr;
}

bool AllInstalled(const CHookRegistry &r) {
  for (const CHookTarget &t : r.Targets())
    if (t.m_State != TARGET_INSTALLED)
      return false;
  return !r.Targets().empty();
}

} // namespace

resources::CStreamingAccess *CPcResources::Streaming() {
  return m_Kinds.m_bArchives ? &g_streaming : nullptr;
}

void CPcResources::Install(CCodePatcher &patcher, const CSymbolTable &table,
                           const std::filesystem::path &gameRoot, Log log) {
  g_root = gameRoot;
  auto lookup = [&table](std::string_view n) { return table.Lookup(n); };
  std::string unavailable;

  g_info = DataAt<CStreamingInfo>(table, INFO_FOR_MODEL);
  g_files = DataAt<CStreamingFile>(table, FILES);
  g_buffer_size = DataAt<int32_t>(table, BUFFER_SIZE);
  g_buffer = DataAt<char *>(table, BUFFER);
  g_get_model_info =
      reinterpret_cast<GetModelInfoFn>(DataAt<void>(table, GET_MODEL_INFO));
  g_find_txd_slot =
      reinterpret_cast<FindTxdSlotFn>(DataAt<void>(table, FIND_TXD_SLOT));
  g_add_ipl_slot =
      reinterpret_cast<AddIplSlotFn>(DataAt<void>(table, ADD_IPL_SLOT));
  const bool archiveData = g_info && g_files && g_buffer_size && g_buffer;

  m_Archives = std::make_unique<CHookRegistry>(patcher);
  if (archiveData) {
    m_Archives->InstallAll(
        {
            {HOOK_POINT_RESOURCES, LOAD_CD_DIRECTORY_FILE,
             reinterpret_cast<void *>(&LoadCdDirectoryFileDetour),
             reinterpret_cast<void **>(&g_load_cd_directory_file), HOOK_AFTER},
            {HOOK_POINT_RESOURCES, LOAD_CD_DIRECTORY,
             reinterpret_cast<void *>(&LoadCdDirectoryDetour),
             reinterpret_cast<void **>(&g_load_cd_directory), HOOK_AFTER},
            {HOOK_POINT_RESOURCES, CD_STREAM_READ,
             reinterpret_cast<void *>(&CdStreamReadDetour),
             reinterpret_cast<void **>(&g_cd_stream_read), HOOK_BEFORE},
            {HOOK_POINT_RESOURCES, CD_STREAM_GET_STATUS,
             reinterpret_cast<void *>(&CdStreamGetStatusDetour),
             reinterpret_cast<void **>(&g_cd_stream_get_status), HOOK_BEFORE},
            {HOOK_POINT_RESOURCES, CD_STREAM_SYNC,
             reinterpret_cast<void *>(&CdStreamSyncDetour),
             reinterpret_cast<void **>(&g_cd_stream_sync), HOOK_BEFORE},
            {HOOK_POINT_RESOURCES, REQUEST_FILE,
             reinterpret_cast<void *>(&RequestFileDetour),
             reinterpret_cast<void **>(&g_request_file), HOOK_BEFORE},
        },
        lookup);
    m_Kinds.m_bArchives = AllInstalled(*m_Archives);
    if (!m_Kinds.m_bArchives)
      unavailable += "archives:hook-refused";
  } else {
    unavailable += "archives:data-missing";
  }

  m_Loose = std::make_unique<CHookRegistry>(patcher);
  m_Loose->InstallAll(
      {
          {HOOK_POINT_RESOURCES, RW_STREAM_OPEN,
           reinterpret_cast<void *>(&RwStreamOpenDetour),
           reinterpret_cast<void **>(&g_rw_stream_open), HOOK_BEFORE},
          {HOOK_POINT_RESOURCES, OPEN_FILE,
           reinterpret_cast<void *>(&OpenFileDetour),
           reinterpret_cast<void **>(&g_open_file), HOOK_BEFORE},
      },
      lookup);
  m_Kinds.m_bLoose = AllInstalled(*m_Loose);
  if (!m_Kinds.m_bLoose)
    unavailable +=
        std::string(unavailable.empty() ? "" : ",") + "loose:hook-refused";
  auto addUnavailable = [&](const char *pWhy) {
    unavailable += std::string(unavailable.empty() ? "" : ",") + pWhy;
  };

  m_Sounds = std::make_unique<CHookRegistry>(patcher);
  m_Sounds->InstallAll(
      {
          {HOOK_POINT_RESOURCES, GET_SOUND_BUFFER,
           reinterpret_cast<void *>(&GetSoundBufferDetour),
           reinterpret_cast<void **>(&g_get_sound_buffer), HOOK_AFTER},
          {HOOK_POINT_RESOURCES, GET_LOOP_OFFSET,
           reinterpret_cast<void *>(&GetLoopOffsetDetour),
           reinterpret_cast<void **>(&g_get_loop_offset), HOOK_AFTER},
      },
      lookup);
  m_Kinds.m_bSounds = AllInstalled(*m_Sounds);
  if (!m_Kinds.m_bSounds)
    addUnavailable("sounds:hook-refused");

  g_data_stream_ctor =
      reinterpret_cast<DataStreamCtorFn>(DataAt<void>(table, DATA_STREAM_CTOR));
  g_data_stream_init =
      reinterpret_cast<DataStreamInitFn>(DataAt<void>(table, DATA_STREAM_INIT));
  g_new = reinterpret_cast<NewFn>(DataAt<void>(table, NEW));
  g_new_array = reinterpret_cast<NewFn>(DataAt<void>(table, NEW_ARRAY));
  m_Tracks = std::make_unique<CHookRegistry>(patcher);
  if (g_data_stream_ctor && g_data_stream_init && g_new && g_new_array) {
    m_Tracks->InstallAll(
        {{HOOK_POINT_RESOURCES, GET_DATA_STREAM,
          reinterpret_cast<void *>(&GetDataStreamDetour),
          reinterpret_cast<void **>(&g_get_data_stream), HOOK_BEFORE}},
        lookup);
    m_Kinds.m_bTracks = AllInstalled(*m_Tracks);
    if (!m_Kinds.m_bTracks)
      addUnavailable("tracks:hook-refused");
  } else {
    addUnavailable("tracks:data-missing");
  }
  m_Kinds.m_bTracksOggOnly = true; // CAEStreamThread::Service plays game tracks
                                   // with CAEVorbisDecoder only
  // spec 009: data files where the game opens them (the loose kind's fopen
  // hook); streamed IPLs with the archives. IDE loader lines are in the
  // generated gta.dat, so the game's IDE loader isn't called any more.
  m_Kinds.m_bData = m_Kinds.m_bLoose;
  if (!m_Kinds.m_bData)
    addUnavailable("data:needs-loose");
  m_Kinds.m_bIpl = m_Kinds.m_bArchives;
  if (!m_Kinds.m_bIpl)
    addUnavailable("ipl:needs-archives");
  m_Kinds.m_Unavailable = unavailable;

  for (CHookRegistry *pR :
       {m_Archives.get(), m_Loose.get(), m_Sounds.get(), m_Tracks.get()})
    for (const CHookTarget &t : pR->Targets())
      if (log)
        log(FormatHookLine(t));
}

void CPcResources::Remove(Log log) {
  for (std::unique_ptr<CHookRegistry> *pR :
       {&m_Archives, &m_Loose, &m_Sounds, &m_Tracks}) {
    if (!*pR)
      continue;
    (*pR)->RemoveAll();
    for (const CHookTarget &t : (*pR)->Targets())
      if (log &&
          (t.m_State == TARGET_REMOVED || t.m_State == TARGET_RESTORE_FAILED))
        log(FormatHookRemoved(t, -1));
    pR->reset();
  }
  m_Kinds = {};
}

} // namespace gtasamf::pc
