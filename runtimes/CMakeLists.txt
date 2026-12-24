# gtasamf's language runtimes (spec 006, research R14): Lua and JavaScript interpreters built to
# WebAssembly with a WASI clang (wasi-sdk, or nixpkgs' pkgsCross.wasi32 clang + lld). The outputs
# (lua/lua.wasm, js/javascript.wasm) are committed with their provenance in README.md, so building
# the core never needs this toolchain; CI rebuilds them and compares the sha256 (task T027).
#   cmake -S runtimes -B build/runtimes -DGTASAMF_WASI_CC=wasm32-unknown-wasip1-clang
#   cmake --build build/runtimes
cmake_minimum_required(VERSION 3.20)
project(gtasamf_runtimes NONE)

if(NOT GTASAMF_WASI_CC)
  find_program(GTASAMF_WASI_CC NAMES wasm32-unknown-wasip1-clang wasm32-wasip1-clang wasm32-wasi-clang)
endif()
if(NOT GTASAMF_WASI_CC)
  message(FATAL_ERROR "set GTASAMF_WASI_CC to a WASI clang (wasi-sdk's bin/clang --target=wasm32-wasip1 works too)")
endif()
get_filename_component(_root "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# Legacy exception handling for setjmp/longjmp (WAMR's classic interpreter supports only that one),
# a reactor (no main), -O2. The feature set is otherwise the compiled mods' (contracts/mod-package.md).
set(GTASAMF_WASI_FLAGS -O2 -mexec-model=reactor -mcpu=mvp -mmutable-globals -msign-ext -mbulk-memory
    -mnontrapping-fptoint -mmultivalue -mexception-handling -mllvm -wasm-enable-sjlj
    -mllvm -wasm-use-legacy-eh=true -ffile-prefix-map=${_root}/=)

# Lua 5.5.1: everything but the stand-alone programs, the tests, io and os
set(_lua "${CMAKE_CURRENT_SOURCE_DIR}/lua/lua-5.5.1/src")
file(GLOB _lua_sources "${_lua}/*.c")
list(FILTER _lua_sources EXCLUDE REGEX "/(lua|luac|onelua|ltests|liolib|loslib)\\.c$")
set(_lua_out "${CMAKE_CURRENT_SOURCE_DIR}/lua/lua.wasm")
add_custom_command(OUTPUT "${_lua_out}"
  COMMAND "${GTASAMF_WASI_CC}" ${GTASAMF_WASI_FLAGS} -D_WASI_EMULATED_SIGNAL
          "-I${_lua}" "-I${_root}/include" "-I${CMAKE_CURRENT_SOURCE_DIR}/lua"
          ${_lua_sources} "${CMAKE_CURRENT_SOURCE_DIR}/lua/gtasamf_lua.c"
          "${CMAKE_CURRENT_SOURCE_DIR}/lua/gtasamf_lua_main.c"
          -o "${_lua_out}" -lsetjmp -lwasi-emulated-signal -Wl,--strip-debug
          "-Wl,-z,stack-size=262144" -Wl,--initial-memory=1048576 -Wl,--max-memory=33554432
  DEPENDS ${_lua_sources} "${CMAKE_CURRENT_SOURCE_DIR}/lua/gtasamf_lua.c"
          "${CMAKE_CURRENT_SOURCE_DIR}/lua/gtasamf_lua_main.c"
          "${CMAKE_CURRENT_SOURCE_DIR}/lua/gtasamf_lua_util.h" "${_root}/include/gtasamf/mod/gtasamf.h"
  VERBATIM)
add_custom_target(lua_runtime ALL DEPENDS "${_lua_out}")

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/js/CMakeLists.txt")
  include("${CMAKE_CURRENT_SOURCE_DIR}/js/CMakeLists.txt")
endif()
