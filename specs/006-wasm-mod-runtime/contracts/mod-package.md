# Contract: The Mod Package

## Folder

```text
<mods folder>/<id>/
├── mod.wasm          # required, ≤ 8 MiB
├── mod.ini           # required
└── assets/           # optional; the only files the mod can read (gtasamf_texture_load …)
```

Mods folder: `<game dir>\mods\` on retail PC and `<user dir>/mods/` on sa_modern (read only, so no
fallback). gtasamf's own state (`gtasamf\mods.ini`, `gtasamf\mod-data\`) stays in its `gtasamf` folder, with
001's fallback to `%LOCALAPPDATA%\gtasamf\`. Folders are scanned once at start, in name order.

## mod.ini

```ini
[mod]
id = collectibles-on-radar        ; required: [a-z0-9._-]{1,64}, = folder name
name = Collectibles on Radar      ; required
author = kong78 (port: gtasamf)
version = 1.0.0
description = Shows tags, snapshots, horseshoes, oysters and unique stunt jumps on the radar.
homepage = https://github.com/kong78/collectibles-on-radar-gta-sa
```

UTF-8; unknown keys are ignored; lines up to 2 KiB (a 1024-character description fits on one).

## The version section

The guest header defines:

```c
__attribute__((section(".custom_section.gtasamf.api"), used))
static const char gtasamf_api_section[] = GTASAMF_API_VERSION_STRING;   /* "1.0" */
```

so every mod built with the header carries a `gtasamf.api` custom section. A module without it is
rejected (`no gtasamf.api section: not built against the gtasamf header`).

## Feature set

wasm32. MVP plus mutable-globals, sign-extension, bulk-memory, non-trapping float-to-int,
multi-value and reference types (Rust always links a `compiler_builtins` built with reference types,
and clang ≥ 19 enables them by default; LLVM's sub-features `bulk-memory-opt` and
`call-indirect-overlong` come with them). Not supported: threads, SIMD, exceptions, GC, memory64, tail calls, WASI. Imports only
from module `gtasamf`. (gtasamf's own language runtimes also use an internal WASI subset, research R14;
compiled mods can't. Nothing uses exceptions: mods run on WAMR's fast interpreter, which has none,
research R17 and R18.)

## State files

See data-model.md: `gtasamf/mods.ini`, `gtasamf/mod-data/<id>/settings.ini`, `data.bin`.

## Script mods (constitution v2.4.0; research R16)

```text
<mods folder>/<id>/
├── mod.wasm          # required: the packed scripts (made by gtasamf-pack)
├── mod.ini           # required: id, name, author, version, description
├── assets/           # optional
└── src/              # developer mode only: loose scripts that override mod.wasm
```

A script mod's `mod.wasm` has no functions, only custom sections:

| Section | Content |
|---|---|
| `gtasamf.api` | `"1.0"`: the host interface version |
| `gtasamf.script` | `language=lua|javascript` and `entry=<path>`, one per line |
| `gtasamf.files` | u32 count, then per file: u32 path length, path (UTF-8, relative, `/`), u32 size, the source |

Outside developer mode only these are read. In developer mode, `src/` with `language`, `entry` and
`api` added to `mod.ini` overrides them (research R16).| main.js   # the entry script (name set by `entry`)
├── *.lua | *.js      # other scripts, loaded by require/import from this folder only
└── assets/           # optional
```

```ini
[mod]
id = collectibles-on-radar
name = Collectibles on Radar
language = lua            ; lua | javascript
entry = main.lua
api = 1.0                 ; the host interface version (scripts have no module to carry it)
```

A script mod defines its event handlers as globals (`gtasamf_on_frame` …) in Lua, or exports them
from its entry module in JavaScript. The host interface is the `gtasamf` table (Lua) or module
(JavaScript), generated from the same definition as the C header (research R15).
