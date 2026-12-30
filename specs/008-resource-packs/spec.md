# Feature Specification: Resource Packs (Game Files Overridden or Added Without Code)

**Feature Branch**: `008-resource-packs`

**Created**: 2026-12-29

**Status**: Draft

**Input**: User description: "work on a resource layer to allow for resource packs that override or add new files so it's easy for modders to make new textures, these should not need mods by themselves, the ui should allow to set the priority so packs with the same files respect that priority list"

Related: issue #14 (loose asset overrides with a priority order, as Mod Loader does on PC 1.0). This
spec covers part of what #14 asks; the issue stays open for the rest.

## Clarifications

### Session 2026-12-29

- Q: Which game files can a pack replace or add? → A: **The game's assets**: the entries inside the
  game's archives (models, textures, collisions, animations) and its loose asset files (textures
  outside the archives such as the HUD, fonts and menus), and audio. (Narrowed later this session:
  data files are out for now.)
- Q: When does a change to the packs (enabling, disabling, reordering) take effect? → A: **Live
  where possible**: files the game reads again while it runs (textures and models as they stream
  back in) change without a restart; files the game reads only once at start (the HUD and font textures, for example) use
  the new order at the next start, and the player is told which changes wait for a restart.
- Q: Can a mod ship files too? → A: **Yes, in the same list**: a mod folder may carry game files;
  it appears in the priority list as a pack, is ordered with the packs, and is active only while
  its mod is enabled.
- Q: Are data files in scope? → A: **Not for now; assets only.** Data files (`.dat`, `.ide`,
  `.ipl`, handling and the like) stay the game's own; a later spec can add them.
- Q: Do sounds and music count as assets here? → A: **Yes**: sound effects, radio and mission audio
  are in scope with models, textures, collisions and animations.
- Q: Does a pack replace whole audio files or single sounds and tracks inside them? → A: **Single
  sounds and tracks**: a pack can replace one sound inside a sound-effects bank or one track inside a
  radio stream, and packs that touch different sounds of the same bank combine.
- Q: Is a newly found pack on or off, and where in the list does it go? → A: **On, at the bottom**:
  it works at once but never overrides packs the player has already ordered.
- Q: How does a pack say which archive an entry belongs to, and where do a mod's assets go? → A: **A
  pack mirrors the game's folders, and an archive is a folder named like it**:
  `models/gta3.img/infernus.txd` replaces (or adds) `infernus.txd` in `models/gta3.img`, `models/hud.txd`
  replaces the loose `models/hud.txd`. A mod's assets are in `mods/<id>/resources/`, laid out the same
  way. Archive entries must not need a stand-in archive.
  *(Superseded on 2026-12-30, below: files are matched by name.)*

### Session 2026-12-30

- Q: Should a pack name the archive an entry belongs to? → A: **No: files are matched by name, wherever
  they sit in the pack**, as modloader does. The game itself keeps one name lookup across its registered
  archives (the first archive to register a name keeps it), so a name already says which slot it
  replaces: `cars/infernus.txd` replaces the Infernus's textures, `hud.txd` anywhere replaces
  `models/hud.txd`. Only the archives the game keeps apart need their folder: clothes in `player.img/`
  (and cutscenes in `cuts.img/`, recognised but not served yet). Sounds and tracks are found by their
  last folders' names anywhere in the pack (`<PAK>/Bank_N/sound_N`, `<PAK>/Track_N`); a sound without
  a known pak folder is GENRL, with a warning, as modloader does.
- Q: Should gtasamf also read modloader's folder? → A: **Yes**: each mod folder in `modloader/` (next
  to `mods/`) is an entry in the same list, first listed in modloader.ini's priority order and off if
  modloader.ini ignores it; its files gtasamf doesn't serve (scripts, data) are counted, not reported
  one by one. When modloader itself is installed (`modloader.asi`), gtasamf leaves the folder to it.
- Q: Should RoSA (Retexture of San Andreas) work, which ships its assets as `.img` archives and adds
  archives and an IDE file through modloader loader lines? → A: **Yes, both parts**: a pack's `.img` files
  are read as containers (their entries served by name from inside them, `player.img`'s kept apart), and
  the narrow data part RoSA uses comes in: a pack's `.txt` lines `IMG <path>` (an archive's order among
  the pack's) and `IDE <path>` (an `.ide` file the game's own IDE loader reads before its archives'
  directories). Other data files stay out (FR-002a).

## User Scenarios & Testing *(mandatory)*

### User Story 1 - A player drops in a texture pack and sees it (Priority: P1)

A player downloads a texture pack (new car paint jobs, a sharper HUD, a vegetation pack) made as a
folder of game files. They put the folder in the resource packs folder, start the game, and the
game shows the pack's textures in place of the originals. They didn't install a mod, run a tool,
or touch the game's own files.

**Why this priority**: It's the feature: the most common San Andreas mods are files that replace
game files, and today each needs a tool that rebuilds the game's archives or overwrites its files.

**Independent Test**: With one pack holding a replacement for one vehicle's texture and one HUD
texture, start the game: both show the pack's version; remove the pack and restart: the originals
are back, and the game's own files were never changed.

**Acceptance Scenarios**:

1. **Given** a pack with a file named like one inside the game's archives, **When** the game loads
   that entry, **Then** it gets the pack's file instead.
2. **Given** a pack with a file named like one of the game's loose asset files (a HUD or font
   texture, an audio file), **When** the game reads it, **Then** it gets the pack's file.
3. **Given** a pack with an asset the game has no copy of, **When** the game asks for that name
   (an archive entry its data files name but the archives lack), **Then** it finds the pack's file.
4. **Given** any pack, **When** it's installed, used or removed, **Then** none of the game's own files
   changes.
5. **Given** the same pack, **When** it's used on retail PC and on sa_modern, **Then** it works the
   same on both.

---

### User Story 2 - The player orders packs that touch the same files (Priority: P1)

A player has a broad world-texture pack and a vegetation pack that both replace some of the same
textures, and a car pack on top. In gtasamf's window they see their packs in a list, drag them into
the order they want, and where two packs have the same file, the one higher in the list wins.

**Why this priority**: Packs overlap all the time; without an order the result is whichever loads
last, and players can't make two packs work together.

**Independent Test**: Two packs with a file of the same name and different content: the game uses
the higher one's; move the other above it: the game uses that one's (live where the file is read
again, else after a restart, as the window says).

**Acceptance Scenarios**:

1. **Given** two enabled packs with the same file, **When** the game reads it, **Then** it gets the
   copy from the pack higher in the list.
2. **Given** a pack, **When** the player disables it, **Then** its files are no longer used and the
   next pack down (or the game's own file) is used instead.
3. **Given** a change to the order or to which packs are on, **When** it's made, **Then** it's saved
   at once and survives a restart.
4. **Given** a change that affects files the game reads only at start, **When** it's made in game,
   **Then** the window says it takes effect at the next start.
5. **Given** a file that more than one enabled pack has, **When** the player looks at a pack in the
   window, **Then** they can see which of its files are overridden by a pack above it.

---

### User Story 3 - Textures and models change without restarting (Priority: P2)

A pack author tweaks a texture and wants to see it in game. They toggle or reorder their pack in the
window, and textures and models already in the game switch to the new files as the game loads them
again, without quitting.

**Why this priority**: Fast iteration for pack authors and a smoother experience for players, but
packs work without it (US1, US2 with a restart).

**Independent Test**: In game, near a vehicle whose texture a pack replaces: disable the pack in the
window: once the vehicle is loaded again (it's driven out of range and back, or the game reloads
it), it shows the original; enable the pack: the replacement is back.

**Acceptance Scenarios**:

1. **Given** a running game, **When** a pack is enabled, disabled or moved, **Then** textures and
   models the game loads from then on come from the new order, with no restart.
2. **Given** an item already in use when the order changes, **When** the game next loads it,
   **Then** it uses the new order's file; nothing in use is swapped out from under the game.
3. **Given** a change that can't apply live, **When** it's made, **Then** the player is told, and
   nothing applies half-way (a texture the game loaded once at start, such as the HUD's, keeps
   its old version until a restart).

---

### User Story 4 - A mod ships its own files (Priority: P3)

A mod author makes a mod that needs new textures, models or sounds. They put those files in
the mod's folder. The mod's files show in the priority list next to the packs, the player can order
them like any pack, and they're used only while the mod is enabled.

**Why this priority**: Lets mods carry assets without a separate pack download, using the same
rules; the core of the feature (US1, US2) doesn't need it.

**Independent Test**: A mod with one replacement texture: with the mod on, the texture shows and the
mod appears in the pack list; turn the mod off: the texture is gone and so is its list entry's
effect.

**Acceptance Scenarios**:

1. **Given** a mod folder with game files, **When** the mod is enabled, **Then** its files are used
   at their place in the priority list.
2. **Given** that mod, **When** it's disabled (or faults and is stopped), **Then** its files stop
   being used, as a disabled pack's do.
. **Given** a modloader mod folder in `modloader/` (and modloader itself not installed), **When** the
   game starts, **Then** its models, textures and sounds are used, it's in the list in modloader.ini's
   priority order (off if modloader.ini ignores it), and its other files are counted as not served.
5. **Given** modloader itself installed (`modloader.asi`), **When** the game starts, **Then** gtasamf
   leaves `modloader/` to it and the log says so.

---

### Edge Cases

- **The same name in two archives** (`x.txd` in both `gta3.img` and `gta_int.img`): the game
  streams the first registered archive's, and the pack's `x.txd` replaces that one, the one the game
  uses. **The same name twice in one pack** (`a/x.txd` and `b/x.txd`): the first in path order is used
  and the other reported (`duplicate`). A file of a kind gtasamf doesn't serve is reported and ignored
  (counted, for a modloader mod).
- **A file name with a different case** than the game's (`Infernus.TXD` for `infernus.txd`): names
  match without regard to case, as the game's own lookups do.
- **A file that's broken or the wrong kind** (a corrupt texture, a model in place of a texture): the
  game's behavior with a bad file is the game's; gtasamf doesn't validate content, but it logs which
  pack supplied each overridden file so a broken one can be found.
- **A file bigger than the game's original** (higher-resolution textures): it's served as it is; the
  pack, not gtasamf, decides whether the game can handle it.
- **Many packs with many files** (a full world retexture of thousands of files): the game starts no
  more than a few seconds slower, and frames don't stutter from the lookups.
- **A pack removed from disk while the game runs**: the files it supplied that are already loaded
  stay; later loads fall back to the next pack or the game's file; nothing crashes.
- **A pack's file that replaces a file the game reads at start, changed in game**: kept until the
  next start (US3 scenario 3).
- **A replacement sound in a different format or length** than the original (another sample
  rate, a longer track): it's played as the game can play it; a sound the game can't play is
  reported in the session log with its pack, and the original is used.
- **Two packs with the same name**: each is still a separate list entry, told apart by its folder.
- **No packs at all**: the game behaves exactly as it does without gtasamf's resource layer.
- **A build where a capability isn't available** (a file kind the resource layer can't intercept on
  that build): packs still work for the rest, and the window and the session log say which file
  kinds aren't overridden on that build (constitution III).

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: Players MUST be able to install a resource pack by putting a folder in the resource
  packs folder, with no code, no mod and no tool; a pack MUST be usable with an optional short
  description file (name, author, version, description) and work without one.
- **FR-002**: A pack MUST be able to replace any of the game's assets: entries inside the game's
  archives (by entry name) and its loose asset files (by name): textures (inside the archives and
  outside them, the HUD, fonts and menus included), models, collisions, animations, and audio
  (sound effects, radio and mission audio).
- **FR-002b**: For audio, a pack MUST be able to replace a single sound inside one of the game's
  sound banks and a single track inside a radio or mission audio stream, without carrying the rest
  of the bank or stream. Two packs replacing different sounds of one bank MUST both apply; for the
  same sound, the higher pack wins (FR-005). A pack MAY also replace a whole audio file.
- **FR-002a**: Data files (`.dat`, `.ide`, `.ipl`, handling and the like) MUST stay the game's own
  in this feature: a pack's data file MUST be ignored and reported in the session log as not
  supported yet. The one exception (clarified 2026-12-30): an `.ide` file a loader line (`IDE <path>` in
  a `.txt` file of the same entry, modloader's convention) names MUST be read by the game's own IDE
  loader as an additional IDE file, before the game reads its archives' directories (FR-017).
- **FR-003**: A pack MUST be able to add files the game doesn't have, found by the game under the
  name it asks for.
- **FR-004**: The game's own files MUST never be modified, moved or rebuilt by the resource layer.
- **FR-005**: The packs MUST be in one priority list; for a file several enabled packs have, the
  game MUST get the copy from the pack highest in the list. The game's own file is used only when no
  enabled pack has it.
- **FR-006**: gtasamf's window MUST list every pack (and every mod that carries files), with its
  name, folder and whether it's on, and MUST let the player enable, disable and reorder them. Each
  entry MUST show how many of its files are overridden by entries above it, and which.
- **FR-007**: The order and on/off state MUST be saved at once and restored at the next start; a
  pack new to the list is enabled and goes to the bottom, so it works at once but loses to every
  pack already in the list until the player moves it up. Several new packs found at once go to the
  bottom in folder-name order.
- **FR-008**: A change MUST apply live for files the game reads again while running (textures and
  models when next streamed in); for files the game reads only at start, it MUST apply at the next
  start, and the window MUST say so when such a change is made in game.
- **FR-009**: An item already in use MUST NOT be replaced under the game when the order changes; the
  new order applies the next time the game loads it.
- **FR-010**: A mod MAY carry game files in its folder's `resources/` subfolder (laid out as a pack); they MUST appear in the priority list as an
  entry for that mod, ordered like any pack, and MUST be used only while the mod is enabled and
  running.
- **FR-011**: File names and folders MUST match without regard to case. A visual file MUST be matched
  by its file name wherever it sits in the pack (the slot the game streams that name from, or a loose
  file of that name); only the archives the game keeps out of its name lookup (`player.img`,
  `cuts.img`) need a folder of their name. A pack with two files that map to the same game file (in
  different folders, or differing only in case) MUST be reported, and one documented rule MUST decide
  which is used.
- **FR-012**: The session log MUST record, at start and on each change, the active packs in order,
  how many files each supplies, and conflicts (a file several packs have, and which won). Each file
  served from a pack MUST be traceable to its pack in the log, at least in a debug level.
- **FR-013**: The same pack MUST work on every supported build (retail PC 1.0 and sa_modern) without
  changes. On a build where a file kind can't be intercepted, that kind MUST be reported as
  unavailable (in the window and the session log), never silently ignored (constitution III).
- **FR-014**: With no packs and no mod files, the game MUST behave exactly as without the resource
  layer.
- **FR-015**: On retail builds the resource layer MUST only use hooks at the start of functions and
  data named in the symbols file (constitution VIII); on sa_modern every game-source change MUST
  name that hook equivalent.
- **FR-016**: Each mod folder in modloader's folder (`modloader/`, next to `mods/`) MUST be an entry in
  the same list, served by the same rules; the first time it's listed it MUST take modloader.ini's
  priority order and be off if modloader.ini ignores it. Files in it gtasamf doesn't serve MUST be
  counted (shown and logged), not reported one by one. When modloader itself is installed, gtasamf
  MUST leave that folder to it, and say so in the log.
- **FR-017**: A pack's `.img` files MUST be read as containers: each entry is served by name as a loose
  file of that name would be (an entry of a `player.img` as clothes), read from inside the archive. Inside
  one entry, a loose file MUST win over an archive's entry of the same name, and archives MUST rank as the
  game registers them: `gta3.img`, then `gta_int.img`, then the order of the entry's `IMG` loader lines,
  then the rest; an archive entry another file wins over MUST be counted, not reported one by one.

### Key Entities

- **Resource pack**: a folder of game files in the resource packs folder; its name, author, version
  and description (from its optional description file, else its folder name), and its files.
- **Mod files**: the game files a mod carries in `mods/<id>/resources/`; an entry in the priority list tied to its mod.
- **Priority list**: the ordered entries (packs and mods' files), each on or off, saved between
  runs.
- **Sound or track override**: one sound in a bank or one track in a stream, identified by the
  bank or stream and its position in it, supplied by an entry.
- **Override**: a file name the game asks for, mapped to the entry that supplies it under the
  current order (or to the game's own file).
- **Conflict**: a file name that more than one enabled entry has; which entry won.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: A player installs a texture pack and sees it in game in under 2 minutes, with no tool
  and no change to the game's files (copy the folder, start: a new pack is on).
- **SC-002**: With two packs sharing files, reordering them changes which copy the game uses in 100%
  of cases, live for textures and models once they're reloaded, otherwise after one restart.
- **SC-003**: With 10 packs and 10,000 files in total, the game starts at most 3 seconds slower than
  with none, and frame times don't grow by more than 1 ms on average from file lookups.
- **SC-004**: The same pack folder gives the same result on retail PC and on sa_modern (the
  replaced textures and models look the same on both).
- **SC-005**: After any session with packs, the game's own files are byte-for-byte unchanged.
- **SC-006**: A player can tell from the window, for any pack, which of its files are in use and
  which are overridden by a pack above it.

## Assumptions

- **The resource packs folder** sits next to the mods folder (in the game folder on retail, in the
  user folder on sa_modern), so the same pack folder works on both; its exact name is a plan
  decision.
- **Layout inside a pack**: any folders; visual files by name, clothes in `player.img/`; audio as
  `<PAK>/Bank_N/sound_N.(wav|ogg)` and `<PAK>/Track_N.(ogg|wav)` anywhere (contracts/pack-format.md).
  modloader's mod folders work as they are.
- **Data files are out of scope** for now (a later spec): so adding new game content (a new vehicle
  model with its own ID, which needs the data files that declare it) isn't possible through a pack
  yet; a pack replaces and adds assets the game's own data already names.
- **Content isn't validated**: a pack's files are served as they are.
- **Archives as packs**: packs are plain folders; packs shipped as archive files (zip, img) are out
  of scope.
- **PS2 and Android** builds aren't supported by gtasamf yet; the design shouldn't rule them out.
- The rest of issue #14 (and other items there) is out of this spec; the issue stays open.
