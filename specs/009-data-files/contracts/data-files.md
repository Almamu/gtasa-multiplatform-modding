# Contract: Data Files in an Entry

Adds to spec 008's [pack-format.md](../../008-resource-packs/contracts/pack-format.md). Everything there still holds
for assets. This replaces its "Data files (`.dat .ide .ipl .cfg .zon .scm .rrr`...) are logged as not supported yet".

## Which files

A data file is matched by its **file name**, in any folder of the entry, without regard to case, as assets are. It's
used where the game opens a file of that name (`DATA\HANDLING.CFG`, `DATA\MAPS\LA\LAn.ide`), or, for an `.ipl`
named like an archive's entry, where the game streams it.

```text
<pack>/
├── data/gta.dat                     replaces the game's gta.dat
├── data/handling.cfg                merged with other entries' copies, or replaces the game's when alone
├── data/maps/LA/LAn.ide             the same, by object id
├── data/maps/LA/LAn.ipl             replaces the game's text IPL of that name
├── gta3.img/lan_stream0.ipl         replaces the streamed IPL entry of that name
├── extra.txt                        loader lines: IDE data/myobjs.ide, IPL data/myplace.ipl
└── ...                              assets, as spec 008
```

## How each kind is used

| file | one entry has it | two or more have it |
|---|---|---|
| `.ide` | its file, whole | merged by object id (`txdp` by dictionary name, `2dfx` by id, position and effect) |
| `handling.cfg` | its file, whole | merged by vehicle line (cars, `!` bikes, `$` flying, `%` boats, `^` anim groups) |
| `carcols.dat` | its file, whole | merged: `col` by index, `car`/`car4` by model name |
| `object.dat` | its file, whole | merged by model name |
| `gta.dat`, `.ipl`, `timecyc.dat`, `.zon`, other data files | its file, whole | the highest entry's, whole |

**A merge** is three-way, against the game's file, as modloader's data plugin does it:
- each entry ships a **whole edited copy** of the file, not only its changes;
- a record a copy changed beats the game's; two copies that changed it differently: the higher entry's wins;
- a record the game's file has that **any copy leaves out is removed**.

So a copy with one vehicle in `handling.cfg` removes every other vehicle. The window and the session log show an
entry's copy that drops records (`dropped=N`).

**New `.ide` and `.ipl` files** (no file of that name in the game) load only if the `gta.dat` in effect or a loader line
names them. Loader lines are lines of any `.txt` file of the entry:
- `IDE <path>`: an `.ide` the game reads after `gta.dat`'s IDE files (before its archives' directories);
- `IPL <path>`: a text `.ipl` the game reads after `gta.dat`'s IPL files;
- `IMG <path>`: as in spec 008 (an archive's order among the entry's).

The path's file name finds the file in the entry. Lines from all enabled entries go in, lowest-priority entry first.

**When**: data files are read at start. A change in game (order, on/off, files) applies at the next start, and the
window says so.

**Not data files here**: `main.scm`, `nodes*.dat`, cutscenes (`cuts.img`), `.rrr`. They stay reported as not
served.

## A pack that replaces the whole map

Not a kind of its own: a pack with its own `gta.dat`, the IDE and IPL files that names, and the archives' entries (as
files, `.img` files or archive-named folders). Each of its files wins by name at its place in the list. The game's
archive entries it has no file for stay the game's, unused when its data doesn't name them. A pack above it wins over
it by name.
