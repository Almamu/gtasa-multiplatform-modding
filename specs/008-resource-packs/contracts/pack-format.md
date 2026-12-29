# Contract: A Resource Pack

A pack is a folder in `resourcepacks/`, next to `mods/`:

- retail: `<game dir>\resourcepacks\<pack>\`
- sa_modern: `<user dir>/resourcepacks/<pack>/`

A mod's assets are the same layout in `mods/<id>/files/`.

## What's in it

```text
<pack>/
├── pack.ini                          optional
├── <anything>/infernus.txd           visual assets: matched by file name, any folder
├── hud.txd
├── peds.col
├── audio/sfx/GENRL/Bank_003/sound_012.wav     one sound
└── audio/streams/CH/Track_004.ogg             one radio track
```

**Visual assets** (`.dff .txd .col .ifp`): a file replaces the game's entry or loose file of the same
name, whatever folder it's in, matched without regard to case. A name no archive or loose file has
is **added** (found when the game asks for it). Names: at most 23 characters, at most 20 before the
dot.

**Sounds**: `audio/sfx/<PAK>/Bank_NNN/sound_NNN.(wav|ogg)`; `<PAK>` is a sound pak's file name in the
game's `audio/SFX` (`GENRL`, `SCRIPT`, `SPC_EA`...), `Bank_NNN` the bank's number within that pak and
`sound_NNN` the sound's within the bank, both from 1, three digits. Decoded to 16-bit mono (stereo is
mixed down); any rate up to 65,535 Hz; a WAV `smpl` chunk's first loop sets the loop start, else
the original sound's looping is kept.

**Tracks**: `audio/streams/<PAK>/Track_NNN.(ogg|wav)`; `<PAK>` is a stream pak's file name in
`audio/streams` (`CH`, `CR`, `AA`, `CUTSCENE`...), `Track_NNN` the track's number in that pak from
1. Stereo (mono is duplicated); any rate. A replaced track has no beat data (the dance and lowrider
games don't score it).

**Ignored**: everything else. Data files (`.dat .ide .ipl .cfg .zon .scm .rrr`...) are logged as not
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
