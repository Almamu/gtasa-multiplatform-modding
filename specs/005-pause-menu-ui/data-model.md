# Data Model: Pause-Menu Notice and the Framework's UI

## Notice

| Field | Rule |
|---|---|
| label | `GTASAMF_CORE_VERSION` if not empty, else `GTASAMF_CORE_REVISION` (short commit) (R8) |
| text | `gtasamf <label> - F10 or click to open` (ASCII: ImGui's built-in font has no em dash; when too wide the hint goes first, then the label is shortened) |
| position | bottom-left of the menu's area (the whole screen, or the box a host gives with `gtasamf_embed_menu_area`: sa_modern's 4:3 menu on a wider screen), a margin of 1.5% of the area's height from its left and bottom edges |
| keep-out | the notice's rectangle stays within the left 30% of the screen width and the bottom 12% of its height, so it never meets the menus' centred item column (30%–70% of the width) or their bottom-centre prompts ("Atrás"), as both menus lay them out (003/004 screenshots); a label too long for that box is shortened |
| visible | only while the game's menu (pause or start-up) is drawn (R2) |

## UiState

| Field | Rule |
|---|---|
| available | false after any `UI … state=unavailable` |
| open | toggled by F10 or a click on the notice; forced false when the game's menu isn't drawn (R6) |
| cursor | screen position, sum of mouse deltas, clamped |
| menu_drawn_frame | the last frame the game's menu was drawn |
| stats | menu frames, notice frames, UI frames, total and max µs (R10; SC-001 needs menu = notice) |

## Panel

| Field | Rule |
|---|---|
| id | assigned at registration |
| owner | who registered it (`core/<feature>`; later a mod's id) |
| title | shown in the UI's window list |
| draw | called while the UI is open and the panel is shown; guarded (R7) |
| enabled | false after a fault (logged once) |

## MockupMod (for now)

| Field | Rule |
|---|---|
| name, author, version, description | fixed made-up values, at least three entries |
| enabled | toggled in the window; in memory only, never saved, loads or unloads nothing |

## UiRwApi / UiInput

See [contracts/ui-renderer.md](./contracts/ui-renderer.md).

## Transitions

```text
UI closed ──F10 / click on notice (game's menu drawn)──► open
open ──F10 / close button / menu no longer drawn──► closed
any ──renderer or hook unavailable──► unavailable (logged; notice not drawn)
panel enabled ──fault in draw──► disabled (UI_PANEL_FAULT)
```
