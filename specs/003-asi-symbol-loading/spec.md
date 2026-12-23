# Feature Specification: Symbols File Loading on the ASI Path

**Feature Branch**: `003-asi-symbol-loading`

**Created**: 2026-12-23

**Status**: Draft

**Input**: User description: "let's start with the symbol file loading for the asi part"

## Clarifications

### Session 2026-12-23

- Q: Does gtasamf ship the symbols file? → A: No. The file varies with the executable, so it comes
  from the game's build: the build that produced the executable writes its symbols file next to it,
  and the core reads that file. gtasamf ships no symbols file.

## Overview

On builds where gtasamf can't change the game's source, the core will reach the game only through
hooks at addresses from that build's address file (constitution Principles III, IV and VIII). This
feature is the first step: on the ASI path (retail PC 1.0, spec 001), the core loads the symbols
file that the game's own build wrote next to the executable. For retail 1.0 that is the file the PC
decompilation project (gtasa-windows-matching) writes for its matching build, which is
byte-identical to the retail executable. The core then knows where every named function and datum
is, before anything is hooked.

The symbols file is the decomp's own output, in its existing format:
- a first comment line naming the build: the exe, the architecture and format, the image base,
  `fixed` or `relocatable`, and the exe's SHA-256;
- then one `address name` line per function or datum, sorted by address. The name is the linker's
  (MSVC-decorated for C++). An optional readable form may follow after a tab.

This feature adds no hooks, no mods and nothing a mod can call. It only loads, checks and reports
symbols, and lets the core look a name up.

**Components touched**: core (the PC DLL's start sequence and a symbol table) and the PC install
instructions (where the game's symbols file goes). gtasamf ships no symbols file. The entrypoint
(the ASI loader) and the loader↔core ABI are unchanged.

**Platforms affected**: PC retail 1.0 (`pc-win32-x86`, the ASI path) only. The embedded path
(sa_modern, spec 002) is unchanged: it calls into the core and needs no addresses.

**Capability status per platform**:

| Platform / build | Symbols |
|---|---|
| PC 1.0 US (compact), ASI path | supported (after this feature passes verification) |
| Other PC builds (catalog `unsupported`/unknown) | none: the core refuses before loading symbols (001) |
| sa_modern (embedded, every target) | not applicable (no hooks, no addresses) |

## User Scenarios & Testing *(mandatory)*

### User Story 1 - The core knows the game's symbols on a supported build (Priority: P1)

A player installs gtasamf on retail PC 1.0 with their ASI loader, as in 001, with the game's
symbols file next to the executable, and starts the game. The core identifies the build, finds the
symbols file next to the executable, checks that it describes this exact executable, loads it, and
records in the session log how many symbols it loaded and which build the file says it is for.
Future features look up game functions and data by name from this table.

**Why this priority**: Every hook and game access the framework will ever make on the ASI path
depends on knowing addresses by name. Without it nothing after bootstrap can be built.

**Independent Test**: Install the ASI and the core on PC 1.0, with the decomp's symbols file for
that executable next to it, start the game, and read the session log. It shows the symbols loaded,
with their count and the file's build identity, and a check that reads a few known game data
through looked-up names gets their known values.

**Acceptance Scenarios**:

1. **Given** a supported PC 1.0 install with the game's symbols file next to the executable,
   **When** the game starts, **Then** the session log records that symbols were loaded, with the
   file's path, the number of symbols and the file's build identity, and the startup outcome is
   `ready`.
2. **Given** symbols were loaded, **When** the core looks up a name that the file lists once,
   **Then** it gets that symbol's address in the running game.
3. **Given** symbols were loaded, **When** the core looks up a name that the file doesn't list,
   **Then** the lookup reports the name as missing, and never returns a guessed address.
4. **Given** symbols were loaded, **When** a verification check reads known data through
   looked-up names (e.g. `CPedGeometryAnalyser::ms_fPedNominalRadius`, 0.35 until play begins), **Then**
   it reads the expected values.

---

### User Story 2 - A missing or wrong symbols file is reported, and the game still runs (Priority: P2)

A player's install is missing the symbols file, or holds one made for a different executable, or
one that is damaged. The core doesn't use it. It records the exact reason in the log, marks every
symbol-dependent capability as unavailable, and the game runs as it does without gtasamf.

**Why this priority**: A wrong address is worse than none: it would corrupt the game. The
framework must never use addresses that might not belong to the running executable.

**Independent Test**: Start the game once each with the symbols file removed, with a symbols file
whose build line names another executable, and with a damaged file. Each session log gives the
specific reason, symbols are reported unavailable, and the game reaches the menu normally.

**Acceptance Scenarios**:

1. **Given** a supported build without the symbols file, **When** the game starts, **Then** the
   log records that symbols are unavailable because the file is missing (with the path looked
   in), and the game runs normally.
2. **Given** a symbols file whose build line names a different executable (another SHA-256),
   **When** the game starts, **Then** no symbol from it is used, the log records the mismatch with
   both identities, and the game runs normally.
3. **Given** a damaged symbols file (a malformed line, a missing or malformed build line, a
   truncated or empty file), **When** the game starts, **Then** no symbol from it is used, the log
   records it as damaged and, for a malformed line, gives its line number, and the game runs
   normally.
4. **Given** a symbols file that exists but can't be read (e.g. no permission, or locked by
   another program), **When** the game starts, **Then** no symbol from it is used, the log records
   it as unreadable with the system error, and the game runs normally.
5. **Given** any of these, **When** the core later asks for a symbol, **Then** every lookup
   reports symbols as unavailable, never an address.

---

### User Story 3 - A newer symbols file from the game's build just works (Priority: P3)

The decomp project names more functions or fixes a name, and its build writes a newer symbols file
for the same executable. A player replaces the file next to the executable with the newer one.
The core loads it with no gtasamf update, and the log shows the new symbol count.

**Why this priority**: The file belongs to the game's build and will be refreshed far more often
than gtasamf. The core must follow the decomp's format, not one copy of it, without slowing the
first two stories.

**Independent Test**: Start the game with symbols files written by two different decomp revisions
for the same executable. Both load, each log shows its own count, and the known-value check passes
with both.

**Acceptance Scenarios**:

1. **Given** a newer symbols file for the same executable, **When** the game starts, **Then** it
   loads with no change to gtasamf, and the log records its own symbol count.
2. **Given** the project's automated checks, **When** they run, **Then** they prove the core
   reads the decomp's format as its tooling writes it (from a sample of its real output) and
   rejects the damaged forms of User Story 2.

---

### Edge Cases

- **The same name at several addresses** (e.g. static data of the same name in different source
  files): the name is ambiguous. A lookup of it reports it as ambiguous and returns no address.
  The rest of the file is still used.
- **Several names at one address** (a constructor's variants, folded functions): each name
  resolves to that address.
- **A `relocatable` build line**: addresses are moved by the difference between the executable's
  actual load address and the base on the build line. (Retail 1.0 is `fixed`, so its addresses
  are used as they are.)
- **A file written by a newer decomp with extra columns** (the readable name after a tab): the
  extra columns are accepted and don't affect lookups.
- **Empty lines and further comment lines**: ignored.
- **A symbol address outside the running executable's image**: the file is treated as damaged and
  not used.
- **A file with no symbol lines**: treated as damaged.
- **An unsupported or unknown build**: the core refuses before looking for symbols (001). No
  symbols file is read.
- **A file much larger than expected** (e.g. tens of megabytes): the core refuses to read past a
  documented size limit and reports the file as damaged, so start-up time and memory stay bounded.
- **The core faults while loading symbols**: as in 001, the fault is contained, logged as a
  failed start-up, and the game runs normally.

## Requirements *(mandatory)*

### Functional Requirements

**Source and installation**

- **FR-001**: The symbols file MUST come from the game's build: the file that the build which
  produced the executable wrote for it (for retail 1.0, the PC decomp's matching build). gtasamf
  MUST NOT ship, generate or edit a symbols file.
- **FR-002**: The core MUST look for the symbols file next to the running executable, under the
  name the game's build gives it (`<executable name without extension>.symbols.txt`, e.g.
  `gta_sa.symbols.txt`), with no configuration. The install instructions MUST say where it goes
  and where to get it.
- **FR-003**: The file's build line is its provenance: the core MUST record it in the log as the
  file states it (Principle III's record of which build the file targets).

**Loading and checking**

- **FR-004**: On the ASI path, on a build the catalog classifies as `supported`, after identifying
  it (001), the core MUST look for that build's symbols file and load it before the start-up
  outcome is decided. The embedded core (spec 002) never looks for one.
- **FR-005**: The core MUST use the file only if its build line names the exact executable that is
  running: the SHA-256 on the build line MUST equal the running executable's SHA-256 (which 001
  already computes). Otherwise the file MUST NOT be used.
- **FR-006**: The core MUST reject the whole file if it can't be read (reported as unreadable),
  or (reported as damaged) if it has no valid build line, has any malformed symbol line, has no
  symbol lines, has an address outside the executable's image, or exceeds the size limit of
  16 MiB. A partially valid file MUST NOT be partly used.
- **FR-007**: The core MUST accept the decomp's format as documented by that project: the build
  line, `address name` lines with hexadecimal addresses, an optional third column after a tab,
  empty lines and comment lines.
- **FR-008**: For a `relocatable` build line, the core MUST adjust each address by the difference
  between the executable's actual load address and the base on the build line. For a `fixed` one,
  the addresses MUST be used as they are.

**Lookup**

- **FR-009**: The core MUST let its own code look up a symbol by its linker name (exactly as the
  file writes it). A lookup MUST give one of: found (with the address in the running process),
  missing (the file doesn't list it), ambiguous (the file lists it at more than one address), or
  unavailable (no symbols were loaded).
- **FR-010**: A lookup MUST NOT return an address for a missing, ambiguous or unavailable name,
  and the core MUST NOT fall back to any built-in or guessed address.
- **FR-011**: Lookups MUST NOT write to game memory. Loading and looking up symbols MUST NOT write
  to game memory either.

**Outcome and reporting**

- **FR-012**: When symbols can't be used, the start-up outcome MUST still be decided as in 001
  (a supported build becomes `ready`), with every symbol-dependent capability reported as
  unavailable. Symbols problems MUST NOT stop the game or the core.
- **FR-013**: The session log MUST record, for every supported-build session on the ASI path, one
  symbols line: either loaded (the file's path, the number of symbols, the number of ambiguous
  names, the build line as the file states it, and the time it took) or unavailable (the reason:
  missing file with the path looked in, unreadable with the system error, build mismatch with both
  SHA-256s, or damaged with the line number where applicable). The embedded core logs no symbols
  line.
- **FR-014**: A fault while loading symbols MUST be contained as 001 contains core faults: logged
  as a failed start-up, with the game running normally.

**Checks**

- **FR-015**: The project's automated checks MUST prove, without the game, that the core reads
  the decomp's format as its tooling writes it (from a sample of its real output: names and
  addresses only, no game content), and that it rejects each damaged form of FR-006 and the
  mismatch of FR-005.
- **FR-016**: The PC verification procedure (001's, Principle VI) MUST gain steps for this
  feature: symbols loaded on a real PC 1.0 install, the known-value check of User Story 1, and the
  failure cases of User Story 2 (missing, unreadable, mismatch, damaged).

### Key Entities

- **Symbols file**: generated data for one executable, written by the game's build next to it. A
  build line (executable name, architecture, format, image base, `fixed`/`relocatable`, SHA-256),
  then symbols. Never shipped or edited by gtasamf.
- **Symbol**: a linker name and an address in that build. A name may appear more than once (then
  it's ambiguous); an address may carry several names.
- **Symbol table**: what the core holds after loading: the names and their addresses in the
  running process, plus whether it's loaded or why it's unavailable.
- **Lookup result**: found (address), missing, ambiguous or unavailable.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: On a real PC 1.0 install, 10 out of 10 consecutive launches load the game's
  symbols file and log the same symbol count, and each reaches `ready`.
- **SC-002**: The known-value check reads the expected values for at least 3 known game data
  through looked-up names, in every one of those launches.
- **SC-003**: Loading symbols (finding, reading, checking and indexing the file) takes no more
  than 100 ms in every launch of SC-001, as the session log's `load_ms` reports it on the
  verification machine (Windows or wine), which the verification record names.
- **SC-004**: In each of the four failure cases (missing, unreadable, wrong build, damaged), 100% of launches
  log the specific reason, no address is ever used, and the game reaches the menu.
- **SC-005**: Symbols files from two different decomp revisions for the same executable both load
  with no gtasamf change, and the known-value check passes with each. The two files come from
  builds of gtasa-windows-matching's matching build at two revisions whose symbol counts differ;
  the verification record names both revisions.
- **SC-006**: The ASI loader and the loader↔core ABI are unchanged by this feature (no diff in
  the loader's sources or the boundary header).

## Assumptions

- The symbols file comes from gtasa-windows-matching (formerly gtasa-pc-matching), whose matching
  build is byte-identical to retail PC 1.0 US (compact), so its symbols file describes the retail
  executable exactly. Its format is the one its README documents (`tools/linksymbols.py`).
- The file comes from the game's build, not from gtasamf: it varies with the executable. For
  retail 1.0 the player gets it from the decomp's matching build (or its release), whose
  executable is byte-identical to theirs; the SHA-256 check (FR-005) proves it fits.
- Principle III asks an address file to record its source revision. Since
  Almamu/gtasa-windows-matching#46 (merged 2026-12-23) the decomp's build line ends with
  `, revision <commit>`; the core logs it with the build line. sa_modern's builds get the same
  field in Almamu/sa_modern#5810.
- A player with the retail 1.0 exe downloads the file from the decomp's `symbols` release
  (<https://github.com/Almamu/gtasa-windows-matching/releases/download/symbols/gta_sa.symbols.txt>,
  since #46); the install instructions (FR-002) link to it.
- Retail 1.0 loads at its fixed base, so the adjustment of FR-008 is a no-op there; it is
  specified because the decomp's format defines it.
- Names are looked up exactly as the linker spells them; the readable (demangled) column is not
  used for lookups.
- Override files for addresses the decomp doesn't have (Principle III) are out of scope: nothing
  needs one yet. They come with the first feature that does.
- Using symbols (installing hooks, the hook registry, the host interface) is out of scope; later
  features build on the lookup of FR-009.
- The embedded path (sa_modern) is out of scope (spec 002 clarification: it needs no addresses).
- SC-003 is measured by the core itself (`load_ms`), so it needs no reference machine: the
  verification record names the machine it ran on.
- The support matrix lists symbols on PC 1.0 as supported only for files that have the `revision`
  field (as the decomp's have since #46); older files without it still load, and the log shows
  `revision=none` (Principle III).
