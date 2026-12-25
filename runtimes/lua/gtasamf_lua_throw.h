/* Lua's errors without WebAssembly exception handling (spec 006, research R18). gtasamf runs mods
 * on WAMR's fast interpreter, which has no exception handling, so setjmp/longjmp (wasi-sdk builds
 * them on wasm exceptions) can't be used. Lua lets the build replace its throw and try (ldo.c,
 * "if !defined(LUAI_THROW)"), so its sources stay unmodified: this header is force-included.
 *
 * A throw starts a Binaryen Asyncify unwind (lua.wasm goes through `wasm-opt --asyncify`): every
 * instrumented frame returns at once. The try is gtasamf_lua_try, which Asyncify leaves alone
 * (asyncify-removelist): when the protected function returns during an unwind, it stops the
 * unwind and returns normally, and Lua carries on with the status luaD_throw set, as after a
 * longjmp. Nothing is ever rewound. */
#ifndef GTASAMF_LUA_THROW_H
#define GTASAMF_LUA_THROW_H

struct lua_State;
void gtasamf_lua_throw(void);
void gtasamf_lua_try(void (*f)(struct lua_State*, void*), struct lua_State* L, void* ud);

#define LUAI_THROW(L, c) gtasamf_lua_throw()
#define LUAI_TRY(L, c, f, ud) gtasamf_lua_try((f), (L), (ud))

#endif
