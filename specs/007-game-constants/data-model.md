# Data Model: The Game's Constants and Enums

## Game-value set

One group of related values from the game (research R1).

| Field | Rules |
|---|---|
| name | gtasamf's, lower case with `_`, plural for kinds of things (`weapon_types`), unique, stable once released; never `list`, `name` or `sets` |
| description | one line, gtasamf's words |
| sources | the enums and `#define` groups it takes, by their names in the dumps (`eWeaponType`, `@RADAR_SPRITE_NONE`, `#NUM_GANGS`), each with the prefix its entries lose (`WEAPONTYPE_`) |
| revision | per source project (PC, Android, PS2): the dump's revision it was imported from |
| own module | true only for `models`: a header or module of its own in the compiled languages (FR-007) |

## Entry

| Field | Rules |
|---|---|
| set | the set it belongs to |
| entry | gtasamf's spelling (R6): the game's name lower-cased without the set's prefix (`ak47`), `_` before a leading digit or after a reserved word; `[a-z_][a-z0-9_]*`, unique in its set; stored, never recomputed |
| game name | the decompilation's name (`WEAPONTYPE_AK47`), shown in the reference |
| value | a signed 32-bit integer, the same on PC and Android (R2) |
| order | its position in the game's enum; listing returns entries in this order |
| since | the host interface version that added it (`1.1` for every entry of this feature) |
| alias | the value repeats an earlier entry's; value-to-name returns the earlier one |
| invented | the decomp marks the name as not the original |
| deprecated | the replacement's name, when the decomp renamed it (R7); the entry stays |

**Rules**:
- An entry is never removed and its value never changes once released; renames add the new name
  and deprecate the old one (R7).
- An entry whose value differs between PC and Android is not an entry: it's in the report (R2).

## Enum dump (from a decompilation)

Each decompilation's `tools/export-enums.py` output (contracts/enum-dump-format.md).

| Field | Rules |
|---|---|
| header line | project, build (e.g. `pc-1.0`, `android-2.10`, `ps2`), revision |
| enum | its name, or `@` and its first enumerator for an anonymous enum, or `#` and the define's name |
| enumerator, value | as the compiler sees them (values resolved, not expressions) |
| header | the source header, for the report |
| origin | `original` or `invented` |

## Import report

What `cmake/ImportGameValues.cmake` found (contracts/import.md): added entries; removed or changed
released entries (each one fails the import unless the sets file records the decision); values
left out because PC and Android disagree; PS2's differences; name clashes.

## Lookup table (the core)

Generated `core/common/mods/game_values.inc`, read-only data:
- the names, sorted, each with its value and set, for name-to-value (binary search);
- per set, its entries in order, for listing and value-to-name (the first non-alias match).
