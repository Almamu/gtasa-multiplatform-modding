# Data Model: Data Files in Resource Packs

Extends spec 008's data model (entries, the priority list, the index). Nothing here changes how assets are chosen.

## Data kind

What a data file is, by its file name (FR-002, research R1, R3, R7).

| field | |
|---|---|
| name | `gta.dat`, `handling.cfg`, `carcols.dat`, `object.dat`, `timecyc.dat`, or an extension (`.ide`, `.ipl`, `.zon`, `.dat`, `.cfg`) |
| rule | `merge` (`.ide`, `handling.cfg`, `carcols.dat`, `object.dat`) or `override` (the rest) |
| where | `open` (opened by name: every text file) or `stream` (an archive's entry: binary `.ipl`) |

## Data file (in an entry)

| field | |
|---|---|
| entry | the entry that has it |
| path | its path in the entry |
| key | `name|<file name>`, lower case (spec 008's key form) |
| kind | the data kind |

Two files of one key in one entry: spec 008's `duplicate` rule (the first in path order).

## Record

The unit a merge works on (research R3).

| field | |
|---|---|
| section | the file's section (`objs`, `cars`, `col`...), or none |
| key | the section's key: an id, a name, (line type, identifier), (id, position, effect) |
| value | the parsed fields, compared as the game reads them |
| line | the source text, written back as it was |

## Merge

| field | |
|---|---|
| file | the key merged |
| default | the game's file, parsed |
| copies | each enabled entry's file, parsed, highest first |
| result | per key: the dominant record, or removed (FR-003) |
| conflicts | keys where two copies differ from the default and from each other: the winner and the others (FR-006) |
| skipped | lines a parser couldn't read: entry, line number (FR-011) |
| dropped | keys removed because a copy left them out, per copy (the window's "drops N records", FR-012) |

States: `none` (no entry has the file: the game's), `single` (one entry: its file whole), `merged` (two or more).

## Cache listing

| field | |
|---|---|
| file | the merged key, or `gta.dat` when generated |
| inputs | (path, size, modification time, 64-bit FNV-1a content hash) of the game's file and each copy, in order |
| version | gtasamf's version |
| output | the cached file |

Valid when every field matches at start; otherwise rebuilt (research R4).

## Host verdict

| field | |
|---|---|
| entry | the entry checked |
| accepted | yes or no |
| reason | the host's text when refused (UTF-8, at most 256 bytes) |

A refused entry contributes nothing to the index that start: no assets, no data files (FR-008).

## Data source (answer to the host)

| field | |
|---|---|
| file | a data file's name |
| from | `game`, `entry` (one), or `merge` |
| entries | the entry, or the merged entries highest first |
