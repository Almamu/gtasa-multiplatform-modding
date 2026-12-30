# Quickstart: Data Files in Resource Packs

Runs that show the feature works. Every run uses a copy of the game, scratch `HOME`/`XDG_*` (or `GTASA_USER_DIR`),
input devices hidden from scripted runs, and checks that the game's files hash the same before and after.

## Host tests

`ctest --preset host` and `ctest --preset embed-linux-x86_64`. The data cases cover, per kind (`.ide`,
`handling.cfg`, `carcols.dat`, `object.dat`):
- one copy alone replaces the game's file whole;
- two copies changing different records both apply, and the same record goes to the higher entry;
- a record a copy leaves out is removed;
- a malformed line is skipped and reported;
- the result equals modloader's on the same inputs (fixtures made by running modloader's merge, recorded with
  their inputs).

They also cover:
- the cache: a hit with the same inputs; a rebuild after an input, the order or the version changes;
- the generated `gta.dat`: IDE lines after the IDEs, IPL lines after the IPLs, lowest entry first;
- `DATA_NOT_LOADED` for an unnamed new `.ide`;
- the host check refusing an entry (none of its files served);
- the query's answers (game, entry, merge).

## D1. A data file replaced (retail and sa_modern)

A pack with `handling.cfg` changing the Infernus's top speed (a whole copy). Start, drive the Infernus. Expected: the
new speed, and `DATA_FILE key="name|handling.cfg" from=entry`. Remove the pack: the game's handling.

## D2. Two data mods merged

Two packs, each a whole `handling.cfg` copy changing a different car, and each a `carcols.dat` copy adding a colour
to a different car. Expected: both cars changed and coloured. `DATA_FILE from=merge ids="a,b"`. Then both change the
same car: the higher pack's line, and a `DATA_CONFLICT`.

## D3. A record removed

Pack A's `handling.cfg` copy lacks one car's line; pack B has a full copy. Expected: that car's line is gone from the
merge (the game's default handling for missing data applies, or the game reports it, as with modloader), and
`DATA_DROPPED id=A dropped=1`.

## D4. A text IPL and a streamed IPL

A pack with a text `.ipl` that moves one object in Grove Street, and a `lan_stream0.ipl` copy with one object moved.
Expected: both objects where the pack puts them, on retail and on sa_modern (after its `slot_for_name` change).
Toggling the pack in game: the window says it applies at the next start, and nothing moves until then.

## D5. Loader lines

A pack with a new `.ide` and `.ipl` (one new object placed) and a `.txt` naming both. Expected: the object in the
world; `DATA_GTA_DAT from=generated ide_lines=1 ipl_lines=1`. Without the `.txt`: `DATA_NOT_LOADED` for both, no
object.

## D6. A full map (sa_modern)

`resourcepacks/PS2 (your disc)/` holding the PS2 disc's data and archives. Expected:
- the PS2 map, and sa_modern's check accepting it;
- `gtasamf_embed_data_source("gta.dat")` answering the pack.

Then put a PC IDE file in it: the check refuses it with its message (`PACK_REFUSED`), and the game starts with PC's
map. Then a pack above it with one PC texture: that texture wins.

## D7. A modloader data mod

A modloader vehicle mod (handling, colours, a `.ide`) in `modloader/`, modloader not installed. Expected: it works as
with modloader; its data files are no longer counted as not served.

## D8. Start time

20 entries with data files: the first start's merge time and a second start's (cache hits) from the log; SC-004.
Held for a time the measuring machine is free (the user's request for performance runs).
