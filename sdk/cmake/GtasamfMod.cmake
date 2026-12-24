# Building gtasamf mods (spec 006, research R3, R15, R16). Include this file from a CMake project, then:
#
#   gtasamf_add_compiled_mod(<id> INI <mod.ini> SOURCES <.c/.cpp...> [ASSETS <dir>] [NO_RUNTIME])
#   gtasamf_add_rust_mod(<id> INI <mod.ini> CRATE <dir with Cargo.toml> [ASSETS <dir>])
#   gtasamf_add_script_mod(<id> INI <mod.ini> LANGUAGE lua|javascript ENTRY <path> DIR <scripts dir>
#                          [ASSETS <dir>])
#
# Each produces ${GTASAMF_MODS_OUTPUT}/<id>/{mod.wasm,mod.ini[,assets/]}: a folder to copy into the
# game's mods folder. Variables:
#   GTASAMF_ROOT              the gtasamf source tree (default: two levels above this file)
#   GTASAMF_WASM_CLANG        a clang that targets wasm32 (default: clang on PATH)
#   GTASAMF_WASM_RESOURCE_DIR clang's resource directory, when the clang can't find its own headers
#   GTASAMF_WASM_LD           wasm-ld (default: found next to clang, or on PATH)
#   GTASAMF_CARGO             cargo with the wasm32-unknown-unknown target (Rust mods)
#   GTASAMF_PACK              the gtasamf-pack executable (script mods)
#   GTASAMF_MODS_OUTPUT       where mod folders go (default: ${CMAKE_BINARY_DIR})

get_filename_component(_gtasamf_sdk_root "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
if(NOT GTASAMF_ROOT)
  set(GTASAMF_ROOT "${_gtasamf_sdk_root}")
endif()
if(NOT GTASAMF_MODS_OUTPUT)
  set(GTASAMF_MODS_OUTPUT "${CMAKE_BINARY_DIR}")
endif()
if(NOT GTASAMF_WASM_CLANG)
  find_program(GTASAMF_WASM_CLANG NAMES clang clang-21 clang-20 clang-19 clang-18)
endif()
if(NOT GTASAMF_WASM_LD)
  find_program(GTASAMF_WASM_LD NAMES wasm-ld wasm-ld-21 wasm-ld-20 wasm-ld-19 wasm-ld-18)
endif()

# The feature set of compiled mods (contracts/mod-package.md): MVP plus these, nothing else.
set(GTASAMF_WASM_FEATURES -mcpu=mvp -mmutable-globals -msign-ext -mbulk-memory -mnontrapping-fptoint
    -mmultivalue)
set(GTASAMF_WASM_CFLAGS --target=wasm32 -O2 -ffreestanding -nostdlib -fno-builtin-printf
    ${GTASAMF_WASM_FEATURES} "-I${GTASAMF_ROOT}/include" "-I${GTASAMF_ROOT}/sdk/runtime")
if(GTASAMF_WASM_RESOURCE_DIR)
  list(APPEND GTASAMF_WASM_CFLAGS -resource-dir "${GTASAMF_WASM_RESOURCE_DIR}")
endif()
# Exports: memory, the runtime's allocator, and whichever events the mod defines.
set(GTASAMF_WASM_LDFLAGS --no-entry --export-dynamic --gc-sections -z stack-size=65536
    --initial-memory=131072 --max-memory=16777216)

# Rust: the same feature set (fat LTO recompiles core and alloc with it; compiler_builtins comes
# pre-built with reference types, which the set includes), and a 64 KiB stack like C mods.
set(GTASAMF_RUST_FLAGS "-Ctarget-cpu=mvp -Ctarget-feature=+mutable-globals,+sign-ext,+bulk-memory,+nontrapping-fptoint,+multivalue,+reference-types -Clink-arg=-zstack-size=65536")

function(_gtasamf_copy_common id ini assets)
  set(dir "${GTASAMF_MODS_OUTPUT}/${id}")
  set(cmds COMMAND "${CMAKE_COMMAND}" -E make_directory "${dir}"
           COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${ini}" "${dir}/mod.ini")
  if(assets)
    list(APPEND cmds COMMAND "${CMAKE_COMMAND}" -E copy_directory "${assets}" "${dir}/assets")
  endif()
  set(_gtasamf_common_cmds "${cmds}" PARENT_SCOPE)
endfunction()

function(gtasamf_add_compiled_mod id)
  cmake_parse_arguments(A "NO_RUNTIME" "INI;ASSETS" "SOURCES" ${ARGN})
  if(NOT GTASAMF_WASM_CLANG OR NOT GTASAMF_WASM_LD)
    message(FATAL_ERROR "gtasamf_add_compiled_mod(${id}): needs clang with the wasm32 target and wasm-ld")
  endif()
  set(dir "${GTASAMF_MODS_OUTPUT}/${id}")
  set(objs "")
  set(srcs ${A_SOURCES})
  if(NOT A_NO_RUNTIME) # NO_RUNTIME: a mod that needs no malloc, printf or gtasamf_alloc
    list(APPEND srcs "${GTASAMF_ROOT}/sdk/runtime/gtasamf_rt.c")
  endif()
  foreach(src ${srcs})
    get_filename_component(abs "${src}" ABSOLUTE)
    get_filename_component(name "${src}" NAME)
    set(obj "${CMAKE_CURRENT_BINARY_DIR}/${id}.objs/${name}.o")
    set(lang_flags "")
    if(abs MATCHES "\\.(cpp|cc|cxx)$")
      set(lang_flags -x c++ -std=c++17 -fno-exceptions -fno-rtti -fno-threadsafe-statics)
    else()
      set(lang_flags -x c -std=c11)
    endif()
    add_custom_command(OUTPUT "${obj}"
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/${id}.objs"
      COMMAND "${GTASAMF_WASM_CLANG}" ${GTASAMF_WASM_CFLAGS} ${lang_flags} -MD -MF "${obj}.d" -c "${abs}" -o "${obj}"
      DEPENDS "${abs}" "${GTASAMF_ROOT}/include/gtasamf/mod/gtasamf.h"
      DEPFILE "${obj}.d" VERBATIM) # every header the source includes
    list(APPEND objs "${obj}")
  endforeach()
  _gtasamf_copy_common(${id} "${A_INI}" "${A_ASSETS}")
  add_custom_command(OUTPUT "${dir}/mod.wasm"
    ${_gtasamf_common_cmds}
    COMMAND "${GTASAMF_WASM_LD}" ${GTASAMF_WASM_LDFLAGS} ${objs} -o "${dir}/mod.wasm"
    DEPENDS ${objs} "${A_INI}" VERBATIM)
  add_custom_target(mod_${id} ALL DEPENDS "${dir}/mod.wasm")
endfunction()

function(gtasamf_add_rust_mod id)
  cmake_parse_arguments(A "" "INI;ASSETS;CRATE" "" ${ARGN})
  if(NOT GTASAMF_CARGO)
    find_program(GTASAMF_CARGO cargo)
  endif()
  if(NOT GTASAMF_CARGO)
    message(FATAL_ERROR "gtasamf_add_rust_mod(${id}): needs cargo with the wasm32-unknown-unknown target")
  endif()
  set(dir "${GTASAMF_MODS_OUTPUT}/${id}")
  set(target_dir "${CMAKE_CURRENT_BINARY_DIR}/${id}.cargo")
  get_filename_component(crate "${A_CRATE}" ABSOLUTE)
  get_filename_component(crate_name "${crate}" NAME)
  string(REPLACE "-" "_" crate_file "${crate_name}")
  _gtasamf_copy_common(${id} "${A_INI}" "${A_ASSETS}")
  add_custom_target(mod_${id} ALL
    ${_gtasamf_common_cmds}
    COMMAND "${CMAKE_COMMAND}" -E env
            "CARGO_TARGET_WASM32_UNKNOWN_UNKNOWN_RUSTFLAGS=${GTASAMF_RUST_FLAGS}"
            "${GTASAMF_CARGO}" build --release --offline --target wasm32-unknown-unknown
            --manifest-path "${crate}/Cargo.toml" --target-dir "${target_dir}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${target_dir}/wasm32-unknown-unknown/release/${crate_file}.wasm" "${dir}/mod.wasm"
    VERBATIM)
endfunction()

function(gtasamf_add_script_mod id)
  cmake_parse_arguments(A "" "INI;ASSETS;LANGUAGE;ENTRY;DIR" "" ${ARGN})
  if(NOT GTASAMF_PACK)
    message(FATAL_ERROR "gtasamf_add_script_mod(${id}): set GTASAMF_PACK to the gtasamf-pack executable")
  endif()
  set(dir "${GTASAMF_MODS_OUTPUT}/${id}")
  get_filename_component(scripts "${A_DIR}" ABSOLUTE)
  file(GLOB_RECURSE script_files CONFIGURE_DEPENDS "${scripts}/*")
  _gtasamf_copy_common(${id} "${A_INI}" "${A_ASSETS}")
  add_custom_command(OUTPUT "${dir}/mod.wasm"
    ${_gtasamf_common_cmds}
    COMMAND "${GTASAMF_PACK}" "${scripts}" --ini "${A_INI}" --language "${A_LANGUAGE}"
            --entry "${A_ENTRY}" -o "${dir}/mod.wasm"
    DEPENDS ${script_files} "${A_INI}" VERBATIM)
  add_custom_target(mod_${id} ALL DEPENDS "${dir}/mod.wasm")
endfunction()
