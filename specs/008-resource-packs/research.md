# Research: Resource Packs

Done 2026-12-29 against gtasa-windows-matching (PC 1.0; `src/`), gtasa-android-matching (sa_modern's
code is Android's) and sa_modern `main` (`2a053e4a4`). Every retail symbol below was checked in the
released symbols file (`gta_sa.symbols.txt`, revision `ea41f44e7`, the one the laptop's test game
uses); addresses are PC 1.0 compact's. Decomp paths: W = gtasa-windows-matching/src/Game, A =
gtasa-android-matching/src/Code, S = sa_modern.

## R1. Where packs live and how they're laid out

**Decision**: packs are folders under `resourcepacks/` next to `mods/` (`<game dir>\resourcepacks\`
on retail, `<user dir>/resourcepacks` on sa_modern, like 006's mods folder). A mod's files are its
folder's `files/` subfolder. Inside a pack ([contracts/pack-format.md](contracts/pack-format.md)):

- **Visual assets are matched by file name, anywhere in the pack** (`cars/infernus.txd`,
  `infernus.txd` and `x/y/infernus.txd` are the same): archive entries are named by name only
  (W `Core/Directory.h`), and loose asset files (`hud.txd`, `fonts.txd`, `peds.col`, `ped.ifp`) have
  unique names. Extensions: `.dff .txd .col .ifp` (and `.rrr` car recordings, `.scm` are code/data:
  left out).
- **Audio uses fixed paths**, the scheme Android already uses (A `AEMP3BankLoader.cpp` `TryLoadSound`,
  `AEMP3TrackLoader.cpp`:102): `audio/sfx/<PAK>/Bank_NNN/sound_NNN.wav` and
  `audio/streams/<PAK>/Track_NNN.(ogg|wav)`, 1-based, the bank index relative to its pak, the track
  numbered by its order in the pak. The core maps them to the game's (bank, sound) and track IDs by
  reading `BANKLKUP.DAT`, `PAKFILES.DAT`, `TRAKLKUP.DAT` and `STRMPAKS.DAT` (reading data files is
  fine; FR-002a forbids overriding them).
- Data files (`.dat .ide .ipl .cfg .zon .scm .rrr` and anything not above) are ignored and logged
  (FR-002a). An optional `pack.ini` (name, author, version, description) as 006's `mod.ini`.

**Rationale**: name matching is how the game itself finds entries and what pack authors already do
with Mod Loader; fixed audio paths because sounds have no names, and Android's scheme is the game's
own.

**Alternatives considered**: mirroring the game's folders (`models/gta3.img/infernus.txd`: longer
paths, and the same entry can sit in several archives); per-pack manifests listing every file (a
burden on authors).

## R2. Archive entries (models, textures, collisions, animations in the IMGs)

How the game does it (W `Renderer/streaming.cpp`, `Core/FileLoader_overlay.cpp`):
`CStreaming::Init2` → `LoadCdDirectory()` → `LoadCdDirectory(const char*, int)` per registered image;
each 32-byte directory entry (`posn`, `size` in 2048-byte sectors, `name[24]`) becomes a
`CStreamingInfo` (image, posn, size) by name; **the first image to register an entry wins**;
entries are chained by disc order (`nextOnCd`) and `RequestModelStream` reads up to 16 chained
entries in one `CdStreamRead`, assuming they're contiguous. `CdStreamRead` only queues; the
`CdStreamThread` reads.

**Decision** (all function starts or named data, VIII):

| Point | Retail symbol | Kind | What the core does |
|---|---|---|---|
| Virtual image | `?LoadCdDirectory@CStreaming@@SAXXZ` (`005b82c0`) | before | registers a stub image of its own (`?AddImageToList@CStreaming@@SAHPBD_N@Z`, `00407610`) as image `V` |
| Entries by name | `?LoadCdDirectory@CStreaming@@SAXPBDH@Z` (`005b6170`) | instead | the decomp's body, plus: an entry a pack has gets image `V`, a virtual position and the pack file's size, and is unchained (`prev`/`next` on CD = -1) so batches never span it; the buffer size bump kept so bigger files grow the buffer |
| Added entries | `?LoadCdDirectory@CStreaming@@SAXXZ` | after | the same per-entry code for pack-only files, image `V` (FR-003) |
| Reads | `?CdStreamRead@@YAHHPAXII@Z` (`00406a20`) | instead | for image `V`, read the pack file(s) into the buffer (zero-padded to whole sectors); else the original |
| Completion | `?CdStreamGetStatus@@YAHH@Z` (`004063e0`), `?CdStreamSync@@YAHH@Z` (`00406460`) | instead | answer for channels with the core's own reads; else the original |
| player.img | `?RequestFile@CStreaming@@SAXHHHHH@Z` (`0040a080`) | before | for the clothes image, map (posn, size) to the entry's name (the core's own read of player.img's directory) and swap in `V` |

Data: `?ms_aInfoForModel@CStreaming@@2PAVCStreamingInfo@@A` (`008e4cc0`),
`?ms_files@CStreaming@@0PAUCStreamingFile@@A` (`008e48d8`),
`?ms_streamingBufferSize@CStreaming@@0HA` (`008e4ca8`).

**Reads run off the main thread**: the core keeps one reader thread of its own; `CdStreamRead`
queues to it and `GetStatus`/`Sync` report it busy until done, as the game's thread does (a
synchronous read would stall a frame on a big texture).

**Not covered, reported unavailable** (FR-013): `cuts.img` (cutscene files, read with RW streams and
seeks, W `Animation/CutsceneMgr_overlay.cpp`:392). And when all 8 image slots are used, archive
overrides are unavailable for that session (the original reads past the end at 8).

**Rationale**: the per-entry swap has to be where the name is known (COL slots carry no name;
duplicates are never merged), which is the inner `LoadCdDirectory`. Mod Loader patches call sites
inside these functions, which VIII forbids.

**Alternatives considered**: rewriting `ms_aInfoForModel` after the directory load (COL slots can't be
matched by name then); an extra IMG file built at start (rebuilding archives, and slow for big packs).

## R3. Loose visual files (HUD, fonts, menus, generic textures, loose collisions, animations)

They're opened by name through two functions: `RwStreamOpen` (`007ecef0`; `CTxdStore::LoadTxd`,
`CFileLoader`'s atomic/clump/txd loads, `CAnimManager::LoadAnimFile`) and `CFileMgr::OpenFile`
(`?OpenFile@CFileMgr@@SAHPBD0@Z`, `00538900`; `CFileLoader::LoadCollisionFile`'s and others').

**Decision**: **before** hooks on both, for read access only, that swap the path for a pack's file
when its base name and an asset extension (`.txd .dff .col .ifp`) match; `.img` and data files pass
through untouched. The same two points on sa_modern (S `src/RenderWare/src/plcore/bastream.c`:411,
`src/Game/Core/FileMgr.cpp`:113) as calls into the core.

**Rationale**: these two cover every loose asset load found; using them (not the CRT's `fopen`, which
the symbols file also has) gives one rule both builds share, since sa_modern's `fopen` is a port
shim on Linux and the real CRT on Windows.

**Live**: most of these load once at start (HUD, fonts, particle, generic): a change waits for the
next start (FR-008). The frontend textures reload with the menu, and `loadscs.txd` on each loading
screen.

## R4. Sound effects, one sound at a time

How the game does it (W `Audio/AEPCBankLoader.cpp`): banks (16-bit mono PCM after a 400-sound header
of offset, loop start, frequency, headroom) are read on demand into fixed-size slots
(`BANKSLOT.DAT`); a sound is played by `CAEAudioHardware::PlaySound`, which asks
`CAEMP3BankLoader::GetSoundBuffer` for the pointer, size and rate and `GetLoopOffset` for the loop
point; `CAEBankLoader::UpdateVirtualChannels` reads the slot headers to know when sounds end.

**Decision** — **instead** hooks:

| Retail symbol | What the core does |
|---|---|
| `?GetSoundBuffer@CAEMP3BankLoader@@QAEPAXGFPAIPAG@Z` (`004e0280`) | the original's checks; for an overridden (bank, sound) return the core's PCM (pointer, bytes, rate) |
| `?GetLoopOffset@CAEMP3BankLoader@@QAEHGF@Z` (`004e0380`) | the override's loop start (from the WAV's `smpl` chunk; else the original's looping state) |
| `?UpdateVirtualChannels@CAEBankLoader@@QAEXPAUtVirtualChannelSettings@@PAF1@Z` (`004e0450`) | the decomp's body, with the override's length for overridden sounds |

The core decodes pack sounds (WAV, or Ogg Vorbis) to 16-bit mono PCM once and keeps them for the
session (a channel keeps reading the pointer while it loops). No slot limit, any length or rate
(≤ 65,535 Hz), packs touching different sounds of one bank combine (one table entry per sound).
Applies at the next play. Mission audio and speech are lone sounds in the same path.

**sa_modern** (Android's loader: banks decoded to `OALBuffer`s on a loader thread;
`GetSoundBuffer(u16, s16, u16*)` returns an `OALBuffer*`): the same three points as calls into the
core; the game table builds the `OALBuffer` from the core's PCM. Same core entry, same semantics
(VIII).

## R5. Radio and mission streams, one track at a time

How the game does it (W `Audio/AEPCTrackLoader.cpp`, `AEStreamThread.cpp`): tracks are an 8 KB header
(beats) plus XOR-encrypted Ogg Vorbis inside stream paks; on the stream thread,
`CAEStreamThread::Service` builds a decoder over `CAETrackLoader::GetDataStream(track)`. PC decodes
Vorbis (and WAV for user tracks); **Android decodes only MP3** (A `AEStreamThread.cpp`:194). The
only decoder both have is WAV (`CAEWaveDecoder`).

**Decision**: a pack track is `.ogg` or `.wav`. The core turns it into a plain WAV in its cache
(`gtasamf/cache/audio/`, decoded once, in the background when the pack index is built; a cap with
the oldest removed first), and:

| Retail symbol | Kind | What the core does |
|---|---|---|
| `?GetDataStream@CAETrackLoader@@QAEPAVCAEDataStream@@I@Z` (`004e0d20`) | instead | for an overridden track, a `CAEDataStream` over the cached WAV (unencrypted, offset 0) built with the game's own constructor and allocator (`??0CAEDataStream@@QAE@HPADHH_N@Z`, `??2@YAPAXI@Z`, `??_U@YAPAXI@Z`, `?Initialise@CAEDataStream@@QAE_NXZ`); else the original |
| `?Service@CAEStreamThread@@AAEXXZ` (`004f1290`) | instead | the decomp's body, choosing the WAV decoder for an overridden track |
| `?ReadTrackHeader@CAETrackLoader@@QAEPAUtTrackHeader@@I@Z` (`004e0a70`) | instead | a header with no beats for an overridden track (the dance and lowrider games skip it); else the original |

Same three on sa_modern through the game table. Applies the next time the track starts. The calls
come on the stream thread: the core's lookup is a read-only snapshot (R7).

**Rationale**: one pack format on both builds (FR-013), with no encoder in the core. **Cost**:
decoded WAV is ~10 MB per minute of stereo; the cache is bounded.

**Alternatives considered**: per-build formats (Ogg for PC, MP3 for sa_modern: breaks FR-013); a
decoder of the core's own plugged into the game's decoder interface (needs the game's decoder class
layout per build).

## R6. Live changes

**Decision**: the core keeps an **index** (file name or sound/track key → winning entry's file),
rebuilt on a change and published as an immutable snapshot (atomic pointer swap), so the reader
thread and the stream thread never lock. On a change, at the per-frame hook (main thread):

- **Archive entries** in status not-loaded or loaded get their `image`/`posn`/`size` rewritten
  (to `V` or back to the game's original, kept from the core's own read of the IMG directories) and
  are unchained; entries being requested or loading are left for the next change (FR-009). Loaded
  ones reload the next time the game streams them; the core doesn't force removals.
- **Sounds and tracks**: the next play or start uses the new snapshot.
- **Loose files loaded once at start**: the window says the change applies at the next start.

A file bigger than the streaming buffer added live waits for the next start (the buffer is sized
at load).

## R7. Threads and performance

Lookups happen on the main thread (directory load, loose opens, sounds), the core's reader thread
(archive reads) and the game's stream thread (tracks): all read one immutable snapshot. The index is
a hash map by lower-cased name; 10,000 files index in well under a second (SC-003), and a lookup is
a hash probe. The first index build reads the packs' folders once at start (names and sizes only;
contents when read).

## R8. The window, saved state and the log

- gtasamf's window gains a **Resource packs** page next to Mods: each entry (packs and mods' files)
  with its name and folder, on/off, drag to reorder, and per entry the count and list of its files a
  higher entry overrides; a note when a change waits for a restart. Kind-level availability (R9) is
  shown at the top.
- Saved in `gtasamf/resourcepacks.ini` (order and on/off), written on each change.
- Log events: `PACKS` (state, kinds available), `PACK_FOUND`, `PACK_ORDER` (the active order), and
  `PACK_CONFLICT` (file, winner, losers); a debug-level `PACK_SERVED` per file served
  ([contracts/log-format-delta.md](contracts/log-format-delta.md)).

## R9. Availability per file kind (constitution III)

Four kinds, each available only if all its points resolve on the build: `archives` (R2), `loose`
(R3), `sounds` (R4), `tracks` (R5). A missing symbol makes that kind unavailable, logged and shown in
the window; the others still work. sa_modern declares each from its game table.

## R10. sa_modern

sa_modern has no redirect point of its own (its Linux/macOS path resolver isn't on Windows and has no
retail equivalent), and gtasamf's embedded core never patches memory. So each point above is a call
into the core at the same function in sa_modern's source, named after the retail symbol (VIII), and
the game table gains what the core needs there: the streaming info table, the virtual image's
registration, completing a CdStream channel (Linux's channels are the port's own), building an
`OALBuffer` from PCM, and constructing a `CAEDataStream` and a WAV decoder
([contracts/embed-resources.md](contracts/embed-resources.md)). Its `CdStream` on Windows checks short
reads, so pack files are served zero-padded to whole sectors (R2).

## R11. Decoding audio

**Decision**: vendor **stb_vorbis** (public domain, one file) for Ogg Vorbis, and parse WAV (PCM 8/16
bit, mono/stereo, any rate; the `smpl` chunk for loops) in the core. Sounds are downmixed to mono
16-bit; tracks stay stereo (the game's streaming channel is stereo; mono tracks are duplicated to two
channels).
