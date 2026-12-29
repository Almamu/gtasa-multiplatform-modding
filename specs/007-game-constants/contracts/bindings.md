# Contract: Game Values in Each Language

Host interface 1.1. A value is `<set>.<entry>` in every language (research R5, R6). The examples
use `weapon_types.ak47` = 30 (the game's `WEAPONTYPE_AK47`) and `models.infernus` = 411
(`MODEL_INFERNUS`).

## C++

```cpp
#include <gtasamf/mod/game.h>         // every set but models
#include <gtasamf/mod/game_models.h>  // models

using namespace gtasamf;
std::int32_t w = game::weapon_types::ak47;      // inline constexpr, 30
std::int32_t m = game::models::infernus;        // 411
std::int32_t s = game::stats::respect_total;    // the game's stat names have no prefix
std::int32_t d = game::models::_711_c;          // a leading digit gets a `_`

for (const game::entry& e : game::sets::weapon_types) { /* e.name, e.value, game order */ }
const char* n = game::name(game::sets::weapon_types, 30);   // "ak47"; nullptr if unknown
```

## C

The same headers; one macro per value, the C++ path in upper case.

```c
int w = GTASAMF_GAME_WEAPON_TYPES_AK47;          /* (30) */
int m = GTASAMF_GAME_MODELS_INFERNUS;            /* (411) */

/* static const gtasamf_game_entry gtasamf_game_set_weapon_types[GTASAMF_GAME_SET_WEAPON_TYPES_COUNT]; */
const char* n = gtasamf_game_name(gtasamf_game_set_weapon_types,
                                  GTASAMF_GAME_SET_WEAPON_TYPES_COUNT, 30);   /* "ak47" or NULL */
```

No host call in either. Arrays and helpers are `static` in the header; what a mod doesn't use, the
linker drops.

## Rust

```rust
use gtasamf::game;
let w = game::weapon_types::ak47;                // pub const ak47: i32 = 30
let m = game::models::infernus;
for &(name, value) in game::sets::weapon_types { … }        // &[(&str, i32)]
game::name(game::sets::weapon_types, 30) == Some("ak47")
```

The generated modules carry `#![allow(non_upper_case_globals)]`.

## Lua

```lua
local game = gtasamf.game
local w = game.weapon_types.ak47        -- 30; first read asks the core, then cached
local m = game.models.infernus          -- models are a set like any other
local x = game.weapon_types.not_a_name  -- nil
local y = game.no_such_set              -- nil
for i, e in ipairs(game.list("weapon_types")) do print(e.name, e.value) end
game.name("weapon_types", 30)           -- "ak47"; nil for an unknown value or set
```

## JavaScript

```js
import { game } from "gtasamf";
game.weapon_types.ak47                      // 30
game.weapon_types.not_a_name                // undefined
game.no_such_set                            // undefined
game.list("weapon_types")                   // [{ name, value }, …] or undefined
game.name("weapon_types", 30)               // "ak47" or undefined
```

## The runtime imports behind Lua and JavaScript

Module `gtasamf_rt` (runtime modules only; a compiled mod importing them is rejected, as for
`file_read`). Every argument is checked (constitution VII); a bad pointer faults the mod. Names
are gtasamf's spelling (`weapon_types`, `ak47`).

| Import | Returns |
|---|---|
| `game_value(set ptr, len, name ptr, len, out_value ptr) -> i32` | `OK`; `E_NOT_FOUND` (no such set or entry) |
| `game_entry(set ptr, len, index, name buf, cap, out_len, out_value) -> i32` | `OK`; `E_NOT_FOUND` (no set, or index past the end) |
| `game_name(set ptr, len, value, name buf, cap, out_len) -> i32` | `OK` (first non-alias name); `E_NOT_FOUND` |

`game_value` with an empty name answers whether the set exists (the bindings use it to give nil
or undefined for an unknown set). Valid in every phase; no game access, so no capability and no
backend: available on every build.
