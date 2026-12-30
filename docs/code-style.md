# Code style

gtasamf's C++ (`core/`, `loader/`, `tests/`) follows the code style of
[sa_modern](https://github.com/Almamu/sa_modern/blob/main/docs/code-style.md), the game gtasamf is embedded in,
so that code moving between the two reads the same. This guide is that style as it applies here, with what's
different about gtasamf and why. Code you write or change follows it, and reviewers hold pull requests to it.

**Where the tree is.** `core/` and `tests/` have the names below, and the static-analysis job checks them
(`core/.clang-tidy` and `tests/.clang-tidy` add `readability-identifier-naming`). Still to move:
the loader's names (it's written C-style, as free `loader_`, `embed_` and `win32_` functions), the core's loose
globals and free functions into their classes ("Where state lives", "Methods and functions"), and its few C-style
casts. Until they move, code next to them follows this guide, not them.

Formatting (indentation, braces, line length, the sort of `#include`s) is clang-format's, and static analysis is
clang-tidy's: [CONTRIBUTING.md's Code style](../CONTRIBUTING.md#code-style). This guide covers what those tools
can't check, or check only in part: names, where state lives, types, casts and comments.

**Left as they are**, whatever this guide says:

- **The C ABI** (`include/gtasamf/*.h`, the `gtasamf_` functions, structs and constants): it's the public interface
  between the loader, the core, the game and mods (constitution Principle V), and C has neither classes nor
  namespaces.
- **What the generators write** (`include/gtasamf/mod/game.h`, `game_models.h`, `gtasamf.h`, the SDKs), the wasm
  imports' names, log events (`PACK_SERVED`, `UI_OPEN`), and file formats (`mods.ini`, `resourcepacks.ini`, a pack's
  folders): players, mods and tools depend on their spelling.
- **The game's names**: a struct that mirrors one of the game's (`gtasamf_czone`, core/common/mods/gang_wars.h) keeps
  the decompilation's field names, inside a `NOLINTBEGIN(readability-identifier-naming)` block that says so.
- **Mods** (`mods/`, `sdk/`): guest code, in its own language's style (constitution Principle I).

## Classes and types

**Classes and structs take the `C` prefix**, PascalCase after it: `CStreamingOverrides`, `CModManager`,
`CImgEntry`. A struct nested in a class takes it too (`CStreamingOverrides::CRecord`).

**Enums** are plain `enum`s named `eName`, their values upper case with a prefix the enum's values share:
`enum eCoreState { CORE_STATE_LOADED, CORE_STATE_READY }`. No `enum class`: sa_modern has none. An enum whose size
matters keeps it (`enum eHookPointId : uint8_t`).

```cpp
enum eLogLevel { LOG_LEVEL_DEBUG, LOG_LEVEL_INFO };   // Write
enum class LogLevel { Debug, Info };                  // Not
```

**Type aliases** use `using`, never `typedef` (clang-tidy's `modernize-use-using`). **Templates** follow the class
rules and take their parameters as `template <typename T>`.

## Members and variables

**Members take `m_`, static members `ms_`, then a type letter and PascalCase:**

| prefix | type | example |
|---|---|---|
| `m_b` | `bool` | `m_bStopping` |
| `m_n` | any integer, an id or an enum held as one | `m_nAdded`, `m_nSlot` |
| `m_f` | `float`, `double` | `m_fCentreX` |
| `m_p` | pointer, a C string, a function pointer | `m_pKeptIndex`, `m_pName` |
| `m_a` | C array | `m_aCollectibles` |

Other types (`std::string`, containers, `std::function`, classes) take no letter: `m_Key`, `m_Records`, `m_Served`.

**Locals and parameters are camelCase; pointers take `p`**: `const char *pText`, `void *pBuffer`, `localCount`.

**Constants are upper case with underscores**: `constexpr int SECTOR_BYTES = 2048;`, a `static const` likewise.
Macros too, and they start `GTASAMF_` (they're seen by every unit that includes the header).

### Integer types

gtasamf has no game types of its own, so it uses the C++ library's: `int`, `uint8_t`, `int32_t`, `size_t`, written
unqualified (not `std::uint32_t`). A size that a file format or the C ABI fixes is a fixed-width type; a count or an
index in memory is `size_t` or `int`.

## Where state lives

**State belongs to the class that owns it.** A value kept between calls is a member (`m_`) of the object it
describes, or a static member (`ms_`) of its subsystem's class. **No loose globals**: no `extern` variable in a
header and no file-scope `static` variable (or one in an unnamed namespace) in a `.cpp`. A hook's trampoline, which
the hook registry fills at start, is its class's `ms_` member too.

```cpp
class CGangWars {
  static const gtasamf_embed_gang_wars *ms_pAccess;   // Write
};
const gtasamf_embed_gang_wars *g_access;              // Not, in gang_wars.cpp
```

**Settings a player changes** go through the files the core already keeps (`gtasamf/*.ini`, spec 006's and 008's),
read into the owning class.

## Methods and functions

**Methods are PascalCase**: `CStreamingOverrides::DirectoryLoaded`, `CModManager::Start`. **Accessors and tests
take `Get`, `Set`, `Is`, `Has`, `Can`**, and a test returns `bool`.

**No free functions** but `main`, the C ABI's `gtasamf_` entry points and the platform's (`DllMain`). A function is
a static member of the class it belongs to, and a helper only that class's `.cpp` uses is a private static member,
not a file-scope `static` function or one in an unnamed namespace.

```cpp
class CPathText {
public:
  static std::string Utf8(const std::filesystem::path &path);   // Write
};
std::string Utf8(const std::filesystem::path &path);            // Not (path_text.h today)
```

**Const-correctness.** A method that doesn't change its object is `const`. A pointer or reference parameter the
function only reads is `const`. A const method that updates a cache marks those members `mutable`.

**Virtual overrides say `override`, without `virtual`** (clang-tidy's `modernize-use-override`).

## Platform code

Shared code (`core/common/`) doesn't call the operating system: files, threads, time, memory protection and the
game's process go through the platform layer, `core/platform/<platform>/`, behind the interfaces in
`core/common/` (`CStreamingAccess`, `CGameBackend`, the log sink). That is constitution Principle III, and it's what
lets one core serve retail PC, sa_modern and the other platforms. `std::filesystem`, `std::thread` and the rest of
the C++ library are shared code, not system calls.

A platform's code sits behind its platform's define (`_WIN32`, `__linux__`, `__APPLE__`) or in its own folder, never
a project-wide switch.

## Casts

**No C-style casts** (`(int)x`, `(char *)p`). In order of preference:

1. **Better types**: a parameter or member declared as the type it holds, so no cast is needed.
2. **A named cast**: `static_cast` for numbers and `void *` data, `reinterpret_cast` only for raw bytes, a game
   address or a pointer-integer conversion, and `const_cast` only where an API forces it.

The loader (C++98) has named casts too; the C ABI's headers, being C, keep C's casts.

## Comments

**Comments say what the code does and why**, in plain sentences, and name the spec, research note or issue they
follow: `(spec 008, research R6)`. **Issue numbers** are `#NNNN` for gtasamf's own, and `Almamu/<repo>#NNNN` for
another repository's (`Almamu/sa_modern#5998`). A file starts with a comment saying what it's for.

**A function that mirrors the game's** names it as the decompilation does (`CStreaming::LoadCdDirectory`) at the
hook, with the address file's symbol where the hook takes one (constitution Principle VIII).

## Includes and files

**Headers use `#pragma once`**, after the file's opening comment.

**Includes are from the core's root** (`"common/resources/index.h"`, `"platform/windows/pc_ui.h"`), the C ABI as
`<gtasamf/...>`, the system's and the C++ library's in `<>`. A `.cpp` includes its own header first, then a block of
`<...>` headers, then gtasamf's, and clang-format sorts each block. Where order matters (`<windows.h>` first), give
it its own block with a comment.

## Other forms

- **`nullptr`**, never `NULL` or `0`, for a null pointer (clang-tidy's `modernize-use-nullptr`), but in C headers.
- **`auto`** only where the type is spelled on the same line (`auto pFile = std::make_unique<CFile>()`), or is an
  iterator or a lambda. Write the type everywhere else.
- **The core is C++20; the loader is C++98** (MSVC 7.0's dialect, constitution "Platform & Technical Constraints").
- **`static_assert`** a size or an offset the code relies on: the game's layouts, the C ABI's structs.
- **No `#ifdef` switch for a feature**: a feature a player chooses is a setting, and a capability a platform lacks
  is reported unavailable (constitution Principle III).
