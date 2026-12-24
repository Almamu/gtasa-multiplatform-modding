# Dear ImGui (vendored)

The immediate-mode UI library of the framework's UI (specs/005-pause-menu-ui research R9).

- **Upstream**: <https://github.com/ocornut/imgui>
- **Version**: tag `v1.93.1`, commit `1ddd7ee13d12cf2663ca175141e38398fab39711`
- **Downloaded**: 2026-12-24, the tag's tarball from the GitHub API
  (sha256 `e1689996be40e3547f5b3187ef82faefcd775296f71747399e6912550bfd510d`)
- **Licence**: MIT, `LICENSE.txt`
- **Kept**: the core sources and headers (`imgui*.cpp`, `imgui*.h`, `imconfig.h`, `imstb_*.h`).
  `imgui_demo.cpp` is kept only because `IMGUI_DISABLE_DEMO_WINDOWS` compiles it to empty stubs.
  Left out: `backends/` (the framework draws through the game's RenderWare instead, research R4),
  `docs/`, `examples/`, `misc/`.
- **Modified**: nothing. Configuration is by compile definitions (`core/CMakeLists.txt`), not by
  editing `imconfig.h`. To update, replace these files from a new tag and update this file.
