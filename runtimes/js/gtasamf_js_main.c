/* gtasamf's JavaScript runtime (spec 006, research R14): quickjs-ng 0.19.0 in a WebAssembly module the
 * core ships, one instance per JavaScript mod. gtasamf_rt_start() (called once, in the loading phase)
 * creates the engine, adds `console` and the native module "gtasamf", and evaluates the entry
 * script as an ES module; `import` resolves only among the mod's own scripts. Each gtasamf_on_*
 * event export calls the entry module's exported function of the same name without the prefix
 * (on_loaded, on_game_start, on_frame, on_game_end, on_debug_action, on_unloading), then runs the
 * pending jobs (promises). An exception that escapes faults the mod (gtasamf_rt.fail). */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "gtasamf/mod/gtasamf.h"
#include "quickjs.h"

#define RT_IMPORT(n) __attribute__((import_module("gtasamf_rt"), import_name(n)))
#define RT_EXPORT(n) __attribute__((export_name(n)))

RT_IMPORT("file_count") int32_t rt_file_count(void);
RT_IMPORT("file_info") int32_t rt_file_info(int32_t index, char* name, uint32_t name_cap, int32_t* name_len,
                                            int32_t* size);
RT_IMPORT("file_read") int32_t rt_file_read(int32_t index, void* buffer, uint32_t capacity);
RT_IMPORT("entry") int32_t rt_entry(char* buffer, uint32_t capacity);
RT_IMPORT("fail") void rt_fail(const char* message, uint32_t len);

JSModuleDef* gtasamf_js_module(JSContext* ctx); /* gtasamf_js.c, generated */

static JSRuntime* g_rt;
static JSContext* g_ctx;
static JSValue g_ns = JS_UNDEFINED;

static void fail_with(const char* what)
{
    rt_fail(what, (uint32_t)strlen(what));
    __builtin_trap();
}

/* The pending exception as "message\nstack", then fail. */
static void fail_exception(JSContext* ctx)
{
    JSValue e = JS_GetException(ctx);
    const char* msg = JS_ToCString(ctx, e);
    JSValue st = JS_IsObject(e) ? JS_GetPropertyStr(ctx, e, "stack") : JS_UNDEFINED;
    const char* stack = JS_IsUndefined(st) ? NULL : JS_ToCString(ctx, st);
    char buf[1024];
    size_t n = 0;
    const char* m = msg ? msg : "(an exception)";
    n = strlen(m) < sizeof buf - 1 ? strlen(m) : sizeof buf - 1;
    memcpy(buf, m, n);
    if (stack && n + 3 < sizeof buf) {
        size_t s = strlen(stack);
        buf[n++] = ' ';
        buf[n++] = '|';
        buf[n++] = ' ';
        if (s > sizeof buf - 1 - n) s = sizeof buf - 1 - n;
        memcpy(buf + n, stack, s);
        n += s;
    }
    buf[n] = 0;
    fail_with(buf);
}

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

/* The script's text (malloc'd, NUL-terminated), or NULL. */
static char* read_script(int32_t index, size_t* len)
{
    char name[256];
    int32_t nlen = 0, size = 0;
    char* buf;
    if (rt_file_info(index, name, sizeof name, &nlen, &size) != 0 || size < 0) return NULL;
    buf = (char*)malloc((size_t)size + 1);
    if (!buf) return NULL;
    if (rt_file_read(index, buf, (uint32_t)size) != size) {
        free(buf);
        return NULL;
    }
    buf[size] = 0;
    *len = (size_t)size;
    return buf;
}

/* "./x.js" or "../x.js" against the importing script's folder; "gtasamf" and bare names as they are. */
static char* normalize(JSContext* ctx, const char* base, const char* name, void* opaque)
{
    char out[256];
    size_t n = 0;
    const char* p;
    (void)opaque;
    if (name[0] != '.') return js_strdup(ctx, name);
    p = strrchr(base, '/');
    if (p) {
        n = (size_t)(p - base) + 1;
        if (n >= sizeof out) n = 0;
        memcpy(out, base, n);
    }
    while (*name) {
        if (name[0] == '.' && name[1] == '/') {
            name += 2;
        } else if (name[0] == '.' && name[1] == '.' && name[2] == '/') {
            name += 3;
            if (n > 0) { /* up one folder */
                --n;
                while (n > 0 && out[n - 1] != '/') --n;
            }
        } else {
            size_t l = strlen(name);
            if (n + l >= sizeof out) l = sizeof out - 1 - n;
            memcpy(out + n, name, l);
            n += l;
            break;
        }
    }
    out[n] = 0;
    return js_strdup(ctx, out);
}

static JSModuleDef* load_module(JSContext* ctx, const char* name, void* opaque)
{
    int32_t index;
    size_t len = 0;
    char* src;
    JSValue fn;
    (void)opaque;
    if (strcmp(name, "gtasamf") == 0) return gtasamf_js_module(ctx);
    index = find_file(name);
    if (index < 0) {
        JS_ThrowReferenceError(ctx, "no script '%s' in the mod", name);
        return NULL;
    }
    src = read_script(index, &len);
    if (!src) {
        JS_ThrowReferenceError(ctx, "can't read %s", name);
        return NULL;
    }
    fn = JS_Eval(ctx, src, len, name, JS_EVAL_TYPE_MODULE | JS_EVAL_FLAG_COMPILE_ONLY);
    free(src);
    if (JS_IsException(fn)) return NULL;
    JSModuleDef* m = (JSModuleDef*)JS_VALUE_GET_PTR(fn);
    JS_FreeValue(ctx, fn);
    return m;
}

/* console.log/info/debug/warn/error: the arguments joined by spaces, as one MOD_LOG line */
static JSValue console_write(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv, int level)
{
    char line[1024];
    size_t n = 0;
    int i;
    (void)this_val;
    for (i = 0; i < argc && n < sizeof line - 1; ++i) {
        size_t l;
        const char* s = JS_ToCStringLen(ctx, &l, argv[i]);
        if (!s) return JS_EXCEPTION;
        if (i && n < sizeof line - 1) line[n++] = ' ';
        if (l > sizeof line - 1 - n) l = sizeof line - 1 - n;
        memcpy(line + n, s, l);
        n += l;
        JS_FreeCString(ctx, s);
    }
    gtasamf_log(level, line, (uint32_t)n);
    return JS_UNDEFINED;
}

static JSValue js_console(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv, int magic)
{
    return console_write(ctx, this_val, argc, argv, magic);
}

static const JSCFunctionListEntry console_functions[] = {
    JS_CFUNC_MAGIC_DEF("log", 1, js_console, GTASAMF_LOG_INFO),
    JS_CFUNC_MAGIC_DEF("info", 1, js_console, GTASAMF_LOG_INFO),
    JS_CFUNC_MAGIC_DEF("debug", 1, js_console, GTASAMF_LOG_DEBUG),
    JS_CFUNC_MAGIC_DEF("warn", 1, js_console, GTASAMF_LOG_WARN),
    JS_CFUNC_MAGIC_DEF("error", 1, js_console, GTASAMF_LOG_ERROR),
};

/* Runs the queued jobs (promise reactions); a rejection that escapes faults the mod. */
static void run_jobs(void)
{
    JSContext* c;
    int r;
    while ((r = JS_ExecutePendingJob(g_rt, &c)) != 0)
        if (r < 0) fail_exception(c);
}

RT_EXPORT("gtasamf_rt_start") void gtasamf_rt_start(void)
{
    char entry[256];
    int32_t n, index;
    size_t len = 0;
    char* src;
    JSValue fn, result, global, console;
    JSModuleDef* m;

    g_rt = JS_NewRuntime();
    if (!g_rt) fail_with("the JavaScript runtime is out of memory");
    g_ctx = JS_NewContext(g_rt);
    if (!g_ctx) fail_with("the JavaScript runtime is out of memory");
    JS_SetModuleLoaderFunc(g_rt, normalize, load_module, NULL);

    global = JS_GetGlobalObject(g_ctx);
    console = JS_NewObject(g_ctx);
    JS_SetPropertyFunctionList(g_ctx, console, console_functions,
                               sizeof console_functions / sizeof console_functions[0]);
    JS_SetPropertyStr(g_ctx, global, "console", console);
    JS_FreeValue(g_ctx, global);

    n = rt_entry(entry, sizeof entry - 1);
    if (n <= 0 || n >= (int32_t)sizeof entry) fail_with("no entry script");
    entry[n] = 0;
    index = find_file(entry);
    if (index < 0) fail_with("the entry script isn't in the mod");
    src = read_script(index, &len);
    if (!src) fail_with("the entry script can't be read");
    fn = JS_Eval(g_ctx, src, len, entry, JS_EVAL_TYPE_MODULE | JS_EVAL_FLAG_COMPILE_ONLY);
    free(src);
    if (JS_IsException(fn)) fail_exception(g_ctx);
    m = (JSModuleDef*)JS_VALUE_GET_PTR(fn);
    result = JS_EvalFunction(g_ctx, fn); /* takes fn */
    if (JS_IsException(result)) fail_exception(g_ctx);
    run_jobs();
    if (JS_PromiseState(g_ctx, result) == JS_PROMISE_REJECTED) {
        JS_Throw(g_ctx, JS_PromiseResult(g_ctx, result));
        JS_FreeValue(g_ctx, result);
        fail_exception(g_ctx);
    }
    JS_FreeValue(g_ctx, result);
    g_ns = JS_GetModuleNamespace(g_ctx, m);
}

/* Calls the entry module's export `name` with the arguments, if it has one. */
static void dispatch(const char* name, int argc, JSValue* argv)
{
    JSValue f, r;
    int i;
    if (!g_ctx || JS_IsUndefined(g_ns)) return;
    f = JS_GetPropertyStr(g_ctx, g_ns, name);
    if (JS_IsFunction(g_ctx, f)) {
        r = JS_Call(g_ctx, f, JS_UNDEFINED, argc, argv);
        if (JS_IsException(r)) fail_exception(g_ctx);
        JS_FreeValue(g_ctx, r);
    }
    JS_FreeValue(g_ctx, f);
    for (i = 0; i < argc; ++i) JS_FreeValue(g_ctx, argv[i]);
    run_jobs();
}

RT_EXPORT("gtasamf_on_loaded") void on_loaded(int32_t api_minor)
{
    JSValue a = JS_NewInt32(g_ctx, api_minor);
    dispatch("on_loaded", 1, &a);
}

RT_EXPORT("gtasamf_on_game_start") void on_game_start(int32_t started_mid_game)
{
    JSValue a = JS_NewBool(g_ctx, started_mid_game != 0);
    dispatch("on_game_start", 1, &a);
}

RT_EXPORT("gtasamf_on_frame") void on_frame(float dt)
{
    JSValue a = JS_NewFloat64(g_ctx, dt);
    dispatch("on_frame", 1, &a);
}

RT_EXPORT("gtasamf_on_game_end") void on_game_end(void) { dispatch("on_game_end", 0, NULL); }

RT_EXPORT("gtasamf_on_debug_action") void on_debug_action(int32_t id)
{
    JSValue a = JS_NewInt32(g_ctx, id);
    dispatch("on_debug_action", 1, &a);
}

RT_EXPORT("gtasamf_on_unloading") void on_unloading(void) { dispatch("on_unloading", 0, NULL); }

RT_EXPORT("gtasamf_alloc") void* gtasamf_alloc(uint32_t len) { return malloc(len ? len : 1); }
