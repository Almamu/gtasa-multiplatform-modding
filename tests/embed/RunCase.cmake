# Runs one embed-harness case in a fresh directory with its own copy of the harness (002 T020):
# no two cases share a log folder, and on Windows the log goes next to the copied exe (the real
# rule). Usage: cmake -DEXE=<harness> -DCASE=<name> -DDIR=<case dir> [-DEXTRA=<files>]
#                     [-DEMULATOR=<wine>] [-DRUNS=<case,case,...>] -P RunCase.cmake
file(REMOVE_RECURSE "${DIR}")
file(MAKE_DIRECTORY "${DIR}/bin" "${DIR}/user")
get_filename_component(_name "${EXE}" NAME)
file(COPY "${EXE}" DESTINATION "${DIR}/bin")
foreach(_f IN LISTS EXTRA)
  file(COPY "${_f}" DESTINATION "${DIR}/bin")
endforeach()
string(REPLACE "," ";" RUNS "${RUNS}")
if(NOT RUNS)
  set(RUNS "${CASE}")
endif()
foreach(_c IN LISTS RUNS)
  execute_process(COMMAND ${EMULATOR} "${DIR}/bin/${_name}" "${_c}" "${DIR}"
                  WORKING_DIRECTORY "${DIR}" RESULT_VARIABLE _rc OUTPUT_VARIABLE _out
                  ERROR_VARIABLE _err)
  message("${_out}")
  if(NOT _rc EQUAL 0)
    message(FATAL_ERROR "case ${_c} failed (${_rc}):\n${_err}")
  endif()
endforeach()
