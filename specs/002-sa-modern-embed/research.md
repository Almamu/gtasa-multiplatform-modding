# Research: Core Embedded in sa_modern

Decisions behind [plan.md](./plan.md). Facts about sa_modern were read from its tree at
`458ff002d` (the local checkout at `../gtasa-pc-matching`, whose `origin` is
`github.com/Almamu/sa_modern`).

## R1. How sa_modern consumes the framework

**Decision**: sa_modern adds this repository as a git submodule (`thirdparty/gtasamf`), pinned to
a recorded revision. This project provides one CMake target, `gtasamf_embed`: a static library
holding the embed glue, the core's common code and the platform backend for the target being
built. `GTASAMF_EMBED_ONLY=ON` configures only that target, with no tests and no PC loader.

- **Linux and macOS**: sa_modern's port uses CMake (`port/linux/CMakeLists.txt`). It calls
  `add_subdirectory(thirdparty/gtasamf)` with `GTASAMF_EMBED_ONLY=ON` and links `gtasamf_embed`
  into `gta_sa`.
- **Windows**: `tools/windows.py` builds each vcxproj unit with `cl` directly, inside vcvarsall's
  environment, so the same `cl` is on the PATH. windows.py configures and builds `gtasamf_embed`
  with CMake and Ninja (both ship with Visual Studio's C++ workload), then adds
  `gtasamf_embed.lib` to its link line. The IDE solution (`ide/vs2025`) gets a CMake-built
  library the same way.

**Rationale**:
- A submodule records the exact core revision (FR-016) and keeps one source (Principle II).
- A single CMake target is the only build interface this project has to keep stable.
- The core keeps its own flags. The Linux port compiles the game as `gnu++98` with
  `-fno-exceptions -fno-rtti`, and the core needs C++20 with exceptions. A separate target can
  have both.

**Alternatives considered**:
- Copying the core's sources into sa_modern: that's a fork (Principle II).
- A list of sources for sa_modern to compile with its own flags: the game's flags (C++98, no
  exceptions) break the core.
- A prebuilt library per target: it ties sa_modern to this project's release schedule and to its
  toolchains' runtimes.

## R2. Boundary v1.1: what changes between entrypoint and core

**Decision**: ABI 1.1 is a minor, append-only change. `gtasamf_loader_info` gains three fields
after `log_path`:
- `entrypoint` (u32): `GTASAMF_ENTRYPOINT_ASI` 0, `GTASAMF_ENTRYPOINT_EMBEDDED` 1;
- `host` (`const gtasamf_host_identity*`): NULL for the ASI loader;
- `log_path_utf8` (`const char*`): the session log path as UTF-8, used where paths aren't UTF-16
  (Linux and macOS). The Windows embed glue also sets `log_path` (UTF-16), as the ASI loader
  does.

`gtasamf_core_api` is unchanged. The compatibility rule is unchanged: majors must be equal, and
the core's minor must be at least the loader's.

- A 1.0 ASI loader passes a v1.0-sized struct, and the core treats it as ASI.
- A 1.1 loader with a 1.0 core is refused as `core-outdated`, as before.

**Rationale**: Principle V and the 001 contract allow appending fields behind `struct_size`.
Nothing that 001 shipped changes meaning.

**Alternatives considered**:
- A second exported query for embedding hosts: it duplicates the handshake and the version rule.
- UTF-16 paths on POSIX: they would mean conversion code in C++98 glue for no benefit.

## R3. FR-009: only the embedded glue can declare an identity

**Decision**: Which entrypoint is trusted is decided at compile time, not at run time.
- **`gtasamf-core.dll`**, the ASI variant, is compiled without `GTASAMF_EMBEDDED`. Its start
  sequence never reads `host`, and always fingerprints the executable by hash.
- **`gtasamf_embed`** is compiled with `GTASAMF_EMBEDDED`. It never hashes the executable, and it
  refuses a start that has no `host`, or whose `entrypoint` isn't `EMBEDDED`.

**Rationale**: No ASI or other DLL can reach a code path that accepts a declaration, whatever it
puts in the struct. The embedded core is only ever reachable from code linked into the game.

**Alternatives considered**: One core that branches on the `entrypoint` field at run time. Any
loader could then claim to be embedded.

## R4. The declared identity and its classification

**Decision**:
- **What the host passes**: `gtasamf_host_identity` is `{struct_size, product, version,
  revision}`, all UTF-8. The target isn't taken from the host: the glue fills
  `gtasamf_host_identity.target` from its own compile-time macros, because the glue is compiled
  by the host's compiler as part of the host's build. sa_modern passes its version from its
  release tag (`git describe`) and its revision from the commit hash, as compile definitions in
  its build.
- **Classification** is a pure function in `core/common/declared_build.*`:
  - Known products: a table, with `sa_modern` as its only entry.
  - **supported**: a known product, with non-empty version and revision, and a declared target
    equal to the target the core was compiled for.
  - **refused**: anything else, with a reason naming the first failing rule:
    - `unknown product '<p>'`;
    - `incomplete identity: missing <field>`;
    - `target mismatch: declared <a>, core built for <b>`.
- **Target names**, derived from the compiler's macros in `core/common/target.h` and
  `loader/embed/embed_target.h`: `windows-x86`, `windows-x64`, `linux-i386`, `linux-x86_64`,
  `linux-aarch64`, `macos-arm64`, `macos-x86_64`. The ASI path keeps logging `pc-win32-x86`
  (001's platform name).

**Rationale**:
- Every sa_modern commit changes the executable, so a hash catalog can't work (spec Assumptions).
- The target check catches a core library built with the wrong flags for the host (for example,
  a macOS slice mix-up). It never fires in a correct build.

**Alternatives considered**: Hashing sa_modern's executable as an extra check. Every build would
be "unknown" unless it was catalogued.

## R5. No addresses, no hooks in the embedded core

**Decision**:
- `gtasamf_embed` contains no fingerprint code, no address-file code and no patching code.
  `CheckNoGameWrites` also scans the embed sources and the POSIX backend.
- POSIX's banned list adds `mprotect` and `process_vm_writev`; Windows keeps 001's list.
- Game→core calls beyond start and stop are left to later features: each will add an exported
  entry for sa_modern to call.

**Rationale**: Spec FR-008 and its clarification: in sa_modern, the game calls the core.

## R6. Where sa_modern starts and stops the core

Read from `src/Game/win/osw.cpp` (`WinMain`) and `port/linux/platform/osw_linux.cpp` (`main`,
which is also macOS's entry point).

**Decision**:
- **Windows `WinMain`**: start right after the `isAlreadyRunning()` check, and before
  `RsEventHandler(rsINITIALIZE)`. A second game instance that is about to quit must not rotate
  the running instance's log.
- **Linux and macOS `main`**: start after the early-out modes (`GTASA_PORT_RENDER_CHECK`,
  `--diagnose`) and after `PortSelectDataDirectory`, and before `PortWindowInitialise` and
  `RsEventHandler(rsINITIALIZE)`. The early-out modes aren't game sessions.
- **Stop**: `gtasamf_embed_stop()` right after the final `RsEventHandler(rsTERMINATE)` at the end
  of each entry function. The glue also registers `atexit(gtasamf_embed_stop)` on start, which
  covers the early `return`s (for example, a renderer that failed to start). Stop is idempotent;
  001's `shutdown_once` already is.
- **Game initialisation**: on both entry points, the game's own initialisation (`rsINITIALIZE`,
  RenderWare) hasn't run at the start point. This matches the ASI loader's point (FR-003).

**Rationale**:
- These are the earliest points where sa_modern knows it's going to run as a game.
- The game is single-threaded at that point, and nothing runs under the loader lock (unlike
  001's R4), so the start sequence's constraints are looser than on retail.

**Alternatives considered**:
- A static constructor in the glue: its order relative to the game's own constructors is
  undefined, and it would run for `--diagnose` too.

## R7. The embed glue (the host-facing API) and the loader baseline

**Decision**:
- **Header**: `include/gtasamf/embed.h`, C89-compatible.
- **Implementation**: `loader/embed/`, in C++98 within the loader baseline, with no exceptions and
  no RTTI. It compiles under the Linux port's `gnu++98 -fno-exceptions`, MSVC, and cl 13.00 for
  the Windows part, as a dialect check.
- **API**:
  - `gtasamf_embed_start(const gtasamf_embed_host*)` returns the start code.
    `gtasamf_embed_host` is `{struct_size, product, version, revision, user_dir}`.
  - `gtasamf_embed_stop(void)`.
- **What the glue does**, mirroring 001's loader:
  1. Duplicate check (Windows only, R8).
  2. Choose the log path and rotate it (R9).
  3. `SESSION_START entrypoint=embedded`.
  4. Call `gtasamf_core_query`, which is linked directly, so `CORE_NOT_FOUND` and
     `CORE_LOAD_FAILED` can't happen.
  5. ABI check with `loader/common/abi_compat`, then `HANDSHAKE`.
  6. `start` with info v1.1, then `STARTUP_RESULT`.
  7. Register `atexit`.
- **Sharing with the ASI loader**: the glue reuses `loader/common` (`log_line`, `abi_compat`,
  `log_rotation`). The Win32 pieces that both entrypoints need (UTF-16 log append, path helpers,
  the duplicate mutex) move from `loader/pc/` to `loader/win32/`. POSIX file work uses C stdio,
  `mkdir` and `rename`.
- **Size**: the glue is held to the same 500-line limit as the ASI loader (SC-006), counting
  `loader/embed/` only.

**Rationale**:
- The glue is entrypoint code, so the loader baseline applies.
- Sharing `loader/common` keeps the log lines byte-identical between the two entrypoints.

## R8. The ASI loader in an sa_modern Windows process (FR-012)

sa_modern's exe delay-loads `dinput8.dll` and `d3d9.dll`, and imports `winmm.dll` and others
directly. Depending on which proxy DLL an ASI loader uses, `gtasamf.asi` can load before or after
`WinMain` runs. The design must not depend on the order.

**Decision**:
- **The host's marker**: on Windows, the embed glue exports a function from the game executable,
  `gtasamf_embed_note_entrypoint(const char* kind, const char* path)` (`__declspec(dllexport)` in
  the glue's object, which the link pulls in through `gtasamf_embed_start`).
- **The ASI loader (1.1)** calls `GetProcAddress(GetModuleHandleW(NULL),
  "gtasamf_embed_note_entrypoint")` first in `DllMain`, before taking the duplicate mutex. If the
  function exists, the loader calls it with `"asi"` and its own path, and returns. It doesn't load
  the core, doesn't take the mutex and doesn't touch the log.
- **The glue** records the note:
  - if a session is running, it logs `DUPLICATE: entrypoint=asi path=… action="ignored: the game
    embeds gtasamf"` at once;
  - before the session starts, it keeps the note and logs it right after `SESSION_START`.
- **The mutex**: the glue still takes 001's `Local\gtasamf.loader.<pid>` mutex. A pre-1.1 ASI
  loader therefore yields if it runs second.
- **Retail is unchanged**: retail exes have no such export, so the ASI loader's path on retail is
  identical to 001 (FR-018).

**Rationale**:
- The embedded framework always wins, whatever the load order. If the ASI loader won, its core
  would refuse sa_modern as an unknown hash and leave the player without the framework.
- Exactly one session runs, and the duplicate is always recorded inside that session's log.

**Alternatives considered**:
- Order-based first-wins: wrong when the ASI loader runs first.
- The embedded glue refusing to start when the mutex is held: the same problem.

**Limitation**: 001's loader (1.0) running first in sa_modern still wins the mutex and refuses the
build, which leaves the embedded core silent apart from its `DUPLICATE` line. The fix is to
update `gtasamf.asi`. The 001 loader was never released, so this is documented and not handled.

## R9. Log location per target

**Decision**:
- **Windows (embedded)**: 001's rules:
  - `<exe dir>\gtasamf\logs`, falling back to `%LOCALAPPDATA%\gtasamf\logs`;
  - UTF-16 paths through `loader/win32`;
  - `user_dir` is ignored, and may be NULL.
- **Linux and macOS**:
  - `<user_dir>/gtasamf/logs`, where `user_dir` is sa_modern's `PortUserDirectory()`:
    `$GTASA_USER_DIR`, else `$XDG_DATA_HOME/gtasa-pc` or `~/.local/share/gtasa-pc`, or
    `~/Library/Application Support/gtasa-pc` on macOS. That folder already exists and is writable,
    or sa_modern has already warned about it.
  - If `<user_dir>/gtasamf/logs` can't be made or written, logging is disabled (`log_path_utf8`
    is NULL), as when 001 finds neither location writable. There's no second fallback:
    `user_dir` already is the per-user location.
- **Format**: line endings stay CRLF on every target, so tools and tests parse one format
  (`contracts/log-format.md`).

**Rationale**: The executable's folder on Linux and macOS is often read-only or inside an `.app`
bundle (spec edge case). The user folder is where sa_modern keeps everything else of the
player's.

## R10. Fault containment per platform

**Decision**:
- **Windows** (both variants): 001's guard, C++ `try/catch` inside SEH `__try/__except`. It works
  on x86 and x64 under MSVC and clang-cl.
- **Linux and macOS**: C++ `try/catch` at the boundary only. No signal handlers are installed:
  sa_modern installs its own `SIGSEGV`/`SIGBUS`/`SIGFPE`/`SIGABRT` crash handler at the top of
  `main` (sigaltstack and `SA_RESETHAND`), and a second handler would fight it. A hardware fault
  in the core's start reaches sa_modern's crash handler, as any game bug would.
- **The guard** sits behind one backend function, `guarded_call`, so `core_start` is shared.
- **Testing the fault path**: the test fault (User Story 2, scenario 2) is a build option,
  `GTASAMF_TEST_FAULT_ON_START`. It throws a C++ exception on every target, and on Windows can
  instead raise an access violation (`=seh`).

**Rationale**: Principle IV requires containment where it can be done safely. On POSIX,
recovering from a signal in arbitrary code isn't safe, and the game already owns those signals.

**Alternatives considered**: `sigsetjmp` around start. It conflicts with the game's handler, and
leaves undefined state after the jump.

## R11. Restructuring the core for several backends

**Decision**:
- **Shared start logic**: the start, stop and logging sequence leaves `core/platform/pc/core_entry.cpp`
  for `core/common/core_start.{h,cpp}`. It is written against a small `PlatformServices`
  interface:
  - a log sink (open, write, close);
  - a game identification step: the exe fingerprint (ASI) or the declared identity (embedded);
  - `guarded_call`.
- **Backends**:
  - `core/platform/windows/` (renamed from `pc/`, since it now also builds x64): the Win32 log
    sink, the SEH guard, the exe fingerprint (ASI variant only), and `dllmain.cpp` (DLL variant
    only).
  - `core/platform/posix/`: a stdio log sink with UTF-8 paths and an exception-only guard.
- **Variants**:
  - `gtasamf-core.dll`: ASI, Windows x86 only, because the retail game exists only for x86.
  - `gtasamf_embed`: every target.
- **Logging**: 001's log events and texts stay as they are for the ASI path. `SESSION_START`
  gains `entrypoint=asi`, an additive field the log contract allows.

**Rationale**: Principle II (one core codebase, platform differences only in backends) and
Principle III (isolation).

## R12. Toolchains and CI (FR-015, FR-020, SC-007)

**Decision**: CI jobs, added to `.github/workflows/ci.yml`:

| Job | Runner | Builds | Runs |
|-----|--------|--------|------|
| `host` (existing) | ubuntu-24.04 | host tests, loader-check | tests |
| `loader-vc7` (existing) | ubuntu-24.04 | `gtasamf.asi` with cl 13.00, plus a cl 13.00 compile of `loader/embed` + `loader/win32` | — |
| `embed-linux` | ubuntu-24.04 | `gtasamf_embed` and the embed harness for `linux-x86_64` and `linux-i386` (clang, `-m32` multilib) | harness, host tests |
| `embed-linux-arm` | ubuntu-24.04-arm | `linux-aarch64` | harness, host tests |
| `embed-macos` | macos-14 | `macos-arm64` and `macos-x86_64` (`CMAKE_OSX_ARCHITECTURES`) | harness (arm64; x86_64 under Rosetta), host tests |
| `embed-windows` | windows-2022 | MSVC (sa_modern's compiler) `windows-x86` and `windows-x64`: `gtasamf_embed`, harness, `gtasamf-core.dll` | harness, host tests |

Settings for the core in its builds for sa_modern:
- C++20;
- `CMAKE_POSITION_INDEPENDENT_CODE ON`, because sa_modern's Linux build is PIE;
- MSVC: `/MT` (`CMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded`) and `/EHsc`, matching windows.py;
- on Linux, the same clang and libstdc++ as sa_modern;
- macOS's deployment target is inherited from sa_modern through `add_subdirectory`.

The local clang-cl and xwin toolchain gains an x64 file (`clang-cl-x86_64-windows.cmake`). xwin
already ships both architectures' libraries.

**Minimum compilers** (documented, not pinned): MSVC 19.29 (VS 2019 16.10) for `std::span` and
C++20; clang 14; Apple clang 14.

**Rationale**: SC-007 needs every target built before merge. Native runners avoid cross sysroots.
The Windows job uses MSVC itself, because it's sa_modern's compiler; this project's own
clang-cl build stays for the DLL.

## R13. Verification without the game in CI

**Decision**:
- **Embed harness** (`tests/embed/harness.cpp`): a small host program built against
  `gtasamf_embed` on every target. It calls `gtasamf_embed_start` with an sa_modern-like
  identity and a temporary user folder, calls `gtasamf_embed_stop`, and checks the session log:
  - the events, in order, and `ready`;
  - an incomplete identity gives `refused`;
  - the fault build gives `failed` with the process alive;
  - rotation works on the second run.
  
  On Windows it also loads a test DLL that calls the exported note, to cover `DUPLICATE`.
- **In game**: the manual procedure E1–E8 ([quickstart.md](./quickstart.md)) runs against
  sa_modern builds from its integration PR:
  - Linux i386 and x86-64: natively on the dev machine.
  - Windows x86 and x64: the exes built by sa_modern's CI on that PR, under wine as in 001.
  - Linux aarch64 and macOS: only when hardware is available. Otherwise they are listed as
    "built, not verified" in the support matrix (FR-019).

**Rationale**: Principle VI. The harness exercises the whole embedded path on every target, in
CI, without game files.
