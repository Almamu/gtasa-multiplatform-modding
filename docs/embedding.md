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

gtasamf_embed_host host = {sizeof(gtasamf_embed_host), "sa_modern", VERSION, REVISION, user_dir};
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
  ignored on Windows.

## Logs

| Target | Session log |
|--------|-------------|
| Windows | `<exe dir>\gtasamf\logs\session.log`, or `%LOCALAPPDATA%\gtasamf\logs\` if the exe's folder can't be written |
| Linux, macOS | `<user_dir>/gtasamf/logs/session.log`. If that can't be written, there is no log and the game runs as normal |

The previous session is kept as `session.prev.log`. The format is
[the session log contract](../specs/001-pc-bootstrap/contracts/log-format.md) plus
[its 002 additions](../specs/002-sa-modern-embed/contracts/log-format-delta.md).

## Windows: when gtasamf.asi is also installed

The glue exports `gtasamf_embed_note_entrypoint` from the game executable. A `gtasamf.asi` of ABI
1.1 or later looks for that export first. If it finds it, it records itself in the embedded
session's log (`DUPLICATE: entrypoint=asi …`) and does nothing else, whichever of the two loads
first.

## What the embedded core never does

- **No addresses**: it uses no game addresses, address files or symbols files. In an embedding
  game, the game calls the framework rather than the framework hooking the game.
- **No patching**: it never patches memory.
- **No hashing**: it doesn't hash the executable. Only the PC DLL does that, for retail
  executables.
- **No signal handlers** on Linux and macOS: the host owns its crash handling.

CI checks each of these, and builds `gtasamf_embed` for all seven targets.
