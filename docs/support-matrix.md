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

| Platform | Build | sha256 | bootstrap |
|----------|-------|--------|-----------|
| PC (Win32 x86) | 1.0 US compact | `23343eaa…62419` | supported (verified 2026-12-01, V1–V10 under wine) |

Verification: [verification/pc-bootstrap.md](verification/pc-bootstrap.md).

## sa_modern (embedded)

| Target | bootstrap | How it was verified |
|--------|-----------|---------------------|
| windows-x86 | supported (verified 2026-12-14, under wine) | E1, E2, E5–E7 in game; E3/E4 by the embed harness (MSVC CI, wine) |
| windows-x64 | supported (verified 2026-12-14, under wine) | E1, E2, E6, E7 in game (E5 can't arise: no 64-bit ASI); E3/E4 by the embed harness |
| linux-i386 | supported (verified 2026-12-14) | E1–E4, E6, E7 in game (Xvfb), embed harness in CI |
| linux-x86_64 | supported (verified 2026-12-14) | E1–E4, E6, E7 in game (Xvfb), embed harness in CI |
| linux-aarch64 | built, not verified | embed harness in CI (ubuntu-24.04-arm) |
| macos-arm64 | built, not verified | embed harness in CI (macos-15) |
| macos-x86_64 | built, not verified | embed harness in CI (macos-15-intel) |

Verification: [verification/sa-modern-embed.md](verification/sa-modern-embed.md) (E1–E8).

## Not supported yet

- gtasa-pc-matching's **normal** exe (SecuROM-encrypted): unknown.
- Retail 1.0 (SecuROM), no-CD variants, other regions, 1.01, 2.0, Steam/Rockstar Launcher
  releases: unknown.
- sa_modern builds older than its gtasamf integration: they don't embed the framework, and through an ASI
  loader they are refused as unknown builds.
- Android, PS2, and the native Linux port of the retail game: no loader yet.
