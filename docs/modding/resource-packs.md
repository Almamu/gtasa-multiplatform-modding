# Making a resource pack

A resource pack replaces or adds the game's models, textures, sounds and radio tracks. You don't
write code, and the game's files stay as they are: gtasamf reads your files while the game runs.
Several packs can be installed together. Players put them in an order, and where two packs have the
same file, the higher one's is used.

(The exact rules are in [the pack format contract](../../specs/008-resource-packs/contracts/pack-format.md).)

## Where packs go

```text
<game dir>\resourcepacks\<your pack>\        retail PC (next to mods\)
<user dir>/resourcepacks/<your pack>/        sa_modern
```

A mod can carry assets as well, in `mods/<id>/resources/`, with the same layout as a pack. They
count only while the mod is enabled and running, and the mod shows in the same list as the packs.

## The layout: mirror the game's folders

Copy a file's path from the game folder. **An archive (`.img`) becomes a folder with the same name**,
and the files you put in it replace or add that archive's entries.

```text
My Pack/
├── pack.ini                                  optional: name, author, version, description
├── models/gta3.img/infernus.txd              inside models\gta3.img
├── models/hud.txd                            the loose models\hud.txd
├── audio/sfx/GENRL/Bank_003/sound_012.wav    one sound
└── audio/streams/CH/Track_004.ogg            one radio track
```

Folder and file names can be in any case.

### A car's texture

The Infernus's textures are `infernus.txd` inside `models\gta3.img`. Edit them with your usual TXD
tool, then save the result as:

```text
resourcepacks/Shiny Infernus/models/gta3.img/infernus.txd
```

A model works the same way (`models/gta3.img/infernus.dff`). A `.txd` or `.dff` with a name the
archive doesn't have is **added** to it, and the game finds it when something asks for that name.
Entry names are at most 23 characters, with at most 20 before the dot. Other archives work too,
`models/gta_int.img/...` and `models/player.img/...` (clothes) included. `anim/cuts.img` (cutscenes)
isn't supported yet, and its files are listed in the log as `unknown-archive`.

### A HUD texture

Loose files keep their own path:

```text
resourcepacks/Clean HUD/models/hud.txd
```

The HUD, the fonts and the particle textures load once, when the game starts. If you change the
order while a game is running, the window says that these changes apply at the next start.

### A sound

Sounds live in the game's `audio\SFX` paks (`GENRL`, `SCRIPT`, `SPC_EA`, ...). Each pak holds
numbered banks, and each bank holds numbered sounds. Your file names one sound, counting from 1 with
three digits:

```text
resourcepacks/Loud Horns/audio/sfx/GENRL/Bank_003/sound_012.wav
```

The file can be a WAV (8- or 16-bit, mono or stereo) or an Ogg Vorbis file, at any rate up to
65,535 Hz. Stereo is mixed down to mono, as the game's own sounds are. If your WAV has a loop point
(a `smpl` chunk), the sound loops from there. Otherwise a sound the game loops loops from the start.
Tools that unpack the game's audio use the same `Bank_NNN/sound_NNN` numbering.

### A radio track

Tracks live in the game's `audio\streams` paks (`CH`, `CR`, `AA`, ...), numbered from 1:

```text
resourcepacks/My Radio/audio/streams/CH/Track_004.ogg
```

On retail PC, a track must be **Ogg Vorbis**. A WAV track is reported in the log and the game's own
track plays. sa_modern takes both. A replaced track keeps the original's beat data, which the dance
and lowrider minigames score by.

### What isn't read

Data files (`.dat`, `.ide`, `.ipl`, `.cfg`, `.scm`, ...) aren't supported yet. The log lists them,
and the game uses its own. Files that don't match a game path are listed as unknown.

## `pack.ini`

```ini
[pack]
name = Shiny Infernus
author = you
version = 1.0
description = A chrome Infernus.
```

Every key is optional. Without the file, the pack is named after its folder.

## Trying it

Start the game, press **F10**, open **Mods** and then the **Resource packs** tab. Your pack is
there: on, at the bottom of the list. Use the arrows to move it up or down. The tab shows how many of
your files are in use, which ones a pack above yours overrides, and any problems with your files.
The session log (`gtasamf\logs\session.log`) has the same information on its `PACK_` lines.
