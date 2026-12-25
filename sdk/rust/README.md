# The gtasamf crate (Rust mods)

`gtasamf/` is the host interface for Rust (spec 006, research R15). `src/lib.rs` is generated from
`api/host-interface.json` by `cmake/GenerateHostInterface.cmake` (the CTest `host_interface_drift`
checks it); `src/rt.rs` (allocator, panic handler, `log!`) is hand-written.

A mod is a `cdylib` crate that depends on it by path and defines the events it handles:

```toml
[lib]
crate-type = ["cdylib"]

[dependencies]
gtasamf = { path = "<gtasamf>/sdk/rust/gtasamf" }

[profile.release]
panic = "abort"
lto = "fat"
opt-level = "s"
```

```rust
#![no_std]
use gtasamf::*;

#[no_mangle]
pub extern "C" fn gtasamf_on_loaded(_api_minor: i32) {
    log!(LOG_INFO, "hello from Rust, api {:x}", api_version().unwrap_or(0));
}
```

Build with `cargo build --release --target wasm32-unknown-unknown` and the target flags in
`mods/conformance-rust/.cargo/config.toml` (the supported feature set), or with
`gtasamf_add_rust_mod()` from `sdk/cmake/GtasamfMod.cmake`. Every wrapper returns
`Result<T, gtasamf::Error>`; a negative status is `Err(Error(code))`.
