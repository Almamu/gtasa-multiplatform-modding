# Contract: The Decompilations' Enum Dump

What each decompilation's `tools/export-enums.py` writes (research R3). gtasamf's import reads
it; nothing else in gtasamf depends on the decomps' source layout.

```text
# enums <project>, <build>, revision <git rev-parse HEAD>[-dirty]
<enum>\t<enumerator>\t<value>\t<header>\t<origin>
...
```

- UTF-8, LF line endings, one entry per line, fields separated by one tab.
- `<build>`: `pc-1.0`, `android-2.10` or `ps2`.
- `<enum>`: the enum's name (`eWeaponType`); `@` and the first enumerator for an anonymous enum
  (`@RADAR_SPRITE_NONE`); `#` and the macro's name for a `#define` (`#NUM_GANGS`; the enumerator
  field then repeats the name). A class-scoped enum is `Class::eName`.
- `<value>`: decimal, signed 32-bit, the value the compiler gives (expressions and implicit
  increments resolved).
- `<header>`: the path under the project's source root.
- `<origin>`: `original`, or `invented` where the project marks the name as not the game's (PC
  `// real name unknown`, PS2 "name invented").
- Entries are in source order within an enum; enums in header path order.
- Every enum the project's headers define is written, and every `#define` whose value is an
  integer constant. Choosing is gtasamf's job (`api/game-values.sets`).
- Android writes it from the DWARF (`tools/dwarf2h.py`'s reader), so its names and values are the
  original binary's. Its model IDs are `#define`s (`#MODEL_…`).
