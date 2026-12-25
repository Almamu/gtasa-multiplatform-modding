/* GENERATED from api/host-interface.json by cmake/GenerateHostInterface.cmake. Do not edit. */
/* The native module "gtasamf" for JavaScript mods (spec 006, research R15): one function per host
 * function. Results are return values (objects for vectors and structures, an array when there
 * are several); an error throws GtasamfError with its code. */
#include "gtasamf_js_util.h"

static JSValue j_api_version(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t r = gtasamf_api_version();
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_capability(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t id;
    if (JS_ToInt32(ctx, &id, argv[0])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_capability(id);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_log(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t level;
    if (JS_ToInt32(ctx, &level, argv[0])) return gj_fail(ctx, &A);
    size_t text_n;
    const char* text = gj_str(ctx, &A, argv[1], &text_n);
    if (!text) return gj_fail(ctx, &A);
    int32_t r = gtasamf_log(level, text, (uint32_t)text_n);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_game_time_ms(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int64_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_game_time_ms(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt64(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_frame_counter(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_frame_counter(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_game_running(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t r = gtasamf_game_running();
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_player_position(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    gtasamf_vec3 out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_position(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = gj_new_vec3(ctx, &out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_player_health(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    float out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_health(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewFloat64(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_player_armour(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    float out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_armour(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewFloat64(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_player_money(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_money(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_player_wanted_level(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_player_wanted_level(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_player_in_vehicle(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t out_model;
    memset(&out_model, 0, sizeof out_model);
    int32_t r = gtasamf_player_in_vehicle(&out_model);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out_model);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_script_global_i32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t index;
    if (JS_ToInt32(ctx, &index, argv[0])) return gj_fail(ctx, &A);
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_script_global_i32(index, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_script_global_f32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t index;
    if (JS_ToInt32(ctx, &index, argv[0])) return gj_fail(ctx, &A);
    float out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_script_global_f32(index, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewFloat64(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_stat_get(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t id;
    if (JS_ToInt32(ctx, &id, argv[0])) return gj_fail(ctx, &A);
    float out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_stat_get(id, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewFloat64(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_zone_count(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_zone_count(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_zone_get(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t zone;
    if (JS_ToInt32(ctx, &zone, argv[0])) return gj_fail(ctx, &A);
    gtasamf_zone_info out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_zone_get(zone, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = gj_new_zone_info(ctx, &out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_gangs_set_fightable(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t gang;
    if (JS_ToInt32(ctx, &gang, argv[0])) return gj_fail(ctx, &A);
    int32_t on;
    if (JS_ToInt32(ctx, &on, argv[1])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_gangs_set_fightable(gang, on);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_gangs_set_defensive_wars_anywhere(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t on;
    if (JS_ToInt32(ctx, &on, argv[0])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_gangs_set_defensive_wars_anywhere(on);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_gangs_set_zone_colour_mode(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t mode;
    if (JS_ToInt32(ctx, &mode, argv[0])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_gangs_set_zone_colour_mode(mode);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_collectible_count(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t kind;
    if (JS_ToInt32(ctx, &kind, argv[0])) return gj_fail(ctx, &A);
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_collectible_count(kind, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_collectible_get(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t kind;
    if (JS_ToInt32(ctx, &kind, argv[0])) return gj_fail(ctx, &A);
    int32_t index;
    if (JS_ToInt32(ctx, &index, argv[1])) return gj_fail(ctx, &A);
    gtasamf_collectible out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_collectible_get(kind, index, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = gj_new_collectible(ctx, &out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_blip_add(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    gtasamf_vec3 position;
    if (gj_vec3(ctx, argv[0], &position)) return gj_fail(ctx, &A);
    int32_t icon;
    if (JS_ToInt32(ctx, &icon, argv[1])) return gj_fail(ctx, &A);
    int32_t colour_rgba;
    if (JS_ToInt32(ctx, &colour_rgba, argv[2])) return gj_fail(ctx, &A);
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_blip_add(&position, icon, colour_rgba, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_blip_move(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t blip;
    if (JS_ToInt32(ctx, &blip, argv[0])) return gj_fail(ctx, &A);
    gtasamf_vec3 position;
    if (gj_vec3(ctx, argv[1], &position)) return gj_fail(ctx, &A);
    int32_t r = gtasamf_blip_move(blip, &position);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_blip_set_always_visible(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t blip;
    if (JS_ToInt32(ctx, &blip, argv[0])) return gj_fail(ctx, &A);
    int32_t on;
    if (JS_ToInt32(ctx, &on, argv[1])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_blip_set_always_visible(blip, on);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_blip_remove(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t blip;
    if (JS_ToInt32(ctx, &blip, argv[0])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_blip_remove(blip);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_notify(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t text_n;
    const char* text = gj_str(ctx, &A, argv[0], &text_n);
    if (!text) return gj_fail(ctx, &A);
    int32_t texture;
    if (JS_ToInt32(ctx, &texture, argv[1])) return gj_fail(ctx, &A);
    double seconds_d;
    if (JS_ToFloat64(ctx, &seconds_d, argv[2])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_notify(text, (uint32_t)text_n, texture, (float)seconds_d);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_help_message(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t text_n;
    const char* text = gj_str(ctx, &A, argv[0], &text_n);
    if (!text) return gj_fail(ctx, &A);
    int32_t r = gtasamf_help_message(text, (uint32_t)text_n);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_texture_load(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t path_n;
    const char* path = gj_str(ctx, &A, argv[0], &path_n);
    if (!path) return gj_fail(ctx, &A);
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_texture_load(path, (uint32_t)path_n, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_texture_free(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t texture;
    if (JS_ToInt32(ctx, &texture, argv[0])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_texture_free(texture);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_page_create(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t title_n;
    const char* title = gj_str(ctx, &A, argv[0], &title_n);
    if (!title) return gj_fail(ctx, &A);
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_page_create(title, (uint32_t)title_n, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_page_set_items(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t page;
    if (JS_ToInt32(ctx, &page, argv[0])) return gj_fail(ctx, &A);
    gtasamf_page_item items[64];
    int64_t items_n = gj_items(ctx, &A, argv[1], items, 64);
    if (items_n < 0) return gj_fail(ctx, &A);
    int32_t r = gtasamf_page_set_items(page, items, (uint32_t)items_n);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_setting_get_i32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    int32_t default_value;
    if (JS_ToInt32(ctx, &default_value, argv[1])) return gj_fail(ctx, &A);
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_setting_get_i32(name, (uint32_t)name_n, default_value, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_setting_set_i32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    int32_t value;
    if (JS_ToInt32(ctx, &value, argv[1])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_setting_set_i32(name, (uint32_t)name_n, value);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_setting_get_f32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    double default_value_d;
    if (JS_ToFloat64(ctx, &default_value_d, argv[1])) return gj_fail(ctx, &A);
    float out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_setting_get_f32(name, (uint32_t)name_n, (float)default_value_d, &out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewFloat64(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_setting_set_f32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    double value_d;
    if (JS_ToFloat64(ctx, &value_d, argv[1])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_setting_set_f32(name, (uint32_t)name_n, (float)value_d);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_setting_get_str(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    size_t default_value_n;
    const char* default_value = gj_str(ctx, &A, argv[1], &default_value_n);
    if (!default_value) return gj_fail(ctx, &A);
    int32_t out_cap = 1024;
    char* out = (char*)gj_buffer(&A, (size_t)out_cap);
    if (!out) return gj_fail(ctx, &A);
    int32_t out_len;
    memset(&out_len, 0, sizeof out_len);
    int32_t r = gtasamf_setting_get_str(name, (uint32_t)name_n, default_value, (uint32_t)default_value_n, out, (uint32_t)out_cap, &out_len);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewStringLen(ctx, out, (size_t)(out_len < 0 ? 0 : out_len > out_cap ? out_cap : out_len));
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_setting_set_str(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    size_t value_n;
    const char* value = gj_str(ctx, &A, argv[1], &value_n);
    if (!value) return gj_fail(ctx, &A);
    int32_t r = gtasamf_setting_set_str(name, (uint32_t)name_n, value, (uint32_t)value_n);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_data_size(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t out;
    memset(&out, 0, sizeof out);
    int32_t r = gtasamf_data_size(&out);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewInt32(ctx, out);
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_data_read(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    int32_t buffer_cap = 0;
    gtasamf_data_size(&buffer_cap);
    char* buffer = (char*)gj_buffer(&A, (size_t)buffer_cap);
    if (!buffer) return gj_fail(ctx, &A);
    int32_t out_read;
    memset(&out_read, 0, sizeof out_read);
    int32_t r = gtasamf_data_read(buffer, (uint32_t)buffer_cap, &out_read);
    if (r < 0) {
        gj_release(ctx, &A);
        return gj_throw(ctx, r);
    }
    JSValue ret = JS_NewStringLen(ctx, buffer, (size_t)(out_read < 0 ? 0 : out_read > buffer_cap ? buffer_cap : out_read));
    gj_release(ctx, &A);
    return ret;
}

static JSValue j_data_write(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t data_n;
    const char* data = gj_str(ctx, &A, argv[0], &data_n);
    if (!data) return gj_fail(ctx, &A);
    int32_t r = gtasamf_data_write(data, (uint32_t)data_n);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static JSValue j_debug_i32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    JSValue cell;
    void* variable = gj_new_cell(ctx, "var_i32", argv[1], 0, &cell);
    if (!variable) return gj_fail(ctx, &A);
    int32_t min;
    if (JS_ToInt32(ctx, &min, argv[2])) return gj_fail(ctx, &A);
    int32_t max;
    if (JS_ToInt32(ctx, &max, argv[3])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_debug_i32(name, (uint32_t)name_n, variable, min, max);
    gj_release(ctx, &A);
    if (r < 0) {
        JS_FreeValue(ctx, cell);
        return gj_throw(ctx, r);
    }
    return cell;
}

static JSValue j_debug_f32(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    JSValue cell;
    void* variable = gj_new_cell(ctx, "var_f32", argv[1], 0, &cell);
    if (!variable) return gj_fail(ctx, &A);
    double min_d;
    if (JS_ToFloat64(ctx, &min_d, argv[2])) return gj_fail(ctx, &A);
    double max_d;
    if (JS_ToFloat64(ctx, &max_d, argv[3])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_debug_f32(name, (uint32_t)name_n, variable, (float)min_d, (float)max_d);
    gj_release(ctx, &A);
    if (r < 0) {
        JS_FreeValue(ctx, cell);
        return gj_throw(ctx, r);
    }
    return cell;
}

static JSValue j_debug_bool(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    JSValue cell;
    void* variable = gj_new_cell(ctx, "var_bool", argv[1], 0, &cell);
    if (!variable) return gj_fail(ctx, &A);
    int32_t r = gtasamf_debug_bool(name, (uint32_t)name_n, variable);
    gj_release(ctx, &A);
    if (r < 0) {
        JS_FreeValue(ctx, cell);
        return gj_throw(ctx, r);
    }
    return cell;
}

static JSValue j_debug_text(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    int32_t buffer_cap;
    if (JS_ToInt32(ctx, &buffer_cap, argv[1])) return gj_fail(ctx, &A);
    JSValue cell;
    void* buffer = gj_new_cell(ctx, "var_text", argv[2], (uint32_t)buffer_cap, &cell);
    if (!buffer) return gj_fail(ctx, &A);
    int32_t r = gtasamf_debug_text(name, (uint32_t)name_n, buffer, (uint32_t)buffer_cap);
    gj_release(ctx, &A);
    if (r < 0) {
        JS_FreeValue(ctx, cell);
        return gj_throw(ctx, r);
    }
    return cell;
}

static JSValue j_debug_action(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv)
{
    gj_args A;
    memset(&A, 0, sizeof A);
    (void)this_val;
    (void)argc;
    (void)argv;
    size_t name_n;
    const char* name = gj_str(ctx, &A, argv[0], &name_n);
    if (!name) return gj_fail(ctx, &A);
    int32_t id;
    if (JS_ToInt32(ctx, &id, argv[1])) return gj_fail(ctx, &A);
    int32_t r = gtasamf_debug_action(name, (uint32_t)name_n, id);
    gj_release(ctx, &A);
    if (r < 0) return gj_throw(ctx, r);
    return JS_NewInt32(ctx, r);
}

static const JSCFunctionListEntry gtasamf_functions[] = {
    JS_CFUNC_DEF("api_version", 0, j_api_version),
    JS_CFUNC_DEF("capability", 1, j_capability),
    JS_CFUNC_DEF("log", 2, j_log),
    JS_CFUNC_DEF("game_time_ms", 0, j_game_time_ms),
    JS_CFUNC_DEF("frame_counter", 0, j_frame_counter),
    JS_CFUNC_DEF("game_running", 0, j_game_running),
    JS_CFUNC_DEF("player_position", 0, j_player_position),
    JS_CFUNC_DEF("player_health", 0, j_player_health),
    JS_CFUNC_DEF("player_armour", 0, j_player_armour),
    JS_CFUNC_DEF("player_money", 0, j_player_money),
    JS_CFUNC_DEF("player_wanted_level", 0, j_player_wanted_level),
    JS_CFUNC_DEF("player_in_vehicle", 0, j_player_in_vehicle),
    JS_CFUNC_DEF("script_global_i32", 1, j_script_global_i32),
    JS_CFUNC_DEF("script_global_f32", 1, j_script_global_f32),
    JS_CFUNC_DEF("stat_get", 1, j_stat_get),
    JS_CFUNC_DEF("zone_count", 0, j_zone_count),
    JS_CFUNC_DEF("zone_get", 1, j_zone_get),
    JS_CFUNC_DEF("gangs_set_fightable", 2, j_gangs_set_fightable),
    JS_CFUNC_DEF("gangs_set_defensive_wars_anywhere", 1, j_gangs_set_defensive_wars_anywhere),
    JS_CFUNC_DEF("gangs_set_zone_colour_mode", 1, j_gangs_set_zone_colour_mode),
    JS_CFUNC_DEF("collectible_count", 1, j_collectible_count),
    JS_CFUNC_DEF("collectible_get", 2, j_collectible_get),
    JS_CFUNC_DEF("blip_add", 3, j_blip_add),
    JS_CFUNC_DEF("blip_move", 2, j_blip_move),
    JS_CFUNC_DEF("blip_set_always_visible", 2, j_blip_set_always_visible),
    JS_CFUNC_DEF("blip_remove", 1, j_blip_remove),
    JS_CFUNC_DEF("notify", 3, j_notify),
    JS_CFUNC_DEF("help_message", 1, j_help_message),
    JS_CFUNC_DEF("texture_load", 1, j_texture_load),
    JS_CFUNC_DEF("texture_free", 1, j_texture_free),
    JS_CFUNC_DEF("page_create", 1, j_page_create),
    JS_CFUNC_DEF("page_set_items", 2, j_page_set_items),
    JS_CFUNC_DEF("setting_get_i32", 2, j_setting_get_i32),
    JS_CFUNC_DEF("setting_set_i32", 2, j_setting_set_i32),
    JS_CFUNC_DEF("setting_get_f32", 2, j_setting_get_f32),
    JS_CFUNC_DEF("setting_set_f32", 2, j_setting_set_f32),
    JS_CFUNC_DEF("setting_get_str", 2, j_setting_get_str),
    JS_CFUNC_DEF("setting_set_str", 2, j_setting_set_str),
    JS_CFUNC_DEF("data_size", 0, j_data_size),
    JS_CFUNC_DEF("data_read", 0, j_data_read),
    JS_CFUNC_DEF("data_write", 1, j_data_write),
    JS_CFUNC_DEF("debug_i32", 4, j_debug_i32),
    JS_CFUNC_DEF("debug_f32", 4, j_debug_f32),
    JS_CFUNC_DEF("debug_bool", 2, j_debug_bool),
    JS_CFUNC_DEF("debug_text", 3, j_debug_text),
    JS_CFUNC_DEF("debug_action", 2, j_debug_action),
    JS_PROP_INT32_DEF("OK", 0, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("W_OVERRIDDEN", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("E_PHASE", -1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("E_HANDLE", -2, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("E_ARG", -3, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("E_LIMIT", -4, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("E_UNAVAILABLE", -5, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("E_NOT_FOUND", -6, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("E_IO", -7, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("LOG_DEBUG", 0, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("LOG_INFO", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("LOG_WARN", 2, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("LOG_ERROR", 3, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("CAP_PLAYER", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("CAP_SCRIPT_VARS", 2, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("CAP_STATS", 3, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("CAP_GANGS", 4, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("CAP_COLLECTIBLES", 5, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("CAP_BLIPS", 6, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("CAP_NOTIFY", 7, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_BALLAS", 0, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_GROVE", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_VAGOS", 2, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_RIFA", 3, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_DA_NANG", 4, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_MAFIA", 5, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_TRIADS", 6, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_AZTECAS", 7, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_UNUSED_1", 8, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("GANG_UNUSED_2", 9, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("ZONE_COLOUR_OWNER", 0, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("ZONE_COLOUR_DENSITY_BLEND", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("COLLECTIBLE_TAG", 0, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("COLLECTIBLE_SNAPSHOT", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("COLLECTIBLE_HORSESHOE", 2, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("COLLECTIBLE_OYSTER", 3, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("COLLECTIBLE_UNIQUE_JUMP", 4, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("BLIP_MARKER", 0, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("BLIP_TAG", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("BLIP_CAMERA", 2, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("BLIP_HORSESHOE", 3, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("BLIP_OYSTER", 4, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("BLIP_JUMP", 5, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("ITEM_TEXT", 0, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("ITEM_ICON_TEXT", 1, JS_PROP_ENUMERABLE),
    JS_PROP_INT32_DEF("ITEM_SEPARATOR", 2, JS_PROP_ENUMERABLE),
    JS_PROP_STRING_DEF("API_VERSION", "1.0", JS_PROP_ENUMERABLE),
};

static int gtasamf_module_init(JSContext* ctx, JSModuleDef* m)
{
    if (gj_init_classes(ctx, m)) return -1;
    return JS_SetModuleExportList(ctx, m, gtasamf_functions, sizeof gtasamf_functions / sizeof gtasamf_functions[0]);
}

JSModuleDef* gtasamf_js_module(JSContext* ctx)
{
    JSModuleDef* m = JS_NewCModule(ctx, "gtasamf", gtasamf_module_init);
    if (!m) return NULL;
    JS_AddModuleExportList(ctx, m, gtasamf_functions, sizeof gtasamf_functions / sizeof gtasamf_functions[0]);
    gj_add_class_exports(ctx, m);
    return m;
}
