# Cross toolchain for the PC core: clang-cl + lld-link targeting 32-bit x86 Windows (MSVC ABI),
# static CRT. On Linux the Windows SDK and MSVC CRT/STL come from `xwin splat` (GTASAMF_XWIN_ROOT).
# On Windows with MSVC installed, the xwin paths are skipped.

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

set(CMAKE_C_COMPILER clang-cl)
set(CMAKE_CXX_COMPILER clang-cl)
set(CMAKE_LINKER lld-link)
set(CMAKE_RC_COMPILER llvm-rc)
set(CMAKE_AR llvm-lib)

# Only compile during compiler detection: linking needs the SDK paths set below.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(_gtasamf_target_flags "--target=i686-pc-windows-msvc")

if(NOT CMAKE_HOST_WIN32)
  if(DEFINED ENV{GTASAMF_XWIN_ROOT})
    set(GTASAMF_XWIN_ROOT "$ENV{GTASAMF_XWIN_ROOT}" CACHE PATH "xwin splat output")
  endif()
  if(NOT GTASAMF_XWIN_ROOT OR NOT EXISTS "${GTASAMF_XWIN_ROOT}/crt/include")
    message(FATAL_ERROR
      "GTASAMF_XWIN_ROOT is not set or has no crt/include. Run `fetch-xwin` in the dev shell "
      "(xwin --accept-license --arch x86 splat --output deps/xwin) and set GTASAMF_XWIN_ROOT.")
  endif()
  set(_x "${GTASAMF_XWIN_ROOT}")
  string(APPEND _gtasamf_target_flags
    " /imsvc${_x}/crt/include"
    " /imsvc${_x}/sdk/include/ucrt"
    " /imsvc${_x}/sdk/include/um"
    " /imsvc${_x}/sdk/include/shared")
  set(_gtasamf_link_flags
    "/libpath:${_x}/crt/lib/x86 /libpath:${_x}/sdk/lib/um/x86 /libpath:${_x}/sdk/lib/ucrt/x86")
endif()

set(CMAKE_C_FLAGS_INIT "${_gtasamf_target_flags}")
set(CMAKE_CXX_FLAGS_INIT "${_gtasamf_target_flags}")
# /MANIFEST:NO: no mt.exe step (none is needed for a plugin DLL).
set(CMAKE_SHARED_LINKER_FLAGS_INIT "/MANIFEST:NO ${_gtasamf_link_flags}")
set(CMAKE_EXE_LINKER_FLAGS_INIT "/MANIFEST:NO ${_gtasamf_link_flags}")
set(CMAKE_MODULE_LINKER_FLAGS_INIT "/MANIFEST:NO ${_gtasamf_link_flags}")
