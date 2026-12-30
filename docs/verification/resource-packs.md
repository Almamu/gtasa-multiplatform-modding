# Verification: resource packs (spec 008)

The quickstart scenarios of `specs/008-resource-packs/quickstart.md`, branch `008-resource-packs`.

## Host tests (2026-12-29, Linux x86-64)

`ctest --preset host` passes, as does `ctest --preset embed-linux-x86_64` (27 of 27). The resource
cases, 21 cases with 95 assertions, cover:

- packs: discovery, `pack.ini`, classification and problems (`duplicate`, `name-too-long`,
  `data-file-not-supported`, unknown files), normalised paths
- the priority list: the saved order, new entries at the bottom, vanished entries dropped
- the index: the highest enabled entry wins, conflicts and counts. 10,000 files index in 6.7 ms,
  and readers never see a torn index.
- IMG directories: VER2 entries, with damaged directories rejected
- streaming, against a fake streaming table:
  - an overridden entry keeps its place, grows, leaves its chain and is read from the pack
  - status while reading, and a missing file fails once
  - the buffer grows for a big file
  - player.img by position; added entries go past the archive's end
  - the live remap touches only slots that aren't loading
- loose files: a visual path under the game folder, read-only
- audio: the WAV forms and the `smpl` loop; a real Ogg Vorbis file (`tests/host/data/audio/tone.ogg`);
  the lookup-file keys; a pack's sound served; a track cached as WAV; the loop given to the game
- the session: `PACKS`, `PACK_FOUND`, `PACK_PROBLEM`, `PACK_ORDER`, `PACK_CONFLICT`, `PACK_AUDIO`; the
  saved order; a mod's entry following the mod; a WAV track on an Ogg-only build reported
- the Resource packs page: rows, reordering, the toggle

**2026-12-30: files by name, and modloader's folder** (spec Clarifications 2026-12-30). Packs classify
visual files by name (`player.img/` and `cuts.img/` kept apart), audio by its last folders anywhere. A
name goes to the first registered archive that has it, which the test "a name goes to the first archive
that has it" checks against two archives with the same name. Loose opens match by file name. Also
covered: modloader's folder, `modloader.ini` (profile, priority, ignores, `_ignore`) and the skip when
`modloader.asi` is installed. `ctest --preset host` and `ctest --preset embed-linux-x86_64` pass.

## Retail PC 1.0 build (2026-12-29)

The core builds with MSVC x86 on the Windows 11 laptop (`C:\gtasa-test\amf12`), including
`pc_resources.cpp`, and its host tests pass (19 of 19).

## Pending

R1–R5 and R8 in game on retail (T022, T025, T028, T033, T036, T050). These wait for the laptop, which another
session's runs are using. After that come R6 (scale, T040), R7 (a kind left out, T041) and
sa_modern (T037–T039).
