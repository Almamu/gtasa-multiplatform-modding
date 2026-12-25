compiled: custom section `gtasamf.api` in `mod.wasm`; script: `mod.ini` `api` || kind, language | `mod.ini` `language` (absent = compiled) | compiled; or script with `lua`/`javascript` and an `entry` script |
# Data Model: WebAssembly Mod Runtime and the First Modding API

## Mod

| Field | Source | Rules |
|---|---|---|
| id | `mod.ini` `id` | `[a-z0-9._-]{1,64}`, equal to the folder name, unique |
| name, author, version, description | `mod.ini` | name required, others optional; ≤ 256 chars each (description ≤ 1024) |
| kind, language, entry | `mod.wasm`: a `gtasamf.script` section makes it a script mod (`language`, `entry`); in developer mode `mod.ini` + `src/` | compiled; or script: `lua` or `javascript`, the entry present in `gtasamf.files` |
| api_version | custom section `gtasamf.api` in `mod.wasm` (both kinds); developer-mode loose scripts: `mod.ini` `api` | `major.minor`; compatible if major = core's and minor ≤ core's |
| folder | discovery | `<mods folder>/<id>/` |
| enabled | `gtasamf/mods.ini` | default enabled (FR-009) |
| state | runtime | see transitions |
| failure | runtime | one line: what failed and why |
| stats | runtime | calls, total and max µs per callback kind |

**States**:

```text
found ──check fails──▶ failed(reason)
  │
  └─check ok─▶ checked ──enabled──▶ running ──disable──▶ disabled
                  │                    │  ▲                │
                  └──disabled──▶ disabled  └──enable──────────┘
                                       │
                                       └──fault──▶ failed(fault)  (disabled for the session;
                                                                   re-enabling clears it)
```

Checks (in order; the first failure is the reason): folder name = id; `mod.ini` readable with
`id` and `name`; for a script mod, `mod.wasm` with a supported `language` and its `entry` in `gtasamf.files` (its
scripts are compiled by the runtime when the mod loads); for a compiled mod, `mod.wasm` present and ≤ 8 MiB; the module parses; the `gtasamf.api` section
exists and is compatible; it uses only the supported feature set; every import is from module
`gtasamf` and exists in the interface with the same signature; the memory minimum is ≤ 16 MiB; no
other mod has the same id (the later one, by folder order, fails).

## Host interface

| Field | Notes |
|---|---|
| version | `1.0` (this feature) |
| functions | name, params (WASM type + meaning), result, phases, threading (main thread), capability, fatal-argument rules, doc |
| events | name, args, phases, instruction limit |
| constants | error codes, capabilities, blip icons, gangs, collectible kinds, colour modes, page item kinds |

Defined in `api/host-interface.json`; see contracts/host-interface-v1.md.

## Lifecycle phases

`loading` (inside `on_loaded`), `menu` (no game running), `game` (a game is running), `unloading`.
Every function declares the phases it may be called in; outside them it returns
`GTASAMF_E_PHASE`.

## Handles

| Kind | Created by | Limit per mod | Removed |
|---|---|---|---|
| blip | `gtasamf_blip_add` | 64 | `gtasamf_blip_remove`, game restart, unload |
| texture | `gtasamf_texture_load` | 32 | `gtasamf_texture_free`, unload |
| page | `gtasamf_page_create` | 1 | unload |
| debug entry | `gtasamf_debug_*` | 128 | unload |

A handle is a 32-bit value: index plus generation. It's valid only for the mod that made it and
while it exists; anything else gets `GTASAMF_E_HANDLE`.

## Settings and saved data

| Item | File | Rules |
|---|---|---|
| enabled states | `gtasamf/mods.ini` | `[mods] <id> = enabled\|disabled` |
| settings | `gtasamf/mod-data/<id>/settings.ini` | names `[A-Za-z0-9_.]{1,64}`, values ≤ 1 KiB, ≤ 256 settings |
| saved data | `gtasamf/mod-data/<id>/data.bin` | header `GSMD`, version, length, CRC32; payload ≤ 1 MiB |

Writes: temporary file then rename. A damaged `data.bin` is renamed `data.bin.bad-<time>` and reads
as empty.

## Gang-war policy

| Field | Default (the game's) | Set by |
|---|---|---|
| fightable[gang] | Ballas, Vagos | `gtasamf_gangs_set_fightable` |
| defensive_anywhere | false | `gtasamf_gangs_set_defensive_wars_anywhere` |
| zone_colour_mode | owner | `gtasamf_gangs_set_zone_colour_mode` |

The policy is shared. If two mods set different values, the last call wins and both are told
through `GTASAMF_W_OVERRIDDEN`. When no running mod sets a field, it returns to the default, and on
retail the detours are removed once every field is back at its default.

## Debug entry

| Field | Notes |
|---|---|
| mod, name, kind | int, float, bool, text, action |
| offset, (min, max) | offset into the mod's memory (int/float/bool/text); range for numbers |
| action id | raised as `on_debug_action(id)` |

## Mod page

Title (≤ 64 chars), up to 64 items. Each item is text (≤ 256 chars), an icon (texture handle) with
text, or a separator. The whole page is replaced with `gtasamf_page_set_items`.

## Notification

Text (≤ 256 chars), optional texture, duration (1–10 s). Queue of 8 per mod; drawn top-right in play
and in menus.
