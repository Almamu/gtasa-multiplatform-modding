# Quickstart & Verification: Symbols File Loading on the ASI Path

The runnable validation guide for `003-asi-symbol-loading`. Its in-game section (S1–S8) extends
001's PC procedure (V1–V10) and is the documented procedure Principle VI requires (FR-016).

## Prerequisites

- Everything in [001's quickstart](../001-pc-bootstrap/quickstart.md#prerequisites): the dev shell,
  the VS.NET 2002 toolchain, xwin, your own PC 1.0 US (compact) install and an ASI loader.
- The game's symbols file for that exe: the decomp's download
  (<https://github.com/Almamu/gtasa-windows-matching/releases/download/symbols/gta_sa.symbols.txt>,
  since gtasa-windows-matching#46), or `build/gta_sa.symbols.txt` from a build of its matching build
  (`tools/build.py`). Its build line must show sha256 `23343eaa…2419` and a `revision`.
- For S6 (SC-005): a second symbols file for the same exe, from a build of the decomp's matching
  build at another revision whose symbol count differs. Record both revisions.
- For S3 (SC-003): note the machine (Windows, or wine and its version) in the record.

## Build and automated checks

```sh
# Host tests: parser, table, lookup, the real-output fixture and every damaged form (R10)
cmake --preset host && cmake --build --preset host && ctest --preset host

# PC loader + core (unchanged loader) → build/pc-release/gtasamf.asi, gtasamf-core.dll
cmake --preset pc-release && cmake --build --preset pc-release

# The probe core for S2 (test only): GTASAMF_TEST_SYMBOL_PROBE=ON
cmake --preset pc-symbol-probe && cmake --build --preset pc-symbol-probe
```

Expected: all host tests pass, including the variant guard (no symbols sources in
`gtasamf_embed`) and the ABI tests (ABI still 1.1).

## Install

001's install (the ASI and the core in the ASI loader's folder), plus the game's
`gta_sa.symbols.txt` **next to `gta_sa.exe`** (renamed exe: `<exe name>.symbols.txt`).

## In-game verification (manual procedure S1–S8)

Each row reads `gtasamf\logs\session.log` ([contracts/log-format-delta.md](./contracts/log-format-delta.md)).
"Menu reached" means the game reaches its main menu and quits normally, as in 001.

| # | Setup | Expected |
|---|---|---|
| S1 | Normal install with the symbols file. Launch 10 times (SC-001) | Menu reached each time. `SYMBOLS: state=loaded`, the same `symbols=` count every time, `STARTUP_OUTCOME: ready` |
| S2 | The probe core (`pc-symbol-probe`), 10 launches (SC-002) | Three `SYMBOLS_PROBE … ok` lines each launch (data in [research R9](./research.md)) |
| S3 | `load_ms` of S1's 10 sessions (SC-003) | Every `load_ms` ≤ 100 |
| S4 | Remove the symbols file (SC-004) | Menu reached. `SYMBOLS: state=unavailable reason=missing path=…`, `STARTUP_OUTCOME: ready` |
| S5 | A symbols file whose build line has another sha256 (edit one digit of a copy); then a damaged copy (break line 2); then a 0-byte file; then the file with read permission removed (SC-004) | Menu reached each time. `reason=mismatch` with both hashes; `reason=damaged line=2`; `reason=damaged` (no build line); `reason=unreadable error=…` |
| S6 | The second decomp revision's file for the same exe (SC-005), with the probe core | `state=loaded` with that file's own count; probes `ok` |
| S7 | A copy of the file with `, revision test123` appended to its build line | `state=loaded … revision=test123` |
| S8 | 001's V1–V10 with this branch's core | All pass as recorded in [pc-bootstrap.md](../../docs/verification/pc-bootstrap.md) |

Also record (SC-006): `git diff --stat main -- loader/ include/gtasamf/boundary.h include/gtasamf/embed.h`
is empty.

Record the date, commit, exe hash, symbols file build line, and pass/fail for S1–S8 in
`docs/verification/pc-symbols.md` and in the PR.
