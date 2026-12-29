/* Helpers for the generated JavaScript binding (gtasamf_js.c) of gtasamf's JavaScript runtime
 * (spec 006, research R14/R15): argument bookkeeping (strings and buffers freed on every path),
 * GtasamfError, structures to and from objects, and the cells that hold debug-menu variables in
 * the module's memory (malloc'd, never moved, kept until the instance goes). */
#ifndef GTASAMF_JS_UTIL_H
#define GTASAMF_JS_UTIL_H

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "gtasamf/mod/gtasamf.h"
#include "quickjs.h"

typedef struct gj_args {
    const char* strs[72]; /* the arguments' C strings (page items: up to 64 texts) */
    int nstr;
    void* bufs[2];
    int nbuf;
} gj_args;

static void gj_release(JSContext* ctx, gj_args* a)
{
    int i;
    for (i = 0; i < a->nstr; ++i) JS_FreeCString(ctx, a->strs[i]);
    for (i = 0; i < a->nbuf; ++i) free(a->bufs[i]);
    a->nstr = a->nbuf = 0;
}

static JSValue gj_fail(JSContext* ctx, gj_args* a)
{
    gj_release(ctx, a);
    return JS_EXCEPTION;
}

static const char* gj_str(JSContext* ctx, gj_args* a, JSValueConst v, size_t* n)
{
    const char* s;
    if (a->nstr >= (int)(sizeof a->strs / sizeof a->strs[0])) {
        JS_ThrowRangeError(ctx, "too many strings");
        return NULL;
    }
    s = JS_ToCStringLen(ctx, n, v);
    if (s) a->strs[a->nstr++] = s;
    return s;
}

static void* gj_buffer(gj_args* a, size_t n)
{
    void* p = malloc(n ? n : 1);
    if (p) a->bufs[a->nbuf++] = p;
    return p;
}

/* --- GtasamfError --- */

static JSValue g_error_class = JS_UNDEFINED;

static JSValue gj_throw(JSContext* ctx, int32_t code)
{
    JSValue arg = JS_NewInt32(ctx, code);
    JSValue e = JS_CallConstructor(ctx, g_error_class, 1, &arg);
    if (JS_IsException(e)) return e;
    return JS_Throw(ctx, e);
}

/* --- structures --- */

static int gj_number_field(JSContext* ctx, JSValueConst obj, const char* key, uint32_t alt, float* out)
{
    double d;
    JSValue v = JS_GetPropertyStr(ctx, obj, key);
    if (JS_IsUndefined(v)) v = JS_GetPropertyUint32(ctx, obj, alt);
    if (JS_ToFloat64(ctx, &d, v)) {
        JS_FreeValue(ctx, v);
        return -1;
    }
    JS_FreeValue(ctx, v);
    *out = (float)d;
    return 0;
}

/* {x, y, z} or [x, y, z] */
static int gj_vec3(JSContext* ctx, JSValueConst v, gtasamf_vec3* out)
{
    if (!JS_IsObject(v)) {
        JS_ThrowTypeError(ctx, "expected {x, y, z}");
        return -1;
    }
    if (gj_number_field(ctx, v, "x", 0, &out->x) || gj_number_field(ctx, v, "y", 1, &out->y) ||
        gj_number_field(ctx, v, "z", 2, &out->z))
        return -1;
    return 0;
}

/* an array of {kind, texture, text}; returns the count or -1 */
static int64_t gj_items(JSContext* ctx, gj_args* a, JSValueConst arr, gtasamf_page_item* items, int64_t max)
{
    int64_t n, i;
    if (JS_GetLength(ctx, arr, &n)) return -1;
    if (n < 0 || n > max) {
        JS_ThrowRangeError(ctx, "too many items");
        return -1;
    }
    for (i = 0; i < n; ++i) {
        JSValue it = JS_GetPropertyUint32(ctx, arr, (uint32_t)i);
        JSValue kind = JS_GetPropertyStr(ctx, it, "kind");
        JSValue tex = JS_GetPropertyStr(ctx, it, "texture");
        JSValue text = JS_GetPropertyStr(ctx, it, "text");
        int32_t k = GTASAMF_ITEM_TEXT, t = 0;
        size_t len = 0;
        const char* s = NULL;
        int bad = (!JS_IsUndefined(kind) && JS_ToInt32(ctx, &k, kind)) || (!JS_IsUndefined(tex) && JS_ToInt32(ctx, &t, tex));
        if (!bad && !JS_IsUndefined(text)) bad = (s = gj_str(ctx, a, text, &len)) == NULL;
        JS_FreeValue(ctx, kind);
        JS_FreeValue(ctx, tex);
        JS_FreeValue(ctx, text);
        JS_FreeValue(ctx, it);
        if (bad) return -1;
        items[i].kind = k;
        items[i].texture = t;
        items[i].text = (int32_t)(uintptr_t)s;
        items[i].text_len = (int32_t)len;
    }
    return n;
}

static JSValue gj_new_vec3(JSContext* ctx, const gtasamf_vec3* v)
{
    JSValue o = JS_NewObject(ctx);
    JS_SetPropertyStr(ctx, o, "x", JS_NewFloat64(ctx, v->x));
    JS_SetPropertyStr(ctx, o, "y", JS_NewFloat64(ctx, v->y));
    JS_SetPropertyStr(ctx, o, "z", JS_NewFloat64(ctx, v->z));
    return o;
}

static JSValue gj_new_zone_info(JSContext* ctx, const gtasamf_zone_info* z)
{
    uint32_t i;
    JSValue o = JS_NewObject(ctx), d = JS_NewArray(ctx);
    JS_SetPropertyStr(ctx, o, "centre_x", JS_NewFloat64(ctx, z->centre_x));
    JS_SetPropertyStr(ctx, o, "centre_y", JS_NewFloat64(ctx, z->centre_y));
    JS_SetPropertyStr(ctx, o, "owner", JS_NewInt32(ctx, z->owner));
    for (i = 0; i < 10; ++i) JS_SetPropertyUint32(ctx, d, i, JS_NewInt32(ctx, z->densities[i])); /* by gang */
    JS_SetPropertyStr(ctx, o, "densities", d);
    return o;
}

static JSValue gj_new_collectible(JSContext* ctx, const gtasamf_collectible* c)
{
    JSValue o = JS_NewObject(ctx);
    JS_SetPropertyStr(ctx, o, "position", gj_new_vec3(ctx, &c->position));
    JS_SetPropertyStr(ctx, o, "collected", JS_NewBool(ctx, c->collected != 0));
    return o;
}

/* --- cells: debug-menu variables --- */

typedef struct gj_cell {
    int kind; /* 0 i32, 1 f32, 2 bool, 3 text */
    uint32_t capacity;
    union {
        int32_t i;
        float f;
        char text[1];
    } v;
} gj_cell;

static JSClassID g_cell_class;

static JSValue gj_cell_get(JSContext* ctx, JSValueConst this_val)
{
    gj_cell* c = (gj_cell*)JS_GetOpaque2(ctx, this_val, g_cell_class);
    if (!c) return JS_EXCEPTION;
    switch (c->kind) {
    case 0: return JS_NewInt32(ctx, c->v.i);
    case 1: return JS_NewFloat64(ctx, c->v.f);
    case 2: return JS_NewBool(ctx, c->v.i != 0);
    default: return JS_NewStringLen(ctx, c->v.text, strnlen(c->v.text, c->capacity));
    }
}

static void gj_cell_store(JSContext* ctx, gj_cell* c, JSValueConst v)
{
    double d;
    switch (c->kind) {
    case 0:
        JS_ToInt32(ctx, &c->v.i, v);
        break;
    case 1:
        if (!JS_ToFloat64(ctx, &d, v)) c->v.f = (float)d;
        break;
    case 2:
        c->v.i = JS_ToBool(ctx, v) > 0;
        break;
    default: {
        size_t n;
        const char* s = JS_ToCStringLen(ctx, &n, v);
        if (!s) break;
        if (c->capacity) {
            if (n >= c->capacity) n = c->capacity - 1;
            memcpy(c->v.text, s, n);
            c->v.text[n] = 0;
        }
        JS_FreeCString(ctx, s);
    }
    }
}

static JSValue gj_cell_set(JSContext* ctx, JSValueConst this_val, JSValueConst v)
{
    gj_cell* c = (gj_cell*)JS_GetOpaque2(ctx, this_val, g_cell_class);
    if (!c) return JS_EXCEPTION;
    gj_cell_store(ctx, c, v);
    return JS_UNDEFINED;
}

static const JSCFunctionListEntry gj_cell_proto[] = {
    JS_CGETSET_DEF("value", gj_cell_get, gj_cell_set),
};

/* The memory is never freed: the host may read it until the mod unloads, and the instance goes then. */
static void* gj_new_cell(JSContext* ctx, const char* kind, JSValueConst init, uint32_t capacity, JSValue* out)
{
    int k = kind[4] == 'i' ? 0 : kind[4] == 'f' ? 1 : kind[4] == 'b' ? 2 : 3;
    size_t size = offsetof(gj_cell, v) + (k == 3 ? (capacity ? capacity : 1) : 4);
    gj_cell* c = (gj_cell*)calloc(1, size);
    JSValue obj;
    if (!c) {
        JS_ThrowOutOfMemory(ctx);
        return NULL;
    }
    c->kind = k;
    c->capacity = capacity;
    if (!JS_IsUndefined(init)) gj_cell_store(ctx, c, init);
    obj = JS_NewObjectClass(ctx, (int)g_cell_class);
    if (JS_IsException(obj)) return NULL;
    JS_SetOpaque(obj, c);
    *out = obj;
    return &c->v;
}

JSValue gj_make_game(JSContext* ctx); /* gtasamf_js_game.c */

static int gj_init_classes(JSContext* ctx, JSModuleDef* m)
{
    static const char kError[] =
        "(class GtasamfError extends Error { constructor(code) { super('gtasamf error ' + code); "
        "this.name = 'GtasamfError'; this.code = code; } })";
    JSClassDef def;
    JSValue proto;
    memset(&def, 0, sizeof def);
    def.class_name = "GtasamfCell";
    JS_NewClassID(JS_GetRuntime(ctx), &g_cell_class);
    if (JS_NewClass(JS_GetRuntime(ctx), g_cell_class, &def) < 0) return -1;
    proto = JS_NewObject(ctx);
    JS_SetPropertyFunctionList(ctx, proto, gj_cell_proto, 1);
    JS_SetClassProto(ctx, g_cell_class, proto);

    g_error_class = JS_Eval(ctx, kError, sizeof kError - 1, "<gtasamf>", JS_EVAL_TYPE_GLOBAL);
    if (JS_IsException(g_error_class)) return -1;
    if (JS_SetModuleExport(ctx, m, "GtasamfError", JS_DupValue(ctx, g_error_class))) return -1;
    {
        JSValue game = gj_make_game(ctx); /* spec 007: import { game } from "gtasamf" */
        if (JS_IsException(game)) return -1;
        return JS_SetModuleExport(ctx, m, "game", game);
    }
}

static void gj_add_class_exports(JSContext* ctx, JSModuleDef* m)
{
    JS_AddModuleExport(ctx, m, "GtasamfError");
    JS_AddModuleExport(ctx, m, "game");
}

#endif
