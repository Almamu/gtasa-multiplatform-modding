# Research: Data Files in Resource Packs

Sources: the Windows decompilation (`gtasa-windows-matching`, W), sa_modern (S), modloader's source
(github.com/thelink2012/modloader, `src/plugins/gta3/std.data/`, BSL-1.0, read for behaviour; nothing copied), and
sa_modern's study for this spec (its PS2 asset set, Almamu/sa_modern#5949).

## R1. How the game opens its data files

**Finding.** Every text data file the spec covers is opened by name through `CFileMgr::OpenFile`:

| file | loader (W) | opened as |
|---|---|---|
| `gta.dat` (and `default.dat`) | `CFileLoader::LoadLevel` (`Core/FileLoader_overlay.cpp`:2830) | its argument, `DATA\GTA.DAT` |
| `.ide` | `CFileLoader::LoadObjectTypes` (:230), from LoadLevel's `IDE` lines | the line's path |
| text `.ipl` | `CFileLoader::LoadScene` (:2014), from LoadLevel's `IPL` lines | the line's path |
| `handling.cfg` | `cHandlingDataMgr::LoadHandlingData` (`Core/Init_overlay.cpp`:906) | `HANDLING.CFG` under `SetDir("DATA")` |
| `carcols.dat` | `CVehicleModelInfo::LoadVehicleColours` (:2538) | `DATA\CARCOLS.DAT` |
| `object.dat` | `CObjectData::Initialise` (:1209) | its argument |
| `timecyc.dat` | `CTimeCycle::Initialise` (`Init_overlay.cpp`:1579) | `TIMECYC.DAT` under `SetDir("DATA")` (`timecycp.dat` for the PAL file) |

The game's other data files (`ped.dat`, `weapon.dat`, `surface.dat`, `pedgrp.dat`...) are opened the same way.

**Decision.** Serve data files at the point spec 008 already serves loose files: the open-by-name redirect (retail:
the `fopen` before-hook, `008232d8`, because `CFileMgr::OpenFile` is a tail jump; sa_modern: its
`gtasamf_embed_open_path` call in `CFileMgr::OpenFile`). The opened path's file name is looked up in the index, now
with data kinds (`name|handling.cfg`), and the game is handed either the winning entry's file or a merged file from
the cache (R4). `CFileMgr::SetDir` prefixes are part of the opened path; the lookup takes the file name only (FR-002).

**Rationale.** No new hook on either build (constitution VIII); one rule for both builds; the game parses every file
itself, so nothing about its formats is reimplemented except what a merge must read (R3).

**Alternatives.** Hooking each loader (more hooks, the same effect); rewriting the loaders (not allowed on retail).

## R2. Streamed (binary) IPLs

**Finding.** The archives' `.ipl` entries are registered when the directory is read
(`CStreaming::LoadCdDirectory(const char*, int)`, W :2352: `CIplStore::FindIplSlot`/`AddIplSlot`, then
`RESOURCE_ID_IPL`), and streamed like models.

**Decision.** Add `.ipl` to the kinds spec 008's streaming override serves by name (`packs.cpp`'s classification).
A pack's `foo_stream3.ipl` replaces the entry of that name, read by the core's reader as any entry. Unlike models,
it is **not remapped live** (FR-010): an index change while running leaves IPL slots as they were at start.
An overridden entry is matched by its name in the archive's directory when the game reads it, for any type. **A new
streamed IPL** (a name no archive has) **is added** past the first archive's end, as new models are: the PS2 map has
65 `<name>_stream<n>.ipl` PC's archives don't, and its LODs take their collision from children in them (a missing
one crashed `LoadScene`, found running D6 with sa_modern, 2026-12-31). So `slot_for_name` answers `.ipl` names
with an IPL slot it makes, as `LoadCdDirectory` does (`CIplStore::AddIplSlot` + `RESOURCE_ID_IPL`): sa_modern's
table does it, and retail through the optional symbol `CIplStore::AddIplSlot(char const*)` (without it, new
streamed IPLs aren't served there).

**Rationale.** It's spec 008's mechanism; only the classification and the live rule change.

## R3. Merging, as modloader does it

**Finding** (`std.data/data.hpp`, `GetMergedData`; `datalib/dominance.hpp`, `find_dominant_data`):
- one entry with the file: its file is used as it is ("only one file, so let's just override");
- two or more: the game's file (the default store) and each entry's file are parsed into keyed records; for each key
  the dominant record is chosen: a custom record beats the default's; the less common value wins (a change two
  entries agree on is still a change); between different values, the store nearest the front wins (the highest
  priority); with `flag_RemoveIfNotExistInOneCustomButInDefault` (the default for every kind) a key the default has
  but some custom store lacks is removed;
- the result is written to a cache file and reused while no input changed (`caching_stream`).

**Decision.** The same rules (FR-003), implemented in the core for the four kinds the spec merges, with
modloader's keys:

| kind | sections | key |
|---|---|---|
| `.ide` | `objs tobj hier anim weap cars peds` | object id |
| | `txdp` | the texture dictionary's name |
| | `2dfx` | (id, position, effect type) |
| | `path` | not in SA's IDEs (III only); passed through from the winning copy |
| `handling.cfg` | per line type (cars, `!` bikes, `$` flying, `%` boats, `^` anim groups) | (line type, vehicle identifier) |
| `carcols.dat` | `col` | the colour's index |
| | `car`, `car4` | the car's model name |
| `object.dat` | | the model name |

Values compare field by field as the game parses them (numbers by value, names without regard to case), so
whitespace and formatting differences aren't changes. Output: the default's order, records an entry adds at the end
of their section in entry order (lowest first), then deterministic (FR-007).

**Rationale.** SC-002 asks for modloader's result; its rules make a full map's IDEs (the PS2 set) drop PC's records,
with no option (the spec's clarification).

**Alternatives.** Merging by "lines an entry adds" (the first draft): leaves PC records under a full map's files;
an `ide=replace` option (sa_modern's proposal): not needed once removal follows modloader.

## R4. The cache

**Decision.** `<state dir>/cache/data/<file name>`, plus a listing next to it: the inputs (the game's file and each
entry's, with size, modification time and a 64-bit FNV-1a content hash), the order, and gtasamf's version. FNV-1a,
not SHA-256: it only has to tell a changed file, and the embedded core is built without the SHA-256 code. At start, a listing that
matches is used as it is; otherwise the merge is rebuilt and written (temporary file, then rename). The state dir is
spec 008's (`gtasamf/` next to the user files); the cache is never the game's folder (FR-007).

**Rationale.** Hashing the inputs makes the reuse exact (a changed byte changes the hash); data files are small (the largest, `vehicles.ide`, is tens
of kilobytes; a full map's IPLs aren't merged, R3), so hashing them at start is cheap (SC-004).

## R5. `gta.dat` and the loader lines

**Finding.** `gta.dat` is override only (FR-003). Loader lines (`IDE`, `IPL`, and spec 008's `IMG`, in `.txt` files of
an entry) add files without a `gta.dat`. Spec 008 loads `IDE` lines by calling the game's `LoadObjectTypes` at the
start of `CStreaming::LoadCdDirectory()` (the table's `load_ide` on sa_modern).

**Decision.** When any enabled entry has `IDE` or `IPL` loader lines, the core serves a **generated `gta.dat`**: the
one in effect (the game's, or the highest entry's), with the `IDE` lines inserted after its last `IDE` line and the
`IPL` lines after its last `IPL` line, lowest-priority entry first. It goes through the cache (R4) like a merge. Spec
008's `LoadObjectTypes` call is dropped (the `load_ide` member stays in the table, no longer called).

**Rationale.** The game then loads every file in its own order: IDEs before `CStreaming::Init` (at the first `IPL`
line, which reads the archives' directories: RoSA's `txdp` parents still precede them), IPLs with the others. One
mechanism for both lines and both builds, and FR-004's "named by the gta.dat in use or a loader line" becomes
"named by the generated gta.dat".

**Alternatives.** Keeping the `LoadObjectTypes` call and adding a `LoadScene` call for IPL lines: an extra hook point
for the right moment (after `CStreaming::Init`, before `LoadLevel`'s end), and two mechanisms.

## R6. Files `gta.dat` doesn't name

**Decision.** A new `.ide` or `.ipl` (no file of that name in the game's folders) that neither the `gta.dat` in effect
nor a loader line names isn't served, and `DATA_NOT_LOADED` says so (FR-004). One whose name the game already has
is served by name wherever the game opens it (it's the game's `gta.dat` that names it).

## R7. `.zon`

**Finding.** San Andreas reads no `.zon` files: its zones are in the IPLs' `zone` sections (no `.zon` loader in W).
modloader handles `.zon` for III and Vice City.

**Decision.** `.zon` is classified as a data file, override only; on San Andreas it's never opened, so it's counted
as unused (`DATA_UNUSED`), not served.

## R8. The host check and the host query (sa_modern)

**Decision.** Two additions to the embed interface (contracts/embed-data.md), at the end of
`gtasamf_embed_resources` (its `struct_size` versions them) and one new call:
- `check_entry`: called once per enabled entry when the resource session starts, before the index is built, with
  the entry's folder and its file list. It answers accept, or refuse with a reason. A refused entry contributes
  nothing that start (FR-008).
- `gtasamf_embed_data_source(file, ...)`: where a data file in effect came from (the game, one entry, or a merge of
  which entries), and `gtasamf_embed_entries(...)`: the entries in use, with their folder, name and version (FR-009).

**Rationale.** The session starts before `LoadLevel` on both builds, so the check runs before any data file is opened.
The query reads the session's index snapshot, which doesn't change after start for data files (FR-010).

Retail has no host: there `check_entry` doesn't exist and entries are used as they are.

## R9. Threads and timing

Merges and the cache check run on the main thread at session start, before the game's `LoadLevel` (SC-004: one
second with a warm cache). The index snapshot (spec 008, R7) gets the data keys; the open hook reads it as it does for
loose files.

## R10. sa_modern's side

No new call points: `CFileMgr::OpenFile` already calls `gtasamf_embed_open_path`, and its streaming calls cover the
binary IPLs. sa_modern adds `check_entry` (its SHA-1 disc identity checks) and
its save translation keyed on `gtasamf_embed_data_source` for the map's files. Its copied-over layout keeps working.
