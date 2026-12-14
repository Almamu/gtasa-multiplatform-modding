# Drives the VS.NET 2002 toolchain (cl 13.00.9466, LINK 7.00) as custom commands (research R1).
# The toolchain uses gtasa-pc-matching's deps/vc7 layout and is pointed to by GTASAMF_VC7_ROOT.
# It runs natively on Windows and under wine elsewhere (via cmake/vc7-run.sh).

include_guard(GLOBAL)

if(DEFINED ENV{GTASAMF_VC7_ROOT} AND NOT GTASAMF_VC7_ROOT)
  set(GTASAMF_VC7_ROOT "$ENV{GTASAMF_VC7_ROOT}" CACHE PATH "VS.NET 2002 toolchain (deps/vc7 layout)")
endif()
set(GTASAMF_VC7_ROOT "${GTASAMF_VC7_ROOT}" CACHE PATH "VS.NET 2002 toolchain (deps/vc7 layout)")

foreach(_piece BIN/CL.EXE BIN/LINK.EXE INCLUDE LIB PLATFORMSDK/Include PLATFORMSDK/lib)
  if(NOT GTASAMF_VC7_ROOT OR NOT EXISTS "${GTASAMF_VC7_ROOT}/${_piece}")
    message(FATAL_ERROR
      "VS.NET 2002 toolchain not found: '${GTASAMF_VC7_ROOT}/${_piece}' is missing. Set "
      "GTASAMF_VC7_ROOT to a deps/vc7 folder (gtasa-pc-matching's gtasa-buildtools.zip, its "
      "tools/fetch-deps.py, or your own install).")
  endif()
endforeach()

# Converts a host path to the form cl/link read: unchanged on Windows, Z:\... under wine.
function(gtasamf_vc7_winpath out path)
  if(CMAKE_HOST_WIN32)
    file(TO_NATIVE_PATH "${path}" _p)
  else()
    string(REPLACE "/" "\\" _p "Z:${path}")
  endif()
  set(${out} "${_p}" PARENT_SCOPE)
endfunction()

gtasamf_vc7_winpath(_inc1 "${GTASAMF_VC7_ROOT}/INCLUDE")
gtasamf_vc7_winpath(_inc2 "${GTASAMF_VC7_ROOT}/PLATFORMSDK/Include")
gtasamf_vc7_winpath(_lib1 "${GTASAMF_VC7_ROOT}/LIB")
gtasamf_vc7_winpath(_lib2 "${GTASAMF_VC7_ROOT}/PLATFORMSDK/lib")

set(GTASAMF_VC7_ENV "INCLUDE=${_inc1}\;${_inc2}" "LIB=${_lib1}\;${_lib2}")
if(CMAKE_HOST_WIN32)
  set(GTASAMF_VC7_LAUNCHER "")
else()
  find_program(GTASAMF_WINE wine REQUIRED)
  list(APPEND GTASAMF_VC7_ENV
    "WINEPREFIX=${gtasamf_BINARY_DIR}/wine"
    "WINEDEBUG=-all"
    "WINEDLLOVERRIDES=mscoree,mshtml=")
  set(GTASAMF_VC7_LAUNCHER sh "${gtasamf_SOURCE_DIR}/cmake/vc7-run.sh")
endif()

# Configure-time check: the compiler must be exactly cl 13.00.9466.
execute_process(
  COMMAND ${CMAKE_COMMAND} -E env ${GTASAMF_VC7_ENV}
          ${GTASAMF_VC7_LAUNCHER} "${GTASAMF_VC7_ROOT}/BIN/CL.EXE"
  OUTPUT_VARIABLE _cl_out ERROR_VARIABLE _cl_err RESULT_VARIABLE _cl_rc)
if(NOT "${_cl_out}${_cl_err}" MATCHES "13\\.00\\.9466")
  message(FATAL_ERROR "Expected cl 13.00.9466 (VS.NET 2002), got: ${_cl_out}${_cl_err}")
endif()
message(STATUS "VS.NET 2002 cl 13.00.9466 found in ${GTASAMF_VC7_ROOT}")

# gtasamf_vc7_add_dll(NAME <file> TARGET <target> SOURCES <...> INCLUDES <...> DEPENDS <...>
#                     LIBS <...>)
# Compiles each source with cl (/MT static CRT) and links them into a DLL named <file> in
# gtasamf_BINARY_DIR. The target is part of ALL.
function(gtasamf_vc7_add_dll)
  cmake_parse_arguments(A "" "NAME;TARGET" "SOURCES;INCLUDES;DEPENDS;LIBS" ${ARGN})
  set(_objdir "${CMAKE_CURRENT_BINARY_DIR}/vc7-obj")
  file(MAKE_DIRECTORY "${_objdir}")

  set(_incflags "")
  foreach(_i IN LISTS A_INCLUDES)
    gtasamf_vc7_winpath(_w "${_i}")
    list(APPEND _incflags "/I${_w}")
  endforeach()

  set(_objs "")
  set(_winobjs "")
  foreach(_src IN LISTS A_SOURCES)
    get_filename_component(_name "${_src}" NAME_WE)
    set(_obj "${_objdir}/${_name}.obj")
    gtasamf_vc7_winpath(_wsrc "${_src}")
    gtasamf_vc7_winpath(_wobj "${_obj}")
    add_custom_command(
      OUTPUT "${_obj}"
      COMMAND ${CMAKE_COMMAND} -E env ${GTASAMF_VC7_ENV}
              ${GTASAMF_VC7_LAUNCHER} "${GTASAMF_VC7_ROOT}/BIN/CL.EXE"
              /nologo /c /W3 /O2 /MT /DWIN32 /D_WINDOWS /DNDEBUG /D_USRDLL
              ${_incflags} "/Fo${_wobj}" "${_wsrc}"
      DEPENDS "${_src}" ${A_DEPENDS}
      COMMENT "cl 13.00 ${_name}.cpp"
      VERBATIM)
    list(APPEND _objs "${_obj}")
    list(APPEND _winobjs "${_wobj}")
  endforeach()

  set(_out "${gtasamf_BINARY_DIR}/${A_NAME}")
  gtasamf_vc7_winpath(_wout "${_out}")
  add_custom_command(
    OUTPUT "${_out}"
    COMMAND ${CMAKE_COMMAND} -E env ${GTASAMF_VC7_ENV}
            ${GTASAMF_VC7_LAUNCHER} "${GTASAMF_VC7_ROOT}/BIN/LINK.EXE"
            /NOLOGO /DLL /RELEASE /INCREMENTAL:NO /MACHINE:X86 "/OUT:${_wout}"
            ${_winobjs} ${A_LIBS}
    DEPENDS ${_objs}
    COMMENT "LINK 7.00 ${A_NAME}"
    VERBATIM)
  add_custom_target(${A_TARGET} ALL DEPENDS "${_out}")
endfunction()

# gtasamf_vc7_compile_check(TARGET <target> SOURCES <...> INCLUDES <...> DEPENDS <...>)
# Compiles each source with cl 13.00 and links nothing: the dialect check for entrypoint code that
# is linked by someone else (the embed glue, linked into its host). The target is part of ALL.
function(gtasamf_vc7_compile_check)
  cmake_parse_arguments(A "" "TARGET" "SOURCES;INCLUDES;DEPENDS" ${ARGN})
  set(_objdir "${CMAKE_CURRENT_BINARY_DIR}/vc7-check-obj")
  file(MAKE_DIRECTORY "${_objdir}")
  set(_incflags "")
  foreach(_i IN LISTS A_INCLUDES)
    gtasamf_vc7_winpath(_w "${_i}")
    list(APPEND _incflags "/I${_w}")
  endforeach()
  set(_objs "")
  foreach(_src IN LISTS A_SOURCES)
    get_filename_component(_name "${_src}" NAME_WE)
    set(_obj "${_objdir}/${_name}.obj")
    gtasamf_vc7_winpath(_wsrc "${_src}")
    gtasamf_vc7_winpath(_wobj "${_obj}")
    add_custom_command(
      OUTPUT "${_obj}"
      COMMAND ${CMAKE_COMMAND} -E env ${GTASAMF_VC7_ENV}
              ${GTASAMF_VC7_LAUNCHER} "${GTASAMF_VC7_ROOT}/BIN/CL.EXE"
              /nologo /c /W3 /O2 /MT /DWIN32 /D_WINDOWS /DNDEBUG /DUNICODE /D_UNICODE
              ${_incflags} "/Fo${_wobj}" "${_wsrc}"
      DEPENDS "${_src}" ${A_DEPENDS}
      COMMENT "cl 13.00 (check) ${_name}.cpp"
      VERBATIM)
    list(APPEND _objs "${_obj}")
  endforeach()
  add_custom_target(${A_TARGET} ALL DEPENDS ${_objs})
endfunction()
