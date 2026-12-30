# Feature Specification: PC Bootstrap (Loader → Core Startup)

**Feature Branch**: `001-pc-bootstrap`

**Created**: 2026-12-01

**Status**: Draft

**Input**: User description: "PC bootstrap: a minimal ASI loader (built to the VC2002 / MSVC 7.0 C++
baseline) that the game loads via an ASI loader on the PC 1.0 US executable; it locates and loads a
separately built core DLL (modern C++ compiler targeting 32-bit x86 Windows) and starts it through a
minimal, versioned plain-C ABI (extern "C", C types only, no cross-boundary allocation/free). The
core detects the running platform and game executable build at startup, refuses to proceed
(installs no hooks) on unknown/unsupported builds with a clear reported reason, and provides a
logging facility recording loader/core version handshake, build detection results and startup
outcome. Loader↔core ABI version mismatch must be detected and reported without crashing the game.
No hooks, mods or WASM runtime in this feature."

**Components touched**: Entrypoint/Loader (PC), Core. Host interface and guest bindings are not
touched.
**Platforms affected**: PC only (1.0 US compact executable). Android, PS2 and the native Linux
port are out of scope.

## Clarifications

### Session 2026-12-01

- Q: Should gtasa-pc-matching's normal exe be supported alongside the compact exe? → A: No. It
  is SecuROM-encrypted, so for now only the compact exe is supported.
- Q: What short name should files, C symbols and folders use? → A: `gtasamf`.
- Q: Does the VS.NET 2002 loader requirement apply to every platform's loader? → A: Loader
  *code* must always compile under VC2002 (cl 13.00), on every platform. The *compiler a platform
  actually builds its loader with* can differ: the PC loader is built with VC2002, while a native
  Linux-port loader may be built with the core's modern compiler.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Framework starts on a supported game (Priority: P1)

A player with the PC 1.0 US version of the game installs the framework, which means putting the
loader and core files into the game folder next to an existing ASI loader. They then launch the
game. The game starts and plays exactly as before. The framework's log shows that the loader
started, found and loaded the core, that both sides agreed on a compatible interface version, that
the core identified the game as PC 1.0 US, and that the core reached its "ready" state.

**Why this priority**: This is the foundation every later feature (address files, hooks, the
WASM runtime, mods) builds on. Nothing else can be developed or tested until the core reliably
starts inside the game.

**Independent Test**: Install the loader and core into a clean PC 1.0 US game, launch it, reach
the main menu, and confirm that the log reports a successful handshake, the detected build, and a
"ready" outcome.

**Acceptance Scenarios**:

1. **Given** a PC 1.0 US game with a working ASI loader and the framework installed, **When** the
   player launches the game, **Then** the game reaches the main menu and the log records the
   loader version, the core version, a successful interface-version handshake, the detected build
   "PC 1.0 US", and a "ready" startup outcome.
2. **Given** the framework started successfully, **When** the player plays and then exits the
   game normally, **Then** the game behaves no differently than without the framework, and the log
   records an orderly core shutdown.
3. **Given** the framework started successfully, **When** the player launches the game again,
   **Then** a new log for the new session is produced and the previous session's log is still
   available.

---

### User Story 2 - Unsupported or unknown game build is refused safely (Priority: P2)

A player installs the framework on a game executable that the framework does not support. This
could be a different official version (e.g. 1.01, 2.0, or a digital-store release), or a modified
or unknown executable. The game still starts and plays normally, but without the framework
active. The log states plainly that the build is unsupported or unknown, names the build if it is
recognized (or records its identifying fingerprint if not), and confirms that the framework made
no changes to the game.

**Why this priority**: Constitution Principle III requires that the core refuse to install hooks
on unknown builds. Running against the wrong build is the most likely way to crash or corrupt a
game, so the refusal path has to be safe before any hooks exist.

**Independent Test**: Install the framework on a game executable other than PC 1.0 US, launch
it, confirm that the game reaches the main menu, and confirm that the log reports a refusal with
the build name or fingerprint and the reason.

**Acceptance Scenarios**:

1. **Given** the framework installed on a recognized but unsupported official build, **When** the
   game launches, **Then** the game reaches the main menu unmodified and the log records the
   build's name, that it is unsupported, and a "refused" startup outcome.
2. **Given** the framework installed on an unrecognized executable, **When** the game launches,
   **Then** the game reaches the main menu unmodified and the log records "unknown build", the
   executable's identifying fingerprint, and a "refused" startup outcome.
3. **Given** any refused startup, **When** the game's code and data in memory are compared with a
   run without the framework, **Then** they are identical. The framework modified nothing.

---

### User Story 3 - Broken or mismatched installation fails gracefully (Priority: P3)

A player has a broken installation. The core file might be missing, corrupted, built for the
wrong architecture, or from a version whose interface is incompatible with the installed loader
(newer or older). The game still starts and plays normally without the framework. The log states
what went wrong in terms the player or a developer can act on, such as "core not found at
<path>" or "loader interface version 1 is incompatible with core interface version 2; update
the loader".

**Why this priority**: Version skew between loader and core is expected as the project evolves,
because the two are built and shipped separately with different compilers. This path has to be
safe, but it matters less than a working startup and refusing the wrong build.

**Independent Test**: For each failure case (core missing, core unloadable, interface version
too old, interface version too new), launch the game and confirm that it reaches the main menu
and that the log names the specific failure.

**Acceptance Scenarios**:

1. **Given** the loader is installed but the core file is absent, **When** the game launches,
   **Then** the game reaches the main menu and the log records that the core was not found and
   where it was looked for.
2. **Given** a core whose interface version is incompatible with the loader's, **When** the game
   launches, **Then** the core is not started, the game reaches the main menu, and the log records
   both interface versions and which component needs updating.
3. **Given** a core file that cannot be loaded (corrupt, wrong architecture, missing
   dependencies), **When** the game launches, **Then** the game reaches the main menu and the log
   records the load failure and the system-reported reason.

---

### Edge Cases

- **Core missing, unreadable, or not loadable**: covered by User Story 3. The game continues
  unmodded.
- **Core built for the wrong architecture** (e.g. 64-bit): treated as "cannot be loaded" and
  reported as such.
- **Interface version newer in the core than in the loader, or older**: both directions are
  detected and reported, and the log names the component to update.
- **Core reports a failure during its own startup** (e.g. it cannot initialize logging or
  detection): the loader records the failure, leaves the core inactive, and the game continues.
- **Loader installed twice** (e.g. two copies under different file names): only one instance
  starts the core. The duplicate records that it is a duplicate and does nothing.
- **Log location not writable** (read-only folder, permissions): startup proceeds or fails
  exactly as it would otherwise. Logging failures never crash the game or change the startup
  outcome. A best-effort fallback location is attempted.
- **Modified executables that report themselves as 1.0 US** (e.g. no-CD variants, or a compact
  exe that differs from the one gtasa-pc-matching pins): these are identified by fingerprint, not
  by version string. Unless one is explicitly listed as supported, it is treated as
  unknown/unsupported.
- **Game exits abnormally** (crash unrelated to the framework, task kill): log entries written
  so far stay readable. No orderly shutdown entry is expected.
- **Very early failure, before the core exists**: the loader records its own failures
  independently of the core's logging facility.

## Requirements *(mandatory)*

### Functional Requirements

**Loader**

- **FR-001**: The loader MUST be loadable into the PC 1.0 US game process by a standard,
  third-party ASI loader with no changes to the game executable.
- **FR-002**: The loader MUST only locate, load, and start the core, and stop it at exit. It MUST
  NOT modify game code or memory, contain game logic, or expose any mod-facing functionality.
- **FR-003**: The loader MUST look for the core at a single, documented location relative to the
  loader's own file. It MUST NOT search arbitrary system paths.
- **FR-004**: The loader MUST record its own version and every failure it encounters (core not
  found, core not loadable, handshake rejected, core startup failure, duplicate instance) without
  depending on the core.
- **FR-005**: The loader MUST ensure the core is started at most once per game process, even if
  several loader instances are present.
- **FR-023**: All loader source code (including the shared boundary header) MUST compile without
  errors under VS.NET 2002 (cl 13.00.9466), whichever compiler a platform uses to build its
  loader. For this feature, the shipped PC loader MUST be built with that compiler.

**Loader↔core boundary**

- **FR-006**: The loader and core MUST perform a version handshake before any other interaction.
  Each side declares the boundary interface version it implements, and the core MUST NOT be
  started if the versions are incompatible.
- **FR-007**: The compatibility rules MUST be documented. On a mismatch, both versions MUST be
  recorded, together with which component (loader or core) is outdated.
- **FR-008**: Only plain, C-compatible data MUST cross the boundary. Neither side MUST free or
  take ownership of memory allocated by the other (constitution: loader↔core boundary rule).
- **FR-009**: The boundary MUST stay minimal. For this feature, it is limited to: the handshake,
  starting the core (passing whatever the core needs from the loader, such as the loader's
  location and version), and stopping the core.

**Core: build detection**

- **FR-010**: At startup, the core MUST determine the platform and identify the running game
  executable by a fingerprint derived from the executable itself. It MUST NOT rely on file names,
  version strings, or user configuration.
- **FR-011**: The core MUST classify the detected build as one of: *supported*, *known but
  unsupported* (identified by name), or *unknown*. The catalog of known builds MUST be maintained
  as documented data, separate from detection logic.
- **FR-012**: For this feature, the only *supported* build MUST be the PC 1.0 US **compact exe**
  that the PC address-file source (`gtasa-pc-matching`) byte-matches, identified by the sha256
  that project pins (`config/gta_sa.sha256`). The SecuROM-encrypted normal exe is not supported
  yet.
- **FR-013**: When the build is not *supported*, the core MUST enter a "refused" state, make no
  modification to the game's code or memory, and record the reason.
- **FR-014**: Even on a supported build, the core MUST NOT modify game code or memory in this
  feature. Reaching the "ready" state is the success outcome.

**Core: logging**

- **FR-015**: The core MUST provide a logging facility that writes a human-readable log for each
  game session to a documented location.
- **FR-016**: Each log entry MUST carry a timestamp, a severity level, and the component that
  produced it (loader or core).
- **FR-017**: Each session's log MUST record at least: the loader version; the core version; the
  interface versions of both sides and the handshake result; the detected platform and build
  classification, with the build name or fingerprint; the startup outcome ("ready", "refused", or
  "failed") with its reason; and an orderly shutdown entry when the game exits normally.
- **FR-018**: The log of the immediately previous session MUST be kept when a new session
  starts.
- **FR-019**: A failure to write logs MUST NOT crash the game or change the startup outcome.

**Safety and verifiability**

- **FR-020**: No failure path in this feature (any edge case listed above) MUST crash or hang the
  game or stop it reaching the main menu. Every failure ends with the game running unmodded.
- **FR-021**: Handshake compatibility rules and build classification MUST be verifiable by
  automated tests that run on a development machine without the game (constitution
  Principle VI).
- **FR-022**: A documented manual verification procedure for the PC bootstrap MUST exist and
  cover User Stories 1–3. The platform/build support matrix MUST list PC 1.0 US as supported for
  "bootstrap".

### Key Entities

- **Loader**: The minimal component the game's ASI loader brings in. Attributes: loader version,
  implemented boundary interface version, file location.
- **Core**: The separately built main component. Attributes: core version, implemented boundary
  interface version, lifecycle state (not loaded → loaded → ready / refused / failed → stopped).
- **Boundary interface version**: The version of the loader↔core contract that both sides
  declare. Compatibility between two versions is decided by documented rules.
- **Build fingerprint**: An identifier derived from the running game executable that uniquely
  distinguishes builds, including modified variants.
- **Build catalog**: Documented data mapping fingerprints to build names and a classification
  (supported or known-unsupported). Anything not in the catalog is unknown.
- **Startup outcome**: The result of a session's bootstrap ("ready", "refused", or "failed"),
  with a reason.
- **Log entry**: A timestamped record with a severity, a source component, and a message.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: On a clean PC 1.0 US install, 10 out of 10 consecutive launches reach the main menu
  with a "ready" outcome in the log.
- **SC-002**: For each failure scenario in User Stories 2–3 and the Edge Cases, 100% of trial
  launches reach the main menu, and the log names the specific scenario and its reason.
- **SC-003**: In every scenario, refused or ready, the game's code in memory is byte-identical to
  a run without the framework.
- **SC-004**: With the framework installed, time from launch to the main menu increases by no
  more than 1 second compared to the same machine without it.
- **SC-005**: Using only the session log, a developer can determine within 1 minute which loader
  and core versions ran, which build was detected, and why startup succeeded or failed.
- **SC-006**: The loader is small enough to review in full in one sitting (target: under 600
  lines of source), as required by constitution Principle II. (500 until 2026-12-30: the code
  formatted to LLVM's 80 columns, sa_modern's style, wraps the same 494 lines into 528.)

## Assumptions

- Players already use a standard third-party ASI loader for the PC game. Installing that loader
  is out of scope.
- By default, the core file lives in the same folder as the loader file, and the log is written
  to a framework-specific folder inside the game directory. Exact names are decided during
  planning and documented.
- Failures are reported only through the log. No dialogs or on-screen messages are shown in this
  feature, so the game's startup is never blocked or interrupted.
- "PC 1.0 US" means exactly the compact exe that `gtasa-pc-matching` pins by sha256
  (`config/gta_sa.sha256`). Other 1.0 variants (the SecuROM-encrypted normal exe, retail, no-CD,
  other regions) are unknown or known-unsupported until listed in the catalog.
- All loader code stays VC2002-compatible (FR-023). Which compiler builds a loader is decided per
  platform: VC2002 for PC in this feature. A future loader for gtasa-pc-matching's native Linux
  port may be built with the core's modern compiler, from the same VC2002-compatible code. That
  port is out of scope for this feature.
- The project's short name is `gtasamf`. It is used for file names (`gtasamf.asi`,
  `gtasamf-core.dll`), C symbols (`gtasamf_`), and the data folder (`gtasamf\`).
- Log retention is the current session plus one previous session. Longer retention can be added
  later.
- Toolchain choices (the 2002 compiler setup for the loader, the modern compiler for the core) and
  the exact fingerprinting method are planning decisions, constrained by the constitution.
- Out of scope: installing hooks, address files, the WASM runtime, mod loading, the host
  interface, guest bindings, and the Android and PS2 platforms.
