# The JavaScript runtime (spec 006, research R14): quickjs-ng 0.19.0's engine, the generated
# binding and the loader. Included by runtimes/CMakeLists.txt (GTASAMF_WASI_CC, GTASAMF_WASI_FLAGS).
set(_qjs "${CMAKE_CURRENT_LIST_DIR}/quickjs-ng-0.19.0")
set(_js_sources "${_qjs}/quickjs.c" "${_qjs}/libregexp.c" "${_qjs}/libunicode.c" "${_qjs}/dtoa.c"
    "${CMAKE_CURRENT_LIST_DIR}/gtasamf_js.c" "${CMAKE_CURRENT_LIST_DIR}/gtasamf_js_main.c"
    "${CMAKE_CURRENT_LIST_DIR}/gtasamf_js_game.c")
set(_js_out "${CMAKE_CURRENT_LIST_DIR}/javascript.wasm")
add_custom_command(OUTPUT "${_js_out}"
  COMMAND "${GTASAMF_WASI_CC}" ${GTASAMF_WASI_FLAGS} -D_GNU_SOURCE "-I${_qjs}" "-I${_root}/include"
          "-I${CMAKE_CURRENT_LIST_DIR}" ${_js_sources} -o "${_js_out}" -lm -Wl,--strip-debug
          "-Wl,-z,stack-size=524288" -Wl,--initial-memory=2097152 -Wl,--max-memory=33554432
  DEPENDS ${_js_sources} "${CMAKE_CURRENT_LIST_DIR}/gtasamf_js_util.h" "${_root}/include/gtasamf/mod/gtasamf.h"
  VERBATIM)
add_custom_target(js_runtime ALL DEPENDS "${_js_out}")
