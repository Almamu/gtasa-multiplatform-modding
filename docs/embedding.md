# Embedding gtasamf in a game

A game built from source, such as [sa_modern](https://github.com/Almamu/sa_modern), can contain
gtasamf itself instead of loading it through an ASI loader. The game links one static library,
starts the framework near the top of its entry function and stops it at exit.

The design is in [specs/002-sa-modern-embed](../specs/002-sa-modern-embed/), and the API contract
is [contracts/embed-api.md](../specs/002-sa-modern-embed/contracts/embed-api.md).

## What the host links

Add this repository as a submodule at a recorded revision, for example `thirdparty/gtasamf`, then
link `gtasamf_embed`:

```cmake
set(GTASAMF_EMBED_ONLY ON CACHE BOOL "" FORCE)        # only gtasamf_embed: no tests, no PC loader
set(GTASAMF_EMBED_COMPILE_OPTIONS -m32 -msse2)       # optional: the host's architecture flags
add_subdirectory(thirdparty/gtasamf ${CMAKE_BINARY_DIR}/gtasamf)
target_link_libraries(game PRIVATE gtasamf_embed)    # also gives the include path for gtasamf/embed.h
```

- **Build settings**: `gtasamf_embed` builds with its own settings. The core is C++20 with
  exceptions, and the glue is C++98 with no exceptions and no RTTI, whatever the host's
  settings.
- **Linking**: it links statically. With MSVC it uses the static runtime (`/MT`), and it is
  position-independent elsewhere.
- **Without CMake**: a build that doesn't use CMake (for example, sa_modern's `tools/windows.py`)
  configures and builds the folder with `cmake -G Ninja -DGTASAMF_EMBED_ONLY=ON`, using the same
  compiler, and links `core/gtasamf_embed.lib` (or `.a`).

**Minimum compilers**: MSVC 19.29 (Visual Studio 2019 16.10), clang 14, Apple clang 14.

## Starting and stopping

```c
#include "gtasamf/embed.h"

gtasamf_embed_host host = {sizeof(gtasamf_embed_host), "sa_modern", VERSION, REVISION, user_dir,
                           host_log, NULL};   /* host_log: optional, see Logs */
gtasamf_embed_start(&host);   /* before the game's own initialisation */
/* ... the game runs ... */
gtasamf_embed_stop();         /* at exit; also registered with atexit() */
```

- **When to start**: call `gtasamf_embed_start` once the process knows it will run as the game, and
  before the game initialises itself. Don't call it in modes such as `--diagnose`.
  - sa_modern on Windows starts it in `WinMain`, after `isAlreadyRunning()`.
  - sa_modern on Linux and macOS starts it in `main`, after `PortSelectDataDirectory`.
- **Return value**: you can ignore it. Start never fails the game, never throws and never shows UI.
- **Declared identity**:
  - `product` must be a product the core knows: `sa_modern`.
  - `version` and `revision` must not be empty. sa_modern passes `git describe` and the commit.
  - The target (OS and architecture) is added by the glue, which is compiled as part of the host.
- **`user_dir`**: the per-user data folder, where the session log goes on Linux and macOS. It is
  ignored on Windows. gtasamf's other files aren't there: see [The game folder](#the-game-folder).
- **`log`, `log_user`** (since 0.3, optional): the host's own logger. See [Logs](#logs).
- **`rw`** (since 0.3, optional): the host's RenderWare, for the UI. See [The UI](#the-ui).
- **Older headers**: the struct only grows at its end. A host built with an older `embed.h`
  passes a smaller `struct_size`, and gtasamf never reads the fields past it (`log` was added in
  0.3, `GTASAMF_EMBED_HOST_V2_SIZE`; `rw` in 0.3 too, `GTASAMF_EMBED_HOST_V3_SIZE`).

## The game folder

Since gtasamf 0.7.3, on every platform as on retail Windows, gtasamf keeps its files next to the game's:

| | |
|---|---|
| `<game folder>/mods/` | the mods |
| `<game folder>/resourcepacks/` | the resource packs (a release can ship packs there: unpacking it into the game folder installs them) |
| `<game folder>/modloader/` | modloader's mods |
| `<game folder>/gtasamf/` | gtasamf's state: `mods.ini`, `resourcepacks.ini`, `mod-data/`, `provenance.tsv`, `cache/` |

- **Where the game folder is:**
  - the resources table's `game_dir` when the host gives one;
  - else, on Windows, the folder of the game's exe;
  - on Linux and macOS, the folder the game runs from (sa_modern's ports change to the data folder before they start
    gtasamf).
- **Logs** stay where the host puts them (`user_dir` on Linux and macOS).
- **State from before 0.7.3,** kept in `<user_dir>/gtasamf/`, is copied into the game folder once, file by file, only
  where the game folder hasn't got it. So the state lives in one place, even where the user folder is the game's
  `data` folder.
- **A read-only game folder** (a system-wide install) still has its mods and packs read. The order and on/off changes
  aren't saved, and the log says so (`STATE_READ_ONLY`).

## Logs

| Target | Session log |
|--------|-------------|
| Windows | `<exe dir>\gtasamf\logs\session.log`, or `%LOCALAPPDATA%\gtasamf\logs\` if the exe's folder can't be written |
| Linux, macOS | `<user_dir>/gtasamf/logs/session.log`. If that can't be written, there is no log and the game runs as normal |

The previous session is kept as `session.prev.log`. The format is
[the session log contract](../specs/001-pc-bootstrap/contracts/log-format.md) plus
[its 002 additions](../specs/002-sa-modern-embed/contracts/log-format-delta.md).

### The host's logger

A host that has a log of its own can pass it in `log` (gtasamf#4). Each line gtasamf writes to
`session.log` then goes there too:

```c
/* gtasamf/boundary.h */
typedef void (GTASAMF_CDECL *gtasamf_host_log_fn)(void* user, gtasamf_i32 level, const char* line);

static void GTASAMF_CDECL host_log(void* user, gtasamf_i32 level, const char* line)
{
    my_log(level, "gtasamf: %s\n", line);   /* queue it: don't write it here */
}
```

- **What it gets**: `level` is `GTASAMF_LOG_DEBUG` (0), `_INFO` (1), `_WARN` (2) or `_ERROR` (3).
  `line` is the line exactly as `session.log` has it, timestamp and component included, without
  its CRLF. It is UTF-8, and valid only during the call.
- **Which lines**: all of them, the glue's (`[loader]`) and the core's (`[core]`), in the file's
  order, from `SESSION_START` to `SHUTDOWN`. That includes the lines from before the host's own
  log is set up, at the very start: a host whose logger keeps its early lines (sa_modern's does)
  has the whole session. Lines are also passed when `session.log` can't be written.
- **When**: during `gtasamf_embed_start` and `gtasamf_embed_stop`, and between them, on the
  thread that logs the line (today, the one that calls start and stop). It is never called after
  `gtasamf_embed_stop` returns.
- **Rules for the host**: the callback must be thread-safe and must not block: queue the line,
  as sa_modern's `PortLog` does. It must not call back into gtasamf. On Windows it can be called
  with the loader lock held, for the `DUPLICATE` of an ASI loaded late.
- **`session.log` is still written** when a host's logger is given, with the same lines: the
  file's location and rotation don't change, and the framework's own log stays available to
  users and tools. The callback adds a copy of the lines; it never replaces the file.

### Off the game's threads

The core's lines are written to `session.log` by a thread of the log's own, so a game thread
that logs never waits on the disk (gtasamf#4):

- **During start and stop**, lines are still written at once, on the calling thread. These are
  the only times anything is logged today, and they are before the game initialises and after it
  has finished. It keeps the glue's lines and the core's in their order in the file, and start
  creates no threads, as the ASI path requires (it may run under the Windows loader lock).
- **In between**, a line is formatted where it is logged (so its timestamp is when it happened),
  handed to the host's logger, and queued. The writer thread starts with the first queued line,
  and writes the queue's whole lines in order.
- **A full queue** (256 KB of lines) drops the line instead of waiting, and counts it. When the
  thread can write again, the file says `LOG_DROPPED: lines=<n>`. The host's logger still gets
  every line.
- **Flushed**: stop writes everything queued, then `SHUTDOWN`, before it returns, and so do the
  core's fatal paths (a fault contained at the boundary). The flush is done by the calling
  thread, so it never depends on the writer thread running. It waits at most 2 s for a write
  under way (a stuck disk), and then gives up silently.
- **The writer thread** is joined at stop. In the PC DLL, which stops under the loader lock in
  `DllMain`, it is left to finish on its own, and at process exit it is already gone.
- **The glue's own lines** (`[loader]`: `SESSION_START`, `HANDSHAKE`, `STARTUP_RESULT`,
  `DUPLICATE`) are written at once. The glue logs only at start, and when an ASI loader stands
  aside.
- **Failures** are silent, and nothing throws, as before.

## The UI

The framework shows a notice in the game's menus (the pause menu and the start-up menu),
bottom-left: `<host> v<host version> - gtasamf v<version> - Press F10 to open menu`, the host's `product` and `version` first (`sa_modern v0.5.0 - gtasamf v0.7 - Press F10 to open menu`). F10, or a click on the notice, opens its
window (Dear ImGui, drawn through the game's own RenderWare Im2D). For that the host gives three
things:

1. **At start**, `gtasamf_embed_host.rw`: a `gtasamf_embed_rw` table of the host's RenderWare
   functions (raster create, lock, unlock, destroy and stride; `RwRenderStateSet` and, optionally,
   `RwRenderStateGet`; `RwIm2DRenderIndexedPrimitive`; the 2D z and 1/w; a writer for the target's
   `RwIm2DVertex`; the 8888 raster format and its byte order). The core copies it. Without it the UI
   is unavailable (`UI: state=unavailable reason=rw-table-missing`) and the game runs unchanged.
2. **After `CPad::UpdatePads()` returns**: `gtasamf_embed_after_update_pads(&NewKeyState,
   &OldKeyState, &NewMouseControllerState, &OldMouseControllerState, width, height, cursor_x,
   cursor_y)`, with the menu's cursor (`WinMousePosX/Y`) or -1. When it returns 1 the UI took the
   frame's input and the core has already copied the old states over the new ones.
3. **Inside `drawMenu()`, after `FrontEndMenuManager.DrawFrontEnd()` returns**:
   `gtasamf_embed_after_draw_menu(m_bMenuActive, gGameState)`.

When the menu doesn't fill the screen (sa_modern's Widescreen off draws it as a 4:3 box in the middle,
and its cursor can't leave that box), the host also calls `gtasamf_embed_menu_area(x, y, w, h)` before
`gtasamf_embed_after_draw_menu`: the notice, the window and the cursor then stay inside the box.
Retail PC's menu always fills the screen, so it has no equivalent to make.

All three calls are on the main thread, and the two per-frame calls are no-ops before start, after
stop, and while the UI is unavailable. Each call has a retail equivalent (constitution VIII): the PC
DLL fills the same table from the symbols file and `RwEngineInstance`, and puts after-hooks on
`CPad::UpdatePads` and `CMenuManager::DrawFrontEnd` (in PC 1.0 `drawMenu()` is inlined). Details:
[specs/005-pause-menu-ui/contracts/embed-ui.md](../specs/005-pause-menu-ui/contracts/embed-ui.md).

## Mods

gtasamf runs WebAssembly mods from `<game folder>/mods/` ([The game folder](#the-game-folder)), see
[specs/006-wasm-mod-runtime](../specs/006-wasm-mod-runtime/). The host gives the mods their view of
the game and calls gtasamf at the same points retail hooks:

| Host call | Where | Retail equivalent (constitution VIII) |
|---|---|---|
| `gtasamf_embed_host.game` (a `gtasamf_embed_game` table, `GTASAMF_EMBED_HOST_V4_SIZE`) | the start call | the PC backend reads the same through the symbols file |
| `gtasamf_embed_frame()` | at the start of `CGame::Process()`, each frame in play | 004's per-frame hook on `?Process@CGame@@SAXXZ` |
| `gtasamf_embed_game_end()` | at the start of `CGame::Shutdown()` and `CGame::ShutDownForRestart()` | 004's game-shutdown hooks on both |
| `gtasamf_embed_add_kill_to_provocation(ped_type)`, `_pick_zone_to_attack(&result)`, `_start_offensive_gang_war()`, `_update_territory_under_control_percentage()`, `_fill_zones_with_gang_colours(switch_off)` | the first statement of the game's function of that name (`CGangWars::`; `CTheZones::` for the last), returning at once when the call answers 1 | replace hooks at the start of those five symbols, installed only while a mod's policy differs from the game's rules |
| `gtasamf_embed_after_hud_draw(w, h)` | right after `CHud::Draw()` returns | an after-hook on `?Draw@CHud@@SAXXZ` |

The game table is optional and so is each of its members: a NULL entry turns off just that
capability for mods (they get `GTASAMF_E_UNAVAILABLE`, never made-up data), and a host built with an
older header passes a smaller `struct_size`. The five gang-war calls answer 0 (the game's own body
runs) unless a mod's policy differs from the game's rules; then gtasamf runs its version of the
function, reimplemented from the decompilation, over `gtasamf_embed_game.gang_wars`: the game's own
statics and functions, typed and named as in the game. C++ code gets the original type names
(`CZone`, `CZoneInfo`, `CVector`, `CAutomobile`, `Bool8`) as aliases in `namespace gtasamf::game`,
apart from a host's own. Without that table the gangs capability is off and the five always answer
0. On the first frame of a game (none running before it) the mods get `on_game_start`, so it always
follows the game's initialisation. All these calls are main-thread only and no-ops before start, after stop, and with mods unavailable.
Details: [contracts/embed-game.md](../specs/006-wasm-mod-runtime/contracts/embed-game.md).

## Resource packs

gtasamf serves resource packs from `<game folder>/resourcepacks/` and mods' `resources/` folders
([guide](modding/resource-packs.md), [spec 008](../specs/008-resource-packs/)). The host describes
its streaming table in `gtasamf_embed_game.resources` (a `gtasamf_embed_resources`) and calls gtasamf
at the functions retail hooks:

| Host call | Where | Retail equivalent (constitution VIII) |
|---|---|---|
| `gtasamf_embed_cd_directories_begin()` | the first statement of `CStreaming::LoadCdDirectory()`: the packs' IDE files go through the table's `load_ide` (the game's `CFileLoader::LoadObjectTypes`) | the same detour, before it calls the game's |
| `gtasamf_embed_cd_directory_loaded(image)`, `gtasamf_embed_cd_directories_done()` | right after `CStreaming::LoadCdDirectory(const char*, int)` and `CStreaming::LoadCdDirectory()` return | after-hooks on both |
| `gtasamf_embed_cd_read(ch, buf, posn, sectors)` | the first statement of `CdStreamRead`, returning 1 at once when it answers 1 | a before-hook on `CdStreamRead` |
| `gtasamf_embed_cd_status(ch, &r)`, `gtasamf_embed_cd_sync(ch, &r)` | the first statement of `CdStreamGetStatus` and `CdStreamSync`, returning `r` when they answer 1 | before-hooks on both |
| `gtasamf_embed_cd_busy(ch)` | in a wait that mustn't take a read's result (sa_modern's `CdStreamWait`): 1 while the core's read goes on, 0 when done, -1 not the core's channel | none (retail has no such wait) |
| `gtasamf_embed_request_file_size(posn, image, &size)` | the first statement of `CStreaming::RequestFile` (use `size` when it answers 1) | a before-hook |
| `gtasamf_embed_open_path(path, mode, out, cap)` | the first statement of `RwStreamOpen` (a file, for reading) and `CFileMgr::OpenFile`: open `out` instead | before-hooks on both |
| `gtasamf_embed_sound(bank, sound, loop, &pcm, &samples, &rate, &loop_start)` | `CAEMP3BankLoader::GetSoundBuffer` (and its loop): a buffer from the core's 16-bit mono PCM | after-hooks on `GetSoundBuffer` and `GetLoopOffset` |
| `gtasamf_embed_track(track, out, cap)` | `CAETrackLoader::GetDataStream`: a stream over `out` (a WAV with `GTASAMF_EMBED_RES_TRACKS_WAV`, else the pack's Ogg) | a before-hook on `GetDataStream` |

The archives kind needs every streaming member of the table. The others need only the host to say
it makes their calls (`calls`). A kind left out is logged on the `PACKS` line as unavailable.
`cd_complete` is optional: it is for a CdStream that waits on completions instead of polling, and
gtasamf calls it on its reader thread when a read it made finishes. `game_dir` is where the game's
relative paths start, and archives are found in it without regard to case.
Details: [contracts/embed-resources.md](../specs/008-resource-packs/contracts/embed-resources.md).

### Data files (since gtasamf 0.6, spec 009)

Packs, mods' `resources/` and modloader's folder also carry the game's data files (`gta.dat`, `.ide`, `.ipl`,
`handling.cfg`, `carcols.dat`, `object.dat`, `timecyc.dat`...). They need no new call: text data files come through
`gtasamf_embed_open_path` (the host's `CFileMgr::OpenFile` call), the winning entry's file or a merged one from the
core's cache, and streamed IPLs through the CdStream calls, as archive entries. For a streamed IPL no archive has,
the table's `slot_for_name` answers `.ipl` names with a new IPL slot (`CIplStore::AddIplSlot` + `RESOURCE_ID_IPL`),
as `LoadCdDirectory` makes one. The path the host passes is the
game's own, relative to `game_dir`, as `gta.dat` writes it (`DATA\MAPS\LA\LAn.ide`), any case. Data files are set at
start and don't change while the game runs.

What's new for a host:

| | |
|---|---|
| `gtasamf_embed_resources.check_entry(folder, files, count, reason, cap)` | optional, at the table's end: called once per enabled entry at the session's start, before the game opens a data file. Return 0 and a UTF-8 reason (at most 256 bytes) to refuse it: none of its files is used that start, and the reason shows in the window and the log (`PACK_REFUSED`) |
| `gtasamf_embed_entries(out, cap)` | the entries in use this start (id, folder, `pack.ini` name and version) |
| `gtasamf_embed_data_source(file, ids, cap, &count)` | where a data file in effect came from: 0 the game's, 1 one entry's, 2 merged or generated (with the entries), -1 unknown; `file` a name or the game's path (`DATA\GTA.DAT`) |

`load_ide` is no longer called: an entry's `IDE` (and `IPL`) loader lines go into a generated `gta.dat`, which the
game reads itself. Details: [contracts/embed-data.md](../specs/009-data-files/contracts/embed-data.md).

### Missing from this save (since gtasamf 0.7)

A host that keeps a save's mod content by name (sa_modern's dynamic model ids) can tell gtasamf what a load hid
because no installed entry has it. The Mods window lists those items in a "Missing from this save" tab, only while
there are some, with the pack or mod that last provided each name when gtasamf knows it. gtasamf remembers, across
sessions, which entry provided each model (`.dff`) name (`gtasamf/provenance.tsv`).

| Host call | When |
|---|---|
| `gtasamf_embed_missing_begin()` | at the start of each load: the last load's list goes |
| `gtasamf_embed_missing_report(kind, name, where)` | once per hidden item: `kind` (`"vehicle"`, `"object"`, `"pickup"`, `"colour"`...), the model's name, `where` (`"garage"`, `"car generator"`...); UTF-8; at most 1000 per load |

Both are main-thread calls and no-ops before start and after stop. Each report is logged as `SAVE_MISSING: kind=...
name=... where=... last="<entry id>"|none`.

## Windows: when gtasamf.asi is also installed

The glue exports `gtasamf_embed_note_entrypoint` from the game executable. A `gtasamf.asi` of ABI
1.1 or later looks for that export first. If it finds it, it records itself in the embedded
session's log (`DUPLICATE: entrypoint=asi …`) and does nothing else, whichever of the two loads
first.

## What the embedded core never does

- **No addresses**: it uses no game addresses, address files or symbols files. In an embedding
  game, the game calls the framework rather than the framework hooking the game.
- **No patching**: it never patches memory. The UI writes only the four pad states the host passes
  it, and only when it returns 1 to say so.
- **No hashing**: it doesn't hash the executable. Only the PC DLL does that, for retail
  executables.
- **No signal handlers** on Linux and macOS: the host owns its crash handling.

CI checks each of these, and builds `gtasamf_embed` for all seven targets.
