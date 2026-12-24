# CTest guard (001 T045; 004 T006, SC-005): no code under core/ or loader/ may patch game memory,
# except the hook registry's patcher, core/platform/windows/hook_patch_win32.cpp, the only caller
# of MinHook (constitution Principle IV). third_party/ (MinHook itself) isn't scanned.
# Usage: cmake -DROOT=<repo> -P CheckNoGameWrites.cmake

set(_banned "VirtualProtect|VirtualProtectEx|WriteProcessMemory|FlushInstructionCache|MH_[A-Za-z]+")
set(_allowed "core/platform/windows/hook_patch_win32.cpp")
file(GLOB_RECURSE _files "${ROOT}/core/*.cpp" "${ROOT}/core/*.h"
                         "${ROOT}/loader/*.cpp" "${ROOT}/loader/*.h")
set(_hits "")
foreach(_f IN LISTS _files)
  file(RELATIVE_PATH _relf "${ROOT}" "${_f}")
  if(_relf STREQUAL _allowed)
    continue()
  endif()
  file(READ "${_f}" _text)
  string(REPLACE ";" "," _text "${_text}")   # ";" and brackets would split or join CMake list items
  string(REPLACE "[" "(" _text "${_text}")
  string(REPLACE "]" ")" _text "${_text}")
  string(REPLACE "\n" ";" _lines "${_text}")
  list(LENGTH _lines _count)
  if(_count EQUAL 0)
    continue()
  endif()
  math(EXPR _last "${_count} - 1")
  foreach(_i RANGE 0 ${_last})
    list(GET _lines ${_i} _line)
    if(_line MATCHES "(^|[^A-Za-z0-9_])(${_banned})([^A-Za-z0-9_]|$)")
      math(EXPR _n "${_i} + 1")
      file(RELATIVE_PATH _rel "${ROOT}" "${_f}")
      list(APPEND _hits "${_rel}:${_n}: ${CMAKE_MATCH_2}")
    endif()
  endforeach()
endforeach()
if(_hits)
  string(REPLACE ";" "\n  " _msg "${_hits}")
  message(FATAL_ERROR "Memory-patching APIs are not allowed yet:\n  ${_msg}")
endif()
message(STATUS "no_game_memory_writes: ok")
