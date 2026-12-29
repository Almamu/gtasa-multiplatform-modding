# Data Model: Resource Packs

## Entry (a pack, or a mod's files)

| Field | Rules |
|---|---|
| id | the folder name (packs) or `mod:<mod id>` (mods' files); unique |
| kind | `pack` or `mod` |
| folder | `resourcepacks/<folder>` or `mods/<id>/resources` |
| name, author, version, description | from `pack.ini` (packs) or the mod's `mod.ini`; name defaults to the folder name |
| enabled | saved; a mod's entry is in effect only while its mod is enabled and running |
| position | its place in the priority list (0 = highest) |
| files | the asset files it supplies (below), found when the index is built |

**New entries** are enabled and appended at the bottom, several at once in folder-name order
(FR-007). An entry whose folder is gone is dropped from the list at the next start (its saved line
removed).

## Asset file

| Field | Rules |
|---|---|
| key | an archive entry: (archive path, entry name), both lower-cased (`models/gta3.img`, `infernus.txd`), the name at most 23 characters with at most 20 before the dot (the game's limit); a loose file: its lower-cased path under the game folder (`models/hud.txd`); a sound: (bank, sound); a track: track ID. Visual extensions: `.dff .txd .col .ifp` |
| path | its file in the entry's folder |
| size | bytes (archive entries are served in whole 2048-byte sectors) |
| kind | `archive` (the name is an archive entry), `loose` (a loose game file), `added` (neither: new), `sound`, `track` |

Rules: two files in one entry with the same key (paths differing only in case) → the entry is
reported, and the first in path order (byte-wise) is used. A file under no game archive or folder is
reported and ignored. Files with other extensions are ignored, data
files logged as not supported (FR-002a). Names too long for the game are reported and ignored.

## Priority list

The ordered entries with their on/off state; saved in `gtasamf/resourcepacks.ini` on each change:

```ini
[order]
1 = hd-world-textures, on
2 = mod:achievements, on
3 = car-pack, off
```

## Index (snapshot)

Immutable, rebuilt on a change and swapped in atomically:

- `visual[key]` → (entry, file) of the highest enabled entry with that archive entry or loose path;
- `sounds[(bank, sound)]`, `tracks[track]` → (entry, file);
- `conflicts`: per key with more than one enabled entry, the winner and the others;
- per entry: how many of its files are in use and which are overridden (the window, FR-006).

## Streaming override (retail and sa_modern, through the backend)

Per archive entry the core overrides: the streaming slot, its archive and position (unchanged),
the game's original size from the core's read of the IMG directories, and the pack file it's served
from (the entry's size set to that file's, unchained). Added entries: a position past their
archive's end, unique per added file. State: `original` / `overridden`; a slot is only switched while the game's status for it is
not-loaded or loaded (never requested or loading).

## Audio override

A sound: decoded 16-bit mono PCM, rate, loop start, length; kept for the session once built. A
track: its cached WAV's path (`gtasamf/cache/audio/<hash>.wav`, the hash of the source file's path,
size and time), stereo 16-bit.
