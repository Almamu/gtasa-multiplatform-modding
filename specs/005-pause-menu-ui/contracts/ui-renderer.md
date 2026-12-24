# Contract: UI Renderer and Input (core-internal)

How the core draws ImGui through RenderWare Im2D and reads input (research R4, R5). Internal to the
core; the same code on retail (filled from the symbols file) and sa_modern (filled by the host
through contracts/embed-ui.md).

## UiRwApi: what the renderer needs from the game's RenderWare

| Member | RW equivalent | Retail source |
|---|---|---|
| `raster_create(w, h, depth, flags) → raster` | `RwRasterCreate` | symbol `RwRasterCreate` |
| `raster_lock(raster, level, flags) → bytes` | `RwRasterLock` | symbol `RwRasterLock` |
| `raster_unlock(raster)` | `RwRasterUnlock` | symbol `RwRasterUnlock` |
| `raster_destroy(raster)` | `RwRasterDestroy` | symbol `RwRasterDestroy` |
| `render_state_set(state, value) → ok` | `RwRenderStateSet` | `RwEngineInstance`'s device `fpRenderStateSet` |
| `im2d_render_indexed(prim, verts, n, idx, ni) → ok` | `RwIm2DRenderIndexedPrimitive` | the device's `fpIm2DRenderIndexedPrimitive` |
| `near_screen_z`, `recip_near_z` | `RwIm2DGetNearScreenZ`, camera's recip Z | the device's `zBufferNear`; the current camera |
| `vertex_size` | `sizeof(RwIm2DVertex)` | 28 (D3D9: x, y, z, rhw, colour, u, v) |
| `write_vertex(dst, x, y, z, rhw, rgba, u, v)` | RW's `RwIm2DVertexSet*` macros | the D3D9 layout |
| `raster_format` | the RGBA format the raster is created in | `rwRASTERFORMAT8888` |

The RW offsets behind `RwEngineInstance` are RW 3.6's and live in the PC backend (Principle III).

## Rendering rules

- One `UiRenderer::render(ImDrawData*)` per drawn frame, after the menu (research R2).
- States set before drawing and restored after: texture raster, vertex alpha on, src alpha /
  inverse src alpha blending, Z test and write off, no culling, address clamp, linear filter.
- Each `ImDrawCmd` is clipped on the CPU to its `ClipRect`; triangles fully outside are dropped and
  partially inside ones are split (Sutherland–Hodgman), so no pixel is drawn outside its rectangle.
- The font atlas is created once (RGBA) and destroyed at stop. A failed `raster_create` or render
  call leaves the UI unavailable for the session (logged), never a crash.

## UiInput: one frame's input

| Field | From (retail and sa_modern) |
|---|---|
| `screen_w`, `screen_h` | the camera raster's size (retail `RsGlobal.maximumWidth/Height`; host-given on sa_modern) |
| `dt` | seconds since the last UI frame |
| `cursor` | the game's cursor where it has one (PC: `CMenuManager::WinMousePosX/Y`), else the running sum of `m_AmountMoved` |
| `wheel` | `CMouseControllerState.m_fWheelMoved` |
| `mouse_buttons` | left, right, middle |
| `keys` | `CKeyboardState`: `kFunc[12]`, `kAscii[256]`, Esc, Enter, Backspace, Tab, arrows, Home/End, Delete, Shift/Ctrl/Alt |

- The cursor is the game's where it has one, otherwise the running sum of the deltas, clamped to the
  screen. While the UI is open ImGui draws it on top of the windows (the game's own is drawn under them).
- Text: a key newly down in `kAscii` (with Shift applied) is one character.
- Swallow: while the UI is open, after reading, the new keyboard and mouse states are replaced by the
  previous ones (retail: the core writes them; sa_modern: the call returns 1 and the game does it),
  so the game sees no new input.
- F10 (`kFunc[9]`) newly down toggles the UI, only while the game's menu was drawn this or the last
  frame.
