// 007: the game's values through `game` (the same samples as conformance-c's
// conformance_game_values). A set and an entry are looked up the first time they're read.
import { game } from "gtasamf";
import { check } from "./checks.js";

const SAMPLES = [
  ["weapon_types", "ak47", 30], ["weapon_types", "flare", 58], ["ped_types", "gang2", 8],
  ["stats", "respect_total", 64], ["radar_sprites", "spray", 63], ["vehicle_types", "bike", 9],
  ["weather_types", "sunny_la", 1], ["pickup_types", "on_street", 2],
  ["animations", "bike_walkback", 200], ["handling_ids", "manana", 10],
  ["surface_types", "grass_medium_lush", 10], ["car_nodes", "wheel_lf", 5], ["crime_types", "shoot_cop", 5],
  // spellings: a leading digit, reserved words
  ["handling_flags", "_1gear_boost", 1], ["surface_types", "default_", 0], ["car_nodes", "null_", 0],
  // the models are a set like any other
  ["models", "infernus", 411], ["models", "_711_c", 14668], ["models", "_8road2", 13626],
];

export function gameValues() {
  for (const [set, entry, want] of SAMPLES) {
    const got = game[set][entry];
    check(got === want, `game.${set}.${entry}`, got);
  }
  // missing names and sets are undefined, not errors
  check(game.weapon_types.not_a_weapon === undefined, "game.missing_entry", game.weapon_types.not_a_weapon);
  check(game.no_such_set === undefined, "game.missing_set");
  check(game.vehicle_colours === undefined, "game.empty_set"); // no value in both decompilations yet
  // a read is kept (and only what was read)
  const kept = Object.keys(game.weapon_types);
  check(kept.includes("ak47") && !kept.includes("katana"), "game.cached", kept.join(","));
  // read-only
  let threw = false;
  try { game.weapon_types.ak47 = 5; } catch (e) { threw = e instanceof TypeError; }
  check(threw && game.weapon_types.ak47 === 30, "game.read_only", game.weapon_types.ak47);
  // listing and naming
  const l = game.list("weapon_types");
  check(l !== undefined && l.length === 59, "game.list.weapon_types.count", l && l.length);
  check(l !== undefined && l[0].name === "unarmed" && l[0].value === 0, "game.list.weapon_types.first");
  check(l !== undefined && l[58].name === "flare" && l[58].value === 58, "game.list.weapon_types.last");
  check(game.list("no_such_set") === undefined, "game.list.unknown");
  check(game.name("weapon_types", 30) === "ak47", "game.name.weapon_types", game.name("weapon_types", 30));
  check(game.name("weapon_types", 12345) === undefined, "game.name.unknown");
  check(game.name("no_such_set", 0) === undefined, "game.name.unknown_set");
  // an alias's value names the first entry: first_int_stat is people_killed_by_others's 120
  check(game.stats.first_int_stat === 120, "game.stats.first_int_stat", game.stats.first_int_stat);
  check(game.name("stats", 120) === "people_killed_by_others", "game.name.alias", game.name("stats", 120));
  check(game.name("models", 411) === "infernus", "game.name.models", game.name("models", 411));
}
