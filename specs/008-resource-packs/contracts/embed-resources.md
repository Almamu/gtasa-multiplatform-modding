# Contract: The Game Points (retail hooks, sa_modern calls)

Every point is a function in the retail symbols file (all present in the released file, revision
`ea41f44e7`), named by its **key** with its decorated name beside it: the core finds it by key, falling back to
the decorated name for files without keys (fix/symbol-keys, the 003 contract's Keys); on retail the core hooks its start, on sa_modern the game calls the core at the same
function (constitution VIII). Both reach the same core entry with the same arguments.

| Kind | Retail symbol | Retail address | Hook | Core entry | sa_modern (file) |
|---|---|---|---|---|---|
| archives | `CStreaming::LoadCdDirectory(char const*,int)` (`?LoadCdDirectory@CStreaming@@SAXPBDH@Z`) | `005b6170` | after | `resources_cd_directory(image)`: after the game registered the archive, overridden entries recorded by (archive, position), resized, unchained | `CStreaming::LoadCdDirectory(const char*, int)` body |
| archives | `CStreaming::LoadCdDirectory()` (`?LoadCdDirectory@CStreaming@@SAXXZ`) | `005b82c0` | after | `resources_cd_directory_end()`: added entries, at positions past their archive's end | end of the same |
| archives | `CdStreamRead(int,void*,unsigned int,unsigned int)` (`?CdStreamRead@@YAHHPAXII@Z`) | `00406a20` | before: a recorded position is served, any other goes on to the game | `resources_cd_read(ch, buf, posn, sectors)` → handled? | `CdStreamRead` (`eecdstream_osw.cpp`, `cdstream_linux.cpp`) |
| archives | `CdStreamGetStatus(int)` (`?CdStreamGetStatus@@YAHH@Z`), `CdStreamSync(int)` (`?CdStreamSync@@YAHH@Z`) | `004063e0`, `00406460` | before: the core's channels answered, others go on | `resources_cd_status(ch)`, `resources_cd_sync(ch)` | the same functions |
| archives | `CStreaming::RequestFile(int,int,int,int,int)` (`?RequestFile@CStreaming@@SAXHHHHH@Z`) | `0040a080` | before | `resources_request_file(&size, posn, image)`: a recorded player.img entry's size | start of `CStreaming::RequestFile` (`streaming.cpp`) |
| loose | `RwStreamOpen` | `007ecef0` | before | `resources_open_path(path)` → substitute or none | start of `RwStreamOpen` (`bastream.c`) |
| loose | `fopen` (the game's statically linked CRT) | `008232d8` | before (a file under the game folder, for reading, that a pack has by name) | the same | start of `CFileMgr::OpenFile` (`FileMgr.cpp`) |
| sounds | `CAEMP3BankLoader::GetSoundBuffer(unsigned short,short,unsigned int*,unsigned short*)` (`?GetSoundBuffer@CAEMP3BankLoader@@QAEPAXGFPAIPAG@Z`) | `004e0280` | after: the game found its sound; an override's 16-bit mono PCM, size and rate replace it | `resources_sound(bank, sound)` → PCM or none | `CAEMP3BankLoader::GetSoundBuffer` |
| sounds | `CAEMP3BankLoader::GetLoopOffset(unsigned short,short)` (`?GetLoopOffset@CAEMP3BankLoader@@QAEHGF@Z`) | `004e0380` | after: an override's smpl loop, else from 0 if the game's looped, else -1 | the same | `CAEMP3BankLoader::GetLoopOffset` |
| sounds | `CAEBankLoader::UpdateVirtualChannels(tVirtualChannelSettings*,short*,short*)` (`?UpdateVirtualChannels@CAEBankLoader@@QAEXPAUtVirtualChannelSettings@@PAF1@Z`) | `004e0450` | not hooked (see below) | — | Android's `UpdateVirtualChannels` |
| tracks | `CAETrackLoader::GetDataStream(unsigned int)` (`?GetDataStream@CAETrackLoader@@QAEPAVCAEDataStream@@I@Z`) | `004e0d20` | before: an Ogg override is streamed as is (a `CAEDataStream` over the pack file, unencrypted, from 0, as user tracks); else the game's | PC: `track_source(id)`; sa_modern: `resources_track(id)` → cached WAV path or none | `CAETrackLoader::GetDataStream` |
| tracks | `CAEStreamThread::Service()` (`?Service@CAEStreamThread@@AAEXXZ`) | `004f1290` | not hooked on retail: PC decodes game tracks with Vorbis, so Ogg overrides need no other decoder | sa_modern only: the WAV decoder for an override | `CAEStreamThread::Service` |
| tracks | `CAETrackLoader::ReadTrackHeader(unsigned int)` (`?ReadTrackHeader@CAETrackLoader@@QAEPAUtTrackHeader@@I@Z`) | `004e0a70` | not hooked (see below) | — | the Android track loader's header read |

Retail data used: `CStreaming::ms_aInfoForModel` (`?ms_aInfoForModel@CStreaming@@2PAVCStreamingInfo@@A`) (`008e4cc0`),
`CStreaming::ms_files` (`?ms_files@CStreaming@@0PAUCStreamingFile@@A`) (`008e48d8`),
`CStreaming::ms_streamingBufferSize` (`?ms_streamingBufferSize@CStreaming@@0HA`) (`008e4ca8`), and for streams `CAEDataStream::CAEDataStream(int,char*,int,int,bool)` (`??0CAEDataStream@@QAE@HPADHH_N@Z`), `CAEDataStream::Initialise()` (`?Initialise@CAEDataStream@@QAE_NXZ`),
`operator new(unsigned int)` (`??2@YAPAXI@Z`), `operator new[](unsigned int)` (`??_U@YAPAXI@Z`).

**As built on retail (T020, T032)**: every hook is before or after a function start, none replaces a body.
`CFileMgr::OpenFile` is `return fopen(...)`, compiled to a tail jump (its first byte `E9`, which the hook
registry refuses as already patched), so the loose kind hooks `fopen` itself, where those opens land
(found in the first retail run, 2026-12-30). The core uses its own CRT, so its own files don't pass
through it, and the check is lexical: no file-system call per open. Before the outer `LoadCdDirectory()`
the core also loads the packs' IDE files with `CFileLoader::LoadObjectTypes(char const*)`
(`?LoadObjectTypes@CFileLoader@@SAXPBD@Z`, `005b8400`, called, not hooked; the `ide` kind).
The inner `LoadCdDirectory` runs first and the core then adjusts the slots the game registered (no reimplementation).
Not hooked, so an override keeps the original's: the virtual-channel lengths (`UpdateVirtualChannels`: a
replacement much longer or shorter than the original ends early or is cut when out of earshot) and a track's
beat header (`ReadTrackHeader`: the dance and lowrider minigames' beats). A WAV track on retail is logged
`PACK_PROBLEM problem=track-format-not-supported` and the game's track plays (retail has only the Vorbis decoder
for game tracks); WAV tracks play on sa_modern through the track cache.

**Thread**: `resources_cd_read`/`status`/`sync` may be called from the game's streaming code on the
main thread; `resources_track` and `Service` from the stream thread; the rest on the main thread.
Every lookup reads the current immutable index snapshot.

## sa_modern's game table (`gtasamf_embed_game`, append-only)

What the core needs from sa_modern at those points, as C function pointers (exact signatures in
`embed.h` at implementation):

- streaming info: get/set an entry's image, posn, size, status and on-CD links; the entry count;
  the streaming buffer size (get/grow);
- each archive's CdStream handle (the top byte of its positions);
- `cd_complete(channel, error)`: finish a channel the core read for (Linux's channels are the
  port's own);
- `sound_buffer_from_pcm(pcm, bytes, rate)` → the build's sound buffer (`OALBuffer*` on Android's
  loader);
- `data_stream_new(track, path)` and `wave_decoder_new(stream)`.

**As built (T037)**: `gtasamf_embed_resources` in `include/gtasamf/embed.h` (`gtasamf_embed_game.resources`,
append-only). It uses accessors rather than raw layouts, so 64-bit builds keep their own structs. Sounds
return PCM for the host to wrap (no `sound_buffer_from_pcm` callback), and tracks return a path for the
host to stream (no `data_stream_new` or `wave_decoder_new`). The host chooses WAV or Ogg with
`GTASAMF_EMBED_RES_TRACKS_WAV`. The core entries are listed in `docs/embedding.md` "Resource packs", and
the embed harness case `resources` drives each one. Appended for the `ide` kind (T054): the table's
`load_ide(path)` (the game's `CFileLoader::LoadObjectTypes`) and the entry
`gtasamf_embed_cd_directories_begin()`, called at the start of `CStreaming::LoadCdDirectory()`. Also
`gtasamf_embed_cd_busy(ch)`, for sa_modern's `CdStreamWait` (a bounded wait that doesn't take the read's
result, which retail doesn't have).

Each sa_modern source change names its row above (VIII); the core's start and stop stay exempt.
