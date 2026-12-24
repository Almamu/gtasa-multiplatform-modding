# PC menu notice and UI: verification record

The verification record for spec 005 on retail PC (the notice in the game's menus, the Dear ImGui UI
and its panels; constitution Principle VI). Run it before merging any change to `core/common/ui/`,
`core/platform/windows/pc_ui.*`, `core/platform/windows/ui_guard_win32.*`, the menu and input targets
in `core/platform/windows/pc_hook_points.cpp`, or `third_party/imgui`.

**Procedure**: P1–P8 in
[specs/005-pause-menu-ui/quickstart.md](../../specs/005-pause-menu-ui/quickstart.md#retail-pc-laptop-compact-10-asi-loader-symbols-file),
against [the 005 log delta](../../specs/005-pause-menu-ui/contracts/log-format-delta.md).

## Results (in game)

| Date | gtasamf | exe sha256 | symbols file | P1 | P2 | P3 | P4 | P5 | P6 | P7 | P8 | Machine |
|------|---------|------------|--------------|----|----|----|----|----|----|----|----|---------|
| 2026-12-24 | `005-pause-menu-ui` (uncommitted) | `23343eaa…62419` | decomp `symbols` release, revision `ea41f44e7` | ✅ | 1280×1024 only | F10 ✅, click: manual | manual | ✅ | ✅ | ✅ | ✅ | Windows 11 laptop (GTX 1050), native |

### 2026-12-24 run details

**Environment**: as [pc-hooks.md](pc-hooks.md): the user's Windows 11 laptop, natively; the core
built with MSVC (VS 2022 17.11) with Dear ImGui v1.93.1 and MinHook v1.3.4; the compact 1.0 exe with
Ultimate ASI Loader; the decomp's published `gta_sa.symbols.txt`. The game runs at 1280×1024. Runs
are driven by keyboard events (the 004 run driver, plus F10).

**Results**:
- **P1**: the notice `gtasamf 0.3.0 - F10 or click to open` is drawn bottom-left on the start-up
  menu and in the pause menu in every screenshot of either menu (10 pauses in one session), is gone
  in play, and `UI_STATS` showed `menu_frames` = `notice_frames` in every run (396/396, 815/815,
  3172/3172, 540/540).
- **P2**: only the laptop's 1280×1024 in game (the notice box 15,989 258×20, inside the
  keep-out box). The other resolutions are covered by the host tests (640×480, 1280×720, 1920×1080,
  2560×1080); changing the resolution in game is still to do.
- **P3**: F10 opens and closes the UI from both menus (`UI_OPEN by=key` / `UI_CLOSE by=key`), with
  the mockup Mods window (four made-up mods, toggles, the preview note, version and build in its
  header); the menu still navigates afterwards. **Click**: the injected clicks the run driver can make
  (`mouse_event`) don't reach the game at all (DirectInput doesn't see them: the game's own menu
  ignores them too), so the click on the notice needs a real mouse: manual.
- **P4**: manual (needs a real mouse), as P3's click.
- **P5**: 20 F10 open/close pairs on the start-up menu, then a new game, 10 pauses and play, then
  quit: 22 `UI_OPEN` and 22 `UI_CLOSE`; play and menus normal.
- **P6** (`-DGTASAMF_TEST_UI_FAULT_PANELS=ON`): on the first open, `UI_PANEL_FAULT panel="Test:
  throws" … fault=exception action=disabled` and `panel="Test: faults" … fault=seh 0xc0000005
  action=disabled`, once each; both listed as "disabled: failed"; the UI, the mockup window and the
  game carry on; reopened without new faults.
- **P7**: `UI_STATS avg_us=98 max_us=2069` over 3172 menu frames, 870 of them with the UI open (so
  ≤ 0.36 ms a frame while open, under the 1 ms target; the 2 ms maximum is the first frame, which
  builds the font atlas). The input after-hook costs < 1 µs a call; per-frame's own cost is unchanged
  (avg 0, max 19 µs, as 004).
- **P8**: without the symbols file every hook is refused, `UI: state=unavailable
  reason=symbols-unavailable`, no notice, the game runs and quits normally.

**Found in game and fixed**:
- `drawMenu()` (`?drawMenu@@YAXXZ`) is inlined into `Idle` and `FrontendIdle` in PC 1.0: its after-hook
  counted 0 calls. The menu point is now `CMenuManager::DrawFrontEnd` (research R2).
- ImGui's built-in font has no em dash (drawn as "?"); the notice uses " - ".
- The UI follows the game's own cursor (`CMenuManager::WinMousePosX/Y`), so the two never disagree.

**Note**: two runs out of eight didn't quit, stuck on the quit dialog with "Sí" selected, but a run
that pressed Enter again there quit on its first Enter, and the 004 core quits with the same steps.
Single key presses are sometimes dropped (the pause step already retries Esc, up to 7 times in one
run), so the step files press Enter three times on the quit dialog.

### No regression in 003 and 004 (T032)

Every in-game run with this core logged `SYMBOLS: state=loaded … symbols=27353` (003's S1) and 004's
four lifecycle `HOOK … state=installed` lines, `PHASE` for game-init, per-frame and game-shutdown when
the session played, and every `HOOK_REMOVED … restored=yes`. In the long run (10 pauses):
per-frame `calls=1938 game_frames=1960` (98.9%, SC-001 of 004: at least 98%), `avg_us=0 max_us=19`,
the same as 004's record. These are the 005 runs above (six sessions that played), not a separate
run of H1's ten consecutive sessions.
