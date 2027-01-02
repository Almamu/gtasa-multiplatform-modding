# The PC core's Windows-only tests (specs/003-asi-symbol-loading T011, T016): the symbols backend
# in a real Windows process, without the game. Run natively in CI (MSVC, embed-windows x86) and
# under wine locally (the toolchain's CMAKE_CROSSCOMPILING_EMULATOR).

add_executable(symbols_win32_test
  symbols_win32_test.cpp
  "${gtasamf_SOURCE_DIR}/core/platform/windows/symbols_win32.cpp"
  "${gtasamf_SOURCE_DIR}/core/common/symbols_file.cpp"
  "${gtasamf_SOURCE_DIR}/core/common/modding_file.cpp"
  "${gtasamf_SOURCE_DIR}/core/common/symbol_table.cpp"
  "${gtasamf_SOURCE_DIR}/core/common/sha256.cpp")
target_include_directories(symbols_win32_test PRIVATE
  "${gtasamf_SOURCE_DIR}/include" "${gtasamf_SOURCE_DIR}/core"
  "${gtasamf_SOURCE_DIR}/core/platform/windows" "${gtasamf_SOURCE_DIR}/third_party/doctest")
target_compile_features(symbols_win32_test PRIVATE cxx_std_20)
target_compile_definitions(symbols_win32_test PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
if(MSVC)
  target_compile_options(symbols_win32_test PRIVATE /EHsc)
endif()
target_link_libraries(symbols_win32_test PRIVATE kernel32)
add_test(NAME symbols_win32 COMMAND symbols_win32_test)

# 004 T010, T016, T018, T020: entry hooks through the real patcher and MinHook, on functions whose
# first bytes are the game's (research R3), without the game.
add_executable(hooks_win32_test
  hooks_win32_test.cpp
  "${gtasamf_SOURCE_DIR}/core/common/hook_registry.cpp"
  "${gtasamf_SOURCE_DIR}/core/common/ui/ui.cpp"
  "${gtasamf_SOURCE_DIR}/core/common/ui/ui_renderer.cpp"
  "${gtasamf_SOURCE_DIR}/core/common/ui/ui_input.cpp"
  "${gtasamf_SOURCE_DIR}/core/platform/windows/ui_guard_win32.cpp"
  "${gtasamf_SOURCE_DIR}/core/platform/windows/hook_patch_win32.cpp"
  "${gtasamf_SOURCE_DIR}/core/platform/windows/hook_dispatch.cpp")
target_include_directories(hooks_win32_test PRIVATE
  "${gtasamf_SOURCE_DIR}/include" "${gtasamf_SOURCE_DIR}/core"
  "${gtasamf_SOURCE_DIR}/core/platform/windows" "${gtasamf_SOURCE_DIR}/third_party/doctest")
target_compile_features(hooks_win32_test PRIVATE cxx_std_20)
target_compile_definitions(hooks_win32_test PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
if(MSVC)
  # /EHsc as the core: catch(...) leaves SEH faults to the dispatcher's __try (research R7)
  target_compile_options(hooks_win32_test PRIVATE /EHsc)
endif()
target_link_libraries(hooks_win32_test PRIVATE gtasamf_minhook gtasamf_imgui_pc kernel32 user32)
add_test(NAME hooks_win32 COMMAND hooks_win32_test)

# 006 T039: a native fault in a host function, contained by the SEH guard (no game needed).
add_executable(mods_seh_test
  mods_seh_test.cpp
  "${gtasamf_SOURCE_DIR}/core/common/mods/runtime.cpp"
  "${gtasamf_SOURCE_DIR}/core/platform/windows/ui_guard_win32.cpp")
target_include_directories(mods_seh_test PRIVATE
  "${gtasamf_SOURCE_DIR}/include" "${gtasamf_SOURCE_DIR}/core"
  "${gtasamf_SOURCE_DIR}/core/platform/windows" "${gtasamf_SOURCE_DIR}/third_party/doctest")
target_compile_features(mods_seh_test PRIVATE cxx_std_20)
target_compile_definitions(mods_seh_test PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
if(MSVC)
  target_compile_options(mods_seh_test PRIVATE /EHsc) # as the core: SEH is left to the guard's __try
endif()
target_link_libraries(mods_seh_test PRIVATE gtasamf_wamr_pc kernel32)
add_test(NAME mods_seh COMMAND mods_seh_test)
