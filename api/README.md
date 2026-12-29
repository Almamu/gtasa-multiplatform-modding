# api/: the mods' interface, defined once

| File | What | Edited by |
|---|---|---|
| `host-interface.json` | The host interface: functions, events, constants, structures, its version (spec 006) | hand |
| `game-values.sets` | Which of the game's enums and defines mods get, as which sets (spec 007) | hand |
| `game-values.tsv` | The game's values: every set and entry with its value, the game's name and the version that added it | `cmake/ImportGameValues.cmake` only |
| `game-values.overrides` | (only if ever needed) a value no decompilation has yet, with its reason | hand, constitution III |

Everything else is generated from these by `cmake/GenerateHostInterface.cmake` (which includes
`GenerateGameValues.cmake`): the guest headers (`include/gtasamf/mod/`), the Rust crate's modules,
the Lua and JavaScript bindings, the core's tables and the references in `docs/api/`. The CTest
`host_interface_drift` fails when a committed output differs from a fresh run:

```sh
cmake -DDEF=api/host-interface.json -DOUT=. -P cmake/GenerateHostInterface.cmake
```

## Updating the game's values from the decompilations

The values come from the decompilations, never by hand: each one's `tools/export-enums.py` writes
its enums and defines with its revision, and the import keeps what PC and Android agree on.

1. Export each build's enums, at the revisions to import from:
   - **PC** (gtasa-windows-matching): `tools/export-enums.py -o pc.enums`.
   - **Android** (gtasa-android-matching): `make split && sh build/split/link.sh`, then
     `tools/export-enums.py -o android.enums` (from the original's DWARF; no game files needed).
   - **PS2** (gtasa-ps2-matching): `tools/export-enums.py -o ps2.enums`.
2. Import, giving the interface version the new entries arrive in:
   ```sh
   cmake -DPC=pc.enums -DANDROID=android.enums -DPS2=ps2.enums -DVERSION=1.1 \
         -DREPORT=report.txt -P cmake/ImportGameValues.cmake
   ```
   It writes `game-values.tsv` only if nothing is wrong. Under a minute.
3. Read the report:
   - `differs` and `missing in gtasa-…-matching`: values left out because PC and Android don't
     agree on them. A value missing from one tree is a gap in that tree: file it there (as
     gtasa-android-matching#2917), don't paper over it here.
   - `ps2 differs`: PS2 isn't a supported build yet; these show what changes when it is.
4. Regenerate the bindings (the command above) and commit `game-values.tsv` with them.

**When the import fails**:
- *"was released and isn't in the dumps any more"*: a decompilation renamed or dropped a name mods
  may use. Add `keep <entry> = <new entry> : <reason>` to its set: the old name stays, deprecated,
  with the same value (constitution V).
- *"was released as X and is now Y"*: a released value changed. That's a decompilation bug or a
  misreading; it's never fixed by changing what mods see.
- *"both spell as"*: two of a set's names give one spelling; give one a `rename <game name> <entry> :
  <reason>`.
- *"isn't in the PC dump"*: a set's source was renamed in the decompilation; update `from`.

To add a set, add it to `game-values.sets` (contract: `specs/007-game-constants/contracts/
game-values-definition.md`) and import with the next minor version.
