/* gtasamf.game for Lua mods (spec 007, contracts/bindings.md): the game's values by set,
 * gtasamf.game.<set>.<entry>. Nothing is stored in the runtime: a set's table is made the first time
 * a script reads it, and an entry is asked of the core (gtasamf_rt.game_value) the first time it's
 * read and kept in that table, so a script pays only for the names it uses. A missing set or entry
 * is nil. gtasamf.game.list(set) and gtasamf.game.name(set, value) list a set and name a value. */
#include <stdint.h>
#include <string.h>

#include "lauxlib.h"
#include "lua.h"

#define RT_IMPORT(n) __attribute__((import_module("gtasamf_rt"), import_name(n)))

RT_IMPORT("game_value")
int32_t rt_game_value(const char* set, uint32_t set_len, const char* name, uint32_t name_len, int32_t* out_value);
RT_IMPORT("game_entry")
int32_t rt_game_entry(const char* set, uint32_t set_len, int32_t index, char* name, uint32_t cap, int32_t* out_len,
                      int32_t* out_value);
RT_IMPORT("game_name")
int32_t rt_game_name(const char* set, uint32_t set_len, int32_t value, char* name, uint32_t cap, int32_t* out_len);

#define GG_NAME_CAP 128 /* longer than any entry; a longer one is fetched again at its length */

/* The set's table's __index(t, entry), with the set's name as upvalue 1. */
static int gg_entry_index(lua_State* L)
{
    size_t set_len, name_len;
    const char* set = lua_tolstring(L, lua_upvalueindex(1), &set_len);
    const char* name;
    int32_t value = 0;
    if (lua_type(L, 2) != LUA_TSTRING) return 0;
    name = lua_tolstring(L, 2, &name_len);
    if (name_len == 0 || rt_game_value(set, (uint32_t)set_len, name, (uint32_t)name_len, &value) != 0) return 0;
    lua_pushinteger(L, value);
    lua_pushvalue(L, 2);
    lua_pushinteger(L, value);
    lua_rawset(L, 1); /* kept: the next read is a plain table hit */
    return 1;
}

/* gtasamf.game's __index(game, set): the set's table, made once, or nil for no such set. */
static int gg_set_index(lua_State* L)
{
    size_t len;
    const char* set;
    int32_t count = 0;
    if (lua_type(L, 2) != LUA_TSTRING) return 0;
    set = lua_tolstring(L, 2, &len);
    if (len == 0 || rt_game_value(set, (uint32_t)len, "", 0, &count) != 0) return 0;
    lua_createtable(L, 0, 0);
    lua_createtable(L, 0, 1);
    lua_pushvalue(L, 2);
    lua_pushcclosure(L, gg_entry_index, 1);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_pushvalue(L, 2);
    lua_pushvalue(L, -2);
    lua_rawset(L, 1);
    return 1;
}

/* Pushes the name the core wrote into buf (len is its full length; no entry is near GG_NAME_CAP). */
static void gg_push_name(lua_State* L, const char* buf, int32_t len)
{
    lua_pushlstring(L, buf, (size_t)(len < GG_NAME_CAP ? len : GG_NAME_CAP));
}

/* gtasamf.game.list(set): an array of {name = ..., value = ...} in the game's order, or nil. */
static int gg_list(lua_State* L)
{
    size_t len;
    const char* set = luaL_checklstring(L, 1, &len);
    int32_t count = 0, i;
    if (rt_game_value(set, (uint32_t)len, "", 0, &count) != 0) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, count, 0);
    for (i = 0; i < count; ++i) {
        char buf[GG_NAME_CAP];
        int32_t name_len = 0, value = 0;
        if (rt_game_entry(set, (uint32_t)len, i, buf, sizeof buf, &name_len, &value) != 0) break;
        lua_createtable(L, 0, 2);
        gg_push_name(L, buf, name_len);
        lua_setfield(L, -2, "name");
        lua_pushinteger(L, value);
        lua_setfield(L, -2, "value");
        lua_rawseti(L, -2, (lua_Integer)i + 1);
    }
    return 1;
}

/* gtasamf.game.name(set, value): the first name the set gives the value, or nil. */
static int gg_name(lua_State* L)
{
    size_t len;
    const char* set = luaL_checklstring(L, 1, &len);
    lua_Integer value = luaL_checkinteger(L, 2);
    char buf[GG_NAME_CAP];
    int32_t name_len = 0;
    if (value < INT32_MIN || value > INT32_MAX ||
        rt_game_name(set, (uint32_t)len, (int32_t)value, buf, sizeof buf, &name_len) != 0) {
        lua_pushnil(L);
        return 1;
    }
    gg_push_name(L, buf, name_len);
    return 1;
}

/* Adds `game` to the gtasamf table at the top of the stack. */
void gl_open_game(lua_State* L)
{
    lua_createtable(L, 0, 2);
    lua_pushcfunction(L, gg_list);
    lua_setfield(L, -2, "list");
    lua_pushcfunction(L, gg_name);
    lua_setfield(L, -2, "name");
    lua_createtable(L, 0, 1);
    lua_pushcfunction(L, gg_set_index);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_setfield(L, -2, "game");
}
