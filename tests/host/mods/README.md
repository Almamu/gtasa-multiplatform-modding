# Pre-built test modules

The host tests (spec 006) load real `.wasm` mods. So that `ctest --preset host` runs anywhere,
including machines without a wasm-capable clang (CI's MSVC jobs, the laptop), the modules the tests
need are committed here, one folder per mod, exactly as `mods/` builds them:

```text
tests/host/mods/<id>/mod.wasm
tests/host/mods/<id>/mod.ini
tests/host/mods/<id>/assets/...   (if any)
```

Rebuild them after changing a test mod, `sdk/runtime/` or `api/host-interface.json`:

```sh
cmake -S mods -B build/mods -DGTASAMF_MODS_OUTPUT=$PWD/tests/host/mods \
      [-DGTASAMF_WASM_RESOURCE_DIR=<clang resource dir>] [-DGTASAMF_PACK=<gtasamf-pack>]
cmake --build build/mods   # Rust mods need cargo + the wasm32 target; -DGTASAMF_MODS_RUST=OFF skips them
```

`SHA256SUMS` lists every committed module. CI rebuilds them and fails if a hash differs
(task T063).
