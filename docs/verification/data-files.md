# Verification: data files in resource packs (spec 009)

The quickstart scenarios of `specs/009-data-files/quickstart.md`, branch `009-data-files`.

## Host tests (2026-12-31, Linux x86-64)

`ctest --preset host` (13 of 13) and `ctest --preset embed-linux-x86_64` (28 of 28) pass. The data cases
(`test_resources_data.cpp`, `test_resources_data_merge.cpp`, one in `test_resources_streaming.cpp`, and the embed
harness's `resources` case) cover:

- which names are data files, and which merge (`.ide`, `handling.cfg`, `carcols.dat`, `object.dat`) or override;
- one entry's data file served whole where the game opens it (`DATA\HANDLING.CFG`, `data/handling.cfg`), none for
  writing, the game's when no entry has it;
- the merge, per kind, against modloader's rules (research R3):
  - different records from two copies both apply;
  - the same record goes to the higher copy, and the conflict is reported;
  - modloader's "less common value wins" between three copies;
  - a record one copy leaves out is removed, counted as dropped;
  - formatting differences aren't changes;
  - a malformed line is skipped and reported;
  - a full map's `.ide` (other ids) merged with another copy keeps no game record;
- the cache: a hit for the same inputs; a changed input, order or version rebuilds it; deleting it is safe;
- the generated `gta.dat`:
  - loader lines after the game's `IDE` lines, lowest entry first;
  - the line's file served by name;
  - spec 008's `LoadObjectTypes`/`load_ide` call no longer made;
- FR-004: a new `.ide` nothing names isn't loaded (`DATA_NOT_LOADED`); one a loader line names is; a `.zon` is
  `DATA_UNUSED`;
- data files keep the start's choice while the order changes (FR-010), and a streamed IPL keeps its file through a
  live remap;
- the host check:
  - a refused entry serves nothing that start (assets included);
  - its reason is logged (`PACK_REFUSED`) and shown;
  - it stays on in the saved list;
- the queries: `gtasamf_embed_entries` and `gtasamf_embed_data_source` (game, entry, merge, unknown; by file name
  and by `DATA\GTA.DAT`);
- a modloader mod's data files served and no longer counted as not served; a mod's only while it's on.

## Builds (2026-12-31)

- Linux x86-64: the host and embed presets.
- Windows 11 laptop (`C:\gtasa-test\amf13`): MSVC x86, the PC core and the embed cores; its tests pass (20 of 20).

## D6: the PS2 map pack on sa_modern (2026-12-31)

Run by sa_modern on its main at 263361bee with gtasamf at c662414 (sa_modern PR #6207, 5bfe51da6), and reported to
gtasamf.
- **Machine:** Linux x86-64, an AMD RX 5700 XT (RADV), Mesa 26.3.1, Vulkan.
- **Conditions:** headless (sway's headless backend), scratch `HOME`/`XDG`/user folder, no input devices, no audio.
  The game, the disc and the farm sources were bound read-only.
- **The pack:** the PS2 disc's files as `<user>/resourcepacks/PS2 (your disc)/`, a normal pack, nothing else.

- **Start log:** `PACKS ... kinds=archives,loose,data,ipl`; `PACK_FOUND: id=PS2 (your disc) ... files=19935
  enabled=1 archives=4`; `DATA_GTA_DAT: from=entry id=PS2 (your disc)`; `PACK_ARCHIVES: overridden=18573 added=92`
  (the added ones include the disc's 65 streamed IPLs PC's archives don't have, gtasamf#24). 99 `DATA_FILE` lines,
  all `from=entry` from the pack (`lan.ide`, `lan.ipl`, `gen_int5.ide`, `plants.dat`...); no `PACK_REFUSED`.
- **The PS2 map in play**, PC's map against the pack's ([Grove
  Street](https://raw.githubusercontent.com/wiki/Almamu/sa_modern/images/gtasamf08/pair-grove.png),
  [downtown](https://raw.githubusercontent.com/wiki/Almamu/sa_modern/images/gtasamf08/pair-downtown.png)).
- **The host's query:** sa_modern's save translation sees `gtasamf_embed_data_source("DATA\GTA.DAT")` = 1 (one
  entry), `ids[0]="PS2 (your disc)"`.
- **The host's check:**
  - A PC `LAn.IDE` put in the pack is refused: `PACK_REFUSED: id=PS2 broken reason="models\gta3.img is the PS2
    disc's, but these aren't: DATA\MAPS\LA\LAn.IDE. ..."`.
  - Then `DATA_GTA_DAT from=game` and `PACK_ARCHIVES overridden=0 added=0`, and the game starts with PC's map
    ([screenshot](https://raw.githubusercontent.com/wiki/Almamu/sa_modern/images/gtasamf08/refused-card.png)).
- **A pack above it wins by name:**
  - "A PC texture" holding PC's `lae2roads.txd`: `PACK_CONFLICT: key="name|lae2roads.txd" winner=A PC texture
    others="PS2 (your disc)"`.
  - The road behind Grove Street's houses shows PC's texture
    ([pair](https://raw.githubusercontent.com/wiki/Almamu/sa_modern/images/gtasamf08/pctex-pair.png)).
- **The game's files unchanged:** the SHA-256 of 702 files (the game's 421, the farm's 177 link targets, the 104
  disc files the packs link to) was the same before and after all the runs.

## Pending

- **In game, retail PC 1.0:** D1-D5 and D7. D2's comparison with modloader's own output needs modloader on a copy of
  the game, a download the user hasn't approved yet (T032).
- **On hold:** D8 (start time), until the measuring machine is free (the user's request).
