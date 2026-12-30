---

description: "Task list for 008: resource packs (game assets overridden or added without code)"
---

# Tasks: Resource Packs

**Input**: Design documents from `/specs/008-resource-packs/`

**Prerequisites**: plan.md, spec.md, research.md (R1–R11), data-model.md, contracts/, quickstart.md

**Tests**: required by the constitution (Principle VI: host tests for platform-neutral logic,
verification procedures per platform). Test tasks come before the code they test.

**Organization**: by user story (spec.md): US1 a pack shows (P1; visual assets first, audio in its
own phase later), US2 priority (P1), US3 live changes (P2), US4 mods' resources (P3).

## Conventions used by every task

- **Symbols by key** (fix/symbol-keys, gtasamf#17; the 003 contract's "Keys"): every retail symbol is
  written `GTASAMF_SYMBOL("<key>", "<decorated>")`, keys and decorated names exactly as
  [contracts/embed-resources.md](./contracts/embed-resources.md) lists them. 008 is rebased on #17
  before any code (T001).
- **Retail: function starts and named data only** (constitution VIII): hooks through 004's registry
  (`core/common/hook_registry.*`), kind before / instead (the decomp's body, from
  gtasa-windows-matching `src/`, cited by file and line in a comment) / after. No patch inside a
  function body, no fixed address.
- **Platform-neutral code** in `core/common/resources/`: no OS, RW or game headers; the game only
  through `resource_backend.h` (research R10); PC knowledge only in
  `core/platform/windows/pc_resources.*`; sa_modern's only behind `gtasamf_embed_game`.
- **Pack layout** exactly as [contracts/pack-format.md](./contracts/pack-format.md): the game's
  folders mirrored, an archive a folder of its name (`models/gta3.img/infernus.txd`), audio as
  `audio/sfx/<PAK>/Bank_NNN/sound_NNN.(wav|ogg)` and `audio/streams/<PAK>/Track_NNN.(ogg|wav)`;
  folders and names compared without case; entry names "at most 23 characters, at most 20 before
  the dot"; data files ignored and logged (FR-002a).
- **Never write the game's files** (FR-004, SC-005); packs are read in place.
- **Lookups from game threads read one immutable index snapshot** (research R6, R7); no lock on the
  reader thread or the stream thread.
- Log events exactly as [contracts/log-format-delta.md](./contracts/log-format-delta.md).
- `embed.h` grows append-only (constitution V).
- Commits as Almamu (`-c user.name=Almamu -c user.email=gtasa@alma.mu`) with the session trailer.

---

## Phase 1: Setup

- [X] T001 Rebase `008-resource-packs` on `main` once gtasamf#17 (symbol keys) is merged, so
  `GTASAMF_SYMBOL` and keyed lookups are available; resolve the conflict-free docs.
- [X] T002 [P] Vendor stb_vorbis (public domain, a pinned upstream commit) as
  `third_party/stb/stb_vorbis.c`; record its source, commit and licence in `third_party/stb/README.md`;
  compile it only into the core's resources code (no `STB_VORBIS_NO_STDIO` issues on MSVC x86).
- [X] T003 [P] Create `core/common/resources/` with an empty `CMakeLists` entry in `core/CMakeLists.txt`
  (a `GTASAMF_CORE_RESOURCES` source list, as 006's `GTASAMF_CORE_MODS`), and
  `tests/host/data/resources/` for fixtures.
- [X] T004 [P] Build fixtures in `tests/host/data/resources/`: two small packs with `pack.ini`, a
  third without; a mod folder with `resources/`; a tiny IMG (v2, three entries: one `.txd`, one
  `.dff`, one `.col`) written by a test helper, not committed binaries if avoidable; WAV samples
  (mono 16-bit 22050 Hz with a `smpl` loop, stereo 8-bit 44100 Hz) and one short Ogg Vorbis file;
  a minimal `BANKLKUP.DAT`/`PAKFILES.DAT`/`TRAKLKUP.DAT`/`STRMPAKS.DAT` set describing two paks.
  - *Done:* fixtures are written on the fly by `tests/host/resources_fixture.h` (packs, mods' resources/, VER2
    archives, a fake streaming table); the audio ones come with T029.

---

## Phase 2: Foundational (the resource layer, on the host)

**Purpose**: discovery, the list, the index and its snapshots, the IMG reader. Blocks every story.

- [X] T005 [P] Write `tests/host/test_resources_packs.cpp`: discovery of `resourcepacks/*` and mods'
  `resources/`; `pack.ini` (name ≤ 64, author ≤ 256, description ≤ 1024 bytes, as 006's `mod.ini`;
  missing file → folder name); a file under no game archive or folder → `PACK_PROBLEM`; a data
  file → `data-file-not-supported`; an entry name over 23 characters or 20 before the dot →
  `name-too-long`; two files differing only in case → `duplicate`, the first in byte-wise path order
  used.
- [X] T006 Implement `core/common/resources/packs.cpp/.h` (data-model.md "Entry", "Asset file") until
  T005 passes: the game's archive list comes from the backend (the archives the game registers),
  loose asset paths from the game folder's listing; keys per data-model.md.
- [X] T007 [P] Write `tests/host/test_resources_list.cpp`: `gtasamf/resourcepacks.ini` read and written
  (data-model.md "Priority list"); a new entry is "enabled and appended at the bottom, several at
  once in folder-name order" (FR-007); a vanished entry dropped at the next start; a change saved
  at once.
- [X] T008 Implement `core/common/resources/priority_list.cpp/.h` until T007 passes.
- [X] T009 [P] Write `tests/host/test_resources_index.cpp`: the highest enabled entry wins per key;
  disabled entries ignored; conflicts listed (winner, others); per entry "N files, M overridden";
  the same entry name in two archives kept apart; 10,000 files index in under 1 s; the snapshot
  swap under 4 reader threads hammering lookups (no torn reads; TSan-clean in the `host-asan`-style
  preset).
- [X] T010 Implement `core/common/resources/index.cpp/.h` (data-model.md "Index") until T009 passes:
  a hash map by key, immutable, published with an atomic shared pointer swap.
- [X] T011 [P] Write `tests/host/test_resources_img.cpp` against T004's tiny IMG: entries, sector
  positions and sizes, names; a damaged directory rejected.
- [X] T012 Implement `core/common/resources/img_directory.cpp/.h` (read-only, VER2) until T011 passes.
- [X] T013 Define `core/common/resources/resource_backend.h`: what a build provides (research R10;
  contracts/embed-resources.md): the registered archives (path, CdStream handle), the streaming
  table (entry count; get/set image, position, size, status, on-CD links), the streaming buffer
  size, completing a CdStream channel, a sound buffer from PCM, a data stream and a WAV decoder for
  a track; and a fake implementation for host tests in `tests/host/fake_resource_backend.h`.
- [X] T014 Add the log events of contracts/log-format-delta.md (`PACKS`, `PACK_FOUND`, `PACK_PROBLEM`,
  `PACK_ORDER`, `PACK_CONFLICT` capped at 200 lines then a count, `PACK_SERVED` at debug,
  `PACK_CACHE`) in `core/common/resources/resources_session.cpp/.h`, which owns discovery, the list
  and the index for a core session (start, stop, rebuild on change); started and stopped with the
  core next to 006's mods session.

**Checkpoint**: on the host, packs are found, ordered, indexed and logged.

---

## Phase 3: User Story 1 — A pack's visual assets show (Priority: P1) 🎯 MVP

**Goal**: archive entries and loose visual files from packs are used by the game on retail.

**Independent Test**: quickstart R1 on retail: a recoloured Infernus (`models/gta3.img/infernus.txd`)
and a changed HUD texture (`models/hud.txd`) show; the game's files' hashes unchanged.

### Tests for User Story 1

- [X] T015 [P] [US1] Write `tests/host/test_resources_streaming.cpp` against the fake backend: the
  per-entry rewrite (an overridden entry keeps archive and position, gets the pack file's size in
  sectors, and is unchained: its and its neighbours' on-CD links); an added entry gets a position
  past its archive's end, unique per file; a read at a recorded (archive, position) is served from
  the pack file zero-padded to whole 2048-byte sectors; any other read passes through; the
  streaming buffer size grows for a bigger file.
- [X] T016 [P] [US1] Write `tests/host/test_resources_loose.cpp`: `resources_open_path` substitutes a
  pack file for a loose path with a visual extension (`.txd .dff .col .ifp`) in read mode only; `.img`
  and data files pass through; paths relative to the game's current directory (`CFileMgr::SetDir`)
  resolved.

### Implementation for User Story 1

- [X] T017 [US1] Implement `core/common/resources/streaming_overrides.cpp/.h` (data-model.md
  "Streaming override") until T015 passes: `resources_cd_directory` (the decomp's
  `CStreaming::LoadCdDirectory(const char*, int)` body from W `Core/FileLoader_overlay.cpp`:2284, plus
  the overrides), `resources_cd_directory_end` (added entries), `resources_cd_read`/`status`/`sync`
  over the reader thread, `resources_request_file` (player.img sizes).
  - *Done differently:* an **after** hook on the inner `LoadCdDirectory` instead of reimplementing its body: once
    the game has registered an archive's entries, the core reads the same directory, finds each overridden
    entry's slot by (archive, position), resizes and unchains it (both links). Same effect, no game logic in the
    core; contracts/embed-resources.md updated with T020.
- [X] T018 [US1] Implement `core/common/resources/reader_thread.cpp/.h`: one thread, a request queue,
  per-channel state the CdStream status/sync answers read; stopped and joined with the core.
- [X] T019 [US1] Implement `resources_open_path` in `core/common/resources/loose_files.cpp/.h` until
  T016 passes.
- [X] T020 [US1] Retail: `core/platform/windows/pc_resources.cpp/.h`: the `archives` hooks
  (`CStreaming::LoadCdDirectory(char const*,int)` instead, `CStreaming::LoadCdDirectory()` after,
  `CdStreamRead(int,void*,unsigned int,unsigned int)` instead, `CdStreamGetStatus(int)` and
  `CdStreamSync(int)` instead, `CStreaming::RequestFile(int,int,int,int,int)` before) and the `loose`
  hooks (`RwStreamOpen` and `CFileMgr::OpenFile(char const*,char const*)` before), all by
  `GTASAMF_SYMBOL` with contracts/embed-resources.md's keys; the PC `resource_backend` over
  `CStreaming::ms_aInfoForModel`, `CStreaming::ms_files`, `CStreaming::ms_streamingBufferSize`
  (layouts from W `Renderer/Streaming.h`:45-104, `Core/Directory.h`:10-16). A kind whose symbols
  don't all resolve is unavailable (research R9), logged in `PACKS`.
  *Done differently*: `LoadCdDirectory(char const*,int)` is an **after** hook (the core reads the directory
  itself and adjusts the registered slots), CdStream reads, status and sync are before hooks that go on to
  the game for anything not the core's; contracts/embed-resources.md "As built".
- [X] T021 [US1] Register the resources session and hooks in the PC core start
  (`core/platform/windows/core_entry.cpp`), after 004's hooks; `cuts.img` reported unavailable.
  *Done*: `cuts.img` (not a streaming archive) is `PACK_PROBLEM problem=unknown-archive`.
- [X] T022 [US1] Build the core on the laptop (amf12, MSVC x86) and run quickstart R1 on retail
  (`C:\gtasa-test\sym3-game`, the 006 setup backed up and restored after as in 007): record in
  `docs/verification/resource-packs.md`, with SC-005's before/after hashes of every file under the
  game folder but `gtasamf/` and `resourcepacks/`.

**Checkpoint**: US1's visual assets work on retail; the MVP.

---

## Phase 4: User Story 2 — Ordering packs (Priority: P1)

**Goal**: the Resource packs page orders and toggles entries; the highest wins.

**Independent Test**: quickstart R2: two packs with different `models/gta3.img/infernus.txd`; the
higher one's shows; reordering in the window and a restart shows the other's; `PACK_CONFLICT`
names the winner.

- [X] T023 [P] [US2] Write `tests/host/test_ui_resource_packs.cpp` (with 005's UI test harness):
  the page lists entries highest first with name, folder, "N files, M overridden", a mod tag; up and
  down buttons reorder; the checkbox toggles; each change calls the session's save and rebuild;
  the empty state text; the kinds line (contracts/window.md).
- [X] T024 [US2] Implement `core/common/ui/ui_resource_packs.cpp/.h` (contracts/window.md) until T023
  passes, and add the page next to Mods in gtasamf's window (`core/common/ui/ui_mods_window.cpp`'s
  tab bar).
- [X] T025 [US2] Run quickstart R2 on retail (order applied at the next start in this phase);
  record it.

---

## Phase 5: User Story 3 — Live changes (Priority: P2)

**Goal**: changes in game apply to textures and models as they reload; once-loaded files wait for
a restart, and the window says so.

**Independent Test**: quickstart R3.

- [X] T026 [P] [US3] Add to `tests/host/test_resources_streaming.cpp`: a live remap switches only
  entries whose status is not-loaded or loaded (never requested or loading, FR-009), restores the
  game's original size from the IMG directory read, fixes on-CD links; a file added live that's
  bigger than the streaming buffer is deferred to the next start and reported.
- [X] T027 [US3] Implement the live remap in `streaming_overrides.cpp`, run from the per-frame hook
  on the main thread when the session's index changed; the session records what applied now and
  what waits (once-loaded loose files: `models/hud.txd`, fonts, particle, generic) for the window
  (contracts/window.md "After a change in game").
- [ ] T028 [US3] Run quickstart R3 on retail; record it.

---

## Phase 6: User Story 1 (audio) — Single sounds and tracks (Priority: P1, FR-002b)

**Goal**: one sound in a bank and one radio track replaced from packs; packs touching different
sounds of a bank combine.

**Independent Test**: quickstart R4.

### Tests

- [X] T029 [P] [US1] Write `tests/host/test_resources_audio.cpp`: WAV (8/16-bit, mono/stereo, any
  rate; `smpl` loop) and Ogg decode; sounds downmixed to 16-bit mono, rates over 65,535 Hz
  rejected (`undecodable`); tracks kept stereo (mono duplicated) and written as WAV into a cache
  folder, cached by (path, size, time) hash, the cache capped with oldest-first removal; the audio
  keys (`Bank_NNN/sound_NNN`, `Track_NNN`, 1-based, pak-relative) mapped to the game's (bank, sound)
  and track IDs from T004's lookup files.

### Implementation

- [X] T030 [US1] Implement `core/common/resources/audio_decode.cpp/.h`, `audio_keys.cpp/.h`,
  `track_cache.cpp/.h` until T029 passes; tracks decoded in the background when the index is built
  (`PACK_CACHE`).
  *Done differently*: keys in `audio_overrides.cpp` (`AudioKeys`), the cache there too (`TrackCache`), only
  on builds that play tracks as WAV (`Kinds::tracks_as_wav`, sa_modern).
- [X] T031 [US1] Implement `resources_sound(bank, sound)` (PCM kept for the session) and
  `resources_track(id)` (cached WAV path) in `core/common/resources/audio_overrides.cpp/.h`, reading
  the snapshot (the stream thread calls `resources_track`).
- [X] T032 [US1] Retail: add the `sounds` hooks
  (`CAEMP3BankLoader::GetSoundBuffer(unsigned short,short,unsigned int*,unsigned short*)`,
  `CAEMP3BankLoader::GetLoopOffset(unsigned short,short)`,
  `CAEBankLoader::UpdateVirtualChannels(tVirtualChannelSettings*,short*,short*)`, all instead; the
  decomp's bodies from W `Audio/AEPCBankLoader.cpp`:301, :326, :402) and the `tracks` hooks
  (`CAETrackLoader::GetDataStream(unsigned int)`, `CAEStreamThread::Service()`,
  `CAETrackLoader::ReadTrackHeader(unsigned int)`, all instead; W `Audio/AEPCTrackLoader.cpp`:145, :192,
  `AEStreamThread.cpp`:193) to `pc_resources.cpp`, the stream objects built with the game's
  `CAEDataStream::CAEDataStream(int,char*,int,int,bool)`, `CAEDataStream::Initialise()`,
  `operator new(unsigned int)`, `operator new[](unsigned int)`.
  *Done differently*: `GetSoundBuffer`/`GetLoopOffset` after, `GetDataStream` before (an Ogg override
  streamed as is); `UpdateVirtualChannels`, `Service`, `ReadTrackHeader` not hooked on retail; WAV tracks
  on retail are `track-format-not-supported` (research R4/R5 "As built").
- [X] T033 [US1] Run quickstart R4 on retail; record it.

---

## Phase 7: User Story 4 — Mods' resources (Priority: P3)

**Goal**: a mod's `resources/` is an entry in the list, active only while the mod runs.

**Independent Test**: quickstart R5.

- [X] T034 [P] [US4] Add to `tests/host/test_resources_packs.cpp` and `test_resources_index.cpp`: a
  mod's `resources/` is an entry `mod:<id>` named after the mod; it drops out of the index when the
  mod is disabled or faults, and comes back when it's enabled.
- [X] T035 [US4] Connect 006's mod manager to the resources session
  (`core/common/mods/mod_manager.cpp`): enable, disable and fault rebuild the index (live, as US3).
  *Done differently*: in `mods_session.cpp` (`resources_follow`, each frame and after a toggle), not
  `mod_manager.cpp`: the manager stays unaware of resources.
- [X] T036 [US4] Run quickstart R5 on retail; record it.

---

## Phase 8: sa_modern

**Goal**: the same packs on sa_modern (FR-013, SC-004).

- [X] T037 Append the game-table entries of contracts/embed-resources.md ("sa_modern's game table")
  to `include/gtasamf/embed.h` (append-only, `struct_size` grows), and implement the embedded
  resource backend over them in `core/common/resources/embed_resource_backend.cpp/.h`; extend
  `tests/embed/` with a harness case driving each core entry through a fake table.
- [ ] T038 In sa_modern (its own branch and PR, after this gtasamf PR merges): call the core at each
  function of contracts/embed-resources.md, naming its retail key and before/instead/after in a
  comment (VIII); fill the new game-table entries in `src/Game/Core/GtasamfGame.cpp`; Linux
  `cdstream_linux.cpp`'s `cd_complete`; Android's `OALBuffer` for sounds and the WAV decoder for
  tracks; a journal entry and the PR evidence (BEFORE/AFTER images in the wiki repo).
- [ ] T039 Run quickstart R1–R5 on sa_modern Linux x86-64 (Xvfb, `ui1/run-007.sh`-style) and Windows
  x64 (when the laptop is free); record them.

---

## Phase 8b: Files by name, and modloader's folder (clarified 2026-12-30)

**Goal**: packs match visual files by name, as the game resolves names across its archives and as
modloader does; modloader's mod folders are entries too (spec Clarifications 2026-12-30, FR-011, FR-016,
research R1 revised and R12). Earlier tasks' example paths (`models/gta3.img/infernus.txd`) still work:
an `.img` folder is just a folder now.

**Independent Test**: quickstart R1 with `cars/infernus.txd`, and R8.

- [X] T045 [US1] `core/common/resources/packs.cpp/.h`: the `Named` kind (`name|<file>`) for visual files
  in any folder; `player.img/` and `cuts.img/` kept apart (`Archive`, `player.img|<file>`); sounds
  `<PAK>/Bank_N/sound_N` and tracks `<PAK>/Track_N` anywhere, the paks from the game's lists, a sound
  without one GENRL's (`pak-assumed-genrl`); `named_key()`. Tests in `test_resources_packs.cpp`.
- [X] T046 [US1] `streaming_overrides.cpp`: a name goes to the slot of the first registered archive that
  has it (`directory_loaded` per archive, `matched_`); added names to the first archive; a name nothing
  streams isn't a problem (a loose file's); `player.img` entries by position; the live remap the same,
  keeping added entries. Test: "a name goes to the first archive that has it".
- [X] T047 [US1] `loose_files.cpp`: a loose open looks up its file name (`name|hud.txd`).
- [X] T048 [US4] modloader's folder: `discover(..., modloader_dir)`, `parse_modloader_ini` (profile,
  priority, IgnoreMods, IncludeMods, IgnoreAllMods, ExcludeAllMods; `_ignore` by default), entries
  `modloader:<folder>` with `not_served`; new ones off when ignored (`merge_list`); the session reads
  `<mods dir>/../modloader` unless `modloader.asi` is installed (`PACKS ... modloader=`); the window's
  "modloader" tag and not-served line. Tests in `test_resources_packs.cpp` and `test_resources_session.cpp`.
- [X] T049 The documents: spec (Clarifications 2026-12-30, FR-011, FR-016, US4 scenarios, edge cases,
  assumptions), contracts/pack-format.md, log-format-delta.md, window.md, data-model.md, research R1, R2,
  R3, R12, plan.md, quickstart R1–R5 and R8, `docs/modding/resource-packs.md`.
- [ ] T050 [US4] Run quickstart R8 on retail (a real modloader mod; then with `modloader.asi`); record it.
- [ ] T051 [US1] Cutscenes: serve `cuts.img/` entries. Needs its own research: `CCutsceneMgr` reads
  `ANIM\\CUTS.IMG`'s directory itself (`ms_pCutsceneDir->ReadDirFile`, W `Animation/CutsceneMgr.cpp`:71)
  and opens the archive with `RwStreamOpen` and `CFileMgr::OpenFile` at an entry's offset
  (`CutsceneMgr_overlay.cpp`:392, 753, 782); until then `unknown-archive`.

---

## Phase 8c: Archives in packs and loader lines, for RoSA (clarified 2026-12-30)

**Goal**: RoSA Evolved works from `modloader/` (spec Clarifications 2026-12-30, FR-002a's exception,
FR-017, research R13).

**Independent Test**: quickstart R8 with RoSA.

- [X] T052 [US1] `packs.cpp/.h`: `.img` files read as containers (`read_img_directory`; entries `Named`,
  `player.img`'s `Archive`, `offset` and `in_archive`; `archive-unreadable`); loader lines from `.txt` files
  (`IMG`, `IDE`); the `Ide` kind for named `.ide` files; precedence inside an entry (loose, `gta3.img`,
  `gta_int.img`, `IMG` order, rest) with `archive_shadowed` counted. Tests: "packs: .img archives in a pack,
  loader lines, IDE files...".
- [X] T053 [US1] `streaming_overrides.cpp`: records, jobs and remap carry the offset; the reader seeks. Test:
  "an entry of an archive in a pack is read from inside it". Loose opens skip archive entries.
- [X] T054 [US1] The `ide` kind: `session::directories_begin()` loads the enabled entries' IDE files once,
  lowest priority first (`PACK_IDE`); retail calls `CFileLoader::LoadObjectTypes(char const*)` from the outer
  `LoadCdDirectory()` detour; sa_modern's table gains `load_ide` and the entry
  `gtasamf_embed_cd_directories_begin()` (append-only). Tests: the session's IDE case, the embed harness.
- [X] T055 [US1] Retail: the loose kind hooks the game's `fopen` (`008232d8`): `CFileMgr::OpenFile` is a tail
  jump (`E9`), refused by the registry (first retail run, 2026-12-30); `loose_key` made lexical (no
  file-system call per open).
- [X] T056 An opt-in host test over a real modloader folder (`GTASAMF_REAL_MODLOADER_DIR`); RoSA measured
  (research R13).
- [X] T057 [US1] Quickstart R8 on retail with RoSA (`C:\gtasa-test\rosa1-game`, without modloader); record
  before/after screenshots and the game files' hashes.
  *Done differently*: verified on sa_modern Windows x64 (`docs/verification/resource-packs.md`). On retail
  the game stays black after loading (RoSA needs limit adjusters there); the core's side works.

---

## Phase 9: Polish & Cross-Cutting

- [ ] T040 [P] Quickstart R6 (SC-003): 10 packs, 10,000 generated files: start time and average
  frame time against none on retail; record.
- [ ] T041 [P] Quickstart R7 (FR-013): a test core with one symbol per kind left out; that kind is
  unavailable in `PACKS` and the window, the others work; record.
- [X] T042 [P] Write `docs/modding/resource-packs.md` for pack authors (contracts/pack-format.md in
  their words, with examples for a car texture, a HUD texture, a sound and a radio track).
- [X] T043 [P] Update `docs/support-matrix.md` (a resource packs column per kind) and the README.
- [ ] T044 Run every preset's build and tests and push; CI green on the PR; open the gtasamf PR (body
  ending with the Claude Code line and the session URL); after it merges, the sa_modern PR (T038).

---

## Dependencies & Execution Order

- **Phase 1**: T001 first (needs gtasamf#17 merged); T002–T004 in parallel after.
- **Phase 2** after Phase 1: T005→T006, T007→T008, T009→T010, T011→T012 (pairs in parallel); T013 any
  time; T014 after T006, T008, T010.
- **US1 visual (Phase 3)** after Phase 2. **US2** needs T014 and US1's hooks to be seen in game.
  **US3** needs US1's streaming overrides and US2's page. **US1 audio (Phase 6)** needs only Phase 2
  (independent of US2/US3; can run alongside). **US4** needs Phase 2 and 006's mod manager.
- **sa_modern (Phase 8)** after the retail stories it mirrors. **Polish** last; T044 at the end.

### Parallel opportunities

T002–T004; the four test/implementation pairs of Phase 2; T015 with T016; T023 with US3's T026;
the whole of Phase 6 alongside Phases 4–5; T040–T043.

## Parallel Example: Phase 2

```text
T005 packs tests | T007 list tests | T009 index tests | T011 IMG tests   (then each one's implementation)
T013 backend interface ; T014 session and logs
```

## Implementation Strategy

1. **MVP**: Phases 1–3: a texture pack shows on retail (US1 visual). Validate quickstart R1.
2. US2 (the page and the order), then US3 (live).
3. Audio (Phase 6), possibly alongside 2.
4. US4, then sa_modern, then polish and the PRs.
