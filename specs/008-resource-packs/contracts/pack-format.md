# Contract: A Resource Pack

A pack is a folder in `resourcepacks/`, next to `mods/`:

- retail: `<game dir>\resourcepacks\<pack>\`
- sa_modern: `<user dir>/resourcepacks/<pack>/`

A mod's assets are the same layout in `mods/<id>/resources/`.

## What's in it

```text
<pack>/
├── pack.ini                          optional
├── models/gta3.img/infernus.txd      an entry of models/gta3.img (replaced, or added)
├── models/gta_int.img/kitchen.dff    an entry of models/gta_int.img
├── models/hud.txd                     the loose models/hud.txd
├── models/coll/peds.col              the loose models/coll/peds.col
├── audio/sfx/GENRL/Bank_003/sound_012.wav     one sound
└── audio/streams/CH/Track_004.ogg             one radio track
```

**Visual assets** (`.dff .txd .col .ifp`): the pack mirrors the game's folders, and **an archive is a
folder named like it**. `models/gta3.img/infernus.txd` replaces `infernus.txd` inside
`models/gta3.img`; a name that archive hasn't got is **added** to it (found when the game asks for
it). `models/hud.txd` replaces the loose file at that path. Folders and names match without regard
to case. Entry names: at most 23 characters, at most 20 before the dot. Archives: any the game
registers (gta.dat's IMG lines, `gta3.img`, `gta_int.img`, `player.img`); `anim/cuts.img` isn't
supported yet.

**Sounds**: `audio/sfx/<PAK>/Bank_NNN/sound_NNN.(wav|ogg)`; `<PAK>` is a sound pak's file name in the
game's `audio/SFX` (`GENRL`, `SCRIPT`, `SPC_EA`...), `Bank_NNN` the bank's number within that pak and
`sound_NNN` the sound's within the bank, both from 1, three digits. Decoded to 16-bit mono (stereo is
mixed down); any rate up to 65,535 Hz; a WAV `smpl` chunk's first loop sets the loop start, else
the original sound's looping is kept.

**Tracks**: `audio/streams/<PAK>/Track_NNN.(ogg|wav)`; `<PAK>` is a stream pak's file name in
`audio/streams` (`CH`, `CR`, `AA`, `CUTSCENE`...), `Track_NNN` the track's number in that pak from
1. Stereo (mono is duplicated); any rate. On retail PC a track must be Ogg Vorbis (a WAV track is
reported `track-format-not-supported` and the game's plays); both work on sa_modern. A replaced track
keeps the original's beat data (the dance and lowrider games score it by the original's beats).

**Ignored**: everything else, and files under no game archive or folder (reported). Data files (`.dat .ide .ipl .cfg .zon .scm .rrr`...) are logged as not
supported yet.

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
