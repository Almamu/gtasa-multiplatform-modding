# Research: Symbols File Loading on the ASI Path

Decisions for [plan.md](./plan.md). Each records the decision, why, and what else was weighed.
Reference decomp revision: gtasa-windows-matching `2e96fa9bc6f8` (its README "Modding: the symbols
file" and `tools/linksymbols.py`).

## R1. Where the file is, and what it's called

**Decision**: next to the running executable, named after it: the directory and file stem of
`GetModuleFileNameW(NULL)` plus `.symbols.txt` (`gta_sa.exe` → `gta_sa.symbols.txt`). A renamed
exe (`gta-sa.exe`) looks for `gta-sa.symbols.txt`. The path is kept as UTF-16 internally and
logged as UTF-8, as 001 does for the exe path, so non-ASCII game folders work.

**Rationale**: it is exactly where and how the decomp's `linksymbols.py` writes it (`<exe without
.exe>.symbols.txt`, next to the exe), so a player copies the decomp's file next to their exe
unchanged. Following the exe's real name also keeps two exes in one folder apart.

**Alternatives**: a fixed `gta_sa.symbols.txt` (wrong for a renamed exe); a path next to the core
DLL or under `gtasamf\` (the file belongs to the game's build, not to gtasamf: spec
clarification); a configured path (FR-002 asks for none).

## R2. Accepted grammar

**Decision** (full grammar in [contracts/symbols-file-format.md](./contracts/symbols-file-format.md)):
- Lines end in LF or CRLF; one UTF-8 byte order mark at the very start is skipped.
- The first line that isn't empty is the build line: `# <exe> <arch> <format>, base 0x<hex>,
  fixed|relocatable, sha256 <64 hex>`, then any number of further `, <key> <value>` fields.
  Unknown fields are accepted and ignored; `revision <value>` is recognised and logged.
- Every later line is empty (only spaces, tabs, CR), a comment (`#` in the first column), or a
  symbol: 1–16 hexadecimal digits (either case, no `0x`), exactly one space, a name of 1–1024
  bytes with no space, tab or control byte, and optionally a tab followed by anything (the
  readable form, ignored).
- Anything else makes the file damaged, with its line number.

**Rationale**: it is what `linksymbols.py` writes (`f"{address:0{width}x} {name}"`, width 8 or 16,
then `\t<readable>`), with tolerance only where a player's copy can differ without being wrong:
CRLF (a Windows download or git checkout), a BOM (an editor), and fields appended to the build line
(the `revision` field of gtasa-windows-matching#46 and sa_modern#5810). Strict everywhere else,
because one misread line could give a wrong address (FR-006).

**Alternatives**: any whitespace as separator (accepts files the decomp never writes); rejecting
unknown build-line fields (every file breaks the day #46 lands); reading the readable column
(names with spaces; not the linker's name).

## R3. What the build line is checked for

**Decision**: the SHA-256 must equal the running exe's (FR-005), and `base` and the placement are
used for addresses (R4). The exe name, architecture and format are logged, not checked.

**Rationale**: equal SHA-256s mean the same executable, so its name, architecture and format
can't differ in any way that matters; checking them as well adds failure modes (a renamed exe)
and no safety.

**Alternatives**: also requiring `i386 PE` (redundant with the hash); matching the exe name
(breaks renamed exes for nothing).

## R4. Addresses in the running process, and the image range

**Decision**: the running image is the main module: `base = GetModuleHandleW(NULL)`, `size =`
the PE header's `SizeOfImage` (read from memory, never written). For `fixed`, an address is used as
written; for `relocatable`, it moves by `actual base - build line base`. Every symbol's resulting
address must lie in `[base, base + SizeOfImage)`, or the file is damaged (FR-006). On x86, a
relocated address that doesn't fit 32 bits is out of range.

**Rationale**: the ASI path runs inside the game's own process, whose main module is the exe the
hash was taken from. `SizeOfImage` bounds every section the linker placed symbols in. Retail 1.0
is `fixed` at 0x400000, so the adjustment is zero there.

**Alternatives**: checking each section's bounds (finer, but symbols in the headers or between
sections are legitimate linker output); trusting the file's base without the module (a
relocatable exe would be wrong).

## R5. Duplicates and ambiguity

**Decision**: identical lines (same name, same address) collapse into one symbol. A name at two or
more different addresses is **ambiguous**: kept, counted, and a lookup of it returns `ambiguous`.
Several names at one address are all found.

**Rationale**: the decomp documents both cases (statics of one name in different objects;
constructor variants and folded functions at one address). Rejecting the file for an ambiguous
static would lose the other 25,000 symbols for nothing; returning either address would be a guess.

## R6. Size limit, memory and time

**Decision**: the file may be at most **16 MiB**; a larger one is damaged and isn't read past the
limit. The table keeps only names and addresses (not the readable column): one contiguous name
buffer plus a sorted array of `{name offset, name length, address, flags}`. Budgets:
- memory: ≤ 4 MiB for real files (up to 35,000 symbols, which covers the clang exe's 32,446);
  for any accepted file, at most the names' own bytes plus 24 bytes a symbol (never the readable
  column), so a 16 MiB file is bounded by about 16 MiB + its symbol array;
- time: ≤ 100 ms for find + read + parse + sort + checks (SC-003), measured as `load_ms` in the
  log on the verification machine.

**Rationale**: real files are 2–3 MB (24,927 symbols for the matching build, 32,446 for the clang
exe, with the readable column); 16 MiB leaves 5× headroom and caps memory and start-up time. The
name buffer for ~25,000 decorated names is about 1 MB, the array about 0.4 MB.

**Alternatives**: no limit (unbounded start-up on a corrupt or wrong file); a hash map (more
memory, no gain at this size: a binary search is ~15 comparisons).

## R7. When the file is loaded, and fault versus damaged

**Decision**: in the PC DLL's start sequence, after `BUILD_DETECTED` and only for a `supported`
build, before `STARTUP_OUTCOME`. Every way the file can be wrong (missing, unreadable, too big,
mismatched, damaged) is a **result** (`SYMBOLS: state=unavailable reason=…`) and the outcome stays
`ready`. Only an exception or SEH fault escaping the load is a **fault**, handled by 001's guard:
`STARTUP_OUTCOME: failed reason="internal fault …"`.

**Rationale**: FR-012 and FR-014 then don't overlap: a bad file is expected input, a fault is a
core bug. Loading before the outcome means `ready` already implies the symbols state is known.
Reading a file is allowed where `start` may run under the loader lock (001 already hashes the exe
there).

## R8. Where the code lives (layering and variants)

**Decision**:
- `core/common/symbols_file.{h,cpp}`: the pure parser (bytes in, build line + symbols or an error
  with a line number out). No OS calls; host-tested.
- `core/common/symbol_table.{h,cpp}`: the table and lookup (found / missing / ambiguous /
  unavailable). Host-tested.
- `core/platform/windows/symbols_win32.{h,cpp}`: finds the file (R1), reads it within the limit,
  gets the module base and `SizeOfImage` (R4).
- `PlatformServices` gains `load_symbols(const Identification&)`; `CoreSession` owns the
  `SymbolTable` and logs `SYMBOLS`. The embedded backend returns "not applicable" and logs
  nothing.
- These sources are in the DLL's source list only. `CheckVariantSources.cmake` gains a rule:
  `symbols_file`/`symbol_table`/`symbols_win32` must not be in `gtasamf_embed`.

**Rationale**: Principle III (platform knowledge in the backend), VI (portable logic host-tested),
and spec 002's clarification that the embedded core uses no addresses.

## R9. The known-value probe (SC-002)

**Decision**: a test build option `GTASAMF_TEST_SYMBOL_PROBE=ON` builds a core that, after
loading, looks up three data by linker name, reads them (read-only) and logs `SYMBOLS_PROBE`
with each value and `ok`/`mismatch`. The data, from the decomp's source at the reference revision:

| Datum | Source | Expected |
|---|---|---|
| `CPedGeometryAnalyser::ms_fPedNominalRadius` (`?ms_fPedNominalRadius@CPedGeometryAnalyser@@2MA`) | `src/Game/Peds/PedGeometryAnalyser.cpp:39` | float 0.35 |
| `gfFireFrequencyVariations` (`?gfFireFrequencyVariations@@3PAMA`) | `src/Game/Audio/AEFireAudioEntity.cpp:12` | float[5] {1.16, 1.08, 1.0, 0.92, 0.84} |
| `CPedAcquaintanceScanner::ms_iAcquaintanceScanPeriod` (`?ms_iAcquaintanceScanPeriod@CPedAcquaintanceScanner@@2HA`) | `src/Game/Peds/PedIntelligence.cpp:116` | int 500 |

The linker names are the decomp symbols file's spelling. Release builds don't contain the probe.

**Changed 2026-12-23 (S2 in game)**: the first datum was `CRenderer::ms_lodDistScale` (1.2 in the
exe's `.data`), but in game it read 1.8 in every run: the game sets it from the player's draw
distance before the ASI loader (`dinput8.dll`, loaded with DirectInput) loads the core. The address
was right (the file holds 1.2 there); the datum wasn't unchanged at that point. Replaced by
`ms_fPedNominalRadius`, written only by ped tasks during play (and restored after).

**Rationale**: all three are statically initialised in the exe's data, so they hold these values
when the ASI loads (nothing before the main menu writes them); reading them proves name → address is right without
calling game code. The decomp's own journal checked the first two the same way. Test-only, like
002's fault options, so a release core reads no game memory it doesn't need.

**Alternatives**: calling a game function (`CGeneral::LimitRadianAngle`: executes game code at
load, under the loader lock); always-on probe (a release core reading data it doesn't use).

## R10. Test fixture from real decomp output (FR-015)

**Decision**: `tests/host/data/symbols/` holds a sample of a real `gta_sa.symbols.txt` from the
decomp's matching build at the reference revision: its build line and a few hundred symbol lines
(including ambiguous names, several names at one address, and readable columns), names and
addresses only. A `README.md` beside it records the source project, revision and how it was cut.
Damaged variants are generated by the tests from it (CRLF, BOM, extra build-line field, a bad
line N, no build line, out-of-range address, oversize).

**Rationale**: proves the parser against what the decomp's tool actually writes, not our reading
of its README. No game code or data is in it (Legal constraint).

## R11. Provenance (Principle III)

**Decision**: the build line is logged as the file states it; when it carries a `revision` field
(gtasa-windows-matching#46, sa_modern#5810), the `SYMBOLS` line carries `revision=` too.
Files written before #46 (merged 2026-12-23) have none, and the log shows `revision=none`.

**Rationale**: the core can only record what the file says. Principle III's revision requirement
is met by the decomp's format once #46 lands; the file itself is reviewed and regenerated in the
decomp's repository, where it is generated. Recorded in the plan's Complexity Tracking.

## R12. Proving the loader and ABI are unchanged (SC-006)

**Decision**: the verification record lists `git diff --stat main -- loader/ include/gtasamf/boundary.h
include/gtasamf/embed.h` (empty), and the ABI stays 1.1 (`GTASAMF_ABI_MINOR` unchanged, checked
by the existing ABI host tests).

**Rationale**: nothing in the loader needs to know about symbols; the core finds the file itself
from the exe path.
