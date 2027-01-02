# Feature Specification: The SDK Game Manifest (gta_sa.modding.txt)

**Feature Branch**: `010-modding-manifest`

**Created**: 2027-01-03

**Status**: Draft

**Input**: User description: "The symbols format has been improved and updated. The 1.0 US exe
already has this new format exported in their pipelines. Let's implement it, we can keep the old
.symbols support, but we should have .modding take preference over the old system"

## Clarifications

### Session 2027-01-03

- Q: When both `gta_sa.modding.txt` and `gta_sa.symbols.txt` exist next to the exe, how should
  preference work if the `.modding.txt` is present but damaged or mismatched? → A: **Soft
  fallback**: the `.modding.txt` is used only when it loads cleanly; on missing, damaged or
  mismatched, the core falls back to `.symbols.txt`. Errors in the new file are masked by the old
  one when the old one loads.
- Q: How much of the manifest format should the core parse? → A: **Symbols only**: `[manifest]`,
  `[abi]` and `[symbols]` (with `key=` support); the layout sections (`[type]`, `[function]`,
  `[vtable]`, `[global]`) are tolerated and skipped — nothing consumes them yet.

## Overview

The game builds' pipelines have moved to a new symbols format: the **SDK v1 game manifest**,
`gta_sa.modding.txt`, specified by sa_modern's plugin SDK
(`docs/game-manifest-spec.md`, "proposed format v1") and exported since
gtasa-windows-matching `7e0046c96` by `tools/game_manifest.py` next to every exe its builds write
symbols for. Since gtasa-windows-matching `454958b00` the decomp's rolling `symbols` release
publishes the manifest **instead of** the legacy `gta_sa.symbols.txt`, so a player who downloads
the symbols for retail 1.0 US today gets the manifest, which gtasamf cannot read.

This feature teaches the core to read the manifest's symbol data and prefers it over the legacy
symbols file (spec 003), which stays supported as the fallback. The manifest carries the same
identity check (the exe's SHA-256 as `build_id`), the same lookup semantics (a name at two
addresses is ambiguous) and more symbols than the legacy file (unfiltered linker output).

What the core consumes, per the manifest spec:

- `[manifest]`: `format_version` (must be `1`), `build_id` (the exe's SHA-256), `generator`,
  `target_triple`, `source_revision` (logged as provenance, Principle III).
- `[abi]`: `image_base` and `relocatable` — every address in the file is an **RVA**:
  runtime address = `actual load base + rva` when relocatable, `image_base + rva` when fixed.
- `[symbols]`: one `symbol rva=0x… name="…" kind=…` record per symbol, with optional attributes;
  the core reads `rva`, `name` and the optional `key` (the stable SDK lookup key, the manifest's
  equivalent of the legacy file's `key:` field). All other attributes are accepted and ignored.

The layout sections (`[type]`, `[function]`, `[vtable]`, `[global]`) are skipped: no consumer
exists yet, and a future feature will specify their reading then.

**Components touched**: core (a new manifest parser in `core/common/`, the symbol table's build
from a manifest, the PC backend's file choice). The entrypoint (the ASI loader), the loader↔core
ABI, the embed ABI and the mods' host interface are unchanged.

**Platforms affected**: PC retail 1.0 (`pc-win32-x86`, the ASI path) only — the only backend with
a symbols step. The embedded path (sa_modern, spec 002) is unchanged: it has no symbols step.

**Capability status per platform**:

| Platform / build | Symbols |
|---|---|
| PC 1.0 US (compact), ASI path | supported: the manifest preferred, the legacy file as fallback (after this feature passes verification) |
| Other PC builds (catalog `unsupported`/unknown) | none: the core refuses before loading symbols (001) |
| sa_modern (embedded, every target) | not applicable (no hooks, no addresses) |

## User Scenarios & Testing *(mandatory)*

### User Story 1 - A player who downloads today's symbols gets working symbols (Priority: P1)

A player installs gtasamf on retail PC 1.0 and downloads the symbols from the decomp's `symbols`
release, as the install instructions say. Today that download is `gta_sa.modding.txt`. The core
finds it next to the executable, checks its `build_id` against the running exe, loads its symbols
and logs the load. Every capability that spec 003 enabled on the legacy file works the same from
the manifest.

**Why this priority**: Without it, the documented install gives a player a file the core reports
as missing, and every symbol-dependent capability is unavailable on a supported build.

**Independent Test**: Install the ASI and the core on PC 1.0 with the decomp's current
`gta_sa.modding.txt` next to the exe, start the game, and read the session log: symbols loaded
from the manifest's path, and the known-value check of 003's User Story 1 passes.

**Acceptance Scenarios**:

1. **Given** a supported PC 1.0 install with only `gta_sa.modding.txt` next to the executable,
   **When** the game starts, **Then** the session log records symbols loaded from that path, with
   the symbol count and the manifest's identity, and the startup outcome is `ready`.
2. **Given** symbols loaded from the manifest, **When** the core looks up a name the manifest
   lists once (by its linker name, or by its `key` when the record has one), **Then** it gets that
   symbol's address in the running game.
3. **Given** symbols loaded from the manifest, **When** the core looks up a name the manifest
   doesn't list, **Then** the lookup reports missing, and never a guessed address.

---

### User Story 2 - The legacy file still works, and the manifest wins when both load (Priority: P1)

A player keeps their existing `gta_sa.symbols.txt` (from an older download or the decomp's
matching build). It keeps working exactly as in spec 003. When both files are next to the exe and
both are valid for it, the manifest's symbols are used.

**Why this priority**: Existing installs must not break, and the preference must be deterministic.

**Independent Test**: Start the game three times on PC 1.0: with only the legacy file, with only
the manifest, with both. Each session loads symbols; the both-files session logs the manifest's
path.

**Acceptance Scenarios**:

1. **Given** only a valid `gta_sa.symbols.txt`, **When** the game starts, **Then** symbols load
   from it exactly as spec 003 specifies.
2. **Given** both files, both valid for the running exe, **When** the game starts, **Then**
   symbols load from the manifest and the log names its path.
3. **Given** both files, **When** the core looks up a name, **Then** the answer comes from the
   manifest's table (e.g. a name only the manifest lists resolves; the log's symbol count is the
   manifest's).

---

### User Story 3 - A broken manifest never costs a working legacy file (Priority: P2)

A player has both files, but the manifest is damaged, unreadable or made for another executable.
The core falls back to the legacy file and loads it; the game runs with symbols as before. When
neither file yields symbols, the log tells the story of the file that was preferred and exists.

**Why this priority**: Soft fallback was chosen so a bad new file never silently disables a
working install; but a failure must still be visible when nothing loads.

**Independent Test**: On PC 1.0, start the game with: a damaged manifest plus a valid legacy
file (symbols load from the legacy file); a mismatched manifest plus a valid legacy file (same); a
damaged manifest and no legacy file (the log reports the manifest as damaged, with its path and
line); no manifest and a damaged legacy file (the log reports the legacy file as damaged).

**Acceptance Scenarios**:

1. **Given** a damaged or mismatched `gta_sa.modding.txt` and a valid `gta_sa.symbols.txt`,
   **When** the game starts, **Then** symbols load from the legacy file and the log names its
   path.
2. **Given** a damaged `gta_sa.modding.txt` and no legacy file, **When** the game starts, **Then**
   the log reports symbols unavailable, damaged, with the manifest's path and the line number.
3. **Given** no manifest and a damaged legacy file, **When** the game starts, **Then** the log
   reports the legacy file's damage, as spec 003 specifies.
4. **Given** neither file, **When** the game starts, **Then** the log reports missing, with the
   path looked in (the manifest's, as the preferred source).
5. **Given** any of these, **When** the core later asks for a symbol, **Then** every lookup
   reports symbols as unavailable, never an address.

---

### Edge Cases

- **A manifest with `key=` attributes**: the key indexes the symbol's address exactly like the
  legacy file's `key:` field; a lookup by `GTASAMF_SYMBOL(key, decorated)` finds the key first.
  (The decomp's current export writes no keys; lookups then resolve by the decorated name, which
  the core's existing fallback already tries.)
- **Raw linker names**: the manifest's names are the linker's own, unfiltered — C names keep
  their COFF leading underscore (`_MD5Init`, where the legacy file writes `MD5Init`), and
  placeholder and constant names the legacy file leaves out are present. Lookups use the name
  exactly as the manifest writes it. Every C++ decorated name the core looks up appears in the
  decomp's real manifest exactly once (verified against `build/gta_sa.modding.txt` at
  `7e0046c96`). The two plain C names the core looks up (`RwStreamOpen`, `fopen`,
  pc_resources.cpp) are named with `GTASAMF_SYMBOL("RwStreamOpen", "_RwStreamOpen")` — the
  legacy spelling as the key, the manifest's raw linker spelling as the fallback — so they
  resolve from either source (found in-game 2027-01-02: with the manifest alone these hooks
  were first refused as missing, which is what the fallback fixes).
- **More ambiguous names**: the unfiltered manifest lists some names at several addresses (e.g.
  `$$$00001`); those lookups report ambiguous, as in 003. The rest of the file is still used.
- **A `relocatable` manifest**: addresses move by the difference between the actual load base and
  `image_base` (RVA semantics). Retail 1.0's manifest says `relocatable=false`.
- **A manifest address outside the running executable's image**: the file is treated as damaged
  and not used (then the fallback of User Story 3 applies).
- **A manifest with no symbol records**, no `[manifest]`/`[abi]`/`[symbols]` section, no
  `format_version`/`build_id`/`image_base`/`relocatable`, a `format_version` other than `1`, a
  duplicated singleton key, a malformed record or string: damaged, with the line number where one
  applies.
- **Layout sections and unknown sections/keys**: skipped without validation; a future exporter's
  additions don't damage the file.
- **A file much larger than expected**: the same 16 MiB limit as the legacy file (003 FR-006);
  larger is damaged and not read.
- **An unsupported or unknown build**: the core refuses before looking for symbols (001). No file
  is read.

## Requirements *(mandatory)*

### Functional Requirements

**Source and installation**

- **FR-001**: The manifest MUST come from the game's build, as the legacy symbols file does
  (003 FR-001). gtasamf MUST NOT ship, generate or edit one.
- **FR-002**: The core MUST look for the manifest next to the running executable, under
  `<executable name without extension>.modding.txt` (e.g. `gta_sa.modding.txt`), with no
  configuration, and MUST prefer it over the legacy `<…>.symbols.txt` of 003 FR-002 under the
  fallback rule of FR-005. The install instructions MUST say where each file goes and where to
  get it.
- **FR-003**: The manifest's provenance MUST be recorded in the log as the file states it:
  `generator`, `target_triple` and `source_revision` from `[manifest]` (Principle III).

**Loading and checking**

- **FR-004**: On the ASI path, on a build the catalog classifies as `supported`, after identifying
  it (001), the core MUST try the manifest first and load it before the start-up outcome is
  decided. The embedded core (spec 002) never looks for one.
- **FR-005** (soft fallback): The core MUST use the manifest only when it loads cleanly (FR-006,
  FR-007); otherwise it MUST try the legacy symbols file and use it when that loads cleanly. When
  neither loads, the logged result MUST be the manifest's failure when the manifest file exists
  (its reason and path), else the legacy file's.
- **FR-006**: The core MUST use the manifest only if its `build_id` equals the running exe's
  SHA-256 (001 computes it). Otherwise the manifest MUST NOT be used (reported as mismatch, with
  both SHA-256s).
- **FR-007**: The core MUST reject the whole manifest (reported as damaged) if it can't be read
  (unreadable), exceeds 16 MiB, has no valid `[manifest]`/`[abi]`/`[symbols]` data per
  contracts/modding-file-format.md (missing or duplicated singleton keys, a `format_version`
  other than `1`, a malformed record or string, no symbol records), or has a symbol address
  outside the executable's image. A partially valid manifest MUST NOT be partly used.
- **FR-008**: The core MUST accept the manifest format as specified by the plugin SDK's
  game-manifest spec v1 for the sections it consumes: `key=value` lines, `symbol` records with
  quoted strings and their escapes, hexadecimal RVAs, booleans, comments and blank lines; unknown
  keys, unknown attributes on `symbol` records, and other sections MUST be accepted and ignored.
- **FR-009**: For `relocatable=true`, the core MUST compute each symbol's runtime address as
  actual load base + RVA; for `relocatable=false`, as `image_base` + RVA (the manifest spec's
  address semantics).

**Lookup**

- **FR-010**: Lookups from a manifest-loaded table MUST behave exactly as 003 FR-009/FR-010: by
  linker name exactly as the manifest writes it, and by `key` when the record has one (the
  `GTASAMF_SYMBOL(key, decorated)` order: key first, decorated name as fallback); found, missing,
  ambiguous or unavailable, never a guessed address; no writes to game memory.

**Outcome and reporting**

- **FR-011**: When neither file yields symbols, the start-up outcome MUST still be decided as in
  001/003 (a supported build becomes `ready`), with every symbol-dependent capability reported
  unavailable. Symbols problems MUST NOT stop the game or the core.
- **FR-012**: The session log MUST record one symbols line per supported-build session on the ASI
  path, in 003's format, naming the path of the file the result came from; for a manifest load,
  `build=` carries the manifest's identity (`<generator> <target_triple>`) and `revision=` its
  `source_revision` (contracts/log-format-delta.md). The embedded core logs no symbols line.
- **FR-013**: A fault while loading symbols MUST be contained as 001 contains core faults.

**Checks**

- **FR-014**: The project's automated checks MUST prove, without the game, that the core reads
  the manifest format as the decomp's tooling writes it (from a sample of its real output: names
  and addresses only, no game content), that it rejects each damaged form of FR-007 and the
  mismatch of FR-006, and that the fallback of FR-005 picks the right file in each combination.
- **FR-015**: The PC verification procedure (docs/verification/pc-symbols.md) MUST gain steps for
  this feature: a manifest-only install, a both-files install, and the fallback cases of User
  Story 3, each with the known-value check of 003's User Story 1.

### Key Entities

- **Game manifest** (`gta_sa.modding.txt`): generated data for one exact executable, written by
  the game's build next to it: `[manifest]` (identity and provenance), `[abi]` (image base and
  relocation), `[symbols]` (RVA + linker name + optional key per symbol), and layout sections the
  core skips. Never shipped or edited by gtasamf.
- **Symbol record**: an RVA, a linker name, an optional stable key. A name or key at two RVAs is
  ambiguous; an RVA may carry several names.
- **Symbol table**: what the core holds after loading either file: the names (and keys) and their
  addresses in the running process, plus whether it's loaded or why it's unavailable. One table
  type serves both file formats.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: On a real PC 1.0 install with the decomp's current `gta_sa.modding.txt`, 10 out of
  10 consecutive launches load the manifest and log the same symbol count, and each reaches
  `ready`.
- **SC-002**: The known-value check reads the expected values for at least 3 known game data
  through looked-up names, in every launch of SC-001, and in a both-files launch (manifest used).
- **SC-003**: Loading symbols from the manifest takes no more than 100 ms in every launch of
  SC-001, as the log's `load_ms` reports it on the verification machine, which the verification
  record names.
- **SC-004**: In each fallback case of User Story 3, 100% of launches load the legacy file's
  symbols (when it is valid) or log the specific reason (when neither file yields symbols), no
  address is ever used from a rejected file, and the game reaches the menu.
- **SC-005**: The ASI loader, the loader↔core ABI, the embed ABI and the mods' host interface are
  unchanged by this feature (no diff in their sources or boundary headers).
- **SC-006**: Manifests from two different decomp revisions for the same executable both load
  with no gtasamf change (the format tolerance of FR-008), and the known-value check passes with
  each.

## Assumptions

- The manifest's format is the plugin SDK's game-manifest spec v1 as gtasa-windows-matching's
  `tools/game_manifest.py` writes it (reference revision `7e0046c96`, whose `build/gta_sa.modding.txt`
  this feature was verified against; the `symbols` release has published it since `454958b00`).
  The spec is marked "proposed v1"; the core reads `format_version=1` and reports anything else as
  damaged rather than guessing.
- The decomp's current manifest export writes no `key=` attributes; the core supports them per
  the spec so a future export that adds them keeps lookups stable, and today's lookups resolve by
  decorated name through the existing `GTASAMF_SYMBOL` fallback. All 98 C++ decorated names the core looks
  up appear exactly once in the reference manifest; the two plain C names
  (`RwStreamOpen`, `fopen`) resolve through `GTASAMF_SYMBOL`'s raw-spelling
  fallback (spec edge cases).
- The manifest's names are raw linker names (C names keep their COFF underscore); no name the
  core looks up today is affected (all its lookups use C++ decorated names, identical in both
  formats).
- Retail 1.0's manifest says `relocatable=false` and `image_base=0x400000`; the RVA adjustment of
  FR-009 is a no-op there and is specified because the format defines it.
- The layout sections are skipped without validation now; reading them is a future feature with
  its own spec, not an omission to fix here.
- When neither file yields symbols and the manifest exists, the log tells the manifest's story
  (FR-005): the preferred source's error is the one a player can act on.
- Using symbols (hooks, the host interface) is unchanged and out of scope; 003's lookups serve
  both formats through the same table.
