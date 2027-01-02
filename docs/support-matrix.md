# Support matrix

Which game builds each framework capability supports (constitution: Support matrix). A target is
listed as supported for a capability only after it has passed that capability's verification
procedure.

- **Retail PC**: identified by the SHA-256 of its executable (`data/builds/<platform>.tsv`).
  Anything not listed is **unknown**, and the framework refuses to activate on it.
- **sa_modern**: the framework is compiled into the game, which declares its own build
  ([docs/embedding.md](embedding.md)). There is no hash catalogue, because every sa_modern commit
  is a different executable.

## Retail PC (ASI loader)

| Platform | Build | sha256 | bootstrap | symbols | entry hooks | UI | mods |
|----------|-------|--------|-----------|---------|-------------|----|------|
| PC (Win32 x86) | 1.0 US compact | `23343eaa…62419` | supported (verified 2026-12-01, V1–V10 under wine) | supported (verified 2026-12-23, S1–S7 on Windows 11 natively; S8 partial) | supported (verified 2026-12-24, H1–H7 on Windows 11 natively) | supported (verified 2026-12-24, P1, P3 (F10), P5–P8 on Windows 11 natively; P2 at 1280×1024 only; clicks manual) | partial (W1–W3 verified 2026-12-24/25 on Windows 11 natively, the conformance mods of all five languages; W5 and W6 in part; W7–W10 pending) |

The **symbols** column is spec 003 with spec 010's preference: the core loads the game build's
symbols next to the exe — the SDK v1 game manifest (`gta_sa.modding.txt`) first, the legacy
symbols file (`gta_sa.symbols.txt`) as the fallback when the manifest doesn't load cleanly (for
1.0 compact, [gtasa-windows-matching's](https://github.com/Almamu/gtasa-windows-matching/releases/download/symbols/gta_sa.modding.txt),
whose `symbols` release has published the manifest instead of the legacy file since `454958b00`).
It counts as supported only for files that record their source revision (constitution Principle
III): the manifest's `source_revision`, the legacy file's build-line `revision`, as that
download's does. Spec 010's preference and fallback were verified in-game on 2027-01-02 (M1–M5,
[verification/pc-symbols.md](verification/pc-symbols.md)).

The **entry hooks** column is spec 004: with symbols, the core hooks the game's lifecycle functions
(game-init, per-frame, game-shutdown) through MinHook, and removes them when it stops.

The **UI** column is spec 005: with symbols, the notice in the pause and start-up menus and the
framework's Dear ImGui window (F10), drawn through the game's RenderWare Im2D.

The **mods** column is spec 006: WebAssembly mods (compiled, Lua, JavaScript) loaded from
`<game dir>\mods\`, run on WAMR's fast interpreter, with the game capabilities the PC backend reads
through the symbols file. It's marked supported once quickstart W1–W10 pass.

Verification: [verification/pc-bootstrap.md](verification/pc-bootstrap.md),
[verification/pc-symbols.md](verification/pc-symbols.md),
[verification/pc-hooks.md](verification/pc-hooks.md),
[verification/pc-ui.md](verification/pc-ui.md),
[verification/pc-mods.md](verification/pc-mods.md).

## The game's values (spec 007)

The game's own numbers by set (`gtasamf.game.weapon_types.ak47`; [reference](api/game-values.md)), host
interface 1.1. They don't touch the game, so there's no per-build capability: a value is exported only
if the PC and Android decompilations agree on it, which makes it the same on retail PC 1.0 and on
sa_modern. PS2's differences are reported for when PS2 is supported
([verification/game-values.md](verification/game-values.md)).

| Target | game values |
|---|---|
| host tests (Linux x86-64) | supported (verified 2026-12-29: G1–G5, every language) |
| sa_modern, Linux x86-64 | supported (verified 2026-12-29: G6, G7 in game) |
| retail PC 1.0, sa_modern Windows and macOS | pending (G7 in game) |

## Resource packs (spec 008)

Packs in `resourcepacks/`, mods' `resources/` and modloader's mod folders (`modloader/`, unless modloader is installed) ([guide](modding/resource-packs.md)), per kind of asset; files are matched by name.
A kind is available only when every game point it needs resolves; the `PACKS` log line names those
that aren't.

| Target | archives (`.img` entries) | loose files | sounds | tracks | data files (spec 009) | streamed IPLs (spec 009) |
|---|---|---|---|---|---|---|
| host tests (Linux x86-64) | supported (the core's logic: index, remap, reads; 2026-12-29) | supported (2026-12-29) | supported (decode, keys; 2026-12-29) | supported (decode, cache; 2026-12-29) | supported (serving, merges, cache, generated gta.dat; 2026-12-31) | supported (matched by name, kept at start; 2026-12-31) |
| retail PC 1.0 | supported (verified 2026-12-30: R1, R2, R5 on Windows 11 natively) | supported (verified 2026-12-30: R1, R2) | supported (verified 2026-12-30: R4, by the log; no audio device) | built (Ogg only), not verified | built, not verified in game | built, not verified in game |
| sa_modern | supported on Windows x64 (verified 2026-12-30: RoSA Evolved, R8); Linux x86-64 plays it | supported on Windows x64 (verified 2026-12-30) | not called yet | not called yet | supported on Linux x86-64 (verified 2026-12-31: D6, the PS2 map pack) | supported on Linux x86-64 (verified 2026-12-31: D6, 92 added) |

Verification: [verification/resource-packs.md](verification/resource-packs.md) (quickstart R1–R7).

## sa_modern (embedded)

| Target | bootstrap | UI | mods | How it was verified |
|--------|-----------|----|------|---------------------|
| windows-x86 | supported (verified 2026-12-14, under wine) | supported (verified 2026-12-24, M1–M2 on Windows 11 natively: D3D9, OpenGL, Vulkan) | partial (M1, W6, W7 verified 2026-12-25 on Windows 11 natively, D3D9) | E1, E2, E5–E7 in game; E3/E4 by the embed harness (MSVC CI, wine) |
| windows-x64 | supported (verified 2026-12-14, under wine) | supported (verified 2026-12-24, M1–M2 on Windows 11 natively: D3D9, OpenGL, Vulkan) | partial (M1, W6, W7 verified 2026-12-25 on Windows 11 natively, D3D9) | E1, E2, E6, E7 in game (E5 can't arise: no 64-bit ASI); E3/E4 by the embed harness |
| linux-i386 | supported (verified 2026-12-14) | supported (verified 2026-12-24, M1–M2 on Xvfb: GL ES 2) | built, not verified in game | E1–E4, E6, E7 in game (Xvfb), embed harness in CI |
| linux-x86_64 | supported (verified 2026-12-14) | supported (verified 2026-12-24, M1–M2 on Xvfb: GL ES 2, Vulkan) | partial (M1, W6, W7 verified 2026-12-24/25 on Xvfb) | E1–E4, E6, E7 in game (Xvfb), embed harness in CI |
| linux-aarch64 | built, not verified | built, not verified | built, not verified | embed harness in CI (ubuntu-24.04-arm) |
| macos-arm64 | built, not verified | built, not verified | partial (M1, W6, W7 and the debug menu verified 2026-12-25 on a Mac natively, Metal) | embed harness in CI (macos-15) |
| macos-x86_64 | built, not verified | built, not verified | built, not verified | embed harness in CI (macos-15-intel) |

Verification: [verification/sa-modern-embed.md](verification/sa-modern-embed.md) (E1–E8),
[verification/sa-modern-ui.md](verification/sa-modern-ui.md) (005's M1–M3),
[verification/sa-modern-mods.md](verification/sa-modern-mods.md) (006's M1–M4).

Symbols (spec 003) and entry hooks (spec 004) don't apply to sa_modern: the game calls into the embedded core, which uses no
game addresses (spec 002).

## Not supported yet

- gtasa-pc-matching's **normal** exe (SecuROM-encrypted): unknown.
- Retail 1.0 (SecuROM), no-CD variants, other regions, 1.01, 2.0, Steam/Rockstar Launcher
  releases: unknown.
- sa_modern builds older than its gtasamf integration: they don't embed the framework, and through an ASI
  loader they are refused as unknown builds.
- Android, PS2, and the native Linux port of the retail game: no loader yet.
