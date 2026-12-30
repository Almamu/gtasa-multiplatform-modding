# Implementation Plan: Resource Packs

**Branch**: `008-resource-packs` | **Date**: 2026-12-29 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/008-resource-packs/spec.md`

## Summary

Players drop folders of game assets into `resourcepacks/`, order them in gtasamf's window, and the
game uses them in place of (or in addition to) its own, with nothing on disk changed. Mods can carry
assets too, in the same list. Visual assets (models, textures, collisions, animations, inside and
outside the archives) and audio (single sounds, single tracks) are covered; data files are not.

- **A resource layer in the core** (`core/common/resources/`): finds the packs and mods' `resources/`,
  keeps the priority list (`gtasamf/resourcepacks.ini`), and builds an **index** (asset name or
  sound/track key → the winning entry's file) published as an immutable snapshot for every thread
  (research R1, R6, R7).
- **Archive entries** need no stand-in archive: when the game reads an archive's directory, the core
  records each name the packs have that this archive registered first (by file name, anywhere in the
  pack, as the game's own lookup resolves it; revised 2026-12-30), updates its size and unchains it, and serves reads at its (archive, position) from the pack file on
  a reader thread of its own; added entries get positions past their archive's end (R2).
- **Loose visual files** (HUD, fonts, menus, generic textures, loose collisions and animations) are
  redirected where they're opened by name (R3).
- **modloader's folder**: its mod folders are a third source of entries, read by the same rules, first
  ordered by `modloader.ini`; skipped when modloader itself is installed (R12, FR-016).
- **Sounds** are served as the core's own decoded PCM where the game asks for a sound's buffer;
  **tracks** are decoded once into a WAV cache and streamed with the game's WAV decoder (R4, R5,
  R11).
- **Live**: a change rebuilds the index; archive entries not in flight are remapped, so they reload
  from the new order; sounds and tracks use it at their next play; once-loaded files at the next
  start, which the window says (R6).
- **On retail** every point is a function-start hook or named data from the symbols file, all
  checked present in the released file (R2–R5); **on sa_modern** the same functions call into the
  core, and the game table gains the helpers the core needs (R10). Each file kind is reported
  available or not (R9).

## Technical Context

**Language/Version**: C++20 (core, as 006); C89-compatible C for `embed.h` additions.

**Primary Dependencies**: existing: MinHook (retail hooks, 004), Dear ImGui (005's window), the
symbols file (003). New: **stb_vorbis** (public domain, vendored in `third_party/stb/`) for Ogg
Vorbis decoding (R11).

**Storage**: `gtasamf/resourcepacks.ini` (order, on/off); `gtasamf/cache/audio/` (decoded tracks,
bounded); packs read in place, never written.

**Testing**: host tests for the index (discovery, priority, conflicts, case, names, mods' entries,
data files ignored), the audio decoders (WAV, Ogg, downmix, loops), the snapshot under concurrent
readers, the IMG-directory reader, and the per-entry streaming rewrite against a fake streaming
table; retail and sa_modern runs (quickstart).

**Target Platform**: retail PC 1.0 (x86) and sa_modern (Windows x86/x64, Linux, macOS).

**Project Type**: game-runtime library (the core) plus game-source calls in sa_modern.

**Performance Goals**: SC-003: 10 packs / 10,000 files add ≤ 3 s to start and ≤ 1 ms per frame on
average; a lookup is a hash probe; archive reads off the main thread.

**Constraints**: no game file changes (SC-005); retail function-start hooks only (VIII);
thread-safe lookups without locks on the game's threads; the streaming buffer sized at load (a file
added live that's bigger than it waits for a restart); 8 image slots.

**Scale/Scope**: thousands of files per pack; 26,316 streaming entries; ~10 MB per minute of a
decoded track in the cache.

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Status |
|---|---|
| I. One API | Pass. One pack format for every build (R1; tracks via WAV, R5). No host-interface change: packs need no code. |
| II. Layering | Pass. All in the core; the loader is untouched; mods only gain a `resources/` folder the core reads. |
| III. Isolation, capability | Pass. Build knowledge in the PC backend (`core/platform/windows/`) and sa_modern's game table; four kinds reported available or not (R9); symbols from the address file only, all present (R2–R5). |
| IV. Hooks, lifecycle | Pass. Hooks through 004's registry, removable; changes applied at the per-frame point on the main thread; reads on the core's own thread, which stops with the core. |
| V. Stability | Pass. No interface change; `embed.h` grows append-only (game table entries). |
| VI. Verifiable | Pass. Host tests for the logic; quickstart runs on retail and sa_modern; the support matrix gets a column. |
| VII. Sandbox | N/A. No mod code is involved; mods' files are read by the core like a pack's. |
| VIII. Hooks only at function starts | Pass. Every retail point is a hook at a function's start (before, instead with the decomp's body, or after) or named data (R2–R5); sa_modern's calls sit at the same functions and name their equivalents ([contracts/embed-resources.md](contracts/embed-resources.md)). |
| Legal | Pass. No game files; packs are the user's. stb_vorbis is public domain. |
| Workflow | Components: core (resource layer, PC backend, UI), embed ABI (append-only), sa_modern game source (separate PR). Platforms: retail PC, sa_modern all targets. |

**Source changes on sa_modern and their hook equivalents** (workflow rule): listed in
[contracts/embed-resources.md](contracts/embed-resources.md), one row per function, each a retail
symbol from R2–R5 with before/instead/after.

No violations. **Re-check after Phase 1**: unchanged; the design adds no mid-function patch, no
fixed address and no host-interface change.

## Project Structure

### Documentation (this feature)

```text
specs/008-resource-packs/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
├── contracts/
│   ├── pack-format.md        # what a pack (and a mod's resources/) holds; names; audio paths
│   ├── embed-resources.md    # the game points: retail symbols, sa_modern calls, game-table additions
│   ├── window.md             # the Resource packs page
│   └── log-format-delta.md   # PACKS, PACK_FOUND, PACK_ORDER, PACK_CONFLICT, PACK_SERVED
└── tasks.md                  # /speckit-tasks
```

### Source Code (repository root)

```text
core/common/resources/            # NEW, platform-neutral
├── packs.cpp/.h                  # discovery (resourcepacks/, mods' resources/), pack.ini, the list
├── priority_list.cpp/.h          # order + on/off, resourcepacks.ini
├── index.cpp/.h                  # name/key → winning file; conflicts; immutable snapshots
├── img_directory.cpp/.h          # reading an IMG directory (names, posn, size), read-only
├── audio_keys.cpp/.h             # Bank_NNN/sound_NNN, Track_NNN ↔ the game's IDs (BANKLKUP, TRAKLKUP...)
├── audio_decode.cpp/.h           # WAV and Ogg (stb_vorbis) → PCM; downmix; loops
├── track_cache.cpp/.h            # decoded tracks as WAV files, bounded
├── resource_backend.h            # what a build provides (streaming table access, CdStream completion...)
├── streaming_overrides.cpp/.h    # the per-entry rewrite, recorded (archive, position) reads, live remap (via the backend)
└── reader_thread.cpp/.h          # the core's archive reads
core/common/ui/ui_resource_packs.cpp   # NEW: the window page
core/platform/windows/pc_resources.cpp/.h  # NEW: retail hooks (R2–R5) and the backend
core/embed/…                          # the embedded backend over gtasamf_embed_game's new entries
include/gtasamf/embed.h               # + game-table entries (append-only)
third_party/stb/stb_vorbis.c          # NEW, vendored
tests/host/test_resources_*.cpp       # NEW
tests/host/data/resources/            # NEW: small packs, a tiny IMG, sample WAV/Ogg
docs/modding/resource-packs.md        # NEW: for pack authors
docs/verification/resource-packs.md   # NEW
```

External (separate PR): sa_modern's calls at the R2–R5 functions and `GtasamfGame.cpp`'s new
entries.

**Structure Decision**: a new `core/common/resources/` beside 006's `mods/`, the same split as 006:
platform-neutral logic tested on the host, build knowledge in the PC backend and the embed backend.

## Delivery order

1. The resource layer on the host: discovery, list, index, snapshots, IMG directory, audio keys and
   decoding (tests first).
2. Archive entries on retail (R2), then loose files (R3): **US1 and US2 on retail**.
3. The window page and saved order; live remapping (US2, US3).
4. Sounds and tracks on retail (R4, R5).
5. Mods' files (US4).
6. sa_modern: the embed entries here, the calls in sa_modern (its own PR); runs on Linux and Windows.

## Complexity Tracking

None.
