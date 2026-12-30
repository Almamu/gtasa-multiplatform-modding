# Quickstart: Validating Resource Packs

Records go in `docs/verification/resource-packs.md`. "Both builds" = retail PC 1.0 (laptop) and
sa_modern (Linux x86-64 on Xvfb, then Windows x64).

## R1. A texture pack shows (US1, SC-001)

A pack with `cars/infernus.txd` (a recoloured Infernus, by name: any folder) and `hud.txd` (a changed HUD texture): start a new
game and spawn an Infernus. **Expect** both replacements on screen; `PACKS`, `PACK_FOUND`,
`PACK_ORDER` in the log; the game's files' hashes unchanged after quitting (SC-005).

## R2. Priority (US2, SC-002)

Two packs with different `infernus.txd`: the higher one's shows. Move the other up in the window, get
the car to reload (drive away and back). **Expect** the other one's; `PACK_CONFLICT key="name|infernus.txd"`
names the winner each time; the order survives a restart.

## R3. Live, and what waits (US3)

Disable the pack in game: the Infernus reloads with the original texture; the HUD keeps the pack's
until restart, and the window says so.

## R4. One sound, one track (FR-002b)

A pack replacing one GENRL sound and one radio track (`radio/CH/Track_001.ogg`), and a second
pack replacing a different sound of the same bank. **Expect** both sounds replaced, the track played
in the pack's version (and `PACK_CACHE`), the rest of the bank and station unchanged.

## R5. A mod's files (US4)

A mod with `resources/infernus.txd`: shown while the mod is on, gone when it's off (or faults).

## R6. Scale (SC-003)

10 packs, 10,000 files in total (generated copies): start time and average frame time against no
packs. **Expect** ≤ 3 s and ≤ 1 ms more.

## R7. Unavailable kinds (FR-013)

On a test core with one symbol of a kind left out, that kind is `unavailable` in `PACKS` and the
window, and the others still work.

## Host tests

`ctest --preset host`: discovery, priority, conflicts, case and names, data files ignored, mods'
entries, the snapshot under concurrent readers, IMG directories, audio keys, WAV and Ogg decoding,
the streaming rewrite against a fake table.

## R8. modloader's folder (FR-016)

A modloader mod as downloaded (`modloader/<mod>/` with its `.dff`/`.txd` in its own folders, a `.cs`
script and a readme), a `modloader.ini` giving it priority 80 and ignoring another mod, and modloader
itself **not** installed. **Expect** the mod's car in game; `PACKS ... modloader=used`; `PACK_FOUND
id=modloader:<mod> kind=modloader ... not_served=2`; the ignored mod listed off; the window's
"modloader" tag. Then put `modloader.asi` in the game folder: **expect** `modloader=skipped-modloader-installed`
and no `modloader:` entries (modloader loads them itself).

**With RoSA Evolved** (T057; `C:\gtasa-test\rosa1-game`, a copy of the retail test game without its mods,
RoSA's `modloader/` folder as shipped, modloader not installed): **expect** `PACK_FOUND
id=modloader:RoSA Project Evolved ... archives=9`, `PACK_IDE ... file="txdp.ide" loaded=1`, `PACK_ARCHIVES
overridden=` in the thousands, the opening scene's textures RoSA's against the baseline screenshot, and the
hashes of `models\gta3.img`, `gta_int.img`, `player.img`, `data\gta.dat` and `models\generic\vehicle.txd`
unchanged after quitting. Offline first: `GTASAMF_REAL_MODLOADER_DIR=<rosa>/modloader` with the host
test `packs: a real modloader folder` (research R13).
