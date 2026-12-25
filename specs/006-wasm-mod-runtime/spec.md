# Feature Specification: WebAssembly Mod Runtime and the First Modding API

**Feature Branch**: `006-wasm-mod-runtime`

**Created**: 2026-12-24

**Status**: Draft

**Input**: User description: "The embedded WebAssembly mod runtime and the first version of gtasamf's modding API (host interface): mods are .wasm modules that call the host interface instead of touching the game, so the same .wasm works on every game version and platform gtasamf supports (retail PC through the ASI path, sa_modern on every target). It covers loading mods from a mods folder, enabling and disabling them (the Mods window becomes real instead of the mockup), containing a failing mod, and a first versioned host interface sized for the simple tier of issue #11 (ExGangWars, Collectibles on Radar, Achievements.SA): game lifecycle and per-frame events, reading game state such as the player and the mission script's variables, radar blips, a page in the game's menu, a mod's settings, textures and saved data, plus a debug menu that belongs to the API itself rather than being a mod."

## Clarifications

### Session 2026-12-24

- Q: When does enabling or disabling a mod in the Mods window take effect? → A: Immediately:
  disabling unloads the mod and removes what it added; enabling loads it during play and tells it
  whether a game is already running.
- Q: Which languages does v1 support, and who provides the interpreters? → A: C, C++, Rust, Lua and
  JavaScript. Lua and JavaScript run as language runtimes gtasamf ships as WebAssembly modules (one
  instance per script mod, same sandbox and limits), not inside each mod and not natively
  (constitution amended to v2.4.0).
- Q: Where is the mods folder? → A: `mods` next to the game on retail (`<game folder>\mods`), and
  `mods` in the user folder on sa_modern; not inside gtasamf's own folder, which would confuse
  players. gtasamf's own files stay in `gtasamf`.
- Q: Where does a script mod's code live? → A: Inside its module file (packed by a gtasamf tool),
  not as loose files; the only exception is an explicit developer mode where loose scripts override
  the packed ones, for iterating on changes.
- Q: How may gtasamf change the retail game? → A: Only by hooks at the start of functions the
  symbols file names (before, after, or replacing the function) and by named data; never by patching
  inside a function or changing other code bytes.
- Q: Where does a mod's page (the Achievements port's list) live in version 1? → A: In gtasamf's
  own window. A page in the game's front-end menu needs, on retail, relocating the menu-screen
  table and patching code references the symbols file can't express; it comes in a later feature.

## Overview

gtasamf exists so that one mod works on every build of San Andreas it supports. Until now it has
only started, identified the game, hooked its lifecycle and shown its own window (001–005). This
feature makes it run mods:

1. **Mods are WebAssembly modules or scripts** (constitution Principles I and VII, v2.4.0):
   compiled mods in C, C++ or Rust, or script mods in Lua or JavaScript that run in language
   runtimes gtasamf ships as WebAssembly modules. A mod never sees the game's memory, addresses or
   symbols. It calls gtasamf's **host interface**, and gtasamf maps
   each call to the build it is running on: the symbols file on retail PC, the embed calls on
   sa_modern. The same mod file works on both.
2. **A mods folder**: players install a mod by putting it in gtasamf's mods folder. gtasamf finds
   it, checks it, and loads it if it is enabled.
3. **The Mods window becomes real**: the mockup from 005 is replaced by the installed mods, each
   with its name, author, version, state, and an enable/disable toggle that is remembered.
4. **Containment**: a mod that fails (a bad file, an incompatible version, a crash inside the
   mod, or running too long) is stopped, disabled and reported. The game and the other mods carry
   on.
5. **The first host interface (version 1)**, sized for the simple tier of issue #11: what
   ExGangWars, Collectibles on Radar and Achievements.SA need from the game, plus the
   framework's own debug menu, which mods use to expose variables and actions.

The three simple-tier mods, rewritten as WebAssembly mods against version 1, are the proof that
it works.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Install and run a mod (Priority: P1)

A player downloads a mod, puts it in gtasamf's mods folder and starts the game. The mod runs: it
reacts to the game starting and to each frame, and what it does is visible in play. The same mod
file works on retail PC and on sa_modern.

**Why this priority**: running a mod is the whole point of the framework. Everything else builds
on it.

**Independent Test**: install a reference mod that logs each lifecycle event and shows a value
from the game state; start the game on retail PC and on sa_modern with the same file; the session
log shows the mod loaded, and its events and readings, on both.

**Acceptance Scenarios**:

1. **Given** a valid mod in the mods folder, **When** the game starts, **Then** the session log
   records the mod found, checked and loaded, with its name, version and the host interface
   version it targets.
2. **Given** a loaded mod that subscribes to the game-start and per-frame events, **When** a game
   is started and played, **Then** the mod receives the game-start event once and the per-frame
   event every frame.
3. **Given** the same mod file, **When** it is run on retail PC and on sa_modern, **Then** it
   behaves the same on both without being rebuilt.

---

### User Story 2 - Manage mods in the Mods window (Priority: P1)

A player opens gtasamf's window (F10) and sees the mods that are installed: name, author, version,
description, and whether each one is running, disabled, or failed (and why). They disable a mod
and enable another; the choice is remembered on the next start.

**Why this priority**: players need to see what is installed and control it without editing
files; this replaces the mockup players already see.

**Independent Test**: with two mods installed, disable one in the window, restart the game: it is
listed as disabled and doesn't run; enable it again: it runs after the change takes effect.

**Acceptance Scenarios**:

1. **Given** installed mods, **When** the player opens the Mods window, **Then** every mod in the
   mods folder is listed with its name, author, version, description and state.
2. **Given** a running mod, **When** the player disables it, **Then** it stops running and stays
   disabled on later starts until re-enabled.
3. **Given** a mod that failed to load or was stopped, **When** the player opens the Mods window,
   **Then** it is shown as failed with a one-line reason.

---

### User Story 3 - A failing mod never takes the game down (Priority: P1)

A player installs a mod that is broken: the file is damaged, it targets a host interface version
gtasamf doesn't offer, it crashes inside its own code, or it loops forever in a callback. The game
keeps running, the other mods keep working, and the broken mod is disabled and reported.

**Why this priority**: mods are third-party code; without containment one bad mod ruins the game
for everyone (constitution Principle IV).

**Independent Test**: install, together with a working mod, test mods that (a) are not valid
modules, (b) target an incompatible interface version, (c) trap during a callback, (d) run past
the time limit; each is reported and disabled; the working mod and the game are unaffected.

**Acceptance Scenarios**:

1. **Given** a mod file that is not a valid module, **When** mods are loaded, **Then** it is
   rejected, logged with the reason, shown as failed, and the other mods load.
2. **Given** a mod that targets an incompatible host interface version, **When** mods are loaded,
   **Then** it is rejected with a message naming the version it wants and the versions offered.
3. **Given** a running mod that traps or exceeds its time limit in a callback, **When** that
   happens, **Then** the mod is stopped and disabled for the session, the fault is logged once
   with the mod's name and what it was doing, and the game and other mods continue.

---

### User Story 4 - Mods use the game through version 1 of the host interface (Priority: P2)

A mod author writes a mod against host interface version 1 and can do what the three simple-tier
mods of issue #11 need: react to the game's lifecycle, read the player's state and the mission
script's variables, read gang territories and change the gang-war rules, place radar blips, show a page in
gtasamf's window, keep settings, use its own textures, and save its progress. Where something isn't
available on a build, the mod can ask and gets a clear answer instead of a silent failure.

**Why this priority**: the host interface is what makes mods useful; sizing it by three real mods
keeps it small and grounded.

**Independent Test**: the three simple-tier mods (ExGangWars, Collectibles on Radar,
Achievements.SA), rewritten as WebAssembly mods against version 1, run and behave like the
originals on retail PC and on sa_modern.

**Acceptance Scenarios**:

1. **Given** the ExGangWars port, **When** the player provokes a gang war against a gang other than
   the Ballas or Vagos, **Then** the war starts and plays out as with the original mod.
2. **Given** the Collectibles on Radar port, **When** the player plays, **Then** the uncollected
   tags, snapshots, horseshoes, oysters and unique stunt jumps nearby show on the radar, the
   nearest of each kind always shows, and collected ones disappear.
3. **Given** the Achievements.SA port, **When** the player completes something an achievement
   tracks, **Then** it unlocks, shows a notification, appears on the mod's page in the game's
   menu, and stays unlocked after restarting the game.
4. **Given** a host function a build can't provide, **When** a mod asks whether it is available,
   **Then** it gets "unavailable" and the call itself returns a defined error, never fabricated
   data.

---

### User Story 5 - The framework's debug menu (Priority: P3)

A mod author (or a player) opens the debug menu in gtasamf's window. Mods register variables and
actions in it (a number, a toggle, a button), grouped under the mod's name; the author can watch
and change them while playing without writing any UI.

**Why this priority**: every mod benefits from it, and it belongs to the framework rather than to
any one mod; it is not needed for the three ports to work.

**Independent Test**: a reference mod registers an integer, a toggle and an action; they appear
in the debug menu under the mod's name; changing the integer is seen by the mod; pressing the
action runs it.

**Acceptance Scenarios**:

1. **Given** a mod that registers debug variables and actions, **When** the debug menu is opened,
   **Then** they are listed under the mod's name with their current values.
2. **Given** a registered variable, **When** the player changes it, **Then** the mod sees the new
   value on its next frame.
3. **Given** a mod that is disabled or stopped, **When** the debug menu is opened, **Then** its
   entries are gone.

---

### Edge Cases

- **No mods folder, or an empty one**: the game runs as before; the Mods window says no mods are
  installed and where the folder is.
- **Loose scripts next to a packed script mod without developer mode**: ignored; only the module's
  scripts run.
- **Two mods with the same identifier**: the second is rejected as a duplicate; both are listed,
  one as failed with the reason.
- **A mod's own files missing** (a texture or data file it names): the call that needs it returns
  an error; the mod is not stopped for it.
- **A mod enabled or disabled during play**: it takes effect at once (FR-008): disabled mods are unloaded and
  cleaned up; enabled mods are loaded and told a game is already running.
- **The symbols file is missing on retail PC**: the runtime still loads mods, but every host
  function that needs the game reports "unavailable"; mods are told, not crashed.
- **A mod that registers many radar blips, mod pages or debug entries**: limits per mod apply
  (FR-021); past them the call returns an error.
- **A mod's saved data is damaged**: the mod gets an error when reading it and starts from empty;
  the damaged file is kept aside, not overwritten silently.
- **Game restart** (load a save from the pause menu): mods get the game-shutdown and game-start
  events again; their blips and mod pages are cleared and re-created by them.

## Requirements *(mandatory)*

### Functional Requirements

**Mods and the runtime**

- **FR-001**: gtasamf MUST run two kinds of mods, and only those: **compiled mods** (WebAssembly
  modules, written in C, C++ or Rust) and **script mods** (Lua or JavaScript scripts). It MUST NOT
  load native mod code or run scripts natively (constitution I and VII, v2.4.0).
- **FR-001a**: gtasamf MUST ship one **language runtime** for Lua and one for JavaScript, each a
  WebAssembly module, so script mods don't carry an interpreter. Each script mod MUST run in its
  own instance of its language's runtime, with its own memory, under the same limits,
  containment and host interface as a compiled mod.
- **FR-002**: A mod MUST be a folder in the mods folder holding its module (for a compiled mod its code; for a
  script mod its packed scripts, language and entry script, FR-002a), which also declares the host
  interface version it targets, a metadata file with the display fields (identifier, name, author,
  version, description) and,
  optionally, its own files (textures, data). The mods folder MUST be a folder named `mods` next to the
  game on retail PC (`<game folder>\mods`) and in the user folder on sa_modern
  (`<user folder>/mods`), where players expect it. gtasamf's own files (the session log, the
  enabled states, each mod's settings and saved data) stay in its `gtasamf` folder.
- **FR-002a**: A script mod's scripts MUST be distributed inside its module file, not as loose files
  on disk; gtasamf MUST read a script mod's code only from its module, except in developer mode
  (FR-002b). gtasamf MUST provide a tool that packs a folder of scripts into that module, needing no
  compiler.
- **FR-002b**: gtasamf MUST offer a **developer mode**, off by default and turned on explicitly by the
  player (a setting or an environment variable). In developer mode a script mod's loose scripts in
  its folder override the ones inside its module, and a mod folder with loose scripts but no module
  loads from them; disabling and re-enabling the mod reloads its scripts. The session log and the
  Mods window MUST say when developer mode is on and which mods use loose scripts.
- **FR-003**: The same mod folder MUST work unchanged on every supported build: retail PC through
  the ASI loader and sa_modern on every target.
- **FR-004**: gtasamf MUST check each mod before running it: complete metadata, a host interface
  version compatible with the one offered (same major, minor not newer), and, for a compiled mod, a
  valid module using only the supported WebAssembly feature set (documented) and only imports the
  interface defines; for a script mod, a supported language and its entry script present. A script
  that fails to compile is reported like any other load failure. A mod that fails any check MUST NOT run.
- **FR-005**: Mods MUST be loaded in a deterministic order (by identifier) and each MUST receive
  the lifecycle events: loaded, game-start, per-frame, game-shutdown, and unloading.
- **FR-006**: Mod callbacks MUST run on the game's main thread, one at a time; every host function
  MUST declare the lifecycle phases it is valid in, and a call outside them MUST return a defined
  error.

**Managing mods**

- **FR-007**: The Mods window MUST list every mod found in the mods folder, with name, author,
  version, description and state (running, disabled, failed with a reason), replacing the mockup.
- **FR-008**: The player MUST be able to enable and disable each mod from the Mods window. The
  choice MUST be remembered across starts. The change MUST take effect immediately: disabling
  unloads the mod at once and removes what it added (FR-012); enabling loads it during play, and
  it gets the loaded event and, if a game is running, the game-start event, so it can tell it
  started mid-game.
- **FR-009**: Newly installed mods MUST start enabled.

**Containment**

- **FR-010**: A fault inside a mod (a trap, a call with invalid arguments that the interface
  defines as fatal, or a callback exceeding its time limit) MUST stop that mod, disable it for the
  session, be logged once with the mod and the callback, and show the mod as failed. It MUST NOT
  stop the game or other mods (constitution IV).
- **FR-011**: Each mod MUST have limits on memory and on time per callback, documented; exceeding
  them is a fault (FR-010).
- **FR-012**: A stopped or disabled mod MUST leave nothing behind: its radar blips, mod pages,
  debug entries and subscriptions MUST be removed.
- **FR-013**: Mods MUST NOT reach the game, the file system, the network or other processes except
  through host functions; file access MUST be limited to the mod's own folder (read) and its own
  saved data (read and write).

**Host interface version 1**

- **FR-014**: The host interface MUST be versioned (major.minor), defined in one
  machine-readable definition, and documented per function and event: purpose, valid phases,
  threading, and availability per build (constitution V).
- **FR-015**: Every host function MUST be queryable for availability on the running build, and a
  function unavailable on a build MUST return a defined error, never fabricated data
  (constitution III).
- **FR-016**: Game handles (the player, blips, mod pages) MUST be opaque values checked on every
  use; mods MUST NOT receive addresses (constitution VII).
- **FR-017**: Version 1 MUST offer what the simple tier needs:
  - the lifecycle and per-frame events (FR-005), and the game's time and frame counter;
  - the player: position, health, armour, money, wanted level, the vehicle they are in;
  - the mission script's global variables, read by index (what Achievements.SA tracks);
  - the game's statistics, read by identifier;
  - gang territories and wars: each zone's owner and gang densities (read), and the war rules (which
    gangs can be fought, defensive wars anywhere, how the map colours territories; what ExGangWars
    changes). Version 1 changes the rules, not zones directly;
  - collectibles: the position, kind and collected state of each tag, snapshot, horseshoe, oyster
    and unique stunt jump;
  - radar blips: add at a position with a standard icon or a colour, move, remove; optionally
    always shown at the radar's edge;
  - a page of its own in gtasamf's window (005's UI) with a title, lines of text and its textures,
    which the mod updates (a page in the game's own front-end menu comes in a later feature);
  - short on-screen notifications;
  - the mod's own textures, loaded from its folder by name, for its mod page and notifications;
  - the mod's settings (named values with defaults, kept between starts) and its saved data (a
    blob, kept between starts);
  - a log line attributed to the mod in the session log;
  - the debug menu (FR-019).
- **FR-018**: Bindings for every v1 language MUST be provided, generated from the single definition
  (constitution II): a C/C++ header, a Rust crate, and the Lua and JavaScript libraries built into
  their runtimes. Each MUST expose the same functions and events, with no added semantics, and each
  language MUST have at least one conformance reference mod (constitution VI).

**Debug menu**

- **FR-019**: gtasamf's window MUST offer a debug menu where mods register integers, decimals,
  toggles, text values and actions, grouped by mod; changes are seen by the mod on its next frame;
  actions run the mod's callback.
- **FR-020**: The debug menu MUST also show the framework's own state: the loaded mods and their
  state, and each mod's time per frame.

**Limits and diagnostics**

- **FR-021**: Each mod MUST have documented limits on radar blips, mod pages, debug entries,
  textures and saved-data size; a call past a limit returns an error.
- **FR-023**: On retail PC, everything gtasamf needs from the game MUST be done by hooks at the
  **start of functions named in the symbols file** (running before the function, after it, or
  instead of it with a reimplementation from the decompilation) and by reading or writing **data
  named in the symbols file**. gtasamf MUST NOT patch instructions inside a function's body or change
  code bytes anywhere else, and MUST NOT need a game feature that only such a patch could provide
  (constitution III and VIII).
- **FR-022**: The session log MUST record, for each mod: found, checked (and why it failed),
  loaded, enabled or disabled, faults, and unloading, plus a summary at shutdown with each mod's
  time per frame (average and maximum).

### Key Entities

- **Mod**: a folder in the mods folder: code (a module, or scripts), metadata, own files. Compiled or script. Identified by its identifier.
  State: found → checked → running / disabled / failed (reason).
- **Mod metadata**: identifier, name, author, version, description, from `mod.ini`; the language (script mods) and
  the targeted host interface version come from the module (in developer mode, from `mod.ini`).
- **Language runtime**: a WebAssembly module gtasamf ships for one scripting language (Lua,
  JavaScript), instantiated once per script mod.
- **Host interface**: the versioned set of host functions (game calls) and events (callbacks)
  mods can use; one definition, documented per function.
- **Mod settings**: named values with defaults per mod, plus each mod's enabled state; kept
  between starts.
- **Saved data**: one blob per mod, kept between starts.
- **Game handle**: an opaque reference to something in the game (the player, a blip, a mod page)
  valid only for the mod that made or got it, while it exists.
- **Debug entry**: a variable or action a mod registers in the debug menu.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: The three simple-tier mods of issue #11, ported as mods (ExGangWars in C++, Collectibles
  on Radar in Lua, Achievements.SA in JavaScript), each packaged once as one module,
  run from the same files on retail PC and on sa_modern (every target the session can run: Linux
  and Windows) and match the original mods' behaviour in the acceptance scenarios of User Story 4.
- **SC-002**: With up to 10 mods loaded, every one doing its per-frame work, the game's frame time
  grows by no more than 1 ms on average on the reference laptop, and each mod's time per frame is
  reported.
- **SC-003**: In a test with one working mod and four broken ones (invalid, incompatible, trapping,
  looping), the game never crashes or hangs, the working mod keeps working, and each broken one is
  reported with its reason, in 10 out of 10 runs.
- **SC-004**: A player can install a mod by copying one folder, and enable or disable it from the
  Mods window in under 10 seconds, without editing any file.
- **SC-005**: Every host function and event of version 1 is documented with its phases, threading
  and availability per build, and the conformance reference mods pass on the host test harness
  and on every supported build.
- **SC-006**: Starting the game with mods loads them without a noticeable delay: no more than
  1 second added to the start for 10 mods.

## Assumptions

- **Scope**: retail PC (1.0 US compact, ASI) and sa_modern on every target, as 003–005. Android,
  PS2 and other retail builds come later; the interface is designed so they can be added without
  breaking mods (constitution III and V).
- **Interface version**: this feature defines version 1.0 of the host interface. Later features
  add to it in minor versions.
- **Guest languages**: v1 supports C and C++ and Rust (compiled mods) and Lua and JavaScript (script
  mods, through language runtimes gtasamf ships, constitution v2.4.0). Others come later.
- **The ports**: the three simple-tier mods are rewritten (MIT and Apache-2.0 licences allow it),
  keeping their behaviour; they become the first reference mods beyond the conformance ones.
- **Mission-script variables**: San Andreas' main mission script is the same on the builds in
  scope, so global variable indices mean the same thing on them; a build where they differ reports
  the function as unavailable.
- **Saved data**: kept per mod, not per savegame slot, for this feature (Achievements.SA keeps its
  progress across saves).
- **The debug menu** lives in gtasamf's window (005's UI); it is not a mod.
- **Not in this feature**: a page in the game's own front-end menu, mods installing hooks of their own (constitution IV forbids it), mods
  calling each other, downloading mods, the medium and complex tiers' needs (world objects,
  vehicles, rendering, scripts, file replacement), and Android/PS2.

## Dependencies

- 003 (the symbols file), 004 (lifecycle hooks and the hook registry), 005 (the UI and its panels,
  the Mods window to replace, the embed API for sa_modern).
- sa_modern: new embed calls where the game must call gtasamf for something version 1 needs (for
  example its menu or radar), each with its retail hook equivalent (constitution VIII).
- Issue #11: the simple-tier mods to port.
