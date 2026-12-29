/* The conformance checks of spec 006 (task T023, constitution VI): every v1 host function in the
 * phases it allows (and once in a phase it doesn't), and every event. Each check logs
 * "PASS <name>" or "FAIL <name> ..."; on_unloading ends with "DONE pass=<n> fail=<n>".
 * Written as C that also compiles as C++: conformance-c and conformance-cpp both include it, after
 * defining CONFORMANCE_LANG ("c" or "cpp"). The events themselves are defined by each mod and call
 * the conformance_on_* functions below. */
#ifndef GTASAMF_CONFORMANCE_CHECKS_H
#define GTASAMF_CONFORMANCE_CHECKS_H

#include <gtasamf/mod/gtasamf.h>
#include <gtasamf/mod/game.h>
#include <gtasamf/mod/game_models.h>

#include "gtasamf_rt.h"
#include "known_state.h"

#define S(lit) lit, (uint32_t)(sizeof(lit) - 1)

static int c_pass, c_fail, c_strict, c_frames;
static gtasamf_handle c_texture, c_page;
static int32_t c_dbg_i32 = 5, c_dbg_bool;
static float c_dbg_f32 = 0.5f;
static char c_dbg_text[32] = "hello";
static int c_game_starts, c_debug_actions;

static int c_event_pass; /* passes since the last summary */

/* A pass is only counted (the log allows 100 lines a second); a failure is logged in full. */
static void check(int ok, const char* name, int32_t got)
{
    if (ok) {
        ++c_pass;
        ++c_event_pass;
    } else {
        ++c_fail;
        gtasamf_logf(GTASAMF_LOG_ERROR, "FAIL %s (got %d)", name, got);
    }
}
/* One line per event: "PASS <event> checks=<n>". */
static void summary(const char* event)
{
    gtasamf_logf(GTASAMF_LOG_INFO, "PASS %s checks=%d", event, c_event_pass);
    c_event_pass = 0;
}

#define EXPECT(call, want, name)                                                                                       \
    do {                                                                                                               \
        int32_t r_ = (call);                                                                                           \
        check(r_ == (want), name, r_);                                                                                 \
    } while (0)

static int near_f(float a, float b) { return a - b < 0.001f && b - a < 0.001f; }

/* --- 007: the game's values (gtasamf/mod/game.h, game_models.h), compile-time constants --- */
static int c_streq(const char* a, const char* b)
{
    if (!a || !b) return a == b;
    while (*a && *a == *b) ++a, ++b;
    return *a == *b;
}
static void conformance_game_values(void)
{
    const char* n;
    /* one sample in each of a dozen sets, against the game's numbers */
    EXPECT(GTASAMF_GAME_WEAPON_TYPES_AK47, 30, "game.weapon_types.ak47");
    EXPECT(GTASAMF_GAME_WEAPON_TYPES_FLARE, 58, "game.weapon_types.flare");
    EXPECT(GTASAMF_GAME_PED_TYPES_GANG2, 8, "game.ped_types.gang2");
    EXPECT(GTASAMF_GAME_STATS_RESPECT_TOTAL, 64, "game.stats.respect_total");
    EXPECT(GTASAMF_GAME_RADAR_SPRITES_SPRAY, 63, "game.radar_sprites.spray");
    EXPECT(GTASAMF_GAME_VEHICLE_TYPES_BIKE, 9, "game.vehicle_types.bike");
    EXPECT(GTASAMF_GAME_WEATHER_TYPES_SUNNY_LA, 1, "game.weather_types.sunny_la");
    EXPECT(GTASAMF_GAME_PICKUP_TYPES_ON_STREET, 2, "game.pickup_types.on_street");
    EXPECT(GTASAMF_GAME_ANIMATIONS_BIKE_WALKBACK, 200, "game.animations.bike_walkback");
    EXPECT(GTASAMF_GAME_HANDLING_IDS_MANANA, 10, "game.handling_ids.manana");
    EXPECT(GTASAMF_GAME_SURFACE_TYPES_GRASS_MEDIUM_LUSH, 10, "game.surface_types.grass_medium_lush");
    EXPECT(GTASAMF_GAME_CAR_NODES_WHEEL_LF, 5, "game.car_nodes.wheel_lf");
    EXPECT(GTASAMF_GAME_CRIME_TYPES_SHOOT_COP, 5, "game.crime_types.shoot_cop");
    /* spellings: a leading digit, a reserved word */
    EXPECT(GTASAMF_GAME_HANDLING_FLAGS__1GEAR_BOOST, 1, "game.handling_flags._1gear_boost");
    EXPECT(GTASAMF_GAME_SURFACE_TYPES_DEFAULT_, 0, "game.surface_types.default_");
    EXPECT(GTASAMF_GAME_CAR_NODES_NULL_, 0, "game.car_nodes.null_");
    /* the models, in a header of their own */
    EXPECT(GTASAMF_GAME_MODELS_INFERNUS, 411, "game.models.infernus");
    EXPECT(GTASAMF_GAME_MODELS__711_C, 14668, "game.models._711_c");
    EXPECT(GTASAMF_GAME_MODELS__8ROAD2, 13626, "game.models._8road2");
    /* listing and naming */
    EXPECT(GTASAMF_GAME_SET_WEAPON_TYPES_COUNT, 59, "game.list.weapon_types.count");
    check(c_streq(gtasamf_game_set_weapon_types[0].name, "unarmed"), "game.list.weapon_types.first", 0);
    check(c_streq(gtasamf_game_set_weapon_types[58].name, "flare"), "game.list.weapon_types.last", 0);
    EXPECT(gtasamf_game_set_weapon_types[30].value, 30, "game.list.weapon_types.value");
    n = gtasamf_game_name(gtasamf_game_set_weapon_types, GTASAMF_GAME_SET_WEAPON_TYPES_COUNT, 30);
    check(c_streq(n, "ak47"), "game.name.weapon_types", 0);
    n = gtasamf_game_name(gtasamf_game_set_weapon_types, GTASAMF_GAME_SET_WEAPON_TYPES_COUNT, 12345);
    check(n == 0, "game.name.unknown", 0);
    /* an alias's value names the first entry: first_int_stat is people_killed_by_others's 120 */
    EXPECT(GTASAMF_GAME_STATS_FIRST_INT_STAT, 120, "game.stats.first_int_stat");
    n = gtasamf_game_name(gtasamf_game_set_stats, GTASAMF_GAME_SET_STATS_COUNT, 120);
    check(c_streq(n, "people_killed_by_others"), "game.name.alias", 0);
    EXPECT(GTASAMF_GAME_SET_MODELS_COUNT, 14832, "game.list.models.count");
#ifdef __cplusplus
    /* C++: the same values through the namespaces */
    EXPECT(gtasamf::game::weapon_types::ak47, 30, "game.cpp.weapon_types.ak47");
    EXPECT(gtasamf::game::stats::respect_total, 64, "game.cpp.stats.respect_total");
    EXPECT(gtasamf::game::models::infernus, 411, "game.cpp.models.infernus");
    EXPECT(gtasamf::game::models::_711_c, 14668, "game.cpp.models._711_c");
    EXPECT(gtasamf::game::surface_types::default_, 0, "game.cpp.surface_types.default_");
    EXPECT((int32_t)(sizeof gtasamf::game::sets::weapon_types / sizeof(gtasamf::game::entry)), 59,
           "game.cpp.sets.weapon_types");
    check(c_streq(gtasamf::game::name(gtasamf::game::sets::weapon_types, 30), "ak47"), "game.cpp.name", 0);
    check(gtasamf::game::name(gtasamf::game::sets::weapon_types, 12345) == nullptr, "game.cpp.name.unknown", 0);
#endif
}

/* --- loading --- */
static void conformance_on_loaded(int32_t api_minor)
{
    int32_t i = 0, len = 0, n = 0;
    float f = 0;
    int64_t t = 0;
    char buf[64];
    gtasamf_vec3 v;
    gtasamf_page_item items[3];
    gtasamf_handle h = 0;
    static const char kData[] = "saved-progress-123";
    char data[64];

    gtasamf_logf(GTASAMF_LOG_INFO, "conformance-%s on_loaded api_minor=%d", CONFORMANCE_LANG, api_minor);
    check(api_minor == GTASAMF_API_VERSION_MINOR, "on_loaded.api_minor", api_minor);
    gtasamf_setting_get_i32(S("conformance.strict"), 0, &i);
    c_strict = i;

    /* core */
    EXPECT(gtasamf_api_version(), (GTASAMF_API_VERSION_MAJOR << 16) | GTASAMF_API_VERSION_MINOR, "api_version");
    conformance_game_values();
    if (c_strict)
        for (i = GTASAMF_CAP_PLAYER; i <= GTASAMF_CAP_NOTIFY; ++i) EXPECT(gtasamf_capability(i), 1, "capability");
    else
        for (i = GTASAMF_CAP_PLAYER; i <= GTASAMF_CAP_NOTIFY; ++i) {
            n = gtasamf_capability(i);
            check(n == 0 || n == 1, "capability", n);
        }
    EXPECT(gtasamf_capability(99), 0, "capability.unknown");
    EXPECT(gtasamf_log(GTASAMF_LOG_DEBUG, S("a debug line")), GTASAMF_OK, "log");
    EXPECT(gtasamf_log(9, S("bad level")), GTASAMF_E_ARG, "log.bad_level");
    EXPECT(gtasamf_game_running(), 0, "game_running.loading");
    EXPECT(gtasamf_game_time_ms(&t), GTASAMF_E_PHASE, "game_time_ms.phase");
    EXPECT(gtasamf_frame_counter(&i), GTASAMF_E_PHASE, "frame_counter.phase");

    /* game-only groups refuse the loading phase */
    EXPECT(gtasamf_player_position(&v), GTASAMF_E_PHASE, "player_position.phase");
    EXPECT(gtasamf_script_global_i32(KS_GLOBAL_I32_INDEX, &i), GTASAMF_E_PHASE, "script_global_i32.phase");
    EXPECT(gtasamf_stat_get(KS_STAT_ID, &f), GTASAMF_E_PHASE, "stat_get.phase");
    EXPECT(gtasamf_zone_count(&n), GTASAMF_E_PHASE, "zone_count.phase");
    EXPECT(gtasamf_collectible_count(GTASAMF_COLLECTIBLE_TAG, &n), GTASAMF_E_PHASE, "collectible_count.phase");
    v.x = v.y = v.z = 0;
    EXPECT(gtasamf_blip_add(&v, GTASAMF_BLIP_MARKER, 0, &h), GTASAMF_E_PHASE, "blip_add.phase");
    EXPECT(gtasamf_notify(S("hi"), 0, 2.0f), GTASAMF_E_PHASE, "notify.phase");
    EXPECT(gtasamf_help_message(S("hi")), GTASAMF_E_PHASE, "help_message.phase");

    /* the gang policy (loading, menu, game) */
    if (c_strict) {
        EXPECT(gtasamf_gangs_set_fightable(GTASAMF_GANG_GROVE, 1), GTASAMF_OK, "gangs_set_fightable");
        EXPECT(gtasamf_gangs_set_defensive_wars_anywhere(1), GTASAMF_OK, "gangs_set_defensive_wars_anywhere");
        EXPECT(gtasamf_gangs_set_zone_colour_mode(GTASAMF_ZONE_COLOUR_DENSITY_BLEND), GTASAMF_OK,
               "gangs_set_zone_colour_mode");
    }
    EXPECT(gtasamf_gangs_set_fightable(42, 1), c_strict || gtasamf_capability(GTASAMF_CAP_GANGS) ? GTASAMF_E_ARG
                                                                                                 : GTASAMF_E_UNAVAILABLE,
           "gangs_set_fightable.bad_gang");
    EXPECT(gtasamf_gangs_set_zone_colour_mode(5), c_strict || gtasamf_capability(GTASAMF_CAP_GANGS) ? GTASAMF_E_ARG
                                                                                                    : GTASAMF_E_UNAVAILABLE,
           "gangs_set_zone_colour_mode.bad_mode");

    /* textures */
    EXPECT(gtasamf_texture_load(S("icon.png"), &c_texture), GTASAMF_OK, "texture_load");
    check(c_texture != 0, "texture_load.handle", c_texture);
    EXPECT(gtasamf_texture_load(S("../mod.ini"), &h), GTASAMF_E_ARG, "texture_load.outside");
    EXPECT(gtasamf_texture_load(S("missing.png"), &h), GTASAMF_E_NOT_FOUND, "texture_load.missing");
    EXPECT(gtasamf_texture_load(S("icon.png"), &h), GTASAMF_OK, "texture_load.second");
    EXPECT(gtasamf_texture_free(h), GTASAMF_OK, "texture_free");
    EXPECT(gtasamf_texture_free(h), GTASAMF_E_HANDLE, "texture_free.twice");

    /* the page */
    EXPECT(gtasamf_page_create(S("Conformance"), &c_page), GTASAMF_OK, "page_create");
    EXPECT(gtasamf_page_create(S("Another"), &h), GTASAMF_E_LIMIT, "page_create.limit");
    items[0].kind = GTASAMF_ITEM_TEXT;
    items[0].texture = 0;
    items[0].text = (int32_t)(uintptr_t) "plain text";
    items[0].text_len = 10;
    items[1].kind = GTASAMF_ITEM_ICON_TEXT;
    items[1].texture = c_texture;
    items[1].text = (int32_t)(uintptr_t) "with an icon";
    items[1].text_len = 12;
    items[2].kind = GTASAMF_ITEM_SEPARATOR;
    items[2].texture = 0;
    items[2].text = 0;
    items[2].text_len = 0;
    EXPECT(gtasamf_page_set_items(c_page, items, 3), GTASAMF_OK, "page_set_items");
    items[0].kind = 9;
    EXPECT(gtasamf_page_set_items(c_page, items, 1), GTASAMF_E_ARG, "page_set_items.bad_kind");
    EXPECT(gtasamf_page_set_items(c_page + 1, items, 0), GTASAMF_E_HANDLE, "page_set_items.bad_handle");

    /* settings */
    EXPECT(gtasamf_setting_set_i32(S("count"), -42), GTASAMF_OK, "setting_set_i32");
    i = 0;
    EXPECT(gtasamf_setting_get_i32(S("count"), 1, &i), GTASAMF_OK, "setting_get_i32");
    check(i == -42, "setting_get_i32.value", i);
    EXPECT(gtasamf_setting_get_i32(S("never.set"), 99, &i), GTASAMF_OK, "setting_get_i32.default");
    check(i == 99, "setting_get_i32.default_value", i);
    EXPECT(gtasamf_setting_set_f32(S("scale"), 1.25f), GTASAMF_OK, "setting_set_f32");
    EXPECT(gtasamf_setting_get_f32(S("scale"), 0, &f), GTASAMF_OK, "setting_get_f32");
    check(near_f(f, 1.25f), "setting_get_f32.value", (int32_t)(f * 100));
    EXPECT(gtasamf_setting_set_str(S("greeting"), S("hola, mundo")), GTASAMF_OK, "setting_set_str");
    EXPECT(gtasamf_setting_get_str(S("greeting"), S("x"), buf, sizeof buf, &len), GTASAMF_OK, "setting_get_str");
    check(len == 11 && memcmp(buf, "hola, mundo", 11) == 0, "setting_get_str.value", len);
    EXPECT(gtasamf_setting_get_str(S("greeting"), S("x"), buf, 4, &len), GTASAMF_E_LIMIT, "setting_get_str.small");
    check(len == 11, "setting_get_str.full_length", len);
    EXPECT(gtasamf_setting_set_i32(S("bad name!"), 1), GTASAMF_E_ARG, "setting_set_i32.bad_name");

    /* saved data */
    EXPECT(gtasamf_data_write(kData, sizeof kData - 1), GTASAMF_OK, "data_write");
    EXPECT(gtasamf_data_size(&n), GTASAMF_OK, "data_size");
    check(n == (int32_t)(sizeof kData - 1), "data_size.value", n);
    EXPECT(gtasamf_data_read(data, sizeof data, &n), GTASAMF_OK, "data_read");
    check(n == (int32_t)(sizeof kData - 1) && memcmp(data, kData, (size_t)n) == 0, "data_read.value", n);
    EXPECT(gtasamf_data_read(data, 4, &n), GTASAMF_E_LIMIT, "data_read.small");

    /* debug entries */
    EXPECT(gtasamf_debug_i32(S("an int"), &c_dbg_i32, 0, 10), GTASAMF_OK, "debug_i32");
    EXPECT(gtasamf_debug_i32(S("backwards"), &c_dbg_i32, 10, 0), GTASAMF_E_ARG, "debug_i32.bad_range");
    EXPECT(gtasamf_debug_f32(S("a float"), &c_dbg_f32, 0.0f, 1.0f), GTASAMF_OK, "debug_f32");
    EXPECT(gtasamf_debug_bool(S("a toggle"), &c_dbg_bool), GTASAMF_OK, "debug_bool");
    EXPECT(gtasamf_debug_text(S("a text"), c_dbg_text, sizeof c_dbg_text), GTASAMF_OK, "debug_text");
    EXPECT(gtasamf_debug_action(S("press me"), KS_DEBUG_ACTION), GTASAMF_OK, "debug_action");
    summary("on_loaded");
}

/* --- the first frame of a game --- */
static void conformance_on_game_start(int32_t mid_game)
{
    int32_t i = 0, n = 0;
    float f = 0;
    int64_t t = -1;
    gtasamf_vec3 v, w;
    gtasamf_zone_info z;
    gtasamf_collectible col;
    gtasamf_handle b = 0;
    ++c_game_starts;
    check(mid_game == 0, "on_game_start.mid_game", mid_game);
    EXPECT(gtasamf_game_running(), 1, "game_running");
    EXPECT(gtasamf_game_time_ms(&t), GTASAMF_OK, "game_time_ms");
    check(t >= 0, "game_time_ms.value", (int32_t)t);
    EXPECT(gtasamf_frame_counter(&i), GTASAMF_OK, "frame_counter");

    if (!c_strict) { /* in game: what the build provides, plausibly */
        if (gtasamf_capability(GTASAMF_CAP_PLAYER)) {
            EXPECT(gtasamf_player_position(&v), GTASAMF_OK, "player_position");
            EXPECT(gtasamf_player_health(&f), GTASAMF_OK, "player_health");
            check(f >= 0 && f <= 1000, "player_health.plausible", (int32_t)f);
        } else {
            EXPECT(gtasamf_player_position(&v), GTASAMF_E_UNAVAILABLE, "player_position.unavailable");
        }
        summary("on_game_start");
        return;
    }

    /* player */
    EXPECT(gtasamf_player_position(&v), GTASAMF_OK, "player_position");
    check(near_f(v.x, KS_POS_X) && near_f(v.y, KS_POS_Y) && near_f(v.z, KS_POS_Z), "player_position.value", (int32_t)v.x);
    EXPECT(gtasamf_player_health(&f), GTASAMF_OK, "player_health");
    check(near_f(f, KS_HEALTH), "player_health.value", (int32_t)f);
    EXPECT(gtasamf_player_armour(&f), GTASAMF_OK, "player_armour");
    check(near_f(f, KS_ARMOUR), "player_armour.value", (int32_t)f);
    EXPECT(gtasamf_player_money(&n), GTASAMF_OK, "player_money");
    check(n == KS_MONEY, "player_money.value", n);
    EXPECT(gtasamf_player_wanted_level(&n), GTASAMF_OK, "player_wanted_level");
    check(n == KS_WANTED, "player_wanted_level.value", n);
    EXPECT(gtasamf_player_in_vehicle(&n), GTASAMF_OK, "player_in_vehicle");
    check(n == KS_VEHICLE, "player_in_vehicle.value", n);

    /* script globals, stats */
    EXPECT(gtasamf_script_global_i32(KS_GLOBAL_I32_INDEX, &n), GTASAMF_OK, "script_global_i32");
    check(n == KS_GLOBAL_I32, "script_global_i32.value", n);
    EXPECT(gtasamf_script_global_f32(KS_GLOBAL_F32_INDEX, &f), GTASAMF_OK, "script_global_f32");
    check(near_f(f, KS_GLOBAL_F32), "script_global_f32.value", (int32_t)f);
    EXPECT(gtasamf_script_global_i32(-1, &n), GTASAMF_E_ARG, "script_global_i32.negative");
    EXPECT(gtasamf_script_global_i32(9999, &n), GTASAMF_E_NOT_FOUND, "script_global_i32.missing");
    EXPECT(gtasamf_stat_get(KS_STAT_ID, &f), GTASAMF_OK, "stat_get");
    check(near_f(f, KS_STAT), "stat_get.value", (int32_t)f);

    /* zones */
    EXPECT(gtasamf_zone_count(&n), GTASAMF_OK, "zone_count");
    check(n == KS_ZONES, "zone_count.value", n);
    EXPECT(gtasamf_zone_get(0, &z), GTASAMF_OK, "zone_get");
    check(near_f(z.centre_x, KS_ZONE0_X) && near_f(z.centre_y, KS_ZONE0_Y) && z.owner == KS_ZONE0_OWNER &&
              z.densities[GTASAMF_GANG_GROVE] == KS_ZONE0_GROVE_DENSITY,
          "zone_get.value", z.owner);
    EXPECT(gtasamf_zone_get(KS_ZONES, &z), GTASAMF_E_NOT_FOUND, "zone_get.missing");
    EXPECT(gtasamf_gangs_set_fightable(GTASAMF_GANG_AZTECAS, 1), GTASAMF_OK, "gangs_set_fightable.game");

    /* collectibles */
    EXPECT(gtasamf_collectible_count(GTASAMF_COLLECTIBLE_TAG, &n), GTASAMF_OK, "collectible_count");
    check(n == KS_TAGS, "collectible_count.value", n);
    EXPECT(gtasamf_collectible_get(GTASAMF_COLLECTIBLE_TAG, 0, &col), GTASAMF_OK, "collectible_get");
    check(col.collected == 1 && near_f(col.position.x, KS_TAG0_X), "collectible_get.value", col.collected);
    EXPECT(gtasamf_collectible_get(GTASAMF_COLLECTIBLE_TAG, KS_TAGS, &col), GTASAMF_E_NOT_FOUND, "collectible_get.missing");
    EXPECT(gtasamf_collectible_count(17, &n), GTASAMF_E_ARG, "collectible_count.bad_kind");

    /* blips */
    v.x = 1;
    v.y = 2;
    v.z = 3;
    EXPECT(gtasamf_blip_add(&v, GTASAMF_BLIP_MARKER, (int32_t)0xff0000ff, &b), GTASAMF_OK, "blip_add");
    w.x = 4;
    w.y = 5;
    w.z = 6;
    EXPECT(gtasamf_blip_move(b, &w), GTASAMF_OK, "blip_move");
    EXPECT(gtasamf_blip_set_always_visible(b, 1), GTASAMF_OK, "blip_set_always_visible");
    EXPECT(gtasamf_blip_remove(b), GTASAMF_OK, "blip_remove");
    EXPECT(gtasamf_blip_remove(b), GTASAMF_E_HANDLE, "blip_remove.twice");
    EXPECT(gtasamf_blip_move(12345, &w), GTASAMF_E_HANDLE, "blip_move.bad_handle");
    EXPECT(gtasamf_blip_add(&v, 99, 0, &b), GTASAMF_E_ARG, "blip_add.bad_icon");
    EXPECT(gtasamf_blip_add(&v, GTASAMF_BLIP_TAG, 0, &b), GTASAMF_OK, "blip_add.kept"); /* removed at game end */

    /* notifications */
    EXPECT(gtasamf_notify(S("Conformance running"), c_texture, 3.0f), GTASAMF_OK, "notify");
    EXPECT(gtasamf_notify(S("too short"), 0, 0.5f), GTASAMF_E_ARG, "notify.bad_seconds");
    EXPECT(gtasamf_notify(S("bad texture"), c_texture + 1, 2.0f), GTASAMF_E_HANDLE, "notify.bad_texture");
    EXPECT(gtasamf_help_message(S("Conformance help")), GTASAMF_OK, "help_message");
    summary("on_game_start");
}

static void conformance_on_frame(float dt)
{
    ++c_frames;
    if (c_frames == 3) {
        check(dt > 0.0f && dt < 1.0f, "on_frame", (int32_t)(dt * 1000));
        summary("on_frame");
    }
}

static void conformance_on_game_end(void)
{
    check(c_frames >= 3 && c_game_starts == 1, "on_game_end", c_frames);
    summary("on_game_end");
}

static void conformance_on_debug_action(int32_t id)
{
    ++c_debug_actions;
    check(id == KS_DEBUG_ACTION, "on_debug_action", id);
    summary("on_debug_action");
}

static void conformance_on_unloading(void)
{
    int32_t n = 0, i = 0;
    gtasamf_handle h = 0;
    EXPECT(gtasamf_setting_get_i32(S("count"), 0, &i), GTASAMF_OK, "setting_get_i32.unloading");
    EXPECT(gtasamf_data_size(&n), GTASAMF_OK, "data_size.unloading");
    EXPECT(gtasamf_page_create(S("Late"), &h), GTASAMF_E_PHASE, "page_create.unloading");
    EXPECT(gtasamf_debug_bool(S("late"), &c_dbg_bool), GTASAMF_E_PHASE, "debug_bool.unloading");
    EXPECT(gtasamf_texture_free(c_texture), GTASAMF_OK, "texture_free.unloading");
    if (c_strict) check(c_debug_actions == 1, "on_debug_action.count", c_debug_actions);
    summary("on_unloading");
    gtasamf_logf(c_fail ? GTASAMF_LOG_ERROR : GTASAMF_LOG_INFO, "DONE conformance-%s pass=%d fail=%d", CONFORMANCE_LANG,
                 c_pass, c_fail);
}

#endif
