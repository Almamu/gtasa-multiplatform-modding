# Quickstart & Verification: Pause-Menu Notice and the Framework's UI

Validation guide for `005-pause-menu-ui`. In-game procedure: P1–P8 (retail PC) and M1–M5
(sa_modern), Principle VI.

## Automated

```sh
cmake --preset host && cmake --build --preset host && ctest --preset host
# Windows (MSVC on the laptop or CI): tests/pc
```

Expected: the Im2D renderer's vertices and clipping against a fake RW table; notice text and
position at 640×480, 1280×720, 1920×1080, 2560×1080; input translation, F10 toggling only with the
menu drawn, swallowing; panel faults contained; the after-hook kind through MinHook.

## Retail PC (laptop: compact 1.0, ASI loader, symbols file)

Each run: start (the start-up menu), new game, open the pause menu, then the steps below; read the session log
([contracts/log-format-delta.md](./contracts/log-format-delta.md)) and the screenshots.

| # | Steps | Expected |
|---|---|---|
| P1 | The start-up menu, then the pause menu 10 times in a session (SC-001) | Notice bottom-left on the start-up menu and in the pause menu, with `gtasamf 0.x.y - F10 or click to open`, in every screenshot of either menu; `UI_STATS` shows `menu_frames` = `notice_frames`; gone on resume; never in play |
| P2 | Same at 640×480, 1280×720 and the laptop's 1920×1080, changing the resolution in the game's Display options between runs (G1) | In each screenshot the notice is fully visible, inside the left 30% / bottom 12% box, and touches no menu item or prompt |
| P3 | F10 in the start-up menu and in the pause menu, then F10 again; also one click on the notice, from each menu (SC-002: one key or one click opens it every time) | `UI_OPEN by=key`, the mockup Mods window (made-up mods, toggles, "preview", version and build in its header); toggling changes only the window; `UI_CLOSE by=key`; the menu still navigates |
| P4 | Open, move the mouse, toggle mods with clicks, scroll the list | UI reacts; the menu behind doesn't move |
| P5 | Open/close 20 times, then resume and play (SC-003) | Play normal; menu normal |
| P6 | A test build with a panel that throws, one that faults | `UI_PANEL_FAULT` once each, panel disabled, UI and game fine (SC-005) |
| P7 | `UI_STATS` and the per-frame hook's timing (SC-004) | UI open ≤ 1 ms per frame average; hidden: no measurable change |
| P8 | No symbols file | `UI state=unavailable reason=symbols-unavailable`; no notice; game normal |

## sa_modern (per target, per renderer)

| # | Steps | Expected |
|---|---|---|
| M1 | Linux x86-64 and i386 (GL ES 2, Vulkan), Windows x86/x64 (D3D9, OpenGL, Vulkan): start-up and pause menus | Notice as P1 |
| M2 | F10, interact, close | As P3–P4 |
| M3 | Resize / switch fullscreen with the UI open | UI keeps drawing, no crash |
| M4 | macOS (Metal), Linux aarch64 | Built and run in CI only ("built, not verified") |
| M5 | Each sa_modern call's retail equivalent | As contracts/embed-ui.md |

Record results in `docs/verification/pc-ui.md` and `docs/verification/sa-modern-ui.md`.
