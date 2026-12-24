# Core: platform-neutral logic in common/, backends in platform/{windows,posix}/.
# Variants (specs/002-sa-modern-embed/research.md R3, R11):
# - gtasamf_core_common: everything in common/, for the host tests;
# - gtasamf-core (DLL): the PC ASI path, Windows x86, identifies the game by exe hash;
# - gtasamf_embed (static): the embedded core + embed glue a host links, every target; it
#   identifies the game from the host's declaration and has no catalog or hashing code.
# Source lists are explicit (no globs) so that cmake/CheckVariantSources.cmake can check them.

set(_gen "${CMAKE_CURRENT_BINARY_DIR}/generated")
find_package(Threads REQUIRED)
set(_root "${gtasamf_SOURCE_DIR}")

set(GTASAMF_CORE_SHARED
  common/core_start.cpp
  common/core_state.cpp
  common/log_format.cpp
  common/session_log.cpp
  common/startup_decision.cpp)
set(GTASAMF_CORE_DECLARED
  common/declared_build.cpp)
set(GTASAMF_CORE_CATALOG
  common/build_catalog.cpp
  common/sha256.cpp
  common/startup_decision_catalog.cpp
  "${_gen}/build_catalog_data.inc")
# Symbols file loading (specs/003-asi-symbol-loading research R8): the PC DLL only, never embedded.
set(GTASAMF_CORE_SYMBOLS
  common/symbols_file.cpp
  common/symbol_table.cpp)
set(GTASAMF_CORE_SYMBOLS_WIN32
  platform/windows/symbols_win32.cpp)
# Entry hooks (specs/004-asi-symbol-hooks): the PC DLL only, never embedded. The registry is
# platform-neutral (host-tested); MinHook, the patcher and the PC's hook points are the PC backend's.
set(GTASAMF_CORE_HOOKS
  common/hook_registry.cpp)
set(GTASAMF_CORE_HOOKS_WIN32
  platform/windows/hook_patch_win32.cpp
  platform/windows/hook_dispatch.cpp
  platform/windows/pc_hook_points.cpp)
set(GTASAMF_MINHOOK_SOURCES
  "${_root}/third_party/minhook/src/buffer.c"
  "${_root}/third_party/minhook/src/hook.c"
  "${_root}/third_party/minhook/src/trampoline.c"
  "${_root}/third_party/minhook/src/hde/hde32.c"
  "${_root}/third_party/minhook/src/hde/hde64.c")
# The framework's UI (specs/005-pause-menu-ui): platform-neutral, in the PC DLL and the embedded
# core alike; pc_ui is the PC backend's (symbols, RW 3.6), ui_embed the embedded core's (embed.h).
set(GTASAMF_CORE_UI
  common/ui/ui.cpp
  common/ui/ui_renderer.cpp
  common/ui/ui_input.cpp
  common/ui/ui_mockup_mods.cpp)
set(GTASAMF_CORE_UI_PC
  platform/windows/pc_ui.cpp
  platform/windows/ui_guard_win32.cpp)
set(GTASAMF_CORE_UI_EMBED
  common/ui/ui_embed.cpp)
if(WIN32)
  list(APPEND GTASAMF_CORE_UI_EMBED platform/windows/ui_guard_win32.cpp) # SEH for panels (T023)
endif()
# Dear ImGui v1.93.1 (third_party/imgui/README.md), vendored, no backends.
set(GTASAMF_IMGUI_SOURCES
  "${_root}/third_party/imgui/imgui.cpp"
  "${_root}/third_party/imgui/imgui_demo.cpp"
  "${_root}/third_party/imgui/imgui_draw.cpp"
  "${_root}/third_party/imgui/imgui_tables.cpp"
  "${_root}/third_party/imgui/imgui_widgets.cpp")
set(GTASAMF_IMGUI_DEFS IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_OBSOLETE_FUNCTIONS)
# gtasamf_add_imgui(<name> [compile options...]): ImGui as an object library, so each variant gets
# its own flags (a host's architecture flags for the embedded core).
function(gtasamf_add_imgui name)
  add_library(${name} OBJECT ${GTASAMF_IMGUI_SOURCES})
  target_include_directories(${name} PUBLIC "${_root}/third_party/imgui")
  target_compile_definitions(${name} PUBLIC ${GTASAMF_IMGUI_DEFS})
  target_compile_features(${name} PRIVATE cxx_std_11)
  if(MSVC)
    target_compile_options(${name} PRIVATE /W0)
  else()
    target_compile_options(${name} PRIVATE -w)
  endif()
  target_compile_options(${name} PRIVATE ${ARGN})
endfunction()
set(GTASAMF_CORE_DLL_BACKEND
  platform/windows/core_entry.cpp
  platform/windows/dllmain.cpp
  platform/windows/exe_fingerprint.cpp
  platform/windows/log_sink_win32.cpp)
if(WIN32)
  set(GTASAMF_EMBED_BACKEND
    platform/windows/core_entry.cpp
    platform/windows/log_sink_win32.cpp)
  set(GTASAMF_EMBED_GLUE
    "${_root}/loader/embed/embed.cpp"
    "${_root}/loader/embed/embed_win32.cpp"
    "${_root}/loader/win32/win32_log.cpp"
    "${_root}/loader/win32/win32_paths.cpp")
else()
  set(GTASAMF_EMBED_BACKEND
    platform/posix/core_entry_posix.cpp
    platform/posix/log_sink_posix.cpp)
  set(GTASAMF_EMBED_GLUE
    "${_root}/loader/embed/embed.cpp"
    "${_root}/loader/embed/embed_posix.cpp")
endif()
list(APPEND GTASAMF_EMBED_GLUE
  "${_root}/loader/common/abi_compat.cpp"
  "${_root}/loader/common/log_line.cpp"
  "${_root}/loader/common/log_rotation.cpp")

# What each variant is made of, for the variant-source guard (tests/host, CTest).
set(_variants_file "${gtasamf_BINARY_DIR}/gtasamf_variant_sources.cmake")
file(WRITE "${_variants_file}"
  "set(DLL_SOURCES \"${GTASAMF_CORE_SHARED};${GTASAMF_CORE_CATALOG};${GTASAMF_CORE_SYMBOLS};${GTASAMF_CORE_SYMBOLS_WIN32};${GTASAMF_CORE_UI};${GTASAMF_CORE_UI_PC};${GTASAMF_CORE_HOOKS};${GTASAMF_CORE_HOOKS_WIN32};${GTASAMF_MINHOOK_SOURCES};${GTASAMF_CORE_DLL_BACKEND}\")\n"
  "set(EMBED_SOURCES \"${GTASAMF_CORE_SHARED};${GTASAMF_CORE_DECLARED};${GTASAMF_EMBED_BACKEND};${GTASAMF_CORE_UI};${GTASAMF_CORE_UI_EMBED};${GTASAMF_EMBED_GLUE}\")\n")
set(GTASAMF_VARIANT_SOURCES_FILE "${_variants_file}" CACHE INTERNAL "")

set(GTASAMF_BUILD_CATALOG "${_root}/data/builds/pc.tsv" CACHE FILEPATH
    "Build catalog compiled into the PC core (override only for tests)")
set(_catalog_tsv "${GTASAMF_BUILD_CATALOG}")
add_custom_command(
  OUTPUT "${_gen}/build_catalog_data.inc"
  COMMAND "${CMAKE_COMMAND}" "-DIN=${_catalog_tsv}" "-DOUT=${_gen}/build_catalog_data.inc"
          -P "${_root}/cmake/GenerateBuildCatalog.cmake"
  DEPENDS "${_catalog_tsv}" "${_root}/cmake/GenerateBuildCatalog.cmake"
  COMMENT "Generating build catalog from data/builds/pc.tsv"
  VERBATIM)

set(_core_defs "GTASAMF_CORE_VERSION=\"${GTASAMF_CORE_VERSION}\""
               "GTASAMF_CORE_REVISION=\"${GTASAMF_CORE_REVISION}\"")
if(NOT GTASAMF_CORE_ABI_MAJOR_OVERRIDE STREQUAL "")
  list(APPEND _core_defs "GTASAMF_ABI_MAJOR=${GTASAMF_CORE_ABI_MAJOR_OVERRIDE}")
endif()
if(WIN32)
  list(APPEND _core_defs WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
endif()

# --- Host tests: everything platform-neutral ---------------------------------------------------
if(GTASAMF_BUILD_HOST_TESTS)
  gtasamf_add_imgui(gtasamf_imgui_host)
  add_library(gtasamf_core_common STATIC
    ${GTASAMF_CORE_SHARED} ${GTASAMF_CORE_DECLARED} ${GTASAMF_CORE_CATALOG}
    ${GTASAMF_CORE_SYMBOLS} ${GTASAMF_CORE_HOOKS}
    ${GTASAMF_CORE_UI})
  target_link_libraries(gtasamf_core_common PUBLIC gtasamf_imgui_host)
  target_include_directories(gtasamf_core_common
    PUBLIC "${_root}/include" "${CMAKE_CURRENT_SOURCE_DIR}"
    PRIVATE "${_gen}")
  target_compile_features(gtasamf_core_common PUBLIC cxx_std_20)
  target_link_libraries(gtasamf_core_common PUBLIC Threads::Threads)
  target_compile_definitions(gtasamf_core_common PRIVATE ${_core_defs})
  set_target_properties(gtasamf_core_common PROPERTIES CXX_EXTENSIONS OFF)
endif()

# --- PC DLL (ASI path) -------------------------------------------------------------------------
if(GTASAMF_BUILD_PC AND GTASAMF_BUILD_CORE AND WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
  # MinHook v1.3.4 (third_party/minhook/README.md), vendored C, built as upstream ships it.
  add_library(gtasamf_minhook STATIC ${GTASAMF_MINHOOK_SOURCES})
  target_include_directories(gtasamf_minhook PUBLIC "${_root}/third_party/minhook/include")
  if(MSVC)
    target_compile_options(gtasamf_minhook PRIVATE /W0)
  else()
    target_compile_options(gtasamf_minhook PRIVATE -w)
  endif()

  gtasamf_add_imgui(gtasamf_imgui_pc)
  add_library(gtasamf-core SHARED
    ${GTASAMF_CORE_SHARED} ${GTASAMF_CORE_CATALOG} ${GTASAMF_CORE_DLL_BACKEND}
    ${GTASAMF_CORE_SYMBOLS} ${GTASAMF_CORE_SYMBOLS_WIN32}
    ${GTASAMF_CORE_HOOKS} ${GTASAMF_CORE_HOOKS_WIN32}
    ${GTASAMF_CORE_UI} ${GTASAMF_CORE_UI_PC} $<TARGET_OBJECTS:gtasamf_imgui_pc>)
  target_include_directories(gtasamf-core PRIVATE "${_root}/third_party/imgui")
  target_compile_definitions(gtasamf-core PRIVATE ${GTASAMF_IMGUI_DEFS})
  if(GTASAMF_TEST_SYMBOL_PROBE)
    # Test only (quickstart S2, research R9): reads three known data after loading symbols.
    target_sources(gtasamf-core PRIVATE platform/windows/symbols_probe.cpp)
    target_compile_definitions(gtasamf-core PRIVATE GTASAMF_TEST_SYMBOL_PROBE)
  endif()
  if(GTASAMF_TEST_UI_FAULT_PANELS)
    # Test only (005 quickstart P6): two panels whose draw fails, to see them contained in game.
    target_compile_definitions(gtasamf-core PRIVATE GTASAMF_TEST_UI_FAULT_PANELS)
  endif()
  target_include_directories(gtasamf-core PRIVATE
    "${_root}/include" "${CMAKE_CURRENT_SOURCE_DIR}" "${_gen}")
  target_compile_features(gtasamf-core PRIVATE cxx_std_20)
  target_link_libraries(gtasamf-core PRIVATE gtasamf_minhook kernel32 user32)
  target_compile_definitions(gtasamf-core PRIVATE GTASAMF_BUILDING_CORE ${_core_defs})
  target_compile_options(gtasamf-core PRIVATE /W4 /permissive- /EHsc)
  set_target_properties(gtasamf-core PROPERTIES
    CXX_EXTENSIONS OFF
    PREFIX ""
    OUTPUT_NAME "gtasamf-core"
    RUNTIME_OUTPUT_DIRECTORY "${gtasamf_BINARY_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${gtasamf_BINARY_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY "${gtasamf_BINARY_DIR}/lib")
endif()

# --- Embedded core + embed glue (hosts such as sa_modern) --------------------------------------
# gtasamf_add_embed(<name> [FAULT throw|seh] [EMPTY_REVISION]): the library, plus test variants.
function(gtasamf_add_embed name)
  cmake_parse_arguments(A "EMPTY_REVISION" "FAULT" "" ${ARGN})

  # The glue: entrypoint code, C++98 within the loader baseline, no exceptions, no RTTI.
  add_library(${name}_glue OBJECT ${GTASAMF_EMBED_GLUE})
  target_include_directories(${name}_glue PRIVATE
    "${_root}/include" "${_root}/loader/common" "${_root}/loader/embed" "${_root}/loader/win32")
  set_target_properties(${name}_glue PROPERTIES
    CXX_STANDARD 98 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
  target_compile_definitions(${name}_glue PRIVATE
    "GTASAMF_LOADER_VERSION=\"${GTASAMF_LOADER_VERSION}\"")
  if(WIN32)
    target_compile_definitions(${name}_glue PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
  endif()
  if(MSVC)
    target_compile_options(${name}_glue PRIVATE /GR- /EHs-c-)
  else()
    target_compile_options(${name}_glue PRIVATE -fno-exceptions -fno-rtti)
    if(NOT GTASAMF_EMBED_ONLY)
      # this project's own builds hold the glue to strict C++98 (a host's build is never failed by it)
      target_compile_options(${name}_glue PRIVATE -Wall -Wextra -pedantic -Werror)
    endif()
  endif()
  # A host may pass its architecture flags (sa_modern i386: -m32 -msse2 -mfpmath=sse).
  target_compile_options(${name}_glue PRIVATE ${GTASAMF_EMBED_COMPILE_OPTIONS})
  if(A_EMPTY_REVISION)
    target_compile_definitions(${name}_glue PRIVATE GTASAMF_TEST_EMPTY_REVISION)
  endif()

  # The embedded core: C++20, exceptions on.
  gtasamf_add_imgui(${name}_imgui ${GTASAMF_EMBED_COMPILE_OPTIONS})
  add_library(${name}_core OBJECT
    ${GTASAMF_CORE_SHARED} ${GTASAMF_CORE_DECLARED} ${GTASAMF_EMBED_BACKEND}
    ${GTASAMF_CORE_UI} ${GTASAMF_CORE_UI_EMBED})
  target_include_directories(${name}_core PRIVATE
    "${_root}/include" "${CMAKE_CURRENT_SOURCE_DIR}" "${_root}/third_party/imgui")
  target_compile_definitions(${name}_core PRIVATE ${GTASAMF_IMGUI_DEFS})
  target_compile_features(${name}_core PRIVATE cxx_std_20)
  set_target_properties(${name}_core PROPERTIES CXX_EXTENSIONS OFF)
  target_compile_definitions(${name}_core PRIVATE
    GTASAMF_EMBEDDED GTASAMF_BUILDING_CORE ${_core_defs})
  if(MSVC)
    target_compile_options(${name}_core PRIVATE /EHsc)
  endif()
  target_compile_options(${name}_core PRIVATE ${GTASAMF_EMBED_COMPILE_OPTIONS})
  if(A_FAULT STREQUAL "throw")
    target_compile_definitions(${name}_core PRIVATE GTASAMF_TEST_FAULT_THROW)
  elseif(A_FAULT STREQUAL "seh")
    target_compile_definitions(${name}_core PRIVATE GTASAMF_TEST_FAULT_SEH)
  endif()

  add_library(${name} STATIC $<TARGET_OBJECTS:${name}_glue> $<TARGET_OBJECTS:${name}_core>
    $<TARGET_OBJECTS:${name}_imgui>)
  target_include_directories(${name} INTERFACE "${_root}/include")
  target_link_libraries(${name} INTERFACE Threads::Threads) # the session log's writer thread
  if(WIN32)
    target_link_libraries(${name} INTERFACE kernel32)
  endif()
  set_target_properties(${name} PROPERTIES LINKER_LANGUAGE CXX)
endfunction()

if(GTASAMF_BUILD_EMBED)
  set(_embed_opts "")
  if(GTASAMF_TEST_EMPTY_REVISION)
    list(APPEND _embed_opts EMPTY_REVISION)
  endif()
  if(NOT GTASAMF_TEST_FAULT_ON_START STREQUAL "")
    list(APPEND _embed_opts FAULT "${GTASAMF_TEST_FAULT_ON_START}")
  endif()
  gtasamf_add_embed(gtasamf_embed ${_embed_opts})

  # Test variants for the harness (tests/embed): never what a host links.
  if(NOT GTASAMF_EMBED_ONLY)
    gtasamf_add_embed(gtasamf_embed_test_fault FAULT throw)
    gtasamf_add_embed(gtasamf_embed_test_norev EMPTY_REVISION)
    if(WIN32)
      gtasamf_add_embed(gtasamf_embed_test_seh FAULT seh)
    endif()
  endif()
endif()
