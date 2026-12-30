# Contract: The Resource Packs Page

A page in gtasamf's window, next to Mods.

- **Top line**: the file kinds and their availability on this build (`archives`, `loose`, `sounds`,
  `tracks`: available / unavailable, with the reason on hover).
- **The list**, highest priority first. Each row: a drag handle, an on/off checkbox, the name (from
  `pack.ini` or the folder; a mod's row shows the mod's name and a "mod" tag), the folder, and
  "N files, M overridden by packs above". A row with problems (duplicate names, names too long, data
  files) shows a warning icon; expanding the row lists them and the overridden files.
- **Reordering** by drag, or with up/down buttons (keyboard and pad). A change is saved at once.
- **After a change in game**: a line under the list says what applied now (textures and models as
  they reload, sounds at their next play, tracks at their next start) and what waits for the next
  start (once-loaded files, a file bigger than the streaming buffer), until the next start.
- A mod's row is greyed out while its mod is disabled (its files aren't used, FR-010).
- A modloader mod's row (FR-016) has a "modloader" tag, its folder as `modloader/<folder>`, and under
  its counts "N other files (scripts, data files...) aren't served" when it has such files.
- **Empty**: "No resource packs. Put pack folders in <folder>."
