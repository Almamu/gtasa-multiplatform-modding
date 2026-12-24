# Contract: Embed API additions for the UI (sa_modern)

Appended to `include/gtasamf/embed.h` (C, versioned by `struct_size`; spec 002's embed API). The
RenderWare table travels in `gtasamf_embed_start`'s host struct (the start call, Principle VIII's
exception); the two per-frame calls are made at the points retail hooks (Principle VIII). The two
per-frame functions are implemented **in the embedded core itself** (C functions of the same static
library), not through the embed glue and the loader↔core boundary: that ABI is unchanged.

## Functions

```c
/* As built: include/gtasamf/embed.h is the reference. */
typedef struct gtasamf_embed_rw {
    gtasamf_u32 struct_size;
    void* (*raster_create)(int width, int height, int depth, int flags);
    unsigned char* (*raster_lock)(void* raster, int level, int flags);
    void (*raster_unlock)(void* raster);
    void (*raster_destroy)(void* raster);
    int (*raster_stride)(void* raster);               /* bytes a row of a locked raster */
    int (*render_state_set)(int state, void* value);
    int (*render_state_get)(int state, void* value);  /* optional: states restored after the UI */
    int (*im2d_render_indexed)(int prim, void* verts, int nverts, unsigned short* indices, int nindices);
    float (*near_screen_z)(void);
    float (*recip_near_z)(void);
    gtasamf_u32 vertex_size;
    void (*write_vertex)(void* dst, float x, float y, float z, float rhw, gtasamf_u32 argb, float u, float v);
    int raster_format;                                /* rwRASTERFORMAT8888 */
    int pixel_order;                                  /* locked 8888 bytes: 0 B,G,R,A; 1 R,G,B,A */
} gtasamf_embed_rw;
/* gtasamf_embed_host gains, at its end (GTASAMF_EMBED_HOST_V3_SIZE):
       const gtasamf_embed_rw* rw;     optional: no table, the UI is unavailable */

/* Right after CPad::UpdatePads() returns: the four CPad states, the screen size, and the menu's
   cursor (CMenuManager::WinMousePosX/Y) or -1. Returns 1 when the UI took the input; the core has
   then copied the old states over the new ones itself (as the retail after-hook does). */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_after_update_pads(void* new_keyboard, const void* old_keyboard,
                                                         void* new_mouse, const void* old_mouse,
                                                         gtasamf_i32 screen_w, gtasamf_i32 screen_h,
                                                         gtasamf_i32 cursor_x, gtasamf_i32 cursor_y);

/* Inside drawMenu(), right after FrontEndMenuManager.DrawFrontEnd() returns (in the camera update). */
void GTASAMF_CDECL gtasamf_embed_after_draw_menu(gtasamf_i32 menu_active, gtasamf_u32 game_state);
```

**Changed during implementation** (T014–T016, T026): the table gained `raster_stride`,
`render_state_get` and `pixel_order` (the renderer needs the locked pitch, restores the game's
states, and must know the atlas's byte order); `after_update_pads` takes the old states and the
menu's cursor too, so the core detects key presses and swallows the input itself, the same work as
the retail hook. Unavailable reasons gain `rw-table-missing`.

## Hook equivalents (Principle VIII)

| sa_modern call | Placed | Retail equivalent |
|---|---|---|
| `gtasamf_embed_host.rw` | in the start call itself (VIII's start/stop exception) | the PC backend fills the same table from the symbols file and `RwEngineInstance` |
| `gtasamf_embed_after_update_pads` | after `CPad::UpdatePads()` returns | after-hook on `?UpdatePads@CPad@@SAXXZ`; the core reads `CPad::NewKeyState`, `OldKeyState`, `NewMouseControllerState`, `OldMouseControllerState` and `CMenuManager::WinMousePosX/Y` by symbol and swallows itself |
| `gtasamf_embed_after_draw_menu` | inside `drawMenu()`, after `DrawFrontEnd()` returns | after-hook on `?DrawFrontEnd@CMenuManager@@QAEXXZ` (`drawMenu()` is inlined on PC); the core reads `m_bMenuActive` and `gGameState` by symbol |

## Rules

- Both per-frame functions are no-ops before `gtasamf_embed_start` or after `gtasamf_embed_stop`,
  and when the UI is unavailable (no `rw` table, a missing table entry, a failed atlas): the game runs
  unchanged.
- The core copies the `rw` table at start (the function pointers stay valid for the process); every
  other host pointer is read during its call only. No allocation crosses the boundary.
- Called on the game's main thread.

## Added after manual testing: the menu's area

```c
/* Where the game draws its menu, in screen pixels; until called, and with w or h <= 0, the whole
   screen. Call it before gtasamf_embed_after_draw_menu when the area changes. */
void GTASAMF_CDECL gtasamf_embed_menu_area(gtasamf_i32 x, gtasamf_i32 y, gtasamf_i32 w, gtasamf_i32 h);
```

sa_modern with Widescreen off draws the front end as a 4:3 box in the middle of a wider screen
(`CSprite2d::BeginCentred43`), and `CMenuManager::UserInput` maps and clamps the menu's cursor into
that box. Without the area, the notice and the window sat in the black bar at the left, where the
cursor can't go. With it, the notice is placed in the box's bottom-left (the same margins and keep-out,
measured on the box), the windows' first places are measured from the box's top-left, and the UI's
cursor is clamped to the box. Retail equivalent: none needed; PC 1.0's menu always fills the screen
(the whole screen is the default).
