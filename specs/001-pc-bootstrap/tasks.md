---
description: "Task list for 001-pc-bootstrap"
---

# Tasks: PC Bootstrap (Loader → Core Startup)

**Input**: Design documents from `/specs/001-pc-bootstrap/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md), [research.md](./research.md),
[data-model.md](./data-model.md), [contracts/](./contracts/), [quickstart.md](./quickstart.md)

**Tests**: Included. FR-021 and constitution Principle VI require host-side automated tests for
handshake compatibility and build classification. Test tasks come before the implementation they
cover, and must fail until it exists.

**Organization**: Tasks are grouped by user story (US1 = P1 working startup, US2 = P2 refusal of
an unsupported build, US3 = P3 broken or mismatched install).

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel (different files, no dependencies on incomplete tasks)
- **[Story]**: The user story the task belongs to (US1, US2, US3)

## Conventions used by every task

- **Names**: The project short name is `gtasamf`. Artifacts are `gtasamf.asi` and
  `gtasamf-core.dll`. The C prefix is `gtasamf_` and macros use `GTASAMF_`.
- **Loader code** (`loader/**`, `include/gtasamf/**`): MUST compile under cl 13.00.9466 (VS.NET
  2002, C++98 without its gaps). That means no C++11, no `<stdint.h>`, no partial template
  specialization, no exceptions across functions, no CRT `stdio`, and Win32 `kernel32` APIs only.
  Headers in `include/gtasamf/` MUST also compile as C89 (FR-023).
- **Core code** (`core/**`): C++20 with clang-cl i686 and the static CRT (`/MT`). Code in
  `core/common/` MUST NOT include `<windows.h>` and MUST build for the host too.
- **Logic placement (refines the plan)**: the loader performs the ABI compatibility check and
  log rotation, so that pure logic lives in **`loader/common/`** (C++98, also built and tested on
  the host). It does not live in `core/common/`. T055 updates plan.md to match.
- **Log lines** MUST follow [contracts/log-format.md](./contracts/log-format.md) exactly:
  `<YYYY-MM-DDTHH:MM:SS.mmm> <LEVEL padded to 5> [<loader|core>] <EVENT>: <message>` + CRLF.

---

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Repository skeleton, toolchains and build entry points.

- [X] T001 Create the directory skeleton from plan.md (with the loader/common refinement):
  `include/gtasamf/`, `loader/common/`, `loader/pc/`, `core/common/`, `core/platform/pc/`,
  `data/builds/`, `cmake/toolchains/`, `tests/host/data/`, `third_party/doctest/`,
  `docs/verification/`. Add `.gitkeep` only where a directory would otherwise be empty, at
  repository root.
- [X] T002 Create `.gitignore` at repository root, ignoring `build/`, `deps/`, `.devenv/`,
  `.direnv/`, `*.exe` (game executables must never be committed), `*.asi`, `*.dll`, `*.pdb`, and
  `compile_commands.json`.
- [X] T003 [P] Create the dev shell (research R11): `devenv.nix`, `devenv.yaml` and `.envrc` at
  repository root.
  - Provide cmake (≥ 3.25), ninja, llvm/clang with `clang-cl` and `lld-link`, `xwin`, wine with
    32-bit support (`wineWowPackages.stable`), and a host clang for tests.
  - Export `GTASAMF_XWIN_ROOT` (default `$DEVENV_ROOT/deps/xwin`) and `GTASAMF_VC7_ROOT`
    (default `$DEVENV_ROOT/deps/vc7`).
  - Add a `devenv` script `fetch-xwin` that runs `xwin --accept-license --arch x86 splat --output
    deps/xwin`.
- [X] T004 [P] Vendor doctest 2.4.11's single header as `third_party/doctest/doctest.h`, with its
  license as `third_party/doctest/LICENSE.txt`.
- [X] T005 Create the root `CMakeLists.txt` (`cmake_minimum_required(VERSION 3.25)`, project
  `gtasamf`).
  - Cache variables: `GTASAMF_LOADER_VERSION` (default `0.1.0`) and `GTASAMF_CORE_VERSION`
    (default `0.1.0`).
  - Options: `GTASAMF_BUILD_PC` (ON when `CMAKE_SYSTEM_NAME` is Windows) and
    `GTASAMF_BUILD_HOST_TESTS` (ON otherwise).
  - `add_subdirectory` `core`, `loader/pc` (if `GTASAMF_BUILD_PC`), and `tests/host` (if
    `GTASAMF_BUILD_HOST_TESTS`). Call `enable_testing()`.
- [X] T006 [P] Create `cmake/toolchains/clang-cl-i686-windows.cmake`.
  - Set `CMAKE_SYSTEM_NAME Windows`, `CMAKE_SYSTEM_PROCESSOR x86`, `CMAKE_C_COMPILER clang-cl`,
    `CMAKE_CXX_COMPILER clang-cl`, `CMAKE_LINKER lld-link`, `CMAKE_RC_COMPILER llvm-rc`.
  - Add `--target=i686-pc-windows-msvc` and `/imsvc` include paths from `$ENV{GTASAMF_XWIN_ROOT}`
    (`crt/include`, `sdk/include/ucrt`, `um`, `shared`), plus `/libpath` for `crt/lib/x86`,
    `sdk/lib/um/x86` and `sdk/lib/ucrt/x86`.
  - Set `CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"`.
  - Skip the xwin paths when the host is Windows and MSVC is found.
- [X] T007 [P] Create `cmake/Vc7.cmake` (research R1).
  - Resolve `GTASAMF_VC7_ROOT` (cache or environment). It must contain `BIN/CL.EXE`,
    `BIN/LINK.EXE`, `INCLUDE`, `LIB`, `PLATFORMSDK/Include` and `PLATFORMSDK/lib`.
  - On non-Windows hosts, find `wine` and set `GTASAMF_VC7_LAUNCHER` to it, with
    `WINEDEBUG=-all` and a project wine prefix `${CMAKE_BINARY_DIR}/wine`.
  - At configure time, run `CL.EXE` with no arguments and fail unless the banner contains
    `13.00.9466`.
  - Define `gtasamf_vc7_add_dll(NAME <out-name> SOURCES <...> DEFINES <...> LIBS <...>)`. It
    creates `add_custom_command`/`add_custom_target` that compile each source with
    `/nologo /c /W3 /O2 /MT /GS- /EHs-c- /DWIN32 /D_WINDOWS` and the given `/D` defines, include
    paths `include/` + `loader/common` + VC7 `INCLUDE` + `PLATFORMSDK/Include`. They then link with
    `/DLL /NOLOGO /RELEASE /OUT:<out-name>` and the libraries. Set `INCLUDE`/`LIB` through
    `cmake -E env`.
  - Fail with a clear message naming the missing piece when the toolchain is absent.
- [X] T008 Create `CMakePresets.json` at repository root with these presets (Ninja generator,
  `binaryDir` `build/<preset>`):
  - `host`: host compiler, tests on.
  - `pc-release` / `pc-debug`: toolchain file `cmake/toolchains/clang-cl-i686-windows.cmake`,
    `GTASAMF_BUILD_PC=ON`.
  - `pc-abi-skew`: inherits `pc-release` and sets `GTASAMF_CORE_ABI_MAJOR_OVERRIDE=2`.
  
  Add matching build and test presets (`ctest --preset host`).

**Checkpoint**: `cmake --preset host` configures. `cmake --preset pc-release` configures when the
xwin and VC7 roots are present, and otherwise reports what's missing.

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: The shared boundary header, both log writers, the core state machine, and empty
loader and core binaries. **No user story can start until this phase is done.**

- [X] T009 Create `include/gtasamf/types.h`, which must compile as C89 and as C++98 under cl
  13.00.
  - Define `gtasamf_u8/u16/u32/i32/u64` using `unsigned __int64` under `_MSC_VER` and
    `unsigned long long` otherwise.
  - Define `gtasamf_size` as an unsigned integer the width of a pointer (`gtasamf_u32` on the
    32-bit targets of this feature; `unsigned __int64`/`unsigned long long` under `_WIN64`/LP64
    for host builds).
  - Define `typedef struct gtasamf_time { gtasamf_u16 year, month, day, hour, minute, second,
    millisecond; } gtasamf_time;` (local time; mirrors Win32 `SYSTEMTIME` without the weekday).
  - Check sizes at compile time with the negative-array-size trick
    (`typedef char gtasamf_check_u32[(sizeof(gtasamf_u32)==4)?1:-1];`), including
    `sizeof(gtasamf_size) == sizeof(void*)`.
  - Include guards, no `<stdint.h>`.
- [X] T010 Create `include/gtasamf/boundary.h` exactly as in
  [contracts/loader-core-abi.md](./contracts/loader-core-abi.md):
  - `GTASAMF_ABI_MAJOR 1` / `GTASAMF_ABI_MINOR 0` (the major is wrapped in `#ifndef` so the core
    target can override it with `GTASAMF_CORE_ABI_MAJOR_OVERRIDE`);
  - the `gtasamf_loader_info` and `gtasamf_core_api` structs, with `struct_size` first and fields
    in contract order;
  - all function pointers `__cdecl`;
  - start codes `GTASAMF_START_READY 0`, `GTASAMF_START_REFUSED 1`, `GTASAMF_START_FAILED 2`;
  - `GTASAMF_CORE_API_V1_0_SIZE` / `GTASAMF_LOADER_INFO_V1_0_SIZE` (the v1.0 struct sizes);
  - export name `GTASAMF_CORE_QUERY_NAME "gtasamf_core_query"` and the typedef
    `gtasamf_core_query_fn`;
  - `extern "C"` guards and a `GTASAMF_CORE_EXPORT` macro (`__declspec(dllexport)` when
    `GTASAMF_BUILDING_CORE`).
- [X] T011 [P] Write test `tests/host/test_log_line.cpp` (doctest) for the shared log-line
  contract. Feed the same fixed inputs to the loader formatter (T012) and the core formatter
  (T013), and assert both produce identical bytes:
  - Inputs: timestamp 2026-12-01 19:25:03.120, each level, both components, the event
    `SESSION_START`, and a message containing `\r\n`.
  - Expected: `INFO ` and `WARN ` padded to 5 characters, CRLF ending, and embedded CR/LF escaped
    as `\r`/`\n` text.
- [X] T012 [P] Implement the loader log-line formatter in `loader/common/log_line.h` and
  `loader/common/log_line.cpp` (C++98, no CRT `stdio`, no allocation).
  - `gtasamf_size gtasamf_loader_format_line(char* out, gtasamf_size cap, const gtasamf_time* t,
    int level, const char* event, const char* message)` writes one complete line with component
    `loader`, truncates safely to `cap`, and returns the length.
  - Include a tiny portable integer-to-text helper.
- [X] T013 [P] Implement the core log-line formatter in `core/common/log_format.h` and
  `core/common/log_format.cpp` (C++20, returns `std::string`). It uses the same rules as T012
  with component `core`, and exposes `enum class LogLevel { Debug, Info, Warn, Error }`.
- [X] T014 [P] Write test `tests/host/test_core_state.cpp` for the state machine in
  [data-model.md](./data-model.md):
  - `LOADED→DETECTING→READY|REFUSED|FAILED→STOPPED`;
  - a second `start` in any state other than `LOADED` returns the current outcome and does not
    transition;
  - `stop` from `READY`/`REFUSED`/`FAILED` → `STOPPED`;
  - invalid transitions are rejected.
- [X] T015 [P] Implement `core/common/core_state.h` and `core/common/core_state.cpp`:
  `enum class CoreState { Loaded, Detecting, Ready, Refused, Failed, Stopped }` and a
  `CoreStateMachine` with `begin_start()`, `finish(Outcome)`, `stop()`, `state()`, and
  `to_string(CoreState)`. No I/O.
- [X] T016 Implement the core Win32 log sink in `core/platform/pc/log_sink_win32.h` and
  `core/platform/pc/log_sink_win32.cpp`.
  - `open(const wchar_t* path)` uses `CreateFileW(path, FILE_APPEND_DATA,
    FILE_SHARE_READ|FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, …)`. A NULL path or a failure leaves
    the sink disabled.
  - `write(LogLevel, event, message)` takes the time from `GetLocalTime`, formats via T013, and
    does one `WriteFile` per line.
  - `close()` closes the file. Nothing in it throws, and every failure is silent (FR-019).
- [X] T017 Implement the loader Win32 log writer in `loader/pc/loader_log.h` and
  `loader/pc/loader_log.cpp` (C++98, `kernel32` only).
  - `loader_log_open(const wchar_t* path)` and `loader_log_write(level, event, message)` use
    `GetLocalTime`, the T012 formatter, a 1024-byte stack buffer, `CreateFileW` with
    `FILE_APPEND_DATA` and `FILE_SHARE_READ|FILE_SHARE_WRITE`, and one `WriteFile` per line.
  - `loader_log_close()`.
  - Also add a UTF-16→UTF-8 helper using `WideCharToMultiByte(CP_UTF8, …)`, so paths can go into
    messages.
- [X] T018 Create `core/CMakeLists.txt`.
  - Static library `gtasamf_core_common` from `core/common/*.cpp` (C++20, no Windows headers),
    built for both host and PC.
  - When `GTASAMF_BUILD_PC`: shared library `gtasamf-core` (output name `gtasamf-core.dll`, no
    `lib` prefix) from `core/platform/pc/*.cpp`, linking `gtasamf_core_common` and `kernel32`,
    with the compile definitions `GTASAMF_BUILDING_CORE`,
    `GTASAMF_CORE_VERSION="${GTASAMF_CORE_VERSION}"` and, if set,
    `GTASAMF_ABI_MAJOR=${GTASAMF_CORE_ABI_MAJOR_OVERRIDE}`.
  - Flags `/EHsc /W4 /permissive-`, include directory `include/`.
- [X] T019 Create the core entry skeleton in `core/platform/pc/core_entry.cpp`.
  - `extern "C" GTASAMF_CORE_EXPORT const gtasamf_core_api* __cdecl gtasamf_core_query(gtasamf_u16,
    gtasamf_u16)` returns a pointer to a `static const gtasamf_core_api`, filled with
    `sizeof(gtasamf_core_api)`, `GTASAMF_ABI_MAJOR`/`MINOR`, `GTASAMF_CORE_VERSION`, and `start`
    and `stop`. The function has no side effects (contract).
  - `start` and `stop` are `__cdecl` functions. Each body is wrapped by a helper
    `call_guarded(fn)` that catches every C++ exception with `try { … } catch (...)`, and also
    catches SEH with `__try/__except(EXCEPTION_EXECUTE_HANDLER)` in a separate non-C++-object
    frame. Either kind of fault returns `GTASAMF_START_FAILED`.
  - For now, `start` returns `GTASAMF_START_FAILED` until US1 fills it in.
- [X] T020 Create `core/platform/pc/dllmain.cpp`: `BOOL WINAPI DllMain(HINSTANCE, DWORD reason,
  LPVOID reserved)` calls `DisableThreadLibraryCalls` on attach and does nothing else (research
  R4). Leave a detach hook point calling `core_on_process_detach(reserved != nullptr)`, which is
  defined in core_entry.cpp as a no-op for now.
- [X] T021 Create the loader skeleton `loader/pc/loader.cpp`: `BOOL WINAPI DllMain(HINSTANCE,
  DWORD, LPVOID)` calls `DisableThreadLibraryCalls` on attach and always returns `TRUE`. Add the
  `GTASAMF_LOADER_VERSION` macro fallback `"0.0.0"`.
- [X] T022 Create `loader/pc/CMakeLists.txt`.
  - `include(Vc7)` and `gtasamf_vc7_add_dll(NAME gtasamf.asi SOURCES loader/pc/loader.cpp
    loader/pc/loader_log.cpp loader/common/log_line.cpp loader/common/abi_compat.cpp
    loader/common/log_rotation.cpp DEFINES GTASAMF_LOADER_VERSION="${GTASAMF_LOADER_VERSION}"
    LIBS kernel32.lib)`. The `loader/common` sources come from US1; add them to the list as they
    are created.
  - Add the target `loader_cxx98_check`: clang++ `-std=c++98 -pedantic -Werror -fsyntax-only
    --target=i686-pc-windows-msvc` on every `loader/**/*.cpp`, plus clang `-x c -std=c89
    -pedantic -Werror -fsyntax-only` on `include/gtasamf/*.h`, using the xwin headers (FR-023
    secondary check).
  - *Implemented differently:* the clang-cl + xwin variant of this check was dropped, because the
    modern Windows SDK headers need C++11 themselves. The check runs with a GNU-style clang and
    mingw-w64 headers (preset `loader-check`, CI), and the real cl 13.00 build is the authoritative
    check wherever VC7 is available. `GTASAMF_BUILD_LOADER_VC7=OFF` allows the check without VC7.
- [X] T023 Create `tests/host/CMakeLists.txt`.
  - Executable `gtasamf_host_tests` from `tests/host/test_*.cpp` plus `tests/host/main.cpp`
    (`#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN`), linking `gtasamf_core_common`.
  - Compile the `loader/common/*.cpp` sources into it as a separate object library with
    `-std=c++98 -pedantic` (so loader logic is host-tested in its real dialect).
  - Add `doctest_discover_tests` or a single `add_test(NAME host COMMAND gtasamf_host_tests)`,
    and pass `-DGTASAMF_TEST_DATA_DIR=${CMAKE_CURRENT_SOURCE_DIR}/data`.

**Checkpoint**: `ctest --preset host` runs T011/T014 (passing). `cmake --build --preset
pc-release` produces a `gtasamf.asi` that does nothing and a `gtasamf-core.dll` whose `start`
returns FAILED.

---

## Phase 3: User Story 1 - Framework starts on a supported game (Priority: P1) 🎯 MVP

**Goal**: On the PC 1.0 US compact exe, the loader rotates the log, loads the core, handshakes,
and starts it. The core fingerprints the exe, classifies it as supported, reaches `READY`, and
logs `SHUTDOWN` at exit.

**Independent Test**: [quickstart.md](./quickstart.md) V1 and V2. The main menu is reached, and
the log shows `HANDSHAKE … result=ok`, `BUILD_DETECTED … class=supported`, `STARTUP_OUTCOME:
ready`, and `SHUTDOWN`. A second launch leaves the first log in `session.prev.log`.

### Tests for User Story 1 (write first, must fail)

- [X] T024 [P] [US1] Write `tests/host/test_abi_compat.cpp` for the compatible cases of
  `gtasamf_abi_check(loader_major, loader_minor, core_major, core_minor)`. Assert `OK` for
  `(1,0,1,0)`, `(1,0,1,3)`, and `(2,1,2,1)`. The rule is "majors equal and core minor ≥ loader
  minor".
- [X] T025 [P] [US1] Write `tests/host/test_sha256.cpp` with the FIPS 180-2 known-answer vectors:
  `""`, `"abc"`, the 448-bit
  `"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"`, and one million `'a'`. Also
  assert that feeding the million-`a` input in irregular chunks (1, 63, 64, 65, 4096 bytes)
  gives the same digest, and that `to_hex` produces lowercase 64 characters.
- [X] T026 [P] [US1] Write `tests/host/test_build_catalog.cpp` against the fixture
  `tests/host/data/test_catalog.tsv` (create it: header, a `#` comment, one `supported` row, one
  `unsupported` row, both `pc-win32-x86`). Assert:
  - matching hash and platform → `Supported` with its name;
  - unsupported row → `Unsupported` with its name;
  - unknown hash → `Unknown`;
  - matching hash but a different platform → `Unknown`.
- [X] T027 [P] [US1] Write `tests/host/test_log_rotation.cpp` for
  `gtasamf_rotation_plan(bool current_exists, bool prev_exists)` (a pure decision) → the sequence
  of actions:
  - current exists → delete prev if it exists, then rename current → prev, then create a new
    current;
  - current missing → just create.
- [X] T028 [US1] Add CTest cases in `tests/host/CMakeLists.txt` that run `cmake -P
  cmake/GenerateBuildCatalog.cmake` on the bad fixtures `tests/host/data/bad_hash.tsv`
  (63-character hash), `bad_dup.tsv` (duplicate hash), `bad_class.tsv` (classification `maybe`),
  `bad_platform.tsv` (platform `ps2`), and `bad_columns.tsv` (5 columns), each with
  `WILL_FAIL TRUE`. Create the five fixtures.

### Implementation for User Story 1

- [X] T029 [P] [US1] Implement `loader/common/abi_compat.h` and `loader/common/abi_compat.cpp`
  (C++98): `enum gtasamf_abi_result { GTASAMF_ABI_OK, GTASAMF_ABI_LOADER_OUTDATED,
  GTASAMF_ABI_CORE_OUTDATED }` and `gtasamf_abi_check(...)`. The rule is exactly: `C.major >
  L.major` → `LOADER_OUTDATED`; `C.major < L.major` → `CORE_OUTDATED`; equal majors with `C.minor
  < L.minor` → `CORE_OUTDATED`; otherwise `OK`.
- [X] T030 [P] [US1] Implement `core/common/sha256.h` and `core/common/sha256.cpp`: a portable
  streaming SHA-256 (`Sha256` with `update(const void*, size_t)` and `finish() → std::array<
  std::uint8_t,32>`) plus `to_hex(digest)`. No platform headers.
- [X] T031 [P] [US1] Implement `loader/common/log_rotation.h` and `loader/common/log_rotation.cpp`
  (C++98): the pure `gtasamf_rotation_plan()` returning a fixed array of up to 3 action codes
  (`DELETE_PREV`, `RENAME_CURRENT_TO_PREV`, `CREATE_CURRENT`).
- [X] T032 [US1] Create the build catalog data file `data/builds/pc.tsv` exactly as in
  [contracts/build-catalog-format.md](./contracts/build-catalog-format.md). It has a header row
  and a single data row:
  `23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419`, `pc-win32-x86`,
  `PC 1.0 US (compact)`, `supported`, `gtasa-pc-matching@bf1148f72304:config/gta_sa.sha256`,
  `byte-matched base of gtasa-pc-matching`. Use TAB separators.
- [X] T033 [US1] Implement `cmake/GenerateBuildCatalog.cmake`, usable as `cmake -P` with
  `-DIN=<tsv> -DOUT=<inc>` and as an included function.
  - Parse the TSV: skip the header and `#` lines, and require exactly 6 columns.
  - Validate the `sha256` value against `^[0-9a-f]{64}$`, that hashes are unique,
    `platform` ∈ {`pc-win32-x86`}, and `classification` ∈ {`supported`, `unsupported`}.
    Otherwise `message(FATAL_ERROR "<file>:<line>: <reason>")`.
  - Emit `build_catalog_data.inc` with one entry per row: `{ {0x23,0x34,…32 bytes}, Platform::
    PcWin32X86, "PC 1.0 US (compact)", Classification::Supported, "<source>" },`.
  - Wire it in `core/CMakeLists.txt` as an `add_custom_command` producing
    `${CMAKE_CURRENT_BINARY_DIR}/generated/build_catalog_data.inc` from `data/builds/pc.tsv`, and
    add that directory to the include path of `gtasamf_core_common`. The host tests use the
    fixture instead (T026).
- [X] T034 [US1] Implement `core/common/build_catalog.h` and `core/common/build_catalog.cpp`:
  - `enum class Platform { PcWin32X86 }`;
  - `enum class Classification { Supported, Unsupported }`;
  - `struct CatalogEntry { std::array<uint8_t,32> sha256; Platform platform; const char* name;
    Classification classification; const char* source; }`;
  - `std::span<const CatalogEntry> builtin_catalog()`, which includes the generated `.inc`;
  - `struct BuildMatch { enum Kind { Supported, Unsupported, Unknown } kind; const CatalogEntry*
    entry; }`;
  - `BuildMatch classify(const std::array<uint8_t,32>& sha, Platform, std::span<const
    CatalogEntry>)`, a pure function;
  - a test-only `parse_catalog_tsv(std::string_view)` used by T026 that applies the same
    validation rules as T033.
- [X] T035 [US1] Implement the exe fingerprint in `core/platform/pc/exe_fingerprint.h` and
  `core/platform/pc/exe_fingerprint.cpp`.
  - `std::optional<Fingerprint> fingerprint_game_exe(std::wstring& error)`:
    - get the path with `GetModuleFileNameW(nullptr, …)`, growing the buffer up to 32768 chars;
    - open it with `CreateFileW(GENERIC_READ, FILE_SHARE_READ|FILE_SHARE_WRITE, OPEN_EXISTING,
      FILE_FLAG_SEQUENTIAL_SCAN)` and read it in 1 MiB chunks into the T030 hasher;
    - time it with `QueryPerformanceCounter` → `hash_ms`;
    - read `pe_timestamp` (`FileHeader.TimeDateStamp`) and `image_size`
      (`OptionalHeader.SizeOfImage`) from `GetModuleHandleW(nullptr)` headers, used only as log
      details.
  - Platform is `Platform::PcWin32X86`. Return `std::nullopt` with a filled `error` on any I/O
    failure.
- [X] T036 [US1] Implement the core `start` READY path and logging in
  `core/platform/pc/core_entry.cpp`.
  - Check `info != nullptr && info->struct_size >= GTASAMF_LOADER_INFO_V1_0_SIZE`, and copy
    `loader_version`, `loader_dir` and `log_path` into core-owned storage (`gtasamf_loader_info` is
    valid only during the call).
  - Open the T016 sink on `log_path`.
  - Log `CORE_START: core=<ver> abi=<M.m>`. Transition `begin_start()` (T015). Run T035, then
    classify against `builtin_catalog()` (T034).
  - On `Supported`, log `BUILD_DETECTED` at INFO with `platform=pc-win32-x86 sha256=<hex>
    class=supported name="<name>" pe_timestamp=0x… image_size=… hash_ms=…`, then
    `STARTUP_OUTCOME: ready`. `finish(Ready)` and return `GTASAMF_START_READY`.
  - Make **no** writes to game memory, and no `VirtualProtect`/`WriteProcessMemory`/hooks
    (FR-014). Create no threads, load no DLLs (research R4).
- [X] T037 [US1] Implement core shutdown in `core/platform/pc/core_entry.cpp` and
  `core/platform/pc/dllmain.cpp`:
  - `core_on_process_detach(true)` (process exit) logs `SHUTDOWN: state=<state>` and closes the
    sink, without calling the loader;
  - `stop()` (explicit unload) logs `SHUTDOWN`, transitions `stop()`, and closes the sink;
  - make both idempotent.
- [X] T038 [US1] Implement log setup and rotation in `loader/pc/loader.cpp`.
  - Find the game directory from `GetModuleFileNameW(nullptr)`, then create `<game
    dir>\gtasamf\` and `<game dir>\gtasamf\logs\` with `CreateDirectoryW` (ignoring
    `ERROR_ALREADY_EXISTS`).
  - Apply `gtasamf_rotation_plan` (T031) to `session.log`/`session.prev.log` using
    `GetFileAttributesW`, `DeleteFileW` and `MoveFileW`.
  - `loader_log_open` the new `session.log` and log `SESSION_START: loader=<ver> abi=<M.m>
    loader=<path> exe=<path> pid=<GetCurrentProcessId>`.
- [X] T039 [US1] Implement the loader happy path in `loader/pc/loader.cpp` (DllMain
  `DLL_PROCESS_ATTACH`, after T038).
  - Build `<loader dir>\gtasamf-core.dll` from `GetModuleFileNameW(hinstDLL)`, then
    `LoadLibraryW` it and `GetProcAddress(GTASAMF_CORE_QUERY_NAME)`.
  - Call `api = query(GTASAMF_ABI_MAJOR, GTASAMF_ABI_MINOR)` and
    `gtasamf_abi_check(...)` (T029). On `OK`, log `HANDSHAKE: loader_abi=1.0 core_abi=<M.m>
    core=<ver> result=ok`.
  - Fill a stack `gtasamf_loader_info` (`struct_size`, ABI, version, `loader_dir`, `log_path`),
    call `rc = api->start(&info)`, and log `STARTUP_RESULT: code=<rc> (<ready|refused|failed>)`.
  - Keep the `HMODULE` and `api` in statics. Always return `TRUE`.
- [X] T040 [US1] Implement loader detach in `loader/pc/loader.cpp`.
  - `DLL_PROCESS_DETACH` with `reserved == NULL` (explicit unload) and a loaded core:
    `api->stop()`, then `FreeLibrary(core)`, then `loader_log_close()`.
  - With `reserved != NULL` (process exit), do **not** call into the core; only
    `loader_log_close()` (research R5).
- [X] T041 [US1] Build with `cmake --build --preset pc-release`, run `ctest --preset host` (all
  US1 tests pass), then run [quickstart.md](./quickstart.md) V1 (10 consecutive launches, all
  `ready`, per SC-001) and V2 on the compact exe.
  Record the results in `docs/verification/pc-bootstrap.md` (created in T053).

**Checkpoint**: The MVP. US1 works on its own on a supported exe.

---

## Phase 4: User Story 2 - Unsupported or unknown game build is refused safely (Priority: P2)

**Goal**: Any executable other than the compact one ends in `REFUSED`, with the build name or
fingerprint in the log, and the game is never modified.

**Independent Test**: [quickstart.md](./quickstart.md) V3 and V10. An unknown or unsupported exe
reaches the main menu, and the log shows `class=unknown|unsupported` and `STARTUP_OUTCOME:
refused`. The game's code section is byte-identical with and without the framework.

### Tests for User Story 2 (write first, must fail)

- [X] T042 [P] [US2] Write `tests/host/test_startup_decision.cpp` for the pure
  `decide_startup(const BuildMatch&)` → `{CoreOutcome, LogLevel, reason}`:
  - `Supported` → `Ready`/Info/`"supported build"`;
  - `Unsupported` → `Refused`/Warn/`"build '<name>' is not supported"`;
  - `Unknown` → `Refused`/Warn/`"unknown build"`.

### Implementation for User Story 2

- [X] T043 [US2] Implement `core/common/startup_decision.h` and
  `core/common/startup_decision.cpp`: `decide_startup()` as specified in T042, with
  `enum class CoreOutcome { Ready, Refused, Failed }` mapping to `GTASAMF_START_*`.
- [X] T044 [US2] Refactor `start` in `core/platform/pc/core_entry.cpp` to go through
  `decide_startup()` (T043).
  - On `Refused`: log `BUILD_DETECTED` at WARN with `class=unknown sha256=<hex>` (or
    `class=unsupported name="<name>"`) plus the PE details. Log `STARTUP_OUTCOME: refused
    reason=<reason>`, `finish(Refused)`, and return `GTASAMF_START_REFUSED`.
  - The core stays loaded but inactive (contract), and **nothing** touches game memory (FR-013).
- [X] T045 [US2] Add the CTest guard `no_game_memory_writes` in `tests/host/CMakeLists.txt`. It
  runs a `cmake -P` script `cmake/CheckNoGameWrites.cmake` (create it) that scans every `.cpp`
  and `.h` file under `core/` and `loader/`. It fails, naming the file and line, if any of them
  contains one of the whole-word identifiers `VirtualProtect`, `VirtualProtectEx`,
  `WriteProcessMemory`, or `FlushInstructionCache`. It checks nothing else (no address-literal or
  `memcpy` heuristics). This supports SC-003 until hooks are introduced by a later feature, which
  will replace the guard with the central hook registry's own checks.
- [X] T046 [US2] Run [quickstart.md](./quickstart.md) V3 (an unknown exe and, if available, any
  other 1.0 exe) and V10 (compare a code-section dump of the compact exe, with and without the
  framework). Record the results in `docs/verification/pc-bootstrap.md`.

**Checkpoint**: US1 and US2 both work. Wrong builds are refused safely.

---

## Phase 5: User Story 3 - Broken or mismatched installation fails gracefully (Priority: P3)

**Goal**: A missing, corrupt, wrong-architecture or ABI-incompatible core, a duplicate loader,
an internal core failure, or an unwritable log location: each is reported specifically, and the
game always continues.

**Independent Test**: [quickstart.md](./quickstart.md) V4–V8. Each scenario reaches the main
menu, and the log names its specific event.

### Tests for User Story 3 (write first, must fail)

- [X] T047 [P] [US3] Extend `tests/host/test_abi_compat.cpp` with the mismatch cases:
  - `(1,0, 2,0)` → `LOADER_OUTDATED`
  - `(2,0, 1,5)` → `CORE_OUTDATED`
  - `(1,3, 1,2)` → `CORE_OUTDATED`
  - `(1,0, 0,9)` → `CORE_OUTDATED`

### Implementation for User Story 3

- [X] T048 [US3] Implement the loader failure paths in `loader/pc/loader.cpp`. Each logs its event
  per [contracts/log-format.md](./contracts/log-format.md) and returns `TRUE`.
  - Core file missing (checked with `GetFileAttributesW == INVALID_FILE_ATTRIBUTES` before
    `LoadLibraryW`) → `CORE_NOT_FOUND: path=<path>` (ERROR).
  - `LoadLibraryW` fails → `CORE_LOAD_FAILED: path=<path> error=<GetLastError>
    message="<FormatMessageW text, UTF-8, trimmed>"`. This covers garbage files and 64-bit DLLs
    (`ERROR_BAD_EXE_FORMAT`).
  - Export missing, `query` returning NULL, or `struct_size < GTASAMF_CORE_API_V1_0_SIZE` →
    `CORE_INVALID: reason=<…>`, then `FreeLibrary`.
  - ABI mismatch → `HANDSHAKE` at ERROR: `loader_abi=1.0 core_abi=<M.m> core=<ver>
    result=<loader-outdated|core-outdated> action="update the <loader|core>"`, then `FreeLibrary`,
    and `start` is never called.
  - A `start` return code outside 0–2 → `STARTUP_RESULT: code=<n> (failed, unknown code)`.
- [X] T049 [US3] Implement duplicate-loader detection in `loader/pc/loader.cpp` (research R9).
  - Right after log setup, `CreateMutexW(nullptr, FALSE, L"Local\\gtasamf.loader.<pid>")`. If
    `GetLastError() == ERROR_ALREADY_EXISTS`, log `DUPLICATE: another gtasamf loader is already
    active in this process` (WARN), close the handle, and return `TRUE` without loading the core.
  - Keep the first instance's handle open for the life of the process.
  - The duplicate MUST NOT rotate the log: do the mutex check **before** T038's rotation, and have
    the duplicate open the existing `session.log` for append only.
- [X] T050 [US3] Implement the log location fallback in `loader/pc/loader.cpp`.
  - If creating or opening `<game dir>\gtasamf\logs\session.log` fails, retry under
    `%LOCALAPPDATA%\gtasamf\logs\` (read with `GetEnvironmentVariableW(L"LOCALAPPDATA")`), with the
    same rotation.
  - If that fails too, disable logging and pass `log_path = NULL` to the core. Startup continues
    unchanged (FR-019).
- [X] T051 [US3] Harden core failure handling in `core/platform/pc/core_entry.cpp`.
  - An exe fingerprint error (T035 returns `nullopt`) → log `BUILD_DETECTED` at ERROR with
    `error="<msg>"`, then `STARTUP_OUTCOME: failed reason=<msg>`. `finish(Failed)` and return
    `GTASAMF_START_FAILED`.
  - Any C++ exception or SEH fault caught by `call_guarded` → log `STARTUP_OUTCOME: failed
    reason="internal fault <code>"` where possible, `finish(Failed)`, and return
    `GTASAMF_START_FAILED`.
  - Invalid `info` (NULL or too small) → return `FAILED` without logging, since no log path is
    known.
  - A second `start` returns the current outcome code and does nothing else (data-model).
- [X] T052 [US3] Make the `pc-abi-skew` preset produce `build/pc-abi-skew/gtasamf-core.dll`
  reporting ABI `2.0` (via `GTASAMF_CORE_ABI_MAJOR_OVERRIDE` in `core/CMakeLists.txt`). Then run
  [quickstart.md](./quickstart.md) V4–V8 and record the results in
  `docs/verification/pc-bootstrap.md`.

**Checkpoint**: All three user stories work independently.

---

## Phase 6: Polish & Cross-Cutting Concerns

- [X] T053 [P] Create `docs/verification/pc-bootstrap.md`: the PC bootstrap manual verification
  procedure (FR-022). Link to [quickstart.md](./quickstart.md) V1–V10 and add a results table
  template (date, commit, exe sha256, V1–V10 pass/fail, notes) to be filled in for each PR that
  touches `loader/pc/` or `core/platform/pc/`.
- [X] T054 [P] Create `docs/support-matrix.md`. Its table has columns Platform | Build | sha256 |
  bootstrap, with one row: `PC (Win32 x86) | 1.0 US compact | 23343eaa…2419 | supported`. Note
  that the gtasa-pc-matching normal exe and other builds are unsupported or unknown for now.
- [x] T055 [P] Update `specs/001-pc-bootstrap/plan.md` "Source Code" tree (done before
  implementation, so the plan matches the tasks from the start):
  - move `abi_compat` and `log_rotation` from `core/common/` to `loader/common/`;
  - add `loader/common/log_line.*`, `core/common/startup_decision.*`,
    `cmake/CheckNoGameWrites.cmake`, and `tests/host/data/`.
- [X] T056 [P] Add the CTest guard `loader_size` in `tests/host/CMakeLists.txt` via
  `cmake/CheckLoaderSize.cmake` (create it). It counts non-blank, non-comment-only lines in
  `loader/**/*.cpp` and `loader/**/*.h`, and fails above 500 (SC-006).
- [X] T057 [P] Create `.github/workflows/ci.yml`, triggered on pull requests and pushes to
  `main`, running on ubuntu-latest.
  - Install clang, cmake and ninja. Run `cmake --preset host`, `cmake --build --preset host` and
    `ctest --preset host --output-on-failure`.
  - Also run the `loader_cxx98_check` syntax pass using mingw-w64's Win32 headers (the
    `mingw-w64-i686-dev` package) instead of xwin, with the matching target
    `--target=i686-w64-mingw32` (not the MSVC triple, which those headers don't support). This
    needs `loader_cxx98_check` to accept `GTASAMF_WIN32_HEADERS` and `GTASAMF_CXX98_TARGET`
    overrides.
  - Add a second job, `loader-vc7`, that downloads `https://gtasa.alma.mu/gtasa-buildtools.zip`,
    checks it against the sha256 in gtasa-pc-matching's `config/deps-zip.sha256` (fetched from
    that repository's `main`), unzips `deps/vc7`, installs wine with 32-bit support, and builds
    only the loader target with `GTASAMF_VC7_ROOT` set. This verifies FR-023 against the real
    cl 13.00 on every PR. Cache the zip between runs.
- [X] T058 [P] Create `README.md` at repository root, covering:
  - the project's purpose (one paragraph, linking to the constitution);
  - the current status (PC bootstrap only);
  - build steps (the quickstart's Build section, condensed);
  - installation (copy `gtasamf.asi` and `gtasamf-core.dll` next to an ASI loader);
  - where logs are written;
  - the legal note that no game files are included.
- [X] T059 Run [quickstart.md](./quickstart.md) V9 (startup time with and without the framework,
  3 runs each, ≤ 1 s difference, `hash_ms` from the log) and a final full V1–V10 pass. Record the
  results in `docs/verification/pc-bootstrap.md` and paste the summary into PR #1.

---

## Dependencies & Execution Order

### Phase dependencies

- **Setup (Phase 1)**: none. T005 → T008 (presets reference root options). T006 and T007 come
  before T008.
- **Foundational (Phase 2)**: depends on Setup. T009 → T010 → (T016, T017, T019, T021). T012 and
  T013 → T011 passes. T015 → T014 passes. T018 needs T013 and T015. T022 needs T007, T017 and
  T021. T023 needs T004 and T018.
- **US1 (Phase 3)**: depends on Foundational. Tests T024–T028 come first. T029/T030/T031 are
  independent of each other. T032 → T033 → T034. T030 → T035. T034, T035 and T015 → T036 → T037.
  T031 → T038 → T039 → T040. T029 → T039. T041 is last.
- **US2 (Phase 4)**: depends on US1's T036 (it refactors `start`). T042 → T043 → T044. T045 is
  independent. T046 is last.
- **US3 (Phase 5)**: depends on US1's T039 and T036. T047 can come first. T048, T049 and T050
  all edit `loader/pc/loader.cpp`, so do them in sequence. T051 edits `core_entry.cpp`, so do it
  after T044. T052 is last.
- **Polish (Phase 6)**: T053 and T054 can start any time after Setup (T041/T046/T052 write into
  T053's file, so create it early if convenient). T055–T058 are independent. T059 is last.

### User story dependencies

- **US1 (P1)**: the base. No dependency on the other stories.
- **US2 (P2)**: builds on US1's core `start` and is testable on its own with an unknown exe.
- **US3 (P3)**: builds on US1's loader and core. Its failure paths are independent of US2.

## Parallel Opportunities

- **Setup**: T003, T004, T006 and T007 together.
- **Foundational**: T011–T015 together (different files). T016 and T017 together after T010.
- **US1 tests**: T024, T025, T026 and T027 together. **US1 implementation**: T029, T030 and T031
  together, while T032→T033→T034 runs as a chain alongside them.
- **US2 and US3**: once US1 is done, US2 (core) and US3's loader tasks T048–T050 can proceed in
  parallel, because they touch different files. T051 waits for T044.
- **Polish**: T053–T058 together.

### Parallel example: User Story 1

```text
Batch A (tests):   T024 test_abi_compat.cpp | T025 test_sha256.cpp | T026 test_build_catalog.cpp | T027 test_log_rotation.cpp
Batch B (logic):   T029 loader/common/abi_compat | T030 core/common/sha256 | T031 loader/common/log_rotation
Chain C (catalog): T032 data/builds/pc.tsv → T033 GenerateBuildCatalog.cmake → T034 build_catalog
Then:              T035 → T036 → T037 (core)  ‖  T038 → T039 → T040 (loader)  → T041
```

## Implementation Strategy

### MVP first (US1 only)

1. Phase 1 (Setup), then Phase 2 (Foundational).
2. Phase 3 (US1). **Stop and validate**: host tests green, V1 and V2 pass on the compact exe.
3. Push to `001-pc-bootstrap` and update PR #1.

### Incremental delivery

1. US1, the MVP: the core starts on the supported exe.
2. US2: wrong builds are refused safely. Validate V3 and V10.
3. US3: broken installs fail gracefully. Validate V4–V8.
4. Polish: docs, CI, size guard, and V9 plus a full V1–V10 run before marking PR #1 ready for
   review.

## Notes

- Commit after each task or logical group, on `001-pc-bootstrap` only (constitution: Branching).
- Never commit game executables, the VC7 toolchain (`deps/`), or the xwin SDK.
- The loader must always return `TRUE` from `DllMain`. No path may stop the game from starting
  (FR-020).
