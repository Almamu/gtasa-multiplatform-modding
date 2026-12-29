//! 006 T024: the Rust conformance mod. The same checks as conformance-c (mods/conformance-c/
//! conformance_checks.h), through the generated crate's safe wrappers: every v1 function in its
//! phases (and once outside them), every event. "PASS <event> checks=<n>" per event, each failure
//! in full, "DONE conformance-rust pass=<n> fail=<n>" in on_unloading.
#![no_std]

extern crate alloc;

use alloc::vec::Vec;
use core::ptr::addr_of_mut;
use core::sync::atomic::{AtomicI32, Ordering::Relaxed};
use gtasamf::*;

// mods/conformance-c/known_state.h
mod ks {
    pub const POS: (f32, f32, f32) = (100.0, -200.0, 10.5);
    pub const HEALTH: f32 = 75.0;
    pub const ARMOUR: f32 = 50.0;
    pub const MONEY: i32 = 12345;
    pub const WANTED: i32 = 2;
    pub const VEHICLE: i32 = 411;
    pub const GLOBAL_I32: (i32, i32) = (3, 7);
    pub const GLOBAL_F32: (i32, f32) = (4, 2.5);
    pub const STAT: (i32, f32) = (22, 12.0);
    pub const ZONES: i32 = 2;
    pub const ZONE0: (f32, f32, i32, u8) = (10.0, 20.0, 1, 200);
    pub const TAGS: i32 = 2;
    pub const TAG0_X: f32 = 1.0;
    pub const DEBUG_ACTION: i32 = 7;
}

static PASS: AtomicI32 = AtomicI32::new(0);
static FAIL: AtomicI32 = AtomicI32::new(0);
static EVENT_PASS: AtomicI32 = AtomicI32::new(0);
static STRICT: AtomicI32 = AtomicI32::new(0);
static FRAMES: AtomicI32 = AtomicI32::new(0);
static STARTS: AtomicI32 = AtomicI32::new(0);
static ACTIONS: AtomicI32 = AtomicI32::new(0);
static TEXTURE: AtomicI32 = AtomicI32::new(0);

static mut DBG_I32: i32 = 5;
static mut DBG_F32: f32 = 0.5;
static mut DBG_BOOL: i32 = 0;
static mut DBG_TEXT: [u8; 32] = *b"hello\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";

fn check(ok: bool, name: &str) {
    if ok {
        PASS.fetch_add(1, Relaxed);
        EVENT_PASS.fetch_add(1, Relaxed);
    } else {
        FAIL.fetch_add(1, Relaxed);
        log!(LOG_ERROR, "FAIL {}", name);
    }
}

// 007: the game's values through gtasamf::game (the same samples as conformance-c's)
fn game_values() {
    use gtasamf::game::{self, sets};
    let samples: &[(i32, i32, &str)] = &[
        (game::weapon_types::ak47, 30, "game.weapon_types.ak47"),
        (game::weapon_types::flare, 58, "game.weapon_types.flare"),
        (game::ped_types::gang2, 8, "game.ped_types.gang2"),
        (game::stats::respect_total, 64, "game.stats.respect_total"),
        (game::radar_sprites::spray, 63, "game.radar_sprites.spray"),
        (game::vehicle_types::bike, 9, "game.vehicle_types.bike"),
        (game::weather_types::sunny_la, 1, "game.weather_types.sunny_la"),
        (game::pickup_types::on_street, 2, "game.pickup_types.on_street"),
        (game::animations::bike_walkback, 200, "game.animations.bike_walkback"),
        (game::handling_ids::manana, 10, "game.handling_ids.manana"),
        (game::surface_types::grass_medium_lush, 10, "game.surface_types.grass_medium_lush"),
        (game::car_nodes::wheel_lf, 5, "game.car_nodes.wheel_lf"),
        (game::crime_types::shoot_cop, 5, "game.crime_types.shoot_cop"),
        (game::handling_flags::_1gear_boost, 1, "game.handling_flags._1gear_boost"),
        (game::surface_types::default_, 0, "game.surface_types.default_"),
        (game::car_nodes::null_, 0, "game.car_nodes.null_"),
        (game::models::infernus, 411, "game.models.infernus"),
        (game::models::_711_c, 14668, "game.models._711_c"),
        (game::models::_8road2, 13626, "game.models._8road2"),
        (game::stats::first_int_stat, 120, "game.stats.first_int_stat"),
    ];
    for &(got, want, name) in samples {
        check(got == want, name);
    }
    check(sets::weapon_types.len() == 59, "game.list.weapon_types.count");
    check(sets::weapon_types[0] == ("unarmed", 0), "game.list.weapon_types.first");
    check(sets::weapon_types[58] == ("flare", 58), "game.list.weapon_types.last");
    check(game::name(sets::weapon_types, 30) == Some("ak47"), "game.name.weapon_types");
    check(game::name(sets::weapon_types, 12345).is_none(), "game.name.unknown");
    check(game::name(sets::stats, 120) == Some("people_killed_by_others"), "game.name.alias");
    check(game::models::SET.len() == 14832, "game.list.models.count");
    check(game::name(game::models::SET, 411) == Some("infernus"), "game.name.models");
}

fn is<T>(r: Result<T>, code: i32, name: &str) {
    match r {
        Err(Error(c)) if c == code => check(true, name),
        Err(Error(c)) => {
            check(false, name);
            log!(LOG_ERROR, "  {} got {}", name, c);
        }
        Ok(_) => check(code == OK, name),
    }
}

fn summary(event: &str) {
    log!(LOG_INFO, "PASS {} checks={}", event, EVENT_PASS.swap(0, Relaxed));
}

fn near(a: f32, b: f32) -> bool {
    (a - b).abs() < 0.001
}

fn strict() -> bool {
    STRICT.load(Relaxed) != 0
}

#[no_mangle]
pub extern "C" fn gtasamf_on_loaded(api_minor: i32) {
    log!(LOG_INFO, "conformance-rust on_loaded api_minor={}", api_minor);
    check(api_minor == 1, "on_loaded.api_minor");
    STRICT.store(setting_get_i32("conformance.strict", 0).unwrap_or(0), Relaxed);

    // core
    check(api_version() == Ok(0x10001), "api_version");
    game_values();
    for cap in CAP_PLAYER..=CAP_NOTIFY {
        let r = capability(cap);
        check(if strict() { r == Ok(1) } else { r == Ok(0) || r == Ok(1) }, "capability");
    }
    check(capability(99) == Ok(0), "capability.unknown");
    is(gtasamf::log(LOG_DEBUG, "a debug line"), OK, "log");
    is(gtasamf::log(9, "bad level"), E_ARG, "log.bad_level");
    check(game_running() == Ok(0), "game_running.loading");
    is(game_time_ms(), E_PHASE, "game_time_ms.phase");
    is(frame_counter(), E_PHASE, "frame_counter.phase");

    // game-only groups refuse the loading phase
    is(player_position(), E_PHASE, "player_position.phase");
    is(script_global_i32(3), E_PHASE, "script_global_i32.phase");
    is(stat_get(22), E_PHASE, "stat_get.phase");
    is(zone_count(), E_PHASE, "zone_count.phase");
    is(collectible_count(COLLECTIBLE_TAG), E_PHASE, "collectible_count.phase");
    is(blip_add(&Vec3::default(), BLIP_MARKER, 0), E_PHASE, "blip_add.phase");
    is(notify("hi", 0, 2.0), E_PHASE, "notify.phase");
    is(help_message("hi"), E_PHASE, "help_message.phase");

    // the gang policy
    let gangs = if strict() || capability(CAP_GANGS) == Ok(1) { E_ARG } else { E_UNAVAILABLE };
    if strict() {
        is(gangs_set_fightable(GANG_GROVE, 1), OK, "gangs_set_fightable");
        is(gangs_set_defensive_wars_anywhere(1), OK, "gangs_set_defensive_wars_anywhere");
        is(gangs_set_zone_colour_mode(ZONE_COLOUR_DENSITY_BLEND), OK, "gangs_set_zone_colour_mode");
    }
    is(gangs_set_fightable(42, 1), gangs, "gangs_set_fightable.bad_gang");
    is(gangs_set_zone_colour_mode(5), gangs, "gangs_set_zone_colour_mode.bad_mode");

    // textures
    match texture_load("icon.png") {
        Ok(h) => {
            TEXTURE.store(h, Relaxed);
            check(h != 0, "texture_load");
        }
        Err(_) => check(false, "texture_load"),
    }
    is(texture_load("../mod.ini"), E_ARG, "texture_load.outside");
    is(texture_load("missing.png"), E_NOT_FOUND, "texture_load.missing");
    if let Ok(h) = texture_load("icon.png") {
        is(texture_free(h), OK, "texture_free");
        is(texture_free(h), E_HANDLE, "texture_free.twice");
    } else {
        check(false, "texture_load.second");
    }

    // the page
    let page = page_create("Conformance");
    check(page.is_ok(), "page_create");
    let page = page.unwrap_or(0);
    is(page_create("Another"), E_LIMIT, "page_create.limit");
    let texts: [&str; 2] = ["plain text", "with an icon"];
    let items = [
        PageItem { kind: ITEM_TEXT, texture: 0, text: texts[0].as_ptr() as i32, text_len: texts[0].len() as i32 },
        PageItem {
            kind: ITEM_ICON_TEXT,
            texture: TEXTURE.load(Relaxed),
            text: texts[1].as_ptr() as i32,
            text_len: texts[1].len() as i32,
        },
        PageItem { kind: ITEM_SEPARATOR, texture: 0, text: 0, text_len: 0 },
    ];
    is(page_set_items(page, &items), OK, "page_set_items");
    let bad = [PageItem { kind: 9, ..items[0] }];
    is(page_set_items(page, &bad), E_ARG, "page_set_items.bad_kind");
    is(page_set_items(page + 1, &[]), E_HANDLE, "page_set_items.bad_handle");

    // settings
    is(setting_set_i32("count", -42), OK, "setting_set_i32");
    check(setting_get_i32("count", 1) == Ok(-42), "setting_get_i32");
    check(setting_get_i32("never.set", 99) == Ok(99), "setting_get_i32.default");
    is(setting_set_f32("scale", 1.25), OK, "setting_set_f32");
    check(setting_get_f32("scale", 0.0).map(|f| near(f, 1.25)) == Ok(true), "setting_get_f32");
    is(setting_set_str("greeting", "hola, mundo"), OK, "setting_set_str");
    let mut buf = [0u8; 64];
    let n = setting_get_str("greeting", "x", &mut buf);
    check(n == Ok(11) && &buf[..11] == b"hola, mundo", "setting_get_str");
    let mut small = [0u8; 4];
    is(setting_get_str("greeting", "x", &mut small), E_LIMIT, "setting_get_str.small");
    is(setting_set_i32("bad name!", 1), E_ARG, "setting_set_i32.bad_name");

    // saved data
    let data = b"saved-progress-123";
    is(data_write(data), OK, "data_write");
    check(data_size() == Ok(data.len() as i32), "data_size");
    let mut back = Vec::new();
    back.resize(64, 0u8);
    let r = data_read(&mut back);
    check(r == Ok(data.len() as i32) && &back[..data.len()] == data, "data_read");
    is(data_read(&mut small), E_LIMIT, "data_read.small");

    // debug entries
    unsafe {
        is(debug_i32("an int", &mut *addr_of_mut!(DBG_I32), 0, 10), OK, "debug_i32");
        is(debug_i32("backwards", &mut *addr_of_mut!(DBG_I32), 10, 0), E_ARG, "debug_i32.bad_range");
        is(debug_f32("a float", &mut *addr_of_mut!(DBG_F32), 0.0, 1.0), OK, "debug_f32");
        is(debug_bool("a toggle", &mut *addr_of_mut!(DBG_BOOL)), OK, "debug_bool");
        is(debug_text("a text", &mut *addr_of_mut!(DBG_TEXT)), OK, "debug_text");
    }
    is(debug_action("press me", ks::DEBUG_ACTION), OK, "debug_action");
    summary("on_loaded");
}

#[no_mangle]
pub extern "C" fn gtasamf_on_game_start(mid_game: i32) {
    STARTS.fetch_add(1, Relaxed);
    check(mid_game == 0, "on_game_start.mid_game");
    check(game_running() == Ok(1), "game_running");
    check(game_time_ms().map(|t| t >= 0) == Ok(true), "game_time_ms");
    check(frame_counter().is_ok(), "frame_counter");

    if !strict() {
        if capability(CAP_PLAYER) == Ok(1) {
            check(player_position().is_ok(), "player_position");
            check(player_health().map(|h| (0.0..=1000.0).contains(&h)) == Ok(true), "player_health.plausible");
        } else {
            is(player_position(), E_UNAVAILABLE, "player_position.unavailable");
        }
        summary("on_game_start");
        return;
    }

    // player
    let p = player_position().unwrap_or_default();
    check(near(p.x, ks::POS.0) && near(p.y, ks::POS.1) && near(p.z, ks::POS.2), "player_position");
    check(player_health().map(|v| near(v, ks::HEALTH)) == Ok(true), "player_health");
    check(player_armour().map(|v| near(v, ks::ARMOUR)) == Ok(true), "player_armour");
    check(player_money() == Ok(ks::MONEY), "player_money");
    check(player_wanted_level() == Ok(ks::WANTED), "player_wanted_level");
    check(player_in_vehicle() == Ok(ks::VEHICLE), "player_in_vehicle");

    // script globals, stats
    check(script_global_i32(ks::GLOBAL_I32.0) == Ok(ks::GLOBAL_I32.1), "script_global_i32");
    check(script_global_f32(ks::GLOBAL_F32.0).map(|v| near(v, ks::GLOBAL_F32.1)) == Ok(true), "script_global_f32");
    is(script_global_i32(-1), E_ARG, "script_global_i32.negative");
    is(script_global_i32(9999), E_NOT_FOUND, "script_global_i32.missing");
    check(stat_get(ks::STAT.0).map(|v| near(v, ks::STAT.1)) == Ok(true), "stat_get");

    // zones
    check(zone_count() == Ok(ks::ZONES), "zone_count");
    let z = zone_get(0).unwrap_or_default();
    check(
        near(z.centre_x, ks::ZONE0.0) && near(z.centre_y, ks::ZONE0.1) && z.owner == ks::ZONE0.2
            && z.densities[GANG_GROVE as usize] == ks::ZONE0.3,
        "zone_get",
    );
    is(zone_get(ks::ZONES), E_NOT_FOUND, "zone_get.missing");
    is(gangs_set_fightable(GANG_AZTECAS, 1), OK, "gangs_set_fightable.game");

    // collectibles
    check(collectible_count(COLLECTIBLE_TAG) == Ok(ks::TAGS), "collectible_count");
    let c = collectible_get(COLLECTIBLE_TAG, 0).unwrap_or_default();
    check(c.collected == 1 && near(c.position.x, ks::TAG0_X), "collectible_get");
    is(collectible_get(COLLECTIBLE_TAG, ks::TAGS), E_NOT_FOUND, "collectible_get.missing");
    is(collectible_count(17), E_ARG, "collectible_count.bad_kind");

    // blips
    let at = Vec3 { x: 1.0, y: 2.0, z: 3.0 };
    match blip_add(&at, BLIP_MARKER, 0xff0000ffu32 as i32) {
        Ok(b) => {
            check(true, "blip_add");
            is(blip_move(b, &Vec3 { x: 4.0, y: 5.0, z: 6.0 }), OK, "blip_move");
            is(blip_set_always_visible(b, 1), OK, "blip_set_always_visible");
            is(blip_remove(b), OK, "blip_remove");
            is(blip_remove(b), E_HANDLE, "blip_remove.twice");
        }
        Err(_) => check(false, "blip_add"),
    }
    is(blip_move(12345, &at), E_HANDLE, "blip_move.bad_handle");
    is(blip_add(&at, 99, 0), E_ARG, "blip_add.bad_icon");
    check(blip_add(&at, BLIP_TAG, 0).is_ok(), "blip_add.kept");

    // notifications
    let tex = TEXTURE.load(Relaxed);
    is(notify("Conformance running", tex, 3.0), OK, "notify");
    is(notify("too short", 0, 0.5), E_ARG, "notify.bad_seconds");
    is(notify("bad texture", tex + 1, 2.0), E_HANDLE, "notify.bad_texture");
    is(help_message("Conformance help"), OK, "help_message");
    summary("on_game_start");
}

#[no_mangle]
pub extern "C" fn gtasamf_on_frame(dt: f32) {
    if FRAMES.fetch_add(1, Relaxed) + 1 == 3 {
        check(dt > 0.0 && dt < 1.0, "on_frame");
        summary("on_frame");
    }
}

#[no_mangle]
pub extern "C" fn gtasamf_on_game_end() {
    check(FRAMES.load(Relaxed) >= 3 && STARTS.load(Relaxed) == 1, "on_game_end");
    summary("on_game_end");
}

#[no_mangle]
pub extern "C" fn gtasamf_on_debug_action(id: i32) {
    ACTIONS.fetch_add(1, Relaxed);
    check(id == ks::DEBUG_ACTION, "on_debug_action");
    summary("on_debug_action");
}

#[no_mangle]
pub extern "C" fn gtasamf_on_unloading() {
    check(setting_get_i32("count", 0).is_ok(), "setting_get_i32.unloading");
    check(data_size().is_ok(), "data_size.unloading");
    is(page_create("Late"), E_PHASE, "page_create.unloading");
    unsafe {
        is(debug_bool("late", &mut *addr_of_mut!(DBG_BOOL)), E_PHASE, "debug_bool.unloading");
    }
    is(texture_free(TEXTURE.load(Relaxed)), OK, "texture_free.unloading");
    if strict() {
        check(ACTIONS.load(Relaxed) == 1, "on_debug_action.count");
    }
    summary("on_unloading");
    let (p, f) = (PASS.load(Relaxed), FAIL.load(Relaxed));
    log!(if f == 0 { LOG_INFO } else { LOG_ERROR }, "DONE conformance-rust pass={} fail={}", p, f);
}
