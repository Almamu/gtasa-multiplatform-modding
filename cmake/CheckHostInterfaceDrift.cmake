# CTest host_interface_drift (spec 006, T006): the committed generated files must equal a fresh run
# of cmake/GenerateHostInterface.cmake over api/host-interface.json.
# Usage: cmake -DROOT=<repo> -DTMP=<scratch dir> -P CheckHostInterfaceDrift.cmake
file(REMOVE_RECURSE "${TMP}")
execute_process(COMMAND "${CMAKE_COMMAND}" -DDEF=${ROOT}/api/host-interface.json -DOUT=${TMP}
                        -P ${ROOT}/cmake/GenerateHostInterface.cmake RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "generator failed")
endif()
set(_drift "")
foreach(f include/gtasamf/mod/gtasamf.h core/common/mods/host_api_table.inc docs/api/host-interface-v1.md
          sdk/rust/gtasamf/src/lib.rs runtimes/lua/gtasamf_lua.c runtimes/js/gtasamf_js.c
          include/gtasamf/mod/game.h include/gtasamf/mod/game_models.h sdk/rust/gtasamf/src/game.rs
          sdk/rust/gtasamf/src/game_models.rs core/common/mods/game_values.inc docs/api/game-values.md)
  execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files "${TMP}/${f}" "${ROOT}/${f}" RESULT_VARIABLE same)
  if(NOT same EQUAL 0)
    list(APPEND _drift "${f}")
  endif()
endforeach()
if(_drift)
  string(REPLACE ";" "\n  " _m "${_drift}")
  message(FATAL_ERROR "out of date with api/host-interface.json (regenerate with "
          "cmake -DDEF=api/host-interface.json -DOUT=. -P cmake/GenerateHostInterface.cmake):\n  ${_m}")
endif()
message(STATUS "host_interface_drift: ok")
