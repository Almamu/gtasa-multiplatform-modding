/* Embed API: how a host game that links gtasamf (sa_modern) starts and stops
 * it. specs/002-sa-modern-embed/contracts/embed-api.md. Must compile as C89 and
 * C++98. */
#ifndef GTASAMF_EMBED_H
#define GTASAMF_EMBED_H

#include "gtasamf/boundary.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Since gtasamf 0.3 (spec 005): the host's RenderWare, for the UI (the notice
 * in the game's menus and the framework's window). Passed at start in
 * gtasamf_embed_host.rw; the core copies it. The functions are called only once
 * the game draws its menu, on the main thread. */
typedef struct gtasamf_embed_rw {
  gtasamf_u32 struct_size; /* sizeof(gtasamf_embed_rw) as built by the host */
  void *(*raster_create)(int width, int height, int depth,
                         int flags); /* RwRasterCreate */
  unsigned char *(*raster_lock)(void *raster, int level,
                                int flags); /* RwRasterLock */
  void (*raster_unlock)(void *raster);      /* RwRasterUnlock */
  void (*raster_destroy)(void *raster);     /* RwRasterDestroy */
  int (*raster_stride)(
      void *raster); /* bytes a row of a locked raster (RwRasterGetStride) */
  int (*render_state_set)(int state, void *value); /* RwRenderStateSet */
  int (*render_state_get)(
      int state, void *value); /* RwRenderStateGet; NULL: states not restored */
  int (*im2d_render_indexed)(int prim, void *verts, int nverts,
                             unsigned short *indices,
                             int nindices); /* RwIm2DRenderIndexedPrimitive */
  float (*near_screen_z)(
      void); /* the z the game's 2D uses (CSprite2d::NearScreenZ) */
  float (*recip_near_z)(void); /* its 1/w (CSprite2d::RecipNearClip) */
  gtasamf_u32 vertex_size;     /* sizeof(RwIm2DVertex) */
  /* Writes one RwIm2DVertex; argb is 0xAARRGGBB. */
  void (*write_vertex)(void *dst, float x, float y, float z, float rhw,
                       gtasamf_u32 argb, float u, float v);
  int raster_format; /* the 32-bit format's flags (rwRASTERFORMAT8888: 0x500) */
  int pixel_order;   /* a locked 8888 raster's bytes: 0 B,G,R,A; 1 R,G,B,A */
} gtasamf_embed_rw;

/* Spec 006: what mods may read and change in the game, from the host's own
 * classes (the start exception of Principle VIII, as the RenderWare table).
 * Every member is optional: a NULL entry turns off its capability
 * (contracts/embed-game.md; retail reads the same through the symbols file). */
/* Spec 006: the game's types the gang-war functions use, as gtasamf sees them.
 * CVector is complete; CZone (0x20 bytes), CZoneInfo (0x11 bytes, with
 * bit-fields) and CAutomobile are only pointed to here: their layouts are PC's,
 * defined in gtasamf's core (common/mods/gang_wars.h). */
typedef gtasamf_u8 gtasamf_bool8; /* the game's bool / Bool8 */
typedef struct gtasamf_cvector {
  float x, y, z;
} gtasamf_cvector;                                      /* CVector */
typedef struct gtasamf_czone gtasamf_czone;             /* CZone */
typedef struct gtasamf_czone_info gtasamf_czone_info;   /* CZoneInfo */
typedef struct gtasamf_cautomobile gtasamf_cautomobile; /* CAutomobile */

#ifdef __cplusplus
/* The game's own names for these types. In a namespace, so a host that has the
 * real CZone, CVector and CAutomobile (sa_modern) keeps them; `using namespace
 * gtasamf::game;` where there are none. */
namespace gtasamf {
namespace game {
typedef ::gtasamf_bool8 Bool8;
typedef ::gtasamf_cvector CVector;
typedef ::gtasamf_czone CZone;
typedef ::gtasamf_czone_info CZoneInfo;
typedef ::gtasamf_cautomobile CAutomobile;
} // namespace game
} // namespace gtasamf
#endif

/* Spec 006: what gtasamf's five gang-war functions read, write and call: the
 * game's own statics and functions, named as in the game and typed as there.
 * Everything here is data or a function a symbols file names, so retail fills
 * the same table from PC 1.0's (constitution VIII); the functions are the
 * game's own (cdecl static members), except text_get, which stands for
 * TheText.Get(key) (a member function). Every member is required. */
typedef struct gtasamf_embed_gang_wars {
  gtasamf_u32
      struct_size; /* sizeof(gtasamf_embed_gang_wars) as built by the host */
  /* CTheZones */
  gtasamf_czone *NavigationZoneArray;
  const gtasamf_u16 *TotalNumberOfNavigationZones;
  gtasamf_czone_info *ZoneInfoArray;
  const gtasamf_u16 *TotalNumberOfZoneInfos;
  /* CGangWars */
  gtasamf_bool8 *bCanTriggerGangWarWhenOnAMission;
  float *Provocation;
  gtasamf_i32 *NumSpecificZones;
  gtasamf_i32 *aSpecificZones; /* [GANGWAR_MAX_SPECIFIC_ZONES] */
  gtasamf_i32 *Gang1;
  gtasamf_i32 *Gang2;
  gtasamf_czone_info **pZoneInfoToFightOver;
  gtasamf_czone **pZoneToFightOver;
  gtasamf_cvector *PointOfAttack;
  gtasamf_cvector *CoorsOfPlayerAtStartOfWar;
  float *Difficulty;
  float *TerritoryUnderControlPercentage;
  gtasamf_i32 *State;
  gtasamf_i32 *State2;
  gtasamf_u32 *TimeStarted;
  gtasamf_i32 *WarFerocity;
  gtasamf_bool8 *bTrainingMission;
  gtasamf_cautomobile **pDriveByCar;
  gtasamf_i32 *GangRatings;        /* [3] */
  gtasamf_i32 *GangRatingStrength; /* [3] */
  /* the gangs' colours (Peds/Gangs) */
  const gtasamf_u8 *gaGangColoursR; /* [NUM_GANGS] */
  const gtasamf_u8 *gaGangColoursG;
  const gtasamf_u8 *gaGangColoursB;
  /* CTimer */
  const gtasamf_u32 *m_snTimeInMilliseconds;
  /* the game's functions */
  gtasamf_bool8(GTASAMF_CDECL *IsPlayerOnAMission)(void); /* CTheScripts:: */
  void(GTASAMF_CDECL *InitSequence)(gtasamf_i32 NumElements); /* CCarCtrl:: */
  gtasamf_i32(GTASAMF_CDECL *FindSequenceElement)(
      gtasamf_i32 Element); /* CCarCtrl:: */
  float(GTASAMF_CDECL *Calc2DDistanceBetween2Zones)(
      gtasamf_czone *pZone1, gtasamf_czone *pZone2); /* CTheZones:: */
  gtasamf_cvector(GTASAMF_CDECL *FindPlayerCoors)(gtasamf_i32 Player);
  gtasamf_czone_info *(GTASAMF_CDECL *GetZoneInfo)(
      const gtasamf_cvector *pPos, gtasamf_czone **ppZone); /* CTheZones:: */
  gtasamf_bool8(GTASAMF_CDECL *CanPlayerStartAGangWarHere)(
      gtasamf_czone_info *pZoneInfo);                    /* CGangWars:: */
  float(GTASAMF_CDECL *GetStatValue)(gtasamf_u16 index); /* CStats:: */
  void(GTASAMF_CDECL *SetStatValue)(gtasamf_u16 index,
                                    float value);   /* CStats:: */
  char *(GTASAMF_CDECL *text_get)(const char *key); /* TheText.Get(key) */
  void(GTASAMF_CDECL *AddMessage)(
      char *pText, gtasamf_u32 Duration, gtasamf_u16 Flag,
      gtasamf_bool8 bPreviousBrief); /* CMessages:: */
  void(GTASAMF_CDECL *AddToPreviousBriefArray)(char *pText, gtasamf_i32 n1,
                                               gtasamf_i32 n2, gtasamf_i32 n3,
                                               gtasamf_i32 n4, gtasamf_i32 n5,
                                               gtasamf_i32 n6,
                                               char *pString); /* CMessages:: */
  void(GTASAMF_CDECL *ClearTheStreets)(void);                  /* CGangWars:: */
  void(GTASAMF_CDECL *TellGangMembersTo)(gtasamf_i32 Command); /* CGangWars:: */
} gtasamf_embed_gang_wars;

/* Spec 008: what the resource packs need from the game
 * (contracts/embed-resources.md). The archives kind needs every member of its
 * group; the other kinds need only the host to make their calls
 * (`calls`). Strings are UTF-8. */
#define GTASAMF_EMBED_RES_LOOSE                                                \
  1u                                /* the host calls gtasamf_embed_open_path  \
                                     */
#define GTASAMF_EMBED_RES_SOUNDS 2u /* ... gtasamf_embed_sound */
#define GTASAMF_EMBED_RES_TRACKS 4u /* ... gtasamf_embed_track */
#define GTASAMF_EMBED_RES_TRACKS_WAV                                           \
  8u /* replacement tracks are played as WAV (the core's cache) */
typedef struct gtasamf_embed_resources {
  gtasamf_u32
      struct_size; /* sizeof(gtasamf_embed_resources) as built by the host */
  gtasamf_u32
      calls; /* GTASAMF_EMBED_RES_*: the points the host calls the core at */
  const char *game_dir; /* where the game's relative paths start; NULL: the
                           current folder */
  /* archives: CStreaming's table and archives (ms_aInfoForModel, ms_files, the
   * streaming buffer) */
  gtasamf_i32 (*archive_count)(
      void); /* registered archives (ms_files in use) */
  const char *(*archive_name)(
      gtasamf_i32 image); /* as registered: "MODELS\\GTA3.IMG" */
  gtasamf_u32 (*archive_handle)(
      gtasamf_i32 image); /* the top 8 bits of its read positions */
  gtasamf_i32 (*slot_count)(
      void); /* streaming slots (26316 on 1.0 and Android) */
  void (*slot_get)(
      gtasamf_i32 slot, gtasamf_i32 *image, gtasamf_u32 *posn,
      gtasamf_u32 *size, gtasamf_i32 *status,
      gtasamf_i32 *next_on_cd); /* CStreamingInfo; sizes in sectors */
  void (*slot_set)(gtasamf_i32 slot, gtasamf_i32 image, gtasamf_u32 posn,
                   gtasamf_u32 size);
  void (*slot_set_next_on_cd)(gtasamf_i32 slot, gtasamf_i32 next);
  gtasamf_u32 (*buffer_sectors)(void); /* ms_streamingBufferSize */
  gtasamf_i32 (*buffer_grow)(
      gtasamf_u32 sectors); /* 1 if done (the buffer isn't allocated yet) */
  gtasamf_i32 (*slot_for_name)(
      const char *entry); /* "infernus.dff" -> its slot, or -1 */
  /* optional: a channel the core read for is done (0 ok, 1 error), for a
     CdStream that waits on completions rather than polling CdStreamGetStatus;
     called on the core's reader thread */
  void (*cd_complete)(gtasamf_i32 channel, gtasamf_i32 error);
  /* optional: the game's IDE loader (CFileLoader::LoadObjectTypes). Since
     gtasamf 0.6 it isn't called: IDE loader lines are in the generated gta.dat
     (spec 009) */
  void (*load_ide)(const char *path);
  /* Since gtasamf 0.6, spec 009 (contracts/embed-data.md). Optional: NULL (or
     an older struct_size) and every entry is used. Called once per enabled
     entry when the resources session starts, before the game opens its data
     files, on the thread that starts the core. folder: absolute, UTF-8; files:
     count UTF-8 paths relative to it. Return 1 to accept; 0 to refuse, with a
     UTF-8 reason in reason[cap] (NUL-terminated; cap is 256), shown in the
     window for the session and in the session log. */
  gtasamf_i32 (*check_entry)(const char *folder, const char *const *files,
                             gtasamf_u32 count, char *reason, gtasamf_u32 cap);
} gtasamf_embed_resources;

typedef struct gtasamf_embed_game {
  gtasamf_u32 struct_size; /* sizeof(gtasamf_embed_game) as built by the host */
  /* player: return 0 when there's no player (no game running) */
  int (*player_position)(gtasamf_cvector *out);
  int (*player_status)(float *health, float *armour, gtasamf_i32 *money,
                       gtasamf_i32 *wanted);
  gtasamf_i32 (*player_vehicle_model)(void); /* -1 on foot */
  /* the main mission script's globals and the stats; 0 when there's no such one
   */
  int (*script_global)(gtasamf_i32 index, gtasamf_i32 *out);
  int (*stat_get)(gtasamf_i32 id, float *out);
  /* gang territories */
  gtasamf_i32 (*zone_count)(void);
  int (*zone_info)(gtasamf_i32 zone, float centre_xy[2],
                   gtasamf_u8 densities[10], gtasamf_i32 *owner);
  /* collectibles: kind 0 tag, 1 snapshot, 2 horseshoe, 3 oyster, 4 unique jump
   */
  gtasamf_i32 (*collectible_count)(gtasamf_i32 kind);
  int (*collectible_get)(gtasamf_i32 kind, gtasamf_i32 i, gtasamf_cvector *out,
                         gtasamf_i32 *collected);
  /* radar blips: the game's own (CRadar); blip_add returns the game's blip
   * handle, or -1 */
  gtasamf_i32 (*blip_add)(const gtasamf_cvector *at, gtasamf_i32 icon,
                          gtasamf_u32 rgba);
  void (*blip_move)(gtasamf_i32 blip, const gtasamf_cvector *at);
  void (*blip_always_visible)(gtasamf_i32 blip, gtasamf_i32 on);
  void (*blip_remove)(gtasamf_i32 blip);
  /* the game's help box */
  void (*help_message)(const char *utf8);
  /* the gang-war policy: the data and functions gtasamf's five gang-war
     functions use; NULL and the gangs capability is unavailable */
  const struct gtasamf_embed_gang_wars *gang_wars;
  /* Since gtasamf 0.5, spec 008. Optional: NULL (or an older struct_size) and
     no resource kind is served. */
  const struct gtasamf_embed_resources *resources;
} gtasamf_embed_game;

typedef struct gtasamf_embed_host {
  gtasamf_u32 struct_size; /* sizeof(gtasamf_embed_host) as built by the host */
  const char *product;     /* UTF-8, "sa_modern" */
  const char *version;     /* UTF-8, the host's release version */
  const char *revision;    /* UTF-8, the host's source commit */
  const char *user_dir; /* UTF-8 per-user data folder: required on Linux/macOS,
                           ignored on Windows (may be NULL) */
  /* Since gtasamf 0.3 (GTASAMF_EMBED_HOST_V2_SIZE); a host built with an older
     header passes the smaller struct_size and has neither. Both optional: */
  gtasamf_host_log_fn log; /* the host's logger: each session-log line also goes
                              there (see gtasamf/boundary.h); NULL for none.
                              session.log is still written */
  void *log_user;          /* passed back to log as is */
  /* Since gtasamf 0.3, spec 005 (GTASAMF_EMBED_HOST_V3_SIZE). Optional: NULL
     (or an older struct_size) and the UI is unavailable. */
  const gtasamf_embed_rw *rw;
  /* Since gtasamf 0.4, spec 006 (GTASAMF_EMBED_HOST_V4_SIZE). Optional: NULL
     (or an older struct_size) and the game capabilities are unavailable to
     mods. */
  const gtasamf_embed_game *game;
} gtasamf_embed_host;

#define GTASAMF_EMBED_HOST_V1_SIZE                                             \
  (offsetof(gtasamf_embed_host, user_dir) + sizeof(const char *))
#define GTASAMF_EMBED_HOST_V2_SIZE                                             \
  (offsetof(gtasamf_embed_host, log_user) + sizeof(void *))
#define GTASAMF_EMBED_HOST_V3_SIZE                                             \
  (offsetof(gtasamf_embed_host, rw) + sizeof(const gtasamf_embed_rw *))
#define GTASAMF_EMBED_HOST_V4_SIZE                                             \
  (offsetof(gtasamf_embed_host, game) + sizeof(const gtasamf_embed_game *))

/* Starts the framework once per process: GTASAMF_START_READY / _REFUSED /
 * _FAILED. Never throws, aborts or shows UI; a second call returns the first
 * result. Call it from the thread that runs the game's entry function, before
 * the game's own initialisation. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_start(const gtasamf_embed_host *host);

/* Stops the framework. Idempotent, safe without a prior start; also registered
 * with atexit(). */
void GTASAMF_CDECL gtasamf_embed_stop(void);

/* Spec 005, the UI. Both are no-ops before start, after stop, and when the UI
 * is unavailable. Main thread only. Retail makes the same calls as after-hooks
 * (docs/embedding.md). */

/* Right after CPad::UpdatePads() returns. The four point at CPad::NewKeyState,
 * OldKeyState, NewMouseControllerState and OldMouseControllerState (the same
 * layout on every target). cursor_x/cursor_y: the game's menu cursor in screen
 * pixels (CMenuManager::WinMousePosX/Y), or -1 for none. Returns 1 when the UI
 * took this frame's input: the core has then copied the old states over the new
 * ones, so the game sees no new input. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_after_update_pads(
    void *new_keyboard, const void *old_keyboard, void *new_mouse,
    const void *old_mouse, gtasamf_i32 screen_w, gtasamf_i32 screen_h,
    gtasamf_i32 cursor_x, gtasamf_i32 cursor_y);

/* Inside drawMenu(), right after FrontEndMenuManager.DrawFrontEnd() returns (in
 * the camera update). menu_active: FrontEndMenuManager.m_bMenuActive;
 * game_state: gGameState. */
void GTASAMF_CDECL gtasamf_embed_after_draw_menu(gtasamf_i32 menu_active,
                                                 gtasamf_u32 game_state);

/* Where the game draws its menu, in screen pixels (sa_modern's widescreen
 * setting draws it as a 4:3 box in the middle, and the menu's cursor can't
 * leave it). Call it before gtasamf_embed_after_draw_menu when the area
 * changes; until then, and with w or h <= 0, the whole screen. The notice, the
 * UI's windows and its cursor stay inside it. Since gtasamf 0.3 (spec 005). */
void GTASAMF_CDECL gtasamf_embed_menu_area(gtasamf_i32 x, gtasamf_i32 y,
                                           gtasamf_i32 w, gtasamf_i32 h);

/* Spec 006, the mods' lifecycle (the same points retail hooks,
 * contracts/embed-game.md). Main thread only; no-ops before start, after stop,
 * and when mods are unavailable. Since gtasamf 0.4. */

/* At the start of CGame::Process(), each frame while a game runs. The first
 * frame of a game (none running before it) sends the mods on_game_start. */
void GTASAMF_CDECL gtasamf_embed_frame(void);

/* At the start of CGame::Shutdown() and CGame::ShutDownForRestart(): the mods
 * get on_game_end. */
void GTASAMF_CDECL gtasamf_embed_game_end(void);

/* The gang-war policy (spec 006): while a mod's policy differs from the game's
 * rules, gtasamf runs its own version of five game functions, reimplemented
 * from the decompilation, instead of the game's. Each of the five starts with
 * one of these calls (constitution VIII: on retail, replace hooks at the same
 * five symbols, installed only while a policy differs). A call returns 1 when
 * gtasamf ran the function: the game then returns at once (with *result, for
 * PickZoneToAttack); 0 and the game's own body runs. gtasamf reaches the game's
 * data only through gtasamf_embed_game.gang_wars. */
gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_add_kill_to_provocation(gtasamf_i32 ped_type); /* CGangWars:: */
gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_pick_zone_to_attack(gtasamf_i32 *result); /* CGangWars:: */
gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_start_offensive_gang_war(void); /* CGangWars:: */
gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_update_territory_under_control_percentage(void); /* CGangWars:: */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_fill_zones_with_gang_colours(
    gtasamf_i32 switch_off); /* CTheZones:: */

/* Right after CHud::Draw() returns, each frame in play: gtasamf draws the mods'
 * notifications. */
void GTASAMF_CDECL gtasamf_embed_after_hud_draw(gtasamf_i32 screen_w,
                                                gtasamf_i32 screen_h);

/* Spec 008, the resource packs (contracts/embed-resources.md): each call is
 * made at the start or end of the game function named beside it, as retail
 * hooks it. All are no-ops returning 0 before start, after stop, and for a kind
 * that isn't served. Main thread unless noted. Since gtasamf 0.5. */

/* At the start of CStreaming::LoadCdDirectory(): the packs' IDE files, through
 * the table's load_ide. */
void GTASAMF_CDECL gtasamf_embed_cd_directories_begin(void);
/* After CStreaming::LoadCdDirectory(const char*, int) and after
 * CStreaming::LoadCdDirectory(). */
void GTASAMF_CDECL gtasamf_embed_cd_directory_loaded(gtasamf_i32 image);
void GTASAMF_CDECL gtasamf_embed_cd_directories_done(void);
/* At the start of CdStreamRead: 1 if the core reads it (a pack file) and the
 * game returns 1 at once. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_read(gtasamf_i32 channel,
                                                void *buffer, gtasamf_u32 posn,
                                                gtasamf_u32 sectors);
/* At the start of CdStreamGetStatus and CdStreamSync: 1 with *result for a
 * channel the core reads for. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_status(gtasamf_i32 channel,
                                                  gtasamf_i32 *result);
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_sync(gtasamf_i32 channel,
                                                gtasamf_i32 *result);
/* For a wait that mustn't take the result (sa_modern's CdStreamWait): 1 while
 * the core's read on the channel goes on, 0 when it's done (CdStreamGetStatus
 * or CdStreamSync then gives its result), -1 when the channel isn't the core's.
 */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_busy(gtasamf_i32 channel);
/* At the start of CStreaming::RequestFile: 1 with *size (sectors) for a
 * player.img entry a pack replaces. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_request_file_size(gtasamf_u32 posn,
                                                          gtasamf_i32 image,
                                                          gtasamf_i32 *size);
/* Spec 009 (contracts/embed-data.md), since gtasamf 0.6: what the start uses,
 * for a host that depends on it (sa_modern's save translation). Both answer
 * from the start's snapshot; before start, or with the resources unavailable,
 * they answer 0 and -1. Strings are the core's until it stops. */
typedef struct gtasamf_embed_entry {
  gtasamf_u32
      struct_size; /* sizeof(gtasamf_embed_entry) as the host passes it */
  const char
      *id; /* the list's id: "PS2 (your disc)", "mod:...", "modloader:..." */
  const char *folder;  /* absolute, UTF-8 */
  const char *name;    /* pack.ini's name, else the folder's */
  const char *version; /* pack.ini's version, else "" */
} gtasamf_embed_entry;
/* The entries in use this start (enabled, not refused), highest first: up to
 * cap of them into out (each out[i].struct_size set by the host); returns how
 * many there are. */
gtasamf_u32 GTASAMF_CDECL gtasamf_embed_entries(gtasamf_embed_entry *out,
                                                gtasamf_u32 cap);
/* Where the data file `file` in effect came from (a file name, "LAn.ide", or
 * the game's path, "DATA\\GTA.DAT"; its file name is looked up without regard
 * to case): 0 the game's; 1 one entry's (ids[0]); 2 merged or generated (ids:
 * the entries, highest first); -1 no data file of that name. Up to cap ids into
 * ids, how many in *count. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_data_source(const char *file,
                                                    const char **ids,
                                                    gtasamf_u32 cap,
                                                    gtasamf_u32 *count);

/* Since gtasamf 0.7: what a save names that no installed entry has any more
 * (sa_modern's dynamic model ids hide such items and keep them in the save).
 * The Mods window lists them, with the entry that last provided each name when
 * gtasamf knows it. Strings are UTF-8. Main thread; no-ops before start and
 * after stop. */
/* At the start of each load: the last load's list goes. */
void GTASAMF_CDECL gtasamf_embed_missing_begin(void);
/* Once per hidden item of the load: kind ("vehicle", "object", "pickup",
 * "colour"...), the model's (or colour's) name, and where it was ("garage",
 * "car generator"...). At most 1000 are kept per load. */
void GTASAMF_CDECL gtasamf_embed_missing_report(const char *kind,
                                                const char *name,
                                                const char *where);

/* At the start of RwStreamOpen (file, read) and CFileMgr::OpenFile: 1 and the
 * pack file's path (UTF-8, NUL-terminated, in out[cap]) to open instead. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_open_path(const char *path,
                                                  const char *mode, char *out,
                                                  gtasamf_u32 cap);
/* In CAEMP3BankLoader::GetSoundBuffer (the game's bank and sound, 0-based): 1
 * and a pack's sound as 16-bit mono PCM, kept by the core until stop.
 * *loop_start: in samples, -1 for none, given the game's own. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_sound(
    gtasamf_i32 bank, gtasamf_i32 sound, gtasamf_i32 original_loop,
    const gtasamf_i16 **pcm, gtasamf_u32 *samples, gtasamf_u32 *rate,
    gtasamf_i32 *loop_start);
/* In CAETrackLoader::GetDataStream (any thread: the stream thread): 1 and the
 * file to play for the game's track (UTF-8 in out[cap]): a 16-bit PCM WAV from
 * the core's cache, or the pack's Ogg Vorbis file as is without
 * GTASAMF_EMBED_RES_TRACKS_WAV. 0: the game's own track (also while a WAV is
 * being made). */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_track(gtasamf_u32 track, char *out,
                                              gtasamf_u32 cap);

#if defined(_WIN32)
/* Exported from the host executable. An ASI loader (ABI >= 1.1) that finds it
 * calls it and stands aside: the embedded session records the DUPLICATE. Safe
 * under the Windows loader lock. */
#if defined(GTASAMF_EMBED_EXPORT_NOTE)
__declspec(dllexport)
#endif
void GTASAMF_CDECL gtasamf_embed_note_entrypoint(const char *kind,
                                                 const char *path);
#define GTASAMF_EMBED_NOTE_NAME "gtasamf_embed_note_entrypoint"
typedef void(GTASAMF_CDECL *gtasamf_embed_note_fn)(const char *kind,
                                                   const char *path);
#endif

#ifdef __cplusplus
}
#endif

#endif /* GTASAMF_EMBED_H */
