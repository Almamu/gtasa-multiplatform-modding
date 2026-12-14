# Feature Specification: Core Embedded in sa_modern (No ASI Loader)

**Feature Branch**: `002-sa-modern-embed`

**Created**: 2026-12-14

**Status**: Draft

**Input**: User description: "The core should also be embeddable in a modified version of the game,
sa_modern in this case, so no ASI loader is needed"

**Components touched**: Entrypoint/Loader (the entry glue sa_modern calls), Core (it must build
with sa_modern for every sa_modern desktop target, identify a self-declaring host, take calls from the game instead of
hooking it, and gain Linux and macOS platform backends). The host interface and guest bindings are not touched.

**Context**: sa_modern is GTA:SA 1.0 for PC, rebuilt from its decompiled source as a modern game.
Its targets are Windows (x86, x64), Linux (i386, x86-64, aarch64) and macOS (Apple Silicon,
Intel). Because it's built from source, every build's executable differs, and the framework core can be
compiled into it, so players need no ASI loader and no separate framework files. On sa_modern, the
direction of integration is reversed: the game calls into the core where the framework needs to
act, instead of the core hooking the game at addresses, so no game addresses are needed there.

## Clarifications

### Session 2026-12-14

- Q: Which sa_modern targets must this feature support? → A: Every sa_modern desktop target:
  Windows x86 and x64, Linux i386, x86-64 and aarch64, macOS Apple Silicon and Intel.
- Q: Is the core loaded as a separate library by sa_modern, or compiled into its executable? → A:
  Compiled into sa_modern's executable. Nothing extra is installed. A framework update reaches
  sa_modern players through a new sa_modern build.
- Q: Does an embedded core need game addresses (symbols or address files)? → A: No. In sa_modern
  the game calls into the core, and the core never hooks the game, so it needs no addresses.
- Q: Can the player or the build turn the embedded framework off? → A: No. There is no off option:
  every sa_modern build includes the framework and always starts it.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Framework starts inside sa_modern on every desktop target (Priority: P1)

A player runs an sa_modern build on any of its desktop targets. Nothing is installed besides the
game. When the game starts, sa_modern starts the framework core compiled into it. The core
recognises the game as an sa_modern build, logs the session in the same format as on retail PC,
and reaches the `ready` state.

**Why this priority**: This is the feature. Without it, sa_modern players need a third-party
loader that exists only on Windows, and Linux and macOS players have no framework at all.

**Independent Test**: On each target, start an sa_modern build that includes the framework, with
no ASI loader, and reach the main menu. The session log shows the embedded entrypoint, a
successful handshake, the declared sa_modern build and `ready`.

**Acceptance Scenarios**:

1. **Given** an sa_modern build that includes the framework, on any target in scope, **When** the
   game starts, **Then** the core starts once, before the main menu appears, and the session log
   records `ready` with the build's declared identity (version, source revision, target).
2. **Given** the same build, **When** the player quits through the game's menu, **Then** the
   session log records an orderly shutdown.
3. **Given** session logs from sa_modern on each target and one from retail PC, **When** they are
   compared, **Then** they all use the same format and events. Only the entrypoint kind, the
   build identity and the paths differ.

---

### User Story 2 - sa_modern plays normally when the framework fails (Priority: P2)

The framework refuses or fails during start-up. The game
starts and plays exactly as it would without the framework, and wherever possible the reason is
recorded.

**Why this priority**: sa_modern is a game first. Compiling the framework into it must never make
it worse for players who don't use mods. Since the framework can't be turned off, a failing
framework must never stop the game.

**Independent Test**: Start test builds of sa_modern twice: once with an incomplete declared
identity, which the core refuses, and once with a fault forced during the core's start. Each time
the game reaches the main menu.

**Acceptance Scenarios**:

1. **Given** the core refuses the build (for example, an incomplete declared identity), **When**
   the game starts, **Then** the refusal and its reason are logged and the game plays normally.
2. **Given** the core faults during start, **When** the game starts, **Then** the fault is
   contained and recorded, the framework stays inactive, and the game reaches the main menu.

---

### User Story 3 - The framework isn't started twice on Windows (Priority: P3)

A Windows player has an sa_modern build that includes the framework, and has also copied an ASI
loader and `gtasamf.asi` into the game folder from a retail install. Exactly one framework
session runs, and the second entrypoint records `DUPLICATE`.

**Why this priority**: Mixed installs are likely while Windows players move from retail to
sa_modern, and a second session would run every mod twice. ASI loaders exist only on Windows.

**Independent Test**: Install an ASI loader and `gtasamf.asi` next to an sa_modern Windows build
that includes the framework, then start the game. The log shows one session and one `DUPLICATE`
entry, whichever entrypoint ran first.

**Acceptance Scenarios**:

1. **Given** both the embedded core and the ASI entrypoint are present, **When** the game starts,
   **Then** exactly one session starts, the other entrypoint records `DUPLICATE`, and the game
   reaches the main menu.

---

### Edge Cases

- **An sa_modern build older than this feature**: it has no framework and is a normal game. Through an ASI loader on Windows, the 001 core
  refuses it as an unknown build, because only retail executables are catalogued by hash.
- **sa_modern's symbols file** is irrelevant to the embedded core: whether present, missing or
  stale, it has no effect on start-up.
- **The ASI core loaded into an sa_modern Windows build** without the embedded core starting first:
  the ASI path identifies by exe hash, so it refuses sa_modern as unknown. It never uses the
  symbols file or hooks sa_modern.
- **A retail executable that claims to be sa_modern**: this can't happen. Only the embedded entry
  glue can declare a build identity. The ASI path always identifies the executable by its file
  hash, as in 001.
- **The log folder can't be written**: the log falls back to the target's per-user folder.
- **A read-only install location** (a macOS `.app` bundle, a system-wide Linux install): the log
  goes to a writable per-user location from the start, with no error.
- **The game exits during start-up** (for example, a fatal renderer error): the shutdown is
  recorded if the process exits normally.
- **The core is built for a target it has no platform backend for**: this is a build error, not
  a run-time surprise. sa_modern's build fails or leaves the framework out, and says so.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: The framework core MUST be able to be compiled into sa_modern's executable and
  started by sa_modern's own start-up, with no ASI loader and no separate framework files.
- **FR-002**: sa_modern MUST start the embedded core through the same versioned loader↔core
  boundary as the PC ASI loader (handshake, start, stop). The ABI check MUST still run and be
  logged, even though both sides are built together.
- **FR-003**: sa_modern MUST start the core before the game's main menu, at a point equivalent to
  where the ASI loader starts it on retail PC: the game's own initialisation hasn't run yet. It
  MUST stop the core during an orderly exit.
- **FR-004**: The entry glue sa_modern calls MUST only bootstrap the core and stay small enough to
  audit in one sitting. This project provides it, it follows the loader baseline, and it MUST
  compile with sa_modern's compilers on every target.
- **FR-005**: The entry glue MUST tell the core that it was started by an embedding host, and MUST
  pass the build's declared identity: product (sa_modern), version, source revision, target OS
  and architecture.
- **FR-006**: An embedded core MUST classify the game from the declared identity. sa_modern builds
  MUST NOT be catalogued by executable hash.
- **FR-007**: The core MUST treat an sa_modern build as supported for bootstrap only if its
  declared identity is complete and its declared target matches the target the core was built
  for. Otherwise it MUST refuse and state the reason.
- **FR-008**: An embedded core MUST NOT use game addresses, address files or symbols files, and
  MUST NOT hook or patch the game. In sa_modern, the game calls into the core at the points where
  the framework acts. This feature defines only the start and stop calls. Later features add
  further game→core calls for their events and game access, alongside the address-based backend
  on retail platforms.
- **FR-009**: A declared build identity MUST be accepted only from the embedded entry glue. The
  ASI path MUST keep identifying the executable by its file hash.
- **FR-010**: Every refusal or failure of the embedded core (refusal, ABI mismatch, a fault during
  start) MUST leave sa_modern playable. Where a log can be written, it MUST be recorded with the
  same events as on retail PC.
- **FR-011**: The embedded framework MUST always start. There is no player option, launch option
  or setting to turn it off.
- **FR-012**: On Windows, if both the embedded core and an ASI entrypoint try to start the
  framework in the same game process, exactly one session MUST run, whichever starts first, and
  the other MUST record `DUPLICATE`.
- **FR-013**: The session log on every sa_modern target MUST use the same format, rotation and
  events as on retail PC, with fields added for the entrypoint kind and the declared identity.
  - On Windows, its location rules are retail PC's: the game folder's `gtasamf/logs`, falling
    back to the per-user folder.
  - On Linux and macOS, it goes in a `gtasamf/logs` folder inside sa_modern's per-user data
    folder for that target.
- **FR-014**: The core MUST build for, and have a platform backend (logging, paths, process
  exit, fault containment) on, every target in scope:
  - Windows x86 and x64;
  - Linux i386, x86-64 and aarch64;
  - macOS Apple Silicon and Intel.
- **FR-015**: The core MUST build with sa_modern's own compilers for each target, in addition to
  this project's own builds.
- **FR-016**: sa_modern MUST take the core from this project's source at a recorded revision. It
  MUST NOT fork or modify it (constitution Principle II). The retail ASI core and every embedded
  core MUST come from the same core source.
- **FR-017**: Every sa_modern build MUST include the framework. There is no build option to leave
  it out.
- **FR-018**: Adding the embedding MUST NOT change the retail PC path delivered in 001. The 001
  verification procedure MUST still pass.
- **FR-019**: The support matrix MUST list sa_modern separately from retail PC, per target, and
  mark a target as supported for bootstrap only after this feature's verification procedure has
  passed on it.
- **FR-020**: This project's CI MUST build the core for every target in scope, with this
  project's own toolchains, so that a change that breaks a target is caught before it reaches
  sa_modern.

### Key Entities

- **Entrypoint kind**: which entrypoint started the core: an ASI loader, or an embedding host. It
  is passed to the core and logged.
- **Declared build identity**: what the embedding host says the game is: product, version, source
  revision, target OS and architecture. It is accepted only from
  embedding hosts.
- **sa_modern build**: one sa_modern executable for one target, with the core compiled in at a
  recorded core revision.
- **Support matrix entry**: product (retail PC or sa_modern), target, and capability status.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: On every target verified, 10 out of 10 consecutive launches reach the main menu with
  the framework `ready` and no fault.
- **SC-002**: With the framework embedded, sa_modern's time to the main menu grows by no more than
  the framework's own start-up time (SC-004) over the same revision built before this feature.
- **SC-003**: Each failure case (refusal, fault during start, a duplicate entrypoint on Windows)
  reaches the main menu in 100% of the test launches, and each is identifiable from the log
  alone.
- **SC-004**: The framework's start-up on sa_modern takes under 50 ms from session start to
  startup result on every verified target.
- **SC-005**: One core source revision passes both the 001 verification on retail PC and this
  feature's verification on sa_modern.
- **SC-006**: The change on sa_modern's side can be reviewed in one sitting. It touches only
  sa_modern's build setup and its start-up and exit paths.
- **SC-007**: A core change that breaks any target in scope fails this project's CI before it is
  merged.

## Assumptions

- sa_modern and gtasamf are maintained by the same author. The change on sa_modern's side is a
  separate pull request in sa_modern, which consumes this project's source at a recorded revision
  (for example, as a submodule or a pinned fetch). This feature's verification tests that pull
  request's builds.
- The boundary is extended backward-compatibly (a new minor version) with the entrypoint kind and
  the declared identity. Existing ASI loaders keep working with the new core.
- With the core compiled in, ABI skew between entry glue and core can't arise in a normal build.
  The check stays because the boundary is shared with the other entrypoints.
- sa_modern builds with modern compilers: MSVC on Windows; clang on Linux and macOS. The core's
  modern C++ must stay within what those compilers accept. The entry glue stays within the loader
  baseline.
- Verification environments:
  - Windows targets can be verified under wine, as in 001, and natively when available.
  - Linux targets are verified natively; aarch64 may need an arm64 machine or emulation.
  - macOS needs a Mac. A target that can't be verified stays "built, not verified" in the support
    matrix.
- Game→core calls beyond start and stop, hooks on retail platforms, address files, mods and the
  WASM runtime are out of scope. Retail platforms keep using generated address files (constitution
  Principle III). sa_modern is the one target where the game itself makes the calls.
- Identification trusts sa_modern's declaration. There is no hash catalog of sa_modern builds:
  they change with every commit, and only code compiled into sa_modern can make the declaration.
