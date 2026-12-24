# Feature Specification: Entry Hooks from the Symbols File (ASI Deployments)

**Feature Branch**: `004-asi-symbol-hooks`

**Created**: 2026-12-23

**Status**: Draft

**Input**: User description: "for asi deployments only, we should make use of the symbols file to hook the functions so we can do things before anything there runs"

## Clarifications

### Session 2026-12-23

- Q: What does "do things before anything there runs" mean? → A: Entry hooks: at the start of each
  hooked game function, framework code runs before that function's own code; the function then
  runs unchanged.
- Q: Which game functions does this first hooking feature hook? → A: One hook point per lifecycle
  phase the constitution names (game-init, per-frame, game-shutdown), so later features and mods
  have defined phases.

## Overview

Spec 003 gives the core on the ASI path (retail PC, no source access) the address of every game
function the game build's symbols file names. This feature uses it: the core hooks game functions
by name so that framework code runs **before** the game's own code in them. It is the first
feature that changes game code in memory, so it also brings the central hook registry the
constitution requires (Principle IV): every hook is recorded, attributable, and removable.

**ASI deployments only.** On sa_modern (spec 002) the game calls into the core itself, so nothing
is hooked there. Under Principle VIII, a "before" hook here has the same shape as a call into the
core at the start of the same function in a game whose source can be changed, so later features
can offer one behaviour on both.

**Components touched**: core (hook registry, hook installation, the hook points this feature
defines, reporting). The entrypoint (ASI loader), the loader↔core ABI and the embedded core are
unchanged. No host interface or mods yet.

**Platforms affected**: PC retail 1.0 US (compact), `pc-win32-x86`, through an ASI loader.

**Capability status per platform**:

| Platform / build | Entry hooks |
|---|---|
| PC 1.0 US (compact), ASI path, symbols loaded | supported (after this feature passes verification) |
| PC 1.0, symbols unavailable (003) | unavailable: every hook reported as not installed |
| Other PC builds | none: the core refuses before symbols (001) |
| sa_modern (embedded) | not applicable: the game calls the core directly |

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Framework code runs before a game function's own code (Priority: P1)

A player runs retail PC 1.0 with gtasamf and the game's symbols file installed. When the game calls
one of the functions this feature hooks, the framework's code runs first, then the game's
function runs exactly as it would have. The player sees no difference in the game; the session log
shows each hook installed and that the framework ran when the game reached it.

**Why this priority**: Every later capability on retail (events for mods, game-state access at the
right moment) needs a way to run framework code at chosen points in the game. Without it nothing
on the ASI path can react to the game.

**Independent Test**: Install the framework with symbols on PC 1.0, start the game, start a new
game, play a few seconds and quit. The session log shows the three hook points installed with
their function names, game-init run once, per-frame run every frame, game-shutdown run once, and
the game behaves as without gtasamf.

**Acceptance Scenarios**:

1. **Given** PC 1.0 with symbols loaded, **When** the core starts, **Then** each hook point is
   installed on the function the symbols file names for it, and the log records one line per hook
   with the function's name, its address and `installed`.
2. **Given** an installed hook, **When** the game calls the hooked function, **Then** the
   framework's code runs before any of that function's own code, and the function then runs with
   its original arguments and returns its own result to its caller.
3. **Given** installed hooks, **When** the player starts a new game, plays and quits, **Then**
   game-init ran before the game set up the new game, per-frame before each frame's update, and
   game-shutdown before the game tore it down, and the game looks and behaves the same as without
   gtasamf.

---

### User Story 2 - A hook that can't be installed safely is skipped and reported (Priority: P2)

The function a hook needs is missing from the symbols file, is ambiguous, or its first
instructions aren't what the core can safely move aside. The core installs nothing for that hook,
records why, marks that hook point's capability unavailable, and the game runs normally. Other
hooks are unaffected.

**Why this priority**: A wrong patch crashes the game or corrupts it silently. Refusing must always
be the safe outcome (Principles III and IV).

**Independent Test**: Start the game with a symbols file missing one hooked function, then with
one whose entry for a hooked function points at the wrong place. Each time the log names the
hook, says why it wasn't installed, the other hooks are installed, and the game reaches the menu.

**Acceptance Scenarios**:

1. **Given** symbols are unavailable (003), **When** the core starts, **Then** no hook is
   installed, each hook point is reported unavailable with that reason, and the game runs normally.
2. **Given** a hooked function's name is missing or ambiguous in the symbols file, **When** the
   core starts, **Then** that hook alone is not installed and is reported with the lookup result.
3. **Given** a hooked function's first bytes aren't ones the core recognises as safe to move,
   **When** the core starts, **Then** that hook alone is not installed, game code is left byte for
   byte as it was, and the log says so.

---

### User Story 3 - Every hook is removed cleanly when the framework stops (Priority: P3)

When the framework stops (the game exits, or the core is shut down), every hook it installed is
removed and the game's code is exactly as it was before the framework touched it.

**Why this priority**: Principle IV requires hooks to be removable and shutdown to restore patched
code. It also makes the registry trustworthy for later features that unload mods.

**Independent Test**: In a test process, install the hooks, compare the hooked code with the
original, remove them, and compare again: identical. In game, the shutdown log lists every hook
removed.

**Acceptance Scenarios**:

1. **Given** installed hooks, **When** the core stops, **Then** every hook is removed, each
   function's code is byte-identical to before, and the log records each removal.
2. **Given** a hook that failed to install, **When** the core stops, **Then** nothing is done for
   it and nothing is reported as removed.

---

### Edge Cases

- **The game is running a hooked function, on any thread, while the hook is installed or
  removed**: installation and removal must never leave a half-written instruction that a game
  thread can execute.
- **A hooked function already ran before the core started** (the ASI loader loads the core after
  the game began): its earlier calls are missed. The log shows the hook's call count, so a hook
  point that never fired is visible.
- **The framework's code fails inside a hook** (an exception or a fault): it is contained,
  attributed to that hook and logged, and the game's function still runs.
- **The same function is named by two hook points**: each game function belongs to at most one hook
  point. A second point naming a function that is already hooked is refused (`duplicate-target`),
  and the first keeps working. (No two of this feature's points share a function.)
- **Another program (another ASI, an overlay, a debugger) already changed the function's first
  bytes**: the bytes aren't the ones the core expects, so the hook isn't installed (User Story 2).
- **Recursion**: a hooked function called again from inside its own hook, or from the framework's
  code, doesn't loop forever.

## Requirements *(mandatory)*

### Functional Requirements

**Scope**

- **FR-001**: Hooks MUST only be installed on the ASI path (the PC core DLL), and only when the
  build is `supported` and symbols are loaded (003). The embedded core MUST contain no hooking code.
- **FR-002**: This feature MUST provide one kind of hook: **before** (entry) hooks, where framework
  code runs at the start of a game function before that function's own code, and the function
  then runs unchanged with its original arguments and result. "After" and "instead" hooks are
  out of scope.
- **FR-003**: The hook points this feature installs MUST be a fixed, documented list, each naming
  the game function by its linker name in the symbols file. This feature MUST hook one point per lifecycle phase the constitution names
  (Principle IV): **game-init** (the game setting up a new or loaded game), **per-frame** (each
  frame of the game's update) and **game-shutdown** (the game tearing a game down). The plan picks
  the game function for each from the symbols file and documents it. ("load" is the core's own
  start, which needs no hook.)

**Resolving and checking**

- **FR-004**: A hook's target address MUST come only from a `found` symbol lookup (003). A
  `missing`, `ambiguous` or `unavailable` lookup MUST leave that hook uninstalled.
- **FR-005**: Before changing any byte, the core MUST check the target lies in the game's
  executable code and that its first instructions are ones it can relocate safely; otherwise that
  hook MUST NOT be installed and no byte of the function may change.
- **FR-006**: Hooks MUST be installed and removed so that no game thread can ever execute a
  partly written instruction.

**Registry and safety (Principle IV)**

- **FR-007**: Every hook MUST be installed through a single registry in the core that records,
  for each: the hook point, the function name and address, the original bytes, its state
  (installed / not installed + reason / removed) and how to remove it. No other core code may
  change game code.
- **FR-008**: The registry MUST remove every installed hook when the core stops, restoring each
  function's original bytes exactly.
- **FR-009**: A failure inside the framework's code run by a hook MUST be contained, attributed to
  that hook and logged once, and the game's function MUST still run.
- **FR-010**: Hook failures (not installed) MUST NOT stop the game or change the start-up outcome:
  the core stays `ready`, with the affected hook points reported unavailable (Principle III).

**Reporting**

- **FR-011**: The session log MUST record one line per hook point at start-up (installed, with
  name and address; or not installed, with the reason) and, at shutdown, each hook's removal and
  how many times it ran.

**Verification**

- **FR-012**: Automated checks MUST prove, without the game, that before hooks run first and the
  hooked function then behaves identically, that unsafe or unresolved targets are refused with no
  byte changed, and that removal restores the original bytes.
- **FR-013**: The PC verification procedure MUST gain in-game steps for this feature: hooks
  installed and firing on PC 1.0, the game unchanged to the menu and back, the failure cases, and
  clean removal at exit.

### Key Entities

- **Hook point**: a named place this feature hooks: the game function's linker name and what the
  framework does there.
- **Hook**: an installed (or refused) hook point on this run: target address, original bytes,
  state, reason when not installed, call count.
- **Hook registry**: the core's single record of every hook, used to install, report and remove
  them.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: On PC 1.0 with symbols, 10 out of 10 launches install all three hook points; in each,
  starting a new game fires game-init once, per-frame once per frame of play (its call count never
  exceeds, and is at least 98% of, the increase of the game's own frame counter between its first
  and last call: that counter also ticks on menu and loading frames, research R8), and
  quitting the game fires game-shutdown, and the game exits cleanly.
- **SC-002**: The game's code is byte-identical to the original after the core stops, in every
  run checked: in game, by the core reading each hooked function's first bytes back and comparing
  them with those it read before hooking; in the automated tests, byte for byte.
- **SC-003**: The framework's code at a hook point that fires every frame costs no more than 0.1 ms
  a frame on the verification machine.
- **SC-004**: Each failure case (symbols unavailable, name missing, ambiguous, unrecognised first
  bytes) leaves its hook uninstalled with the reason logged, changes no game byte for it, and the
  game reaches the menu in 100% of runs.
- **SC-005**: No game code is changed outside the registry: the automated guard finds no other
  code that writes to game memory.

## Assumptions

- Symbols come from 003: the game build's symbols file, checked against the running exe. This
  feature builds on 003 being merged.
- The three phases happen after the main menu (when a game is started and quit), so they are
  reached even with an ASI loader that loads the core late.
- The ASI loader decides when the core starts. Through `dinput8.dll` it loads after the game's early
  initialisation (003's S2 found the draw distance already applied); hooks on code that runs
  before that would need an earlier-loading ASI loader and are out of scope. The verification
  records which loader was used.
- Retail 1.0 is 32-bit x86 code at a fixed base; the functions hooked here start with ordinary
  compiler-generated instructions.
- This feature replaces 001's blanket "no game memory writes" guard with a narrower one: only the
  registry may write game code (Principle IV). 001's V10 (a dump of the code section) can't be
  rerun (its tool is gone); SC-002's read-back check takes its place for the hooked functions.
- Mods, the host interface and events for mods are out of scope; later features build on the
  registry.
- The embedded path (sa_modern) is out of scope: the game calls the core itself (spec 002), and
  Principle VIII keeps the two equivalent when a feature needs a call there.
