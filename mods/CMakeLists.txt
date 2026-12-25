# The reference and test mods (spec 006): built to mod folders with the SDK (sdk/cmake/GtasamfMod.cmake).
# A separate project, because mods are WebAssembly, not host code:
#   cmake -S mods -B build/mods [-DGTASAMF_WASM_RESOURCE_DIR=...] [-DGTASAMF_PACK=...] && cmake --build build/mods
# Needs a clang with the wasm32 target and wasm-ld; Rust mods need cargo with wasm32-unknown-unknown;
# script mods need gtasamf-pack (built by the main project with GTASAMF_BUILD_SDK=ON or the host tests).
cmake_minimum_required(VERSION 3.20)
project(gtasamf_mods NONE)
include("${CMAKE_CURRENT_SOURCE_DIR}/../sdk/cmake/GtasamfMod.cmake")

option(GTASAMF_MODS_RUST "Build the Rust mods" ON)
option(GTASAMF_MODS_SCRIPTS "Build the script (Lua, JavaScript) mods" ON)

file(GLOB _mod_dirs LIST_DIRECTORIES true RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/*")
foreach(d ${_mod_dirs})
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${d}/CMakeLists.txt")
    add_subdirectory(${d})
  endif()
endforeach()
