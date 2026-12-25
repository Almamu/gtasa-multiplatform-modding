# Language runtimes

The interpreters for script mods (spec 006, research R13–R16; constitution I and VII v2.4.0): each
is built to one WebAssembly module with wasi-sdk, with gtasamf's generated binding and a loader.
The built modules are committed and embedded in the core, so builds without wasi-sdk (MSVC on the
laptop) don't need it; CI rebuilds them and checks the sha256 below.

| Runtime | Upstream | Version | Source sha256 | Licence |
|---|---|---|---|---|
| Lua | <https://www.lua.org/ftp/lua-5.5.1.tar.gz> | 5.5.1 | `1c4b4068d67061f2a2231ad2b5422e77acea1487ea9890f6320af614f4373dce` | MIT (`lua-5.5.1/src/lua.h`) |
| JavaScript | quickjs-ng, tag `v0.19.0` (commit `1be9d97be830a174ac53ff64fa3d819d264c62df`), <https://github.com/quickjs-ng/quickjs/archive/refs/tags/v0.19.0.tar.gz> | 0.19.0 | `99e20b45dc75293abad3a795957de1a5302e16bdbc707c93550aaf20c9891baf` | MIT (`quickjs-ng-0.19.0/LICENSE`) |

Both are **unmodified**. Kept: Lua's `src/` (the interpreter `lua.c` and compiler `luac.c` aren't
built) and `README`; quickjs-ng's engine sources (`quickjs.c`, `libregexp`, `libunicode`, `dtoa`,
`cutils.h`, `list.h`, the built-in headers) and `LICENSE`, without its `quickjs-libc`, tools and
tests.

## Built modules

| File | Built with | sha256 |
|---|---|---|
| `lua/lua.wasm` | Lua 5.5.1 + `lua/gtasamf_lua*.{c,h}` and `lua/shim/setjmp.h`, clang 21.1.8 + wasi-libc 32 (nixpkgs `c555305170f8bdcc9d420912c04cdf3d6d61d08c`, `pkgsCross.wasi32`), then Binaryen 133's `wasm-opt --asyncify` (the same nixpkgs; research R18) | `8d67e3d5a33ec37cb10ec2df3d2c6beaa50699914d050fe4e7e85eabfa3acca8` |
| `js/javascript.wasm` | quickjs-ng 0.19.0 + `js/gtasamf_js*.{c,h}`, the same toolchain | `eb4f55624f1e170f4cb1bd00d38e71f4307ade266eca07c457bb66132fb9745e` |

Rebuild with `cmake -S runtimes -B build/runtimes -DGTASAMF_WASI_CC=wasm32-unknown-wasip1-clang
-DGTASAMF_WASM_OPT=<full path of binaryen's wasm-opt>` and `cmake --build build/runtimes`, with binaryen
**not** on the PATH (clang runs any wasm-opt it finds there after linking, which changes the bytes); with the same toolchain the bytes are identical (CI job `runtimes`).
Lua is built without `io`, `os` and `debug`; both get only gtasamf's WASI subset (research R14).
The bindings `gtasamf_lua.c` and `gtasamf_js.c` are generated from `api/host-interface.json`.
Neither module uses WebAssembly exception handling (gtasamf runs mods on WAMR's fast interpreter,
research R17). Lua's errors are an Asyncify unwind instead of `longjmp`: `lua/gtasamf_lua_throw.{c,h}`
replace its `LUAI_THROW` and `LUAI_TRY`, which Lua leaves to the build, so its sources stay
unmodified (research R18).
