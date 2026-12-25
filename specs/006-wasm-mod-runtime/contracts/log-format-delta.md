# Contract: Session Log Format (006 delta)

Extends the 001–005 log formats. Existing events unchanged.

| Event | Level | When | Fields |
|---|---|---|---|
| `MODS` | INFO/WARN | once at start, after `UI` | `state=available runtime=wamr-2.4.6 api=1.0 languages=c,cpp,rust,lua-5.5.1,quickjs-ng-0.19.0 dev_mode=on\|off folder="<path>" found=<n>` (WARN when dev_mode=on) or `state=unavailable reason=<why>` |
| `MOD_FOUND` | INFO | per folder | `id=<id> name="<name>" version=<v> api=<maj.min> kind=compiled\|lua\|javascript` |
| `MOD_REJECTED` | WARN | a check failed | `id=<id or folder> reason="<why>"` |
| `MOD_LOADED` | INFO | instantiated and `on_loaded` returned | `id=<id> load_ms=<n> memory_kib=<n> source=module\|loose` |
| `MOD_ENABLED` / `MOD_DISABLED` | INFO | the player toggled it | `id=<id> by=player\|fault` |
| `MOD_FAULT` | ERROR | a trap, an instruction limit, a fatal argument, a native fault | `id=<id> in=<callback or host function> fault="<what>" action=disabled` (once per mod per session) |
| `MOD_LOG` | per level | `gtasamf_log` | `id=<id> <the mod's text>` (rate-limited: 100 lines/s per mod) |
| `MOD_CAPABILITY` | INFO | once at start | `<capability>=available\|unavailable` per capability |
| `MOD_STATS` | INFO | at stop, per mod that ran | `id=<id> frames=<n> avg_us=<n> max_us=<n> faults=<n>` |
| `MOD_UNLOADED` | INFO | after `on_unloading` | `id=<id>` |

`HOOK` lines (004/005) gain `kind=replace` for the gang-war replace hooks (research R9, FR-023).
Every retail `HOOK` line names a function from the symbols file; none patches inside a function.
