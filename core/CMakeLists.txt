# Core: platform-neutral logic (gtasamf_core_common, also built for host tests) plus the PC
# backend (gtasamf-core.dll), built with clang-cl/MSVC, C++20, static CRT.

set(_gen "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(GTASAMF_BUILD_CATALOG "${CMAKE_SOURCE_DIR}/data/builds/pc.tsv" CACHE FILEPATH
    "Build catalog compiled into the core (override only for tests)")
set(_catalog_tsv "${GTASAMF_BUILD_CATALOG}")
add_custom_command(
  OUTPUT "${_gen}/build_catalog_data.inc"
  COMMAND "${CMAKE_COMMAND}" "-DIN=${_catalog_tsv}" "-DOUT=${_gen}/build_catalog_data.inc"
          -P "${CMAKE_SOURCE_DIR}/cmake/GenerateBuildCatalog.cmake"
  DEPENDS "${_catalog_tsv}" "${CMAKE_SOURCE_DIR}/cmake/GenerateBuildCatalog.cmake"
  COMMENT "Generating build catalog from data/builds/pc.tsv"
  VERBATIM)

add_library(gtasamf_core_common STATIC
  common/build_catalog.cpp
  common/core_state.cpp
  common/log_format.cpp
  common/sha256.cpp
  common/startup_decision.cpp
  "${_gen}/build_catalog_data.inc")
target_include_directories(gtasamf_core_common
  PUBLIC "${CMAKE_SOURCE_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}"
  PRIVATE "${_gen}")
target_compile_features(gtasamf_core_common PUBLIC cxx_std_20)
set_target_properties(gtasamf_core_common PROPERTIES CXX_EXTENSIONS OFF)

if(GTASAMF_BUILD_PC AND GTASAMF_BUILD_CORE AND WIN32)
  add_library(gtasamf-core SHARED
    platform/pc/core_entry.cpp
    platform/pc/dllmain.cpp
    platform/pc/exe_fingerprint.cpp
    platform/pc/log_sink_win32.cpp)
  target_link_libraries(gtasamf-core PRIVATE gtasamf_core_common kernel32)
  target_compile_definitions(gtasamf-core PRIVATE
    GTASAMF_BUILDING_CORE
    "GTASAMF_CORE_VERSION=\"${GTASAMF_CORE_VERSION}\""
    WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
  if(NOT GTASAMF_CORE_ABI_MAJOR_OVERRIDE STREQUAL "")
    target_compile_definitions(gtasamf-core PRIVATE
      "GTASAMF_ABI_MAJOR=${GTASAMF_CORE_ABI_MAJOR_OVERRIDE}")
  endif()
  target_compile_options(gtasamf-core PRIVATE /W4 /permissive- /EHsc)
  set_target_properties(gtasamf-core PROPERTIES
    PREFIX ""
    OUTPUT_NAME "gtasamf-core"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
endif()
