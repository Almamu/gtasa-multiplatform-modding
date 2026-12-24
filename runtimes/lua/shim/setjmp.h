/* Lua's ldo.c includes <setjmp.h> whatever LUAI_THROW is, and wasi-libc's refuses to compile without
 * WebAssembly exception handling. gtasamf's Lua never calls setjmp or longjmp (its throw and try
 * are gtasamf_lua_throw.h's), so this empty header stands in for it (research R18). */
#ifndef GTASAMF_LUA_SHIM_SETJMP_H
#define GTASAMF_LUA_SHIM_SETJMP_H
/* struct lua_longjmp still has a jmp_buf member: a placeholder, never used */
typedef int jmp_buf[1];
#endif
