# Contract: Session Log Additions (spec 009)

Same line format as spec 008's (`<time> <LEVEL> [core] EVENT: key=value ...`).

| Event | Level | When | Fields |
|---|---|---|---|
| `PACKS` | INFO | as before | `kinds=` gains `data` and `ipl` (binary IPLs) when available |
| `PACK_REFUSED` | WARN | per entry the host's check refused, at start | `id=... reason="..."` |
| `DATA_FILE` | INFO | per data file an entry supplies, at start | `key="name\|handling.cfg"` `from=entry\|merge` `ids="id1,id2"` (highest first) `cache=hit\|built\|none` |
| `DATA_CONFLICT` | INFO | per record two copies changed differently (at most 200 lines, then a count) | `key="name\|handling.cfg"` `record="infernus"` (the key as compared, lower case; a sectioned file's `objs:400`) `winner=id` `others="id,..."` |
| `DATA_DROPPED` | INFO | per copy that removed the game's records from a merge | `key=...` `id=...` `dropped=N` |
| `DATA_LINE` | WARN | per line a merge couldn't read | `key=...` `id=...` `file="..."` `line=N` |
| `DATA_NOT_LOADED` | WARN | per new `.ide` or `.ipl` no gta.dat or loader line names | `id=...` `file="..."` |
| `DATA_UNUSED` | INFO | per data file the game never opens on this build (`.zon` on San Andreas) | `id=...` `file="..."` |
| `DATA_GTA_DAT` | INFO | at start | `from=game\|entry\|generated` `id=...` (the entry's, when from it or the base of a generated one) `ide_lines=N` `ipl_lines=N` |
| `PACK_SERVED` | DEBUG | as before | `kind=` gains `data` and `merged` |

`PACK_PROBLEM`'s `data-file-not-supported` is now only for the kinds this spec leaves out (`main.scm`, `nodes*.dat`,
`.rrr`, cutscenes). `PACK_IDE` (spec 008) goes away: its files are in the generated gta.dat (`DATA_GTA_DAT`).
