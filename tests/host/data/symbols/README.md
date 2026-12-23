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
