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
const char *const kLoadCdDirectoryFile =
    GTASAMF_SYMBOL("CStreaming::LoadCdDirectory(char const*,int)",
                   "?LoadCdDirectory@CStreaming@@SAXPBDH@Z");
const char *const kLoadCdDirectory = GTASAMF_SYMBOL(
    "CStreaming::LoadCdDirectory()", "?LoadCdDirectory@CStreaming@@SAXXZ");
const char *const kCdStreamRead =
    GTASAMF_SYMBOL("CdStreamRead(int,void*,unsigned int,unsigned int)",
                   "?CdStreamRead@@YAHHPAXII@Z");
const char *const kCdStreamGetStatus =
    GTASAMF_SYMBOL("CdStreamGetStatus(int)", "?CdStreamGetStatus@@YAHH@Z");
const char *const kCdStreamSync =
    GTASAMF_SYMBOL("CdStreamSync(int)", "?CdStreamSync@@YAHH@Z");
const char *const kRequestFile =
    GTASAMF_SYMBOL("CStreaming::RequestFile(int,int,int,int,int)",
                   "?RequestFile@CStreaming@@SAXHHHHH@Z");
const char *const kRwStreamOpen = "RwStreamOpen";
// the game's statically linked fopen: CFileMgr::OpenFile is `return
// fopen(...)`, compiled to a tail jump (its first byte E9, nothing to hook
// there), so the opens it makes are caught where they land
const char *const kOpenFile = "fopen";
// data
const char *const kInfoForModel =
    GTASAMF_SYMBOL("CStreaming::ms_aInfoForModel",
                   "?ms_aInfoForModel@CStreaming@@2PAVCStreamingInfo@@A");
const char *const kFiles = GTASAMF_SYMBOL(
    "CStreaming::ms_files", "?ms_files@CStreaming@@0PAUCStreamingFile@@A");
const char *const kBufferSize =
    GTASAMF_SYMBOL("CStreaming::ms_streamingBufferSize",
                   "?ms_streamingBufferSize@CStreaming@@0HA");
const char *const kBuffer =
    GTASAMF_SYMBOL("CStreaming::ms_pStreamingBuffer",
                   "?ms_pStreamingBuffer@CStreaming@@0PAPADA");
const char *const kGetModelInfo =
    GTASAMF_SYMBOL("CModelInfo::GetModelInfo(char const*,int*)",
                   "?GetModelInfo@CModelInfo@@SAPAVCBaseModelInfo@@PBDPAH@Z");
const char *const kFindTxdSlot = GTASAMF_SYMBOL(
    "CTxdStore::FindTxdSlot(char const*)", "?FindTxdSlot@CTxdStore@@SAHPBD@Z");
const char *const kLoadObjectTypes =
    GTASAMF_SYMBOL("CFileLoader::LoadObjectTypes(char const*)",
                   "?LoadObjectTypes@CFileLoader@@SAXPBD@Z");
// sounds (Audio/AEPCBankLoader.cpp) and tracks (Audio/AEPCTrackLoader.cpp,
// AEDataStream.cpp)
const char *const kGetSoundBuffer =
    GTASAMF_SYMBOL("CAEMP3BankLoader::GetSoundBuffer(unsigned "
                   "short,short,unsigned int*,unsigned short*)",
                   "?GetSoundBuffer@CAEMP3BankLoader@@QAEPAXGFPAIPAG@Z");
const char *const kGetLoopOffset =
    GTASAMF_SYMBOL("CAEMP3BankLoader::GetLoopOffset(unsigned short,short)",
                   "?GetLoopOffset@CAEMP3BankLoader@@QAEHGF@Z");
const char *const kGetDataStream =
    GTASAMF_SYMBOL("CAETrackLoader::GetDataStream(unsigned int)",
                   "?GetDataStream@CAETrackLoader@@QAEPAVCAEDataStream@@I@Z");
const char *const kDataStreamCtor =
    GTASAMF_SYMBOL("CAEDataStream::CAEDataStream(int,char*,int,int,bool)",
                   "??0CAEDataStream@@QAE@HPADHH_N@Z");
const char *const kDataStreamInit = GTASAMF_SYMBOL(
    "CAEDataStream::Initialise()", "?Initialise@CAEDataStream@@QAE_NXZ");
const char *const kNew =
    GTASAMF_SYMBOL("operator new(unsigned int)", "??2@YAPAXI@Z");
const char *const kNewArray =
    GTASAMF_SYMBOL("operator new[](unsigned int)", "??_U@YAPAXI@Z");

constexpr int kSlots = 26316;   // RESOURCE_ID_LISTS 26312 + 4 (Streaming.h:35)
constexpr int kTxdBase = 20000; // RESOURCE_ID_TXD (Streaming.h:28)
constexpr int kFileSlots = 8;   // NUM_STREAMING_FILES (Streaming.h:45)
constexpr int kRwStreamFileName = 2,
              kRwStreamRead = 1; // RwStreamType, RwStreamAccessType

#pragma pack(push, 1)
struct StreamingInfo { // CStreamingInfo
  std::int16_t next, prev, next_on_cd;
  std::uint8_t flags, image;
  std::uint32_t posn, size;
  std::uint8_t status;
  std::uint8_t pad[3];
};
#pragma pack(pop)
static_assert(sizeof(StreamingInfo) == 0x14, "CStreamingInfo is 0x14 bytes");
struct StreamingFile { // CStreamingFile
  char name[40];
  bool reg;
  std::int32_t lsn;
};
static_assert(sizeof(StreamingFile) == 48, "CStreamingFile is 48 bytes");

StreamingInfo *g_info = nullptr;
StreamingFile *g_files = nullptr;
std::int32_t *g_buffer_size = nullptr;
char **g_buffer = nullptr;
using GetModelInfoFn = void *(__cdecl *)(const char *name, int *index);
using FindTxdSlotFn = int(__cdecl *)(const char *name);
using LoadObjectTypesFn = void(__cdecl *)(const char *file);
LoadObjectTypesFn g_load_object_types = nullptr;
GetModelInfoFn g_get_model_info = nullptr;
FindTxdSlotFn g_find_txd_slot = nullptr;
std::filesystem::path g_root;

class PcStreaming : public resources::StreamingAccess {
public:
  int archive_count() const override {
    int n = 0;
    while (n < kFileSlots && g_files[n].name[0] != '\0')
      ++n;
    return n;
  }
  std::string archive_name(int i) const override {
    return std::string(g_files[i].name, strnlen(g_files[i].name, 40));
  }
  std::filesystem::path archive_path(int i) const override {
    std::string n = archive_name(i);
    for (char &c : n)
      if (c == '\\')
        c = '/';
    return g_root / n;
  }
  std::uint32_t archive_handle(int i) const override {
    return static_cast<std::uint32_t>(g_files[i].lsn) >> 24;
  }
  int slot_count() const override { return kSlots; }
  resources::StreamingSlot slot(int i) const override {
    const StreamingInfo &s = g_info[i];
    return {s.image, s.posn, s.size, s.status, s.next_on_cd};
  }
  void set_slot(int i, int image, std::uint32_t posn,
                std::uint32_t size) override {
    g_info[i].image = static_cast<std::uint8_t>(image);
    g_info[i].posn = posn;
    g_info[i].size = size;
  }
  void set_next_on_cd(int i, int next) override {
    g_info[i].next_on_cd = static_cast<std::int16_t>(next);
  }
  std::uint32_t buffer_sectors() const override {
    return static_cast<std::uint32_t>(*g_buffer_size);
  }
  bool grow_buffer(std::uint32_t sectors) override {
    if (g_buffer[0] != nullptr)
      return false; // allocated (CStreaming::Init2): only at the next start
    if (static_cast<std::int32_t>(sectors) > *g_buffer_size)
      *g_buffer_size = static_cast<std::int32_t>(sectors);
    return true;
  }
  int slot_for_name(std::string_view entry) const override {
    const std::size_t dot = entry.rfind('.');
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
      return slot >= 0 ? kTxdBase + slot : -1;
    }
    return -1; // collisions, animations...: the game registers those slots only
               // from archives
  }
};
PcStreaming g_streaming;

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
void __cdecl load_cd_directory_file_detour(const char *name, int image) {
  g_load_cd_directory_file(name, image);
  rs::directory_loaded(image);
}
// before and after: the packs' IDE files go in first (the game read gta.dat's;
// the directories need their texture parents), then the game reads the
// directories and the core adjusts the slots
void __cdecl load_cd_directory_detour() {
  rs::directories_begin();
  g_load_cd_directory();
  rs::directories_done();
}
// before: a read at a recorded position is the core's, any other the game's
int __cdecl cd_stream_read_detour(int channel, void *buffer, unsigned int posn,
                                  unsigned int size) {
  if (resources::StreamingOverrides *o = rs::streaming())
    if (o->read(channel, buffer, posn, size))
      return 1;
  return g_cd_stream_read(channel, buffer, posn, size);
}
int __cdecl cd_stream_get_status_detour(int channel) {
  if (resources::StreamingOverrides *o = rs::streaming())
    if (std::optional<int> s = o->status(channel))
      return *s;
  return g_cd_stream_get_status(channel);
}
int __cdecl cd_stream_sync_detour(int channel) {
  if (resources::StreamingOverrides *o = rs::streaming())
    if (std::optional<int> s = o->sync(channel))
      return *s;
  return g_cd_stream_sync(channel);
}
// before: player.img entries a pack replaces take the pack file's size
void __cdecl request_file_detour(int index, int posn, int size, int image,
                                 int flags) {
  if (resources::StreamingOverrides *o = rs::streaming())
    if (std::optional<std::uint32_t> s =
            o->request_file_size(static_cast<std::uint32_t>(posn), image))
      size = static_cast<int>(*s);
  g_request_file(index, posn, size, image, flags);
}
// before: a loose visual file a pack replaces opens the pack's
void *__cdecl rw_stream_open_detour(int type, int access, const void *data) {
  if (type == kRwStreamFileName && access == kRwStreamRead && data)
    if (std::optional<std::filesystem::path> p =
            rs::open_path(static_cast<const char *>(data), "rb"))
      if (std::optional<std::string> s =
              resources::ansi(*p)) // no ANSI spelling: the game's file
        return g_rw_stream_open(type, access, s->c_str());
  return g_rw_stream_open(type, access, data);
}
void *__cdecl open_file_detour(const char *path, const char *mode) {
  if (path && mode)
    if (std::optional<std::filesystem::path> p = rs::open_path(path, mode))
      if (std::optional<std::string> s =
              resources::ansi(*p)) // no ANSI spelling: the game's file
        return g_open_file(s->c_str(), mode);
  return g_open_file(path, mode);
}

// --- sounds: the game's bank slot (tBankSlot, Audio/AEBankLoader.h: Bank at
// 16, 4820 bytes; the loader has no vtable, m_pBankSlotData first) names the
// bank; a pack's sound is handed over as 16-bit mono PCM -----------
constexpr std::size_t kBankSlotBytes = 20 + 400 * 12, kBankSlotBank = 16;
constexpr std::size_t kDataStreamBytes =
    0x28; // CAEDataStream (Audio/AEDataStream.h)
using GetSoundBufferFn = void *(__thiscall *)(void *, std::uint16_t,
                                              std::int16_t, std::uint32_t *,
                                              std::uint16_t *);
using GetLoopOffsetFn = int(__thiscall *)(void *, std::uint16_t, std::int16_t);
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

const resources::Pcm *replacement(void *loader, std::uint16_t sound,
                                  std::int16_t slot) {
  resources::AudioOverrides *a = rs::audio();
  if (!a || slot < 0)
    return nullptr;
  const std::uint8_t *slots = *static_cast<std::uint8_t *const *>(loader);
  if (!slots)
    return nullptr;
  const std::int16_t bank = *reinterpret_cast<const std::int16_t *>(
      slots + std::size_t(slot) * kBankSlotBytes + kBankSlotBank);
  return a->sound(rs::index(), bank, sound);
}

// after: the game found its sound; a pack's replaces it
void *__fastcall get_sound_buffer_detour(void *self, void * /*edx*/,
                                         std::uint16_t sound, std::int16_t slot,
                                         std::uint32_t *bytes,
                                         std::uint16_t *freq) {
  void *buffer = g_get_sound_buffer(self, sound, slot, bytes, freq);
  if (!buffer)
    return buffer;
  if (const resources::Pcm *p = replacement(self, sound, slot)) {
    *bytes = static_cast<std::uint32_t>(p->samples.size() * 2);
    *freq = static_cast<std::uint16_t>(p->rate);
    return const_cast<std::int16_t *>(p->samples.data());
  }
  return buffer;
}
int __fastcall get_loop_offset_detour(void *self, void * /*edx*/,
                                      std::uint16_t sound, std::int16_t slot) {
  const int original = g_get_loop_offset(self, sound, slot);
  if (const resources::Pcm *p = replacement(self, sound, slot))
    return resources::AudioOverrides::loop_start(*p, original);
  return original;
}

// before: a pack's Ogg Vorbis track is streamed as is, unencrypted from its
// start, as user tracks are (CAEStreamThread::Service plays game tracks with
// CAEVorbisDecoder only, so a WAV track is the game's)
void *__fastcall get_data_stream_detour(void *self, void * /*edx*/,
                                        unsigned int track) {
  if (resources::AudioOverrides *a = rs::audio())
    if (std::optional<std::filesystem::path> src =
            a->track_source(rs::index(), int(track))) {
      std::string ext = resources::utf8(src->extension());
      for (char &c : ext)
        c = char(std::tolower(static_cast<unsigned char>(c)));
      std::error_code ec;
      const auto size = std::filesystem::file_size(*src, ec);
      const std::optional<std::string> ansi_name =
          resources::ansi(*src); // CAEDataStream opens it narrow
      if (ext == ".ogg" && !ec && size > 0 && size < 0x7fffffff && ansi_name) {
        const std::string &s = *ansi_name;
        char *name = static_cast<char *>(g_new_array(
            static_cast<unsigned int>(s.size() + 1))); // the stream's delete[]
        std::memcpy(name, s.c_str(), s.size() + 1);
        void *stream = g_data_stream_ctor(g_new(kDataStreamBytes), int(track),
                                          name, 0, int(size), false);
        if (g_data_stream_init(stream))
          return stream;
        // not opened: the game's track instead (the stream's 40 bytes are left,
        // a rare case)
      }
    }
  return g_get_data_stream(self, track);
}

template <typename T> T *data_at(const SymbolTable &t, const char *name) {
  LookupResult r = t.lookup(name);
  return r.status == LookupStatus::Found
             ? reinterpret_cast<T *>(static_cast<std::uintptr_t>(r.address))
             : nullptr;
}

bool all_installed(const HookRegistry &r) {
  for (const HookTarget &t : r.targets())
    if (t.state != TargetState::Installed)
      return false;
  return !r.targets().empty();
}

} // namespace

resources::StreamingAccess *PcResources::streaming() {
  return kinds_.archives ? &g_streaming : nullptr;
}

void PcResources::install(CodePatcher &patcher, const SymbolTable &table,
                          const std::filesystem::path &game_root, Log log) {
  g_root = game_root;
  auto lookup = [&table](std::string_view n) { return table.lookup(n); };
  std::string unavailable;

  g_info = data_at<StreamingInfo>(table, kInfoForModel);
  g_files = data_at<StreamingFile>(table, kFiles);
  g_buffer_size = data_at<std::int32_t>(table, kBufferSize);
  g_buffer = data_at<char *>(table, kBuffer);
  g_get_model_info =
      reinterpret_cast<GetModelInfoFn>(data_at<void>(table, kGetModelInfo));
  g_find_txd_slot =
      reinterpret_cast<FindTxdSlotFn>(data_at<void>(table, kFindTxdSlot));
  const bool archive_data = g_info && g_files && g_buffer_size && g_buffer;

  archives_ = std::make_unique<HookRegistry>(patcher);
  if (archive_data) {
    archives_->install_all(
        {
            {HookPointId::Resources, kLoadCdDirectoryFile,
             reinterpret_cast<void *>(&load_cd_directory_file_detour),
             reinterpret_cast<void **>(&g_load_cd_directory_file),
             HookKind::After},
            {HookPointId::Resources, kLoadCdDirectory,
             reinterpret_cast<void *>(&load_cd_directory_detour),
             reinterpret_cast<void **>(&g_load_cd_directory), HookKind::After},
            {HookPointId::Resources, kCdStreamRead,
             reinterpret_cast<void *>(&cd_stream_read_detour),
             reinterpret_cast<void **>(&g_cd_stream_read), HookKind::Before},
            {HookPointId::Resources, kCdStreamGetStatus,
             reinterpret_cast<void *>(&cd_stream_get_status_detour),
             reinterpret_cast<void **>(&g_cd_stream_get_status),
             HookKind::Before},
            {HookPointId::Resources, kCdStreamSync,
             reinterpret_cast<void *>(&cd_stream_sync_detour),
             reinterpret_cast<void **>(&g_cd_stream_sync), HookKind::Before},
            {HookPointId::Resources, kRequestFile,
             reinterpret_cast<void *>(&request_file_detour),
             reinterpret_cast<void **>(&g_request_file), HookKind::Before},
        },
        lookup);
    kinds_.archives = all_installed(*archives_);
    if (!kinds_.archives)
      unavailable += "archives:hook-refused";
  } else {
    unavailable += "archives:data-missing";
  }

  loose_ = std::make_unique<HookRegistry>(patcher);
  loose_->install_all(
      {
          {HookPointId::Resources, kRwStreamOpen,
           reinterpret_cast<void *>(&rw_stream_open_detour),
           reinterpret_cast<void **>(&g_rw_stream_open), HookKind::Before},
          {HookPointId::Resources, kOpenFile,
           reinterpret_cast<void *>(&open_file_detour),
           reinterpret_cast<void **>(&g_open_file), HookKind::Before},
      },
      lookup);
  kinds_.loose = all_installed(*loose_);
  if (!kinds_.loose)
    unavailable +=
        std::string(unavailable.empty() ? "" : ",") + "loose:hook-refused";
  auto add_unavailable = [&](const char *why) {
    unavailable += std::string(unavailable.empty() ? "" : ",") + why;
  };

  sounds_ = std::make_unique<HookRegistry>(patcher);
  sounds_->install_all(
      {
          {HookPointId::Resources, kGetSoundBuffer,
           reinterpret_cast<void *>(&get_sound_buffer_detour),
           reinterpret_cast<void **>(&g_get_sound_buffer), HookKind::After},
          {HookPointId::Resources, kGetLoopOffset,
           reinterpret_cast<void *>(&get_loop_offset_detour),
           reinterpret_cast<void **>(&g_get_loop_offset), HookKind::After},
      },
      lookup);
  kinds_.sounds = all_installed(*sounds_);
  if (!kinds_.sounds)
    add_unavailable("sounds:hook-refused");

  g_data_stream_ctor =
      reinterpret_cast<DataStreamCtorFn>(data_at<void>(table, kDataStreamCtor));
  g_data_stream_init =
      reinterpret_cast<DataStreamInitFn>(data_at<void>(table, kDataStreamInit));
  g_new = reinterpret_cast<NewFn>(data_at<void>(table, kNew));
  g_new_array = reinterpret_cast<NewFn>(data_at<void>(table, kNewArray));
  tracks_ = std::make_unique<HookRegistry>(patcher);
  if (g_data_stream_ctor && g_data_stream_init && g_new && g_new_array) {
    tracks_->install_all(
        {{HookPointId::Resources, kGetDataStream,
          reinterpret_cast<void *>(&get_data_stream_detour),
          reinterpret_cast<void **>(&g_get_data_stream), HookKind::Before}},
        lookup);
    kinds_.tracks = all_installed(*tracks_);
    if (!kinds_.tracks)
      add_unavailable("tracks:hook-refused");
  } else {
    add_unavailable("tracks:data-missing");
  }
  kinds_.tracks_ogg_only = true; // CAEStreamThread::Service plays game tracks
                                 // with CAEVorbisDecoder only
  // IDE files: the game's own loader, called before its directories are read
  // (with the archives kind)
  g_load_object_types = reinterpret_cast<LoadObjectTypesFn>(
      data_at<void>(table, kLoadObjectTypes));
  kinds_.ide = kinds_.archives && g_load_object_types;
  if (kinds_.ide)
    kinds_.load_ide = [](const std::filesystem::path &file) {
      const std::optional<std::string> s =
          resources::ansi(file); // the narrow path CFileMgr::OpenFile takes
      if (!s)
        return false; // PACK_IDE loaded=0
      g_load_object_types(s->c_str());
      return true;
    };
  else
    add_unavailable(kinds_.archives ? "ide:no-symbol" : "ide:needs-archives");
  kinds_.unavailable = unavailable;

  for (HookRegistry *r :
       {archives_.get(), loose_.get(), sounds_.get(), tracks_.get()})
    for (const HookTarget &t : r->targets())
      if (log)
        log(format_hook_line(t));
}

void PcResources::remove(Log log) {
  for (std::unique_ptr<HookRegistry> *r :
       {&archives_, &loose_, &sounds_, &tracks_}) {
    if (!*r)
      continue;
    (*r)->remove_all();
    for (const HookTarget &t : (*r)->targets())
      if (log && (t.state == TargetState::Removed ||
                  t.state == TargetState::RestoreFailed))
        log(format_hook_removed(t, -1));
    r->reset();
  }
  kinds_ = {};
}

} // namespace gtasamf::pc
