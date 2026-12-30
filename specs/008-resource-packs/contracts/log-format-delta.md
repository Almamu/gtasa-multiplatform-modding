# Contract: Session Log Additions

Same line format as before (`<time> <LEVEL> [core] EVENT: key=value ...`).

| Event | Level | When | Fields |
|---|---|---|---|
| `PACKS` | INFO | at start, after discovery | `state=available\|off` `folder="..."` `found=N` `kinds=archives,loose,sounds,tracks,ide` (available ones) `unavailable="kind:reason,..."` `modloader=used\|absent\|skipped-modloader-installed` (modloader's folder: read, not there, or left to modloader itself) |
| `PACK_FOUND` | INFO | per entry | `id=... kind=pack\|mod\|modloader name="..." files=N enabled=0\|1 position=N` (modloader mods also `not_served=N`: files gtasamf doesn't serve, counted; an entry with `.img` files also `archives=N archive_shadowed=N`: archives read as containers, and their entries another of its files wins over) |
| `PACK_PROBLEM` | WARN | per problem | `id=... file="..." problem=duplicate\|name-too-long\|data-file-not-supported\|undecodable\|track-format-not-supported\|pak-assumed-genrl\|archive-unreadable\|unknown-archive\|shadowed\|added-unused\|too-big-until-restart` (pak-assumed-genrl: a sound with no known pak folder, used as GENRL's; unknown-archive: a kept-apart archive the game doesn't stream from, `cuts.img`; added-unused: a `player.img/` name player.img hasn't got; undecodable also has `key="..." detail="..."`) |
| `PACK_ORDER` | INFO | at start and on each change | `order="id1,id2,..."` (enabled, highest first) `changed=start\|ui` `applies=now\|partly-at-restart` |
| `PACK_CONFLICT` | INFO | per key several enabled entries have, at start and on change (at most 200 lines, then a count) | `key="name\|infernus.txd"` `winner=id` `others="id,..."` |
| `PACK_SERVED` | DEBUG | each file served from a pack | `key=... id=... kind=archive\|loose\|sound\|track` |
| `PACK_CACHE` | INFO | a track decoded into the cache (builds that play tracks as WAV: sa_modern) | `file="..." ms=N bytes=N` |
| `PACK_ARCHIVES` | INFO | after the game read its archive directories (`LoadCdDirectory()`) | `overridden=N` (archive entries a pack replaces or adds) |
| `PACK_AUDIO` | INFO | at start, with the sounds or tracks kind | `banks=N tracks=N` (from the game's lookup files) `cache=wav\|none` |
| `PACK_IDE` | INFO (WARN when not loaded) | per IDE file a loader line names, before the game reads its archives' directories (once) | `id=... file="txdp.ide" loaded=0\|1` (0: the `ide` kind is unavailable on this build) |
