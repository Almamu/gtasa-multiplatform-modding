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

Mods made for **modloader** work too, as they are: each folder in `modloader/` (next to `mods/`) is
an entry in the same list (see [modloader mods](#modloader-mods)).

## The layout: files go by name

Put your files in whatever folders you like. gtasamf matches a model or texture **by its file name**,
the same way the game finds them: `infernus.txd` anywhere in your pack replaces the Infernus's
textures, and `hud.txd` anywhere replaces the HUD texture.

```text
My Pack/
├── pack.ini                                  optional: name, author, version, description
├── cars/infernus.txd                         the Infernus's textures
├── cars/infernus.dff                         its model
├── hud.txd                                   the HUD texture
├── player.img/coach.dff                      clothes go in a player.img folder
├── audio/sfx/GENRL/Bank_003/sound_012.wav    one sound
└── radio/CH/Track_004.ogg                    one radio track
```

Folder and file names can be in any case. Don't put two files with the same name in one pack: only
the first (in path order) is used, and the log lists the other as a `duplicate`.

### A car's texture

The Infernus's textures are `infernus.txd` inside `models\gta3.img`. Edit them with your usual TXD
tool, then put the result anywhere in your pack:

```text
resourcepacks/Shiny Infernus/infernus.txd
```

A model works the same way (`infernus.dff`), as do collisions (`.col`) and animations (`.ifp`). If
the game has two files with that name in different archives, it uses the first one, and so does your
pack. A `.txd` or `.dff` with a name no archive has is **added**, and the game finds it when its data
asks for that name. A folder named like an archive (`models/gta3.img/`) is fine but makes no
difference.

**Clothes** are the exception: the game keeps `player.img` apart from its other archives, so clothes
go in a folder named `player.img` (`player.img/coach.dff`). They can only replace clothes the game
has. **Cutscenes** (`cuts.img/`) aren't supported yet, and the log lists their files as
`unknown-archive`.

### A HUD texture

Loose game files go by name too:

```text
resourcepacks/Clean HUD/hud.txd
```

The HUD, the fonts and the particle textures load once, when the game starts. If you change the
order while a game is running, the window says that these changes apply at the next start.

### A sound

Sounds live in the game's `audio\SFX` paks (`GENRL`, `SCRIPT`, `SPC_EA`, ...). Each pak holds
numbered banks, and each bank holds numbered sounds. Your file names one sound with its last three
folders, counting from 1:

```text
resourcepacks/Loud Horns/audio/sfx/GENRL/Bank_003/sound_012.wav
resourcepacks/Loud Horns/SCRIPT/Bank_7/sound_1.ogg
```

The folders above the pak's don't matter, and the numbers can have leading zeros or not. A sound
whose folder above `Bank_N` isn't a pak's name is taken as GENRL's, and the log warns about it
(`pak-assumed-genrl`). That's modloader's rule too, so its sound mods work.

The file can be a WAV (8- or 16-bit, mono or stereo) or an Ogg Vorbis file, at any rate up to
65,535 Hz. Stereo is mixed down to mono, as the game's own sounds are. If your WAV has a loop point
(a `smpl` chunk), the sound loops from there. Otherwise a sound the game loops loops from the start.
Tools that unpack the game's audio use the same `Bank_NNN/sound_NNN` numbering.

### A radio track

Tracks live in the game's `audio\streams` paks (`CH`, `CR`, `AA`, ...), numbered from 1. Put the
track in a folder named like its pak:

```text
resourcepacks/My Radio/CH/Track_004.ogg
```

On retail PC, a track must be **Ogg Vorbis**. A WAV track is reported in the log and the game's own
track plays. sa_modern takes both. A replaced track keeps the original's beat data, which the dance
and lowrider minigames score by.

### Archives (`.img`) in your pack

You can also ship your files inside `.img` archives, as big texture packs do. gtasamf reads the
archive's entries by name, the same as loose files. Your loose files win over your archives' entries.
Among your archives, one named `gta3.img` comes first, then `gta_int.img`, then the others. An archive
named `player.img` holds clothes. No game file is replaced: the game's own archives stay as they are.

A `.txt` file in your pack can order your archives and add an IDE file, with modloader's lines:

```text
IMG DATA/MAPS/my_textures.img
IDE DATA/MAPS/txdp.ide
```

Only the file names matter, so `my_textures.img` and `txdp.ide` can sit anywhere in your pack. `IMG`
lines put your archives in that order, after `gta3.img` and `gta_int.img`. An `IDE` line makes the game
read that IDE file as one of its own, at start, before it reads its archives. Texture packs use this for
their texture-parent (`txdp`) lists. An `IPL DATA/MAPS/myplace.ipl` line does the same for an IPL file,
read after the game's.

### Data files

Your pack can also change the game's data files: `gta.dat`, `.ide` and `.ipl` files, `handling.cfg`,
`carcols.dat`, `object.dat`, `timecyc.dat` and the others in `data/`. They're matched by file name, like
everything else, and read when the game starts: a change applies at the next start.

- **Ship a whole copy** of each data file you change, as you would for modloader, not only the lines you
  changed. A `handling.cfg` with one car in it would leave the game with one car's handling.
- **One pack with a file**: your copy is used whole.
- **Two or more packs with the same file**:
  - `.ide`, `handling.cfg`, `carcols.dat` and `object.dat` are merged as modloader merges them. Each pack's
    changes to different records (objects, vehicles, cars) apply, and for the same record the higher pack
    wins.
  - A record your copy leaves out is removed.
  - The rest (`gta.dat`, `.ipl`, `timecyc.dat`...) come whole from the highest pack.
- **A new `.ide` or `.ipl`** (one the game hasn't got) is read only if your `gta.dat` or an `IDE`/`IPL` line
  names it.
- **A binary `.ipl`** named like one inside the game's archives (`lae_stream0.ipl`) replaces it, as models do.

A pack can replace the whole map this way: its own `gta.dat`, the IDE and IPL files it names, and the
archives' entries. Packs above it still win by name.

### What isn't read

Scripts (`main.scm`), paths (`nodes*.dat`), recordings (`.rrr`), text (`.gxt`) and cutscenes aren't served
yet. The log lists them, and the game uses its own. Other files are listed as unknown, except `.txt`
files.

## modloader mods

Each folder in `modloader/` is listed as a modloader mod and read with the rules above. The first
time gtasamf sees it, it takes the order from `modloader.ini` (higher priority first). It starts off
if `modloader.ini` ignores it, or if its folder is named `_ignore`. After that, the order you set in
the window is kept. gtasamf serves models, textures, collisions, animations, sounds and data files. The
window shows how many of a mod's other files (scripts, plugins, readmes...) aren't used.

If modloader itself is installed (`modloader.asi`), gtasamf leaves the `modloader/` folder to it, so
nothing is loaded twice. The log says so on its `PACKS` line.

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
