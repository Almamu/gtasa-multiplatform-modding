cmake_minimum_required(VERSION 3.25)
project(gtasamf LANGUAGES C CXX)

set(GTASAMF_LOADER_VERSION "0.1.0" CACHE STRING "Version of the loader (gtasamf.asi)")
set(GTASAMF_CORE_VERSION "0.1.0" CACHE STRING "Version of the core (gtasamf-core.dll)")
set(GTASAMF_CORE_ABI_MAJOR_OVERRIDE "" CACHE STRING
    "Test only: build the core reporting this ABI major (quickstart V6)")

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
  set(_gtasamf_target_is_pc ON)
else()
  set(_gtasamf_target_is_pc OFF)
endif()

option(GTASAMF_BUILD_PC "Build the PC loader (VC7) and, when targeting Windows, the PC core"
       ${_gtasamf_target_is_pc})
option(GTASAMF_BUILD_CORE "Build the core" ON)
if(_gtasamf_target_is_pc)
  option(GTASAMF_BUILD_HOST_TESTS "Build the host unit tests" OFF)
else()
  option(GTASAMF_BUILD_HOST_TESTS "Build the host unit tests" ON)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
enable_testing()

if(GTASAMF_BUILD_CORE OR GTASAMF_BUILD_HOST_TESTS)
  add_subdirectory(core)
endif()
if(GTASAMF_BUILD_PC)
  add_subdirectory(loader/pc)
endif()
if(GTASAMF_BUILD_HOST_TESTS)
  add_subdirectory(tests/host)
endif()
