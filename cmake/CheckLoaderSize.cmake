# CTest guard (T056, SC-006, constitution Principle II): the loader must stay small enough to
# review in one sitting. Counts non-blank, non-comment-only lines of the ASI loader (loader/pc,
# common, win32) or, with SUBDIR, of other folders (the embed glue: loader/embed, 002 SC-006).
# Usage: cmake -DROOT=<repo> -DLIMIT=500 [-DSUBDIR=loader/embed] -P CheckLoaderSize.cmake

if(NOT SUBDIR)
  set(SUBDIR "loader/pc,loader/common,loader/win32") # the ASI loader
endif()
string(REPLACE "," ";" _dirs "${SUBDIR}")
set(_files "")
foreach(_d IN LISTS _dirs)
  file(GLOB_RECURSE _f "${ROOT}/${_d}/*.cpp" "${ROOT}/${_d}/*.h")
  list(APPEND _files ${_f})
endforeach()
set(_total 0)
foreach(_f IN LISTS _files)
  file(READ "${_f}" _text)
  string(REPLACE ";" "," _text "${_text}")   # ";" and brackets would split or join CMake list items
  string(REPLACE "[" "(" _text "${_text}")
  string(REPLACE "]" ")" _text "${_text}")
  string(REPLACE "\r" "" _text "${_text}")
  string(REPLACE "\n" ";" _lines "${_text}")
  foreach(_line IN LISTS _lines)
    if(_line MATCHES "^[ \t]*$" OR _line MATCHES "^[ \t]*(//|/\\*|\\*)")
      continue()
    endif()
    math(EXPR _total "${_total} + 1")
  endforeach()
endforeach()
message(STATUS "${SUBDIR} size: ${_total} lines of code (limit ${LIMIT})")
if(_total GREATER LIMIT)
  message(FATAL_ERROR "The loader has ${_total} lines of code, over the ${LIMIT} limit (SC-006)")
endif()
