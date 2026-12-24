# gtasamf-pack (spec 006, research R16): packs a script mod into its mod.wasm. Host tool, no deps.
add_executable(gtasamf-pack gtasamf_pack.cpp)
target_include_directories(gtasamf-pack PRIVATE "${gtasamf_SOURCE_DIR}/include")
target_compile_features(gtasamf-pack PRIVATE cxx_std_17)
