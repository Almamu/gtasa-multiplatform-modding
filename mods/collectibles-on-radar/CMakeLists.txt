if(GTASAMF_MODS_SCRIPTS)
  gtasamf_add_script_mod(collectibles-on-radar INI "${CMAKE_CURRENT_SOURCE_DIR}/mod.ini" LANGUAGE lua
    ENTRY main.lua DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
endif()
