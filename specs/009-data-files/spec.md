# Feature Specification: Data Files in Resource Packs

**Feature Branch**: `009-data-files`

**Created**: 2026-12-30

**Status**: Draft

**Input**: User description: "Data files and map sets for resource packs (follows spec 008). Packs, mods' resources/ and
modloader's folder can carry the game's data files, not only assets: whole-archive replacement; data-file override of
gta.dat's IDE and IPL files, streamed IPLs included, and gta.dat itself; a map set pack kind, all or nothing, applied
only at start-up; a host hook to validate a pack's files before use; a host query 'is map set X active?'; merging of
data files across packs and mods as modloader does (IDE override and merge, IPL and ZON override, gta.dat
override/merge, handling.cfg, carcols.dat and object.dat merged, timecyc.dat override only, merged results cached,
IDE/IPL without a matching gta.dat line not loaded). Motivation: sa_modern's PS2 asset set as a switchable pack
folder instead of copying the disc's files over the game's. Retail PC needs the same data hooks."

Related: spec 008 (resource packs: assets only, FR-002a left data files out), issue #14 (Mod Loader's features on
PC 1.0), Almamu/sa_modern#5949 (the PS2 asset set). sa_modern's input is in the plan's research.

## Clarifications

### Session 2026-12-30

- Q: Do other packs still override files of a pack that replaces the whole map? → A: **Yes, by the usual priority
  order**, as modloader does: it has no idea of a map set, and every folder, a full map included, is one more entry
  in its priority order.
- Q: Should a "map set" be a pack kind of its own (all or nothing, start-up only, one at a time)? → A: **No: just
  normal packs and mods respecting their priority.** A pack that replaces the whole map is a pack whose files
  replace the map's archives' entries and data files by name; nothing about it is special.
- Q: Should data files merge across entries, as modloader's data plugin does? → A: **Yes**: `.ide`,
  `handling.cfg`, `carcols.dat` and `object.dat` merge by record; the rest is override only.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - A pack changes the game's data the game way (Priority: P1)

A modder makes a pack that changes how a car handles, or that moves objects in one area of the map. They ship only
the files they changed (`handling.cfg`, an `.ipl`) in a pack. The game reads the pack's versions in place of its
own, with no tool that rewrites the game's files.

**Why this priority**: It's what data-file mods are, and spec 008 left them out. Everything else here stands on it.

**Independent Test**: A pack with a changed `handling.cfg` and a replaced text `.ipl`: start with it on, and the
vehicle handles as the pack says and the area's objects are where the pack puts them; turn it off and restart, and
they're the game's again.

**Acceptance Scenarios**:

1. **Given** a pack with a data file named like one the game reads (`handling.cfg`, `timecyc.dat`, `gta.dat`, an
   `.ide` or `.ipl` that `gta.dat` names), **When** the game reads it at start, **Then** it reads the pack's.
2. **Given** a pack with an `.ipl` named like one of the binary placement files inside the game's archives (the
   streamed IPLs), **When** the game streams it, **Then** it gets the pack's.
3. **Given** a pack with a new `.ide` or `.ipl` and a loader line naming it (`IDE <path>` or `IPL <path>` in a
   `.txt` file of the pack), **When** the game starts, **Then** the game reads it along with its own.
4. **Given** a pack with a new `.ide` or `.ipl` that no `gta.dat` and no loader line names, **When** the game
   starts, **Then** it isn't loaded, and the session log says so, as with modloader.
5. **Given** a pack's data file, **When** the player changes the order or turns the pack on or off in game,
   **Then** the window says it applies at the next start.

---

### User Story 2 - A player switches the whole map with one pack (Priority: P1)

A player on sa_modern has the PS2 version's disc. Today they copy its files over the game's to play with the PS2
map and models. Instead they put the disc's files in one pack folder (`resourcepacks/PS2 (your disc)/`). In
gtasamf's window they turn the pack on and restart, and the game runs with the PS2 map; they turn it off and
restart, and it's PC's map again. Nothing of the game's was overwritten.

**Why this priority**: It's what started this feature, and it's US1 and spec 008 at full scale: a pack whose
`gta.dat`, data files and archive entries replace the game's by name. Nothing about it is special, but it needs
two things from the host: sa_modern checks the disc's files before use, and translates saves while it's on.

**Independent Test**: A pack holding the PS2 disc's `gta3.img` (or its entries), `gta.dat` and the IDE and IPL files
it names: start with it on, and the world is the pack's; turn it off and restart, and it's the game's. The game's
own files hash the same before and after.

**Acceptance Scenarios**:

1. **Given** a pack with its own `gta.dat`, data files and archives, **When** the game starts with it on, **Then**
   the game reads the pack's `gta.dat` and the files it names, and streams each entry the pack has from the pack,
   by the usual rules (spec 008 and US1).
2. **Given** a pack above it in the list, **When** that pack has files of the same names, **Then** they win, as for
   any two entries (a player's choice; turning that pack off undoes it).
3. **Given** a host that checks entries before use (sa_modern's disc identity checks), **When** an entry fails the
   check (files from different discs, PC and PS2 files mixed), **Then** the entry isn't used for that start, the
   game starts as it would without it, and the player sees the host's reason in the window and the session log.
4. **Given** an entry that's in use, **When** the host asks whether it is, **Then** gtasamf says so, so the host can
   keep saves in PC's form and translate them while it's on (sa_modern's save translation).

---

### User Story 3 - Two mods' data files combine (Priority: P2)

A player has two vehicle mods, each with its own `handling.cfg`, `carcols.dat` and vehicle `.ide` lines for
different cars. Today the second mod's files overwrite the first's, and one mod's cars break. With both as packs,
the game gets one handling table with both mods' changes, one colour table with both, and one set of vehicle
definitions with both.

**Why this priority**: Without merging, two data mods never work together, and that's the most common complaint
about installing them. It needs US1 first.

**Independent Test**: Two packs, each changing a different vehicle's `handling.cfg` line and adding a `carcols.dat`
entry: with both on, both vehicles handle and are coloured as their packs say. Then both packs change the same
vehicle's line: the higher pack's line wins.

**Acceptance Scenarios**:

1. **Given** two enabled packs whose mergeable data files change different records (different vehicles in
   `handling.cfg`, different cars in `carcols.dat`, different models in `object.dat`, different object ids in an
   `.ide`), **When** the game reads that file, **Then** it gets the game's file with both packs' records.
2. **Given** two enabled packs that change the same record, **When** the game reads that file, **Then** the higher
   pack's record wins and the session log reports the conflict.
3. **Given** a data file that's override-only (`gta.dat`, `timecyc.dat`, `.ipl`, `.zon`), **When** two packs have
   it, **Then** the higher pack's whole file is used.
4. **Given** the same packs in the same order, **When** the game starts again, **Then** the merged result is the
   same, and it's reused from a cache rather than built again, unless a pack's file or the order changed.

---

### User Story 4 - A modloader data mod works as it is (Priority: P3)

A player has modloader mods in `modloader/` that ship data files (a vehicle pack with `handling.cfg` lines and its
own `.ide`, a map mod with `.ipl` files and a `gta.dat`). With modloader itself not installed, gtasamf reads them by
the same rules as modloader's data plugin, and they work without changes.

**Why this priority**: Most data mods are distributed for modloader. Spec 008 already reads modloader's folder for
assets and counts its data files as not served.

**Independent Test**: A modloader vehicle mod with `handling.cfg`, `carcols.dat` and a `.ide`: with the mod in
`modloader/`, the vehicle handles and is coloured as the mod says, and the data files are no longer counted as not
served.

**Acceptance Scenarios**:

1. **Given** a modloader mod folder with data files, **When** the game starts, **Then** its data files are served
   and merged by the rules here, at its place in the list.
2. **Given** a mod's `resources/` folder with data files, **When** the mod is enabled, **Then** they're used like a
   pack's, and not while the mod is off.

---

### Edge Cases

- **A pack that replaces the whole map, under other packs**: the usual order applies. A pack above it overrides its
  files by name; a PC pack over a PS2 map can meet different model ids, and turning that pack off undoes it. The
  window shows those files as overridden, like any other.
- **The game's archive entries a full-map pack doesn't have**: they stay served from the game's archives, as in spec
  008. The pack's `gta.dat` and data files decide what the game asks for, so entries only PC's data names go unused.
- **A host check that refuses an entry**: the entry isn't used for that start; the host's reason is shown next to
  it in the window and in the session log; the player's saved list keeps it on, so it's used once fixed.
- **No host check**: on a build without one (retail PC), entries are used as they are; content isn't validated (as
  spec 008).
- **A merge that can't read a line** (a malformed `handling.cfg` line): that line is reported with its entry and
  line number and left out; the rest of the merge applies.
- **A record removed by a pack**: merging adds and replaces records; a pack that wants a record gone replaces the
  whole file instead. How a pack marks a mergeable file as override is a plan decision (modloader's convention).
- **Data files the merging doesn't know** (`ped.dat`, `weapon.dat`, `surface.dat` and the rest): override only, the
  highest entry's whole file.
- **A loader line that names a file the entry doesn't have**: reported, and nothing is loaded for it.
- **A game save made with one pack set, loaded with another**: gtasamf doesn't change saves; the host's translation
  (sa_modern) or the player handles it. The session log lists the entries in use at start, so a bad load can be
  traced.
- **A data file changed while the game runs**: kept until the next start (data files are read once).
- **The cache**: rebuilt when any input file, the order, which entries are on, or gtasamf's version changes;
  removing it is always safe.
- **No entries with data files**: the game reads exactly its own data files, as without the feature.
- **A build that can't serve a data kind** (a file read outside the hooks gtasamf has on that build): that kind is
  reported unavailable in the window and the session log (constitution III), and the rest works.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: A pack, a mod's `resources/` folder and a modloader mod folder MUST be able to carry data files,
  replacing spec 008's FR-002a: `gta.dat`, `.ide`, `.ipl` (text, and the binary ones the game streams from its
  archives), `.zon`, `handling.cfg`, `carcols.dat`, `object.dat`, `timecyc.dat`, and the game's other data files.
- **FR-002**: Data files MUST be matched by file name wherever they sit in the entry, as spec 008 matches assets,
  and without regard to case. A data file that `gta.dat` names by path MUST match by its file name.
- **FR-003**: For each data file, the game MUST get the game's file, the highest enabled entry's file (override), or
  a merge of the game's file with every enabled entry's file (merge), by the file's kind:

  | kind | how |
  |---|---|
  | `.ide` | merge by object id (the game's definitions, then each entry's from the lowest up; an id an entry defines replaces the one below it) |
  | `handling.cfg` | merge by vehicle identifier (a whole line per vehicle, the same for its bike, boat and flying lines) |
  | `carcols.dat` | merge by car name, per section; the colour table by colour index |
  | `object.dat` | merge by model name |
  | `gta.dat`, `.ipl`, `.zon`, `timecyc.dat` | override |
  | any other data file | override |

  An entry MAY mark a mergeable file as override.
- **FR-004**: An `.ide` or `.ipl` that's new (the game has none of that name) MUST be loaded only if the `gta.dat` in
  use or a loader line in a `.txt` file of an enabled entry names it (spec 008's `IDE <path>`, and `IPL <path>`,
  added here); otherwise it MUST be reported and not loaded.
- **FR-005**: Every rule here MUST follow the priority list (spec 008 FR-005): for a whole file, the highest enabled
  entry's wins; for a record of a mergeable file, the highest enabled entry that has it wins. There MUST be no other
  kind of entry and no other ordering.
- **FR-006**: Two entries that change the same record of a mergeable file MUST be resolved by the order, and the
  conflict MUST be in the session log with both entries and the record.
- **FR-007**: The result of a merge MUST be the same for the same inputs, and MUST be kept between runs and reused
  until an input file, the order, which entries are on, or gtasamf's version changes. The cache MUST never be the
  game's files and MUST be safe to delete.
- **FR-008**: A host MUST be able to register a check that gtasamf runs on each enabled entry, with its files, before
  the entry is used at start. An entry the check refuses MUST NOT be used for that start (none of its files, assets
  included), and the host's reason MUST be shown in the window next to the entry and written to the session log.
- **FR-009**: A host MUST be able to ask, at any time after start, which entries are in use, and whether a given
  entry is (by its folder name, and the name and version its description file gives).
- **FR-010**: Data-file changes (order, on/off, files) MUST apply at the next start, and the window MUST say so when
  such a change is made in game. Binary IPLs streamed from the archives MUST follow the same rule, not spec 008's live
  remap.
- **FR-011**: The session log MUST record at start each data file served from an entry or merged (with the entries
  that contributed), each merge conflict, each line a merge left out, each data file not loaded (FR-004), and each
  entry a host check refused.
- **FR-012**: The window's entry for a pack MUST show its data files and whether each is used, merged, or overridden
  by an entry above it, as it does for assets.
- **FR-013**: The game's own files MUST never be modified (spec 008 FR-004), and with no entry carrying data files
  the game MUST read exactly its own data.
- **FR-014**: The same pack MUST work on retail PC 1.0 and on sa_modern. On retail the feature MUST only use hooks at
  the start of functions and data named in the symbols file (constitution VIII); a data kind that would need more
  MUST be reported unavailable on that build (constitution III).
- **FR-015**: modloader's folder MUST serve data files by these rules (spec 008 FR-016 counted them as not served);
  when modloader itself is installed, gtasamf leaves the folder to it, as before.

### Key Entities

- **Data file**: a file the game reads to define or place things (`gta.dat`, `.ide`, `.ipl`, `.zon`, handling,
  colours, object properties, time cycle...), with its kind deciding override or merge.
- **Record**: the unit a merge works on: an object definition (by id), a vehicle's handling line, a car's colours,
  an object's properties (by model name).
- **Merged file**: the game's data file with every enabled entry's records applied in order; cached.
- **Host check**: a host's verdict on an entry (accepted, or refused with a reason) before it's used.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: A player switches between PC's map and a PS2 map pack with one toggle and one restart, with no file of
  the game's copied, moved or changed (the game's files hash the same before and after).
- **SC-002**: Two packs changing different records of `handling.cfg`, `carcols.dat`, `object.dat` and a vehicle
  `.ide` both take effect in 100% of cases; for the same record, the higher pack's always wins.
- **SC-003**: A modloader data mod (a vehicle pack with handling, colours and definitions) works in gtasamf with no
  change to its folder.
- **SC-004**: With merges cached, the game starts at most 1 second slower than with no data packs; building the
  merges the first time adds at most 5 seconds with 20 entries carrying data files.
- **SC-005**: An entry the host refuses is never half-used: none of its files are served, and the player can read
  why in the window.
- **SC-006**: The same data pack gives the same result on retail PC and on sa_modern.

## Assumptions

- **Merging follows modloader's data plugin** (std.data) where its documentation says how; where it doesn't
  (which mod wins on the same data file, a binary IPL inside an archive), the priority list decides.
- **Saves aren't changed** by gtasamf; keeping them compatible across pack sets is the host's (sa_modern keeps saves
  in PC's form and translates them by name, FR-009).
- **What stays in sa_modern**: decoding the PS2 disc's formats, its render pipelines, its PS2 Visuals setting, the
  draw-distance and seabed changes, its disc identity checks (as a host check, FR-008) and its save translation.
  sa_modern accepts the copied-over layout as well as the pack folder.
- **Data files are read once, at start**, as the game does; live changes are out of scope.
- **Scripts (`main.scm`), paths (`nodes*.dat`) and cutscenes** aren't data files in this sense; they stay out
  (a later spec).
- **Content isn't validated** by gtasamf beyond what a merge must parse; a host check (FR-008) is the host's.
