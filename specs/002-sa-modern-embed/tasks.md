---
description: "Task list for 002-sa-modern-embed"
---

# Tasks: Core Embedded in sa_modern (No ASI Loader)

**Input**: Design documents from `/specs/002-sa-modern-embed/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md), [research.md](./research.md),
[data-model.md](./data-model.md), [contracts/](./contracts/), [quickstart.md](./quickstart.md)

**Tests**: Included. Constitution Principle VI and spec FR-020/SC-007 require automated coverage
on every target. Test tasks come before the code they cover, and must fail until it exists.

**Organization**: tasks are grouped by user story:
- US1 (P1): the framework starts inside sa_modern;
- US2 (P2): sa_modern plays on when the framework refuses or faults;
- US3 (P3): no double start on Windows.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: can run in parallel (different files, no dependency on an incomplete task)
- **[Story]**: the user story the task belongs to (US1, US2, US3)

## Conventions used by every task

- **Entrypoint code** (`loader/**`, `include/gtasamf/**`):
  - The loader baseline: C++98 as cl 13.00 accepts it. No C++11, no `<stdint.h>` (use
    `gtasamf/types.h`), no partial template specialization, no exceptions, no RTTI.
  - Headers in `include/gtasamf/` also compile as C89.
  - The Win32 parts (`loader/pc`, `loader/win32`, `loader/embed/embed_win32.cpp`) use kernel32
    only, with no CRT stdio.
  - `loader/embed/embed_posix.cpp` MAY use C stdio, `<sys/stat.h>` `mkdir` and `rename`.
- **Core code** (`core/**`):
  - C++20.
  - `core/common/` includes no OS headers and builds for the host.
  - OS code lives only in `core/platform/windows/` or `core/platform/posix/`.
- **Embedded core**:
  - Compiled with `GTASAMF_EMBEDDED=1`.
  - It MUST NOT contain fingerprint, address-file or memory-patching code (research R3, R5).
- **Log lines**: [001 log-format](../001-pc-bootstrap/contracts/log-format.md) plus
  [log-format-delta](./contracts/log-format-delta.md). The two entrypoints' lines are
  byte-identical in format.
- **Targets**: `windows-x86`, `windows-x64`, `linux-i386`, `linux-x86_64`, `linux-aarch64`,
  `macos-arm64`, `macos-x86_64` (data-model: Target).
- **sa_modern**: the sa_modern checkout is `../gtasa-pc-matching` (remote
  `github.com/Almamu/sa_modern`). Its changes are made on a branch `gtasamf-embed` there and go
  out as a separate PR (constitution branching rule, spec Assumptions).

---

## Phase 1: Setup (Shared Infrastructure)

- [X] T001 Rename `core/platform/pc/` to `core/platform/windows/` with `git mv`, and update every
  path in `core/CMakeLists.txt`, `cmake/CheckNoGameWrites.cmake`, `tests/host/CMakeLists.txt` and
  `README.md`. Then rebuild presets `host` and `pc-release`, and confirm both still build and
  `ctest --preset host` passes (no behaviour change).
- [X] T002 Create the empty directories `loader/win32/`, `loader/embed/`, `core/platform/posix/`
  and `tests/embed/`, each with a CMake stub.
- [X] T003 [P] Create `cmake/toolchains/clang-cl-x86_64-windows.cmake`. Copy the i686 file, with
  `--target=x86_64-pc-windows-msvc`, xwin's `x86_64` lib folders, and
  `CMAKE_SYSTEM_PROCESSOR AMD64`.
- [X] T004 Add root options to `CMakeLists.txt`:
  - `GTASAMF_BUILD_EMBED` (default OFF);
  - `GTASAMF_EMBED_ONLY` (when ON, it forces `GTASAMF_BUILD_EMBED=ON` and
    `GTASAMF_BUILD_PC=OFF`, turns off host tests, and configures nothing but `gtasamf_embed`);
  - `GTASAMF_TEST_FAULT_ON_START` (cache STRING: empty, `throw` or `seh`);
  - `GTASAMF_TEST_EMPTY_REVISION` (BOOL, default OFF).
  
  Also set `CMAKE_POSITION_INDEPENDENT_CODE ON` and, for MSVC/clang-cl,
  `CMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded$<$<CONFIG:Debug>:Debug>` (research R12).
- [X] T005 Add presets to `CMakePresets.json`, each with `GTASAMF_BUILD_EMBED=ON`,
  `GTASAMF_BUILD_HOST_TESTS=ON` where the target can run tests, and build and test presets of the
  same name:
  - `embed-linux-x86_64`;
  - `embed-linux-i386` (`CMAKE_C_FLAGS`/`CMAKE_CXX_FLAGS=-m32`);
  - `embed-windows-x86` and `embed-windows-x64` (clang-cl toolchains, with the harness run
    through `CMAKE_CROSSCOMPILING_EMULATOR=wine`).

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: ABI 1.1, the core split into a shared start sequence plus backends, and the shared
Win32 entrypoint code. Every story needs these.

- [X] T006 Extend `include/gtasamf/boundary.h` to ABI 1.1, exactly as in
  [contracts/loader-core-abi-1.1.md](./contracts/loader-core-abi-1.1.md):
  - `GTASAMF_ABI_MINOR 1`;
  - `GTASAMF_ENTRYPOINT_ASI 0u` and `GTASAMF_ENTRYPOINT_EMBEDDED 1u`;
  - the `gtasamf_host_identity` struct;
  - the appended `entrypoint`, `host` and `log_path_utf8` fields;
  - `GTASAMF_LOADER_INFO_V1_1_SIZE`, keeping `GTASAMF_LOADER_INFO_V1_0_SIZE`.
  
  Update the header comment to say 1.1.
- [X] T007 [P] Create `include/gtasamf/embed.h` exactly as in
  [contracts/embed-api.md](./contracts/embed-api.md): `gtasamf_embed_host`,
  `gtasamf_embed_start` and `gtasamf_embed_stop`, plus `gtasamf_embed_note_entrypoint` under
  `#ifdef _WIN32`, all `GTASAMF_CDECL`, with `extern "C"` guards. It must compile as C89 and
  C++98.
- [X] T008 [P] Write `tests/host/test_target.cpp`: `gtasamf::core_target()` returns
  `linux-x86_64` on the x86-64 host build and `linux-i386` under the i386 preset. On every build,
  the string equals `gtasamf_embed_target_name()` from `loader/embed/embed_target.h`.
- [X] T009 [P] Create `core/common/target.h`, with a `constexpr const char* core_target()` mapping
  the compiler macros of data-model "Target". Any other combination is `#error "gtasamf: unsupported
  target"`.
- [X] T010 [P] Create `loader/embed/embed_target.h` (C++98): the same mapping as a macro
  `GTASAMF_EMBED_TARGET` (string literal) and an inline `gtasamf_embed_target_name()`, with the
  same `#error`.
- [X] T011 [P] Write `tests/host/test_core_start.cpp` against a fake `PlatformServices` (records
  log lines; identification step returns a canned result; `guarded_call` runs directly). It
  checks:
  - The ready sequence: `CORE_START`, then `BUILD_DETECTED`, then `STARTUP_OUTCOME: ready`,
    and `start` returns 0.
  - The refused sequence returns 1.
  - A repeat `start` returns the first result and logs nothing.
  - `stop` logs `SHUTDOWN: state=<s>` once, and never if start never ran.
  - An identification step that throws gives `STARTUP_OUTCOME: failed reason="internal fault
    (exception: …)"` and returns 2.
- [X] T012 Create `core/common/core_start.h`/`.cpp`: move the platform-neutral body of 001's
  `start_impl`, `shutdown_once`, `fail_start` and `on_internal_fault` out of
  `core/platform/windows/core_entry.cpp`, written against:
  ```cpp
  struct PlatformServices {
    virtual bool open_log(const gtasamf_loader_info&) = 0;
    virtual void write(LogLevel, std::string_view ev, std::string_view msg) = 0;
    virtual void close_log() = 0;
    virtual Identification identify(const gtasamf_loader_info&) = 0;
  };
  ```
  `Identification` carries `{StartupDecision decision; std::string detected_line;}`.
  - Keep 001's event texts unchanged.
  - Add `loader=` to `CORE_START`, as 001 already does.
  - The ASI `BUILD_DETECTED` gains a leading `source=exe-hash`.
  
  Make T011 pass.
- [X] T013 Rewrite `core/platform/windows/core_entry.cpp` as the Windows backend over
  `core_start`:
  - `Win32Services`: `open_log` takes `info.log_path` (UTF-16); `identify` is 001's fingerprint
    plus `classify` plus `decide_startup` under `#if !GTASAMF_EMBEDDED`, and the declared path (T022) under `#if GTASAMF_EMBEDDED`.
  - Keep `start_seh`/`stop_seh` as `guarded_call` (research R10).
  - Keep `gtasamf_core_on_process_detach` for the DLL only.
  - `gtasamf_core_query` stays the single C entry, exported only when `GTASAMF_BUILDING_CORE` and
    not `GTASAMF_EMBEDDED`.
- [X] T014 Update `core/CMakeLists.txt`:
  - Split the shared core sources into two explicit lists (no globs):
    - `GTASAMF_CORE_SHARED`: `core_state.cpp`, `log_format.cpp`, `startup_decision.cpp`,
      `core_start.cpp` and `declared_build.cpp` (T021).
    - `GTASAMF_CORE_CATALOG`: `sha256.cpp`, `build_catalog.cpp`, the generated
      `build_catalog_data.inc` and `startup_decision_catalog.cpp`.
  - Move `decide_startup(const BuildMatch&)` out of `startup_decision.cpp` into the new
    `core/common/startup_decision_catalog.cpp`, so that `startup_decision.h` no longer includes
    `build_catalog.h` (forward-declare `BuildMatch`).
  - `gtasamf_core_common` (host tests and the DLL) links both lists.
  - `gtasamf-core` (the DLL) is built only when `GTASAMF_BUILD_PC` and the target is
    `windows-x86`.
  - New `gtasamf_embed` STATIC library, from these explicit sources:
    - `GTASAMF_CORE_SHARED` only, never `GTASAMF_CORE_CATALOG`;
    - the backend: `platform/windows/core_entry.cpp` and `log_sink_win32.cpp` on WIN32
      (never `dllmain.cpp` or `exe_fingerprint.cpp`), `platform/posix/*` otherwise;
    - `loader/embed/*` and `loader/common/*`, plus `loader/win32/*` on WIN32.
    
    T029's guard checks this list.
  - Core sources build as C++20 with `GTASAMF_EMBEDDED=1` and `GTASAMF_BUILDING_CORE`. Loader
    sources build as C++98 (`-std=c++98`, or no `/std` with MSVC), with `-fno-exceptions -fno-rtti`
    or MSVC `/EHs-c- /GR-`.
  - Public include dir `include/`.
  - The `GTASAMF_TEST_*` options become compile definitions.
- [X] T015 [P] Move the Win32 log append (`loader_log_open/write/close`, `loader_text_wide`) from
  `loader/pc/loader_log.{h,cpp}` to `loader/win32/win32_log.{h,cpp}`. Add
  `win32_session_log_path(WCHAR* out, cap)` (exe dir `\gtasamf\logs\session.log`, rotating with
  `gtasamf_rotation_plan`, falling back to `%LOCALAPPDATA%`, NULL when neither is writable) and
  `win32_take_session_mutex()` (`Local\gtasamf.loader.<pid>`). Both are lifted unchanged from
  `loader/pc/loader.cpp`.
- [X] T016 Make `loader/pc/loader.cpp` use `loader/win32/` (T015), pass ABI 1.1 info
  (`entrypoint=GTASAMF_ENTRYPOINT_ASI`, `host=NULL`, `log_path_utf8=NULL`), and add
  `entrypoint=asi target=pc-win32-x86` to `SESSION_START`. Update `loader/pc/CMakeLists.txt` (the
  VC7 command and the C++98 check) to compile `loader/win32/*.cpp` too. Then rebuild
  `loader-vc7` and `loader-check`, and confirm `CheckLoaderSize` still passes (≤ 500).
- [X] T017 Update `specs/001-pc-bootstrap/contracts/log-format.md`'s example, and
  `tests/host/test_startup_decision.cpp`/`test_log_line.cpp` expectations, for the additive
  fields (`entrypoint=`, `target=`, `source=exe-hash`). Run `ctest --preset host`.

**Checkpoint**: the retail path builds and behaves as in 001 with ABI 1.1 (a smoke run under wine,
as in 001's smoke table, shows `ready` and `SHUTDOWN`).

---

## Phase 3: User Story 1 - Framework starts inside sa_modern on every desktop target (Priority: P1) 🎯 MVP

**Goal**: The embed glue plus the embedded core reach `ready` with a declared sa_modern identity
on every target. sa_modern calls them.

**Independent Test**: The harness passes its ready and rotation cases on every target in CI.
sa_modern on Linux x86-64 logs `SESSION_START entrypoint=embedded` … `ready` … `SHUTDOWN
state=ready` (quickstart E1, E2).

### Tests for User Story 1 (write first, must fail)

- [X] T018 [P] [US1] Write `tests/host/test_declared_build.cpp` for
  `classify_declared(identity, core_target, known_products)`, one case per data-model rule, in
  order:
  1. NULL identity → `refused: no identity from an embedding host`.
  2. `product` empty or not `sa_modern` → `refused: unknown product '<p>'`.
  3. Empty `version` → `refused: incomplete identity: missing version`.
  4. Empty `revision` → `refused: incomplete identity: missing revision`.
  5. `target` ≠ core target → `refused: target mismatch: declared <a>, core built for <b>`.
  6. Otherwise → `supported`.
  
  Also check that the first failing rule wins.
- [X] T019 [P] [US1] Write `tests/embed/harness.cpp` (C++17, links `gtasamf_embed`). It takes a
  case name and a case directory as arguments. Every case runs from its own copy of the harness:
  the CTest driver (T020) copies `gtasamf_embed_harness[.exe]`, and on Windows `note_dll.dll`
  (T038), into `<case dir>/bin/`, and runs it from there. On Windows, the log is therefore in
  `<case dir>\bin\gtasamf\logs`, the real exe-dir rule with no test-only override. On
  Linux/macOS, `user_dir` is `<case dir>/user`. Case `ready`:
  - `gtasamf_embed_start({sizeof, "sa_modern", "v0.0.0-test", "0123abc", <case dir>/user})` returns 0;
  - the log at `<case dir>/user/gtasamf/logs/session.log` (Linux/macOS) or
    `<case dir>\bin\gtasamf\logs\session.log` (Windows) holds, in order, `SESSION_START` (with `entrypoint=embedded target=<core target>`),
    `HANDSHAKE … result=ok`, `CORE_START`, `BUILD_DETECTED: source=declared product=sa_modern
    version=v0.0.0-test revision=0123abc target=<t> class=supported`, `STARTUP_OUTCOME: ready`
    and `STARTUP_RESULT: code=0`;
  - after `gtasamf_embed_stop()`, `SHUTDOWN: state=ready` appears exactly once, and a second stop
    adds nothing.
  
  Case `rotation`: run `ready` twice, then `session.prev.log` holds the first session. Case
  `restart`: a second `gtasamf_embed_start` in the same process returns 0 and adds no line.
- [X] T020 [US1] Write `tests/embed/CMakeLists.txt`: build `gtasamf_embed_harness` when
  `GTASAMF_BUILD_EMBED`, and register CTest tests `embed.ready`, `embed.rotation` and
  `embed.restart`. Each test runs `cmake -P tests/embed/RunCase.cmake`, which deletes and
  recreates `${CMAKE_CURRENT_BINARY_DIR}/cases/<case>`, copies the harness (and, on Windows,
  `note_dll.dll`) into its `bin/`, and runs it with `CMAKE_CROSSCOMPILING_EMULATOR` when that is
  set. No two cases share a directory.

### Implementation for User Story 1

- [X] T021 [P] [US1] Create `core/common/declared_build.h`/`.cpp`:
  - `DeclaredIdentity` (four `std::string`s);
  - `DeclaredMatch {bool supported; std::string reason;}`;
  - a `known_products` span containing `"sa_modern"`;
  - `classify_declared(...)` per data-model "DeclaredClassification";
  - a `decide_startup(const DeclaredMatch&)` overload in `startup_decision.h`/`.cpp`
    (supported → Ready/Info; refused → Refused/Warn with the reason).
  
  Make T018 pass.
- [X] T022 [US1] Implement the embedded identification step, shared by both backends, in
  `core/common/core_start.cpp` (`identify_declared(const gtasamf_loader_info&)`):
  - `struct_size < GTASAMF_LOADER_INFO_V1_1_SIZE` → Failed, "embedded core needs ABI 1.1 info".
  - `entrypoint != GTASAMF_ENTRYPOINT_EMBEDDED` or `host == NULL` → Refused, "no identity from an
    embedding host".
  - Otherwise, copy `host->product/version/revision/target` (NULL → empty) and call
    `classify_declared(…, core_target(), known_products)`.
  - The detected line is `source=declared product=<p> version=<v> revision=<r> target=<t>
    class=supported|refused`.
  
  The Windows backend (T013) calls it under `GTASAMF_EMBEDDED`.
- [X] T023 [P] [US1] Create `core/platform/posix/log_sink_posix.{h,cpp}`: open `info.log_path_utf8`
  with `fopen(path, "ab")`; `write` formats with `gtasamf::format_log_line` (CRLF) and does one
  `fwrite` plus `fflush` per line; local time comes from `clock_gettime(CLOCK_REALTIME)` plus
  `localtime_r`; a NULL path means a disabled sink.
- [X] T024 [P] [US1] Create `core/platform/posix/core_entry_posix.cpp`:
  - `PosixServices` with `identify` = `identify_declared` (T022);
  - `guarded_call` = C++ `try { … } catch (const std::exception&) … catch (...)` only, with no
    signal handlers (research R10);
  - the `gtasamf_core_api` table and `extern "C" gtasamf_core_query`, with the same contents as
    Windows.
- [X] T025 [P] [US1] Create `loader/embed/embed_posix.cpp` (C++98):
  - `embed_log_path(const char* user_dir, char* out, cap)`: `<user_dir>/gtasamf/logs/session.log`,
    making the directories with `mkdir(…, 0755)`, rotating with `gtasamf_rotation_plan` plus
    `rename`/`remove`. It returns false (logging disabled) if `user_dir` is NULL or empty, or if
    the folder can't be made or written.
  - `embed_log_open/write/close`: stdio append, using `gtasamf_format_log_line` with the
    `[loader]` component.
  - `embed_take_duplicate_guard()`: returns true (no-op on POSIX).
  - `embed_exe_path(char*, cap)`: `readlink("/proc/self/exe")` on Linux, `_NSGetExecutablePath`
    on macOS.
- [X] T026 [P] [US1] Create `loader/embed/embed_win32.cpp` (C++98, kernel32 only). It implements
  the same functions over `loader/win32/` (T015): the log path from `win32_session_log_path`,
  with `user_dir` ignored; UTF-16 for `log_path` plus a UTF-8 copy for `log_path_utf8` via
  `WideCharToMultiByte`; and `embed_take_duplicate_guard` = `win32_take_session_mutex`.
- [X] T027 [US1] Create `loader/embed/embed.cpp` (C++98), implementing
  [embed-api](./contracts/embed-api.md) and data-model "EmbedSession":
  1. A static state of `Idle`, `Running(result)` or `Stopped`. A repeat `start` returns the first
     result and logs nothing.
  2. Validate `host` (`struct_size` ≥ the v1 size): NULL → treat as an empty identity, so the
     core refuses.
  3. Duplicate guard: if the mutex is already held, open the session log for append without
     rotating it (the running session owns rotation, as in 001), write `DUPLICATE:
     entrypoint=embedded action="another gtasamf session runs in this process"`, close it, and
     return REFUSED (1) without querying the core. The state becomes `Stopped`, and
     `gtasamf_embed_stop` does nothing.
  4. Choose the log path and open the log.
  5. `SESSION_START: loader=<ver> abi=1.1 entrypoint=embedded target=<GTASAMF_EMBED_TARGET>
     exe=<path> pid=<pid>`.
  6. Flush the pending duplicate notes (US3).
  7. `api = gtasamf_core_query(1, 1)`. Check its size and run `gtasamf_abi_check`, then log
     `HANDSHAKE`. On a failed check, log it and return FAILED without calling `start`.
  8. Build `gtasamf_host_identity` (target = `GTASAMF_EMBED_TARGET`; revision forced to `""`
     when `GTASAMF_TEST_EMPTY_REVISION`) and `gtasamf_loader_info` v1.1
     (`entrypoint=EMBEDDED`).
  9. `rc = api->start(&info)`, then log `STARTUP_RESULT: code=<rc> (<name>)`.
  10. `atexit(gtasamf_embed_stop)` once.
  11. Return `rc`.
  
  `gtasamf_embed_stop` calls `api->stop()` once if start reached the core, then closes the log.
  Make T019 and T020 pass on the `embed-linux-x86_64` preset.
- [X] T028 [US1] Wire `tests/embed` and `core/platform/posix` into the root `CMakeLists.txt`
  under `GTASAMF_BUILD_EMBED`, and run the `embed-linux-x86_64`, `embed-linux-i386`,
  `embed-windows-x86` and `embed-windows-x64` presets with `ctest` (the harness under wine for
  Windows). Fix any target-specific build errors.
- [X] T029 [US1] Extend `cmake/CheckNoGameWrites.cmake` to scan `loader/embed/`,
  `core/platform/posix/` and `core/common/`. Add `mprotect` and `process_vm_writev` for POSIX
  sources, and fail if `exe_fingerprint` or `sha256` appears in the `gtasamf_embed` source list
  (research R5). Extend `cmake/CheckLoaderSize.cmake` with a second limit: `loader/embed/` ≤ 500
  lines (SC-006).
- [X] T030 [US1] In the sa_modern checkout (`../gtasa-pc-matching`), create branch `gtasamf-embed`
  from its `main`, add the submodule `thirdparty/gtasamf` pointing at this repository's
  `002-sa-modern-embed` head, and edit `port/linux/CMakeLists.txt`:
  - `set(GTASAMF_EMBED_ONLY ON CACHE BOOL "" FORCE)`;
  - `add_subdirectory(${CMAKE_SOURCE_DIR}/../../thirdparty/gtasamf gtasamf)`;
  - `target_link_libraries(gta_sa PRIVATE gtasamf_embed)`;
  - `GTASA_VERSION` (`git describe --tags --always`) and `GTASA_REVISION` (`git rev-parse
    --short=12 HEAD`) as compile definitions on the unit calling the embed API;
  - a configure message naming the gtasamf revision.
- [X] T031 [US1] In `../gtasa-pc-matching/port/linux/platform/osw_linux.cpp` `main`, include
  `gtasamf/embed.h`, and call `gtasamf_embed_start(&host)` right after `PortSelectDataDirectory`
  succeeds, with `host = {sizeof host, "sa_modern", GTASA_VERSION, GTASA_REVISION,
  PortUserDirectory()}`. Call `gtasamf_embed_stop()` right after the final
  `RsEventHandler(rsTERMINATE, NULL)` (line ~2159). Build sa_modern Linux x86-64 and i386 in its
  nix shell.
- [X] T032 [US1] In `../gtasa-pc-matching/src/Game/win/osw.cpp` `WinMain`, call
  `gtasamf_embed_start` right after the `isAlreadyRunning()` early return, with `user_dir =
  NULL`, and call `gtasamf_embed_stop()` after the final `RsEventHandler(rsTERMINATE, NULL)`.
  Make `../gtasa-pc-matching/tools/windows.py` configure and build `thirdparty/gtasamf` with
  `cmake -G Ninja -DGTASAMF_EMBED_ONLY=ON -DCMAKE_BUILD_TYPE=Release` in the vcvars environment
  for `--arch`, and add `gtasamf_embed.lib` plus `include/` to its link and compile lines. Pass
  version and revision as `/D` definitions.
- [X] T033 [US1] Run quickstart E1, E2 and E7 on sa_modern Linux x86-64 and i386 (natively). For
  E7's time-to-menu half (SC-002), build the same sa_modern revision without the gtasamf commit
  (T030–T031 reverted locally), take the median of 5 launches each, and check that the difference
  is no more than the framework's own `SESSION_START` → `STARTUP_RESULT` span plus the
  run-to-run spread. Record the logs and timings for `docs/verification/sa-modern-embed.md`
  (T046).
  - *Done with one deviation:* the time-to-menu half of E7 (SC-002) was not measured precisely (the
    scripted runs sample the screen every 3 s). The framework's own span was under 1 ms in all 20
    sessions; see `docs/verification/sa-modern-embed.md`.
- [ ] T050 [US1] Make sa_modern's Visual Studio solution build the framework too (FR-017: every
  build path includes it). In `../gtasa-pc-matching/ide/vs2025/`, add a utility project
  `gtasamf.vcxproj` whose pre-build step runs `cmake -S ../../thirdparty/gtasamf -B
  $(IntDir)gtasamf -G Ninja -DGTASAMF_EMBED_ONLY=ON
  -DCMAKE_BUILD_TYPE=$(Configuration)-mapped` and `cmake --build` in the IDE's developer
  environment. Make `gtasa.vcxproj` depend on it, add `thirdparty/gtasamf/include` to
  AdditionalIncludeDirectories and `gtasamf_embed.lib` to AdditionalDependencies (Win32 and x64),
  and pass version and revision as definitions. Check that `ide/README.md`'s Normal Win32 and
  x64 configurations still build, and that `tools/project.py`, which reads these vcxproj files,
  ignores or handles the utility project.
  - *Implemented differently, not yet built:* instead of a utility project, `ide/vs2025/gtasamf.targets`
    (imported by `gtasa.vcxproj`, like `windows-libs.targets`) builds `gtasamf_embed` with CMake through
    vcvarsall before `ClCompile` and adds the include, the library and `osw.cpp`'s definitions.
    `tools/project.py` doesn't read imports, so `windows.py` is unaffected. It needs a Windows machine with
    Visual Studio to check, so the box stays open.
- [X] T051 [US1] Run quickstart E1, E2 and E7 on sa_modern Windows x86 and x64, using the exes from
  sa_modern's CI run of the pushed branch (T053), under wine as in 001 (the short game path,
  quitting through the menu). Record them as in T033.
- [X] T054 [P] [US1] Add a host test (`tests/host/test_core_start.cpp`) and a guard for FR-009:
  - Test: `core_start` compiled without `GTASAMF_EMBEDDED` (the DLL configuration, via the fake
    `PlatformServices`), given a v1.1 info with `entrypoint=EMBEDDED` and a filled `host`,
    calls the fingerprint identification and never `identify_declared`. The fake records which
    one ran.
  - Guard: extend `cmake/CheckNoGameWrites.cmake` to fail if `declared_build.cpp` or
    `identify_declared` is reachable from the `gtasamf-core` DLL's source list, by checking that
    `identify_declared` is defined only under `#if GTASAMF_EMBEDDED`.

**Checkpoint**: US1 delivers the framework in sa_modern on Linux, with every target building and
passing the harness.

---

## Phase 4: User Story 2 - sa_modern plays normally when the framework fails (Priority: P2)

**Goal**: A refusal or a fault during the core's start leaves sa_modern playable, and the log
says why.

**Independent Test**: The harness's `refused` and `fault` cases pass on every target. Quickstart
E3, E4 and E6 pass on sa_modern.

### Tests for User Story 2 (write first, must fail)

- [X] T034 [P] [US2] Add these harness cases to `tests/embed/harness.cpp` and
  `tests/embed/CMakeLists.txt`:
  - `refused_identity`: empty revision, so start returns 1, `STARTUP_OUTCOME: refused
    reason="incomplete identity: missing revision"`, and stop logs `SHUTDOWN: state=refused`.
  - `unknown_product`: product `"other"`, so it returns 1 with `unknown product 'other'`.
  - `no_user_dir` (POSIX only): `user_dir=NULL`, so it returns 0, no log file exists anywhere
    under the temp dir, and the process continues.
  - `fault`: built as a second harness executable `gtasamf_embed_harness_fault`, linking a
    `gtasamf_embed_fault` library variant compiled with `GTASAMF_TEST_FAULT_ON_START=throw`. It
    returns 2, the log has `STARTUP_OUTCOME: failed reason="internal fault (exception: …)"`, and
    the harness then prints `alive` and exits 0.
  - On Windows, an extra `fault_seh` variant (`=seh`) expects `internal fault (seh 0xc0000005)`.

### Implementation for User Story 2

- [X] T035 [US2] Implement the test fault hooks in `core/common/core_start.cpp`, at the start of
  identification:
  - `GTASAMF_TEST_FAULT_ON_START == throw` → `throw std::runtime_error("test fault")`;
  - `== seh` (Windows only) → write through a null `volatile int*`.
  
  Add the `gtasamf_embed_fault` and `gtasamf_embed_fault_seh` variants to `core/CMakeLists.txt`
  (the same sources plus the definition), built only when `GTASAMF_BUILD_EMBED` and tests are
  on.
- [X] T036 [US2] Make sure every glue path returns without throwing or aborting, and logs per
  [log-format-delta](./contracts/log-format-delta.md):
  - NULL `host`;
  - a NULL or empty `user_dir` on POSIX (no log);
  - an unwritable log folder (no log);
  - a failed handshake (logged, start not called, FAILED).
  
  Fix `loader/embed/embed.cpp` and `embed_posix.cpp` until T034 passes on all local embed presets.
- [X] T037 [US2] Run quickstart E3, E4 and E6 on sa_modern Linux x86-64: build it with
  `-DGTASAMF_TEST_EMPTY_REVISION=ON` and then with `-DGTASAMF_TEST_FAULT_ON_START=throw`, and use a
  read-only `<user_dir>/gtasamf`. Confirm that each reaches the main menu, and record the results.
- [ ] T052 [US2] Repeat E3, E4 (with both `=throw` and `=seh`) and E6 (the `%LOCALAPPDATA%`
  fallback) on sa_modern Windows x86 and x64 under wine, using test builds from sa_modern's CI
  run of the branch with the gtasamf options set (T053). Record the results.
  - *Not done in game:* sa_modern's Windows build has no switch to pass gtasamf's test options to its
    CMake step. The same paths run on both Windows targets in the harness (MSVC CI and wine):
    `refused_identity`, `fault`, `fault_seh`. E6 was run (see T051's record).

**Checkpoint**: US1 and US2 both work. No refusal or failure of the framework stops sa_modern.

---

## Phase 5: User Story 3 - The framework isn't started twice on Windows (Priority: P3)

**Goal**: With the embedded core and an ASI `gtasamf.asi` in one Windows process, one session runs
and `DUPLICATE` is logged, whichever loads first.

**Independent Test**: The harness's `duplicate_before` and `duplicate_after` cases pass on
`windows-x86`/`windows-x64`. Quickstart E5 passes on sa_modern Windows under wine.

### Tests for User Story 3 (write first, must fail)

- [X] T038 [P] [US3] Add Windows-only harness cases, using a tiny test DLL
  `tests/embed/note_dll.cpp` whose `DllMain` does exactly what the 1.1 ASI loader does
  (`GetProcAddress(GetModuleHandleW(NULL), "gtasamf_embed_note_entrypoint")` then call it with
  `"asi"` and its path):
  - `duplicate_before`: `LoadLibrary` the DLL, then `gtasamf_embed_start`. The log has one
    `SESSION_START`, and `DUPLICATE: entrypoint=asi path=<dll> action="ignored: the game embeds
    gtasamf"` right after it, then `ready`.
  - `duplicate_after`: start, then `LoadLibrary`. `DUPLICATE` appears after `STARTUP_RESULT` in
    the same file.
  - `mutex_held`: create `Local\gtasamf.loader.<pid>` first, then start returns 1 and logs
    `DUPLICATE: entrypoint=embedded …`.
  
  Also make the harness executable export the symbol (it links the glue object).

### Implementation for User Story 3

- [X] T039 [US3] In `loader/embed/embed_win32.cpp`, implement `extern "C" __declspec(dllexport)
  void __cdecl gtasamf_embed_note_entrypoint(const char* kind, const char* path)`:
  - while `Running`, log the `DUPLICATE` line at once;
  - before start, append to the pending list (max 4; when full, increment a dropped counter
    logged as `DUPLICATE: … dropped=<n>`).
  
  It does kernel32 work only, with no allocation, so it is safe under the loader lock. Reference
  it from `gtasamf_embed_start` so the linker keeps the object, and add
  `/INCLUDE:gtasamf_embed_note_entrypoint` (`_`-prefixed on x86) to `gtasamf_embed`'s INTERFACE
  link options for MSVC/lld-link.
- [X] T040 [US3] In `loader/pc/loader.cpp` `DllMain` (`DLL_PROCESS_ATTACH`), as the first action,
  look up `gtasamf_embed_note_entrypoint` in `GetModuleHandleW(NULL)`. If it's found, call it with
  `"asi"` and the loader's own UTF-8 path, and return TRUE without taking the mutex, opening the
  log or loading the core (research R8). Bump the loader version. Rebuild `loader-vc7`; check
  `CheckLoaderSize` (≤ 500) and `loader-check`.
- [X] T041 [US3] Run the T038 cases on the `embed-windows-x86`/`x64` presets under wine, and fix
  them until they pass.
- [X] T042 [US3] Run quickstart E5 on sa_modern Windows x86, using the exe built by sa_modern's
  CI run of the pushed `gtasamf-embed` branch (T053), under wine with Ultimate ASI Loader v10.0.3 plus the 1.1 `gtasamf.asi` and
  `gtasamf-core.dll`. Run once with the dinput8 proxy (the ASI loads after `WinMain`'s start)
  and once with a `winmm.dll` proxy (it loads before). Record both.

**Checkpoint**: all three stories work.

---

## Phase 6: Polish & Cross-Cutting Concerns

- [X] T043 Add CI jobs to `.github/workflows/ci.yml` (research R12), each configuring with
  `GTASAMF_BUILD_EMBED=ON` and host tests, then building and running `ctest`:
  - `embed-linux` (ubuntu-24.04: x86_64 and i386 with `gcc-multilib g++-multilib clang`);
  - `embed-linux-arm` (ubuntu-24.04-arm);
  - `embed-macos` (macos-14: `CMAKE_OSX_ARCHITECTURES=arm64`, then `x86_64` run under Rosetta);
  - `embed-windows` (windows-2022: `ilammy/msvc-dev-cmd` for x86 and x64, Ninja, MSVC; also
    builds `gtasamf-core.dll` for x86).
  
  Extend the existing `loader-vc7` job to compile-check `loader/embed/embed.cpp`,
  `loader/embed/embed_win32.cpp` and `loader/win32/*.cpp` with cl 13.00.
- [X] T044 [P] Write `docs/embedding.md`:
  - what a host links (`gtasamf_embed`, `GTASAMF_EMBED_ONLY`);
  - the embed API ([contract](./contracts/embed-api.md));
  - where to call start and stop (sa_modern's points as the worked example);
  - log locations per target;
  - the Windows ASI marker;
  - the minimum compilers (MSVC 19.29, clang 14, Apple clang 14);
  - what the embedded core never does (addresses, hooks).
  
  Link it from `README.md`.
- [X] T045 [P] Update `docs/support-matrix.md`: add a product column, keep the retail row, and add
  one sa_modern row per target. Mark a target `supported (verified <date>, <how>)` only after it
  passes E1–E7, and `built, not verified` otherwise (FR-019).
- [X] T046 [P] Create `docs/verification/sa-modern-embed.md`, modelled on
  `docs/verification/pc-bootstrap.md`: the procedure link (quickstart E1–E8), a results table per
  target, the run details from T033, T037 and T042, and a harness-in-CI table.
- [X] T047 Run quickstart E8 (001's V1–V10 on retail PC under wine, with this branch's
  `gtasamf.asi` and `gtasamf-core.dll`), and record the results in
  `docs/verification/pc-bootstrap.md` (FR-018, SC-005).
  - *Done, V10 not repeated:* its memory-dump tool was a scratch program that no longer exists; see the
    2026-12-14 row of `docs/verification/pc-bootstrap.md`.
- [X] T048 [P] Update `specs/001-pc-bootstrap/contracts/loader-core-abi.md` with a pointer to the
  1.1 delta, and update `README.md`'s layout and build sections (the new presets and
  directories).
- [X] T053 Ask the user to approve committing and pushing sa_modern's `gtasamf-embed` branch
  (T030–T032, T050), with the submodule at this branch's current head. Then get sa_modern's
  Windows CI to build it (a push-triggered or `workflow_dispatch` run of its build workflow, or a
  draft PR if the user prefers) and download the x86 and x64 exes for T051, T052 and T042. This
  must be done before T051. It is listed here because it is outward-facing.
- [X] T049 After this repository's branch is merged (or tagged), move sa_modern's submodule to
  that revision, record the size of the sa_modern change (files and lines, for SC-006) in the
  verification doc, and commit on `gtasamf-embed`. Open or update the sa_modern PR only when the
  user asks (git rule: commit and push only on request).

---

## Dependencies & Execution Order

### Phase dependencies

- **Setup**: T001 first (rename), then T002–T005.
- **Foundational**: T006 and T007 first.
  - T009 and T010 come before T008 runs green.
  - T011 comes before T012, and T012 before T013 and T014.
  - T015 comes before T016, then T017.
  - Phase 2 blocks every story.
- **US1**:
  - Tests: T018–T020.
  - Core side: T021 comes before T022, and T022 before T024. T023 can run with them.
  - Glue: T025 and T026 come before T027, then T028 and T029.
  - sa_modern: T030 comes before T031, T032 and T050. Then T033 (Linux). Then T053 (push,
    with approval), and after it T051 (Windows).
  - T054 needs T012 and T022.
- **US2**: needs US1's glue (T027) and core (T022/T024). T052 also needs T053.
- **US3**: needs T027 and T015. It is independent of US2. T042 also needs T053.
- **Polish**: T043 needs every preset green. T047 needs T016 and T040. T049 comes last.
- **Out-of-order IDs**: T050, T051 and T054 belong to US1, T052 to US2, and T053 to
  Polish. They were added after analysis. Their position in the list and the notes above set
  their order, not their numbers.

### User story dependencies

- US1 has no story dependency.
- US2 and US3 build on US1's glue but not on each other, so they can proceed in parallel after
  T028.

## Parallel Opportunities

- Phase 2: T007, T009, T010, T011 and T015 touch different files.
- US1: T018 and T019 (tests); T021, T023, T025 and T026 (different files); and T030–T032 in the
  sa_modern repo, while T028 runs here.
- Polish: T044, T045, T046 and T048.

### Parallel example: User Story 1

```text
Together: T021 core/common/declared_build.*   T023 core/platform/posix/log_sink_posix.*
          T025 loader/embed/embed_posix.cpp    T026 loader/embed/embed_win32.cpp
Then:     T027 loader/embed/embed.cpp → T028 all presets
```

## Implementation Strategy

### MVP first (US1 only)

1. Phase 1, then Phase 2: the retail path is unchanged under ABI 1.1 (checkpoint).
2. US1 on Linux x86-64 first (the fastest loop: native build, harness, and sa_modern native).
   Then i386, then the Windows presets under wine.
3. **Stop and validate**: E1, E2 and E7 on sa_modern Linux. This is the MVP.

### Incremental delivery

- US2 (the failure paths): harness first, then E3, E4 and E6.
- US3 (Windows mixed installs): harness first, then E5 under wine.
- Polish: CI on all seven targets, docs, the retail regression (E8), and the sa_modern branch.
