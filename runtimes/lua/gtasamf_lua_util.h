/* Helpers for the generated Lua binding (gtasamf_lua.c) of gtasamf's Lua runtime (spec 006, research
 * R14/R15): structures to and from tables, scratch buffers, errors as nil + code, and the cells
 * that hold debug-menu variables in the module's memory (Lua's collector never moves an object, so
 * a cell's address stays valid; cells are kept alive in the registry until the state closes). */
#ifndef GTASAMF_LUA_UTIL_H
#define GTASAMF_LUA_UTIL_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "gtasamf/mod/gtasamf.h"
#include "lauxlib.h"
#include "lua.h"

#define GL_CELL_MT "gtasamf.cell"
#define GL_CELLS "gtasamf.cells"

static int gl_error(lua_State* L, int32_t code)
{
    lua_pushnil(L);
    lua_pushinteger(L, code);
    return 2;
}

static float gl_field_number(lua_State* L, int idx, const char* key, int alt)
{
    float v;
    lua_getfield(L, idx, key);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_geti(L, idx, alt);
    }
    v = (float)luaL_checknumber(L, -1);
    lua_pop(L, 1);
    return v;
}

/* {x=, y=, z=} or {x, y, z} */
static void gl_check_vec3(lua_State* L, int idx, gtasamf_vec3* out)
{
    idx = lua_absindex(L, idx);
    luaL_checktype(L, idx, LUA_TTABLE);
    out->x = gl_field_number(L, idx, "x", 1);
    out->y = gl_field_number(L, idx, "y", 2);
    out->z = gl_field_number(L, idx, "z", 3);
}

/* an array of {kind=, texture=, text=}; the texts stay alive in the table during the call */
static uint32_t gl_check_items(lua_State* L, int idx, gtasamf_page_item* items, uint32_t max)
{
    lua_Integer n, i;
    idx = lua_absindex(L, idx);
    luaL_checktype(L, idx, LUA_TTABLE);
    n = luaL_len(L, idx);
    luaL_argcheck(L, n >= 0 && (uint64_t)n <= max, idx, "too many items");
    for (i = 1; i <= n; ++i) {
        size_t len = 0;
        const char* text = NULL;
        lua_geti(L, idx, i);
        luaL_checktype(L, -1, LUA_TTABLE);
        lua_getfield(L, -1, "kind");
        items[i - 1].kind = (int32_t)luaL_optinteger(L, -1, GTASAMF_ITEM_TEXT);
        lua_pop(L, 1);
        lua_getfield(L, -1, "texture");
        items[i - 1].texture = (int32_t)luaL_optinteger(L, -1, 0);
        lua_pop(L, 1);
        lua_getfield(L, -1, "text");
        if (!lua_isnil(L, -1)) text = luaL_checklstring(L, -1, &len);
        lua_pop(L, 2); /* the string is still referenced by the item table */
        items[i - 1].text = (int32_t)(uintptr_t)text;
        items[i - 1].text_len = (int32_t)len;
    }
    return (uint32_t)n;
}

static void* gl_buffer(lua_State* L, size_t n) { return lua_newuserdatauv(L, n ? n : 1, 0); }

static void gl_push_vec3(lua_State* L, const gtasamf_vec3* v)
{
    lua_createtable(L, 0, 3);
    lua_pushnumber(L, v->x);
    lua_setfield(L, -2, "x");
    lua_pushnumber(L, v->y);
    lua_setfield(L, -2, "y");
    lua_pushnumber(L, v->z);
    lua_setfield(L, -2, "z");
}

static void gl_push_zone_info(lua_State* L, const gtasamf_zone_info* z)
{
    int i;
    lua_createtable(L, 0, 4);
    lua_pushnumber(L, z->centre_x);
    lua_setfield(L, -2, "centre_x");
    lua_pushnumber(L, z->centre_y);
    lua_setfield(L, -2, "centre_y");
    lua_pushinteger(L, z->owner);
    lua_setfield(L, -2, "owner");
    lua_createtable(L, 10, 0); /* densities, indexed by gang + 1 */
    for (i = 0; i < 10; ++i) {
        lua_pushinteger(L, z->densities[i]);
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "densities");
}

static void gl_push_collectible(lua_State* L, const gtasamf_collectible* c)
{
    lua_createtable(L, 0, 2);
    gl_push_vec3(L, &c->position);
    lua_setfield(L, -2, "position");
    lua_pushboolean(L, c->collected != 0);
    lua_setfield(L, -2, "collected");
}

/* --- cells: debug-menu variables --- */

typedef struct gl_cell {
    int kind; /* 0 i32, 1 f32, 2 bool, 3 text */
    uint32_t capacity;
    union {
        int32_t i;
        float f;
        char text[1];
    } v;
} gl_cell;

/* A cell of `kind` ("var_i32", "var_f32", "var_bool", "var_text"), its initial value from argument
 * `init` (optional), pushed on the stack and kept in the registry. Returns the address for the host. */
static void* gl_new_cell(lua_State* L, const char* kind, int init, uint32_t capacity)
{
    int k = kind[4] == 'i' ? 0 : kind[4] == 'f' ? 1 : kind[4] == 'b' ? 2 : 3;
    size_t size = offsetof(gl_cell, v) + (k == 3 ? (capacity ? capacity : 1) : 4);
    gl_cell* c = (gl_cell*)lua_newuserdatauv(L, size, 0);
    memset(c, 0, size);
    c->kind = k;
    c->capacity = capacity;
    if (!lua_isnoneornil(L, init)) {
        if (k == 0) c->v.i = (int32_t)luaL_checkinteger(L, init);
        if (k == 1) c->v.f = (float)luaL_checknumber(L, init);
        if (k == 2) c->v.i = lua_toboolean(L, init) ? 1 : 0;
        if (k == 3 && capacity) {
            size_t n;
            const char* s = luaL_checklstring(L, init, &n);
            if (n >= capacity) n = capacity - 1;
            memcpy(c->v.text, s, n);
        }
    }
    luaL_setmetatable(L, GL_CELL_MT);
    lua_getfield(L, LUA_REGISTRYINDEX, GL_CELLS);
    lua_pushvalue(L, -2);
    lua_rawseti(L, -2, (lua_Integer)luaL_len(L, -2) + 1);
    lua_pop(L, 1);
    return &c->v;
}

static int gl_cell_index(lua_State* L)
{
    gl_cell* c = (gl_cell*)luaL_checkudata(L, 1, GL_CELL_MT);
    if (strcmp(luaL_checkstring(L, 2), "value") != 0) return 0;
    switch (c->kind) {
    case 0: lua_pushinteger(L, c->v.i); break;
    case 1: lua_pushnumber(L, c->v.f); break;
    case 2: lua_pushboolean(L, c->v.i != 0); break;
    default: lua_pushlstring(L, c->v.text, strnlen(c->v.text, c->capacity)); break;
    }
    return 1;
}

static int gl_cell_newindex(lua_State* L)
{
    gl_cell* c = (gl_cell*)luaL_checkudata(L, 1, GL_CELL_MT);
    if (strcmp(luaL_checkstring(L, 2), "value") != 0) return luaL_error(L, "a cell has only .value");
    switch (c->kind) {
    case 0: c->v.i = (int32_t)luaL_checkinteger(L, 3); break;
    case 1: c->v.f = (float)luaL_checknumber(L, 3); break;
    case 2: c->v.i = lua_toboolean(L, 3) ? 1 : 0; break;
    default: {
        size_t n;
        const char* s = luaL_checklstring(L, 3, &n);
        if (!c->capacity) break;
        if (n >= c->capacity) n = c->capacity - 1;
        memcpy(c->v.text, s, n);
        c->v.text[n] = 0;
    }
    }
    return 0;
}

static void gl_register_cells(lua_State* L)
{
    luaL_newmetatable(L, GL_CELL_MT);
    lua_pushcfunction(L, gl_cell_index);
    lua_setfield(L, -2, "__index");
    lua_pushcfunction(L, gl_cell_newindex);
    lua_setfield(L, -2, "__newindex");
    lua_pop(L, 1);
    lua_newtable(L);
    lua_setfield(L, LUA_REGISTRYINDEX, GL_CELLS);
}

#endif
