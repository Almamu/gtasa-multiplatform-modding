# WAMR (WebAssembly Micro Runtime), vendored

The core's WebAssembly engine (spec 006, research R1 and R14).

- Upstream: <https://github.com/bytecodealliance/wasm-micro-runtime>
- Version: **2.4.6**, tag `WAMR-2.4.6`, commit `0fa421193212b3fb45c7f59ec53662cc2851fcc7`
- Source: `https://github.com/bytecodealliance/wasm-micro-runtime/archive/refs/tags/WAMR-2.4.6.tar.gz`,
  sha256 `6a8de3f74671a72698b4bd61a96c1ce8966db077b2adad7b720757cfd9caff62`
- Licence: Apache-2.0 with LLVM exception (`LICENSE`, `ATTRIBUTIONS.md`)
- **One local patch**, `patches/0001-switch-dispatch-exception-handlers.patch` (applied in the tree):
  in the classic interpreter's switch dispatch (every MSVC build: no labels-as-values), a caught
  exception restarted the THROW handler's inner loop instead of dispatching the next opcode
  (`HANDLE_OP_END()` is `continue;` there), so Lua's errors in script mods crashed or escaped
  `pcall` on Windows. Found by 006's W3 runs; CI runs the host tests in switch mode too. To report
  upstream.

## Subset kept

Only what the core compiles:

- `core/config.h`, `core/version.h`;
- `core/iwasm/common`, `core/iwasm/interpreter`, `core/iwasm/include`, and the AOT headers
  `core/iwasm/aot/*.h` and `core/iwasm/compilation/aot.h` (headers only: the common code includes
  them whatever the build options; no AOT code is compiled);
- `core/shared/utils`, `core/shared/mem-alloc`;
- `core/shared/platform/{include,common,windows,linux,darwin}`.

Upstream's build scripts, samples, tests, AOT, JIT, WASI libraries and other platforms are left
out (the `SConscript` files too). `core/CMakeLists.txt` compiles the subset itself
(`gtasamf_add_wamr`) with:

- the classic interpreter (`WASM_ENABLE_INTERP=1`, `WASM_ENABLE_FAST_INTERP=0`);
- legacy exception handling (`WASM_ENABLE_EXCE_HANDLING=1`, for the Lua runtime, R14) and
  instruction metering (`WASM_ENABLE_INSTRUCTION_METERING=1`, R2);
- no AOT, no JIT, no libc-builtin, no WASI;
- **software bounds checks only** (`WASM_DISABLE_HW_BOUND_CHECK=1`,
  `WASM_DISABLE_STACK_HW_BOUND_CHECK=1`), so WAMR installs no signal or exception handlers in the
  game's process;
- the portable `invokeNative_general.c` on every target (no assembly). It follows only the 32-bit
  convention, so gtasamf registers every host function through `wasm_runtime_register_natives_raw`
  (one 64-bit slot per argument, see `raw_native<>` in `core/common/mods/runtime.h`) and never
  reaches `invokeNative` on any target; the file is linked only because WAMR references it.

To update: replace the subset with the new release's, update this file, and rebuild every core
variant.
