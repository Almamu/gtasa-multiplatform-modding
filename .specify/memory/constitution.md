# GTA:SA Multiplatform Modding Constitution

## Core Principles

### I. One API, Every Platform

The project exists to give mod authors a single, common API for Grand Theft Auto: San Andreas on
every platform the game ships on (PC, Android, PS2, and any other supported build).

- A mod is either a **compiled mod**, a WebAssembly (WASM) module, or a **script mod**: scripts in
  a scripting language (such as Lua or JavaScript) run by a **language runtime** that gtasamf
  itself provides as a WASM module (Principle VII).
- A compiled mod built once against the host API MUST run **unmodified, as the same .wasm
  binary**, on every supported platform. A script mod MUST run **unmodified, as the same scripts**,
  on every supported platform.
- Mods MAY be written in any language that can target WASM and the host ABI (e.g. C, C++, Rust),
  or in any scripting language gtasamf ships a language runtime for. The project MUST NOT make any
  one source language a requirement for mod authors.
- The host API MUST NOT expose raw addresses, platform-specific calling conventions,
  platform-specific struct layouts, or platform-specific types.
- A feature MUST NOT enter the host API if its semantics cannot be defined independently of a
  single platform. If a feature only exists on some platforms, it follows Principle III.

**Rationale**: Portability is the product. WASM goes beyond source portability: a mod author
ships one artifact, in the language they prefer, and it runs on PC, Android and PS2 alike. Language
runtimes shipped with gtasamf extend that to scripting languages without each mod carrying its own
interpreter, and without leaving the sandbox.

### II. Strict Layering (Entrypoint → Core → Standard Library)

The project has three components, each with one fixed responsibility:

1. **Entrypoint / Loader**: on PC, a simple ASI that loads the core DLL. On platforms without a
   usable plugin mechanism (e.g. Android, PS2), a custom loader embedded into the game's
   distribution. Every entrypoint/loader MUST only bootstrap the core: locate it (or contain it),
   load it, and start it. It MUST NOT contain hooks, game logic, mod loading, or mod-facing API.
   It MUST stay small enough to audit in one sitting. It talks to the core only through the C ABI
   boundary defined under Platform & Technical Constraints.
2. **Core** (built as a DLL on PC, and as whatever form each platform's loader needs elsewhere,
   such as a shared library or a statically linked module): owns all hook installation,
   game-state access, lifecycle management, the embedded WASM runtime, mod discovery/loading,
   and event dispatch. It is the only component allowed to touch game memory directly.
3. **Standard Library**: the only surface mods consume. It has two parts:
   - **Host interface**: the set of WASM imports (game calls) and exports/callbacks (events) the
     core provides to mods. This is the ABI contract.
   - **Guest bindings**: per-language libraries that mods compile in (at minimum C/C++; others
     such as JavaScript as supported). They wrap the host interface idiomatically and MUST NOT
     add semantics the host interface does not define.

- Dependencies MUST flow in one direction only: entrypoint → core ← host interface ← guest
  bindings ← mods.
- Mods MUST NOT depend on core internals. Anything a mod needs MUST be added to the host
  interface.
- The host interface SHOULD be defined once, in a single machine-readable definition, and the
  guest bindings for every language SHOULD be generated from it. Hand-written bindings MUST be
  kept in sync with that definition.
- **Single core codebase**: There MUST be exactly one core source tree. The PC DLL is the
  reference build, and every other platform's loader MUST build on that same core source. A
  platform MUST NOT fork, copy, or reimplement core logic. Platform differences enter only through
  the backends defined in Principle III and the thin loader itself. A fix or feature landed in
  the core MUST reach every platform by rebuilding, not by porting.

**Rationale**: Clear boundaries keep the bootstrap trivially portable, keep risky memory
manipulation in one place, and keep a stable contract for mods. One shared core means an update
made once ships everywhere. A single host-interface definition keeps every language's bindings
equivalent.

### III. Platform Isolation & Explicit Capability

- All platform- or build-specific knowledge (addresses, signatures/patterns, calling
  conventions, struct offsets, executable versions) MUST live in per-platform backend modules,
  never in shared code paths.
- Adding or changing one platform's backend MUST NOT require edits to another platform's
  backend.
- When a capability is not implemented or not possible on a platform, the host interface MUST
  report that explicitly, as a queryable result available to mods at runtime. It MUST NOT
  silently no-op or return fabricated data.
- The core MUST detect the running platform and game build at startup. On an unknown or
  unsupported build it MUST refuse to install hooks and report the reason.
- **Generated address files**: Function and object addresses for each platform/build MUST come
  from address files generated by external decompilation projects (e.g. `gtasa-pc-matching` for
  PC), which export the addresses of all known functions and objects.
  - Shared code MUST refer to game functions and objects by symbolic name. The platform's address
    file resolves those names to concrete addresses.
  - Each address file MUST record where it came from: the source project, the exact revision or
    commit, and the game build it targets. Regenerating it from a newer revision MUST be a
    reviewable change.
  - Generated files MUST NOT be hand-edited. Any manual address that is genuinely needed MUST go
    in a separate, documented override file, with its justification. It SHOULD be contributed back
    to the upstream decomp project.
  - If a symbol the core or host interface needs is missing from a platform's address file, the
    affected capability MUST be reported as unavailable on that platform, following the
    capability rule above. The core MUST NOT guess or hardcode a fallback address.

**Rationale**: GTA:SA builds differ deeply across platforms and even across executable versions.
Isolation keeps these differences contained, and explicit capability reporting lets mods degrade
gracefully instead of corrupting game state. Decompilation projects already maintain verified
symbol maps. Generating addresses from them avoids a second, drifting, hand-kept copy, and makes
platform coverage grow as those projects progress.

### IV. Hook Safety & Deterministic Lifecycle

- Every hook and memory write MUST go through the core. Hooks go through a central registry in the
  core; on builds without source access they are only function-start hooks (VIII), never patches
  inside a function body. The registry records the original bytes or trampoline, the owner, and
  how to remove it.
- Mods MUST NOT install hooks or patch memory themselves. They subscribe to events and call
  host functions; the core installs and owns every hook on their behalf.
- The core MUST define documented lifecycle phases (e.g. load, game-init, per-frame, shutdown).
  Every event and host function MUST declare which phases it is valid in.
- Mod callbacks MUST be invoked from a defined thread/context. The thread-safety guarantees of
  each host function MUST be documented.
- A failure inside a single mod (a load or validation error, a WASM trap, or exceeding a resource
  limit) MUST be caught by the core, attributed to that mod, and reported. It MUST NOT crash the
  game, abort other mods, or leave the core in an inconsistent state. The core MUST support
  disabling or unloading the faulting mod.
- Hooks MUST be removable. Shutdown MUST restore patched code to a consistent state.

**Rationale**: Hooking a live game is the main source of crashes and heisenbugs. Keeping every
hook in the core, and running mods behind a trap boundary, makes failures contained,
reproducible and attributable.

### V. Public API Stability

- The host interface (the WASM ABI) and each guest binding MUST follow Semantic Versioning. Any
  change that breaks existing compiled .wasm mods (removed or re-signatured imports, changed
  memory/data layout contracts, changed callback semantics) requires a MAJOR bump of the host
  interface.
- Every mod MUST declare the host interface version it targets in its metadata: a compiled mod in
  its module, a script mod in its package metadata. The core MUST validate it at load time and reject mods that target an incompatible version, with a
  clear diagnostic.
- Public APIs MUST be marked deprecated for at least one MINOR release before removal, with a
  documented replacement.
- Every host function and event MUST be documented: its purpose, the lifecycle phases it is valid
  in, its threading rules, and its per-platform capability status. Guest bindings MUST carry or
  link to that documentation.

**Rationale**: A modding API is only valuable if mods keep working. With binary WASM mods, ABI
stability is what lets an old .wasm file keep loading after core updates.

### VI. Verifiable on Every Supported Target

- Platform-independent logic (event dispatch, registries, version handling, data conversion, the
  host interface running against a mock game backend) MUST have automated tests that run on a
  development host without the game.
- The host interface MUST have a suite of conformance reference mods, at least one per officially
  supported guest language. They MUST be loadable on the host test harness and on every
  supported platform.
- Each platform backend MUST have a documented verification procedure (automated where feasible,
  e.g. via emulator, otherwise a manual checklist). The procedure MUST be run before a change to
  that backend is merged.
- A platform MUST NOT be listed as supported for a feature until that feature has passed
  verification on it.
- Diagnostics MUST be available on every platform: the core MUST provide a logging facility
  that records platform/build detection, hook installation results, mod load and validation
  outcomes, and mod traps.

**Rationale**: Hooked game code can't be fully unit-tested, but portable logic and the host ABI
can. Reference mods prove the "same .wasm everywhere" promise on every target.

### VII. WebAssembly Mod Sandbox

- Mods execute only inside the core's embedded WASM runtime: a compiled mod as its own module, a
  script mod inside an instance of a language runtime. The core MUST NOT load native mod code, and
  MUST NOT run mod scripts natively.
- **Language runtimes** (the interpreters for script mods) MUST be WASM modules that gtasamf ships
  and versions itself. Each script mod MUST run in its own instance, with its own memory, under the
  same limits, fault containment and host interface as a compiled mod. A language runtime reaches
  the game only through the host interface; its bindings for the scripting language MUST NOT add
  semantics the host interface does not define (Principle II). A runtime update MUST NOT break
  existing script mods within the same host interface MAJOR version.
- A mod's only access to the game is the host interface. Mods MUST NOT receive raw host pointers
  or game addresses. Game entities MUST be exposed as opaque handles (or values copied into the
  mod's linear memory) that the core validates on every use.
- The core MUST validate every argument it receives from a mod: handles, pointers or offsets
  into the mod's linear memory, and lengths. Invalid input MUST produce a defined error result or
  a contained trap, never undefined behavior in the core.
- The host MUST define and document a supported WASM feature set: wasm32, a baseline of
  proposals, and any WASI subset offered. Every supported platform's runtime MUST support it.
  Mods that require features outside it MUST be rejected at load time with a clear diagnostic.
- Mods MUST NOT get ambient access to the host system (file system, network, processes) by
  default. Any such access MUST go through explicit, documented host functions.

**Rationale**: WASM gives language freedom and binary portability, and its sandbox turns mod
bugs into catchable traps instead of game crashes. Running script languages as WASM runtimes keeps one
sandbox and one host interface implementation for every language. Opaque handles also avoid the
pointer-width mismatch between wasm32 mods and 64-bit hosts (e.g. arm64 Android).

### VIII. Game-Source Changes Reproducible as Hooks

Some builds let the project change the game's own source code (e.g. sa_modern, which embeds the
core). Most others don't: there, the core reaches the game only through hooks placed at
addresses from the build's address file (III, IV). The two paths MUST stay equivalent.

- **On builds without source access** (e.g. retail executables), everything the core needs from
  the game MUST be achievable with:
  - hooks at the **start of functions named in the address file**, which run the core before the
    function, after it returns, or instead of it with a reimplementation taken from the
    decompilation; and
  - reads and writes of **data named in the address file**.
  The core MUST NOT patch instructions inside a function body, MUST NOT change any other code
  bytes, and MUST NOT use fixed addresses outside the address file. A capability that would need
  any of these MUST be reported as unavailable instead (III).
- Any change to a game's source code that the framework needs MUST be easy to reproduce, on a
  build without source access, as a memory hook that uses only the addresses that build's address
  file exports (III).
- A source change MUST therefore only do what a hook can do at the boundary of a function listed
  in the address file:
  - call into the core before the function runs or after it returns;
  - or replace the function's body with a call into the core.
- A source change MUST NOT depend on anything a hook resolved from the address file can't
  reach:
  - code in the middle of a function body;
  - functions that have no symbol, or that are inlined;
  - new or reordered struct fields, or changed object layouts;
  - changed calling conventions or signatures.
- Each source change MUST name its hook equivalent: the symbol in the address file, and whether
  the core runs before it, after it, or instead of it.
  - That symbol MUST exist in the address file of every build where the capability is listed as
    supported. Where it is missing, the capability is reported as unavailable (III).
- Both paths MUST reach the same core entry point, with the same arguments and the same
  semantics. The core MUST NOT contain logic that exists only on the source-change path. A
  behavior difference between the two paths is a defect.
- **The only exception: starting and stopping the core.** An embedded core's start and stop calls
  (the entrypoint, II) MAY sit wherever suits the game's source. They need no hook equivalent:
  on builds without source access, the entrypoint (e.g. the ASI loader) starts and stops the
  core itself. No other source change is exempt.

**Rationale**: A feature first built against a game whose source can be changed must still work
on retail builds and other platforms, where hooks are the only way in. Keeping source changes in
shapes a hook can reproduce means no feature gets stuck on one build: the address file is enough
to bring it to every build. It also keeps one core behavior to test, whichever way the core is
reached. Start and stop are exempt because every build already has its own entrypoint for them,
and calling them straight from the game's source makes embedding simpler.

## Platform & Technical Constraints

- **Language**: The project's host-side code (entrypoint/loaders, core, platform backends, and
  host interface implementation) is written in C++, the language of the original game, so it can
  interoperate directly with game classes, vtables, and calling conventions. Mod authors are not
  bound by this rule (see Principle I).
  - **Loader baseline (current)**: Only the entrypoint/loader code MUST be limited to the C++
    dialect that MSVC 7.0 (Visual Studio .NET 2002) accepts. That is C++98 without that
    compiler's known gaps. It means no C++11 or later features, and no reliance on library
    facilities that compiler lacks (e.g. `<stdint.h>`). Partial template specialization MUST NOT
    be used. Fixed-width integer types MUST come from a project-provided header. Loader code MUST
    also compile on each platform's legacy or game-era toolchain where one is used.
  - **Core**: The core (including platform backends, the host interface implementation and the
    embedded WASM runtime) MAY use a modern C++ standard and any modern compiler that can target
    the platform's game process (e.g. 32-bit x86 Windows on PC, ARM/ARM64 on Android, the PS2's
    MIPS R5900 processor). The core is built separately and linked into, or loaded by, the loader
    later. The minimum C++ standard and the toolchain for each platform MUST be documented, and
    shared core code MUST compile on every platform's chosen toolchain.
  - **Loader↔core boundary**: Because loader and core may come from different compilers, the
    interface between them MUST be a plain C ABI (`extern "C"`, C-compatible types only). C++
    classes, STL types, exceptions, and RTTI MUST NOT cross it, and memory allocated on one side
    MUST NOT be freed on the other. The boundary MUST stay minimal and versioned.
  - Raising the loader baseline is a constitution amendment ("for now" scope: revisit once the
    supported toolchain set is settled).
  - Guest bindings are written in their target language and are exempt from these rules.
- **WASM runtime**: The embedded runtime MUST build and run on every supported platform,
  including PS2 (MIPS, very limited RAM, and no JIT assumed), so an interpreter-capable runtime is
  required. A JIT/AOT mode MAY be used on platforms that allow it, provided mod behavior stays
  identical. The runtime is part of the core, so the loader baseline does not apply to it. It MUST
  be vendored at a pinned version.
- **Legal**: The repository MUST NOT contain or distribute copyrighted game executables,
  assets, or decompiled game source. The project operates only on a user-supplied, legally
  obtained copy of the game.
- **Resource limits**: Shared code MUST respect the most constrained supported target (e.g. PS2
  memory and CPU).
  - Per-frame code paths MUST NOT perform unbounded allocation or blocking I/O.
  - Each mod MUST run under a configurable linear-memory cap.
  - Host↔mod call overhead on per-frame paths MUST be measured on the most constrained target.
- **Toolchains**: Each platform's toolchain MUST be documented: the compiler and SDK families,
  plus the minimum or exact versions where they matter (e.g. VS.NET 2002 cl 13.00.9466 for the
  PC loader). Exact version pinning for bit-for-bit reproducible builds is NOT required. Shared
  code MUST compile on every supported platform's toolchain. Official guest bindings MUST
  document the WASM toolchain they support.
- **Support matrix**: The project MUST maintain a platform/build support matrix listing every
  supported game build and the capability status of each host function and event on it.

## Development Workflow & Quality Gates

- **Branching**: All work MUST be done on a separate branch created from an up-to-date `main`
  and merged back into `main` only once the quality gates below pass. This includes features,
  fixes, documentation, and constitution amendments.
  - Commits MUST NOT be made directly on `main`.
  - Feature branches MUST be named after their spec directory (e.g. `001-pc-bootstrap`). Other
    work uses a short descriptive name with a type prefix (e.g. `fix/…`, `docs/…`, `chore/…`).
  - Each branch MUST cover one feature or concern. It SHOULD be kept short-lived and up to date
    with `main` to keep merges simple.
  - History on `main` MUST NOT be rewritten once pushed, except by an explicit maintainer
    decision.
- Every feature spec and plan MUST state which components it touches (entrypoint, core, host
  interface, guest bindings) and which platforms it affects. It MUST also state its capability
  status per platform.
  - A spec or plan that changes a game's source code MUST list each change with its hook
    equivalent: the address-file symbol, and whether the core runs before, after or instead of it
    (VIII). The core's start and stop calls are exempt.
- Code review MUST verify compliance with these principles, in particular: no platform leakage
  into shared code or the host interface (I, III), layering respected (II), hooks registered
  centrally (IV), host interface version and docs updated (V), mod input validated (VII), and
  game-source changes reproducible as hooks (VIII).
- A change to the host interface MUST include:
  - its definition update;
  - regenerated or updated guest bindings for every officially supported language;
  - documentation updates and reference-mod coverage;
  - if breaking, a MAJOR version bump and migration notes.
- Merges MUST pass the host-side automated tests and reference mods. Changes to a platform
  backend MUST record that the backend's verification procedure was run (VI).
- Complexity that violates a principle MUST be justified in the plan's complexity tracking,
  including the simpler alternative that was rejected.
- **Code style**: The host-side C++ (`core/`, `loader/`, `tests/`) MUST follow
  `docs/code-style.md`, which is sa_modern's code style as it applies here, so that code reads the
  same on both sides of the embedding.
  - Migration: the existing code is brought to the style in follow-up changes, listed in
    `docs/code-style.md` ("Where the tree is"); until then, new and changed code follows the guide.
  - Formatting MUST be clang-format's with LLVM's style (`.clang-format`), at the pinned version
    (21.1.8), checked by CI's `format` job (`tools/format.py --check`).
  - Static analysis MUST pass: clang-tidy at the same pinned version with the repository's
    `.clang-tidy` (sa_modern's checks and the naming rules), every finding an error, checked by
    CI's `static-analysis` job (`tools/tidy.py`). A finding MUST be fixed; where the code is right
    and the check can't see it, a `NOLINT` MUST say why.
  - The naming rules MUST NOT rename the C ABI (`include/gtasamf/`, the `gtasamf_` symbols), the
    generated headers and bindings, the wasm imports, log events or file formats: those are public
    interfaces (V). Names mirroring the game's layouts keep the decompilation's names.
  - A change of formatter or clang-tidy version, or of the style itself, is made tree-wide in one
    commit listed in `.git-blame-ignore-revs`.

## Governance

- This constitution supersedes other project practices. Where guidance conflicts, the
  constitution wins.
- **Amendments**: Proposed as a change to this file on its own branch (per the branching rule),
  with a written rationale, reviewed and
  approved by the project maintainer(s), and accompanied by any needed migration plan for
  existing code or mods.
- **Versioning policy**: The constitution follows Semantic Versioning. MAJOR is for removing or
  redefining a principle in a backward-incompatible way. MINOR is for a new principle or section,
  or materially expanded guidance. PATCH is for clarifications and wording fixes.
- **Compliance review**: Every spec, plan, and pull request MUST be checked against these
  principles. Non-compliance MUST be fixed or explicitly justified before merge.

**Version**: 2.5.0 | **Ratified**: 2026-12-01 | **Last Amended**: 2026-12-30
