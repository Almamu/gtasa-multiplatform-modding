/* GENERATED from api/host-interface.json by cmake/GenerateHostInterface.cmake. Do not edit. */
/* The gtasamf table for Lua mods (spec 006, research R15): one function per host function.
 * Results are return values; a structure is its fields, in both directions (a vector is x, y, z),
 * so a call allocates no table but for arrays. An error is nil, code. */
#include "gtasamf_lua_util.h"

static int l_api_version(lua_State* L)
{
    int32_t r = gtasamf_api_version();
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_capability(lua_State* L)
{
    int32_t id = (int32_t)luaL_checkinteger(L, 1);
    int32_t r = gtasamf_capability(id);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_log(lua_State* L)
{
    int32_t level = (int32_t)luaL_checkinteger(L, 1);
    size_t text_n; const char* text = luaL_checklstring(L, 2, &text_n);
    int32_t r = gtasamf_log(level, text, (uint32_t)text_n);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_game_time_ms(lua_State* L)
{
    int64_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_game_time_ms(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, (lua_Integer)out); nr += 1;
    return nr;
}

static int l_frame_counter(lua_State* L)
{
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_frame_counter(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_game_running(lua_State* L)
{
    int32_t r = gtasamf_game_running();
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_player_position(lua_State* L)
{
    gtasamf_vec3 out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_position(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    nr += gl_push_vec3(L, &out);
    return nr;
}

static int l_player_health(lua_State* L)
{
    float out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_health(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushnumber(L, out); nr += 1;
    return nr;
}

static int l_player_armour(lua_State* L)
{
    float out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_armour(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushnumber(L, out); nr += 1;
    return nr;
}

static int l_player_money(lua_State* L)
{
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_money(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_player_wanted_level(lua_State* L)
{
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_wanted_level(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_player_in_vehicle(lua_State* L)
{
    int32_t out_model; memset(&out_model, 0, sizeof out_model);
    int32_t r = gtasamf_player_in_vehicle(&out_model);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out_model); nr += 1;
    return nr;
}

static int l_script_global_i32(lua_State* L)
{
    int32_t index = (int32_t)luaL_checkinteger(L, 1);
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_script_global_i32(index, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_script_global_f32(lua_State* L)
{
    int32_t index = (int32_t)luaL_checkinteger(L, 1);
    float out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_script_global_f32(index, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushnumber(L, out); nr += 1;
    return nr;
}

static int l_stat_get(lua_State* L)
{
    int32_t id = (int32_t)luaL_checkinteger(L, 1);
    float out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_stat_get(id, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushnumber(L, out); nr += 1;
    return nr;
}

static int l_zone_count(lua_State* L)
{
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_zone_count(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_zone_get(lua_State* L)
{
    int32_t zone = (int32_t)luaL_checkinteger(L, 1);
    gtasamf_zone_info out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_zone_get(zone, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    nr += gl_push_zone_info(L, &out);
    return nr;
}

static int l_gangs_set_fightable(lua_State* L)
{
    int32_t gang = (int32_t)luaL_checkinteger(L, 1);
    int32_t on = (int32_t)luaL_checkinteger(L, 2);
    int32_t r = gtasamf_gangs_set_fightable(gang, on);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_gangs_set_defensive_wars_anywhere(lua_State* L)
{
    int32_t on = (int32_t)luaL_checkinteger(L, 1);
    int32_t r = gtasamf_gangs_set_defensive_wars_anywhere(on);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_gangs_set_zone_colour_mode(lua_State* L)
{
    int32_t mode = (int32_t)luaL_checkinteger(L, 1);
    int32_t r = gtasamf_gangs_set_zone_colour_mode(mode);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_collectible_count(lua_State* L)
{
    int32_t kind = (int32_t)luaL_checkinteger(L, 1);
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_collectible_count(kind, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_collectible_get(lua_State* L)
{
    int32_t kind = (int32_t)luaL_checkinteger(L, 1);
    int32_t index = (int32_t)luaL_checkinteger(L, 2);
    gtasamf_collectible out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_collectible_get(kind, index, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    nr += gl_push_collectible(L, &out);
    return nr;
}

static int l_blip_add(lua_State* L)
{
    gtasamf_vec3 position; gl_check_vec3(L, 1, &position);
    int32_t icon = (int32_t)luaL_checkinteger(L, 4);
    int32_t colour_rgba = (int32_t)luaL_checkinteger(L, 5);
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_blip_add(&position, icon, colour_rgba, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_blip_move(lua_State* L)
{
    int32_t blip = (int32_t)luaL_checkinteger(L, 1);
    gtasamf_vec3 position; gl_check_vec3(L, 2, &position);
    int32_t r = gtasamf_blip_move(blip, &position);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_blip_set_always_visible(lua_State* L)
{
    int32_t blip = (int32_t)luaL_checkinteger(L, 1);
    int32_t on = (int32_t)luaL_checkinteger(L, 2);
    int32_t r = gtasamf_blip_set_always_visible(blip, on);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_blip_remove(lua_State* L)
{
    int32_t blip = (int32_t)luaL_checkinteger(L, 1);
    int32_t r = gtasamf_blip_remove(blip);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_notify(lua_State* L)
{
    size_t text_n; const char* text = luaL_checklstring(L, 1, &text_n);
    int32_t texture = (int32_t)luaL_checkinteger(L, 2);
    float seconds = (float)luaL_checknumber(L, 3);
    int32_t r = gtasamf_notify(text, (uint32_t)text_n, texture, seconds);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_help_message(lua_State* L)
{
    size_t text_n; const char* text = luaL_checklstring(L, 1, &text_n);
    int32_t r = gtasamf_help_message(text, (uint32_t)text_n);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_texture_load(lua_State* L)
{
    size_t path_n; const char* path = luaL_checklstring(L, 1, &path_n);
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_texture_load(path, (uint32_t)path_n, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_texture_free(lua_State* L)
{
    int32_t texture = (int32_t)luaL_checkinteger(L, 1);
    int32_t r = gtasamf_texture_free(texture);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_page_create(lua_State* L)
{
    size_t title_n; const char* title = luaL_checklstring(L, 1, &title_n);
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_page_create(title, (uint32_t)title_n, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_page_set_items(lua_State* L)
{
    int32_t page = (int32_t)luaL_checkinteger(L, 1);
    gtasamf_page_item items[64]; uint32_t items_n = gl_check_items(L, 2, items, 64);
    int32_t r = gtasamf_page_set_items(page, items, items_n);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_setting_get_i32(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    int32_t default_value = (int32_t)luaL_checkinteger(L, 2);
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_setting_get_i32(name, (uint32_t)name_n, default_value, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_setting_set_i32(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    int32_t value = (int32_t)luaL_checkinteger(L, 2);
    int32_t r = gtasamf_setting_set_i32(name, (uint32_t)name_n, value);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_setting_get_f32(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    float default_value = (float)luaL_checknumber(L, 2);
    float out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_setting_get_f32(name, (uint32_t)name_n, default_value, &out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushnumber(L, out); nr += 1;
    return nr;
}

static int l_setting_set_f32(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    float value = (float)luaL_checknumber(L, 2);
    int32_t r = gtasamf_setting_set_f32(name, (uint32_t)name_n, value);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_setting_get_str(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    size_t default_value_n; const char* default_value = luaL_checklstring(L, 2, &default_value_n);
    int32_t out_cap = 1024;
    char* out = (char*)gl_buffer(L, (size_t)out_cap);
    int32_t out_len; memset(&out_len, 0, sizeof out_len);
    int32_t r = gtasamf_setting_get_str(name, (uint32_t)name_n, default_value, (uint32_t)default_value_n, out, (uint32_t)out_cap, &out_len);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushlstring(L, out, (size_t)(out_len < 0 ? 0 : out_len > out_cap ? out_cap : out_len)); nr += 1;
    return nr;
}

static int l_setting_set_str(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    size_t value_n; const char* value = luaL_checklstring(L, 2, &value_n);
    int32_t r = gtasamf_setting_set_str(name, (uint32_t)name_n, value, (uint32_t)value_n);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_data_size(lua_State* L)
{
    int32_t out; memset(&out, 0, sizeof out);
    int32_t r = gtasamf_data_size(&out);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushinteger(L, out); nr += 1;
    return nr;
}

static int l_data_read(lua_State* L)
{
    int32_t buffer_cap = 0; gtasamf_data_size(&buffer_cap);
    char* buffer = (char*)gl_buffer(L, (size_t)buffer_cap);
    int32_t out_read; memset(&out_read, 0, sizeof out_read);
    int32_t r = gtasamf_data_read(buffer, (uint32_t)buffer_cap, &out_read);
    if (r < 0) return gl_error(L, r);
    int nr = 0;
    lua_pushlstring(L, buffer, (size_t)(out_read < 0 ? 0 : out_read > buffer_cap ? buffer_cap : out_read)); nr += 1;
    return nr;
}

static int l_data_write(lua_State* L)
{
    size_t data_n; const char* data = luaL_checklstring(L, 1, &data_n);
    int32_t r = gtasamf_data_write(data, (uint32_t)data_n);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static int l_debug_i32(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    void* variable = gl_new_cell(L, "var_i32", 2, 0);
    int32_t min = (int32_t)luaL_checkinteger(L, 3);
    int32_t max = (int32_t)luaL_checkinteger(L, 4);
    int32_t r = gtasamf_debug_i32(name, (uint32_t)name_n, variable, min, max);
    if (r < 0) return gl_error(L, r);
    return 1; /* the cell, still on the stack */
}

static int l_debug_f32(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    void* variable = gl_new_cell(L, "var_f32", 2, 0);
    float min = (float)luaL_checknumber(L, 3);
    float max = (float)luaL_checknumber(L, 4);
    int32_t r = gtasamf_debug_f32(name, (uint32_t)name_n, variable, min, max);
    if (r < 0) return gl_error(L, r);
    return 1; /* the cell, still on the stack */
}

static int l_debug_bool(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    void* variable = gl_new_cell(L, "var_bool", 2, 0);
    int32_t r = gtasamf_debug_bool(name, (uint32_t)name_n, variable);
    if (r < 0) return gl_error(L, r);
    return 1; /* the cell, still on the stack */
}

static int l_debug_text(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    uint32_t buffer_cap = (uint32_t)luaL_checkinteger(L, 2);
    void* buffer = gl_new_cell(L, "var_text", 2 + 1, buffer_cap);
    int32_t r = gtasamf_debug_text(name, (uint32_t)name_n, buffer, buffer_cap);
    if (r < 0) return gl_error(L, r);
    return 1; /* the cell, still on the stack */
}

static int l_debug_action(lua_State* L)
{
    size_t name_n; const char* name = luaL_checklstring(L, 1, &name_n);
    int32_t id = (int32_t)luaL_checkinteger(L, 2);
    int32_t r = gtasamf_debug_action(name, (uint32_t)name_n, id);
    if (r < 0) return gl_error(L, r);
    lua_pushinteger(L, r);
    return 1;
}

static const luaL_Reg gtasamf_functions[] = {
    {"api_version", l_api_version},
    {"capability", l_capability},
    {"log", l_log},
    {"game_time_ms", l_game_time_ms},
    {"frame_counter", l_frame_counter},
    {"game_running", l_game_running},
    {"player_position", l_player_position},
    {"player_health", l_player_health},
    {"player_armour", l_player_armour},
    {"player_money", l_player_money},
    {"player_wanted_level", l_player_wanted_level},
    {"player_in_vehicle", l_player_in_vehicle},
    {"script_global_i32", l_script_global_i32},
    {"script_global_f32", l_script_global_f32},
    {"stat_get", l_stat_get},
    {"zone_count", l_zone_count},
    {"zone_get", l_zone_get},
    {"gangs_set_fightable", l_gangs_set_fightable},
    {"gangs_set_defensive_wars_anywhere", l_gangs_set_defensive_wars_anywhere},
    {"gangs_set_zone_colour_mode", l_gangs_set_zone_colour_mode},
    {"collectible_count", l_collectible_count},
    {"collectible_get", l_collectible_get},
    {"blip_add", l_blip_add},
    {"blip_move", l_blip_move},
    {"blip_set_always_visible", l_blip_set_always_visible},
    {"blip_remove", l_blip_remove},
    {"notify", l_notify},
    {"help_message", l_help_message},
    {"texture_load", l_texture_load},
    {"texture_free", l_texture_free},
    {"page_create", l_page_create},
    {"page_set_items", l_page_set_items},
    {"setting_get_i32", l_setting_get_i32},
    {"setting_set_i32", l_setting_set_i32},
    {"setting_get_f32", l_setting_get_f32},
    {"setting_set_f32", l_setting_set_f32},
    {"setting_get_str", l_setting_get_str},
    {"setting_set_str", l_setting_set_str},
    {"data_size", l_data_size},
    {"data_read", l_data_read},
    {"data_write", l_data_write},
    {"debug_i32", l_debug_i32},
    {"debug_f32", l_debug_f32},
    {"debug_bool", l_debug_bool},
    {"debug_text", l_debug_text},
    {"debug_action", l_debug_action},
    {NULL, NULL},
};

int luaopen_gtasamf(lua_State* L)
{
    luaL_newlib(L, gtasamf_functions);
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "OK");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "W_OVERRIDDEN");
    lua_pushinteger(L, -1);
    lua_setfield(L, -2, "E_PHASE");
    lua_pushinteger(L, -2);
    lua_setfield(L, -2, "E_HANDLE");
    lua_pushinteger(L, -3);
    lua_setfield(L, -2, "E_ARG");
    lua_pushinteger(L, -4);
    lua_setfield(L, -2, "E_LIMIT");
    lua_pushinteger(L, -5);
    lua_setfield(L, -2, "E_UNAVAILABLE");
    lua_pushinteger(L, -6);
    lua_setfield(L, -2, "E_NOT_FOUND");
    lua_pushinteger(L, -7);
    lua_setfield(L, -2, "E_IO");
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "LOG_DEBUG");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "LOG_INFO");
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "LOG_WARN");
    lua_pushinteger(L, 3);
    lua_setfield(L, -2, "LOG_ERROR");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "CAP_PLAYER");
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "CAP_SCRIPT_VARS");
    lua_pushinteger(L, 3);
    lua_setfield(L, -2, "CAP_STATS");
    lua_pushinteger(L, 4);
    lua_setfield(L, -2, "CAP_GANGS");
    lua_pushinteger(L, 5);
    lua_setfield(L, -2, "CAP_COLLECTIBLES");
    lua_pushinteger(L, 6);
    lua_setfield(L, -2, "CAP_BLIPS");
    lua_pushinteger(L, 7);
    lua_setfield(L, -2, "CAP_NOTIFY");
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "GANG_BALLAS");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "GANG_GROVE");
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "GANG_VAGOS");
    lua_pushinteger(L, 3);
    lua_setfield(L, -2, "GANG_RIFA");
    lua_pushinteger(L, 4);
    lua_setfield(L, -2, "GANG_DA_NANG");
    lua_pushinteger(L, 5);
    lua_setfield(L, -2, "GANG_MAFIA");
    lua_pushinteger(L, 6);
    lua_setfield(L, -2, "GANG_TRIADS");
    lua_pushinteger(L, 7);
    lua_setfield(L, -2, "GANG_AZTECAS");
    lua_pushinteger(L, 8);
    lua_setfield(L, -2, "GANG_UNUSED_1");
    lua_pushinteger(L, 9);
    lua_setfield(L, -2, "GANG_UNUSED_2");
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "ZONE_COLOUR_OWNER");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "ZONE_COLOUR_DENSITY_BLEND");
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "COLLECTIBLE_TAG");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "COLLECTIBLE_SNAPSHOT");
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "COLLECTIBLE_HORSESHOE");
    lua_pushinteger(L, 3);
    lua_setfield(L, -2, "COLLECTIBLE_OYSTER");
    lua_pushinteger(L, 4);
    lua_setfield(L, -2, "COLLECTIBLE_UNIQUE_JUMP");
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "BLIP_MARKER");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "BLIP_TAG");
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "BLIP_CAMERA");
    lua_pushinteger(L, 3);
    lua_setfield(L, -2, "BLIP_HORSESHOE");
    lua_pushinteger(L, 4);
    lua_setfield(L, -2, "BLIP_OYSTER");
    lua_pushinteger(L, 5);
    lua_setfield(L, -2, "BLIP_JUMP");
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "ITEM_TEXT");
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "ITEM_ICON_TEXT");
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "ITEM_SEPARATOR");
    lua_pushstring(L, "1.0");
    lua_setfield(L, -2, "API_VERSION");
    gl_register_cells(L);
    return 1;
}
