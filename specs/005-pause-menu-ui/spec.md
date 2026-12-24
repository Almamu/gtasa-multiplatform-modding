# Feature Specification: Pause-Menu Notice and the Framework's UI

**Feature Branch**: `005-pause-menu-ui`

**Created**: 2026-12-24

**Status**: Draft

**Input**: User description: "When San Andreas is in the pause menu, we must show on the bottom-left a message stating the version (or commit if version is not available) and a way for opening the tool's ui. The ui must be implemented with imgui and available for mods to use too"

## Clarifications

### Session 2026-12-24

- Q: Which builds must show the notice and the UI in this feature? → A: Every supported build:
  retail PC through the ASI loader and sa_modern on every target, with every renderer each uses.
- Q: What does "available for mods to use too" cover, given mods can't run yet? → A: The UI is
  extensible by any part of the framework now; the mod-facing interface comes with the WASM
  runtime feature.
- Q: Is the notice shown only in the pause menu? → A: No: in the pause menu and also the
  start-up menu (both "the game's menu" below).
- Q: What must the UI contain for now? → A: A mockup "Mods" window: a fake list of mods with
  enable/disable toggles. The toggles change only the mockup (nothing is loaded or saved).

## Overview

Players need to see that gtasamf is running, which version, and how to reach its interface. This
feature adds:

1. **A menu notice**: while the game's menu (the pause menu, or the start-up menu) is open, a short
   line in the bottom-left
   corner shows gtasamf's version (or its source commit when no version is set) and how to open the
   framework's UI.
2. **The framework's UI**: an in-game interface drawn over the game, built with the Dear ImGui
   immediate-mode UI library (the user's choice), that the player opens and closes.
3. **A UI other parts can extend**: the UI is a shared surface. The framework's own panels use it,
   and it is built so mods can add their own windows to it.

**Builds** (clarified): every build gtasamf supports. Retail PC 1.0 through the ASI loader (Direct3D 9),
and sa_modern on every target (Windows, Linux, macOS) with each renderer it can use (Direct3D 9,
OpenGL and OpenGL ES, Vulkan, and macOS's). The plan lists the renderers per target.

**Components touched**:
- core: pause-menu state, drawing over the game's frame through ImGui with one drawing backend per
  renderer, the UI and its input, panels;
- retail PC: hooks (004's registry) on the game functions that draw the game's menu and
  present each frame, found by name in the symbols file;
- sa_modern: a separate change in sa_modern where the game calls into the core at the same
  function boundaries (Principle VIII: each call has a hook equivalent, listed in the plan);
- the embed API (`embed.h`) gains what sa_modern needs to make those calls; the ASI loader and the
  loader↔core ABI are expected to stay unchanged.

**Capability status per platform** (after verification):

| Product | Target | Notice and UI |
|---|---|---|
| PC retail 1.0 compact | windows-x86 (ASI, Direct3D 9) | supported once verified; needs symbols (003) and hooks (004) |
| sa_modern | windows-x86, windows-x64 | supported once verified, per renderer |
| sa_modern | linux-i386, linux-x86_64 | supported once verified, per renderer |
| sa_modern | linux-aarch64, macos-arm64, macos-x86_64 | built and tested in CI; "built, not verified" until run on that hardware (as 002) |

## User Scenarios & Testing *(mandatory)*

### User Story 1 - The player sees gtasamf's version in the game's menu (Priority: P1)

A player with gtasamf installed sees the start-up menu, or opens the pause menu in play. In the
bottom-left corner a small line reads, for example, "gtasamf 0.2.0 — press F10 to open". It
disappears when the menu closes.

**Why this priority**: It's the first thing a player sees of gtasamf in game, confirms it's running,
and gives the version needed in bug reports.

**Independent Test**: Start the game with gtasamf: the start-up menu shows the notice; start or load
a game and open the pause menu: the notice is in the bottom-left corner with the version (or commit) and the open key; close the menu:
the notice is gone; it never appears during play.

**Acceptance Scenarios**:

1. **Given** gtasamf is running and has a version, **When** the start-up menu or the pause menu is
   open,
   **Then** the bottom-left corner shows gtasamf's version and how to open its UI.
2. **Given** gtasamf has no version set (a development build), **When** the game's menu is open,
   **Then** the notice shows the source commit instead.
3. **Given** no menu is open, **When** the player plays (or a loading screen or cutscene shows),
   **Then** no notice is drawn.
4. **Given** any screen resolution the game supports, **When** the notice is shown, **Then** it is
   fully visible, readable, and doesn't cover the menu's own items.

---

### User Story 2 - The player opens and closes the framework's UI (Priority: P2)

From the game's menu the player presses the key the notice shows (or clicks the notice). The
framework's UI opens over the game: for now a mockup "Mods" window listing a few made-up mods, each
with an enable/disable toggle, and gtasamf's version and the game build in its header. The player can use it with mouse and keyboard, then close it with the
same key, returning to the menu exactly as it was.

**Why this priority**: The UI is the reason for the notice and the surface later features and mods
build on; it needs the notice (US1) to be discoverable.

**Independent Test**: In the start-up menu and in the pause menu, press the key: the UI appears and
takes the mouse and keyboard; toggle mods in the mockup list; press the key again: it closes, and
the menu responds normally.

**Acceptance Scenarios**:

1. **Given** the game's menu is open, **When** the player presses the open key or clicks the notice,
   **Then** the framework's UI opens over the game.
2. **Given** the UI is open, **When** the player uses the mouse or keyboard, **Then** the UI gets the
   input and the game behind it does not react to it.
3. **Given** the UI is open, **When** the player presses the open key again or closes its window,
   **Then** the UI closes and the game's menu works as before.
4. **Given** the UI is open, **When** the player leaves the menu (resumes play, starts a game; or the menu
   closes some other way), **Then** the UI closes too.
5. **Given** the mockup Mods window, **When** the player toggles a mod, **Then** its shown state
   changes; nothing is loaded, unloaded or saved, and the window says it is a preview.

---

### User Story 3 - Other parts of the framework, and mods, can add their own UI (Priority: P3)

A later feature or a mod wants a settings window. It registers a panel with the framework's UI; the
panel appears in the UI's list of windows and is drawn when the UI is open, without the feature or
mod drawing over the game itself.

**Mods** (clarified): this feature makes the UI extensible by any part of the framework. The
mod-facing interface (host functions a WebAssembly mod calls) comes with the feature that adds the
WASM runtime, built on the same panel mechanism.

**Why this priority**: Opening the UI to others is what makes it a shared tool rather than a fixed
screen; it builds on US2.

**Independent Test**: A test panel registered with the UI appears in its window list, draws when
the UI is open, and stops being drawn when unregistered.

**Acceptance Scenarios**:

1. **Given** a panel is registered, **When** the UI opens, **Then** the panel is listed and can be
   shown.
2. **Given** a panel fails while drawing, **When** the UI draws it, **Then** the failure is
   contained and reported, that panel stops drawing, and the rest of the UI and the game keep
   working.

---

### Edge Cases

- **The game window changes size or resolution, or loses its drawing device** (switching to another
  program in fullscreen): the notice and UI keep working afterwards, without crashing the game. On
  retail PC a lost device can't be tested: the game itself crashes in its window procedure when it
  loses focus in fullscreen (found in 003's runs), with or without gtasamf; resolution changes from
  the game's own Display options are tested there, and lost devices on sa_modern.
- **Symbols or hooks unavailable** (003/004 refused): on retail the menu can't be detected, so the
  notice isn't shown and the log says why.
- **The open key is pressed outside the game's menu** (in play): nothing happens (the UI only opens
  from the menu in this feature).
- **The game's own text in the menu's bottom-left corner**: the notice must not cover it
  (e.g. button prompts).
- **Very long versions or commits**: the notice shortens them to fit (a commit shows its short form).
- **Input while the UI is open**: the game must not also act on it (no menu navigation, no
  "Esc closes the pause menu" behind the UI).

## Requirements *(mandatory)*

### Functional Requirements

**Notice**

- **FR-001**: While the game's menu is open (the pause menu, or the start-up menu), gtasamf MUST
  draw a one-line notice in the bottom-left corner of the screen, and MUST NOT draw it at any other
  time (play, loading screens, cutscenes).
- **FR-002**: The notice MUST show gtasamf's version; when no version is set, its source commit
  (short form) instead.
- **FR-003**: The notice MUST say how to open the framework's UI (the key, and that clicking it
  works).
- **FR-004**: The notice MUST stay readable and inside the screen at every resolution and aspect
  ratio the game supports, and MUST NOT overlap the menu's own items or prompts.

**UI**

- **FR-005**: The framework's UI MUST be built with Dear ImGui and drawn over the game's frame on
  every supported build, with every renderer that build can use; the notice and UI MUST look and
  behave the same on all of them.
- **FR-006**: The UI MUST open only from the game's menu, by the notice's key or a click on the
  notice, and close by the same key, its own close control, or the menu closing.
- **FR-007**: While the UI is open it MUST receive mouse and keyboard input, and the game MUST NOT
  act on that input.
- **FR-008**: For now the UI MUST show a mockup "Mods" window: a fixed list of at least three made-up
  mods (name, author, version, short description), each with an enable/disable toggle, and
  gtasamf's version (or commit) and the detected game build in its header. Toggling MUST change only
  what the window shows; nothing is loaded, unloaded or saved, and the window MUST say it is a
  preview.
- **FR-009**: Closing the UI MUST leave the game exactly as it was: the menu responds normally and
  play resumes unaffected.

**Extensibility**

- **FR-010**: The UI MUST let other parts of the framework register and unregister panels; a
  registered panel is listed in the UI and drawn while the UI is open.
- **FR-011**: A panel that fails while drawing MUST be contained, reported in the session log,
  and disabled; the rest of the UI and the game MUST keep working (Principle IV).

**Builds**

- **FR-014**: On retail PC (ASI), pause-menu state and drawing MUST come from hooks installed through
  004's registry on game functions found by name in the symbols file; without symbols or hooks,
  the notice and UI are unavailable there (logged).
- **FR-015**: On sa_modern, the game MUST call into the core at the matching points (the game's menu
  drawn; input read), and each such call MUST have its hook equivalent on
  retail PC documented (Principle VIII). These calls are a separate change in sa_modern.

**Safety and reporting**

- **FR-012**: If gtasamf can't detect the game's menu or can't draw over the game on a build, the
  notice and UI MUST be reported unavailable in the session log (Principle III), and the game MUST
  run normally.
- **FR-013**: The notice and UI MUST cost nothing noticeable while hidden, and MUST NOT lower the
  game's frame rate by more than a small, measured amount while shown.

### Key Entities

- **Notice**: the line drawn in the game's menu: version-or-commit, open key, position.
- **Mockup mod**: a made-up entry in the Mods window: name, author, version, description, and an
  enabled flag that only the window uses (not persisted).
- **Framework UI**: the ImGui-based interface: open or closed, its windows, its input capture.
- **Panel**: a window registered by a part of the framework (and later a mod): owner, title,
  drawing callback, enabled or disabled after a failure.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: In 10 out of 10 openings of the game's menu (start-up and pause) the notice is drawn
  in the same frames as the menu (the core counts menu frames and notice frames and logs both; they
  are equal), it is in every screenshot of the menu, in the bottom-left corner, with the correct
  version or commit; it is drawn in no frame without the menu.
- **SC-002**: Opening the UI needs nothing beyond what the notice says: from either menu, the one key
  it names or one click on it opens the UI, in 100% of attempts.
- **SC-003**: Opening and closing the UI 20 times in a session leaves the menu and play working
  normally every time.
- **SC-004**: With the UI closed, the game's frame time is unchanged within measurement noise; with
  the UI open, it rises by no more than 1 ms per frame on the verification machine.
- **SC-005**: A panel that fails while drawing is disabled and logged in 100% of test cases, and
  the game keeps running.

## Assumptions

- The framework's version is the core's (`GTASAMF_CORE_VERSION`); a build without one shows its
  git commit. The game's own version is shown in the UI, not in the notice.
- The default open key is F10 (not used by the game's default controls); making it configurable is
  out of scope.
- On retail PC the notice needs symbols (003) and hooks (004). sa_modern needs no symbols: the game
  calls the core (spec 002), through calls placed per Principle VIII.
- Dear ImGui is vendored as source at a pinned version with its licence (MIT), like MinHook.
- The UI's language is English in this feature; matching the game's language is out of scope.
- Controller (gamepad) navigation of the UI is out of scope; mouse and keyboard only.
