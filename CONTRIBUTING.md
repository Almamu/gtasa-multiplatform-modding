# Contributing

gtasamf is a modding framework for GTA: San Andreas: one core that serves retail PC (an ASI loader and
`gtasamf-core.dll`) and the games that embed it ([sa_modern](https://github.com/Almamu/sa_modern)). The
[constitution](.specify/memory/constitution.md) is the project's rules; this file is how to work within them.

## Rules

- **Specs first.** A feature is a spec in `specs/NNN-name/` (`spec.md`, `plan.md`, `tasks.md`, made with the
  speckit commands in `.claude/skills/`), and its branch is named after it (`008-resource-packs`). Other work goes on
  a branch with a type prefix (`fix/…`, `docs/…`, `chore/…`). Nothing is committed on `main`.
- **Keep the documents true.** A change that alters what a spec, plan, contract or `docs/` page says updates it in
  the same branch: the spec's Clarifications, the task list's marks, the support matrix
  ([docs/support-matrix.md](docs/support-matrix.md)).
- **Bump the version with every change**, in the same pull request, so a build always says what it has:
  `GTASAMF_CORE_VERSION` in `CMakeLists.txt` for the core (PATCH with every change, features included — the
  maintainer's rule is patch-only versioning, so the player-visible notice never changes on a feature),
  `GTASAMF_LOADER_VERSION` when the entrypoints change. A change to documentation only needs no bump. The notice in the game's menus shows it (`sa_modern v0.5.0 - gtasamf v0.7 - Press F10 to
  open menu`).
- **Every platform builds**, and the host tests and the embed harness pass (below). A change to a platform backend
  records its verification run in `docs/verification/` (constitution Principle VI), with what was run, on which
  build, and what's left.
- **Test runs never touch a player's files.** Run the game from a copy, with scratch `HOME` and `XDG_*` folders
  (or `GTASA_USER_DIR`), and the input devices hidden from scripted runs.
- **Retail uses hooks at function starts and named data only** (constitution Principle VIII): no patch inside a
  function's body. A capability that would need one is reported unavailable.
- **The C ABI is versioned** (Principle V): a change to `include/gtasamf/` or `api/host-interface.json` follows the
  constitution's host-interface checklist.
- **No game files or decompiled source** in the repository.

## Building

[README.md's Building](README.md#building) has the presets. The ones every change runs:

```sh
cmake --preset host && cmake --build --preset host && ctest --preset host
cmake --preset embed-linux-x86_64 && cmake --build --preset embed-linux-x86_64 && ctest --preset embed-linux-x86_64
```

CI (`.github/workflows/ci.yml`) also builds the loader with VS.NET 2002, the embed cores for Linux (x86-64, i386,
arm64), macOS and Windows, and rebuilds the committed WebAssembly runtimes to their exact bytes.

## Code style

[docs/code-style.md](docs/code-style.md) is the code style every change follows: names, types, where state lives,
casts, comments and includes. It's [sa_modern's](https://github.com/Almamu/sa_modern/blob/main/docs/code-style.md),
so that code reads the same on both sides of the embedding. This section is what tools check.

**Formatting.** The code in `core/`, `include/`, `loader/`, `sdk/`, `tests/` and `mods/` is formatted by clang-format
with LLVM's style as it is: `.clang-format` is `BasedOnStyle: LLVM` and nothing else. `.clang-format-ignore` lists
what's left as it is: the headers the generators write (`include/gtasamf/mod/game.h`, `game_models.h`,
`gtasamf.h`, which `cmake/CheckHostInterfaceDrift.cmake` compares byte for byte) and the third-party code.
clang-format's output changes from one version to the next, so the project pins one, **21.1.8**:

```sh
nix shell nixpkgs#llvmPackages_21.clang-tools nixpkgs#python3   # or pip install clang-format==21.1.8
python3 tools/format.py            # formats in place, or only the files or folders given
python3 tools/format.py --check    # ci.yml's `format` job: fails on a file that isn't formatted
```

**Static analysis.** ci.yml's `static-analysis` job runs clang-tidy 21.1.8 with the repository's `.clang-tidy` (the
checks sa_modern runs) over the host build's units of `core/`, `loader/` and `tests/`:

```sh
cmake --preset host && cmake --build --preset host
python3 tools/tidy.py -p build/host          # --fix applies the checks' fixes
```

A finding is fixed, not silenced. Where the code is right and a check can't see it, say why on the line above a
`// NOLINTNEXTLINE(<check>)`. `.clang-tidy` lists what's left out and why.

**Names.** `tools/naming.yaml` is docs/code-style.md's naming as clang-tidy's `readability-identifier-naming` checks
it. `core/.clang-tidy` and `tests/.clang-tidy` add that check, with the same options, so `tools/tidy.py` and the
static-analysis job check the names of `core/` and `tests/` (the loader isn't renamed yet: docs/code-style.md).
`tools/rename.py` applies the naming across units and builds; it renamed the tree once, and is kept for code
brought in from before:

```sh
python3 tools/rename.py -p build/host -p build/embed-linux-x86_64   # then the build's errors: tools/rename_fixups.py
```

clang-format sorts the `#include`s of each block, a block being the lines between blank lines or comments. Where the
order matters, give those includes a block of their own with a comment saying why.

The reformat is one commit, listed in `.git-blame-ignore-revs`, and so is the rename. `git config blame.ignoreRevsFile
.git-blame-ignore-revs` makes `git blame` look past them, and GitHub's blame view does so by itself. To bring a branch
from before them across:

```sh
git merge <commit>~1                        # main as it was just before the reformat (or the rename)
python3 tools/format.py && git commit -am "format"    # for the rename: tools/rename.py, then the build's errors
git merge -X ours <commit>
git merge main
```

## Pull requests

- One feature or concern per pull request, against `main`, with its spec's tasks marked.
- The description says what changed, what was run (builds, tests, and on which game builds) and what's left.
  A change a player can see includes BEFORE / AFTER screenshots.
- Issues are `#NNNN`, another repository's `Almamu/<repo>#NNNN`. A pull request that leaves an issue open says
  "Refs", not "Fixes".
