# CTest guard (T056, SC-006, constitution Principle II): the loader must stay small enough to
# review in one sitting. Counts non-blank, non-comment-only lines in loader/**/*.cpp and *.h.
# Usage: cmake -DROOT=<repo> -DLIMIT=500 -P CheckLoaderSize.cmake

file(GLOB_RECURSE _files "${ROOT}/loader/*.cpp" "${ROOT}/loader/*.h")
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
message(STATUS "loader_size: ${_total} lines of code (limit ${LIMIT})")
if(_total GREATER LIMIT)
  message(FATAL_ERROR "The loader has ${_total} lines of code, over the ${LIMIT} limit (SC-006)")
endif()
