# Instructions for AI agents (AGENTS.md: the same as CLAUDE.md)

Read [CONTRIBUTING.md](CONTRIBUTING.md) and the [constitution](.specify/memory/constitution.md) before changing
anything, and follow their rules in every task. The ones agents most often miss:

- **Test runs never touch a player's own files:** run the game from a copy, with scratch `HOME` and `XDG_*` folders
  (or `GTASA_USER_DIR`), input devices hidden from scripted runs.
- **Retail uses hooks at function starts and named data only** (Principle VIII): never patch inside a function's
  body; report the capability unavailable instead.
- **Every platform builds**, `tools/format.py --check` and `tools/tidy.py` pass, and the code follows
  [docs/code-style.md](docs/code-style.md) (sa_modern's names: `CClass`, `eEnum`, `m_nCount`, `pPointer`, PascalCase
  methods, no loose globals or free functions).
- **Bump the version with every change** (`GTASAMF_CORE_VERSION` in `CMakeLists.txt`: PATCH with every change,
  features included — the maintainer's rule is patch-only versioning; `GTASAMF_LOADER_VERSION` when the
  entrypoints change; documentation-only changes don't bump).
- **Keep the documents true:** the spec, plan, tasks, support matrix and `docs/verification/` change with the code.
