# Implementation Plan: Pause-Menu Notice and the Framework's UI

**Branch**: `005-pause-menu-ui` | **Date**: 2026-12-24 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/005-pause-menu-ui/spec.md`

## Summary

While the game's menu (pause or start-up) is open, the core draws a bottom-left notice (gtasamf's version, or commit, and
"F10 or click to open"); F10 or a click opens a Dear ImGui UI over the game (for now a mockup Mods window), which other parts of the
framework can extend with panels.
- **One renderer for every build**: ImGui's draw lists go through RenderWare's Im2D, the API the
  game's own menus use on Direct3D 9, OpenGL, GL ES 2, Vulkan and Metal, with CPU clipping (R4).
- **Retail PC**: after-hooks (004's registry gains an "after" kind) on `CMenuManager::DrawFrontEnd` (draw; `drawMenu` is inlined on PC) and
  `CPad::UpdatePads` (input); state and RW functions come from the symbols file (R2–R5).
- **sa_modern**: the embed API gains two calls the game makes at the same points (Principle VIII), and
  the RW function table rides in the start call's host struct; a separate sa_modern PR (R1, contracts/embed-ui.md).
- **Input** from the game's own pad state; swallowed while the UI is open by restoring the previous
  state (R5). **Panels** guarded like 004's dispatcher (R7).
- Two slices: retail first (MVP), then sa_modern.

## Technical Context

**Language/Version**: C++20 (core). Embed API additions in C (C89-compatible header).

**Primary Dependencies**: **Dear ImGui v1.93.1** (MIT), vendored in `third_party/imgui` (core
only, no backends). 004's MinHook (retail only). The game's RenderWare (through `UiRwApi`).

**Storage**: none (session log only).

**Testing**: host tests (renderer with a fake RW table, clipping, notice layout, input, panels);
`tests/pc` (after-hooks, panel SEH); in game P1–P8 (laptop) and M1–M5 (sa_modern on Linux under Xvfb
and on the laptop).

**Target Platform**: retail PC 1.0 compact (ASI, D3D9) and sa_modern on every target and renderer.

**Project Type**: native runtime library (PC DLL and embedded core) + an sa_modern change.

**Performance Goals**: UI open ≤ 1 ms per frame average; hidden ≈ 0 (SC-004).

**Constraints**: draw only inside the camera update after the menu (R2); no window-procedure hooks;
everything game-specific (symbol names, `CKeyboardState` offsets, RW 3.6 device offsets) in the PC
backend; UI faults never stop the game.

**Scale/Scope**: ~1500–2000 lines of core code (renderer ~400, input ~250, UI/notice/panels ~500,
retail glue ~300, embed API ~150), ImGui vendored (~40k lines), tests ~800, the sa_modern PR ~150.

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Rule | Status | Notes |
|------|--------|-------|
| I. One API, every platform | ✅ | No host interface yet; the panel registry is what the mod-facing UI API will wrap, the same on every build |
| II. Strict layering | ✅ | The UI lives in the core; the loader is unchanged; sa_modern only calls the embed API |
| II. Single core codebase | ✅ | One renderer, input and UI for every build (R4, R5); per-build parts are a table and two call sites |
| III. Platform isolation | ✅ | Symbol names, `CKeyboardState` offsets, RW 3.6 device offsets and the D3D9 vertex layout in the PC backend; sa_modern supplies its own through the embed API |
| III. Missing symbol → capability unavailable | ✅ | `UI state=unavailable reason=…` (log delta) |
| IV. Hooks through the registry | ✅ | The two new targets are registry after-hooks |
| IV. Failures contained | ✅ | Panel faults guarded (R7); renderer failures make the UI unavailable, never crash |
| IV. Lifecycle phases / threads | ✅ | UI runs on the main thread inside the menu draw (R2) |
| V. API stability | ✅ | `embed.h` grows append-only (new functions; `gtasamf_embed_rw` versioned by `struct_size`); loader↔core ABI unchanged: the per-frame calls are implemented in the embedded core directly, not through the boundary |
| VI. Verifiable | ✅ | Host + `tests/pc` + P1–P8 + M1–M5; unverified targets listed as such |
| VII. WASM sandbox | ✅ N/A | No mods yet |
| VIII. Game-source changes as hooks | ✅ | sa_modern's calls are "after `DrawFrontEnd` (in `drawMenu`)" and "after `CPad::UpdatePads`", the retail after-hooks; the RW table is a field of `gtasamf_embed_start`'s host struct, so it is part of the start call (VIII's exception) |
| Constraint: dependencies vendored, pinned, licensed | ✅ | ImGui v1.93.1 with its MIT licence |
| Constraint: resource limits | ✅ | Measured (R10); nothing runs while hidden |
| Workflow | ✅ | `005-pause-menu-ui` from `main`; sa_modern change in its own PR |

**Post-design re-check**: all gates pass, no waivers.

## Project Structure

### Documentation

```text
specs/005-pause-menu-ui/
├── plan.md, research.md (R1–R11), data-model.md, quickstart.md (P1–P8, M1–M5)
├── contracts/
│   ├── ui-renderer.md     # UiRwApi, rendering rules, UiInput
│   ├── embed-ui.md        # embed.h additions and their retail equivalents
│   └── log-format-delta.md
└── tasks.md
```

### Source Code

```text
third_party/imgui/                    # NEW: Dear ImGui v1.93.1 (MIT), no backends
include/gtasamf/embed.h               # + gtasamf_embed_rw (in the host struct), after_update_pads, after_draw_menu
core/common/
├── hook_registry.cpp/.h              # + HookKind { Before, After }
├── ui/ui_renderer.cpp/.h             # NEW: ImGui draw data → Im2D through UiRwApi, CPU clipping
├── ui/ui_input.cpp/.h                # NEW: UiInput from CKeyboardState/CMouseControllerState
├── ui/ui.cpp/.h                      # NEW: state, notice, panel registry, guards
├── ui/ui_mockup_mods.cpp           # NEW: the mockup Mods window (a registered panel)
├── ui/ui_embed.cpp                  # NEW: gtasamf_embed_after_* (embedded core only)
└── core_start.cpp/.h                 # + UI availability line, stats at stop
core/platform/windows/
├── pc_hook_points.cpp                # + after-targets CMenuManager::DrawFrontEnd, CPad::UpdatePads
├── pc_ui.cpp                         # NEW: UiRwApi from symbols/RwEngineInstance, game-state reads
└── hook_patch_win32.cpp, hook_dispatch.cpp   # + after kind
loader/embed/embed.cpp                # + the three embed calls → core
tests/host/test_ui_renderer.cpp, test_ui_input.cpp, test_ui.cpp       # NEW
tests/pc/hooks_win32_test.cpp         # + after kind, panel SEH
docs/verification/pc-ui.md, sa-modern-ui.md; docs/support-matrix.md (+ UI column); docs/embedding.md
```

**Structure Decision**: the UI, renderer and input are platform-neutral (`core/common/ui`, built into
both the PC DLL and the embedded core); only the RW table and the game-state reads are per build
(PC backend on retail, the host on sa_modern).

## Complexity Tracking

No constitution violations to justify.
