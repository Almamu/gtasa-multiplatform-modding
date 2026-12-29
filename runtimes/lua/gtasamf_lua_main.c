/* gtasamf's Lua runtime (spec 006, research R14): Lua 5.5.1 in a WebAssembly module the core ships,
 * one instance per Lua mod. The core calls gtasamf_rt_start() once after instantiating it (in the
 * loading phase); it opens the libraries (no io, os or debug), adds the gtasamf table, lets
 * `require` load only the mod's own scripts, and runs the entry script. Each gtasamf_on_* event
 * export calls the script's global handler of the same name without the prefix (on_loaded,
 * on_game_start, on_frame, on_game_end, on_debug_action, on_unloading), when it defines one.
 * An error that escapes the script faults the mod (gtasamf_rt.fail), with Lua's message. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"

#define RT_IMPORT(n) __attribute__((import_module("gtasamf_rt"), import_name(n)))
#define RT_EXPORT(n) __attribute__((export_name(n)))

/* The core's script access, for runtime modules only (compiled mods can't import gtasamf_rt). */
RT_IMPORT("file_count") int32_t rt_file_count(void);
RT_IMPORT("file_info") int32_t rt_file_info(int32_t index, char* name, uint32_t name_cap, int32_t* name_len,
                                            int32_t* size);
RT_IMPORT("file_read") int32_t rt_file_read(int32_t index, void* buffer, uint32_t capacity);
RT_IMPORT("entry") int32_t rt_entry(char* buffer, uint32_t capacity);
RT_IMPORT("fail") void rt_fail(const char* message, uint32_t len);

int luaopen_gtasamf(lua_State* L); /* gtasamf_lua.c, generated */
void gl_open_game(lua_State* L);      /* gtasamf_lua_game.c: gtasamf.game (spec 007) */

/* The io and os libraries aren't part of the sandbox (no files, no processes). */
int luaopen_io(lua_State* L)
{
    (void)L;
    return 0;
}
int luaopen_os(lua_State* L)
{
    (void)L;
    return 0;
}

static lua_State* g_L;

static void fail_with(const char* what)
{
    rt_fail(what, (uint32_t)strlen(what));
    __builtin_trap(); /* fail ends the call; never reached */
}

/* The index of a script by path, or -1. */
static int32_t find_file(const char* path)
{
    int32_t n = rt_file_count(), i;
    char name[256];
    for (i = 0; i < n; ++i) {
        int32_t len = 0, size = 0;
        if (rt_file_info(i, name, sizeof name, &len, &size) == 0 && len < (int32_t)sizeof name &&
            (size_t)len == strlen(path) && memcmp(name, path, (size_t)len) == 0)
            return i;
    }
    return -1;
}

/* Loads a script (chunk name "@<path>") onto the stack, or pushes the error and returns != 0. */
static int load_script(lua_State* L, int32_t index, const char* path)
{
    char name[256];
    int32_t len = 0, size = 0;
    char* buf;
    char chunk[260];
    int rc;
    if (rt_file_info(index, name, sizeof name, &len, &size) != 0 || size < 0) {
        lua_pushfstring(L, "can't read %s", path);
        return LUA_ERRFILE;
    }
    buf = (char*)malloc((size_t)size + 1);
    if (!buf) return luaL_error(L, "out of memory reading %s", path);
    if (rt_file_read(index, buf, (uint32_t)size) != size) {
        free(buf);
        lua_pushfstring(L, "can't read %s", path);
        return LUA_ERRFILE;
    }
    chunk[0] = '@';
    strncpy(chunk + 1, path, sizeof chunk - 2);
    chunk[sizeof chunk - 1] = 0;
    rc = luaL_loadbufferx(L, buf, (size_t)size, chunk, "t"); /* text only: no precompiled chunks */
    free(buf);
    return rc;
}

/* package.searchers: "a.b" -> "a/b.lua" or "a/b/init.lua" among the mod's scripts */
static int search_mod(lua_State* L)
{
    const char* mod = luaL_checkstring(L, 1);
    char path[256];
    size_t i, n = strlen(mod);
    int32_t index;
    if (n + 10 >= sizeof path) return 0;
    for (i = 0; i < n; ++i) path[i] = mod[i] == '.' ? '/' : mod[i];
    memcpy(path + n, ".lua", 5);
    index = find_file(path);
    if (index < 0) {
        memcpy(path + n, "/init.lua", 10);
        index = find_file(path);
    }
    if (index < 0) {
        lua_pushfstring(L, "no script '%s' in the mod", path);
        return 1;
    }
    if (load_script(L, index, path) != LUA_OK) return lua_error(L);
    lua_pushstring(L, path);
    return 2;
}

static int traceback(lua_State* L)
{
    const char* msg = lua_tostring(L, 1);
    luaL_traceback(L, L, msg ? msg : "(error object is not a string)", 1);
    return 1;
}

/* Calls the function on the stack below its nargs arguments; an error faults the mod. */
static void call_or_fail(lua_State* L, int nargs)
{
    int base = lua_gettop(L) - nargs;
    lua_pushcfunction(L, traceback);
    lua_insert(L, base);
    if (lua_pcall(L, nargs, 0, base) != LUA_OK) fail_with(lua_tostring(L, -1));
    lua_remove(L, base);
}

RT_EXPORT("gtasamf_rt_start") void gtasamf_rt_start(void)
{
    char entry[256];
    int32_t n, index;
    lua_State* L = luaL_newstate();
    if (!L) fail_with("the Lua runtime is out of memory");
    g_L = L;
    luaL_openselectedlibs(L, ~(LUA_IOLIBK | LUA_OSLIBK | LUA_DBLIBK), 0);
    luaL_requiref(L, "gtasamf", luaopen_gtasamf, 1);
    gl_open_game(L);
    lua_pop(L, 1);

    /* require: preload, then the mod's own scripts; no C modules, no files */
    lua_getglobal(L, "package");
    lua_createtable(L, 2, 0);
    lua_getfield(L, -2, "searchers");
    lua_rawgeti(L, -1, 1); /* the preload searcher */
    lua_rawseti(L, -3, 1);
    lua_pop(L, 1);
    lua_pushcfunction(L, search_mod);
    lua_rawseti(L, -2, 2);
    lua_setfield(L, -2, "searchers");
    lua_pushstring(L, "");
    lua_setfield(L, -2, "path");
    lua_pushstring(L, "");
    lua_setfield(L, -2, "cpath");
    lua_pop(L, 1);
    /* no loading of files or precompiled chunks from scripts */
    lua_pushnil(L);
    lua_setglobal(L, "dofile");
    lua_pushnil(L);
    lua_setglobal(L, "loadfile");

    n = rt_entry(entry, sizeof entry - 1);
    if (n <= 0 || n >= (int32_t)sizeof entry) fail_with("no entry script");
    entry[n] = 0;
    index = find_file(entry);
    if (index < 0) fail_with("the entry script isn't in the mod");
    if (load_script(L, index, entry) != LUA_OK) fail_with(lua_tostring(L, -1));
    call_or_fail(L, 0);
}

/* Calls the global handler `name` if the script defined one. */
static int handler(const char* name)
{
    if (!g_L) return 0;
    if (lua_getglobal(g_L, name) == LUA_TFUNCTION) return 1;
    lua_pop(g_L, 1);
    return 0;
}

RT_EXPORT("gtasamf_on_loaded") void on_loaded(int32_t api_minor)
{
    if (!handler("on_loaded")) return;
    lua_pushinteger(g_L, api_minor);
    call_or_fail(g_L, 1);
}

RT_EXPORT("gtasamf_on_game_start") void on_game_start(int32_t started_mid_game)
{
    if (!handler("on_game_start")) return;
    lua_pushboolean(g_L, started_mid_game != 0);
    call_or_fail(g_L, 1);
}

RT_EXPORT("gtasamf_on_frame") void on_frame(float dt)
{
    if (!handler("on_frame")) return;
    lua_pushnumber(g_L, dt);
    call_or_fail(g_L, 1);
}

RT_EXPORT("gtasamf_on_game_end") void on_game_end(void)
{
    if (handler("on_game_end")) call_or_fail(g_L, 0);
}

RT_EXPORT("gtasamf_on_debug_action") void on_debug_action(int32_t id)
{
    if (!handler("on_debug_action")) return;
    lua_pushinteger(g_L, id);
    call_or_fail(g_L, 1);
}

RT_EXPORT("gtasamf_on_unloading") void on_unloading(void)
{
    if (handler("on_unloading")) call_or_fail(g_L, 0);
    /* the instance goes away right after; closing the state would only cost time */
}

RT_EXPORT("gtasamf_alloc") void* gtasamf_alloc(uint32_t len) { return malloc(len ? len : 1); }
