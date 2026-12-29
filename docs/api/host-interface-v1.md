<!-- GENERATED from api/host-interface.json by cmake/GenerateHostInterface.cmake. Do not edit. -->
# gtasamf host interface v1.1

What mods can call (imports from module `gtasamf`) and the events they can handle. Every
function returns `GTASAMF_OK` (0), a warning (> 0) or an error (< 0) and runs on the game's main
thread, inside the mod's own callbacks. A `str`, `bytes` or buffer is a pointer and a length into the
mod's memory; a pointer outside it stops the mod (a fault). A function whose capability is
unavailable on the running build returns `GTASAMF_E_UNAVAILABLE`.

**Phases**: L loading (in `on_loaded`), M menu (no game running), G game, U unloading (in `on_unloading`).

## Functions

### core

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_api_version()` | LMGU | always | The host interface version the core offers: major << 16 | minor. |
| `gtasamf_capability(i32 id)` | LMGU | always | 1 if the running build provides the capability (GTASAMF_CAP_*), 0 if not. |
| `gtasamf_log(i32 level, str text)` | LMGU | always | Writes a MOD_LOG line attributed to the mod (at most 100 lines a second; more are dropped). |
| `gtasamf_game_time_ms(out_i64 out)` | MG | always | The game clock in milliseconds. |
| `gtasamf_frame_counter(out_i32 out)` | MG | always | The game's frame counter. |
| `gtasamf_game_running()` | LMGU | always | 1 while a game runs, 0 otherwise. |

### player

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_player_position(out_vec3 out)` | G | `CAP_PLAYER` | The player's position. |
| `gtasamf_player_health(out_f32 out)` | G | `CAP_PLAYER` | The player's health. |
| `gtasamf_player_armour(out_f32 out)` | G | `CAP_PLAYER` | The player's armour. |
| `gtasamf_player_money(out_i32 out)` | G | `CAP_PLAYER` | The player's money. |
| `gtasamf_player_wanted_level(out_i32 out)` | G | `CAP_PLAYER` | The player's wanted level, 0 to 6. |
| `gtasamf_player_in_vehicle(out_i32 out_model)` | G | `CAP_PLAYER` | The model of the vehicle the player is in, or -1 on foot. |

### script

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_script_global_i32(i32 index, out_i32 out)` | G | `CAP_SCRIPT_VARS` | A global variable of the main mission script, by index, as an integer. |
| `gtasamf_script_global_f32(i32 index, out_f32 out)` | G | `CAP_SCRIPT_VARS` | A global variable of the main mission script, by index, as a float. |

### stats

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_stat_get(i32 id, out_f32 out)` | G | `CAP_STATS` | One of the game's statistics, by the game's stat id. |

### gangs

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_zone_count(out_i32 out)` | G | `CAP_GANGS` | How many gang territory zones there are. |
| `gtasamf_zone_get(i32 zone, out_zone_info out)` | G | `CAP_GANGS` | A territory zone's centre, owner and gang densities. |
| `gtasamf_gangs_set_fightable(i32 gang, i32 on)` | LMG | `CAP_GANGS` | Gang-war policy: whether a gang can be provoked into, and attack in, gang wars (the game's own: Ballas and Vagos). |
| `gtasamf_gangs_set_defensive_wars_anywhere(i32 on)` | LMG | `CAP_GANGS` | Gang-war policy: whether defensive wars can happen in any zone the player holds. |
| `gtasamf_gangs_set_zone_colour_mode(i32 mode)` | LMG | `CAP_GANGS` | Gang-war policy: how the map colours territories (GTASAMF_ZONE_COLOUR_*). |

### collectibles

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_collectible_count(i32 kind, out_i32 out)` | G | `CAP_COLLECTIBLES` | How many collectibles of a kind (GTASAMF_COLLECTIBLE_*) exist. |
| `gtasamf_collectible_get(i32 kind, i32 index, out_collectible out)` | G | `CAP_COLLECTIBLES` | A collectible's position and whether it was collected. |

### blips

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_blip_add(in_vec3 position, i32 icon, i32 colour_rgba, out_handle out)` | G | `CAP_BLIPS` | Adds a radar blip (GTASAMF_BLIP_*; the colour is used by BLIP_MARKER). Limit 64 per mod; removed at game restart and unload. |
| `gtasamf_blip_move(handle blip, in_vec3 position)` | G | `CAP_BLIPS` | Moves a blip. |
| `gtasamf_blip_set_always_visible(handle blip, i32 on)` | G | `CAP_BLIPS` | Shows the blip at the radar's edge when it's out of range. |
| `gtasamf_blip_remove(handle blip)` | G | `CAP_BLIPS` | Removes a blip. |

### notify

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_notify(str text, handle texture, f32 seconds)` | MG | `CAP_NOTIFY` | Shows a notification at the top right (text up to 256 bytes, an optional texture or 0, 1 to 10 seconds; 8 queued per mod). |
| `gtasamf_help_message(str text)` | G | `CAP_NOTIFY` | Shows the text in the game's own help box. |

### textures

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_texture_load(str path, out_handle out)` | LMG | always | Loads a PNG (up to 1024 pixels a side) from the mod's assets/ folder. Limit 32 per mod. |
| `gtasamf_texture_free(handle texture)` | LMGU | always | Frees a texture. |

### page

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_page_create(str title, out_handle out)` | LMG | always | Creates the mod's page in gtasamf's window (one per mod; title up to 64 bytes). |
| `gtasamf_page_set_items(handle page, in_page_items items)` | LMG | always | Replaces the page's lines (up to 64 items, each text up to 256 bytes). |

### settings

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_setting_get_i32(str name, i32 default_value, out_i32 out)` | LMGU | always | Reads a setting, or the default when it isn't set. |
| `gtasamf_setting_set_i32(str name, i32 value)` | LMGU | always | Writes a setting (kept between starts). |
| `gtasamf_setting_get_f32(str name, f32 default_value, out_f32 out)` | LMGU | always | Reads a setting, or the default. |
| `gtasamf_setting_set_f32(str name, f32 value)` | LMGU | always | Writes a setting. |
| `gtasamf_setting_get_str(str name, str default_value, out_bytes out, out_i32 out_len)` | LMGU | always | Reads a text setting (or the default) into the buffer; out_len gets its full length in bytes. |
| `gtasamf_setting_set_str(str name, str value)` | LMGU | always | Writes a text setting (up to 1 KiB). |

### data

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_data_size(out_i32 out)` | LMGU | always | The size of the mod's saved data, 0 when there's none. |
| `gtasamf_data_read(out_bytes buffer, out_i32 out_read)` | LMGU | always | Reads the mod's saved data into the buffer. |
| `gtasamf_data_write(bytes data)` | LMGU | always | Replaces the mod's saved data (up to 1 MiB; written safely). |

### debug

| Function | Phases | Capability | Description |
|---|---|---|---|
| `gtasamf_debug_i32(str name, var_i32 variable, i32 min, i32 max)` | LMG | always | Shows an integer variable in the debug menu, editable between min and max. |
| `gtasamf_debug_f32(str name, var_f32 variable, f32 min, f32 max)` | LMG | always | Shows a float variable. |
| `gtasamf_debug_bool(str name, var_bool variable)` | LMG | always | Shows a toggle (0 or 1). |
| `gtasamf_debug_text(str name, var_text buffer)` | LMG | always | Shows an editable text buffer. |
| `gtasamf_debug_action(str name, i32 id)` | LMG | always | Shows a button; pressing it raises gtasamf_on_debug_action(id). Limit 128 debug entries per mod. |

## Events

A mod defines (exports) the events it handles. The limit is the instructions one call may run.

| Event | Instruction limit | When |
|---|---|---|
| `gtasamf_on_loaded(i32 api_minor)` | 50000000 | After the mod is instantiated; api_minor is the core's minor version. |
| `gtasamf_on_game_start(i32 started_mid_game)` | 50000000 | On the first frame of a game, after its initialisation, or when the mod is enabled during one (started_mid_game = 1). |
| `gtasamf_on_frame(f32 dt_seconds)` | 5000000 | Each frame while a game runs. |
| `gtasamf_on_game_end()` | 5000000 | When the game shuts down or restarts. |
| `gtasamf_on_debug_action(i32 id)` | 5000000 | A debug-menu button of the mod was pressed. |
| `gtasamf_on_unloading()` | 5000000 | Before the mod is unloaded. |

## Constants

gtasamf's own constants. The game's values (weapon types, stats, model IDs...) are in
[game-values.md](game-values.md), by set: `gtasamf.game.weapon_types.ak47`.

| Name | Value | Meaning |
|---|---|---|
| `GTASAMF_OK` | 0 | success |
| `GTASAMF_W_OVERRIDDEN` | 1 | done, but another mod had set a different value (shared settings such as the gang policy) |
| `GTASAMF_E_PHASE` | -1 | not valid in the current lifecycle phase |
| `GTASAMF_E_HANDLE` | -2 | not a live handle of this mod |
| `GTASAMF_E_ARG` | -3 | an argument is out of range or malformed |
| `GTASAMF_E_LIMIT` | -4 | a per-mod limit was reached |
| `GTASAMF_E_UNAVAILABLE` | -5 | the capability isn't available on this build |
| `GTASAMF_E_NOT_FOUND` | -6 | no such item (setting, file, zone, collectible) |
| `GTASAMF_E_IO` | -7 | reading or writing a file failed |
| `GTASAMF_LOG_DEBUG` | 0 |  |
| `GTASAMF_LOG_INFO` | 1 |  |
| `GTASAMF_LOG_WARN` | 2 |  |
| `GTASAMF_LOG_ERROR` | 3 |  |
| `GTASAMF_CAP_PLAYER` | 1 |  |
| `GTASAMF_CAP_SCRIPT_VARS` | 2 |  |
| `GTASAMF_CAP_STATS` | 3 |  |
| `GTASAMF_CAP_GANGS` | 4 |  |
| `GTASAMF_CAP_COLLECTIBLES` | 5 |  |
| `GTASAMF_CAP_BLIPS` | 6 |  |
| `GTASAMF_CAP_NOTIFY` | 7 |  |
| `GTASAMF_GANG_BALLAS` | 0 |  |
| `GTASAMF_GANG_GROVE` | 1 |  |
| `GTASAMF_GANG_VAGOS` | 2 |  |
| `GTASAMF_GANG_RIFA` | 3 |  |
| `GTASAMF_GANG_DA_NANG` | 4 |  |
| `GTASAMF_GANG_MAFIA` | 5 |  |
| `GTASAMF_GANG_TRIADS` | 6 |  |
| `GTASAMF_GANG_AZTECAS` | 7 |  |
| `GTASAMF_GANG_UNUSED_1` | 8 |  |
| `GTASAMF_GANG_UNUSED_2` | 9 |  |
| `GTASAMF_ZONE_COLOUR_OWNER` | 0 | the game's own: a zone's colour blends the first three gangs' (Ballas, Families, Vagos) by strength |
| `GTASAMF_ZONE_COLOUR_DENSITY_BLEND` | 1 | every gang's colour blends into a zone's, by strength (as ExGangWars) |
| `GTASAMF_COLLECTIBLE_TAG` | 0 |  |
| `GTASAMF_COLLECTIBLE_SNAPSHOT` | 1 |  |
| `GTASAMF_COLLECTIBLE_HORSESHOE` | 2 |  |
| `GTASAMF_COLLECTIBLE_OYSTER` | 3 |  |
| `GTASAMF_COLLECTIBLE_UNIQUE_JUMP` | 4 |  |
| `GTASAMF_BLIP_MARKER` | 0 | a plain coloured marker (the colour argument) |
| `GTASAMF_BLIP_TAG` | 1 |  |
| `GTASAMF_BLIP_CAMERA` | 2 |  |
| `GTASAMF_BLIP_HORSESHOE` | 3 |  |
| `GTASAMF_BLIP_OYSTER` | 4 |  |
| `GTASAMF_BLIP_JUMP` | 5 |  |
| `GTASAMF_ITEM_TEXT` | 0 |  |
| `GTASAMF_ITEM_ICON_TEXT` | 1 |  |
| `GTASAMF_ITEM_SEPARATOR` | 2 |  |

## Structures

### `gtasamf_vec3` (12 bytes)

a position in metres.

| Field | Type | Meaning |
|---|---|---|
| `x` | `f32` |  |
| `y` | `f32` |  |
| `z` | `f32` |  |

### `gtasamf_zone_info` (24 bytes)

a gang territory zone.

| Field | Type | Meaning |
|---|---|---|
| `centre_x` | `f32` |  |
| `centre_y` | `f32` |  |
| `owner` | `i32` | the gang with the highest density, or -1 |
| `densities` | `u8[10]` | each gang's density, GTASAMF_GANG_* |
| `reserved` | `u8[2]` |  |

### `gtasamf_collectible` (16 bytes)

a collectible's place and state.

| Field | Type | Meaning |
|---|---|---|
| `position` | `vec3` |  |
| `collected` | `i32` | 1 collected, 0 not |

### `gtasamf_page_item` (16 bytes)

one line of a mod page.

| Field | Type | Meaning |
|---|---|---|
| `kind` | `i32` | GTASAMF_ITEM_* |
| `texture` | `i32` | a texture handle for ITEM_ICON_TEXT, else 0 |
| `text` | `i32` | pointer to UTF-8 text in the mod's memory |
| `text_len` | `i32` |  |
