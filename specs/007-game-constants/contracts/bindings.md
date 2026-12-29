# Contract: Game Values in Each Language

Host interface 1.1. The names are the game's (research R6); the examples use
`WEAPONTYPE_AK47` = 30 and `MODEL_INFERNUS` = 411.

## C and C++

```c
#include <gtasamf/mod/game.h>         /* every set but Model */
#include <gtasamf/mod/game_models.h>  /* Model */

int w = GTASA_WEAPONTYPE_AK47;                 /* (30), a compile-time constant */
int m = GTASA_MODEL_INFERNUS;                  /* (411) */

typedef struct gtasa_game_entry { const char* name; int32_t value; } gtasa_game_entry;
static const gtasa_game_entry gtasa_set_WeaponType[59] = { … };   /* listing, in order */
#define GTASA_SET_WeaponType_COUNT 59
/* static inline: the first non-alias name for the value, or NULL */
const char* gtasa_game_name(const gtasa_game_entry* set, int count, int32_t value);
```

No host call. Arrays and the helper are `static` in the header; what a mod doesn't use, the linker
drops.

## Rust

```rust
use gtasamf::game;
let w = game::WEAPONTYPE_AK47;                  // const i32
let m = gtasamf::game::models::MODEL_INFERNUS;
for (name, value) in game::sets::WEAPON_TYPE { … }          // &[(&str, i32)]
game::name(game::sets::WEAPON_TYPE, 30) == Some("WEAPONTYPE_AK47")
```

## Lua

```lua
local game = gtasamf.game
local w = game.WEAPONTYPE_AK47          -- 30; first read asks the core, then cached
local m = game.MODEL_INFERNUS           -- models are names like any other
local x = game.NOT_A_NAME               -- nil
for i, e in ipairs(game.list("WeaponType")) do print(e.name, e.value) end
game.name("WeaponType", 30)             -- "WEAPONTYPE_AK47"; nil for an unknown value
game.list("NoSuchSet")                  -- nil
```

## JavaScript

```js
import * as game from "gtasamf/game";      // or: import { game } from "gtasamf"
game.WEAPONTYPE_AK47                        // 30
game.NOT_A_NAME                             // undefined
game.list("WeaponType")                     // [{ name, value }, …] or undefined
game.name("WeaponType", 30)                 // "WEAPONTYPE_AK47" or undefined
```

## The runtime imports behind Lua and JavaScript

Module `gtasamf_rt` (runtime modules only; a compiled mod importing them is rejected, as for
`file_read`). Every argument is checked (constitution VII); a bad pointer faults the mod.

| Import | Returns |
|---|---|
| `game_value(name ptr, len, out_value ptr) -> i32` | `OK`, or `E_NOT_FOUND` |
| `game_entry(set ptr, len, index, name buf, cap, out_len, out_value) -> i32` | `OK`, `E_NOT_FOUND` (no set, or index past the end) |
| `game_name(set ptr, len, value, name buf, cap, out_len) -> i32` | `OK` (first non-alias name), `E_NOT_FOUND` |

Valid in every phase; no game access, so no capability and no backend: available on every build.
