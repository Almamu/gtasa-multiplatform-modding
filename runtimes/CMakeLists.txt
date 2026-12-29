# gtasamf's language runtimes (spec 006, research R14, R18): Lua and JavaScript interpreters built to
# WebAssembly with a WASI clang (wasi-sdk, or nixpkgs' pkgsCross.wasi32 clang + lld), and Lua through
# Binaryen's wasm-opt (Asyncify, research R18). The outputs (lua/lua.wasm, js/javascript.wasm) are
# committed with their provenance in README.md, so building the core never needs this toolchain;
# CI rebuilds them and compares the sha256 (task T027).
#   cmake -S runtimes -B build/runtimes -DGTASAMF_WASI_CC=wasm32-unknown-wasip1-clang \
#         -DGTASAMF_WASM_OPT=<binaryen's wasm-opt, by its full path>
# Keep binaryen OFF the PATH: clang's WebAssembly driver runs any wasm-opt it finds on the PATH after
# linking at -O2, which strips the name section Asyncify's removelist needs and changes the bytes.
#   cmake --build build/runtimes
cmake_minimum_required(VERSION 3.20)
project(gtasamf_runtimes NONE)

if(NOT GTASAMF_WASI_CC)
  find_program(GTASAMF_WASI_CC NAMES wasm32-unknown-wasip1-clang wasm32-wasip1-clang wasm32-wasi-clang)
endif()
if(NOT GTASAMF_WASI_CC)
  message(FATAL_ERROR "set GTASAMF_WASI_CC to a WASI clang (wasi-sdk's bin/clang --target=wasm32-wasip1 works too)")
endif()
if(NOT GTASAMF_WASM_OPT)
  message(FATAL_ERROR "set GTASAMF_WASM_OPT to Binaryen's wasm-opt, by its full path (the Lua runtime needs its Asyncify pass)")
endif()
# clang runs a wasm-opt it finds on the PATH after linking (-O2): that would strip the names the
# Asyncify removelist needs and change the committed bytes
find_program(_gtasamf_path_wasm_opt NAMES wasm-opt NO_CACHE)
if(_gtasamf_path_wasm_opt)
  message(FATAL_ERROR "wasm-opt is on the PATH (${_gtasamf_path_wasm_opt}): take binaryen off it and pass GTASAMF_WASM_OPT instead")
endif()
get_filename_component(_root "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# A reactor (no main), -O2, and no exception handling: WAMR's fast interpreter has none (R17, R18).
# The feature set is otherwise the compiled mods' (contracts/mod-package.md).
set(GTASAMF_WASI_FLAGS -O2 -mexec-model=reactor -mcpu=mvp -mmutable-globals -msign-ext -mbulk-memory
    -mnontrapping-fptoint -mmultivalue -ffile-prefix-map=${_root}/=)

# Lua 5.5.1: everything but the stand-alone programs, the tests, io and os. Its throw and try are
# gtasamf_lua_throw.h's (an Asyncify unwind instead of longjmp, R18), with an empty <setjmp.h>
# (lua/shim) since ldo.c includes it; the Lua sources are unmodified.
set(_lua "${CMAKE_CURRENT_SOURCE_DIR}/lua/lua-5.5.1/src")
file(GLOB _lua_sources "${_lua}/*.c")
list(FILTER _lua_sources EXCLUDE REGEX "/(lua|luac|onelua|ltests|liolib|loslib)\\.c$")
set(_lua_dir "${CMAKE_CURRENT_SOURCE_DIR}/lua")
set(_lua_linked "${CMAKE_CURRENT_BINARY_DIR}/lua-linked.wasm")
set(_lua_out "${_lua_dir}/lua.wasm")
add_custom_command(OUTPUT "${_lua_out}"
  COMMAND "${GTASAMF_WASI_CC}" ${GTASAMF_WASI_FLAGS} -D_WASI_EMULATED_SIGNAL -Wno-invalid-noreturn
          "-I${_lua_dir}/shim" -include "${_lua_dir}/gtasamf_lua_throw.h"
          "-I${_lua}" "-I${_root}/include" "-I${_lua_dir}"
          ${_lua_sources} "${_lua_dir}/gtasamf_lua.c" "${_lua_dir}/gtasamf_lua_main.c" "${_lua_dir}/gtasamf_lua_game.c"
          "${_lua_dir}/gtasamf_lua_throw.c"
          -o "${_lua_linked}" -lwasi-emulated-signal -Wl,--strip-debug
          "-Wl,-z,stack-size=262144" -Wl,--initial-memory=1048576 -Wl,--max-memory=33554432
  COMMAND "${GTASAMF_WASM_OPT}" "${_lua_linked}" --asyncify
          --pass-arg=asyncify-removelist@gtasamf_lua_try -O2 -o "${_lua_out}"
  DEPENDS ${_lua_sources} "${_lua_dir}/gtasamf_lua.c" "${_lua_dir}/gtasamf_lua_main.c" "${_lua_dir}/gtasamf_lua_game.c"
          "${_lua_dir}/gtasamf_lua_throw.c" "${_lua_dir}/gtasamf_lua_throw.h" "${_lua_dir}/shim/setjmp.h"
          "${_lua_dir}/gtasamf_lua_util.h" "${_root}/include/gtasamf/mod/gtasamf.h"
  VERBATIM)
add_custom_target(lua_runtime ALL DEPENDS "${_lua_out}")

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/js/CMakeLists.txt")
  include("${CMAKE_CURRENT_SOURCE_DIR}/js/CMakeLists.txt")
endif()
