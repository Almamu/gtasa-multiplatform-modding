/* GENERATED from api/host-interface.json by cmake/GenerateHostInterface.cmake. Do not edit. */
/* The core's table of host functions (spec 006, research R4): every import a mod may make, with its
 * WAMR signature. Pointers arrive as offsets into the mod's memory (uint32_t) and are checked by the
 * implementations in host_api.cpp. Included twice: once with GTASAMF_HOST_DECLARE (prototypes),
 * once with GTASAMF_HOST_ENTRY(name, fn, signature, phases, capability) for the table. */

#define GTASAMF_HOST_API_MAJOR 1
#define GTASAMF_HOST_API_MINOR 1
#define GTASAMF_HOST_CAP_PLAYER 1
#define GTASAMF_HOST_CAP_SCRIPT_VARS 2
#define GTASAMF_HOST_CAP_STATS 3
#define GTASAMF_HOST_CAP_GANGS 4
#define GTASAMF_HOST_CAP_COLLECTIBLES 5
#define GTASAMF_HOST_CAP_BLIPS 6
#define GTASAMF_HOST_CAP_NOTIFY 7

#if defined(GTASAMF_HOST_DECLARE)
int32_t gtasamf_host_api_version(wasm_exec_env_t pEnv);
int32_t gtasamf_host_capability(wasm_exec_env_t pEnv, uint32_t id);
int32_t gtasamf_host_log(wasm_exec_env_t pEnv, uint32_t level, uint32_t text, uint32_t textN);
int32_t gtasamf_host_game_time_ms(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_frame_counter(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_game_running(wasm_exec_env_t pEnv);
int32_t gtasamf_host_player_position(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_player_health(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_player_armour(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_player_money(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_player_wanted_level(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_player_in_vehicle(wasm_exec_env_t pEnv, uint32_t outModel);
int32_t gtasamf_host_script_global_i32(wasm_exec_env_t pEnv, uint32_t index, uint32_t out);
int32_t gtasamf_host_script_global_f32(wasm_exec_env_t pEnv, uint32_t index, uint32_t out);
int32_t gtasamf_host_stat_get(wasm_exec_env_t pEnv, uint32_t id, uint32_t out);
int32_t gtasamf_host_zone_count(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_zone_get(wasm_exec_env_t pEnv, uint32_t zone, uint32_t out);
int32_t gtasamf_host_gangs_set_fightable(wasm_exec_env_t pEnv, uint32_t gang, uint32_t on);
int32_t gtasamf_host_gangs_set_defensive_wars_anywhere(wasm_exec_env_t pEnv, uint32_t on);
int32_t gtasamf_host_gangs_set_zone_colour_mode(wasm_exec_env_t pEnv, uint32_t mode);
int32_t gtasamf_host_collectible_count(wasm_exec_env_t pEnv, uint32_t kind, uint32_t out);
int32_t gtasamf_host_collectible_get(wasm_exec_env_t pEnv, uint32_t kind, uint32_t index, uint32_t out);
int32_t gtasamf_host_blip_add(wasm_exec_env_t pEnv, uint32_t position, uint32_t icon, uint32_t colourRgba, uint32_t out);
int32_t gtasamf_host_blip_move(wasm_exec_env_t pEnv, uint32_t blip, uint32_t position);
int32_t gtasamf_host_blip_set_always_visible(wasm_exec_env_t pEnv, uint32_t blip, uint32_t on);
int32_t gtasamf_host_blip_remove(wasm_exec_env_t pEnv, uint32_t blip);
int32_t gtasamf_host_notify(wasm_exec_env_t pEnv, uint32_t text, uint32_t textN, uint32_t texture, float seconds);
int32_t gtasamf_host_help_message(wasm_exec_env_t pEnv, uint32_t text, uint32_t textN);
int32_t gtasamf_host_texture_load(wasm_exec_env_t pEnv, uint32_t path, uint32_t pathN, uint32_t out);
int32_t gtasamf_host_texture_free(wasm_exec_env_t pEnv, uint32_t texture);
int32_t gtasamf_host_page_create(wasm_exec_env_t pEnv, uint32_t title, uint32_t titleN, uint32_t out);
int32_t gtasamf_host_page_set_items(wasm_exec_env_t pEnv, uint32_t page, uint32_t items, uint32_t itemsN);
int32_t gtasamf_host_setting_get_i32(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t defaultValue, uint32_t out);
int32_t gtasamf_host_setting_set_i32(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t value);
int32_t gtasamf_host_setting_get_f32(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, float defaultValue, uint32_t out);
int32_t gtasamf_host_setting_set_f32(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, float value);
int32_t gtasamf_host_setting_get_str(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t defaultValue, uint32_t defaultValueN, uint32_t out, uint32_t outN, uint32_t outLen);
int32_t gtasamf_host_setting_set_str(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t value, uint32_t valueN);
int32_t gtasamf_host_data_size(wasm_exec_env_t pEnv, uint32_t out);
int32_t gtasamf_host_data_read(wasm_exec_env_t pEnv, uint32_t buffer, uint32_t bufferN, uint32_t outRead);
int32_t gtasamf_host_data_write(wasm_exec_env_t pEnv, uint32_t data, uint32_t dataN);
int32_t gtasamf_host_debug_i32(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t variable, uint32_t min, uint32_t max);
int32_t gtasamf_host_debug_f32(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t variable, float min, float max);
int32_t gtasamf_host_debug_bool(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t variable);
int32_t gtasamf_host_debug_text(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t buffer, uint32_t bufferN);
int32_t gtasamf_host_debug_action(wasm_exec_env_t pEnv, uint32_t name, uint32_t nameN, uint32_t id);
#endif

#if defined(GTASAMF_HOST_ENTRY)
GTASAMF_HOST_ENTRY("api_version", gtasamf_host_api_version, "()i", 15, 0)
GTASAMF_HOST_ENTRY("capability", gtasamf_host_capability, "(i)i", 15, 0)
GTASAMF_HOST_ENTRY("log", gtasamf_host_log, "(iii)i", 15, 0)
GTASAMF_HOST_ENTRY("game_time_ms", gtasamf_host_game_time_ms, "(i)i", 6, 0)
GTASAMF_HOST_ENTRY("frame_counter", gtasamf_host_frame_counter, "(i)i", 6, 0)
GTASAMF_HOST_ENTRY("game_running", gtasamf_host_game_running, "()i", 15, 0)
GTASAMF_HOST_ENTRY("player_position", gtasamf_host_player_position, "(i)i", 4, GTASAMF_HOST_CAP_PLAYER)
GTASAMF_HOST_ENTRY("player_health", gtasamf_host_player_health, "(i)i", 4, GTASAMF_HOST_CAP_PLAYER)
GTASAMF_HOST_ENTRY("player_armour", gtasamf_host_player_armour, "(i)i", 4, GTASAMF_HOST_CAP_PLAYER)
GTASAMF_HOST_ENTRY("player_money", gtasamf_host_player_money, "(i)i", 4, GTASAMF_HOST_CAP_PLAYER)
GTASAMF_HOST_ENTRY("player_wanted_level", gtasamf_host_player_wanted_level, "(i)i", 4, GTASAMF_HOST_CAP_PLAYER)
GTASAMF_HOST_ENTRY("player_in_vehicle", gtasamf_host_player_in_vehicle, "(i)i", 4, GTASAMF_HOST_CAP_PLAYER)
GTASAMF_HOST_ENTRY("script_global_i32", gtasamf_host_script_global_i32, "(ii)i", 4, GTASAMF_HOST_CAP_SCRIPT_VARS)
GTASAMF_HOST_ENTRY("script_global_f32", gtasamf_host_script_global_f32, "(ii)i", 4, GTASAMF_HOST_CAP_SCRIPT_VARS)
GTASAMF_HOST_ENTRY("stat_get", gtasamf_host_stat_get, "(ii)i", 4, GTASAMF_HOST_CAP_STATS)
GTASAMF_HOST_ENTRY("zone_count", gtasamf_host_zone_count, "(i)i", 4, GTASAMF_HOST_CAP_GANGS)
GTASAMF_HOST_ENTRY("zone_get", gtasamf_host_zone_get, "(ii)i", 4, GTASAMF_HOST_CAP_GANGS)
GTASAMF_HOST_ENTRY("gangs_set_fightable", gtasamf_host_gangs_set_fightable, "(ii)i", 7, GTASAMF_HOST_CAP_GANGS)
GTASAMF_HOST_ENTRY("gangs_set_defensive_wars_anywhere", gtasamf_host_gangs_set_defensive_wars_anywhere, "(i)i", 7, GTASAMF_HOST_CAP_GANGS)
GTASAMF_HOST_ENTRY("gangs_set_zone_colour_mode", gtasamf_host_gangs_set_zone_colour_mode, "(i)i", 7, GTASAMF_HOST_CAP_GANGS)
GTASAMF_HOST_ENTRY("collectible_count", gtasamf_host_collectible_count, "(ii)i", 4, GTASAMF_HOST_CAP_COLLECTIBLES)
GTASAMF_HOST_ENTRY("collectible_get", gtasamf_host_collectible_get, "(iii)i", 4, GTASAMF_HOST_CAP_COLLECTIBLES)
GTASAMF_HOST_ENTRY("blip_add", gtasamf_host_blip_add, "(iiii)i", 4, GTASAMF_HOST_CAP_BLIPS)
GTASAMF_HOST_ENTRY("blip_move", gtasamf_host_blip_move, "(ii)i", 4, GTASAMF_HOST_CAP_BLIPS)
GTASAMF_HOST_ENTRY("blip_set_always_visible", gtasamf_host_blip_set_always_visible, "(ii)i", 4, GTASAMF_HOST_CAP_BLIPS)
GTASAMF_HOST_ENTRY("blip_remove", gtasamf_host_blip_remove, "(i)i", 4, GTASAMF_HOST_CAP_BLIPS)
GTASAMF_HOST_ENTRY("notify", gtasamf_host_notify, "(iiif)i", 6, GTASAMF_HOST_CAP_NOTIFY)
GTASAMF_HOST_ENTRY("help_message", gtasamf_host_help_message, "(ii)i", 4, GTASAMF_HOST_CAP_NOTIFY)
GTASAMF_HOST_ENTRY("texture_load", gtasamf_host_texture_load, "(iii)i", 7, 0)
GTASAMF_HOST_ENTRY("texture_free", gtasamf_host_texture_free, "(i)i", 15, 0)
GTASAMF_HOST_ENTRY("page_create", gtasamf_host_page_create, "(iii)i", 7, 0)
GTASAMF_HOST_ENTRY("page_set_items", gtasamf_host_page_set_items, "(iii)i", 7, 0)
GTASAMF_HOST_ENTRY("setting_get_i32", gtasamf_host_setting_get_i32, "(iiii)i", 15, 0)
GTASAMF_HOST_ENTRY("setting_set_i32", gtasamf_host_setting_set_i32, "(iii)i", 15, 0)
GTASAMF_HOST_ENTRY("setting_get_f32", gtasamf_host_setting_get_f32, "(iifi)i", 15, 0)
GTASAMF_HOST_ENTRY("setting_set_f32", gtasamf_host_setting_set_f32, "(iif)i", 15, 0)
GTASAMF_HOST_ENTRY("setting_get_str", gtasamf_host_setting_get_str, "(iiiiiii)i", 15, 0)
GTASAMF_HOST_ENTRY("setting_set_str", gtasamf_host_setting_set_str, "(iiii)i", 15, 0)
GTASAMF_HOST_ENTRY("data_size", gtasamf_host_data_size, "(i)i", 15, 0)
GTASAMF_HOST_ENTRY("data_read", gtasamf_host_data_read, "(iii)i", 15, 0)
GTASAMF_HOST_ENTRY("data_write", gtasamf_host_data_write, "(ii)i", 15, 0)
GTASAMF_HOST_ENTRY("debug_i32", gtasamf_host_debug_i32, "(iiiii)i", 7, 0)
GTASAMF_HOST_ENTRY("debug_f32", gtasamf_host_debug_f32, "(iiiff)i", 7, 0)
GTASAMF_HOST_ENTRY("debug_bool", gtasamf_host_debug_bool, "(iii)i", 7, 0)
GTASAMF_HOST_ENTRY("debug_text", gtasamf_host_debug_text, "(iiii)i", 7, 0)
GTASAMF_HOST_ENTRY("debug_action", gtasamf_host_debug_action, "(iii)i", 7, 0)
#endif
