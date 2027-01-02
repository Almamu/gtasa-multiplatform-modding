cmake_minimum_required(VERSION 3.25)
project(gtasamf LANGUAGES C CXX)

# The versions, bumped with every merged change to what they name (CONTRIBUTING.md). Plain variables, not cache
# entries: a bump applies to existing build folders too.
set(GTASAMF_LOADER_VERSION "0.3.0") # the entrypoints (gtasamf.asi, the embed glue)
set(GTASAMF_CORE_VERSION "0.7.4") # the core
# The source commit, shown where no version is set (specs/005-pause-menu-ui research R8).
set(GTASAMF_CORE_REVISION "unknown")
find_package(Git QUIET)
if(GIT_FOUND)
  execute_process(COMMAND "${GIT_EXECUTABLE}" rev-parse --short=9 HEAD
                  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" OUTPUT_VARIABLE _gtasamf_rev
                  OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET RESULT_VARIABLE _gtasamf_rev_rc)
  if(_gtasamf_rev_rc EQUAL 0 AND _gtasamf_rev)
    set(GTASAMF_CORE_REVISION "${_gtasamf_rev}")
    execute_process(COMMAND "${GIT_EXECUTABLE}" diff --quiet HEAD
                    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" RESULT_VARIABLE _gtasamf_dirty
                    ERROR_QUIET)
    if(NOT _gtasamf_dirty EQUAL 0)
      string(APPEND GTASAMF_CORE_REVISION "-dirty")
    endif()
  endif()
endif()
set(GTASAMF_CORE_ABI_MAJOR_OVERRIDE "" CACHE STRING
    "Test only: build the core reporting this ABI major (quickstart V6)")

# Embedding (specs/002-sa-modern-embed): a host such as sa_modern links gtasamf_embed.
option(GTASAMF_BUILD_EMBED "Build gtasamf_embed, the core for embedding hosts" OFF)
option(GTASAMF_EMBED_ONLY "Configure only gtasamf_embed (what a host's build uses)" OFF)
set(GTASAMF_TEST_FAULT_ON_START "" CACHE STRING
    "Test only: fault during the embedded core's start (empty, throw or seh)")
set_property(CACHE GTASAMF_TEST_FAULT_ON_START PROPERTY STRINGS "" throw seh)
option(GTASAMF_TEST_EMPTY_REVISION "Test only: the embed glue declares an empty revision" OFF)
# Symbols file loading (specs/003-asi-symbol-loading).
option(GTASAMF_TEST_SYMBOL_PROBE "Test only: the PC core reads three known game data after loading symbols" OFF)
option(GTASAMF_TEST_UI_FAULT_PANELS "Test only: the PC core registers two UI panels that fail (one throws, one faults)" OFF)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
  set(_gtasamf_target_is_pc ON)
else()
  set(_gtasamf_target_is_pc OFF)
endif()

if(GTASAMF_EMBED_ONLY)
  set(GTASAMF_BUILD_EMBED ON CACHE BOOL "" FORCE)
  set(GTASAMF_BUILD_PC OFF CACHE BOOL "" FORCE)
  set(GTASAMF_BUILD_HOST_TESTS OFF CACHE BOOL "" FORCE)
endif()

option(GTASAMF_BUILD_PC "Build the PC loader (VC7) and, when targeting Windows, the PC core"
       ${_gtasamf_target_is_pc})
option(GTASAMF_BUILD_CORE "Build the core" ON)
option(GTASAMF_BUILD_SDK "Build the mod SDK's host tools (gtasamf-pack)" OFF)
if(_gtasamf_target_is_pc)
  option(GTASAMF_BUILD_HOST_TESTS "Build the host unit tests" OFF)
else()
  option(GTASAMF_BUILD_HOST_TESTS "Build the host unit tests" ON)
endif()

# Hosts' executables may be position-independent (sa_modern's Linux build is PIE); the static CRT
# matches sa_modern's MSVC builds (/MT) and the PC core.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
if(NOT GTASAMF_EMBED_ONLY)
  enable_testing()
endif()

if(GTASAMF_BUILD_CORE OR GTASAMF_BUILD_HOST_TESTS OR GTASAMF_BUILD_EMBED)
  add_subdirectory(core)
endif()
if(GTASAMF_BUILD_PC)
  add_subdirectory(loader/pc)
endif()
# The PC core's Windows-only tests (symbols backend), where the PC core is built
if(GTASAMF_BUILD_PC AND GTASAMF_BUILD_CORE AND WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
  add_subdirectory(tests/pc)
endif()
# The mod SDK's host tool (006): built with the host tests, and on its own with -DGTASAMF_BUILD_SDK=ON
if(GTASAMF_BUILD_HOST_TESTS OR GTASAMF_BUILD_SDK)
  add_subdirectory(sdk/pack)
endif()
if(GTASAMF_BUILD_HOST_TESTS)
  add_subdirectory(tests/host)
endif()
if(GTASAMF_BUILD_EMBED AND NOT GTASAMF_EMBED_ONLY)
  add_subdirectory(tests/embed)
endif()
