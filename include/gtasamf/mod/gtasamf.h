/* GENERATED from api/host-interface.json by cmake/GenerateHostInterface.cmake. Do not edit. */
/* gtasamf host interface v1.0: what a compiled mod (C or C++, clang --target=wasm32)
 * imports from the game. Functions return GTASAMF_OK or a GTASAMF_E_* code; values come back
 * through pointers. Reference: docs/api/host-interface-v1.md. */
#ifndef GTASAMF_MOD_GTASAMF_H
#define GTASAMF_MOD_GTASAMF_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GTASAMF_API_VERSION_MAJOR 1
#define GTASAMF_API_VERSION_MINOR 0
#define GTASAMF_API_VERSION_STRING "1.0"

typedef int32_t gtasamf_handle;

/* status */
#define GTASAMF_OK (0) /* success */
#define GTASAMF_W_OVERRIDDEN (1) /* done, but another mod had set a different value (shared settings such as the gang policy) */
#define GTASAMF_E_PHASE (-1) /* not valid in the current lifecycle phase */
#define GTASAMF_E_HANDLE (-2) /* not a live handle of this mod */
#define GTASAMF_E_ARG (-3) /* an argument is out of range or malformed */
#define GTASAMF_E_LIMIT (-4) /* a per-mod limit was reached */
#define GTASAMF_E_UNAVAILABLE (-5) /* the capability isn't available on this build */
#define GTASAMF_E_NOT_FOUND (-6) /* no such item (setting, file, zone, collectible) */
#define GTASAMF_E_IO (-7) /* reading or writing a file failed */
/* log */
#define GTASAMF_LOG_DEBUG (0)
#define GTASAMF_LOG_INFO (1)
#define GTASAMF_LOG_WARN (2)
#define GTASAMF_LOG_ERROR (3)
/* capability */
#define GTASAMF_CAP_PLAYER (1)
#define GTASAMF_CAP_SCRIPT_VARS (2)
#define GTASAMF_CAP_STATS (3)
#define GTASAMF_CAP_GANGS (4)
#define GTASAMF_CAP_COLLECTIBLES (5)
#define GTASAMF_CAP_BLIPS (6)
#define GTASAMF_CAP_NOTIFY (7)
/* gang */
#define GTASAMF_GANG_BALLAS (0)
#define GTASAMF_GANG_GROVE (1)
#define GTASAMF_GANG_VAGOS (2)
#define GTASAMF_GANG_RIFA (3)
#define GTASAMF_GANG_DA_NANG (4)
#define GTASAMF_GANG_MAFIA (5)
#define GTASAMF_GANG_TRIADS (6)
#define GTASAMF_GANG_AZTECAS (7)
#define GTASAMF_GANG_UNUSED_1 (8)
#define GTASAMF_GANG_UNUSED_2 (9)
/* zone_colour */
#define GTASAMF_ZONE_COLOUR_OWNER (0) /* the game's own: a zone's colour blends the first three gangs' (Ballas, Families, Vagos) by strength */
#define GTASAMF_ZONE_COLOUR_DENSITY_BLEND (1) /* every gang's colour blends into a zone's, by strength (as ExGangWars) */
/* collectible */
#define GTASAMF_COLLECTIBLE_TAG (0)
#define GTASAMF_COLLECTIBLE_SNAPSHOT (1)
#define GTASAMF_COLLECTIBLE_HORSESHOE (2)
#define GTASAMF_COLLECTIBLE_OYSTER (3)
#define GTASAMF_COLLECTIBLE_UNIQUE_JUMP (4)
/* blip_icon */
#define GTASAMF_BLIP_MARKER (0) /* a plain coloured marker (the colour argument) */
#define GTASAMF_BLIP_TAG (1)
#define GTASAMF_BLIP_CAMERA (2)
#define GTASAMF_BLIP_HORSESHOE (3)
#define GTASAMF_BLIP_OYSTER (4)
#define GTASAMF_BLIP_JUMP (5)
/* item */
#define GTASAMF_ITEM_TEXT (0)
#define GTASAMF_ITEM_ICON_TEXT (1)
#define GTASAMF_ITEM_SEPARATOR (2)

/* a position in metres (12 bytes) */
typedef struct gtasamf_vec3 {
    float x;
    float y;
    float z;
} gtasamf_vec3;
typedef char gtasamf_vec3_size_check[(sizeof(gtasamf_vec3) == 12) ? 1 : -1];

/* a gang territory zone (24 bytes) */
typedef struct gtasamf_zone_info {
    float centre_x;
    float centre_y;
    int32_t owner; /* the gang with the highest density, or -1 */
    uint8_t densities[10]; /* each gang's density, GTASAMF_GANG_* */
    uint8_t reserved[2];
} gtasamf_zone_info;
typedef char gtasamf_zone_info_size_check[(sizeof(gtasamf_zone_info) == 24) ? 1 : -1];

/* a collectible's place and state (16 bytes) */
typedef struct gtasamf_collectible {
    gtasamf_vec3 position;
    int32_t collected; /* 1 collected, 0 not */
} gtasamf_collectible;
typedef char gtasamf_collectible_size_check[(sizeof(gtasamf_collectible) == 16) ? 1 : -1];

/* one line of a mod page (16 bytes) */
typedef struct gtasamf_page_item {
    int32_t kind; /* GTASAMF_ITEM_* */
    int32_t texture; /* a texture handle for ITEM_ICON_TEXT, else 0 */
    int32_t text; /* pointer to UTF-8 text in the mod's memory */
    int32_t text_len;
} gtasamf_page_item;
typedef char gtasamf_page_item_size_check[(sizeof(gtasamf_page_item) == 16) ? 1 : -1];

#if defined(__wasm__)
#define GTASAMF_IMPORT(n) __attribute__((import_module("gtasamf"), import_name(n)))
#define GTASAMF_EXPORT(n) __attribute__((export_name(n)))
#else
#define GTASAMF_IMPORT(n)
#define GTASAMF_EXPORT(n)
#endif

/* --- core --- */
/* The host interface version the core offers: major << 16 | minor. Phases: LMGU. */
GTASAMF_IMPORT("api_version") int32_t gtasamf_api_version(void);
/* 1 if the running build provides the capability (GTASAMF_CAP_*), 0 if not. Phases: LMGU. */
GTASAMF_IMPORT("capability") int32_t gtasamf_capability(int32_t id);
/* Writes a MOD_LOG line attributed to the mod (at most 100 lines a second; more are dropped). Phases: LMGU. */
GTASAMF_IMPORT("log") int32_t gtasamf_log(int32_t level, const char* text, uint32_t text_len);
/* The game clock in milliseconds. Phases: MG. */
GTASAMF_IMPORT("game_time_ms") int32_t gtasamf_game_time_ms(int64_t* out);
/* The game's frame counter. Phases: MG. */
GTASAMF_IMPORT("frame_counter") int32_t gtasamf_frame_counter(int32_t* out);
/* 1 while a game runs, 0 otherwise. Phases: LMGU. */
GTASAMF_IMPORT("game_running") int32_t gtasamf_game_running(void);
/* --- player --- */
/* The player's position. Phases: G. Capability: GTASAMF_CAP_PLAYER. */
GTASAMF_IMPORT("player_position") int32_t gtasamf_player_position(gtasamf_vec3* out);
/* The player's health. Phases: G. Capability: GTASAMF_CAP_PLAYER. */
GTASAMF_IMPORT("player_health") int32_t gtasamf_player_health(float* out);
/* The player's armour. Phases: G. Capability: GTASAMF_CAP_PLAYER. */
GTASAMF_IMPORT("player_armour") int32_t gtasamf_player_armour(float* out);
/* The player's money. Phases: G. Capability: GTASAMF_CAP_PLAYER. */
GTASAMF_IMPORT("player_money") int32_t gtasamf_player_money(int32_t* out);
/* The player's wanted level, 0 to 6. Phases: G. Capability: GTASAMF_CAP_PLAYER. */
GTASAMF_IMPORT("player_wanted_level") int32_t gtasamf_player_wanted_level(int32_t* out);
/* The model of the vehicle the player is in, or -1 on foot. Phases: G. Capability: GTASAMF_CAP_PLAYER. */
GTASAMF_IMPORT("player_in_vehicle") int32_t gtasamf_player_in_vehicle(int32_t* out_model);
/* --- script --- */
/* A global variable of the main mission script, by index, as an integer. Phases: G. Capability: GTASAMF_CAP_SCRIPT_VARS. */
GTASAMF_IMPORT("script_global_i32") int32_t gtasamf_script_global_i32(int32_t index, int32_t* out);
/* A global variable of the main mission script, by index, as a float. Phases: G. Capability: GTASAMF_CAP_SCRIPT_VARS. */
GTASAMF_IMPORT("script_global_f32") int32_t gtasamf_script_global_f32(int32_t index, float* out);
/* --- stats --- */
/* One of the game's statistics, by the game's stat id. Phases: G. Capability: GTASAMF_CAP_STATS. */
GTASAMF_IMPORT("stat_get") int32_t gtasamf_stat_get(int32_t id, float* out);
/* --- gangs --- */
/* How many gang territory zones there are. Phases: G. Capability: GTASAMF_CAP_GANGS. */
GTASAMF_IMPORT("zone_count") int32_t gtasamf_zone_count(int32_t* out);
/* A territory zone's centre, owner and gang densities. Phases: G. Capability: GTASAMF_CAP_GANGS. */
GTASAMF_IMPORT("zone_get") int32_t gtasamf_zone_get(int32_t zone, gtasamf_zone_info* out);
/* Gang-war policy: whether a gang can be provoked into, and attack in, gang wars (the game's own: Ballas and Vagos). Phases: LMG. Capability: GTASAMF_CAP_GANGS. */
GTASAMF_IMPORT("gangs_set_fightable") int32_t gtasamf_gangs_set_fightable(int32_t gang, int32_t on);
/* Gang-war policy: whether defensive wars can happen in any zone the player holds. Phases: LMG. Capability: GTASAMF_CAP_GANGS. */
GTASAMF_IMPORT("gangs_set_defensive_wars_anywhere") int32_t gtasamf_gangs_set_defensive_wars_anywhere(int32_t on);
/* Gang-war policy: how the map colours territories (GTASAMF_ZONE_COLOUR_*). Phases: LMG. Capability: GTASAMF_CAP_GANGS. */
GTASAMF_IMPORT("gangs_set_zone_colour_mode") int32_t gtasamf_gangs_set_zone_colour_mode(int32_t mode);
/* --- collectibles --- */
/* How many collectibles of a kind (GTASAMF_COLLECTIBLE_*) exist. Phases: G. Capability: GTASAMF_CAP_COLLECTIBLES. */
GTASAMF_IMPORT("collectible_count") int32_t gtasamf_collectible_count(int32_t kind, int32_t* out);
/* A collectible's position and whether it was collected. Phases: G. Capability: GTASAMF_CAP_COLLECTIBLES. */
GTASAMF_IMPORT("collectible_get") int32_t gtasamf_collectible_get(int32_t kind, int32_t index, gtasamf_collectible* out);
/* --- blips --- */
/* Adds a radar blip (GTASAMF_BLIP_*; the colour is used by BLIP_MARKER). Limit 64 per mod; removed at game restart and unload. Phases: G. Capability: GTASAMF_CAP_BLIPS. */
GTASAMF_IMPORT("blip_add") int32_t gtasamf_blip_add(const gtasamf_vec3* position, int32_t icon, int32_t colour_rgba, gtasamf_handle* out);
/* Moves a blip. Phases: G. Capability: GTASAMF_CAP_BLIPS. */
GTASAMF_IMPORT("blip_move") int32_t gtasamf_blip_move(gtasamf_handle blip, const gtasamf_vec3* position);
/* Shows the blip at the radar's edge when it's out of range. Phases: G. Capability: GTASAMF_CAP_BLIPS. */
GTASAMF_IMPORT("blip_set_always_visible") int32_t gtasamf_blip_set_always_visible(gtasamf_handle blip, int32_t on);
/* Removes a blip. Phases: G. Capability: GTASAMF_CAP_BLIPS. */
GTASAMF_IMPORT("blip_remove") int32_t gtasamf_blip_remove(gtasamf_handle blip);
/* --- notify --- */
/* Shows a notification at the top right (text up to 256 bytes, an optional texture or 0, 1 to 10 seconds; 8 queued per mod). Phases: MG. Capability: GTASAMF_CAP_NOTIFY. */
GTASAMF_IMPORT("notify") int32_t gtasamf_notify(const char* text, uint32_t text_len, gtasamf_handle texture, float seconds);
/* Shows the text in the game's own help box. Phases: G. Capability: GTASAMF_CAP_NOTIFY. */
GTASAMF_IMPORT("help_message") int32_t gtasamf_help_message(const char* text, uint32_t text_len);
/* --- textures --- */
/* Loads a PNG (up to 1024 pixels a side) from the mod's assets/ folder. Limit 32 per mod. Phases: LMG. */
GTASAMF_IMPORT("texture_load") int32_t gtasamf_texture_load(const char* path, uint32_t path_len, gtasamf_handle* out);
/* Frees a texture. Phases: LMGU. */
GTASAMF_IMPORT("texture_free") int32_t gtasamf_texture_free(gtasamf_handle texture);
/* --- page --- */
/* Creates the mod's page in gtasamf's window (one per mod; title up to 64 bytes). Phases: LMG. */
GTASAMF_IMPORT("page_create") int32_t gtasamf_page_create(const char* title, uint32_t title_len, gtasamf_handle* out);
/* Replaces the page's lines (up to 64 items, each text up to 256 bytes). Phases: LMG. */
GTASAMF_IMPORT("page_set_items") int32_t gtasamf_page_set_items(gtasamf_handle page, const gtasamf_page_item* items, uint32_t items_count);
/* --- settings --- */
/* Reads a setting, or the default when it isn't set. Phases: LMGU. */
GTASAMF_IMPORT("setting_get_i32") int32_t gtasamf_setting_get_i32(const char* name, uint32_t name_len, int32_t default_value, int32_t* out);
/* Writes a setting (kept between starts). Phases: LMGU. */
GTASAMF_IMPORT("setting_set_i32") int32_t gtasamf_setting_set_i32(const char* name, uint32_t name_len, int32_t value);
/* Reads a setting, or the default. Phases: LMGU. */
GTASAMF_IMPORT("setting_get_f32") int32_t gtasamf_setting_get_f32(const char* name, uint32_t name_len, float default_value, float* out);
/* Writes a setting. Phases: LMGU. */
GTASAMF_IMPORT("setting_set_f32") int32_t gtasamf_setting_set_f32(const char* name, uint32_t name_len, float value);
/* Reads a text setting (or the default) into the buffer; out_len gets its full length in bytes. Phases: LMGU. */
GTASAMF_IMPORT("setting_get_str") int32_t gtasamf_setting_get_str(const char* name, uint32_t name_len, const char* default_value, uint32_t default_value_len, void* out, uint32_t out_capacity, int32_t* out_len);
/* Writes a text setting (up to 1 KiB). Phases: LMGU. */
GTASAMF_IMPORT("setting_set_str") int32_t gtasamf_setting_set_str(const char* name, uint32_t name_len, const char* value, uint32_t value_len);
/* --- data --- */
/* The size of the mod's saved data, 0 when there's none. Phases: LMGU. */
GTASAMF_IMPORT("data_size") int32_t gtasamf_data_size(int32_t* out);
/* Reads the mod's saved data into the buffer. Phases: LMGU. */
GTASAMF_IMPORT("data_read") int32_t gtasamf_data_read(void* buffer, uint32_t buffer_capacity, int32_t* out_read);
/* Replaces the mod's saved data (up to 1 MiB; written safely). Phases: LMGU. */
GTASAMF_IMPORT("data_write") int32_t gtasamf_data_write(const void* data, uint32_t data_len);
/* --- debug --- */
/* Shows an integer variable in the debug menu, editable between min and max. Phases: LMG. */
GTASAMF_IMPORT("debug_i32") int32_t gtasamf_debug_i32(const char* name, uint32_t name_len, int32_t* variable, int32_t min, int32_t max);
/* Shows a float variable. Phases: LMG. */
GTASAMF_IMPORT("debug_f32") int32_t gtasamf_debug_f32(const char* name, uint32_t name_len, float* variable, float min, float max);
/* Shows a toggle (0 or 1). Phases: LMG. */
GTASAMF_IMPORT("debug_bool") int32_t gtasamf_debug_bool(const char* name, uint32_t name_len, int32_t* variable);
/* Shows an editable text buffer. Phases: LMG. */
GTASAMF_IMPORT("debug_text") int32_t gtasamf_debug_text(const char* name, uint32_t name_len, char* buffer, uint32_t buffer_capacity);
/* Shows a button; pressing it raises gtasamf_on_debug_action(id). Limit 128 debug entries per mod. Phases: LMG. */
GTASAMF_IMPORT("debug_action") int32_t gtasamf_debug_action(const char* name, uint32_t name_len, int32_t id);

/* --- events: define the ones the mod handles --- */
/* After the mod is instantiated; api_minor is the core's minor version. (instruction limit 50000000) */
GTASAMF_EXPORT("gtasamf_on_loaded") void gtasamf_on_loaded(int32_t api_minor);
/* On the first frame of a game, after its initialisation, or when the mod is enabled during one (started_mid_game = 1). (instruction limit 50000000) */
GTASAMF_EXPORT("gtasamf_on_game_start") void gtasamf_on_game_start(int32_t started_mid_game);
/* Each frame while a game runs. (instruction limit 5000000) */
GTASAMF_EXPORT("gtasamf_on_frame") void gtasamf_on_frame(float dt_seconds);
/* When the game shuts down or restarts. (instruction limit 5000000) */
GTASAMF_EXPORT("gtasamf_on_game_end") void gtasamf_on_game_end(void);
/* A debug-menu button of the mod was pressed. (instruction limit 5000000) */
GTASAMF_EXPORT("gtasamf_on_debug_action") void gtasamf_on_debug_action(int32_t id);
/* Before the mod is unloaded. (instruction limit 5000000) */
GTASAMF_EXPORT("gtasamf_on_unloading") void gtasamf_on_unloading(void);

/* Every mod built with this header declares the interface version it targets (constitution V). */
#if defined(__wasm__)
/* a real custom section (clang's section attribute on C data makes a data segment instead).
 * Each source file including this header adds a copy; the core accepts repeats of one version. */
__asm__(".section .custom_section.gtasamf.api,\"\",@\n.ascii \"1.0\"\n.text\n");
#endif

#ifdef __cplusplus
}
#endif

#endif /* GTASAMF_MOD_GTASAMF_H */
