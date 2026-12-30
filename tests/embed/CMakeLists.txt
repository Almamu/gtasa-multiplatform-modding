# The embed harness (002 tasks T019, T020, T034, T038): runs the embedded path on every target
# without game files. Each case runs in its own directory through RunCase.cmake.

function(gtasamf_embed_harness name lib)
  add_executable(${name} harness.cpp)
  target_link_libraries(${name} PRIVATE ${lib})
  target_compile_features(${name} PRIVATE cxx_std_17)
  target_compile_definitions(${name} PRIVATE "GTASAMF_TEST_MODS_DIR=\"${gtasamf_SOURCE_DIR}/tests/host/mods\"")
endfunction()

gtasamf_embed_harness(gtasamf_embed_harness gtasamf_embed)
gtasamf_embed_harness(gtasamf_embed_harness_fault gtasamf_embed_test_fault)
gtasamf_embed_harness(gtasamf_embed_harness_norev gtasamf_embed_test_norev)

set(_extra "")
if(WIN32)
  gtasamf_embed_harness(gtasamf_embed_harness_seh gtasamf_embed_test_seh)
  add_library(note_dll SHARED note_dll.cpp)
  target_include_directories(note_dll PRIVATE "${gtasamf_SOURCE_DIR}/include")
  set_target_properties(note_dll PROPERTIES PREFIX "" OUTPUT_NAME "note_dll")
  set(_extra "$<TARGET_FILE:note_dll>")
endif()

set(_emulator "")
if(CMAKE_CROSSCOMPILING_EMULATOR)
  set(_emulator "${CMAKE_CROSSCOMPILING_EMULATOR}")
endif()

function(gtasamf_embed_case case exe)
  cmake_parse_arguments(A "" "" "RUNS" ${ARGN})
  string(REPLACE ";" "," _runs "${A_RUNS}")
  add_test(NAME embed.${case}
           COMMAND "${CMAKE_COMMAND}" "-DEXE=$<TARGET_FILE:${exe}>" "-DCASE=${case}"
                   "-DDIR=${CMAKE_CURRENT_BINARY_DIR}/cases/${case}" "-DEXTRA=${_extra}"
                   "-DEMULATOR=${_emulator}" "-DRUNS=${_runs}"
                   -P "${CMAKE_CURRENT_SOURCE_DIR}/RunCase.cmake")
endfunction()

gtasamf_embed_case(ready gtasamf_embed_harness)
gtasamf_embed_case(rotation gtasamf_embed_harness RUNS ready rotation)
gtasamf_embed_case(restart gtasamf_embed_harness)
gtasamf_embed_case(unknown_product gtasamf_embed_harness)
gtasamf_embed_case(refused_identity gtasamf_embed_harness_norev)
gtasamf_embed_case(fault gtasamf_embed_harness_fault)
gtasamf_embed_case(host_log gtasamf_embed_harness)
gtasamf_embed_case(host_log_v1 gtasamf_embed_harness)
gtasamf_embed_case(ui gtasamf_embed_harness)
gtasamf_embed_case(ui_none gtasamf_embed_harness)
gtasamf_embed_case(mods gtasamf_embed_harness)
gtasamf_embed_case(embed_game gtasamf_embed_harness)
gtasamf_embed_case(resources gtasamf_embed_harness)
if(WIN32)
  gtasamf_embed_case(fault_seh gtasamf_embed_harness_seh)
  gtasamf_embed_case(duplicate_before gtasamf_embed_harness)
  gtasamf_embed_case(duplicate_after gtasamf_embed_harness)
  gtasamf_embed_case(mutex_held gtasamf_embed_harness)
  add_dependencies(gtasamf_embed_harness note_dll)
else()
  gtasamf_embed_case(no_user_dir gtasamf_embed_harness)
  gtasamf_embed_case(host_log_no_file gtasamf_embed_harness)
endif()
