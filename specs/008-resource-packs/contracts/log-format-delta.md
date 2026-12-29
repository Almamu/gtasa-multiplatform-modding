# Contract: Session Log Additions

Same line format as before (`<time> <LEVEL> [core] EVENT: key=value ...`).

| Event | Level | When | Fields |
|---|---|---|---|
| `PACKS` | INFO | at start, after discovery | `state=available\|off` `folder="..."` `found=N` `kinds=archives,loose,sounds,tracks` (available ones) `unavailable="kind:reason,..."` |
| `PACK_FOUND` | INFO | per entry | `id=... kind=pack\|mod name="..." files=N enabled=0\|1 position=N` |
| `PACK_PROBLEM` | WARN | per problem | `id=... file="..." problem=duplicate\|name-too-long\|data-file-not-supported\|undecodable` |
| `PACK_ORDER` | INFO | at start and on each change | `order="id1,id2,..."` (enabled, highest first) `changed=start\|ui` `applies=now\|partly-at-restart` |
| `PACK_CONFLICT` | INFO | per key several enabled entries have, at start and on change (at most 200 lines, then a count) | `key="infernus.txd"` `winner=id` `others="id,..."` |
| `PACK_SERVED` | DEBUG | each file served from a pack | `key=... id=... kind=archive\|loose\|sound\|track` |
| `PACK_CACHE` | INFO | a track decoded into the cache | `id=... key=... ms=N bytes=N` |
