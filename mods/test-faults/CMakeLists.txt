# The fault test mods (spec 006, task T036): each goes to <output>/fault-<name>/.
set(_d "${CMAKE_CURRENT_SOURCE_DIR}")
gtasamf_add_compiled_mod(fault-wrong-major INI "${_d}/wrong-major/mod.ini" SOURCES "${_d}/wrong-major/main.c"
  NO_RUNTIME) # only its own version section, 2.0
foreach(m bad-import rt-import trap loop memory-hog bad-pointer bad-handle)
  gtasamf_add_compiled_mod(fault-${m} INI "${_d}/${m}/mod.ini" SOURCES "${_d}/${m}/main.c")
endforeach()
# a module that isn't one: copied as it is
set(_out "${GTASAMF_MODS_OUTPUT}/fault-not-a-module")
add_custom_command(OUTPUT "${_out}/mod.wasm"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${_out}"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${_d}/not-a-module/mod.ini" "${_out}/mod.ini"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${_d}/not-a-module/mod.wasm" "${_out}/mod.wasm"
  DEPENDS "${_d}/not-a-module/mod.ini" "${_d}/not-a-module/mod.wasm" VERBATIM)
add_custom_target(mod_fault-not-a-module ALL DEPENDS "${_out}/mod.wasm")
if(GTASAMF_MODS_SCRIPTS)
  gtasamf_add_script_mod(fault-lua-error INI "${_d}/lua-error/mod.ini" LANGUAGE lua ENTRY main.lua
    DIR "${_d}/lua-error/src")
  gtasamf_add_script_mod(fault-js-throw INI "${_d}/js-throw/mod.ini" LANGUAGE javascript ENTRY main.js
    DIR "${_d}/js-throw/src")
endif()
