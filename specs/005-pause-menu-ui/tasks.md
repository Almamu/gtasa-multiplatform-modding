---
description: "Task list for 005-pause-menu-ui"
---

# Tasks: Pause-Menu Notice and the Framework's UI

**Input**: Design documents from `/specs/005-pause-menu-ui/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md), [research.md](./research.md),
[data-model.md](./data-model.md), [contracts/](./contracts/), [quickstart.md](./quickstart.md)

**Tests**: Included (constitution Principle VI; spec SC-005). Test tasks come before the code they
cover and must fail until it exists.

**Organization**: by user story, retail first (research R1 slice 1), then sa_modern (slice 2):
- US1 (P1): the notice in the game's menu (pause and start-up);
- US2 (P2): the UI opens and closes, with the mockup Mods window;
- US3 (P3): panels other parts of the framework can register.

## Format: `[ID] [P?] [Story] Description`

## Conventions used by every task

- "The game's menu" = the pause menu or the start-up menu: the core draws whenever the menu was drawn (`DrawFrontEnd`)
  a menu (`FrontEndMenuManager.m_bMenuActive`), research R2.
- **Core UI code is platform-neutral** (`core/common/ui/`): no OS or RW headers; RenderWare only
  through `UiRwApi`, input only through `UiInput` (contracts/ui-renderer.md). Built into both the PC
  DLL and the embedded core.
- **Retail specifics** (symbol names, `CKeyboardState` offsets, RW 3.6 device offsets, the D3D9
  `RwIm2DVertex` layout) live only in `core/platform/windows/pc_ui.cpp` (Principle III).
- **Hooks** only through 004's registry; MinHook calls only in `hook_patch_win32.cpp`.
- **`embed.h` grows append-only**; the loader↔core ABI is unchanged (Principle V).
- Log fields exactly as [contracts/log-format-delta.md](./contracts/log-format-delta.md).

---

## Phase 1: Setup

- [X] T001 Vendor Dear ImGui v1.93.1 in `third_party/imgui/` from the `v1.93.1` tag of ocornut/imgui:
  `imgui.cpp`, `imgui_draw.cpp`, `imgui_tables.cpp`, `imgui_widgets.cpp`, `imgui.h`, `imgui_internal.h`,
  `imconfig.h`, `imstb_rectpack.h`, `imstb_textedit.h`, `imstb_truetype.h`, `LICENSE.txt`, no backends;
  `third_party/imgui/README.md` with the tag, commit, download sha256, "unmodified".
- [X] T002 In `core/CMakeLists.txt`: a static library `gtasamf_imgui` (the four .cpp, defines
  `IMGUI_DISABLE_DEMO_WINDOWS`, `IMGUI_DISABLE_OBSOLETE_FUNCTIONS`, warnings off) linked into
  `gtasamf-core`, `gtasamf_core_common` and every `gtasamf_add_embed` variant; source lists
  `GTASAMF_CORE_UI` (`common/ui/ui.cpp`, `common/ui/ui_renderer.cpp`, `common/ui/ui_input.cpp`,
  `common/ui/ui_mockup_mods.cpp`) in all three, `GTASAMF_CORE_UI_PC` (`platform/windows/pc_ui.cpp`)
  in the DLL only. Empty translation units with headers.
- [X] T003 [P] In `CMakeLists.txt` (root): `GTASAMF_CORE_REVISION` from `git rev-parse --short=9 HEAD`
  plus `-dirty` from `git diff --quiet HEAD`, or `unknown`; pass it to the core with
  `GTASAMF_CORE_VERSION` (research R8).
- [X] T004 [P] Register `tests/host/test_ui_renderer.cpp`, `test_ui_input.cpp`, `test_ui.cpp` in
  `tests/host/CMakeLists.txt` (linking `gtasamf_imgui`).
- [X] T005 [P] Confirm, in sa_modern's source, that every renderer it uses draws Im2D through RW's
  device table (`fpIm2DRenderIndexedPrimitive`): Windows D3D9/OpenGL/Vulkan under the RW D3D9 driver
  (`src/RenderWare/driver/d3d9/d3d92drend.c`), Linux and macOS under RWMBR
  (`port/linux/renderer/RWMBR/SDK/driver/mbr/baim2dgl.cpp`); record the finding, and each target's
  `RwIm2DVertex` layout, in `specs/005-pause-menu-ui/research.md` (R4).

---

## Phase 2: Foundational

**⚠️ CRITICAL**: no user story work before this phase is complete.

### Tests (write first, must fail)

- [X] T006 [P] Write `tests/host/test_ui_renderer.cpp` against a fake `UiRwApi` that records calls
  and vertices: one ImGui frame with a filled rect and text renders through
  `im2d_render_indexed(triangle list)` with the expected vertex count, colours (ABGR→RGBA as RW
  wants) and UVs; render states set and restored (contracts/ui-renderer.md "Rendering rules");
  CPU clipping: a triangle inside a rect is unchanged, one outside is dropped, one crossing an edge
  is split and no output vertex lies outside the rect; a failing `raster_create` makes the renderer
  unavailable without throwing.
- [X] T007 [P] Write `tests/host/test_ui_input.cpp`: from fake `CKeyboardState`/`CMouseControllerState`
  bytes (the decomp's layout: `kFunc[12]` at 0, `kAscii[256]` at 0x18, …), deltas move the cursor
  and clamp to the screen; buttons and wheel map; an `kAscii` key newly down gives one character
  (Shift applied); F10 (`kFunc[9]`) newly down toggles only when the menu was drawn this or the last
  frame; swallow copies the old states over the new.
- [X] T008 [P] Extend `tests/host/test_hook_registry.cpp`: an `after` spec installs like a `before`
  one; the registry records the kind; `format_hook_line` adds `kind=after`.

### Implementation

- [X] T009 Add `HookKind { Before, After }` to `HookTargetSpec`/`HookTarget` in
  `core/common/hook_registry.{h,cpp}` (default Before; `kind=after` in the HOOK line for after).
  Detours decide the order themselves (an after-detour calls the original, then `dispatch`).
- [X] T010 Implement `core/common/ui/ui_renderer.{h,cpp}`: `UiRwApi` as contracts/ui-renderer.md;
  `UiRenderer::init(api)` (font atlas RGBA → `raster_create`/`lock`/copy/`unlock`),
  `render(ImDrawData*)` (states, per-command CPU clipping with Sutherland–Hodgman, `write_vertex`
  into a reused buffer, `im2d_render_indexed`), `shutdown()` (destroy the atlas); every failure
  sets `unavailable` with a reason, never throws to the caller.
- [X] T011 Implement `core/common/ui/ui_input.{h,cpp}`: `UiInput` from the two state blobs (offsets
  as data, passed in by the platform side), cursor accumulation and clamping, characters, F10 edge,
  `swallow()` (copy old over new), feeding ImGui's IO (`AddMousePosEvent`, buttons, wheel, keys,
  `AddInputCharacter`, `MouseDrawCursor = true`).

**Checkpoint**: host tests T006–T008 pass; the embedded build still links.

---

## Phase 3: User Story 1 - The notice in the game's menu (Priority: P1) 🎯 MVP

**Goal**: on retail PC, the bottom-left notice in the start-up and pause menus, never in play.

**Independent Test**: quickstart P1, P2.

### Tests (write first, must fail)

- [X] T012 [P] [US1] Write the notice cases in `tests/host/test_ui.cpp`: label is
  `GTASAMF_CORE_VERSION` when not empty, else the revision; text
  `gtasamf <label> - F10 or click to open`; position bottom-left with a margin of "1.5% of the screen
  height from the left and bottom edges" at 640×480, 1280×720, 1920×1080, 2560×1080, fully inside the
  screen; its rectangle inside the keep-out box of data-model.md ("the left 30% of the screen
  width and the bottom 12% of its height"), shortening a long label to fit; drawn only on frames where `after_draw_menu(menu_active=1)` was called.

### Implementation

- [X] T013 [US1] Implement the notice and the per-frame entry points in `core/common/ui/ui.{h,cpp}`:
  `Ui::after_update_pads(input)` (reads input, F10/click, swallow decision) and
  `Ui::after_draw_menu(menu_active, game_state)` (ImGui NewFrame, the notice on the foreground draw
  list, the UI when open, Render, `UiRenderer::render`), counting menu frames, notice frames and UI frames
  and timing for `UI_STATS menu_frames=… notice_frames=… ui_frames=… avg_us=… max_us=…` (SC-001).
- [X] T014 [US1] Implement `core/platform/windows/pc_ui.cpp`: `UiRwApi` from the symbols file
  (`RwRasterCreate`, `RwRasterLock`, `RwRasterUnlock`, `RwRasterDestroy`) and `RwEngineInstance`'s
  RW 3.6 device table (`fpRenderStateSet`, `fpIm2DRenderIndexedPrimitive`, `zBufferNear`), the D3D9
  `RwIm2DVertex` writer (28 bytes: x, y, z, rhw, colour, u, v), `RsGlobal` screen size, reads of
  `FrontEndMenuManager.m_bMenuActive` (+0x5c), `gGameState`, `CPad::NewKeyState`/`OldKeyState`,
  `NewMouseControllerState`/`OldMouseControllerState` by symbol; the two after-detours
  (`?DrawFrontEnd@CMenuManager@@QAEXXZ` → `Ui::after_draw_menu`, research R2; `?UpdatePads@CPad@@SAXXZ` → `Ui::after_update_pads`,
  then swallow by copying Old over New when asked).
- [X] T015 [US1] Add the two after-targets to `core/platform/windows/pc_hook_points.cpp` (points
  `menu`, `input`, kind After) and wire `Ui` into `core/platform/windows/core_entry.cpp`: after the
  HOOK lines log `UI state=available renderer=rw-im2d label="…"` or `state=unavailable reason=…`
  (symbols unavailable, a hook refused, an RW entry missing, the atlas failing); `UI_STATS` at stop.
- [X] T016 [US1] Run quickstart P1, P2 and P8 on the laptop (the run driver from 004 with steps that
  screenshot the start-up menu and the pause menu) and record them in `docs/verification/pc-ui.md`.

**Checkpoint**: the notice works on retail.

---

## Phase 4: User Story 2 - Open, use and close the UI, with the mockup Mods window (Priority: P2)

**Goal**: F10 or a click opens the UI from either menu; the mockup Mods window; input never reaches
the menu while open.

**Independent Test**: quickstart P3–P5, P7.

### Tests (write first, must fail)

- [X] T017 [P] [US2] In `tests/host/test_ui.cpp`: F10 opens and closes; a click inside the notice's
  rect opens; the menu no longer drawn closes it (`UI_CLOSE by=menu-closed`); while open, input is
  swallowed every frame; the mockup window lists "at least three entries" with name, author,
  version, description, and toggling flips only its own state; it shows the version and build and
  the "preview" note.

### Implementation

- [X] T018 [US2] Implement opening and closing in `core/common/ui/ui.cpp` (F10, click, close
  button, menu gone; `UI_OPEN`/`UI_CLOSE by=…`).
- [X] T019 [US2] Implement `core/common/ui/ui_mockup_mods.{h,cpp}`: the mockup Mods window as the
  first registered panel (owner `core/mockup`): a header with gtasamf's version (or commit) and the
  game's build line, a "Preview: these mods are made up; nothing is loaded or saved" note, a table
  of at least three made-up mods (name, author, version, description) with an enable/disable
  checkbox each, state in memory only.
- [ ] T020 [US2] Run quickstart P3, P4, P5 and P7 on the laptop and record them in
  `docs/verification/pc-ui.md`.

**Checkpoint**: US1 and US2 work on retail.

---

## Phase 5: User Story 3 - Panels (Priority: P3)

**Goal**: other parts of the framework register panels; a failing panel is contained.

**Independent Test**: host tests; quickstart P6.

### Tests (write first, must fail)

- [X] T021 [P] [US3] In `tests/host/test_ui.cpp`: register two panels, both listed and drawn when
  shown; unregister one, no longer drawn; a panel whose draw throws logs `UI_PANEL_FAULT` once and is
  disabled; the others still draw.
- [X] T022 [P] [US3] In `tests/pc/hooks_win32_test.cpp`: a panel whose draw faults (access violation)
  is contained by the SEH guard, disabled, logged once; the after-hook kind through MinHook calls the
  original before the dispatcher.

### Implementation

- [X] T023 [US3] Implement the panel registry in `core/common/ui/ui.{h,cpp}`
  (`register_panel(owner, title, draw) → id`, `unregister_panel(id)`, a window list in the UI) and
  guard each draw: C++ in common, SEH in the PC backend and the embedded Windows backend (as 004's
  dispatcher); `UI_PANEL_FAULT panel="…" owner=… fault=… action=disabled`.
- [X] T024 [US3] Run quickstart P6 with a test-only build option `GTASAMF_TEST_UI_FAULT_PANELS` (two
  panels: one throws, one faults) on the laptop; record it in `docs/verification/pc-ui.md`.

**Checkpoint**: retail slice complete (US1–US3).

---

## Phase 6: sa_modern slice (US1, US2 on every target and renderer)

**Goal**: the same notice and UI in sa_modern, through the embed API (contracts/embed-ui.md).

- [X] T025 [P] [US1] Extend the embed harness `tests/embed/harness.cpp`: a fake RW table in
  `gtasamf_embed_host.rw` at start (and a host without it: UI unavailable), `after_update_pads` and `after_draw_menu` drive a frame; the fake records Im2D
  calls; calls before start or after stop are no-ops; F10 returns 1 (swallow) while open.
- [X] T026 [US1] Add to `include/gtasamf/embed.h` (append-only): `gtasamf_embed_rw`
  (with `struct_size`), the `rw` field appended to `gtasamf_embed_host`
  (`GTASAMF_EMBED_HOST_V3_SIZE`), `gtasamf_embed_after_update_pads`, `gtasamf_embed_after_draw_menu`;
  the glue passes `rw` through to the core at start, and the two per-frame functions are implemented
  in the embedded core itself (`core/common/ui/ui_embed.cpp`, compiled only into `gtasamf_embed`),
  not through the glue or the loader↔core boundary (that ABI is unchanged); document them in `docs/embedding.md` with the retail equivalents (Principle VIII).
- [ ] T027 [US1] In sa_modern (branch `gtasamf-ui`): fill `gtasamf_embed_host.rw` in its existing
  `gtasamf_embed_start` call (from its RW: raster functions, `RwRenderStateSet`,
  `RwIm2DRenderIndexedPrimitive`, the target's `RwIm2DVertex` writer), `gtasamf_embed_after_update_pads` right after `CPad::UpdatePads()` returns
  (copy Old over New when it returns 1), and `gtasamf_embed_after_draw_menu` right after
  `DrawFrontEnd()` returns inside `drawMenu()`; bump the `thirdparty/gtasamf` submodule. (sa_modern PR, separate.)
- [ ] T028 [US2] Run quickstart M1–M3 on sa_modern: Linux x86-64 and i386 under Xvfb (GL ES 2,
  Vulkan) and Windows x86/x64 on the laptop (D3D9, OpenGL, Vulkan); record them in
  `docs/verification/sa-modern-ui.md`; M4 (macOS, Linux aarch64) through sa_modern's CI only.

---

## Phase 7: Polish & Cross-Cutting Concerns

- [X] T029 [P] Add a "UI" column to `docs/support-matrix.md` (retail and each sa_modern target per
  renderer, supported once verified; macOS and aarch64 "built, not verified").
- [X] T030 [P] Add the 005 delta pointer in `specs/001-pc-bootstrap/contracts/log-format.md`, and
  README notes (`third_party/imgui`; the notice and F10).
- [X] T031 [P] Extend `cmake/CheckVariantSources.cmake`: `pc_ui` never in `gtasamf_embed`, `ui_embed` never in the
  PC DLL; the other UI sources (`common/ui/*`) allowed in both.
- [X] T032 Run 004's H1 and 003's S1 with this core on the laptop (no regression; the per-frame hook's
  cost unchanged while the UI is hidden) and record them in `docs/verification/pc-ui.md`.
- [ ] T033 Build and test every preset (`host`, `embed-linux-x86_64`, MSVC x86/x64) and CI.

---

## Dependencies & Execution Order

- **Setup**: T001 → T002; T003, T004, T005 in parallel after T002.
- **Foundational**: T006–T008 (parallel) → T009, T010, T011.
- **US1**: T012 → T013 → T014 → T015 → T016 (in game).
- **US2**: needs US1's frame path. T017 → T018 → T019 → T020.
- **US3**: needs T013. T021, T022 → T023 → T024.
- **sa_modern slice**: needs US1–US2 (and T023 for the mockup panel). T025 → T026 → T027 → T028.
- **Polish**: T029–T031 any time after Phase 2; T032, T033 last.

## Parallel Opportunities

- Setup: T003, T004, T005. Foundational tests: T006, T007, T008. US3 tests: T021, T022.
- Polish: T029, T030, T031.

```text
T006 tests/host/test_ui_renderer.cpp
T007 tests/host/test_ui_input.cpp
T008 tests/host/test_hook_registry.cpp
```

## Implementation Strategy

1. **MVP (retail, US1)**: Phases 1–3: the notice on retail through the RW Im2D renderer.
2. **US2**: the mockup Mods window and input capture.
3. **US3**: panels and containment.
4. **sa_modern slice**: embed API, the sa_modern PR, every target and renderer.
5. **Polish**: matrix, docs, regressions.

**In-game prerequisites**: the laptop setup from 003/004 (`C:\gtasa-test\sym3-game`, the run driver);
sa_modern builds for Linux (Xvfb) and Windows.
