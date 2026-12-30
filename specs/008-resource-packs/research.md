# Research: Resource Packs

Done 2026-12-29 against gtasa-windows-matching (PC 1.0; `src/`), gtasa-android-matching (sa_modern's
code is Android's) and sa_modern `main` (`2a053e4a4`). Every retail symbol below was checked in the
released symbols file (`gta_sa.symbols.txt`, revision `ea41f44e7`, the one the laptop's test game
uses); addresses are PC 1.0 compact's. Decomp paths: W = gtasa-windows-matching/src/Game, A =
gtasa-android-matching/src/Code, S = sa_modern.

## R1. Where packs live and how they're laid out

**Decision** (the user's, 2026-12-29): packs are folders under `resourcepacks/` next to `mods/`
(`<game dir>\resourcepacks\` on retail, `<user dir>/resourcepacks` on sa_modern, like 006's mods
folder). A mod's assets are its folder's `resources/` subfolder. **A pack mirrors the game's
folders, and an archive is a folder named like it** ([contracts/pack-format.md](contracts/pack-format.md)):

- `models/gta3.img/infernus.txd` replaces `infernus.txd` inside `models/gta3.img` (or adds it, if the
  archive hasn't one); the same for every archive gta.dat and the game register (`gta_int.img`,
  `player.img`...). Extensions: `.dff .txd .col .ifp`.
- `models/hud.txd`, `models/fonts.txd`, `models/coll/peds.col`, `anim/ped.ifp` replace the loose files
  at those paths.
- **Audio** keeps the scheme Android already uses (A `AEMP3BankLoader.cpp` `TryLoadSound`,
  `AEMP3TrackLoader.cpp`:102), under the game's audio folders: `audio/sfx/<PAK>/Bank_NNN/sound_NNN.wav`
  and `audio/streams/<PAK>/Track_NNN.(ogg|wav)`, 1-based, the bank index relative to its pak, the
  track numbered by its order in the pak. The core maps them to the game's (bank, sound) and track IDs
  by reading `BANKLKUP.DAT`, `PAKFILES.DAT`, `TRAKLKUP.DAT` and `STRMPAKS.DAT` (reading data files is
  fine; FR-002a forbids overriding them).
- Folders and names match without regard to case. Data files (`.dat .ide .ipl .cfg .zon .scm .rrr`)
  and files under no game archive or folder are ignored and logged (FR-002a). An optional `pack.ini`
  (name, author, version, description) as 006's `mod.ini`.

**Rationale**: the pack says exactly which archive an entry belongs to (the same name can be in two
archives, and the game keeps the first it registers); paths read like the game's own folder; no
guessing between archive entries and loose files.

**Alternatives considered**: matching by file name anywhere in the pack (shorter paths, but ambiguous
across archives and between an archive entry and a loose file); per-pack manifests (a burden).

**Revised 2026-12-30 (the user's): files are matched by name, as modloader does.** The game's own
`CStreaming::LoadCdDirectory(const char*, int)` (W `Core/FileLoader_overlay.cpp`:2284) puts every
registered archive's entries into one name lookup: a `.dff` goes to the model the IDE files named, a
`.txd`/`.col`/`.ipl` to the slot of that name (created if new), `.ifp`/`.rrr`/`.scm` registered by name, and a
slot that already has a position is skipped, so the first archive to register a name keeps it
(`gta3.img`, then `gta_int.img`, then gta.dat's IMG lines). After that an archive is only where a slot
is read from. So the ambiguity R1 feared doesn't exist in the game: a name maps to one slot, and the
pack's file replaces the one the game streams; naming `models/gta_int.img/x.txd` for a name `gta3.img`
also has could only target a copy the game never reads. Loose files are opened by path, but a pack's
file of that name serves them (a name the game streams and opens loose is rare, and either use wants
the pack's file). Two archives are kept apart from the lookup and keep their folder: `player.img`
(`AddImageToList("MODELS\\PLAYER.IMG", false)`, W `Clothes/clothes.cpp`:340; the clothes code reads
it by position) and `anim/cuts.img` (`CCutsceneMgr` reads its directory itself, W
`Animation/CutsceneMgr.cpp`:71; not in `ms_files`). Audio is found by its last folders' names anywhere
(modloader's `std.bank` pattern, `src/plugins/gta3/std.bank/main.cpp`), a missing pak meaning GENRL.
This also makes modloader's mod folders usable as they are (R12).

## R2. Archive entries (models, textures, collisions, animations in the IMGs)

How the game does it (W `Renderer/streaming.cpp`, `Core/FileLoader_overlay.cpp`):
`CStreaming::Init2` → `LoadCdDirectory()` → `LoadCdDirectory(const char*, int)` per registered image;
each 32-byte directory entry (`posn`, `size` in 2048-byte sectors, `name[24]`) becomes a
`CStreamingInfo` (image, posn, size) by name; the first image to register an entry wins; entries are
chained by disc order (`nextOnCd`) and `RequestModelStream` reads up to 16 chained entries in one
`CdStreamRead`, assuming they're contiguous. `CdStreamRead` only queues; the `CdStreamThread` reads.
A read names its image by the handle in the position's top byte (`posn + ms_files[image].m_lsn`).

**Decision: no stand-in archive.** An overridden entry keeps its archive and position; the core
recognises its reads by (archive, position) and serves the pack's file instead (the user's,
2026-12-29). All points are function starts or named data (VIII):

| Point | Retail symbol | Kind | What the core does |
|---|---|---|---|
| Entries by name | `CStreaming::LoadCdDirectory(char const*,int)` (`?LoadCdDirectory@CStreaming@@SAXPBDH@Z`) (`005b6170`) | after (as built; planned instead) | after the game registered the archive's entries (the core reads the same directory itself, `img_directory.cpp`): for an entry the pack overrides **in this archive**, record (archive handle, sector position) → pack file, set the entry's size to the pack file's (in sectors) and unchain it (`prev`/`next` on CD = -1) so it's always read alone; keep the buffer size bump so bigger files grow the buffer |
| Added entries | `CStreaming::LoadCdDirectory()` (`?LoadCdDirectory@CStreaming@@SAXXZ`) (`005b82c0`) | after | for each pack file an archive hasn't got, the same per-entry code with a position **past that archive's end** (a sector range no real entry uses) in that archive's handle (FR-003) |
| Reads | `CdStreamRead(int,void*,unsigned int,unsigned int)` (`?CdStreamRead@@YAHHPAXII@Z`) (`00406a20`) | before (serves recorded positions, others go on to the game) | if the read's (handle, position) is a recorded one, read the pack file into the buffer (zero-padded to whole sectors); else the original |
| Completion | `CdStreamGetStatus(int)` (`?CdStreamGetStatus@@YAHH@Z`) (`004063e0`), `CdStreamSync(int)` (`?CdStreamSync@@YAHH@Z`) (`00406460`) | before (the core's channels answered, others go on) | answer for channels with the core's own reads; else the original |
| player.img | `CStreaming::RequestFile(int,int,int,int,int)` (`?RequestFile@CStreaming@@SAXHHHHH@Z`) (`0040a080`) | before | for the clothes image: if (position) is a recorded player.img entry (the core's own read of its directory), pass the pack file's size; the read itself is then caught by `CdStreamRead` like any other |

Data: `CStreaming::ms_aInfoForModel` (`?ms_aInfoForModel@CStreaming@@2PAVCStreamingInfo@@A`) (`008e4cc0`),
`CStreaming::ms_files` (`?ms_files@CStreaming@@0PAUCStreamingFile@@A`) (`008e48d8`, for each archive's handle),
`CStreaming::ms_streamingBufferSize` (`?ms_streamingBufferSize@CStreaming@@0HA`) (`008e4ca8`).

**Reads run off the main thread**: the core keeps one reader thread of its own; `CdStreamRead`
queues to it and `GetStatus`/`Sync` report it busy until done, as the game's thread does (a
synchronous read would stall a frame on a big texture).

**Why unchaining is enough**: a batched read starts at the first entry and spans the following
chained ones; an overridden entry is never in a chain, so a read that starts at its position is
its read alone, and no real read covers it.

**Not covered, reported unavailable** (FR-013): `cuts.img` (cutscene files, read with RW streams and
seeks, W `Animation/CutsceneMgr_overlay.cpp`:392).

**Alternatives considered**: a stand-in archive registered as an extra image (needs a stub file and
one of the 8 image slots; rejected by the user); rewriting `ms_aInfoForModel` after the directory load
(COL slots can't be matched by name then); an extra IMG file built at start (rebuilding archives).

*Revised 2026-12-30 (R1)*: a pack's name goes to the slot of the first registered archive that has it
(the game's own choice); `player.img/` entries stay by position; a name no archive has is added to the
first archive; a name nothing streams is assumed loose and isn't a problem.

## R3. Loose visual files (HUD, fonts, menus, generic textures, loose collisions, animations)

*Revised 2026-12-30 (R1)*: the opened path's file name is looked up (`name|hud.txd`), so a pack's `hud.txd`
in any folder serves `models/hud.txd`.

They're opened by name through two functions: `RwStreamOpen` (`007ecef0`; `CTxdStore::LoadTxd`,
`CFileLoader`'s atomic/clump/txd loads, `CAnimManager::LoadAnimFile`) and `CFileMgr::OpenFile`
(`CFileMgr::OpenFile(char const*,char const*)` (`?OpenFile@CFileMgr@@SAHPBD0@Z`), `00538900`; `CFileLoader::LoadCollisionFile`'s and others').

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
| `CAEMP3BankLoader::GetSoundBuffer(unsigned short,short,unsigned int*,unsigned short*)` (`?GetSoundBuffer@CAEMP3BankLoader@@QAEPAXGFPAIPAG@Z`) (`004e0280`) | the original's checks; for an overridden (bank, sound) return the core's PCM (pointer, bytes, rate) |
| `CAEMP3BankLoader::GetLoopOffset(unsigned short,short)` (`?GetLoopOffset@CAEMP3BankLoader@@QAEHGF@Z`) (`004e0380`) | the override's loop start (from the WAV's `smpl` chunk; else the original's looping state) |
| `CAEBankLoader::UpdateVirtualChannels(tVirtualChannelSettings*,short*,short*)` (`?UpdateVirtualChannels@CAEBankLoader@@QAEXPAUtVirtualChannelSettings@@PAF1@Z`) (`004e0450`) | the decomp's body, with the override's length for overridden sounds |

**As built on retail (T032)**: `GetSoundBuffer` and `GetLoopOffset` are **after** hooks: the game's own
checks run, then an override replaces the pointer, size and rate (and the loop). `UpdateVirtualChannels`
is not hooked: virtual channels keep the original sound's length (an inaudible channel's timing only).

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
| `CAETrackLoader::GetDataStream(unsigned int)` (`?GetDataStream@CAETrackLoader@@QAEPAVCAEDataStream@@I@Z`) (`004e0d20`) | instead | for an overridden track, a `CAEDataStream` over the cached WAV (unencrypted, offset 0) built with the game's own constructor and allocator (`CAEDataStream::CAEDataStream(int,char*,int,int,bool)` (`??0CAEDataStream@@QAE@HPADHH_N@Z`), `operator new(unsigned int)` (`??2@YAPAXI@Z`), `operator new[](unsigned int)` (`??_U@YAPAXI@Z`), `CAEDataStream::Initialise()` (`?Initialise@CAEDataStream@@QAE_NXZ`)); else the original |
| `CAEStreamThread::Service()` (`?Service@CAEStreamThread@@AAEXXZ`) (`004f1290`) | instead | the decomp's body, choosing the WAV decoder for an overridden track |
| `CAETrackLoader::ReadTrackHeader(unsigned int)` (`?ReadTrackHeader@CAETrackLoader@@QAEPAUtTrackHeader@@I@Z`) (`004e0a70`) | instead | a header with no beats for an overridden track (the dance and lowrider games skip it); else the original |

**As built on retail (T032)**: only `GetDataStream`, as a **before** hook: PC plays game tracks with its
Vorbis decoder, so an `.ogg` override is streamed as is (unencrypted, from byte 0, as user tracks are),
with no cache and no `Service` change. A `.wav` track on retail is logged
`PACK_PROBLEM problem=track-format-not-supported` and the game's plays. `ReadTrackHeader` is not
hooked: an override keeps the original's beats. The WAV cache and the `Service` change remain for sa_modern.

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
  (the size and the recorded (archive, position) for a pack file, or back to the game's original
  size, kept from the core's own read of the IMG directories) and are unchained; entries being requested or loading are left for the next change (FR-009). Loaded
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
the game table gains what the core needs there: the streaming info table, each archive's handle, completing a CdStream channel (Linux's channels are the port's own), building an
`OALBuffer` from PCM, and constructing a `CAEDataStream` and a WAV decoder
([contracts/embed-resources.md](contracts/embed-resources.md)). Its `CdStream` on Windows checks short
reads, so pack files are served zero-padded to whole sectors (R2).

## R11. Decoding audio

**Decision**: vendor **stb_vorbis** (public domain, one file) for Ogg Vorbis, and parse WAV (PCM 8/16
bit, mono/stereo, any rate; the `smpl` chunk for loops) in the core. Sounds are downmixed to mono
16-bit; tracks stay stereo (the game's streaming channel is stereo; mono tracks are duplicated to two
channels).

## R12. modloader's folder

How modloader does it (read from its source, `thelink2012/modloader`): each folder in `modloader/` is a
mod (files right in `modloader/` and `.data/` are not); `std.stream` takes `.dff .txd .col .ifp .ipl .rrr
.scm` by file name anywhere in the mod (a folder with an `.img` extension skips its checks but names no
archive; new clothes must be in `player.img/`), `std.fx` a fixed list of loose texture names (`hud.txd`,
`fonts.txd`, `particle.txd`...), `std.bank` `<PAK>/Bank_N/sound_N.wav` (mono 16-bit PCM only; GENRL
without a pak), and `std.tracks` only whole stream paks. Priorities come from `modloader.ini`
(`[Profiles.<profile>.Priority]`, 1–100, 50 by default, higher wins, 0 ignores; `IgnoreMods`,
`IncludeMods` wildcards; `IgnoreAllMods`, `ExcludeAllMods`).

**Decision** (the user's, 2026-12-30): gtasamf reads `modloader/` (next to `mods/`) as a third source of
entries, `modloader:<folder>`, with the pack rules (R1 revised), which cover what modloader's asset
plugins take. The first time a modloader mod is listed it takes modloader.ini's priority order and its
ignores (off); then the player's order rules, as for any entry. What gtasamf doesn't serve (CLEO scripts,
ASI plugins, data files, readmes) is counted per mod (`not_served`), not reported per file, since a
modloader mod routinely holds such files. If `modloader.asi` is installed (the game folder or
`scripts/`), gtasamf doesn't read `modloader/` at all: both loading the same files would be two layers
replacing one slot.

**Not taken from modloader**: data-file merging and readme reading (data files stay out of scope,
FR-002a); whole sound or stream paks (packs replace single sounds and tracks); its hot reload by watching
the folder (the window's change applies live, R6).

## R13. Archives inside packs, and modloader's loader lines (RoSA)

What RoSA Evolved (MixMods, the "October" release) ships in `modloader/`: about 13 GB of `.img`
archives (`rosa_evolved_a`–`d.img`, `proper_interior_retex.img`, `proper_cutscene_retex.img`), archives
named like the game's (`gta3.img` 340 MB, `gta_int.img`, `player.img` in "Proper Player Retex"), a
`txdp.ide` (texture parents: `a51, countn2_gene`...), loader texts (`world_loader.txt`: `IDE
DATA/MAPS/txdp.ide`, `IMG DATA/MAPS/rosa_evolved_a.IMG`...), two loose `.txd`, and an IMG-limit ASI. Under
modloader, `std.stream` redirects the game's open of an archive to a mod's archive of the same file name
(path end first, then file name; `CAbstractStreaming::GetCdStreamPath`), and its data plugin adds the
loader lines to `gta.dat`, so the new archives are registered after the game's: the game keeps the first
name it registers, which is why RoSA's `gta3.img` is a reduced copy (it would shadow the new archives'
textures otherwise).

**Decision** (the user's, 2026-12-30): read a pack's `.img` files as containers instead of registering
them as archives. Their entries go by name like loose files (R1 revised), served from inside the archive
(the record carries the offset; the reader seeks). Inside one entry, the same precedence modloader and the
game produce: loose files first ("ModLoader considers .img files to always have priority below all other
files", RoSA's readme), then `gta3.img`, `gta_int.img`, the `IMG` lines' order, the rest. No archive is
registered with the game, so the game's eight-archive limit and the ASI RoSA ships for it don't matter, and
no archive file is replaced. The `IMG` lines only order archives. The `IDE` lines are the one data part
taken (FR-002a's exception): before the outer `CStreaming::LoadCdDirectory()` (already hooked; `LoadLevel`
calls it from `CStreaming::Init` at gta.dat's first IPL line, after its IDE lines, W
`Core/FileLoader_overlay.cpp`:2895) the core calls the game's `CFileLoader::LoadObjectTypes(char const*)`
(`005b8400`) for each named `.ide`, lowest-priority entry first; `txdp` lines then create and link the
texture-parent slots (`CFileLoader::LoadTXDParent`, :1737), and the parents' `.txd` entries are added
(R2) when the directories are read.

**Measured offline** (the host test `packs: a real modloader folder`, RoSA extracted): 2 entries, 19,753
keys (19,125 of them inside 10 archives), discovered and indexed in 0.3 s; 113 archive entries shadowed
inside RoSA by its own files, no problems.

**Not taken**: registering the pack's archives with the game (the eight-archive limit, and `ms_files` is
fixed-size); replacing a whole game archive by file name (modloader's redirect; the entries-by-name
reading gives the same result without hiding the game's other entries); `gta.dat` lines other than `IMG`
and `IDE`. RoSA also needs about 1 GB of streaming memory (its readme: a limit adjuster); that's the
game's memory setting, not a resource-layer point.
