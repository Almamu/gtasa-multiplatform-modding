-- 006 T051: Collectibles on Radar, a port of kong78's mod (Apache-2.0, see NOTICE) to gtasamf's
-- host interface, in Lua.
--
-- The uncollected tags, snapshots, horseshoes, oysters and unique stunt jumps within `range` of
-- the player get a radar blip in their kind's colour; a kind with none in range shows its nearest
-- at the radar's edge (show_nearest). Collected ones lose their blip within about a second.
--
-- The settings mirror CollectiblesOnRadar.SA.ini's [MAIN] and [COLORS] (same names, same
-- defaults), in gtasamf/mod-data/collectibles-on-radar/settings.ini, written on the first start:
--   show_tags, show_snapshots, show_horseshoes, show_oysters, show_usjs, show_nearest = 1 or 0
--   color_tag, color_snapshot, color_horseshoe, color_oyster, color_usj = #RRGGBB or #RRGGBBAA
--   range = how near, in metres, a collectible gets a blip (new: v1's blips aren't the radar's
--           traces, and there are at most 64 of them)
-- The on/off key is gtasamf's Mods window; [EXTRA]'s street pickups aren't in v1.
local g = gtasamf

local KINDS = {
  { id = g.COLLECTIBLE_TAG, key = "tag", show = "show_tags", name = "Tags", verb = "sprayed", colour = "#55FF55" },
  { id = g.COLLECTIBLE_SNAPSHOT, key = "snapshot", show = "show_snapshots", name = "Snapshots", verb = "taken", colour = "#FFA1D0" },
  { id = g.COLLECTIBLE_HORSESHOE, key = "horseshoe", show = "show_horseshoes", name = "Horseshoes", verb = "found", colour = "#93C0EE" },
  { id = g.COLLECTIBLE_OYSTER, key = "oyster", show = "show_oysters", name = "Oysters", verb = "found", colour = "#FFFF99" },
  { id = g.COLLECTIBLE_UNIQUE_JUMP, key = "usj", show = "show_usjs", name = "Unique stunt jumps", verb = "done", colour = "#CC99FF" },
}
local MAX_BLIPS = 64 -- the host's limit per mod
local REFRESH = 1.0  -- seconds between blip updates (each a scan over five frames)
local PAGE_EVERY = 5.0

local settings = {}
local blips = {}      -- "<kind>:<index>" -> { handle =, always = }
local since, since_page = REFRESH, PAGE_EVERY
local page = nil
local counts = {}     -- kind id -> { total =, collected = }
local scan = nil      -- the refresh under way: { x =, y = (the player), near =, nearest =, kind = next kind's index }

-- "#RRGGBB" (opaque) or "#RRGGBBAA" -> 0xRRGGBBAA, or nil
local function parse_colour(s)
  local hex = type(s) == "string" and s:match("^#(%x+)$")
  if not hex then return nil end
  if #hex == 6 then return tonumber(hex, 16) * 256 + 0xFF end
  if #hex == 8 then return tonumber(hex, 16) end
  return nil
end

local function read_settings()
  local function int(name, default)
    local v = g.setting_get_i32(name, default) or default
    g.setting_set_i32(name, v) -- written back, so the player finds every setting in the file
    return v
  end
  for _, k in ipairs(KINDS) do
    settings[k.show] = int(k.show, 1) ~= 0
    local name = "color_" .. k.key
    local text = g.setting_get_str(name, k.colour) or k.colour
    local rgba = parse_colour(text)
    if not rgba then
      g.log(g.LOG_WARN, name .. " = " .. tostring(text) .. " isn't #RRGGBB or #RRGGBBAA: using " .. k.colour)
      text, rgba = k.colour, parse_colour(k.colour)
    end
    g.setting_set_str(name, text)
    settings[name] = rgba
  end
  settings.show_nearest = int("show_nearest", 1) ~= 0
  local range = g.setting_get_f32("range", 250.0) or 250.0
  if range < 10 then range = 10 end
  g.setting_set_f32("range", range)
  settings.range = range
end

-- The collectibles never move, so each one's position is read once per game, LOAD_PER_FRAME a
-- frame, into `cache`. After that only whether each is collected is re-read: at each refresh for
-- the ones with a blip (so a collected one loses it within a second), and POLL_PER_FRAME a frame
-- in the background for the rest (the page's counts: a round of the ~320 in about 3 s). The blips
-- are worked out from the cache, one kind a frame, with no host calls.
local LOAD_PER_FRAME = 40
local POLL_PER_FRAME = 4
local cache = nil     -- this game's: cache[k] = { n =, x = {}, y = {}, z = {}, got = {} }; .ready
local cursor = nil    -- the next item to load, then to poll: { k =, i = }
local available = false

local function next_item(c)
  c.i = c.i + 1
  while c.i >= cache[c.k].n do
    c.k, c.i = c.k % #KINDS + 1, 0
    if c.k == 1 then return true end -- went round
  end
  return false
end

local function start_cache()
  cache = {}
  for k, kind in ipairs(KINDS) do
    cache[k] = { n = g.collectible_count(kind.id) or 0, x = {}, y = {}, z = {}, got = {} }
  end
  cursor = { k = 1, i = -1 }
  if next_item(cursor) then cache.ready = true end -- nothing to load
end

local function load_step()
  for _ = 1, LOAD_PER_FRAME do
    local c, k = cache[cursor.k], cursor.k
    local x, y, z, got = g.collectible_get(KINDS[k].id, cursor.i)
    c.x[cursor.i], c.y[cursor.i], c.z[cursor.i], c.got[cursor.i] = x or 0, y or 0, z or 0, got == true
    if next_item(cursor) then
      cache.ready = true
      return
    end
  end
end

-- An item collected since it was last read loses its blip at once.
local function poll_step()
  for _ = 1, POLL_PER_FRAME do
    local k, i = cursor.k, cursor.i
    local x, _, _, got = g.collectible_get(KINDS[k].id, i)
    if x and got and not cache[k].got[i] then
      cache[k].got[i] = true
      local key = k * 10000 + i
      local b = blips[key]
      if b then
        g.blip_remove(b.handle)
        blips[key] = nil
      end
    end
    next_item(cursor)
  end
end

-- A candidate blip: { key = kind * 10000 + index (a number: turning an index into text goes
-- through the C library's formatting, which costs far more than the scan), kind =, x =, y =, z =, d2 = }.
local function candidate(k, i, d2)
  local c = cache[k]
  return { key = k * 10000 + i, kind = KINDS[k], x = c.x[i], y = c.y[i], z = c.z[i], d2 = d2 }
end

-- At a refresh: the items with a blip, re-read, so one just collected loses its blip now.
local function check_blipped()
  for key, b in pairs(blips) do
    local k, i = key // 10000, key % 10000
    local x, _, _, got = g.collectible_get(KINDS[k].id, i)
    if x and got then
      cache[k].got[i] = true
      g.blip_remove(b.handle)
      blips[key] = nil
    end
  end
end

-- Only an item in range gets a table during the loop; the kind's nearest is kept as an index.
local function scan_kind(s, k)
  local kind, c = KINDS[k], cache[k]
  local px, py, near = s.x, s.y, s.near
  local range2 = settings.range * settings.range
  local xs, ys, got = c.x, c.y, c.got
  local collected_count = 0
  local show = settings[kind.show]
  local best_i, best_d2 = nil, math.huge
  for i = 0, c.n - 1 do
    if got[i] then
      collected_count = collected_count + 1
    elseif show then
      local dx, dy = xs[i] - px, ys[i] - py
      local d2 = dx * dx + dy * dy
      if d2 <= range2 then
        near[#near + 1] = candidate(k, i, d2)
      elseif d2 < best_d2 then
        best_i, best_d2 = i, d2
      end
    end
  end
  if best_i then s.nearest[kind.id] = candidate(k, best_i, best_d2) end
  counts[kind.id] = { total = c.n, collected = collected_count }
end

-- What should have a blip now: { key, kind, position, always } sorted nearest first.
local function choose(s)
  local near, nearest = s.near, s.nearest
  table.sort(near, function(a, b) return a.d2 < b.d2 end)
  -- room for one nearest per kind; the rest, nearest first
  local out, has_near = {}, {}
  local room = MAX_BLIPS - #KINDS
  for i = 1, math.min(#near, room) do
    out[#out + 1] = near[i]
    has_near[near[i].kind.id] = true
  end
  if settings.show_nearest then
    for _, k in ipairs(KINDS) do
      local w = nearest[k.id]
      if w and not has_near[k.id] then
        w.always = true
        out[#out + 1] = w
      end
    end
  end
  return out
end

local function apply(want)
  local keep = {}
  for _, w in ipairs(want) do keep[w.key] = w end
  for key, b in pairs(blips) do
    if not keep[key] then
      g.blip_remove(b.handle)
      blips[key] = nil
    end
  end
  for _, w in ipairs(want) do
    local b = blips[w.key]
    if not b then
      local h = g.blip_add(w.x, w.y, w.z, g.BLIP_MARKER, settings["color_" .. w.kind.key])
      if h then
        b = { handle = h, always = false }
        blips[w.key] = b
      end
    end
    local always = w.always == true
    if b and b.always ~= always then
      g.blip_set_always_visible(b.handle, always and 1 or 0)
      b.always = always
    end
  end
end

local function update_page(in_game)
  if not page then return end
  local items = {}
  if not in_game then
    items[1] = { kind = g.ITEM_TEXT, text = "Start or load a game to see what's left to find." }
  elseif g.capability(g.CAP_COLLECTIBLES) == 0 or g.capability(g.CAP_BLIPS) == 0 then
    items[1] = { kind = g.ITEM_TEXT, text = "This build can't show collectibles to mods." }
  else
    for _, k in ipairs(KINDS) do
      local c = counts[k.id]
      if c then
        local state = settings[k.show] and "" or " (not shown)"
        items[#items + 1] = { kind = g.ITEM_TEXT,
          text = string.format("%s: %d of %d %s%s", k.name, c.collected, c.total, k.verb, state) }
      end
    end
  end
  items[#items + 1] = { kind = g.ITEM_SEPARATOR, text = "" }
  local n = 0
  for _ in pairs(blips) do n = n + 1 end
  items[#items + 1] = { kind = g.ITEM_TEXT, text = string.format("On the radar: %d (within %d m, and the nearest of each kind)", n, math.floor(settings.range)) }
  items[#items + 1] = { kind = g.ITEM_TEXT, text = "Settings: gtasamf/mod-data/collectibles-on-radar/settings.ini" }
  g.page_set_items(page, items)
end

function on_loaded()
  read_settings()
  page = g.page_create("Collectibles on Radar")
  update_page(false)
end

function on_game_start()
  blips = {} -- a new game: the core removed the last one's
  scan, cache, cursor = nil, nil, nil
  since, since_page = REFRESH, PAGE_EVERY
  available = g.capability(g.CAP_COLLECTIBLES) == 1 and g.capability(g.CAP_BLIPS) == 1
end

function on_frame(dt)
  since_page = since_page + dt
  if not available then
    if since_page >= PAGE_EVERY then update_page(true); since_page = 0 end
    return
  end
  if not cache then start_cache() end
  if not cache.ready then
    load_step()
    return
  end
  since = since + dt
  if scan then
    scan_kind(scan, scan.kind)
    scan.kind = scan.kind + 1
    if scan.kind > #KINDS then
      apply(choose(scan))
      scan = nil
    end
  elseif since >= REFRESH then
    check_blipped()
    local px, py = g.player_position()
    if px then scan = { x = px, y = py, near = {}, nearest = {}, kind = 1 } end
    since = 0
  else
    poll_step()
  end
  if since_page >= PAGE_EVERY then
    since_page = 0
    update_page(true)
  end
end

function on_game_end()
  blips = {} -- the core removes a mod's blips when the game ends
  scan, cache, cursor = nil, nil, nil
  update_page(false)
end
