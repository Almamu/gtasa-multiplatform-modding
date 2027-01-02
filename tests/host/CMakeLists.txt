# Host unit tests (FR-021, constitution Principle VI): pure logic from core/common (C++20) and
# loader/common (compiled as strict C++98, its real dialect), plus repository guards.

add_library(gtasamf_loader_common OBJECT
  "${gtasamf_SOURCE_DIR}/loader/common/abi_compat.cpp"
  "${gtasamf_SOURCE_DIR}/loader/common/log_line.cpp"
  "${gtasamf_SOURCE_DIR}/loader/common/log_rotation.cpp")
target_include_directories(gtasamf_loader_common PUBLIC
  "${gtasamf_SOURCE_DIR}/include" "${gtasamf_SOURCE_DIR}/loader/common")
set_target_properties(gtasamf_loader_common PROPERTIES CXX_STANDARD 98 CXX_STANDARD_REQUIRED ON
                                                       CXX_EXTENSIONS OFF)
target_compile_options(gtasamf_loader_common PRIVATE -Wall -Wextra -pedantic -Werror)

add_executable(gtasamf_host_tests
  main.cpp
  test_abi_compat.cpp
  test_build_catalog.cpp
  test_core_start.cpp
  test_core_state.cpp
  test_declared_build.cpp
  test_gang_wars.cpp
  test_hook_registry.cpp
  test_ui.cpp
  test_mods_manifest.cpp
  test_mods_storage.cpp
  test_mods_handles.cpp
  test_mods_runtime.cpp
  test_mods_lifecycle.cpp
  test_mods_conformance.cpp
  test_mods_ports.cpp
  test_mods_debug.cpp
  test_mods_devmode.cpp
  test_mods_toggle.cpp
  test_mods_faults.cpp
  test_mods_hostapi.cpp
  test_game_values.cpp
  test_game_values_memory.cpp
  test_resources_packs.cpp
  test_resources_streaming.cpp
  test_resources_data.cpp
  test_resources_data_merge.cpp
  test_resources_session.cpp
  test_ui_resource_packs.cpp
  test_resources_audio.cpp
  test_ui_input.cpp
  test_ui_renderer.cpp
  test_log_line.cpp
  test_log_rotation.cpp
  test_session_log.cpp
  test_sha256.cpp
  test_startup_decision.cpp
  test_symbol_table.cpp
  test_symbols_file.cpp
  test_modding_file.cpp
  test_symbols_sources.cpp
  test_target.cpp)
target_link_libraries(gtasamf_host_tests PRIVATE gtasamf_core_common gtasamf_loader_common)
target_include_directories(gtasamf_host_tests PRIVATE "${gtasamf_SOURCE_DIR}/third_party/doctest"
                                              "${gtasamf_SOURCE_DIR}/loader/embed")
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  # doctest 2.4.11 includes <ciso646>, which newer libstdc++ flags as deprecated in C++20
  target_compile_options(gtasamf_host_tests PRIVATE "-Wno-#warnings")
endif()
target_compile_definitions(gtasamf_host_tests PRIVATE
  "GTASAMF_TEST_DATA_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/data\""
  "GTASAMF_SYMBOLS_FIXTURE=\"${CMAKE_CURRENT_SOURCE_DIR}/data/symbols/gta_sa.sample.symbols.txt\""
  "GTASAMF_MODDING_FIXTURE=\"${CMAKE_CURRENT_SOURCE_DIR}/data/symbols/gta_sa.sample.modding.txt\""
  "GTASAMF_TEST_MODS_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/mods\"")

add_test(NAME host COMMAND gtasamf_host_tests)

# The catalog generator must reject malformed catalogs (T028).
set(_gen "${gtasamf_SOURCE_DIR}/cmake/GenerateBuildCatalog.cmake")
foreach(_bad bad_hash bad_dup bad_class bad_platform bad_columns)
  add_test(NAME catalog_rejects_${_bad}
           COMMAND "${CMAKE_COMMAND}" "-DIN=${CMAKE_CURRENT_SOURCE_DIR}/data/${_bad}.tsv"
                   "-DOUT=${CMAKE_CURRENT_BINARY_DIR}/${_bad}.inc" -P "${_gen}")
  set_tests_properties(catalog_rejects_${_bad} PROPERTIES WILL_FAIL TRUE)
endforeach()
add_test(NAME catalog_accepts_pc
         COMMAND "${CMAKE_COMMAND}" "-DIN=${gtasamf_SOURCE_DIR}/data/builds/pc.tsv"
                 "-DOUT=${CMAKE_CURRENT_BINARY_DIR}/pc.inc" -P "${_gen}")

# Repository guards.
add_test(NAME no_game_memory_writes
         COMMAND "${CMAKE_COMMAND}" "-DROOT=${gtasamf_SOURCE_DIR}"
                 -P "${gtasamf_SOURCE_DIR}/cmake/CheckNoGameWrites.cmake")
add_test(NAME loader_size
         COMMAND "${CMAKE_COMMAND}" "-DROOT=${gtasamf_SOURCE_DIR}" -DLIMIT=600
                 -P "${gtasamf_SOURCE_DIR}/cmake/CheckLoaderSize.cmake")
add_test(NAME embed_size
         COMMAND "${CMAKE_COMMAND}" "-DROOT=${gtasamf_SOURCE_DIR}" -DLIMIT=600 -DSUBDIR=loader/embed
                 -P "${gtasamf_SOURCE_DIR}/cmake/CheckLoaderSize.cmake")
# Which core variant may contain what (002 research R3, R5; FR-008, FR-009).
add_test(NAME variant_sources
         COMMAND "${CMAKE_COMMAND}" "-DROOT=${gtasamf_SOURCE_DIR}"
                 "-DVARIANTS=${GTASAMF_VARIANT_SOURCES_FILE}"
                 -P "${gtasamf_SOURCE_DIR}/cmake/CheckVariantSources.cmake")

# 007 (T008): cmake/ImportGameValues.cmake on fixture dumps: spellings, the report, every failure.
add_test(NAME game_values_import
         COMMAND "${CMAKE_COMMAND}" "-DROOT=${gtasamf_SOURCE_DIR}"
                 "-DTMP=${CMAKE_CURRENT_BINARY_DIR}/game_values_import"
                 -P "${gtasamf_SOURCE_DIR}/tests/host/test_game_values_import.cmake")
# 006 (T006): the generated host-interface bindings match api/host-interface.json.
add_test(NAME host_interface_drift
         COMMAND "${CMAKE_COMMAND}" "-DROOT=${gtasamf_SOURCE_DIR}"
                 "-DTMP=${CMAKE_CURRENT_BINARY_DIR}/host_interface_drift"
                 -P "${gtasamf_SOURCE_DIR}/cmake/CheckHostInterfaceDrift.cmake")
