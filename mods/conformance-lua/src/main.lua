-- 006 T028: the Lua conformance mod. The same checks as conformance-c (mods/conformance-c/
-- conformance_checks.h) through the gtasamf table: results are return values, errors nil + code.
local g = gtasamf
local C = require("lib.checks")
local game_values = require("lib.game_values")
local check, is, near = C.check, C.is, C.near

-- mods/conformance-c/known_state.h
local KS = {
  pos = { 100.0, -200.0, 10.5 }, health = 75.0, armour = 50.0, money = 12345, wanted = 2, vehicle = 411,
  gi32 = { 3, 7 }, gf32 = { 4, 2.5 }, stat = { 22, 12.0 }, zones = 2, zone0 = { 10.0, 20.0, 1, 200 },
  tags = 2, tag0_x = 1.0, action = 7,
}

local strict, frames, starts, actions, texture, page = false, 0, 0, 0, 0, 0
local cells = {}

check(g.API_VERSION == "1.1", "API_VERSION")
-- the entry script runs in the loading phase, like on_loaded
is(g.E_PHASE, "game_time_ms.phase.entry", g.game_time_ms())

function on_loaded(api_minor)
  g.log(g.LOG_INFO, "conformance-lua on_loaded api_minor=" .. api_minor)
  check(api_minor == 1, "on_loaded.api_minor", api_minor)
  strict = (g.setting_get_i32("conformance.strict", 0)) == 1

  -- core
  check(g.api_version() == 0x10001, "api_version")
  game_values()
  for cap = g.CAP_PLAYER, g.CAP_NOTIFY do
    local r = g.capability(cap)
    check(strict and r == 1 or (not strict and (r == 0 or r == 1)), "capability", r)
  end
  check(g.capability(99) == 0, "capability.unknown")
  is(g.OK, "log", g.log(g.LOG_DEBUG, "a debug line"))
  is(g.E_ARG, "log.bad_level", g.log(9, "bad level"))
  check(g.game_running() == 0, "game_running.loading")
  is(g.E_PHASE, "game_time_ms.phase", g.game_time_ms())
  is(g.E_PHASE, "frame_counter.phase", g.frame_counter())

  -- game-only groups refuse the loading phase
  is(g.E_PHASE, "player_position.phase", g.player_position())
  is(g.E_PHASE, "script_global_i32.phase", g.script_global_i32(3))
  is(g.E_PHASE, "stat_get.phase", g.stat_get(22))
  is(g.E_PHASE, "zone_count.phase", g.zone_count())
  is(g.E_PHASE, "collectible_count.phase", g.collectible_count(g.COLLECTIBLE_TAG))
  is(g.E_PHASE, "blip_add.phase", g.blip_add(0, 0, 0, g.BLIP_MARKER, 0))
  is(g.E_PHASE, "notify.phase", g.notify("hi", 0, 2.0))
  is(g.E_PHASE, "help_message.phase", g.help_message("hi"))

  -- the gang policy
  local gangs = (strict or g.capability(g.CAP_GANGS) == 1) and g.E_ARG or g.E_UNAVAILABLE
  if strict then
    is(g.OK, "gangs_set_fightable", g.gangs_set_fightable(g.GANG_GROVE, 1))
    is(g.OK, "gangs_set_defensive_wars_anywhere", g.gangs_set_defensive_wars_anywhere(1))
    is(g.OK, "gangs_set_zone_colour_mode", g.gangs_set_zone_colour_mode(g.ZONE_COLOUR_DENSITY_BLEND))
  end
  is(gangs, "gangs_set_fightable.bad_gang", g.gangs_set_fightable(42, 1))
  is(gangs, "gangs_set_zone_colour_mode.bad_mode", g.gangs_set_zone_colour_mode(5))

  -- textures
  texture = g.texture_load("icon.png")
  check(texture ~= nil and texture ~= 0, "texture_load", texture)
  is(g.E_ARG, "texture_load.outside", g.texture_load("../mod.ini"))
  is(g.E_NOT_FOUND, "texture_load.missing", g.texture_load("missing.png"))
  local second = g.texture_load("icon.png")
  is(g.OK, "texture_free", g.texture_free(second))
  is(g.E_HANDLE, "texture_free.twice", g.texture_free(second))

  -- the page
  page = g.page_create("Conformance")
  check(page ~= nil, "page_create")
  is(g.E_LIMIT, "page_create.limit", g.page_create("Another"))
  is(g.OK, "page_set_items", g.page_set_items(page, {
    { kind = g.ITEM_TEXT, text = "plain text" },
    { kind = g.ITEM_ICON_TEXT, texture = texture, text = "with an icon" },
    { kind = g.ITEM_SEPARATOR },
  }))
  is(g.E_ARG, "page_set_items.bad_kind", g.page_set_items(page, { { kind = 9, text = "x" } }))
  is(g.E_HANDLE, "page_set_items.bad_handle", g.page_set_items(page + 1, {}))

  -- settings
  is(g.OK, "setting_set_i32", g.setting_set_i32("count", -42))
  check(g.setting_get_i32("count", 1) == -42, "setting_get_i32")
  check(g.setting_get_i32("never.set", 99) == 99, "setting_get_i32.default")
  is(g.OK, "setting_set_f32", g.setting_set_f32("scale", 1.25))
  check(near(g.setting_get_f32("scale", 0), 1.25), "setting_get_f32")
  is(g.OK, "setting_set_str", g.setting_set_str("greeting", "hola, mundo"))
  check(g.setting_get_str("greeting", "x") == "hola, mundo", "setting_get_str")
  check(g.setting_get_str("never.set", "fallback") == "fallback", "setting_get_str.default")
  is(g.E_ARG, "setting_set_i32.bad_name", g.setting_set_i32("bad name!", 1))

  -- saved data
  is(g.OK, "data_write", g.data_write("saved-progress-123"))
  check(g.data_size() == 18, "data_size")
  check(g.data_read() == "saved-progress-123", "data_read")

  -- debug entries: cells in the runtime's memory
  cells.i32 = g.debug_i32("an int", 5, 0, 10)
  check(cells.i32 ~= nil and cells.i32.value == 5, "debug_i32")
  is(g.E_ARG, "debug_i32.bad_range", g.debug_i32("backwards", 5, 10, 0))
  cells.f32 = g.debug_f32("a float", 0.5, 0, 1)
  check(cells.f32 ~= nil and near(cells.f32.value, 0.5), "debug_f32")
  cells.bool = g.debug_bool("a toggle", false)
  check(cells.bool ~= nil and cells.bool.value == false, "debug_bool")
  cells.text = g.debug_text("a text", 32, "hello")
  check(cells.text ~= nil and cells.text.value == "hello", "debug_text")
  cells.text.value = "changed"
  check(cells.text.value == "changed", "debug_text.set")
  is(g.OK, "debug_action", g.debug_action("press me", KS.action))
  lua_errors()
  C.summary("on_loaded")
end

-- The language's own error handling (research R18: Lua's throw and try are an Asyncify unwind,
-- not longjmp): every way a script raises and catches errors must still behave as in PUC Lua.
function lua_errors()
  local ok, e = pcall(error, "plain")
  check(not ok and e == "plain", "lua.pcall_error", e)
  ok, e = pcall(function() error({ code = 7 }) end)
  check(not ok and type(e) == "table" and e.code == 7, "lua.error_table", e)
  ok, e = pcall(function() error("with position") end)
  check(not ok and e:find("main.lua:%d+: with position") ~= nil, "lua.error_position", e)
  ok, e = pcall(function() error("level 2", 2) end)
  check(not ok and e == "level 2" or (e and e:find("level 2")), "lua.error_level", e)
  -- nested: the inner pcall catches, the outer one sees success, then its own error
  local inner_ok, outer_ok, outer_e
  outer_ok, outer_e = pcall(function()
    inner_ok = pcall(error, "inner")
    error("outer")
  end)
  check(inner_ok == false and not outer_ok and outer_e:find("outer") ~= nil, "lua.pcall_nested", outer_e)
  -- runtime errors from the VM and from C functions
  ok, e = pcall(function() local t = nil; return t.x end)
  check(not ok and e:find("attempt to index") ~= nil, "lua.vm_error", e)
  ok, e = pcall(string.rep)
  check(not ok and e:find("bad argument") ~= nil, "lua.c_error", e)
  ok, e = pcall(string.format, "%d", "x")
  check(not ok and e:find("bad argument") ~= nil, "lua.format_error", e)
  -- xpcall's handler runs with the error, and its result comes back
  ok, e = xpcall(function() error("handled") end, function(m) return "handler: " .. m end)
  check(not ok and e:find("^handler: .*handled") ~= nil, "lua.xpcall", e)
  ok, e = xpcall(function() return 5 end, print)
  check(ok and e == 5, "lua.xpcall_ok", e)
  -- an error in a metamethod
  local mt = setmetatable({}, { __add = function() error("no adding") end })
  ok, e = pcall(function() return mt + 1 end)
  check(not ok and e:find("no adding") ~= nil, "lua.metamethod_error", e)
  -- coroutines: an error ends the coroutine and comes out of resume; yields cross pcall
  local co = coroutine.create(function() coroutine.yield(1); error("in coroutine") end)
  local r1, v1 = coroutine.resume(co)
  local r2, v2 = coroutine.resume(co)
  check(r1 and v1 == 1 and not r2 and v2:find("in coroutine") ~= nil and coroutine.status(co) == "dead",
    "lua.coroutine_error", v2)
  local w = coroutine.wrap(function() local okk = pcall(function() coroutine.yield("across") end); return okk end)
  check(w() == "across" and w() == true, "lua.yield_across_pcall", nil)
  -- an error 10,000 Lua calls deep comes back to the pcall at the top. (Not recursing until the
  -- stack overflows: Lua may grow its stack to a million slots first, which took a minute in game.)
  local function down(n) if n == 0 then error("deep") end return down(n - 1) + 1 end
  ok, e = pcall(down, 10000)
  check(not ok and e:find("deep") ~= nil, "lua.deep_error", e)
  local function cdown(n) return pcall(cdown, n + 1) end
  ok = pcall(cdown, 1)
  check(ok, "lua.c_stack_overflow_caught", ok)
  -- and after all that, the state still works
  ok, e = pcall(function() return ("%d-%s"):format(42, "ok") end)
  check(ok and e == "42-ok", "lua.after_errors", e)
end

function on_game_start(mid_game)
  starts = starts + 1
  check(mid_game == false, "on_game_start.mid_game", mid_game)
  check(g.game_running() == 1, "game_running")
  local t = g.game_time_ms()
  check(t ~= nil and t >= 0, "game_time_ms", t)
  check(g.frame_counter() ~= nil, "frame_counter")

  if not strict then
    if g.capability(g.CAP_PLAYER) == 1 then
      check(g.player_position() ~= nil, "player_position")
      local h = g.player_health()
      check(h ~= nil and h >= 0 and h <= 1000, "player_health.plausible", h)
    else
      is(g.E_UNAVAILABLE, "player_position.unavailable", g.player_position())
    end
    C.summary("on_game_start")
    return
  end

  -- player
  -- structures are their fields: x, y, z (no table)
  local px, py, pz = g.player_position()
  check(near(px, KS.pos[1]) and near(py, KS.pos[2]) and near(pz, KS.pos[3]), "player_position")
  check(near(g.player_health(), KS.health), "player_health")
  check(near(g.player_armour(), KS.armour), "player_armour")
  check(g.player_money() == KS.money, "player_money")
  check(g.player_wanted_level() == KS.wanted, "player_wanted_level")
  check(g.player_in_vehicle() == KS.vehicle, "player_in_vehicle")

  -- script globals, stats
  check(g.script_global_i32(KS.gi32[1]) == KS.gi32[2], "script_global_i32")
  check(near(g.script_global_f32(KS.gf32[1]), KS.gf32[2]), "script_global_f32")
  is(g.E_ARG, "script_global_i32.negative", g.script_global_i32(-1))
  is(g.E_NOT_FOUND, "script_global_i32.missing", g.script_global_i32(9999))
  check(near(g.stat_get(KS.stat[1]), KS.stat[2]), "stat_get")

  -- zones
  check(g.zone_count() == KS.zones, "zone_count")
  local zx, zy, owner, densities = g.zone_get(0)
  check(near(zx, KS.zone0[1]) and near(zy, KS.zone0[2]) and owner == KS.zone0[3]
    and densities[g.GANG_GROVE + 1] == KS.zone0[4], "zone_get")
  is(g.E_NOT_FOUND, "zone_get.missing", g.zone_get(KS.zones))
  is(g.OK, "gangs_set_fightable.game", g.gangs_set_fightable(g.GANG_AZTECAS, 1))

  -- collectibles
  check(g.collectible_count(g.COLLECTIBLE_TAG) == KS.tags, "collectible_count")
  local cx, _, _, collected = g.collectible_get(g.COLLECTIBLE_TAG, 0)
  check(collected == true and near(cx, KS.tag0_x), "collectible_get")
  is(g.E_NOT_FOUND, "collectible_get.missing", g.collectible_get(g.COLLECTIBLE_TAG, KS.tags))
  is(g.E_ARG, "collectible_count.bad_kind", g.collectible_count(17))

  -- blips
  local b = g.blip_add(1, 2, 3, g.BLIP_MARKER, 0xff0000ff)
  check(b ~= nil, "blip_add")
  is(g.OK, "blip_move", g.blip_move(b, 4, 5, 6))
  is(g.OK, "blip_set_always_visible", g.blip_set_always_visible(b, 1))
  is(g.OK, "blip_remove", g.blip_remove(b))
  is(g.E_HANDLE, "blip_remove.twice", g.blip_remove(b))
  is(g.E_HANDLE, "blip_move.bad_handle", g.blip_move(12345, 1, 2, 3))
  is(g.E_ARG, "blip_add.bad_icon", g.blip_add(1, 2, 3, 99, 0))
  check(g.blip_add(1, 2, 3, g.BLIP_TAG, 0) ~= nil, "blip_add.kept")

  -- notifications
  is(g.OK, "notify", g.notify("Conformance running", texture, 3.0))
  is(g.E_ARG, "notify.bad_seconds", g.notify("too short", 0, 0.5))
  is(g.E_HANDLE, "notify.bad_texture", g.notify("bad texture", texture + 1, 2.0))
  is(g.OK, "help_message", g.help_message("Conformance help"))
  C.summary("on_game_start")
end

function on_frame(dt)
  frames = frames + 1
  if frames == 3 then
    check(dt > 0 and dt < 1, "on_frame", dt)
    C.summary("on_frame")
  end
end

function on_game_end()
  check(frames >= 3 and starts == 1, "on_game_end", frames)
  C.summary("on_game_end")
end

function on_debug_action(id)
  actions = actions + 1
  check(id == KS.action, "on_debug_action", id)
  C.summary("on_debug_action")
end

function on_unloading()
  check(g.setting_get_i32("count", 0) ~= nil, "setting_get_i32.unloading")
  check(g.data_size() ~= nil, "data_size.unloading")
  is(g.E_PHASE, "page_create.unloading", g.page_create("Late"))
  is(g.E_PHASE, "debug_bool.unloading", g.debug_bool("late", false))
  is(g.OK, "texture_free.unloading", g.texture_free(texture))
  if strict then check(actions == 1, "on_debug_action.count", actions) end
  C.summary("on_unloading")
  g.log(C.fail == 0 and g.LOG_INFO or g.LOG_ERROR,
    ("DONE conformance-lua pass=%d fail=%d"):format(C.pass, C.fail))
end
