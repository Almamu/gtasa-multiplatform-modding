# Feature Specification: The Game's Constants and Enums for Every Mod Language

**Feature Branch**: `007-game-constants`

**Created**: 2026-12-29

**Status**: Draft

**Input**: User description: "Define and export all the const and enums the original game uses so languages can use them instead of re-defining them itself"

## Clarifications

### Session 2026-12-29

- Q: Which of the game's enums and constants go in: every one in the code, or the sets mods deal
  with? → A: **The game-value sets**: what mods deal with (weapons, ped types, vehicle classes,
  stats, gangs, radar sprites, zones, weather, pickups and the like), each set exported in full.
  Engine internals (RenderWare states, audio event IDs, AI task IDs, streaming internals) stay out
  until a host function takes or returns them.
- Q: Should a value be spelled with the game's prefix (`gtasamf::game::WEAPONTYPE_AK47`) or inside
  its set? → A: **Inside its set, without the prefix**: `gtasamf::game::weapon_types::ak47` (C++,
  Rust), `gtasamf.game.weapon_types.ak47` (Lua, JavaScript). Sets and entries in lower case; the
  set's shared prefix (`WEAPONTYPE_`) is dropped from each entry.
- Q: Are model IDs (from the game's data files, 14,832 names on PC 1.0) included? → A: **Yes, loaded
  on demand**: a mod pays for model IDs only when it uses them, so script mods don't each carry
  them.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - A mod uses the game's values by name, grouped by set (Priority: P1)

A mod author writing in C, C++, Rust, Lua or JavaScript needs a weapon type, a ped type, a stat ID
or a radar sprite. Today they look the number up in a decompilation or a wiki and copy it into
their mod as their own constant (006's Achievements port defines sixteen stat IDs and a gang ID
itself). With this feature they write the set and the value's name, from gtasamf's own bindings
(`weapon_types.ak47`, `stats.respect_total`), and get the right value on every platform.

**Why this priority**: It's the feature. Every port so far re-defined game values by hand, and a
wrong copied number is a silent bug that only shows in game.

**Independent Test**: The conformance mod in each language reads a sample of values from every
set through its language's bindings and checks them against the expected numbers; the
Achievements port drops its own stat and gang tables for the exported ones and behaves as before.

**Acceptance Scenarios**:

1. **Given** a C, C++ or Rust mod, **When** it uses an exported game value by name, **Then** it
   compiles to the same number the game uses, with no host call at run time.
2. **Given** a Lua or JavaScript mod, **When** it reads an exported game value by name, **Then**
   it gets the game's number, and the same name gives the same number in every language.
3. **Given** a script mod, **When** it reads a name that isn't in the set, **Then** it gets the
   language's normal "missing" result (`nil` in Lua, `undefined` in JavaScript), not a fault.
4. **Given** any mod built against this version, **When** it runs on retail PC and on sa_modern,
   **Then** every exported value is the same number on both.

---

### User Story 2 - Model IDs by name, paid for only when used (Priority: P2)

A mod spawns or checks for a vehicle, a ped or an object by model. The author writes the model's
name (the Infernus, an AK-47's world model) instead of its number. A mod that never uses model IDs
pays nothing for them.

**Why this priority**: Model IDs are the values mods use most after weapons, but there are 14,832 of
them; loading them into every script mod would cost each one its memory.

**Independent Test**: A script mod that reads one model ID uses no more memory than one that
reads none, beyond a small fixed amount; a compiled mod that uses model names compiles them to
numbers.

**Acceptance Scenarios**:

1. **Given** a script mod that never asks for model IDs, **When** it runs, **Then** its memory use
   is the same as before this feature.
2. **Given** a script mod, **When** it reads a model by name, **Then** it gets the model's ID from
   the game's default data, and only the names it read cost it memory.
3. **Given** a compiled mod that includes the model set, **When** it is built, **Then** only the
   names it uses end up in its `.wasm`.

---

### User Story 3 - Listing a set and naming a value (Priority: P3)

A mod's debug page or log shows "ak47" instead of "30", or walks every weapon type to build a
list. The author asks for a set's entries, or for the name of a number in a set.

**Why this priority**: Useful for UIs, logs and tools, but mods can work without it.

**Independent Test**: A conformance check lists one set in each language and compares the count
and the first and last entries; it asks for the name of a known value and of an unknown one.

**Acceptance Scenarios**:

1. **Given** a set, **When** a mod lists it, **Then** it gets every entry, in the game's order,
   each with its name and value.
2. **Given** a value that two names share in a set, **When** a mod asks for its name, **Then** it
   gets the first name the game defines for it.
3. **Given** a value with no name in the set, **When** a mod asks for its name, **Then** it gets
   "no name" (not an error).

---

### User Story 4 - A maintainer updates the values from the decompilation (Priority: P3)

The decompilation projects name more of the game over time. A maintainer regenerates gtasamf's
copy of the values from a newer revision; the change is one reviewable diff, every language's
bindings follow, and a check fails if a released name was dropped or a value changed.

**Why this priority**: Keeps the values correct and growing without hand edits, the way the
symbols file does for addresses (constitution III).

**Independent Test**: Regenerate from the recorded revision: nothing changes. Remove a released
name in a scratch copy: the check fails and names it.

**Acceptance Scenarios**:

1. **Given** the recorded decompilation revisions, **When** the values are regenerated, **Then**
   the committed definition is unchanged.
2. **Given** a newer revision that renames or drops a name gtasamf released, **When** the values
   are regenerated, **Then** the check fails and lists it, and the old name can be kept as a
   deprecated alias.
3. **Given** a value that differs between platforms, **When** the values are regenerated,
   **Then** the check fails and lists it (it can't be exported as one value).

---

### Edge Cases

- **A value differs between PC, Android and PS2** (for example an enum the Android version
  extended): only values that are the same on every supported build are exported; the others are
  listed in the regeneration report and left out (constitution I).
- **Two names for one value** (the game's aliases, such as a "last" or "count" entry equal to the
  final real value): both names are exported with the same value; asking for the name of the value
  gives the first one.
- **Counts and sentinels** (`MAX_...`, `NUM_...`, `..._NONE = -1`): exported as written, as they
  are part of how the game uses the set.
- **Model IDs that mods or game patches change**: the exported model IDs are the game's default
  data; a mod's added or replaced models aren't in them (Assumptions).
- **A mod targets an older interface version**: it keeps working; the sets it doesn't know about
  are invisible to it. A script mod reading a name added in a later version than its runtime gets
  "missing".
- **A name, once its set's prefix is dropped, starts with a digit or is a word a language
  reserves** (models `711_c` and `8road2`; `char`, `null`, `default`, `float` among the 15,600
  checked): it gets a `_` (before a digit: `_711_c`; after a reserved word: `default_`), the same
  spelling in every language, whichever language reserves it.
- **Two names in a set become the same once the prefix is dropped and they're lower-cased**: the
  regeneration fails and names them, until the set's definition says how to spell one.
- **An entry doesn't start with its set's prefix** (the game's stat names have none, and some
  sets mix a few `NUM_` or `MAX_` counts in): it keeps its whole name, lower-cased
  (`stats.respect_total`, `ped_types.num_gangs`).
- **006's own constants overlap a game set** (`GANG_GROVE` is gang 1 in both): they stay as they
  are; the game set's entry has the same value.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: gtasamf MUST define the game-value sets (Clarifications) once, in one
  machine-readable definition in its repository, each set with its entries' names and values, a
  short description of the set, and where it came from.
- **FR-002**: The definition MUST be generated from the decompilation projects (the PC reference
  first, checked against the others), recording the source project and revision for each set. It
  MUST NOT be hand-edited; a needed manual entry goes in a separate, documented override file
  (constitution III).
- **FR-003**: A value MUST be exported only if it is the same on every build gtasamf supports (today
  PC 1.0 retail and sa_modern, whose game code is the Android version's), as far as the
  decompilations show. Values that differ MUST be left out and listed in the regeneration report.
  Builds not yet supported (PS2) MUST be checked too where their decompilation has the set, and
  their differences reported, so adding that build later shows what changes.
- **FR-004**: Each value MUST be reached through its set: in C++ and Rust as
  `gtasamf::game::<set>::<entry>`, in Lua and JavaScript as `gtasamf.game.<set>.<entry>`, with the
  same set and entry spelling in every language. C, which has no namespaces, MUST spell the same
  path as one name (`GTASAMF_GAME_WEAPON_TYPES_AK47`).
- **FR-004a**: A set's name MUST be lower case with `_` between words, plural where it names a kind
  of thing (`weapon_types`, `ped_types`, `stats`, `radar_sprites`, `models`), stable once released.
  An entry's name MUST be the game's name for it (the enumerator in the decompilation) in lower
  case, without the set's shared prefix (`WEAPONTYPE_AK47` → `ak47`), with the `_` rule for digits
  and reserved words (Edge Cases). The reference MUST show each entry's original game name beside
  it, so code written against the decompilations can be matched.
- **FR-005**: C and C++ mods MUST get every set from gtasamf's guest headers as compile-time
  constants; Rust mods from gtasamf's crate as compile-time constants. Using them MUST NOT add a
  host call.
- **FR-006**: Lua and JavaScript mods MUST get every set through their gtasamf module. Reading a
  name MUST give the same value as in the compiled languages; a missing name MUST give the
  language's "missing" result.
- **FR-007**: Model IDs MUST be a set of their own, kept apart from the others in the compiled
  languages' bindings (a separate header or module). A script mod MUST pay memory only for the
  names it reads; a compiled mod MUST NOT carry the names it doesn't use.
- **FR-008**: Every language MUST offer listing a set's entries in the game's order, and the name
  of a value in a set (the first name, or "no name").
- **FR-009**: The game-value sets MUST be part of the host interface's version: adding sets or
  entries is a MINOR version change; a released name MUST NOT change its value or disappear
  without a deprecation (constitution V). The regeneration check MUST enforce it.
- **FR-010**: The reference documentation MUST list every set and entry with its value and
  description, generated from the definition.
- **FR-011**: The repository MUST NOT contain decompiled game source: only names, values and
  short descriptions (constitution, Legal).
- **FR-012**: The conformance mods MUST check a sample of every set in each language, including
  the model set, listing and value-to-name.
- **FR-013**: 006's Achievements port MUST use the exported stat and gang values instead of its
  own tables, and still pass its checks.

### Key Entities

- **Game-value set**: a named group of related values from the game (weapon types, stat IDs...):
  its stable name, description, source (project, revision, the game's enum or constant group it
  comes from), and whether it's loaded on demand (the model set).
- **Entry**: a name and an integer value in a set, in the game's order; may be an alias (same
  value as an earlier entry); may be deprecated, with its replacement.
- **Regeneration report**: what a regeneration found: added and removed entries, value changes,
  values that differ between platforms and were left out.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: The three 006 ports define no game value of their own (each one they used is
  exported); the Achievements port's stat and gang tables are gone.
- **SC-002**: Every exported value equals the game's value on retail PC and on sa_modern: the
  conformance mods' samples pass on both, in every language.
- **SC-003**: A script mod that doesn't load model IDs uses no more memory than the same mod
  before this feature (within 4 KB); loading the model set and reading one ID takes under 1 ms on
  the PC test laptop.
- **SC-004**: Regenerating from the recorded revisions changes nothing; a dropped or changed
  released name fails the check, naming it, in under a minute.
- **SC-005**: The game-value sets cover at least the weapons, ped types, stats, gangs, radar
  sprites, vehicle types and weather, and every enum the 006 host functions already take or
  return.

## Assumptions

- The PC 1.0 decompilation (gtasa-windows-matching) is the reference, as for the symbols file; the
  Android decompilation (gtasa-android-matching, with DWARF) checks it and gives the original
  names where the PC one invents them. PS2 is checked where its decompilation has the set.
- Model IDs come from the game's default data files, as gtasa-windows-matching's model ID tool
  reads them. Models a mod or a patch adds, and IDs a mod moves, aren't covered; a host function
  that asks the running game for a model by name is a possible later addition, not part of this
  feature.
- The main mission script's globals (the names Achievements uses for `ScriptSpace` indices) are
  not the game's code and are out of scope; so are mission-script opcodes.
- Engine internals (RenderWare, audio events, AI task types, streaming) are out of scope until a
  host function needs one.
- Values are integers; the game's few named floating-point constants, if any are mod-facing, are
  exported as written.
