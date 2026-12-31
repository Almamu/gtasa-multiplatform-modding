# Contract: The Host's Check and Query (embed interface, since gtasamf 0.6)

Adds to spec 008's [embed-resources.md](../../008-resource-packs/contracts/embed-resources.md) and
`include/gtasamf/embed.h`. Both are optional for a host; retail has neither.

## The check: `gtasamf_embed_resources.check_entry`

A new member at the end of `gtasamf_embed_resources` (a host built with an older header passes the smaller
`struct_size` and has none):

```c
/* Since gtasamf 0.6, spec 009. Optional: NULL (or an older struct_size) and every entry is used.
 * Called once per enabled entry when the resources session starts (before the game opens its data files), on the
 * thread that starts the core. files: count UTF-8 paths, relative to folder. Return 1 to accept; 0 to refuse,
 * with a UTF-8 reason in reason[cap] (NUL-terminated), shown in the window and the session log. */
gtasamf_i32 (*check_entry)(const char *folder, const char *const *files, gtasamf_u32 count,
                           char *reason, gtasamf_u32 cap);
```

- `folder` is the entry's folder, absolute, UTF-8 (`<user dir>/resourcepacks/PS2 (your disc)`).
- `reason` is UTF-8, at most `cap` bytes with its NUL (the core passes 256); a longer one is cut at a character's
  boundary. The window shows it next to the entry, as the host wrote it, for the whole session (it's that start's
  verdict); the session log has it on the entry's `PACK_REFUSED` line.
- A refused entry contributes nothing that start: no assets, no data files. It stays enabled in the saved list.
- The host may read the files (sa_modern hashes the disc's).

## The query: which entries, and where each data file came from

```c
/* Since gtasamf 0.6, spec 009. The entries in use this start (enabled, not refused), highest first. Writes up to
 * cap of them to out; returns how many there are. Strings are the core's until it stops. */
typedef struct gtasamf_embed_entry {
  gtasamf_u32 struct_size;   /* sizeof(gtasamf_embed_entry) as the host passes it */
  const char *id;            /* the list's id: a pack's folder name ("PS2 (your disc)"), "mod:<id>", "modloader:<folder>" */
  const char *folder;        /* absolute, UTF-8 */
  const char *name;          /* pack.ini's name, else the folder's */
  const char *version;       /* pack.ini's version, else "" */
} gtasamf_embed_entry;
gtasamf_u32 GTASAMF_CDECL gtasamf_embed_entries(gtasamf_embed_entry *out, gtasamf_u32 cap);

/* Where the data file file in effect came from: a file name ("LAn.ide") or the game's relative path as gta.dat or
 * the game writes it ("DATA\MAPS\LA\LAn.ide", "DATA\GTA.DAT"); either way its file name is looked up, without
 * regard to case:
 *   0: the game's; 1: one entry's (ids[0]); 2: a merge (ids: the entries merged, highest first).
 * -1 when no data file of that name is known. Writes up to cap ids, the core's strings. */
gtasamf_i32 GTASAMF_CDECL gtasamf_embed_data_source(const char *file, const char **ids, gtasamf_u32 cap,
                                                   gtasamf_u32 *count);
```

- Both answer from the start's snapshot: data files don't change while the game runs (FR-010).
- Callable any time after `gtasamf_embed_start` returns; before it, or with the resources unavailable, they answer
  0 and -1.

## Paths

The path the host passes to `gtasamf_embed_open_path` is the game's own, relative to `game_dir`, as `gta.dat` or the
game's code writes it (`DATA\MAPS\LA\LAn.ide`, `DATA\GTA.DAT`), with either separator and any case. The core
matches data files by its file name (contracts/data-files.md). sa_modern's PS2 code that renames gta.dat's lines to
`PS2:` names goes away when the PS2 set is a pack.

## What sa_modern does with them (its side, for reference)

- `check_entry`: its SHA-1 identity checks of the PS2 disc's files; a mixed PC and PS2 set is refused with its
  message.
- `gtasamf_embed_data_source("gta.dat", ...)` and the map's IDEs: its save translation knows the map in effect.
- `slot_for_name` answers `.ipl` names: for a streamed IPL no archive has (the PS2 map's own), a new IPL slot, as
  `LoadCdDirectory` makes one (`CIplStore::AddIplSlot` + `RESOURCE_ID_IPL`). It's asked only for names no archive
  has; a pack's IPL named like an archive's entry replaces that entry without it (research R2).
- `load_ide` is no longer called from 0.6; sa_modern drops its implementation when it moves to 0.6.

## Versioning

A MINOR addition to the embed ABI (constitution V): new members at the end of a `struct_size`-versioned struct and
new calls. `docs/embedding.md` gets a "Since 0.6" section.
