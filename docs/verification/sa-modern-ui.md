# sa_modern menu notice and UI: verification record

The verification record for spec 005 on sa_modern (the notice in the game's menus and the framework's
window, through the embed API; constitution Principle VI). Run it before merging any change to
`core/common/ui/`, `core/common/ui/ui_embed.*`, `include/gtasamf/embed.h` or `third_party/imgui`.

**Procedure**: M1–M3 in
[specs/005-pause-menu-ui/quickstart.md](../../specs/005-pause-menu-ui/quickstart.md#sa_modern-per-target-per-renderer),
against [the 005 log delta](../../specs/005-pause-menu-ui/contracts/log-format-delta.md).

## Results (in game)

| Date | gtasamf | sa_modern | Target | Renderer | M1 notice | M2 F10 open/close | Input swallowed | Machine |
|------|---------|-----------|--------|----------|-----------|-------------------|-----------------|---------|
| 2026-12-24 | `09ada7f` (gtasamf#9) | `gtasamf-ui` (sa_modern#5844) | linux-x86_64 | GL ES 2 (llvmpipe) | ✅ | ✅ | ✅ | Xvfb |
| 2026-12-24 | `09ada7f` | `gtasamf-ui` | linux-x86_64 | Vulkan (RADV; also lavapipe) | ✅ | ✅ | — | Xvfb |
| 2026-12-24 | `09ada7f` | `gtasamf-ui` | linux-i386 | GL ES 2 (llvmpipe) | ✅ | ✅ | ✅ | Xvfb |
| 2026-12-24 | `09ada7f` | `3d70f39` (sa_modern#5844 CI exe) | windows-x86 | Direct3D 9, OpenGL, Vulkan | ✅ ✅ ✅ | ✅ ✅ ✅ | — | Windows 11 laptop (GTX 1050), native |
| 2026-12-24 | `09ada7f` | `3d70f39` (sa_modern#5844 CI exe) | windows-x64 | Direct3D 9, OpenGL, Vulkan | ✅ ✅ ✅ | ✅ ✅ ✅ | — | Windows 11 laptop (GTX 1050), native |
| — | | | linux-aarch64, macos-arm64, macos-x86_64 | | | | | built in CI only (M4) |

### 2026-12-24 run details

**Linux**: sa_modern's port built in its nix shell (x86-64 and i386; x86-64 with
`-DGTASA_PORT_VULKAN=on` too), run on a private Xvfb display at 1280×1024, windowed, with the device
window skipped. Scratch `GTASA_USER_DIR`/`HOME`/`XDG_*`; the sandboxed runs used `bwrap` without input
devices. Keys come through XTEST (xdotool). Each run started from the start-up menu: a screenshot,
F10, a screenshot, F10.
- **M1**: the notice is bottom-left on sa_modern's start-up menu in every screenshot; `UI_STATS` showed
  `menu_frames` = `notice_frames` in every run that ended normally (3833, 4292, 3005, 20365, 4470).
- **M2**: `UI_OPEN by=key` / `UI_CLOSE by=key`; the window shows `sa_modern <version> (<target>)`.
- **Swallow**: Down, Down, Enter pressed while the window was open left the menu on its first item;
  after closing, one Down moved exactly one item (the pads' states are swallowed too:
  sa_modern's `CPad::UpdatePads` feeds the keyboard to the pads first).
- **Vulkan**: on lavapipe, and on the GPU (RADV) with `MESA_VK_WSI_DEBUG=sw` for Xvfb.

**Windows**: the MSVC exes from sa_modern#5844's CI, in copies of the test game (without the ASI
loader), `GTASA_RENDERER` per run and `ALSOFT_DRIVERS=null` (OpenAL finds no sound device on the
laptop, and the game stops at its "no sound card" message otherwise). The run driver of
[pc-ui.md](pc-ui.md): Enter on the device dialog, then a screenshot of the start-up menu, F10, a
screenshot, F10. All six (x86 and x64, each renderer) drew the notice and opened and closed the
window. The runs were ended by the driver, so they have no `UI_STATS`.

**Not run**: M3 (resizing or switching to full screen with the window open), the pause menu on
sa_modern, clicks (as on retail, the drivers can't make a click the game sees reliably), and the
swallow on Windows.
