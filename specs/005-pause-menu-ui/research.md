# Research: Pause-Menu Notice and the Framework's UI

Decisions for [plan.md](./plan.md). Reference: gtasa-windows-matching at the `symbols` release's
revision `ea41f44e7` (`src/Game/Core/Main.cpp`, `Pad.h`, `FrontEnd/Frontend.h`, `win/GameState.h`),
the retail compact 1.0 symbols file, sa_modern at `05b785315` (README: renderers).

## R1. Delivery in two slices

**Decision**: one spec, implemented and verified in two slices:
1. **Retail PC (ASI)**: hooks, the RenderWare UI renderer, input, notice, UI, panels. The MVP.
2. **sa_modern (embedded)**: the embed API additions here, and a separate sa_modern PR that calls
   them at the same points (R3) on every target and renderer.

**Rationale**: the user chose every supported build (spec clarification), but the two halves are
verified on different machines and the second needs an sa_modern change; slicing keeps each PR
reviewable and lets retail ship first. Both use the same core code (R4–R8).

## R2. Where the notice and UI are drawn, and when the game's menu is open

**Decision**: right **after** `CMenuManager::DrawFrontEnd` (`?DrawFrontEnd@CMenuManager@@QAEXXZ`,
0x57c290, `thiscall`), which `drawMenu()` calls only when `FrontEndMenuManager.m_bMenuActive`.
`drawMenu()` runs inside the camera's update, both in play (`Idle`, `Main.cpp:997`) and on the
start-up menu (`FrontendIdle`, `Main.cpp:898`).
The core draws whenever `m_bMenuActive` is true: the pause menu in play and the start-up menu
(spec clarification 2026-12-24: both). `gGameState` is still read, only to log which menu it was.

**Rationale**: drawing after the menu puts the notice on top of it in the same frame, with the
camera's 2D state already set up. Both flags are plain data (`?FrontEndMenuManager@@3VCMenuManager@@A`
+0x5c, `?gGameState@@3IA`), read through the symbols file.

**Correction (T016, in game)**: the plan first named `drawMenu()` itself (`?drawMenu@@YAXXZ`,
0x53e530). In PC 1.0 the compiler inlined it into `Idle` and `FrontendIdle`: the function exists but is
never called (the after-hook counted 0 calls in a session with 396 menu frames), so the retail target
is what it calls. sa_modern's call sits at the same place in source: inside `drawMenu()`, right
after `DrawFrontEnd()` returns (contracts/embed-ui.md).

**Alternatives**: `drawMenu()` (inlined on PC, above); `DoRWStuffEndOfFrame` (runs every frame, menu or not; we'd re-derive the menu state).

## R3. Hook kinds: 004's registry gains "after" hooks

**Decision**: the registry's targets get a kind, `before` (004) or `after`: an after-detour calls
the original first, then the dispatcher. This feature adds two after-targets on retail:
- `?DrawFrontEnd@CMenuManager@@QAEXXZ` → draw (R2; a `thiscall` member, detoured as `__fastcall`);
- `?UpdatePads@CPad@@SAXXZ` (0x541dd0) → input (R5).

On sa_modern the game calls the core at the same two places (Principle VIII, "after it returns"):
`gtasamf_embed_after_draw_menu(...)` right after `DrawFrontEnd()` returns inside `drawMenu()`, and
`gtasamf_embed_after_update_pads(...)` right after `CPad::UpdatePads()` returns (contracts/embed-ui.md).

**Rationale**: both points need the game's own work done first (the menu drawn; this frame's input
read). "After" is one of Principle VIII's three shapes, so retail and sa_modern stay equivalent.

## R4. Drawing: one ImGui renderer on RenderWare's Im2D

**Decision**: the core renders ImGui's draw lists through **RenderWare's 2D immediate mode**
(Im2D), the API the game's own HUD and menus use on every renderer:
- the font atlas is an `RwRaster` (RGBA, created and locked through RW);
- each draw command sets RW's render states (texture raster, vertex alpha, src/dst blend, no Z test
  or write, no culling) and calls `RwIm2DRenderIndexedPrimitive(triangle list)`;
- ImGui's clip rectangles are applied on the CPU (each triangle clipped to its command's rectangle),
  since RW 3.6 has no scissor state;
- the RW functions come through a small table (`UiRwApi`, contracts/ui-renderer.md): on retail,
  from the symbols file (`RwRasterCreate`, `RwRasterLock`, `RwRasterUnlock`, `RwRasterDestroy`) and
  the device table behind `RwEngineInstance` (`fpRenderStateSet`, `fpIm2DRenderIndexedPrimitive`),
  with the D3D9 `RwIm2DVertex` layout; on sa_modern, filled by sa_modern at start (its own RW, its
  own vertex layout) through the embed API.

**Rationale**: sa_modern's RW drivers implement Im2D on Direct3D 9, OpenGL, GL ES 2, Vulkan and
Metal (the game's menus draw through it everywhere), so one renderer covers every build and
renderer in scope. RW restores its rasters after a lost device (alt-tab), so the UI survives it
like the game's own textures. The renderer and its clipping are pure code, testable on the host
against a fake table.

**Confirmed (T005, sa_modern `05b785315`)**: Windows' three renderers (Direct3D 9, OpenGL, Vulkan)
all run under RW's D3D9 driver, whose device table has `fpIm2DRenderIndexedPrimitive`
(`src/RenderWare/driver/d3d9/d3d92drend.c`); Linux and macOS (GL ES 2, Vulkan, Metal) run under
RWMBR, which implements it in `port/linux/renderer/RWMBR/SDK/driver/mbr/baim2dgl.cpp`. Every target
uses PC's `RwIm2DVertex` = `RwD3D9Vertex` (x, y, z, rhw, emissiveColor, u, v; 28 bytes, also on
64-bit: `port/linux/renderer/rwmbr_pc.h` makes RWMBR's `RwOpenGLVertex` that type). So one vertex
writer serves all builds; `write_vertex` stays in the table in case a future target differs.

**Alternatives**: Dear ImGui's own backends per graphics API (DX9, OpenGL3/GLES, Vulkan, Metal):
four to five backends, each needing renderer handles from sa_modern (Vulkan command buffers and
render passes, Metal encoders) and its own verification; rejected for scope and risk. Direct3D 9 on
retail only: doesn't serve sa_modern.

## R5. Input: from the game's own pad state, swallowed while the UI is open

**Decision**: after `CPad::UpdatePads` (R3), the core reads this frame's keyboard and mouse state
from the game's `CPad::NewKeyState` (`CKeyboardState`: `kFunc[12]`, `kAscii[256]` at +0x18, the
named keys after) and `CPad::NewMouseControllerState` (`CMouseControllerState`: buttons, wheel,
`m_AmountMoved`), into a neutral `UiInput` (contracts/ui-renderer.md). The cursor is the game's own
where the platform has one: on PC the menu's cursor follows the Windows cursor
(`CMenuManager::WinMousePosX/Y`, +0xe0/+0xe4, set from `WM_MOUSEMOVE`, so it keeps moving while the
pads are swallowed), and the UI uses it. Without one it is the sum of `m_AmountMoved`, clamped to the screen. Either way,
while the UI is open ImGui draws the cursor (`MouseDrawCursor`) on top of its windows: the game draws
its own inside `DrawFrontEnd`, before the UI, so the windows would cover it (found in manual testing). F10 and text count as
newly pressed only when up in both the game's previous state and the UI's own last frame (the
swallow leaves the game's previous state stale). Text comes from
`kAscii` key presses (English UI). While the UI is open the core then copies the previous states
over the new ones, so the menu sees no new input (spec FR-007).

On sa_modern the game passes the same two states (they hold only 16-bit integers, bytes and floats,
the same layout on 64-bit) to `gtasamf_embed_after_update_pads`, which returns whether to swallow
them.

**Rationale**: the game already gathers keyboard and mouse into these structures on every platform
(sa_modern's ports map SDL and Win32 to them), so one input path serves all builds, and swallowing
is a copy the game itself understands. No window-procedure hooks (retail crashes in `MainWndProc` on
focus changes; 003's notes).

## R6. Opening and closing

**Decision**: F10 (`kFunc[9]`) toggles the UI, only while the game's menu was drawn this frame or the
last; a left click inside the notice's rectangle opens it too. The UI also closes when the menu
stops being drawn (play resumed, a game started, the game exited). `CPad::UpdatePads` runs before
the menu on both paths (`FrontendIdle`: `Main.cpp:877`, then the menu's `Process`; in play,
`CGame::Process`: `Game.cpp:497`), so input is read and swallowed before the menu sees it.

## R7. UI, windows and panels

**Decision**: `core/common/ui/` holds the UI state (open/closed), for now a **mockup "Mods"
window** (spec clarification 2026-12-24): a fixed list of made-up mods (name, author, version,
description) with enable/disable checkboxes whose state lives only in the window, a "preview"
note, and gtasamf's version (or commit) and the game build line in its header; and a **panel
registry**:
`register_panel(owner, title, draw)` / `unregister_panel(id)`. Each panel's `draw` runs inside the
same C++/SEH guard as 004's dispatcher; a fault logs `UI_PANEL_FAULT` once and disables that panel.
The mockup window is itself the first registered panel (`core/mockup`). The mod-facing interface (spec clarification) will wrap this registry.

## R8. Version or commit

**Decision**: the notice shows `GTASAMF_CORE_VERSION` when it is not empty; otherwise
`GTASAMF_CORE_REVISION`, a new compile definition set by CMake from `git rev-parse --short=9 HEAD`
(with `-dirty` when tracked files changed; `unknown` without git).

## R9. Dear ImGui

**Decision**: Dear ImGui **v1.93.1** (MIT, ocornut/imgui, released 2026-11-26), vendored as source in
`third_party/imgui` at that tag with its licence and a README (as MinHook): `imgui.cpp`,
`imgui_draw.cpp`, `imgui_tables.cpp`, `imgui_widgets.cpp`, headers; no backends (R4 replaces them);
built into both the PC DLL and the embedded core (sa_modern needs the UI too), with
`IMGUI_DISABLE_DEMO_WINDOWS` and `IMGUI_DISABLE_OBSOLETE_FUNCTIONS`.

## R10. Cost and measurement (SC-004)

**Decision**: while the game's menu isn't drawn, nothing of this feature runs per frame beyond the
input after-hook's flag check. While drawing, the core times the UI frame (`NewFrame` → render) and
logs average and maximum at shutdown (`UI_STATS`).

## R11. Testing

- **Host**: the Im2D renderer against a fake `UiRwApi` (vertices, render-state calls, CPU clipping
  against rectangles); the notice (text, version/commit fallback, position at several resolutions);
  input translation and swallowing; panel registry and fault containment (C++).
- **Windows `tests/pc`**: panel SEH containment; the after-hook kind through MinHook.
- **In game**: quickstart P1–P8 (retail, laptop) and M1–M5 (sa_modern, per target and renderer).
