/* `game` for JavaScript mods (spec 007, contracts/bindings.md): import { game } from "gtasamf";
 * game.<set>.<entry> is the game's value. Nothing is stored in the runtime: a set's object is made
 * the first time a script reads it, and an entry is asked of the core (gtasamf_rt.game_value) the
 * first time it's read and kept, so a script pays only for the names it uses. A missing set or
 * entry is undefined. game.list(set) and game.name(set, value) list a set and name a value. The
 * objects are read-only: writing to them throws in a module (strict) and changes nothing. */
#include <stdint.h>
#include <string.h>

#include "quickjs.h"

#define RT_IMPORT(n) __attribute__((import_module("gtasamf_rt"), import_name(n)))

RT_IMPORT("game_value")
int32_t rt_game_value(const char* set, uint32_t set_len, const char* name, uint32_t name_len, int32_t* out_value);
RT_IMPORT("game_entry")
int32_t rt_game_entry(const char* set, uint32_t set_len, int32_t index, char* name, uint32_t cap, int32_t* out_len,
                      int32_t* out_value);
RT_IMPORT("game_name")
int32_t rt_game_name(const char* set, uint32_t set_len, int32_t value, char* name, uint32_t cap, int32_t* out_len);

#define GG_NAME_CAP 128 /* longer than any entry */

/* value(set, name): the value, or undefined (an empty name: the set's entry count) */
static JSValue gg_value(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    size_t set_len, name_len;
    const char *set, *name;
    int32_t value = 0, r;
    (void)this_val;
    if (argc < 2) return JS_UNDEFINED;
    set = JS_ToCStringLen(ctx, &set_len, argv[0]);
    if (!set) return JS_EXCEPTION;
    name = JS_ToCStringLen(ctx, &name_len, argv[1]);
    if (!name) {
        JS_FreeCString(ctx, set);
        return JS_EXCEPTION;
    }
    r = rt_game_value(set, (uint32_t)set_len, name, (uint32_t)name_len, &value);
    JS_FreeCString(ctx, set);
    JS_FreeCString(ctx, name);
    return r == 0 ? JS_NewInt32(ctx, value) : JS_UNDEFINED;
}

/* entry(set, index): { name, value }, or undefined */
static JSValue gg_entry(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    size_t set_len;
    const char* set;
    int32_t index = 0, name_len = 0, value = 0, r;
    char buf[GG_NAME_CAP];
    JSValue o;
    (void)this_val;
    if (argc < 2 || JS_ToInt32(ctx, &index, argv[1])) return JS_UNDEFINED;
    set = JS_ToCStringLen(ctx, &set_len, argv[0]);
    if (!set) return JS_EXCEPTION;
    r = rt_game_entry(set, (uint32_t)set_len, index, buf, sizeof buf, &name_len, &value);
    JS_FreeCString(ctx, set);
    if (r != 0) return JS_UNDEFINED;
    o = JS_NewObject(ctx);
    JS_SetPropertyStr(ctx, o, "name", JS_NewStringLen(ctx, buf, (size_t)(name_len < GG_NAME_CAP ? name_len : GG_NAME_CAP)));
    JS_SetPropertyStr(ctx, o, "value", JS_NewInt32(ctx, value));
    return o;
}

/* name(set, value): the first name the set gives the value, or undefined */
static JSValue gg_name(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    size_t set_len;
    const char* set;
    int32_t value = 0, name_len = 0, r;
    double d;
    char buf[GG_NAME_CAP];
    (void)this_val;
    if (argc < 2 || JS_ToFloat64(ctx, &d, argv[1]) || d != (double)(int32_t)d) return JS_UNDEFINED;
    value = (int32_t)d;
    set = JS_ToCStringLen(ctx, &set_len, argv[0]);
    if (!set) return JS_EXCEPTION;
    r = rt_game_name(set, (uint32_t)set_len, value, buf, sizeof buf, &name_len);
    JS_FreeCString(ctx, set);
    if (r != 0) return JS_UNDEFINED;
    return JS_NewStringLen(ctx, buf, (size_t)(name_len < GG_NAME_CAP ? name_len : GG_NAME_CAP));
}

/* The objects, from the three natives. A set's Proxy keeps what it was asked in its target. */
static const char kGameFactory[] =
    "(function (value, entry, name) {\n"
    "  'use strict';\n"
    "  const readOnly = { set() { return false; }, defineProperty() { return false; },\n"
    "                     deleteProperty() { return false; } };\n"
    "  const sets = Object.create(null);\n"
    "  function list(set) {\n"
    "    set = String(set);\n"
    "    const n = value(set, '');\n"
    "    if (n === undefined) return undefined;\n"
    "    const out = [];\n"
    "    for (let i = 0; i < n; i++) { const e = entry(set, i); if (e === undefined) break; out.push(e); }\n"
    "    return out;\n"
    "  }\n"
    "  function nameOf(set, v) { return name(String(set), v); }\n"
    "  function makeSet(set) {\n"
    "    const known = Object.create(null);\n"
    "    return new Proxy(known, Object.assign({ get(t, e) {\n"
    "      if (typeof e !== 'string') return undefined;\n"
    "      if (e in t) return t[e];\n"
    "      const v = value(set, e);\n"
    "      if (v !== undefined) Reflect.defineProperty(t, e, { value: v, enumerable: true });\n"
    "      return v;\n"
    "    } }, readOnly));\n"
    "  }\n"
    "  return new Proxy(Object.create(null), Object.assign({ get(t, set) {\n"
    "    if (typeof set !== 'string') return undefined;\n"
    "    if (set === 'list') return list;\n"
    "    if (set === 'name') return nameOf;\n"
    "    if (set in sets) return sets[set];\n"
    "    if (set === '' || value(set, '') === undefined) return undefined;\n"
    "    return (sets[set] = makeSet(set));\n"
    "  } }, readOnly));\n"
    "})";

/* The `game` object, or an exception. */
JSValue gj_make_game(JSContext* ctx)
{
    JSValue factory, args[3], game;
    factory = JS_Eval(ctx, kGameFactory, sizeof kGameFactory - 1, "<gtasamf.game>", JS_EVAL_TYPE_GLOBAL);
    if (JS_IsException(factory)) return factory;
    args[0] = JS_NewCFunction(ctx, gg_value, "value", 2);
    args[1] = JS_NewCFunction(ctx, gg_entry, "entry", 2);
    args[2] = JS_NewCFunction(ctx, gg_name, "name", 2);
    game = JS_Call(ctx, factory, JS_UNDEFINED, 3, args);
    JS_FreeValue(ctx, args[0]);
    JS_FreeValue(ctx, args[1]);
    JS_FreeValue(ctx, args[2]);
    JS_FreeValue(ctx, factory);
    return game;
}
