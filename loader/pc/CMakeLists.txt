# PC loader (gtasamf.asi), built with the real VS.NET 2002 toolchain (research R1, FR-023).

option(GTASAMF_BUILD_LOADER_VC7 "Build gtasamf.asi with VS.NET 2002 (needs GTASAMF_VC7_ROOT)" ON)

configure_file(gtasamf_loader_version.h.in
               "${CMAKE_CURRENT_BINARY_DIR}/generated/gtasamf_loader_version.h" @ONLY)

set(_loader_sources
  "${CMAKE_CURRENT_SOURCE_DIR}/loader.cpp"
  "${gtasamf_SOURCE_DIR}/loader/win32/win32_log.cpp"
  "${gtasamf_SOURCE_DIR}/loader/win32/win32_paths.cpp"
  "${gtasamf_SOURCE_DIR}/loader/common/abi_compat.cpp"
  "${gtasamf_SOURCE_DIR}/loader/common/log_line.cpp"
  "${gtasamf_SOURCE_DIR}/loader/common/log_rotation.cpp")
set(_embed_glue_sources
  "${gtasamf_SOURCE_DIR}/loader/embed/embed.cpp"
  "${gtasamf_SOURCE_DIR}/loader/embed/embed_win32.cpp")
set(_loader_includes
  "${gtasamf_SOURCE_DIR}/include"
  "${gtasamf_SOURCE_DIR}/loader/common"
  "${gtasamf_SOURCE_DIR}/loader/win32"
  "${gtasamf_SOURCE_DIR}/loader/embed"
  "${CMAKE_CURRENT_SOURCE_DIR}"
  "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(GLOB _loader_headers CONFIGURE_DEPENDS
  "${gtasamf_SOURCE_DIR}/include/gtasamf/*.h"
  "${gtasamf_SOURCE_DIR}/loader/common/*.h"
  "${gtasamf_SOURCE_DIR}/loader/win32/*.h"
  "${gtasamf_SOURCE_DIR}/loader/embed/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.h")

if(GTASAMF_BUILD_LOADER_VC7)
  include(Vc7)
  gtasamf_vc7_add_dll(
    NAME gtasamf.asi
    TARGET gtasamf_loader
    SOURCES ${_loader_sources}
    INCLUDES ${_loader_includes}
    DEPENDS ${_loader_headers} "${CMAKE_CURRENT_BINARY_DIR}/generated/gtasamf_loader_version.h"
    LIBS kernel32.lib)
  # The Windows embed glue is entrypoint code too (002 research R7): compiled (not linked: its core is
  # the host's) with cl 13.00.
  gtasamf_vc7_compile_check(
    TARGET gtasamf_embed_glue_vc7_check
    SOURCES ${_embed_glue_sources}
    INCLUDES ${_loader_includes}
    DEPENDS ${_loader_headers})
endif()

# Secondary dialect check (FR-023) for machines without VC7 (CI): loader sources as strict
# C++98 and boundary headers as C89, with a GNU-style clang and mingw-w64's Win32 headers
# (GTASAMF_CXX98_COMPILER / GTASAMF_CXX98_TARGET / GTASAMF_WIN32_HEADERS; preset loader-check).
# Not done with clang-cl + xwin: the modern Windows SDK headers themselves need C++11. Where
# VC7 is available, the real cl 13.00 build above is the authoritative check.
set(GTASAMF_CXX98_COMPILER "" CACHE STRING "clang++ for the C++98 check (GNU-style driver)")
set(GTASAMF_CXX98_TARGET "i686-w64-mingw32" CACHE STRING "Target triple for the C++98 check")
set(GTASAMF_WIN32_HEADERS "" CACHE PATH "Win32 headers for the C++98 check (GNU-style driver)")

set(_check_cmds "")
set(_inc_flags "")
if(GTASAMF_CXX98_COMPILER AND GTASAMF_WIN32_HEADERS)
  foreach(_i IN LISTS _loader_includes)
    list(APPEND _inc_flags "-I${_i}")
  endforeach()
  set(_gnu_check "${GTASAMF_CXX98_COMPILER}" "--target=${GTASAMF_CXX98_TARGET}" -fsyntax-only
      -pedantic -Werror -nostdlibinc -isystem "${GTASAMF_WIN32_HEADERS}" ${_inc_flags})
  foreach(_src IN LISTS _loader_sources _embed_glue_sources)
    list(APPEND _check_cmds COMMAND ${_gnu_check} -x c++ -std=c++98 "${_src}")
  endforeach()
  foreach(_h boundary.h embed.h types.h)
    list(APPEND _check_cmds COMMAND ${_gnu_check} -x c -std=c89
         "${gtasamf_SOURCE_DIR}/include/gtasamf/${_h}")
  endforeach()
endif()

if(_check_cmds)
  add_custom_command(
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/loader_cxx98_check.stamp"
    ${_check_cmds}
    COMMAND "${CMAKE_COMMAND}" -E touch "${CMAKE_CURRENT_BINARY_DIR}/loader_cxx98_check.stamp"
    DEPENDS ${_loader_sources} ${_embed_glue_sources} ${_loader_headers}
    COMMENT "Checking loader sources as C++98 and boundary headers as C89"
    VERBATIM)
  add_custom_target(loader_cxx98_check ALL
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/loader_cxx98_check.stamp")
else()
  message(STATUS "loader_cxx98_check skipped: set "
                 "GTASAMF_CXX98_COMPILER and GTASAMF_WIN32_HEADERS to enable it")
endif()
