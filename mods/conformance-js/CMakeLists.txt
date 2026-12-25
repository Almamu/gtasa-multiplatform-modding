if(GTASAMF_MODS_SCRIPTS)
  gtasamf_add_script_mod(conformance-js INI "${CMAKE_CURRENT_SOURCE_DIR}/mod.ini" LANGUAGE javascript
    ENTRY main.js DIR "${CMAKE_CURRENT_SOURCE_DIR}/src" ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
endif()
