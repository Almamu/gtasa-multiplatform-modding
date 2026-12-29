# Contract: The Game Points (retail hooks, sa_modern calls)

Every point is a function in the retail symbols file (all present in the released file, revision
`ea41f44e7`), named by its **key** with its decorated name beside it: the core finds it by key, falling back to
the decorated name for files without keys (fix/symbol-keys, the 003 contract's Keys); on retail the core hooks its start, on sa_modern the game calls the core at the same
function (constitution VIII). Both reach the same core entry with the same arguments.

| Kind | Retail symbol | Retail address | Hook | Core entry | sa_modern (file) |
|---|---|---|---|---|---|
| archives | `CStreaming::LoadCdDirectory(char const*,int)` (`?LoadCdDirectory@CStreaming@@SAXPBDH@Z`) | `005b6170` | instead | `resources_cd_directory(name, image)`: the decomp's body; overridden entries recorded by (archive, position), resized, unchained | `CStreaming::LoadCdDirectory(const char*, int)` body |
| archives | `CStreaming::LoadCdDirectory()` (`?LoadCdDirectory@CStreaming@@SAXXZ`) | `005b82c0` | after | `resources_cd_directory_end()`: added entries, at positions past their archive's end | end of the same |
| archives | `CdStreamRead(int,void*,unsigned int,unsigned int)` (`?CdStreamRead@@YAHHPAXII@Z`) | `00406a20` | instead (recorded positions only) | `resources_cd_read(ch, buf, posn, sectors)` → handled? | `CdStreamRead` (`eecdstream_osw.cpp`, `cdstream_linux.cpp`) |
| archives | `CdStreamGetStatus(int)` (`?CdStreamGetStatus@@YAHH@Z`), `CdStreamSync(int)` (`?CdStreamSync@@YAHH@Z`) | `004063e0`, `00406460` | instead (core's channels only) | `resources_cd_status(ch)`, `resources_cd_sync(ch)` | the same functions |
| archives | `CStreaming::RequestFile(int,int,int,int,int)` (`?RequestFile@CStreaming@@SAXHHHHH@Z`) | `0040a080` | before | `resources_request_file(&size, posn, image)`: a recorded player.img entry's size | start of `CStreaming::RequestFile` (`streaming.cpp`) |
| loose | `RwStreamOpen` | `007ecef0` | before | `resources_open_path(path)` → substitute or none | start of `RwStreamOpen` (`bastream.c`) |
| loose | `CFileMgr::OpenFile(char const*,char const*)` (`?OpenFile@CFileMgr@@SAHPBD0@Z`) | `00538900` | before | the same | start of `CFileMgr::OpenFile` (`FileMgr.cpp`) |
| sounds | `CAEMP3BankLoader::GetSoundBuffer(unsigned short,short,unsigned int*,unsigned short*)` (`?GetSoundBuffer@CAEMP3BankLoader@@QAEPAXGFPAIPAG@Z`) | `004e0280` | instead (override only) | `resources_sound(bank, sound)` → PCM or none | `CAEMP3BankLoader::GetSoundBuffer` |
| sounds | `CAEMP3BankLoader::GetLoopOffset(unsigned short,short)` (`?GetLoopOffset@CAEMP3BankLoader@@QAEHGF@Z`) | `004e0380` | instead (override only) | the same | `CAEMP3BankLoader::GetLoopOffset` |
| sounds | `CAEBankLoader::UpdateVirtualChannels(tVirtualChannelSettings*,short*,short*)` (`?UpdateVirtualChannels@CAEBankLoader@@QAEXPAUtVirtualChannelSettings@@PAF1@Z`) | `004e0450` | instead | the decomp's body with overrides' lengths | Android's `UpdateVirtualChannels` |
| tracks | `CAETrackLoader::GetDataStream(unsigned int)` (`?GetDataStream@CAETrackLoader@@QAEPAVCAEDataStream@@I@Z`) | `004e0d20` | instead (override only) | `resources_track(id)` → cached WAV path or none | `CAETrackLoader::GetDataStream` |
| tracks | `CAEStreamThread::Service()` (`?Service@CAEStreamThread@@AAEXXZ`) | `004f1290` | instead | the decomp's body; the WAV decoder for an override | `CAEStreamThread::Service` |
| tracks | `CAETrackLoader::ReadTrackHeader(unsigned int)` (`?ReadTrackHeader@CAETrackLoader@@QAEPAUtTrackHeader@@I@Z`) | `004e0a70` | instead (override only) | an empty-beats header | the Android track loader's header read |

Retail data used: `CStreaming::ms_aInfoForModel` (`?ms_aInfoForModel@CStreaming@@2PAVCStreamingInfo@@A`) (`008e4cc0`),
`CStreaming::ms_files` (`?ms_files@CStreaming@@0PAUCStreamingFile@@A`) (`008e48d8`),
`CStreaming::ms_streamingBufferSize` (`?ms_streamingBufferSize@CStreaming@@0HA`) (`008e4ca8`), and for streams `CAEDataStream::CAEDataStream(int,char*,int,int,bool)` (`??0CAEDataStream@@QAE@HPADHH_N@Z`), `CAEDataStream::Initialise()` (`?Initialise@CAEDataStream@@QAE_NXZ`),
`operator new(unsigned int)` (`??2@YAPAXI@Z`), `operator new[](unsigned int)` (`??_U@YAPAXI@Z`).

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

Each sa_modern source change names its row above (VIII); the core's start and stop stay exempt.
