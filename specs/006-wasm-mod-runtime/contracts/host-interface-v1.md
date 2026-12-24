# Contract: Host Interface v1.0

The mod-facing API. The definitive form is `api/host-interface.json`. This page is the design;
`docs/api/host-interface-v1.md` is generated from the JSON. All imports come from module
`"gtasamf"`. Types are WASM `i32`/`i64`/`f32`/`f64`. `ptr` and `len` are an offset and a length into
the mod's linear memory, checked on every call. Strings are UTF-8, passed as `ptr, len`.

## Conventions

- Functions return `i32` status codes unless stated: `0` ok, negative errors (`GTASAMF_E_PHASE`
  −1, `_HANDLE` −2, `_ARG` −3, `_LIMIT` −4, `_UNAVAILABLE` −5, `_NOT_FOUND` −6, `_IO` −7), positive
  warnings (`GTASAMF_W_OVERRIDDEN` 1). Values come back through out-pointers.
- **Fatal arguments**: a `ptr`/`len` outside the mod's memory terminates the mod (a fault). Every
  other bad argument returns an error.
- **Phases**: L = loading, M = menu, G = game, U = unloading. **Threading**: everything runs on the
  game's main thread, inside the mod's own callbacks.
- **Capability**: each group has a capability id. `gtasamf_capability(id) → 1/0` (any phase) says
  whether the running build provides it. Calls to an unavailable capability return
  `GTASAMF_E_UNAVAILABLE` and never fabricate data.

## Events (exports the mod may define)

| Export | Args | When | Instruction limit |
|---|---|---|---|
| `gtasamf_on_loaded` | `(i32 api_minor)` | after instantiation | 50M |
| `gtasamf_on_game_start` | `(i32 started_mid_game)` | the first frame of a game, after its initialisation (or when the mod is enabled during one) | 50M |
| `gtasamf_on_frame` | `(f32 dt_seconds)` | each game frame while a game runs | 5M |
| `gtasamf_on_game_end` | `()` | the game shuts down or restarts | 5M |
| `gtasamf_on_debug_action` | `(i32 id)` | a debug-menu action was pressed | 5M |
| `gtasamf_on_unloading` | `()` | before the mod is unloaded | 5M |

A mod also exports its memory and `gtasamf_alloc(len) → ptr`, which the runtime provides, for
returning strings.

## Functions

| Group (capability) | Function | Phases | Notes |
|---|---|---|---|
| core (always) | `gtasamf_api_version() → i32` | any | `major << 16 \| minor` |
| | `gtasamf_capability(i32 id) → i32` | any | 1 available, 0 not |
| | `gtasamf_log(i32 level, ptr, len)` | any | `MOD_LOG` line attributed to the mod |
| | `gtasamf_game_time_ms(ptr out_i64)` | M G | game clock |
| | `gtasamf_frame_counter(ptr out_i32)` | M G | |
| | `gtasamf_game_running() → i32` | any | |
| player (`CAP_PLAYER`) | `gtasamf_player_position(ptr out_vec3)` | G | metres |
| | `gtasamf_player_health(ptr out_f32)`, `_armour`, `_money(ptr out_i32)`, `_wanted_level(ptr out_i32)` | G | |
| | `gtasamf_player_in_vehicle(ptr out_i32 model)` | G | −1 on foot |
| script (`CAP_SCRIPT_VARS`) | `gtasamf_script_global_i32(i32 index, ptr out)`, `_f32` | G | main script's globals by index |
| stats (`CAP_STATS`) | `gtasamf_stat_get(i32 id, ptr out_f32)` | G | the game's stat ids |
| gangs (`CAP_GANGS`) | `gtasamf_zone_count(ptr out)` | G | territory zones |
| | `gtasamf_zone_info(i32 zone, ptr out_zone_info)` | G | centre, gang densities[10], owner |
| | `gtasamf_gangs_set_fightable(i32 gang, i32 on)` | L M G | policy (data-model.md) |
| | `gtasamf_gangs_set_defensive_wars_anywhere(i32 on)` | L M G | policy |
| | `gtasamf_gangs_set_zone_colour_mode(i32 mode)` | L M G | `OWNER`, `DENSITY_BLEND` |
| collectibles (`CAP_COLLECTIBLES`) | `gtasamf_collectible_count(i32 kind, ptr out)` | G | kinds: tag, snapshot, horseshoe, oyster, unique jump |
| | `gtasamf_collectible_get(i32 kind, i32 i, ptr out_collectible)` | G | position, collected |
| blips (`CAP_BLIPS`) | `gtasamf_blip_add(ptr vec3, i32 icon, i32 colour, ptr out_handle)` | G | standard icon or a coloured marker |
| | `gtasamf_blip_move(h, ptr vec3)`, `_set_always_visible(h, i32)`, `_remove(h)` | G | always visible = shown at the radar's edge |
| notify (`CAP_NOTIFY`) | `gtasamf_notify(ptr, len, i32 texture, f32 seconds)` | M G | gtasamf's toast |
| | `gtasamf_help_message(ptr, len)` | G | the game's own help box |
| textures (always) | `gtasamf_texture_load(ptr path, len, ptr out_handle)`, `_free(h)` | L M G | PNG in the mod's `assets/` |
| page (always) | `gtasamf_page_create(ptr title, len, ptr out_handle)` | L M G | one per mod, in gtasamf's window |
| | `gtasamf_page_set_items(h, ptr items, i32 count)` | L M G | text, icon+text, separator |
| settings (always) | `gtasamf_setting_get_i32/f32/bool/str`, `_set_*` | L M G U | name + default |
| data (always) | `gtasamf_data_size(ptr out)`, `_read(ptr, len, ptr out_read)`, `_write(ptr, len)` | L M G U | ≤ 1 MiB |
| debug (always) | `gtasamf_debug_i32(ptr name, len, ptr var, i32 min, i32 max)`, `_f32`, `_bool`, `_text(…, i32 cap)`, `_action(ptr name, len, i32 id)` | L M G | entries in the debug menu |

(About 45 functions; exact signatures, structure layouts in linear memory (`vec3` = 3×f32,
`zone_info`, `collectible`, page `item`) and the constant values are fixed in
`api/host-interface.json`.)

## Versioning

v1.0. Additions bump the minor; anything that breaks a compiled `.wasm` bumps the major
(Principle V). A function is deprecated for at least one minor before it's removed.

## Availability in this feature

| Capability | Retail PC 1.0 | sa_modern |
|---|---|---|
| player, script vars, stats, gangs, collectibles, blips, notify | ✅ (symbols) | ✅ (game table) |
| everything else | ✅ (core) | ✅ (core) |

A missing symbol or table entry turns its capability off on that build.

## Language bindings

The same functions and events in every v1 language, generated from `api/host-interface.json`
(research R15):

| Language | Binding | Errors |
|---|---|---|
| C / C++ | `#include <gtasamf/mod/gtasamf.h>` | status codes |
| Rust | crate `gtasamf` | `Result<T, gtasamf::Error>` |
| Lua | the `gtasamf` table in the Lua runtime | `nil, code` |
| JavaScript | `import * as gtasamf from "gtasamf"` in the JS runtime | thrown `GtasamfError` |

Names follow each language's convention (`gtasamf_player_position` becomes
`gtasamf::player_position()` in Rust, `gtasamf.player_position()` in Lua and JavaScript). The meaning
and phases are identical.
