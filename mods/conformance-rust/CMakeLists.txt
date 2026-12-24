if(GTASAMF_MODS_RUST)
  gtasamf_add_rust_mod(conformance-rust INI "${CMAKE_CURRENT_SOURCE_DIR}/mod.ini"
    CRATE "${CMAKE_CURRENT_SOURCE_DIR}" ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
endif()
