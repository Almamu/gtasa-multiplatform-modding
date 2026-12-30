# Verification: resource packs (spec 008)

The quickstart scenarios of `specs/008-resource-packs/quickstart.md`, branch `008-resource-packs`.

## Host tests (2026-12-29, Linux x86-64)

`ctest --preset host` passes, as does `ctest --preset embed-linux-x86_64` (27 of 27). The resource
cases, 21 cases with 95 assertions, cover:

- packs: discovery, `pack.ini`, classification and problems (`duplicate`, `name-too-long`,
  `data-file-not-supported`, unknown files), normalised paths
- the priority list: the saved order, new entries at the bottom, vanished entries dropped
- the index: the highest enabled entry wins, conflicts and counts. 10,000 files index in 6.7 ms,
  and readers never see a torn index.
- IMG directories: VER2 entries, with damaged directories rejected
- streaming, against a fake streaming table:
  - an overridden entry keeps its place, grows, leaves its chain and is read from the pack
  - status while reading, and a missing file fails once
  - the buffer grows for a big file
  - player.img by position; added entries go past the archive's end
  - the live remap touches only slots that aren't loading
- loose files: a visual path under the game folder, read-only
- audio: the WAV forms and the `smpl` loop; a real Ogg Vorbis file (`tests/host/data/audio/tone.ogg`);
  the lookup-file keys; a pack's sound served; a track cached as WAV; the loop given to the game
- the session: `PACKS`, `PACK_FOUND`, `PACK_PROBLEM`, `PACK_ORDER`, `PACK_CONFLICT`, `PACK_AUDIO`; the
  saved order; a mod's entry following the mod; a WAV track on an Ogg-only build reported
- the Resource packs page: rows, reordering, the toggle

**2026-12-30: files by name, and modloader's folder** (spec Clarifications 2026-12-30). Packs classify
visual files by name (`player.img/` and `cuts.img/` kept apart), audio by its last folders anywhere. A
name goes to the first registered archive that has it, which the test "a name goes to the first archive
that has it" checks against two archives with the same name. Loose opens match by file name. Also
covered: modloader's folder, `modloader.ini` (profile, priority, ignores, `_ignore`) and the skip when
`modloader.asi` is installed. `ctest --preset host` and `ctest --preset embed-linux-x86_64` pass.

## Retail PC 1.0 build (2026-12-29)

The core builds with MSVC x86 on the Windows 11 laptop (`C:\gtasa-test\amf12`), including
`pc_resources.cpp`, and its host tests pass (19 of 19).

## R8 with RoSA Evolved (2026-12-30)

RoSA Evolved "October" (MixMods), its `modloader/` folder as shipped (about 14 GB; two mods), with
modloader itself not installed.

**sa_modern, Windows x64** (branch `gtasamf-008` at `8f2246a2f`, gtasamf `93154dc`; built with
`tools/windows.py` on the Windows 11 laptop). The game folder holds the 1.0 data and the `modloader/`
folder (`C:\gtasa-test\res1-game`). OpenAL Soft's null backend was used because the laptop had no audio
device. Each run starts a new game and skips the intro.
- Log: `PACKS ... found=2 kinds=archives,loose,ide unavailable="sounds:not-called,tracks:not-called"
  modloader=used`. `PACK_FOUND` has 543 files for Proper Player Retex and 19,210 for RoSA Project Evolved
  (`archives=9 archive_shadowed=113 not_served=18`). `PACK_IDE ... file="txdp.ide" loaded=1` and
  `PACK_ARCHIVES: overridden=18817 added=33`. No read failures.
- In game: the Grove Street alley in RoSA's textures (the walls' wooden fences, the stone, the ground and
  the trees), against the same spot without it: BEFORE / AFTER in the PR.
- The game's files were unchanged: the SHA-256 of `models\gta3.img`, `gta_int.img`, `player.img`,
  `data\gta.dat` and `models\generic\vehicle.txd` matched the copy's before the runs.

**sa_modern, Linux x86-64** (Xvfb, llvmpipe): the same logs (`overridden=18500 added=33`, from this
machine's game data), and the game reaches play. The first runs found two problems, both fixed:
- **CdStream calls missing on Linux.** The Linux and macOS port has a CdStream of its own
  (`cdstream_linux.cpp`), which had no gtasamf calls yet. The game read an added entry from past
  `gta3.img`'s end and gave up after 8 tries.
- **`player.img` registered late.** The archive is registered in `CClothes::Init`, after the
  directories are read.

One run crashed at shutdown, in RenderWare freeing a clump's animation hierarchy after the close; the
next exited cleanly. Not yet investigated.

**Retail PC 1.0** (`C:\gtasa-test\rosa1-game`): the core starts and serves the packs (`overridden=18817`,
`PACK_IDE loaded=1`). The game stays on a black screen after loading, also with 1 GB of streaming memory
in `stream.ini`. RoSA needs limit adjusters on retail (its readme). sa_modern lifts those limits, so
RoSA is verified there. The retail runs also found three problems, fixed in this branch:
- a file name outside the ANSI code page stopped the core;
- `CFileMgr::OpenFile` is a tail jump, so the loose kind hooks `fopen`;
- `player.img` was registered too late to be matched.

## R1, R2, R4, R5 on retail PC 1.0 (2026-12-30)

Retail PC 1.0 (`C:\gtasa-test\r08-game`, the compact exe with the ASI loader), core from `main` after
gtasamf#18 plus the `PACK_SERVED` lines for archive entries, sounds and tracks. Each run starts a new
game, skips the intro and takes a screenshot in the alley where the BMX is. The test packs use only the
game's own files:
- `a-swap`: `vehicles/bmx.txd` is the game's `infernus.txd`, so the BMX's textures are missing;
  `hud/hud.txd` is the game's `particle.txd`, so the HUD's are.
- `b-originals`: the game's own `bmx.txd` and `hud.txd`.
- `c-tones`: 3,020 short tones as `audio/sfx/GENRL/Bank_N/sound_N.wav` and `FEET/...`.

- **R1** (`a-swap` alone): the HUD's weapon icon is white, the radar is a black square and the BMX is
  untextured. `PACK_SERVED key="models/hud.txd" kind=loose` and `key="name|bmx.txd" kind=archive`.
- **R2** (both packs): with `a-swap` above `b-originals` (the order new packs take, folder order), the
  swapped files show (`PACK_CONFLICT key="name|hud.txd" winner=a-swap`). With the order saved the other
  way in `gtasamf\resourcepacks.ini`, the originals show and `winner=b-originals`. The order applies
  from the next start: the window's live change is R3.
- **R4** (`c-tones`): the game takes pack sounds as it plays them, among them `PACK_SERVED
  key="sfx|genrl|53|9" kind=sound`, `sfx|genrl|54|8`, `sfx|genrl|12|1`, `sfx|genrl|33|3`, and the
  footsteps `sfx|feet|1|2`, `1|5`, `1|6`, `1|7`. No problems were logged. The laptop had no audio
  device, so they were handed over but not heard. Tracks weren't covered by this run.
- **R5** (`a-swap`'s files in the C conformance mod's `resources/`, no packs):
  - mod enabled: the entry `mod:conformance-c` is listed (`enabled=1`) and both files are served;
  - mod disabled in `gtasamf\mods.ini`: the entry is listed `enabled=0`, the order is empty and nothing
    is served.
- **Game files unchanged.** The SHA-256 of `models\gta3.img`, `gta_int.img`, `player.img`,
  `data\gta.dat` and `models\hud.txd` were the same before and after all the runs.
- **A first R1 attempt with RoSA's Ganton dictionaries showed nothing in the alley.** The game read all
  11 from the pack (`PACK_SERVED`), so they don't texture that spot. Hence the swapped files, which are
  always in view.

## Pending

- **Retail:**
  - R3, the window's live change (T028). Clicks don't reach the retail game, so it's a manual run.
  - Tracks.
  - R8's case with `modloader.asi` installed (T050).
- **On hold:** R6 (scale, T040), held at the user's request while this machine is busy.
- **Not started:** R7 (a kind left out, T041).
- **sa_modern:** sounds and tracks aren't called yet.
