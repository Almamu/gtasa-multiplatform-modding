# Contract: A Resource Pack

A pack is a folder in `resourcepacks/`, next to `mods/`:

- retail: `<game dir>\resourcepacks\<pack>\`
- sa_modern: `<user dir>/resourcepacks/<pack>/`

A mod's assets are the same layout in `mods/<id>/resources/`, and each mod folder in `modloader/`
(next to `mods/`) is read the same way (below).

## What's in it

Folders are the author's choice: gtasamf matches files **by name**, as the game resolves its archives'
names and as modloader does. Folders matter only for the two archives the game keeps apart and for
audio.

```text
<pack>/
├── pack.ini                             optional
├── cars/infernus.txd                    the Infernus's textures, wherever the game streams them from
├── cars/infernus.dff                    its model
├── models/gta3.img/bmx.txd              the same: an .img folder is just a folder
├── hud.txd                              the loose models/hud.txd
├── player.img/coach.dff                 clothes: player.img's coach.dff
├── audio/sfx/GENRL/Bank_003/sound_012.wav     one sound
├── My Sounds/SCRIPT/Bank_7/sound_1.ogg         one sound (any folders above the pak)
└── radio/CH/Track_004.ogg                      one radio track
```

**Visual assets** (`.dff .txd .col .ifp`), **by name**: the game keeps one name lookup across the
archives it registers (`gta3.img`, `gta_int.img`, gta.dat's IMG lines), the first archive to register
a name keeping it. A pack's `infernus.txd`, in any folder, replaces the entry the game streams that
name from. A name no archive has is **added** (to `gta3.img`, past its end) when the game's data names
it (a model or texture dictionary); one nothing streams may be a loose file's. The same name serves
**loose files** too: a pack's `hud.txd` replaces `models/hud.txd` when the game opens it (the HUD,
fonts, menus, particles, loose collisions, `anim/ped.ifp`). Names match without regard to case.

**Kept apart** (a folder named like the archive, anywhere in the pack):
- `player.img/` (or `player_img/`): clothes. The game reads them by position from their own directory,
  so only entries `player.img` has are replaced (new clothes need data files: `added-unused`). Names: at
  most 23 characters, at most 20 before the dot.
- `cuts.img/`: cutscenes. Recognised, not served yet (`unknown-archive`): the cutscene manager reads
  `anim/cuts.img` on its own.

**Sounds**: `<PAK>/Bank_N/sound_N.(wav|ogg)`, the last three folders' names wherever they are (modloader's
pattern). `<PAK>` is a sound pak's name in the game's `audio/SFX` (`FEET`, `GENRL`, `PAIN_A`, `SCRIPT`,
`SPC_EA`, `SPC_FA`, `SPC_GA`, `SPC_NA`, `SPC_PA`); without one, the sound is GENRL's, reported
`pak-assumed-genrl`. `Bank_N` is the bank's number within that pak and `sound_N` the sound's within the
bank, both from 1, with or without leading zeros. Decoded to 16-bit mono (stereo is mixed down); any
rate up to 65,535 Hz; a WAV `smpl` chunk's first loop sets the loop start, else the original sound's
looping is kept.

**Tracks**: `<PAK>/Track_N.(ogg|wav)`, the last folder's name a stream pak's in `audio/streams` (`AA`,
`ADVERTS`, `AMBIENCE`, `BEATS`, `CH`, `CO`, `CR`, `CUTSCENE`, `DS`, `HC`, `MH`, `MR`, `NJ`, `RE`, `RG`,
`TK`); `Track_N` the track's number in that pak from 1. Stereo (mono is duplicated); any rate. On retail
PC a track must be Ogg Vorbis (a WAV track is reported `track-format-not-supported` and the game's
plays); both work on sa_modern. A replaced track keeps the original's beat data (the dance and lowrider
games score it by the original's beats).

**Archives in a pack** (`.img`, VER2): read as containers. Each visual entry is served by name, as a
loose file of that name would be, from inside the archive; the entries of a `player.img` are clothes
(kept apart, as above). A loose file can't be opened from inside an archive, so an archive's `hud.txd`
doesn't serve `models/hud.txd`. An archive that can't be read is reported `archive-unreadable`.

**Loader lines** (modloader's convention, in any `.txt` file of the entry, one per line):
- `IMG <path>`: the archive with that file name ranks among the entry's archives in the lines' order.
- `IDE <path>`: the `.ide` file with that file name is read by the game's own IDE loader as an
  additional IDE file, before the game reads its archives' directories (RoSA's `txdp.ide` of texture
  parents). Lowest-priority entries load first, so a higher entry's definitions are the ones that stay.
  An `.ide` no line names is a data file (not supported). IDE files are read once, at start.

**Which file wins inside one entry**: a loose file over an archive's entry; then the archives in the
order the game registers its own (`gta3.img`, then `gta_int.img`), then the `IMG` lines' order, then
the rest; within each, byte-wise path order. Two loose files with one name (`a/infernus.txd` and
`b/Infernus.TXD`) are reported `duplicate`; an archive entry another file wins over is only counted
(`archive_shadowed`), as big archive packs have many.

**Ignored**: everything else (reported `unknown-file`). `.txt` files aren't reported (readmes, loader
lines). Data files are served since spec 009 ([data-files.md](../../009-data-files/contracts/data-files.md)); the
ones it leaves out (`.scm .rrr .gxt`, `nodes*.dat`) are logged as not supported yet.

## modloader's folder

Each folder in `modloader/` (next to `mods/`: the game folder on retail) is an entry `modloader:<folder>`,
read by the rules above, so modloader mods work as they are.

- Folders starting with `.` (`.data`, `.profiles`: modloader's own) and files right in `modloader/` aren't
  mods.
- The first time a mod is listed, the list takes modloader.ini's order: the active profile's
  `[Profiles.<name>.Priority]` (1–100, 50 by default, highest first), and the mod is off if priority 0,
  `[...IgnoreMods]` (wildcards; `_ignore` without a modloader.ini), `IgnoreAllMods`, or `ExcludeAllMods`
  without `[...IncludeMods]` says so. After that the player's order is kept, as for packs.
- What gtasamf doesn't serve (scripts, data files, plugins, readmes) is counted (`not_served`), not
  reported one by one.
- **modloader installed** (`modloader.asi` in the game folder or `scripts/`): gtasamf leaves `modloader/`
  to it (`PACKS ... modloader=skipped-modloader-installed`), so no file is loaded twice.

## `pack.ini` (optional)

```ini
[pack]
name = HD World Textures
author = someone
version = 1.2
description = Higher-resolution road and building textures.
```

UTF-8; the same limits as 006's `mod.ini` (name ≤ 64, author ≤ 256, description ≤ 1024 bytes).
Without it the pack's name is its folder's.

## Priority

The window's list decides: for a name or a sound/track several enabled entries have, the highest
wins. A new pack is enabled and goes to the bottom.
