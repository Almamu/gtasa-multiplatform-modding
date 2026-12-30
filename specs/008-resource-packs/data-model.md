# Data Model: Resource Packs

## Entry (a pack, or a mod's files)

| Field | Rules |
|---|---|
| id | the folder name (packs), `mod:<mod id>` (mods' files) or `modloader:<folder>` (modloader mods); unique |
| kind | `pack`, `mod` or `modloader` |
| folder | `resourcepacks/<folder>`, `mods/<id>/resources` or `modloader/<folder>` |
| not served | modloader mods: how many of its files gtasamf doesn't serve (scripts, data), counted |
| archives, archive shadowed | how many `.img` files it holds (read as containers), and how many of their entries another of its files wins over |
| name, author, version, description | from `pack.ini` (packs) or the mod's `mod.ini`; name defaults to the folder name |
| enabled | saved; a mod's entry is in effect only while its mod is enabled and running |
| position | its place in the priority list (0 = highest) |
| files | the asset files it supplies (below), found when the index is built |

**New entries** are enabled and appended at the bottom, several at once in folder-name order
(FR-007); modloader mods in modloader.ini's priority order, off when it ignores them (FR-016). An entry whose folder is gone is dropped from the list at the next start (its saved line
removed).

## Asset file

| Field | Rules |
|---|---|
| key | a visual file: its file name, lower-cased (`name\|infernus.txd`), wherever it sits; an entry of a kept-apart archive: (archive, entry name) (`player.img\|coach.dff`, `cuts.img\|...`), the name at most 23 characters with at most 20 before the dot (the game's limit); a sound: (pak, bank, sound), 1-based (`sfx\|genrl\|3\|12`); a track: (pak, track) (`stream\|ch\|4`). Visual extensions: `.dff .txd .col .ifp` |
| path | its file in the entry's folder; for an entry of an `.img` in the pack, that archive |
| offset, in archive | an `.img` entry's first byte in `path`, and that it's inside an archive (served to streaming only, never as a loose open) |
| size | bytes (archive entries are served in whole 2048-byte sectors) |
| kind | `named` (by name: the streaming slot the game gives that name, an added entry, or a loose file of that name), `archive` (a kept-apart archive's entry, by position), `sound`, `track`, `ide` (an `.ide` a loader line names; key `ide\|<entry>\|<path>`, so every entry's loads) |

Rules: inside one entry, loose files win over archives' entries, then archives rank `gta3.img`,
`gta_int.img`, the `IMG` loader lines' order, the rest (FR-017). Two loose files with the same key (in
different folders, or differing only in case) → the entry is reported, and the first in path order
(byte-wise) is used; an archive entry that loses is counted (`archive_shadowed`). A sound without a
known pak folder is GENRL's (reported `pak-assumed-genrl`).
Files with other extensions are ignored, data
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

- `visual[key]` → (entry, file) of the highest enabled entry with that name (or kept-apart entry);
- `sounds[(bank, sound)]`, `tracks[track]` → (entry, file);
- `conflicts`: per key with more than one enabled entry, the winner and the others;
- per entry: how many of its files are in use and which are overridden (the window, FR-006).

## Streaming override (retail and sa_modern, through the backend)

Per name the core overrides: the streaming slot the game gave it (its first registered archive's), its archive and position (unchanged),
the game's original size from the core's read of the IMG directories, and the pack file it's served
from (the entry's size set to that file's, unchained). Added entries: a position past their
archive's end, unique per added file. State: `original` / `overridden`; a slot is only switched while the game's status for it is
not-loaded or loaded (never requested or loading).

## Audio override

A sound: decoded 16-bit mono PCM, rate, loop start, length; kept for the session once built. A
track: its cached WAV's path (`gtasamf/cache/audio/<hash>.wav`, the hash of the source file's path,
size and time), stereo 16-bit.
