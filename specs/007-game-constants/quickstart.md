# Quickstart: Validating the Game Values

Each scenario names what it proves. Records go in `docs/verification/game-values.md`.

## G1. Import is reproducible (US4, SC-004)

1. In each decomp, at the revision `api/game-values.tsv` records:
   `tools/export-enums.py -o <scratch>/<build>.enums`.
2. `cmake -DPC=… -DANDROID=… -DPS2=… -DVERSION=1.1 -P cmake/ImportGameValues.cmake`
3. **Expect**: `git diff --exit-code api/game-values.tsv` passes; the report lists eCheat and the
   HUD colours as left out, and PS2's radio-station difference.

## G2. A released name can't silently go (US4)

In a scratch copy of the PC dump, delete `WEAPONTYPE_AK47` and change `PEDTYPE_GANG2`'s value;
run the import. **Expect**: it fails, naming both, and writes nothing.

## G3. Bindings are in step (FR-005, FR-010)

`ctest --preset host -R host_interface_drift` passes: the C headers, the Rust modules, the core's
table and `docs/api/game-values.md` equal a fresh generation.

## G4. Conformance, every language (US1, US3, FR-012)

`ctest --preset host` runs the conformance mods against the fake backend. Each checks, through its
own language's bindings: one sample entry per set; `MODEL_INFERNUS` = 411; a missing name gives
nil / undefined (scripts); `list("WeaponType")` has 59 entries from `WEAPONTYPE_UNARMED` to the
last; `name("WeaponType", 30)`; an alias's value names the first entry; an unknown value gives no
name. **Expect**: every conformance mod `fail=0`.

## G5. Script memory (US2, SC-003)

The test harness runs a Lua mod and a JavaScript mod that read nothing, then the same mods reading
one model ID, and logs each instance's linear-memory size. **Expect**: the difference is under
4 KB; the first model read takes under 1 ms on the laptop (retail run, session log timing).

## G6. Achievements without its own tables (FR-013, SC-001)

Achievements uses the exported stat names and `GANG_GROVE`; no `STAT` table in its source.
**Expect**: the host tests' Achievements checks pass, and on sa_modern Linux (006's M2 run) ACH06
still unlocks.

## G7. Same values on retail and sa_modern (SC-002)

Run the conformance mods on retail PC (laptop) and on sa_modern (Linux, Windows).
**Expect**: `fail=0` on each, the same samples checked on both.
