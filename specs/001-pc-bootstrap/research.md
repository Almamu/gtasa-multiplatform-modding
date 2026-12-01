# Research: PC Bootstrap

**Feature**: `001-pc-bootstrap` | **Date**: 2026-12-01 | **Plan**: [plan.md](./plan.md)

Each entry gives the decision, why it was chosen, and the alternatives considered. Items marked
**(confirm)** are reasonable defaults that the maintainer may want to override before
`/speckit-tasks`.

## R1. Loader toolchain

- **Decision**: The loader (`gtasamf.asi`) is compiled with the real VS.NET 2002 toolchain, **cl
  13.00.9466 / LINK 7.00**, the same one [gtasa-pc-matching](https://github.com/Almamu/gtasa-pc-matching)
  uses.
  - The toolchain is laid out as gtasa-pc-matching's `deps/vc7/` (`BIN`, `INCLUDE`, `LIB`,
    `PLATFORMSDK/…`). It can come from that project's `gtasa-buildtools.zip`, from its
    `tools/fetch-deps.py`, or from the developer's own install. It is pointed to by
    `GTASAMF_VC7_ROOT` and never committed.
  - The CMake build drives it through `add_custom_command`. The commands run directly on Windows
    and under `wine` elsewhere; the CMake generator itself is not used to build the loader.
  - The loader links the **static CRT (`/MT`, LIBCMT)**, because `MSVCR70.DLL` is not present on
    modern Windows.
  - As an extra check that runs everywhere and needs no deps, the loader sources are also compiled
    with clang using `-std=c++98 -pedantic -Werror`. This does not replace the real build.
- **Rationale**: The constitution requires that loader code compile with the game-era toolchain,
  and the only proof of that is building it with that toolchain. Reusing gtasa-pc-matching's
  verified toolchain layout (pinned by sha256 there) avoids maintaining a second copy. That
  project already runs this compiler under wine on Linux/Nix every day. Current CMake releases
  can't target VS 7.0 as a generator, but they can run its tools as custom commands. The VC7
  `deps` layout ships no NMAKE, so an NMake makefile would not work either.
- **Alternatives considered**: (a) Only checking the C++98 dialect with a modern compiler: this
  misses VC7.0-specific gaps and doesn't meet the constitution. (b) An NMake makefile: NMAKE is
  not in the shared `deps/vc7`. (c) The dynamic CRT: needs `MSVCR70.DLL`, which players won't
  have.

## R2. Core toolchain and C++ standard (PC)

- **Decision**: The core is built with **clang-cl + lld-link** targeting `i686-pc-windows-msvc`,
  using **C++20** and the **static CRT (`/MT`)**, driven by **CMake ≥ 3.25 + Ninja**. On Linux,
  the Windows SDK/CRT headers and libraries come from `xwin`. On Windows, MSVC v143 (x86) is an
  equally supported compiler for the same CMake project. **(confirm)**
- **Rationale**: The game is an MSVC-built 32-bit binary, and later features will call game
  `__thiscall` methods and match MSVC class and vtable layouts. clang-cl and MSVC both use that
  ABI; MinGW's GCC does not (its multiple-inheritance and vtable layout and its exception model
  differ). The static CRT avoids requiring a Visual C++ redistributable and keeps the core's
  allocator private, which fits the loader↔core boundary rule. C++20 is supported by clang-cl,
  MSVC, the Android NDK, and current ps2dev GCC, so it can be the project-wide core standard.
- **Alternatives considered**: (a) MinGW-w64 i686 GCC: wrong C++ ABI for future game interop.
  (b) MSVC only: forces Windows-only development. (c) C++23: not reliably supported by the PS2
  toolchain yet.

## R3. Build fingerprint and detection method

- **Decision**: The fingerprint is the **SHA-256 of the game executable file on disk**. The core
  finds the path with `GetModuleFileNameW(NULL, …)` and reads the file in chunks. SHA-256 is a
  small, vendored, portable implementation in core common code. Platform identity (PC/Win32/x86)
  is fixed when the core is compiled and sanity-checked at runtime.
- **Rationale**: A whole-file hash tells apart every variant the spec cares about (retail,
  compact, no-CD, region, store releases) without needing knowledge about each one, and treats
  anything modified as unknown by default (spec FR-010, FR-012). A portable implementation lets
  the same code serve Android and PS2 later and makes it testable on a development host.
  Expected cost is about 14 MB at ≥100 MB/s, so ≤150 ms, well within SC-004 (≤1 s).
- **Alternatives considered**: (a) PE header fields (timestamp, `SizeOfImage`, checksum): fast,
  but cannot tell patched variants that share a header apart. Kept as extra *log* detail only.
  (b) Signature bytes in memory (plugin-sdk style): depends on unpacking or DRM state at load
  time and needs per-build knowledge. (c) Windows `BCrypt` hashing: not portable or host-testable.
- **Supported builds** (taken from gtasa-pc-matching's `config/`):
  - **PC 1.0 US, compact exe**, `23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419`
    (`config/gta_sa.sha256`). This is the executable that project byte-matches, and every symbol
    it exports is at this exe's address.
  - It is the **only** supported build. The normal exe (`config/gta_sa_normal.sha256`) is **not
    supported yet**; the maintainer decided this on 2026-12-01 because of its SecuROM encryption.
    It classifies as *unknown*, and can be added later as a catalog row.
  - Other 1.0 executables (retail SecuROM, no-CD, other regions) are left out of the catalog for
    now, so they classify as *unknown*. They can be added later as *unsupported* rows once their
    hashes are collected.

## R4. When and how the loader starts the core (loader lock)

- **Decision**: The loader does its work in `DllMain(DLL_PROCESS_ATTACH)`: duplicate check →
  `LoadLibraryW(core)` → handshake → `start`. To keep this safe under the loader lock:
  - The core's own `DllMain` does nothing beyond what the CRT needs.
  - `start` MUST NOT create threads, wait on other threads, or load non-system DLLs. It only
    uses `kernel32` file APIs, which are already loaded.
- **Rationale**: ASI loaders load plugins with `LoadLibrary` during game startup, and no portable
  "after load" callback exists across ASI loaders. Starting a thread instead would race game
  initialization, which breaks the deterministic lifecycle (Principle IV). `start` does only
  bounded work (hashing a file and writing a log), which is acceptable under the loader lock.
  Later features that need heavier initialization will defer it to a game-init lifecycle phase,
  which needs hooks and so belongs to a later feature.
- **Alternatives considered**: (a) A worker thread started from `DllMain`: nondeterministic.
  (b) An `InitializeASI`-style export: not supported uniformly by ASI loaders. (c) A hook on the
  game's entry point: forbidden in the loader (FR-002) and out of scope.

## R5. Shutdown semantics

- **Decision**:
  - **Normal process exit** (`DLL_PROCESS_DETACH` with `lpReserved != NULL`): the core writes its
    own shutdown entry from its `DllMain` detach, while its static CRT is still alive. The loader
    does **not** call into the core during process exit, because Windows detaches the core first
    (reverse initialization order).
  - **Explicit unload** (`lpReserved == NULL`, e.g. an ASI loader freeing plugins): the loader
    calls `stop()`, then `FreeLibrary(core)`.
- **Rationale**: Calling into a DLL that has already been detached during process exit is
  undefined. Each side logging its own termination is robust and still meets FR-017 (an orderly
  shutdown entry).
- **Alternatives considered**: The loader always calling `stop()` from its detach: unsafe at
  process exit.

## R6. Build catalog as data

- **Decision**: The build catalog lives in `data/builds/pc.tsv`, with columns `sha256`,
  `platform`, `name`, `classification` (`supported` | `unsupported`), `source` (where the hash
  comes from, e.g. `gtasa-pc-matching@bf1148f72304:config/gta_sa.sha256`), and `notes`. A CMake step
  turns it into a generated constant table compiled into the core. Classification logic only
  ever sees the table. See [contracts/build-catalog-format.md](./contracts/build-catalog-format.md).
- **Rationale**: Meets FR-011 (catalog kept as documented data, separate from logic). Adding a
  build is a reviewable one-line data change. Parsing at build time means no file I/O or parsing
  at game startup.
- **Alternatives considered**: (a) Loading the catalog at runtime: an extra failure mode and a
  file the user could tamper with. (b) A hand-written C++ table: mixes data with code.

## R7. Logging design

- **Decision**:
  - There is a single session log, `<game dir>/gtasamf/logs/session.log`, plus
    `session.prev.log`.
  - The **loader** rotates the logs at startup (rename current → prev, replacing any older prev)
    because it always runs first. It writes its own entries before handing over.
  - Both sides append with Win32 `CreateFileW(FILE_APPEND_DATA, FILE_SHARE_READ|FILE_SHARE_WRITE)`
    and write one line per `WriteFile`, with no CRT `stdio` and no shared handles across the
    boundary.
  - If the game directory isn't writable, the fallback is `%LOCALAPPDATA%\gtasamf\logs\`. If that
    fails too, logging is silently disabled (FR-019).
  - Line format is defined in [contracts/log-format.md](./contracts/log-format.md).
- **Rationale**: Each side logs on its own (FR-004) without sharing CRT objects or handles
  (boundary rule). Append-mode writes are atomic per call, so the log stays readable after a
  crash. Using a single file keeps a session's story in one place (SC-005).
- **Alternatives considered**: (a) Loader passes a log callback to the core: makes the core's
  logging depend on the loader. (b) Separate loader and core log files: harder diagnosis.
  (c) The core exports a log function the loader uses: unavailable when the core fails to load.

## R8. Loader↔core ABI shape and versioning

- **Decision**: The core DLL exports one `extern "C" __cdecl` function,
  `gtasamf_core_query(abi_major, abi_minor)`. It returns a pointer to a static, read-only API
  table: struct size, ABI version, a core version string, and function pointers for `start` and
  `stop`. Compatibility rule: **majors equal, and the core's minor ≥ the minor the loader needs**.
  New fields are only ever appended (MINOR); anything else is MAJOR. Full contract:
  [contracts/loader-core-abi.md](./contracts/loader-core-abi.md).
- **Rationale**: A single exported symbol means a single place to look up and version. A
  struct-size field plus append-only growth gives forward compatibility without heap transfer
  (FR-008, FR-009). Both sides can report the other's version on a mismatch (FR-007).
- **Alternatives considered**: (a) Several exported functions: more lookups, harder to version.
  (b) COM-style interfaces: depends on vtable layout, which differs between the VC7 and clang-cl
  builds.

## R9. Duplicate-loader detection

- **Decision**: Before loading the core, the loader creates a named mutex
  `Local\gtasamf.loader.<pid>`. If it already exists, this instance logs "duplicate loader
  instance" and does nothing more.
- **Rationale**: Works across differently named copies of the ASI and needs no shared memory.
  The process ID in the name prevents collisions between game instances.
- **Alternatives considered**: `GetModuleHandle(core)` alone: misses a second loader that is
  partway through loading.

## R10. Host testing

- **Decision**: Platform-independent core code (`core/common/`) is also built natively for the
  development host and tested with **doctest** (vendored single header) through CTest. Tests
  cover:
  - the ABI compatibility rule;
  - build classification against a test catalog;
  - SHA-256 known-answer vectors;
  - log line formatting;
  - the log rotation decision logic (behind a small filesystem interface).
  
  In-game behavior is covered by the manual procedure in [quickstart.md](./quickstart.md).
- **Rationale**: Meets Principle VI and FR-021 with minimal dependencies.
- **Alternatives considered**: GoogleTest (heavier, needs linking), Catch2 (heavier compile).

## R11. Development environment

- **Decision**: The repository provides a Nix/devenv shell, like gtasa-pc-matching's. It
  contains: CMake, Ninja, clang/lld (`clang-cl`, `lld-link`), `xwin` (or a pinned xwin-unpacked
  SDK), wine (WoW64, for VC7), and a host C++ compiler for the tests. Windows developers use VS
  2022 or later plus an MSYS2/PowerShell equivalent.
- **Rationale**: The maintainer already builds gtasa-pc-matching this way on NixOS, and one shell
  documents the whole toolchain in one place (constitution: Toolchains). Versions are not pinned:
  the constitution (v2.2.1) only requires the toolchain to be documented.

## R12. Future note: symbol source for address files (out of scope)

gtasa-pc-matching's `tools/export-symbols.py` writes `build/gta_sa.symbols.txt` with one
`address name` line per symbol (MSVC-decorated names, compact-exe addresses). This is the natural
input for the address-file feature (constitution Principle III). Not used in this feature.

## R13. Naming

- **Decision**: The project short name is `gtasamf`. Files are `gtasamf.asi` and
  `gtasamf-core.dll`; C symbols use the prefix `gtasamf_`, and the data folder is `gtasamf/`.
  **(confirm: rename freely, since it only affects identifiers and paths)**
- **Rationale**: Short, unique, derived from the repository name.
