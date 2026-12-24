/* Embed API: how a host game that links gtasamf (sa_modern) starts and stops it.
 * specs/002-sa-modern-embed/contracts/embed-api.md. Must compile as C89 and C++98. */
#ifndef GTASAMF_EMBED_H
#define GTASAMF_EMBED_H

#include "gtasamf/boundary.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Since gtasamf 0.3 (spec 005): the host's RenderWare, for the UI (the notice in the game's menus
 * and the framework's window). Passed at start in gtasamf_embed_host.rw; the core copies it. The
 * functions are called only once the game draws its menu, on the main thread. */
typedef struct gtasamf_embed_rw {
    gtasamf_u32 struct_size;   /* sizeof(gtasamf_embed_rw) as built by the host */
    void* (*raster_create)(int width, int height, int depth, int flags); /* RwRasterCreate */
    unsigned char* (*raster_lock)(void* raster, int level, int flags);   /* RwRasterLock */
    void (*raster_unlock)(void* raster);                                  /* RwRasterUnlock */
    void (*raster_destroy)(void* raster);                                 /* RwRasterDestroy */
    int (*raster_stride)(void* raster);    /* bytes a row of a locked raster (RwRasterGetStride) */
    int (*render_state_set)(int state, void* value);                      /* RwRenderStateSet */
    int (*render_state_get)(int state, void* value); /* RwRenderStateGet; NULL: states not restored */
    int (*im2d_render_indexed)(int prim, void* verts, int nverts, unsigned short* indices,
                               int nindices);         /* RwIm2DRenderIndexedPrimitive */
    float (*near_screen_z)(void);      /* the z the game's 2D uses (CSprite2d::NearScreenZ) */
    float (*recip_near_z)(void);       /* its 1/w (CSprite2d::RecipNearClip) */
    gtasamf_u32 vertex_size;           /* sizeof(RwIm2DVertex) */
    /* Writes one RwIm2DVertex; argb is 0xAARRGGBB. */
    void (*write_vertex)(void* dst, float x, float y, float z, float rhw, gtasamf_u32 argb,
                         float u, float v);
    int raster_format;                 /* the 32-bit format's flags (rwRASTERFORMAT8888: 0x500) */
    int pixel_order;                   /* a locked 8888 raster's bytes: 0 B,G,R,A; 1 R,G,B,A */
} gtasamf_embed_rw;

/* Spec 006: what mods may read and change in the game, from the host's own classes (the start
 * exception of Principle VIII, as the RenderWare table). Every member is optional: a NULL entry turns
 * off its capability (contracts/embed-game.md; retail reads the same through the symbols file). */
typedef struct gtasamf_embed_game {
    gtasamf_u32 struct_size;   /* sizeof(gtasamf_embed_game) as built by the host */
    /* player: return 0 when there's no player (no game running) */
    int  (*player_position)(float out_xyz[3]);
    int  (*player_status)(float* health, float* armour, gtasamf_i32* money, gtasamf_i32* wanted);
    gtasamf_i32 (*player_vehicle_model)(void);                 /* -1 on foot */
    /* the main mission script's globals and the stats; 0 when there's no such one */
    int  (*script_global)(gtasamf_i32 index, gtasamf_i32* out);
    int  (*stat_get)(gtasamf_i32 id, float* out);
    /* gang territories */
    gtasamf_i32 (*zone_count)(void);
    int  (*zone_info)(gtasamf_i32 zone, float centre_xy[2], gtasamf_u8 densities[10], gtasamf_i32* owner);
    /* collectibles: kind 0 tag, 1 snapshot, 2 horseshoe, 3 oyster, 4 unique jump */
    gtasamf_i32 (*collectible_count)(gtasamf_i32 kind);
    int  (*collectible_get)(gtasamf_i32 kind, gtasamf_i32 i, float out_xyz[3], gtasamf_i32* collected);
    /* radar blips: the game's own (CRadar); blip_add returns the game's blip handle, or -1 */
    gtasamf_i32 (*blip_add)(const float xyz[3], gtasamf_i32 icon, gtasamf_u32 rgba);
    void (*blip_move)(gtasamf_i32 blip, const float xyz[3]);
    void (*blip_always_visible)(gtasamf_i32 blip, gtasamf_i32 on);
    void (*blip_remove)(gtasamf_i32 blip);
    /* the game's help box */
    void (*help_message)(const char* utf8);
} gtasamf_embed_game;

typedef struct gtasamf_embed_host {
    gtasamf_u32 struct_size;   /* sizeof(gtasamf_embed_host) as built by the host */
    const char* product;       /* UTF-8, "sa_modern" */
    const char* version;       /* UTF-8, the host's release version */
    const char* revision;      /* UTF-8, the host's source commit */
    const char* user_dir;      /* UTF-8 per-user data folder: required on Linux/macOS, ignored on
                                  Windows (may be NULL) */
    /* Since gtasamf 0.3 (GTASAMF_EMBED_HOST_V2_SIZE); a host built with an older header passes
       the smaller struct_size and has neither. Both optional: */
    gtasamf_host_log_fn log;   /* the host's logger: each session-log line also goes there (see
                                  gtasamf/boundary.h); NULL for none. session.log is still written */
    void* log_user;            /* passed back to log as is */
    /* Since gtasamf 0.3, spec 005 (GTASAMF_EMBED_HOST_V3_SIZE). Optional: NULL (or an older
       struct_size) and the UI is unavailable. */
    const gtasamf_embed_rw* rw;
    /* Since gtasamf 0.4, spec 006 (GTASAMF_EMBED_HOST_V4_SIZE). Optional: NULL (or an older
       struct_size) and the game capabilities are unavailable to mods. */
    const gtasamf_embed_game* game;
} gtasamf_embed_host;

#define GTASAMF_EMBED_HOST_V1_SIZE \
    (offsetof(gtasamf_embed_host, user_dir) + sizeof(const char*))
#define GTASAMF_EMBED_HOST_V2_SIZE \
    (offsetof(gtasamf_embed_host, log_user) + sizeof(void*))
#define GTASAMF_EMBED_HOST_V3_SIZE \
    (offsetof(gtasamf_embed_host, rw) + sizeof(const gtasamf_embed_rw*))
#define GTASAMF_EMBED_HOST_V4_SIZE \
    (offsetof(gtasamf_embed_host, game) + sizeof(const gtasamf_embed_game*))

/* Starts the framework once per process: GTASAMF_START_READY / _REFUSED / _FAILED. Never throws,
 * aborts or shows UI; a second call returns the first result. Call it from the thread that runs
 * the game's entry function, before the game's own initialisation. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_start(const gtasamf_embed_host* host);

/* Stops the framework. Idempotent, safe without a prior start; also registered with atexit(). */
void GTASAMF_CDECL gtasamf_embed_stop(void);

/* Spec 005, the UI. Both are no-ops before start, after stop, and when the UI is unavailable.
 * Main thread only. Retail makes the same calls as after-hooks (docs/embedding.md). */

/* Right after CPad::UpdatePads() returns. The four point at CPad::NewKeyState, OldKeyState,
 * NewMouseControllerState and OldMouseControllerState (the same layout on every target).
 * cursor_x/cursor_y: the game's menu cursor in screen pixels (CMenuManager::WinMousePosX/Y), or -1
 * for none. Returns 1 when the UI took this frame's input: the core has then copied the old states
 * over the new ones, so the game sees no new input. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_after_update_pads(void* new_keyboard, const void* old_keyboard,
                                                         void* new_mouse, const void* old_mouse,
                                                         gtasamf_i32 screen_w, gtasamf_i32 screen_h,
                                                         gtasamf_i32 cursor_x, gtasamf_i32 cursor_y);

/* Inside drawMenu(), right after FrontEndMenuManager.DrawFrontEnd() returns (in the camera
 * update). menu_active: FrontEndMenuManager.m_bMenuActive; game_state: gGameState. */
void GTASAMF_CDECL gtasamf_embed_after_draw_menu(gtasamf_i32 menu_active, gtasamf_u32 game_state);

/* Where the game draws its menu, in screen pixels (sa_modern's widescreen setting draws it as a 4:3
 * box in the middle, and the menu's cursor can't leave it). Call it before
 * gtasamf_embed_after_draw_menu when the area changes; until then, and with w or h <= 0, the whole
 * screen. The notice, the UI's windows and its cursor stay inside it. Since gtasamf 0.3 (spec 005). */
void GTASAMF_CDECL gtasamf_embed_menu_area(gtasamf_i32 x, gtasamf_i32 y, gtasamf_i32 w, gtasamf_i32 h);

/* Spec 006, the mods' lifecycle (the same points retail hooks, contracts/embed-game.md). Main thread
 * only; no-ops before start, after stop, and when mods are unavailable. Since gtasamf 0.4. */

/* At the start of CGame::Process(), each frame while a game runs. The first frame of a game (none
 * running before it) sends the mods on_game_start. */
void GTASAMF_CDECL gtasamf_embed_frame(void);

/* At the start of CGame::Shutdown() and CGame::ShutDownForRestart(): the mods get on_game_end. */
void GTASAMF_CDECL gtasamf_embed_game_end(void);

/* Asked by the game in the five gang-war functions (CGangWars::AddKillToProvocation, PickZoneToAttack,
 * StartOffensiveGangWar, UpdateTerritoryUnderControlPercentage, CTheZones::FillZonesWithGangColours;
 * retail replaces the same five): the mods' policy, or the game's own rules when none sets it.
 * what: 0 fightable(gang) 1/0, 1 defensive wars anywhere 1/0, 2 zone colour mode (0 owner, 1 blend). */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_gang_policy(gtasamf_i32 what, gtasamf_i32 gang);

/* Right after CHud::Draw() returns, each frame in play: gtasamf draws the mods' notifications. */
void GTASAMF_CDECL gtasamf_embed_after_hud_draw(gtasamf_i32 screen_w, gtasamf_i32 screen_h);

#if defined(_WIN32)
/* Exported from the host executable. An ASI loader (ABI >= 1.1) that finds it calls it and stands
 * aside: the embedded session records the DUPLICATE. Safe under the Windows loader lock. */
#if defined(GTASAMF_EMBED_EXPORT_NOTE)
__declspec(dllexport)
#endif
void GTASAMF_CDECL gtasamf_embed_note_entrypoint(const char* kind, const char* path);
#define GTASAMF_EMBED_NOTE_NAME "gtasamf_embed_note_entrypoint"
typedef void (GTASAMF_CDECL *gtasamf_embed_note_fn)(const char* kind, const char* path);
#endif

#ifdef __cplusplus
}
#endif

#endif /* GTASAMF_EMBED_H */
