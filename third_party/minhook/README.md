# MinHook (vendored)

The hooking library the PC core uses for its entry hooks (specs/004-asi-symbol-hooks, research R2).

- **Upstream**: <https://github.com/TsudaKageyu/minhook>
- **Version**: tag `v1.3.4`, commit `c3fcafdc10146beb5919319d0683e44e3c30d537`
- **Downloaded**: 2026-12-23, the tag's tarball from the GitHub API
  (sha256 `3f9a4c9801f9ae39ef45a5aae699b3a530c087533c6c324fce0919d82147b642`)
- **Licence**: BSD-2-Clause, `LICENSE.txt` (MinHook and its bundled Hacker Disassembler Engine);
  authors in `AUTHORS.txt`
- **Kept**: `include/`, `src/` (with `src/hde/`), `LICENSE.txt`, `AUTHORS.txt`. Left out: upstream's
  build files (`build/`, `cmake/`, `CMakeLists.txt`, `dll_resources/`) and README.
- **Modified**: nothing. To update, replace these files from a new tag and update this file.

Built into the PC core DLL only (`gtasamf_minhook`, `core/CMakeLists.txt`); never into the
embedded core. Only `core/platform/windows/hook_patch_win32.cpp` may call it.
