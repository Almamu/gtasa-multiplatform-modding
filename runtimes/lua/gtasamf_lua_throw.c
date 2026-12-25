/* See gtasamf_lua_throw.h. */
#include "gtasamf_lua_throw.h"

/* Binaryen's Asyncify turns these imports into calls of its own (they are never imported). */
__attribute__((import_module("asyncify"), import_name("start_unwind"))) void asyncify_start_unwind(void* data);
__attribute__((import_module("asyncify"), import_name("stop_unwind"))) void asyncify_stop_unwind(void);

/* Where an unwind saves the frames' locals. They're never read back (no rewind), but Asyncify
 * writes them, and traps if they don't fit: Lua's C stack is bounded by LUAI_MAXCCALLS (200). */
static unsigned char g_unwind_buffer[256 * 1024];
static struct {
    void* current;
    void* end;
} g_unwind = {0, 0};
static volatile int g_throwing = 0;

void gtasamf_lua_throw(void)
{
    g_unwind.current = g_unwind_buffer;
    g_unwind.end = g_unwind_buffer + sizeof g_unwind_buffer;
    g_throwing = 1;
    asyncify_start_unwind(&g_unwind);
}

/* Not instrumented (asyncify-removelist), so it sees the protected function return during an
 * unwind and ends the unwind there. */
void gtasamf_lua_try(void (*f)(struct lua_State*, void*), struct lua_State* L, void* ud)
{
    f(L, ud);
    if (g_throwing) {
        g_throwing = 0;
        asyncify_stop_unwind();
    }
}
