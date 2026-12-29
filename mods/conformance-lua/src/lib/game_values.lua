-- 007: the game's values through gtasamf.game (the same samples as conformance-c's
-- conformance_game_values). A set and an entry are looked up the first time they're read.
local C = require("lib.checks")
local check = C.check

return function()
  local game = gtasamf.game
  local samples = {
    { "weapon_types", "ak47", 30 }, { "weapon_types", "flare", 58 }, { "ped_types", "gang2", 8 },
    { "stats", "respect_total", 64 }, { "radar_sprites", "spray", 63 }, { "vehicle_types", "bike", 9 },
    { "weather_types", "sunny_la", 1 }, { "pickup_types", "on_street", 2 },
    { "animations", "bike_walkback", 200 }, { "handling_ids", "manana", 10 },
    { "surface_types", "grass_medium_lush", 10 }, { "car_nodes", "wheel_lf", 5 },
    { "crime_types", "shoot_cop", 5 },
    -- spellings: a leading digit, reserved words
    { "handling_flags", "_1gear_boost", 1 }, { "surface_types", "default_", 0 }, { "car_nodes", "null_", 0 },
    -- the models are a set like any other
    { "models", "infernus", 411 }, { "models", "_711_c", 14668 }, { "models", "_8road2", 13626 },
  }
  for _, s in ipairs(samples) do
    local got = game[s[1]][s[2]]
    check(got == s[3], "game." .. s[1] .. "." .. s[2], got)
  end
  -- missing names and sets are nil, not errors
  check(game.weapon_types.not_a_weapon == nil, "game.missing_entry", game.weapon_types.not_a_weapon)
  check(game.no_such_set == nil, "game.missing_set", game.no_such_set)
  check(game.vehicle_colours == nil, "game.empty_set") -- no value in both decompilations yet
  -- a read is kept: the second is a plain table hit
  check(rawget(game.weapon_types, "ak47") == 30, "game.cached", rawget(game.weapon_types, "ak47"))
  check(rawget(game.weapon_types, "katana") == nil, "game.not_read_not_kept")
  -- listing and naming
  local l = game.list("weapon_types")
  check(l ~= nil and #l == 59, "game.list.weapon_types.count", l and #l)
  check(l ~= nil and l[1].name == "unarmed" and l[1].value == 0, "game.list.weapon_types.first")
  check(l ~= nil and l[59].name == "flare" and l[59].value == 58, "game.list.weapon_types.last")
  check(game.list("no_such_set") == nil, "game.list.unknown")
  check(game.name("weapon_types", 30) == "ak47", "game.name.weapon_types", game.name("weapon_types", 30))
  check(game.name("weapon_types", 12345) == nil, "game.name.unknown")
  check(game.name("no_such_set", 0) == nil, "game.name.unknown_set")
  -- an alias's value names the first entry: first_int_stat is people_killed_by_others's 120
  check(game.stats.first_int_stat == 120, "game.stats.first_int_stat", game.stats.first_int_stat)
  check(game.name("stats", 120) == "people_killed_by_others", "game.name.alias", game.name("stats", 120))
  check(game.name("models", 411) == "infernus", "game.name.models", game.name("models", 411))
end
