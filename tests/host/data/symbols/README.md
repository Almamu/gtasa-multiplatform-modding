# Symbols file fixture

`gta_sa.sample.symbols.txt` is a sample of a real symbols file, for the parser and table tests
(spec 003 FR-015, research R10). Names and addresses only: no game code or data.

- **Source**: gtasa-windows-matching's `symbols` release,
  `https://github.com/Almamu/gtasa-windows-matching/releases/download/symbols/gta_sa.symbols.txt`,
  downloaded 2026-12-23: the matching build's `build/gta_sa.symbols.txt`, written by its
  `tools/linksymbols.py`.
- **Its build line** (kept unchanged): retail compact 1.0, sha256 `23343eaa…62419`, revision
  `ea41f44e753c5fc22fce41bf5ec6ef0f038582de`.
- **Full file**: 27,353 symbols (27,354 lines), sha256
  `2082181fffe95e2f1452b22c22ff72d27195f712fef2a2c1773cfccbf22c7985`. That download has no readable
  column; the tests add one where they need it.
- **Cut** with:

  ```sh
  { head -1 gta_sa.symbols.txt
    tail -n +2 gta_sa.symbols.txt | awk 'NR<=200 || NR%200==0 || $2 ~ /^(half|INF|DblMax|\?SetCompAlphaCB@@YAPAURpMaterial@@PAU1@PAX@Z|\?gfFireFrequencyVariations@@3PAMA|\?ms_lodDistScale@CRenderer@@1MA|\?ms_iAcquaintanceScanPeriod@CPedAcquaintanceScanner@@2HA|\?ms_fPedNominalRadius@CPedGeometryAnalyser@@2MA|rwFPUCtrl)$/' \
      | sort -u -k1,1 -k2,2
  } > gta_sa.sample.symbols.txt
  ```

  That keeps the first 200 symbols, every 200th after them, the last (`rwFPUCtrl`, 0x00caf000),
  the probe data of research R9, and four names the file lists at several addresses (`half`,
  `INF`, `DblMax`, `?SetCompAlphaCB@@YAPAURpMaterial@@PAU1@PAX@Z`): 350 symbols.

# Game manifest fixture

`gta_sa.sample.modding.txt` is a sample of a real SDK v1 game manifest, for the parser and table
tests (spec 010 FR-014). Names and addresses only: no game code or data.

- **Source**: gtasa-windows-matching's `build/gta_sa.modding.txt` at revision
  `7e0046c968d25a32f5c5fb56305fc1db06096066`, written by its `tools/game_manifest.py` (the file
  its `symbols` release has published since `454958b00`).
- **Its `[manifest]` and `[abi]` sections** (kept unchanged): retail compact 1.0, build_id
  `23343eaa…62419`, `relocatable=false`, `image_base=0x400000`, source_revision
  `7e0046c968d25a32f5c5fb56305fc1db06096066-dirty`.
- **Full file**: 35,904 symbol records, sha256
  `59409068c99996e81e4ffe90f4bf4be030f61b1e085fb0b619e3bc1d47adbc5f`. The export writes no `key=`
  attributes; the tests add one where they need it.
- **Cut** with: the `[manifest]`, `[abi]` and `[symbols]` header lines unchanged, then the first
  200 `symbol` records, every 200th after them, the records of the 98 decorated names the core
  looks up (`GTASAMF_SYMBOL`'s second argument in `core/`), and the records of two names the file
  lists at several RVAs (`?CustomPipeReinstanceCB@@YAHPAXPAURwResEntry@@P6AH0PAURxD3D9ResEntryHeader@@H@Z@Z`,
  `?GetFXMatEnvTexture@@YAPAURwTexture@@PAURpMaterial@@@Z`): 409 records.
