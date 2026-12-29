// 006 T028: the JavaScript conformance mod. The same checks as conformance-c (mods/conformance-c/
// conformance_checks.h) through the gtasamf module: results are return values, errors throw
// GtasamfError with the code.
import * as g from "gtasamf";
import { check, is, near, summary, state } from "./lib/checks.js";
import { gameValues } from "./lib/game_values.js";

// mods/conformance-c/known_state.h
const KS = {
  pos: [100.0, -200.0, 10.5], health: 75.0, armour: 50.0, money: 12345, wanted: 2, vehicle: 411,
  gi32: [3, 7], gf32: [4, 2.5], stat: [22, 12.0], zones: 2, zone0: [10.0, 20.0, 1, 200],
  tags: 2, tag0x: 1.0, action: 7,
};

let strict = false, frames = 0, starts = 0, actions = 0, texture = 0, page = 0;
const cells = {};

check(g.API_VERSION === "1.1", "API_VERSION");
// the entry module runs in the loading phase, like on_loaded
is(g.E_PHASE, "game_time_ms.phase.entry", () => g.game_time_ms());
// and promises run: a resolved one settles before on_loaded
let settled = false;
Promise.resolve().then(() => { settled = true; });

export function on_loaded(apiMinor) {
  console.log(`conformance-js on_loaded api_minor=${apiMinor}`);
  check(apiMinor === 1, "on_loaded.api_minor", apiMinor);
  check(settled, "promise.jobs");
  strict = g.setting_get_i32("conformance.strict", 0) === 1;

  // core
  check(g.api_version() === 0x10001, "api_version");
  gameValues();
  for (let cap = g.CAP_PLAYER; cap <= g.CAP_NOTIFY; cap++) {
    const r = g.capability(cap);
    check(strict ? r === 1 : r === 0 || r === 1, "capability", r);
  }
  check(g.capability(99) === 0, "capability.unknown");
  is(g.OK, "log", () => g.log(g.LOG_DEBUG, "a debug line"));
  is(g.E_ARG, "log.bad_level", () => g.log(9, "bad level"));
  check(g.game_running() === 0, "game_running.loading");
  is(g.E_PHASE, "game_time_ms.phase", () => g.game_time_ms());
  is(g.E_PHASE, "frame_counter.phase", () => g.frame_counter());

  // game-only groups refuse the loading phase
  is(g.E_PHASE, "player_position.phase", () => g.player_position());
  is(g.E_PHASE, "script_global_i32.phase", () => g.script_global_i32(3));
  is(g.E_PHASE, "stat_get.phase", () => g.stat_get(22));
  is(g.E_PHASE, "zone_count.phase", () => g.zone_count());
  is(g.E_PHASE, "collectible_count.phase", () => g.collectible_count(g.COLLECTIBLE_TAG));
  is(g.E_PHASE, "blip_add.phase", () => g.blip_add({ x: 0, y: 0, z: 0 }, g.BLIP_MARKER, 0));
  is(g.E_PHASE, "notify.phase", () => g.notify("hi", 0, 2.0));
  is(g.E_PHASE, "help_message.phase", () => g.help_message("hi"));

  // the gang policy
  const gangs = strict || g.capability(g.CAP_GANGS) === 1 ? g.E_ARG : g.E_UNAVAILABLE;
  if (strict) {
    is(g.OK, "gangs_set_fightable", () => g.gangs_set_fightable(g.GANG_GROVE, 1));
    is(g.OK, "gangs_set_defensive_wars_anywhere", () => g.gangs_set_defensive_wars_anywhere(1));
    is(g.OK, "gangs_set_zone_colour_mode", () => g.gangs_set_zone_colour_mode(g.ZONE_COLOUR_DENSITY_BLEND));
  }
  is(gangs, "gangs_set_fightable.bad_gang", () => g.gangs_set_fightable(42, 1));
  is(gangs, "gangs_set_zone_colour_mode.bad_mode", () => g.gangs_set_zone_colour_mode(5));

  // textures
  texture = is(g.OK, "texture_load", () => g.texture_load("icon.png")) ?? 0;
  check(texture !== 0, "texture_load.handle", texture);
  is(g.E_ARG, "texture_load.outside", () => g.texture_load("../mod.ini"));
  is(g.E_NOT_FOUND, "texture_load.missing", () => g.texture_load("missing.png"));
  const second = g.texture_load("icon.png");
  is(g.OK, "texture_free", () => g.texture_free(second));
  is(g.E_HANDLE, "texture_free.twice", () => g.texture_free(second));

  // the page
  page = is(g.OK, "page_create", () => g.page_create("Conformance")) ?? 0;
  is(g.E_LIMIT, "page_create.limit", () => g.page_create("Another"));
  is(g.OK, "page_set_items", () => g.page_set_items(page, [
    { kind: g.ITEM_TEXT, text: "plain text" },
    { kind: g.ITEM_ICON_TEXT, texture, text: "with an icon" },
    { kind: g.ITEM_SEPARATOR },
  ]));
  is(g.E_ARG, "page_set_items.bad_kind", () => g.page_set_items(page, [{ kind: 9, text: "x" }]));
  is(g.E_HANDLE, "page_set_items.bad_handle", () => g.page_set_items(page + 1, []));

  // settings
  is(g.OK, "setting_set_i32", () => g.setting_set_i32("count", -42));
  check(g.setting_get_i32("count", 1) === -42, "setting_get_i32");
  check(g.setting_get_i32("never.set", 99) === 99, "setting_get_i32.default");
  is(g.OK, "setting_set_f32", () => g.setting_set_f32("scale", 1.25));
  check(near(g.setting_get_f32("scale", 0), 1.25), "setting_get_f32");
  is(g.OK, "setting_set_str", () => g.setting_set_str("greeting", "hola, mundo"));
  check(g.setting_get_str("greeting", "x") === "hola, mundo", "setting_get_str");
  check(g.setting_get_str("never.set", "fallback") === "fallback", "setting_get_str.default");
  is(g.E_ARG, "setting_set_i32.bad_name", () => g.setting_set_i32("bad name!", 1));

  // saved data
  is(g.OK, "data_write", () => g.data_write("saved-progress-123"));
  check(g.data_size() === 18, "data_size");
  check(g.data_read() === "saved-progress-123", "data_read");

  // debug entries: cells in the runtime's memory
  cells.i32 = g.debug_i32("an int", 5, 0, 10);
  check(cells.i32.value === 5, "debug_i32");
  is(g.E_ARG, "debug_i32.bad_range", () => g.debug_i32("backwards", 5, 10, 0));
  cells.f32 = g.debug_f32("a float", 0.5, 0, 1);
  check(near(cells.f32.value, 0.5), "debug_f32");
  cells.bool = g.debug_bool("a toggle", false);
  check(cells.bool.value === false, "debug_bool");
  cells.text = g.debug_text("a text", 32, "hello");
  check(cells.text.value === "hello", "debug_text");
  cells.text.value = "changed";
  check(cells.text.value === "changed", "debug_text.set");
  is(g.OK, "debug_action", () => g.debug_action("press me", KS.action));
  summary("on_loaded");
}

export function on_game_start(midGame) {
  starts++;
  check(midGame === false, "on_game_start.mid_game", midGame);
  check(g.game_running() === 1, "game_running");
  const t = g.game_time_ms();
  check(t >= 0, "game_time_ms", t);
  check(typeof g.frame_counter() === "number", "frame_counter");

  if (!strict) {
    if (g.capability(g.CAP_PLAYER) === 1) {
      check(typeof g.player_position().x === "number", "player_position");
      const h = g.player_health();
      check(h >= 0 && h <= 1000, "player_health.plausible", h);
    } else {
      is(g.E_UNAVAILABLE, "player_position.unavailable", () => g.player_position());
    }
    summary("on_game_start");
    return;
  }

  // player
  const p = g.player_position();
  check(near(p.x, KS.pos[0]) && near(p.y, KS.pos[1]) && near(p.z, KS.pos[2]), "player_position");
  check(near(g.player_health(), KS.health), "player_health");
  check(near(g.player_armour(), KS.armour), "player_armour");
  check(g.player_money() === KS.money, "player_money");
  check(g.player_wanted_level() === KS.wanted, "player_wanted_level");
  check(g.player_in_vehicle() === KS.vehicle, "player_in_vehicle");

  // script globals, stats
  check(g.script_global_i32(KS.gi32[0]) === KS.gi32[1], "script_global_i32");
  check(near(g.script_global_f32(KS.gf32[0]), KS.gf32[1]), "script_global_f32");
  is(g.E_ARG, "script_global_i32.negative", () => g.script_global_i32(-1));
  is(g.E_NOT_FOUND, "script_global_i32.missing", () => g.script_global_i32(9999));
  check(near(g.stat_get(KS.stat[0]), KS.stat[1]), "stat_get");

  // zones
  check(g.zone_count() === KS.zones, "zone_count");
  const z = g.zone_get(0);
  check(near(z.centre_x, KS.zone0[0]) && near(z.centre_y, KS.zone0[1]) && z.owner === KS.zone0[2] &&
    z.densities[g.GANG_GROVE] === KS.zone0[3], "zone_get");
  is(g.E_NOT_FOUND, "zone_get.missing", () => g.zone_get(KS.zones));
  is(g.OK, "gangs_set_fightable.game", () => g.gangs_set_fightable(g.GANG_AZTECAS, 1));

  // collectibles
  check(g.collectible_count(g.COLLECTIBLE_TAG) === KS.tags, "collectible_count");
  const c = g.collectible_get(g.COLLECTIBLE_TAG, 0);
  check(c.collected === true && near(c.position.x, KS.tag0x), "collectible_get");
  is(g.E_NOT_FOUND, "collectible_get.missing", () => g.collectible_get(g.COLLECTIBLE_TAG, KS.tags));
  is(g.E_ARG, "collectible_count.bad_kind", () => g.collectible_count(17));

  // blips
  const b = is(g.OK, "blip_add", () => g.blip_add({ x: 1, y: 2, z: 3 }, g.BLIP_MARKER, 0xff0000ff | 0));
  is(g.OK, "blip_move", () => g.blip_move(b, [4, 5, 6]));
  is(g.OK, "blip_set_always_visible", () => g.blip_set_always_visible(b, 1));
  is(g.OK, "blip_remove", () => g.blip_remove(b));
  is(g.E_HANDLE, "blip_remove.twice", () => g.blip_remove(b));
  is(g.E_HANDLE, "blip_move.bad_handle", () => g.blip_move(12345, [1, 2, 3]));
  is(g.E_ARG, "blip_add.bad_icon", () => g.blip_add([1, 2, 3], 99, 0));
  is(g.OK, "blip_add.kept", () => g.blip_add([1, 2, 3], g.BLIP_TAG, 0));

  // notifications
  is(g.OK, "notify", () => g.notify("Conformance running", texture, 3.0));
  is(g.E_ARG, "notify.bad_seconds", () => g.notify("too short", 0, 0.5));
  is(g.E_HANDLE, "notify.bad_texture", () => g.notify("bad texture", texture + 1, 2.0));
  is(g.OK, "help_message", () => g.help_message("Conformance help"));
  summary("on_game_start");
}

export function on_frame(dt) {
  if (++frames === 3) {
    check(dt > 0 && dt < 1, "on_frame", dt);
    summary("on_frame");
  }
}

export function on_game_end() {
  check(frames >= 3 && starts === 1, "on_game_end", frames);
  summary("on_game_end");
}

export function on_debug_action(id) {
  actions++;
  check(id === KS.action, "on_debug_action", id);
  summary("on_debug_action");
}

export function on_unloading() {
  check(typeof g.setting_get_i32("count", 0) === "number", "setting_get_i32.unloading");
  check(typeof g.data_size() === "number", "data_size.unloading");
  is(g.E_PHASE, "page_create.unloading", () => g.page_create("Late"));
  is(g.E_PHASE, "debug_bool.unloading", () => g.debug_bool("late", false));
  is(g.OK, "texture_free.unloading", () => g.texture_free(texture));
  if (strict) check(actions === 1, "on_debug_action.count", actions);
  summary("on_unloading");
  (state.fail ? console.error : console.log)(`DONE conformance-js pass=${state.pass} fail=${state.fail}`);
}
