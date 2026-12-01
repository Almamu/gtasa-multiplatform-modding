# Support matrix

Which game builds each framework capability supports (constitution: Support matrix). A build is
identified by the SHA-256 of its executable (`data/builds/<platform>.tsv`). Anything not listed
is **unknown** and the framework refuses to activate on it.

| Platform | Build | sha256 | bootstrap |
|----------|-------|--------|-----------|
| PC (Win32 x86) | 1.0 US compact | `23343eaa…62419` | supported (verified 2026-12-01, V1–V10 under wine) |

## Not supported yet

- gtasa-pc-matching's **normal** exe (SecuROM-encrypted): unknown.
- Retail 1.0 (SecuROM), no-CD variants, other regions, 1.01, 2.0, Steam/Rockstar Launcher
  releases: unknown.
- Android, PS2, and the native Linux port: no loader yet.

A capability is listed as supported for a build only after it passed that platform's
verification procedure ([docs/verification/pc-bootstrap.md](verification/pc-bootstrap.md) for PC).
