# Contract: sa_modern's Game Table (embed.h additions)

Appended to `include/gtasamf/embed.h` (C89, versioned by `struct_size`). sa_modern implements it in
its own source (`src/Game/Core/GtasamfGame.cpp`) and passes it in the start call, the start
exception of Principle VIII, as 005's RenderWare table.

```c
typedef struct gtasamf_embed_game {
    gtasamf_u32 struct_size;
    /* player: return 0 when there's no player (no game running) */
    int  (*player_position)(float out_xyz[3]);
    int  (*player_status)(float* health, float* armour, gtasamf_i32* money, gtasamf_i32* wanted);
    gtasamf_i32 (*player_vehicle_model)(void);                 /* -1 on foot */
    /* the main mission script's globals and the stats */
    int  (*script_global)(gtasamf_i32 index, gtasamf_i32* out);
    int  (*stat_get)(gtasamf_i32 id, float* out);
    /* gang territories */
    gtasamf_i32 (*zone_count)(void);
    int  (*zone_info)(gtasamf_i32 zone, float centre_xy[2], gtasamf_u8 densities[10], gtasamf_i32* owner);
    /* collectibles: kind 0 tag, 1 snapshot, 2 horseshoe, 3 oyster, 4 unique jump */
    gtasamf_i32 (*collectible_count)(gtasamf_i32 kind);
    int  (*collectible_get)(gtasamf_i32 kind, gtasamf_i32 i, float out_xyz[3], gtasamf_i32* collected);
    /* radar blips: the game's own (CRadar) */
    gtasamf_i32 (*blip_add)(const float xyz[3], gtasamf_i32 icon, gtasamf_u32 rgba);
    void (*blip_move)(gtasamf_i32 blip, const float xyz[3]);
    void (*blip_always_visible)(gtasamf_i32 blip, gtasamf_i32 on);
    void (*blip_remove)(gtasamf_i32 blip);
    /* the game's help box */
    void (*help_message)(const char* utf8);
} gtasamf_embed_game;
/* gtasamf_embed_host gains, at its end (GTASAMF_EMBED_HOST_V4_SIZE):
       const gtasamf_embed_game* game;   optional: NULL, and those capabilities are unavailable;
                                         a NULL entry turns off just its capability */

/* Asked by the game where the gang-war policy matters (Principle VIII: the same five functions
 * retail's detours replace). Returns the policy value; the defaults reproduce the game's own rules
 * when no mod sets them. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_gang_policy(gtasamf_i32 what, gtasamf_i32 gang);
    /* what: 0 fightable(gang), 1 defensive wars anywhere, 2 zone colour mode */

/* Right after CHud::Draw returns, each frame in play: gtasamf draws its notifications. */
void GTASAMF_CDECL gtasamf_embed_after_hud_draw(gtasamf_i32 screen_w, gtasamf_i32 screen_h);
```

## Retail equivalents (Principle VIII)

| sa_modern | Placed | Retail |
|---|---|---|
| `gtasamf_embed_host.game` | the start call | the PC backend reads the same through the symbols file (research R7) |
| `gtasamf_embed_gang_policy` | in `CGangWars::AddKillToProvocation`, `PickZoneToAttack`, `StartOffensiveGangWar`, `UpdateTerritoryUnderControlPercentage`, `CTheZones::FillZonesWithGangColours` | detours replacing those five functions by symbol, reimplemented from the decomp, consulting the same policy (research R9) |
| `gtasamf_embed_after_hud_draw` | after `CHud::Draw()` returns | after-hook on `?Draw@CHud@@SAXXZ` |

Rules: as 005's embed calls. Main thread only; no-ops before start, after stop, and when the
runtime isn't running.

## Lifecycle (task T022)

sa_modern's mods need the same lifecycle events retail gets from 004's hooks. On both builds
`on_game_start` goes out on the **first frame of a game** (the first frame with no game running before
it), so it always comes after the game's initialisation. On retail 004's game-init hook runs before
`CGame::Initialise`, which is too early. The game calls:

```c
/* At the start of CGame::Process(), each frame while a game runs. The core measures dt itself,
 * as on retail, so both builds hand mods the same frame times. */
void GTASAMF_CDECL gtasamf_embed_frame(void);
/* At the start of CGame::Shutdown() and CGame::ShutDownForRestart(). */
void GTASAMF_CDECL gtasamf_embed_game_end(void);
```

| sa_modern | Placed | Retail |
|---|---|---|
| `gtasamf_embed_frame` | at the start of `CGame::Process` | 004's per-frame hook on `?Process@CGame@@SAXXZ` |
| `gtasamf_embed_game_end` | at the start of `CGame::Shutdown` and `CGame::ShutDownForRestart` | 004's game-shutdown hooks on both |

The same rules as the other calls: main thread only, and no-ops before start, after stop, or with
the runtime unavailable.
