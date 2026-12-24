# Contract: Session Log Format (005 delta)

Extends the 001–004 log formats. Existing events unchanged.

| Event | Level | When | Fields |
|---|---|---|---|
| `UI` | INFO / WARN | once at start (retail: after the `HOOK` lines; sa_modern: in `gtasamf_embed_start`, from the host struct's `rw`) | `state=available renderer=rw-im2d label="<version or commit>"` or `state=unavailable reason=<why>` |
| `HOOK` | as 004 | the two new after-targets | `point=menu …` (`?DrawFrontEnd@CMenuManager@@QAEXXZ`), `point=input …` (`?UpdatePads@CPad@@SAXXZ`), with `kind=after` |
| `UI_OPEN` / `UI_CLOSE` | INFO | the UI opens or closes | `by=key|click|menu-closed|window` |
| `UI_PANEL_FAULT` | ERROR | a panel's draw failed (once per panel) | `panel="<title>" owner=<owner> fault=<…> action=disabled` |
| `UI_STATS` | INFO | at stop, if the menu was drawn at least once | `menu_frames=<n> notice_frames=<n> ui_frames=<n> avg_us=<n> max_us=<n>` (SC-001: `menu_frames` = `notice_frames`) |

Unavailable reasons: `symbols-unavailable`, `symbol-missing <name>` (retail), `hook-refused <point>`,
`rw-table-missing` (sa_modern), `rw-api-incomplete <member>`, `atlas-failed`.
