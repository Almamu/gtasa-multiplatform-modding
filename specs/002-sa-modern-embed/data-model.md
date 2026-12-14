# Data Model: Core Embedded in sa_modern

Builds on [001's data model](../001-pc-bootstrap/data-model.md). The core state machine
(`Loaded → Detecting → Ready | Refused | Failed → Stopped`) and the session log are unchanged.

## EntrypointKind

| Value | Code | Meaning |
|-------|------|---------|
| `asi` | 0 | The PC ASI loader (`gtasamf.asi`). Also assumed when `loader_info` is v1.0-sized |
| `embedded` | 1 | The embed glue linked into a host game (sa_modern) |

Rules:
- The ASI core variant (`gtasamf-core.dll`) ignores this field's claims: it always fingerprints.
- The embedded variant refuses anything other than `embedded` (R3).

## Target

A compile-time constant on each side:
- `core/common/target.h` for the core;
- `loader/embed/embed_target.h` for the glue.

| Target | Compiler macros |
|--------|-----------------|
| `windows-x86` | `_WIN32 && !_WIN64` (`_M_IX86` / `__i386__`) |
| `windows-x64` | `_WIN64` (`_M_X64` / `__x86_64__`) |
| `linux-i386` | `__linux__ && __i386__` |
| `linux-x86_64` | `__linux__ && __x86_64__` |
| `linux-aarch64` | `__linux__ && __aarch64__` |
| `macos-arm64` | `__APPLE__ && __aarch64__` (`__arm64__`) |
| `macos-x86_64` | `__APPLE__ && __x86_64__` |

Any other combination is a compile error (`#error`), never "unknown" at run time (spec edge case).

## HostIdentity (declared build identity)

What the host says it is. The host passes `product`, `version` and `revision`; the glue adds
`target`.

| Field | Type | Rule |
|-------|------|------|
| `product` | UTF-8 | must be in the known-products table (`sa_modern`) |
| `version` | UTF-8 | non-empty, e.g. `v1.4.0-12-g458ff002d` |
| `revision` | UTF-8 | non-empty, the source commit (hex) |
| `target` | UTF-8 | glue's compile-time target. Must equal the core's |

The core copies all four during `start`. It never keeps the host's pointers (001 rule).

## DeclaredClassification

A pure function: `classify_declared(identity, core_target, known_products)` returns
`{supported | refused, reason}`. The rules are checked in this order, and the first failure
gives the reason:

1. identity missing → `refused: no identity from an embedding host`
2. product empty or unknown → `refused: unknown product '<p>'`
3. version empty → `refused: incomplete identity: missing version`
4. revision empty → `refused: incomplete identity: missing revision`
5. target ≠ core target → `refused: target mismatch: declared <a>, core built for <b>`
6. otherwise → `supported`

`supported` leads to `READY`, and `refused` to `REFUSED` (WARN), through 001's
`decide_startup` mapping, extended with a `DeclaredMatch` overload.

## EmbedSession (glue state)

```text
Idle ──start()──▶ Running(result) ──stop()/atexit──▶ Stopped
  │                                                   ▲
  └──start() when a session already ran ──────────────┘ (returns the first result, no new session)
```

- `start()` is effective once per process. A repeat call returns the first result and logs
  nothing.
- `stop()` is idempotent. Without a prior start, it does nothing.
- **Pending notes**: a list of up to 4 duplicate notes (`kind`, `path`) received before `start`.
  They are logged right after `SESSION_START`, and notes arriving later are logged at once. Once
  the list is full, further notes are counted but not stored.

## Session log additions

See [contracts/log-format-delta.md](./contracts/log-format-delta.md). In short:
- `SESSION_START` gains `entrypoint=` and `target=`;
- `BUILD_DETECTED` has a `source=declared` form;
- `DUPLICATE` gains `entrypoint=` and `action=`.

## Support matrix entry

| Field | Values |
|-------|--------|
| product | `PC (retail)`, `sa_modern` |
| target | see Target |
| bootstrap | `supported (verified <date>, <how>)`, `built, not verified`, `unsupported` |
