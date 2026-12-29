// GENERATED from api/host-interface.json by cmake/GenerateHostInterface.cmake. Do not edit.
//! gtasamf's host interface 1.1 for Rust mods (spec 006, research R15): `no_std` + `alloc`.
//! Build with `cargo build --release --target wasm32-unknown-unknown` (see sdk/rust/README.md).
//! Mods define the events they handle as `#[no_mangle] pub extern "C" fn gtasamf_on_...`.
#![no_std]
#![allow(clippy::too_many_arguments)]

extern crate alloc;

mod rt;
pub use rt::*;

/// The game's values by set (spec 007): `game::weapon_types::ak47`, `game::models::infernus`.
pub mod game;

/// The interface version this crate targets (the `gtasamf.api` custom section).
pub const API_VERSION: &str = "1.1";
#[link_section = "gtasamf.api"]
#[used]
static GTASAMF_API_SECTION: [u8; 3] = *b"1.1";

/// A handle to something the mod created (a blip, a texture, the page).
pub type Handle = i32;

/// success
pub const OK: i32 = 0;
/// done, but another mod had set a different value (shared settings such as the gang policy)
pub const W_OVERRIDDEN: i32 = 1;
/// not valid in the current lifecycle phase
pub const E_PHASE: i32 = -1;
/// not a live handle of this mod
pub const E_HANDLE: i32 = -2;
/// an argument is out of range or malformed
pub const E_ARG: i32 = -3;
/// a per-mod limit was reached
pub const E_LIMIT: i32 = -4;
/// the capability isn't available on this build
pub const E_UNAVAILABLE: i32 = -5;
/// no such item (setting, file, zone, collectible)
pub const E_NOT_FOUND: i32 = -6;
/// reading or writing a file failed
pub const E_IO: i32 = -7;
/// 
pub const LOG_DEBUG: i32 = 0;
/// 
pub const LOG_INFO: i32 = 1;
/// 
pub const LOG_WARN: i32 = 2;
/// 
pub const LOG_ERROR: i32 = 3;
/// 
pub const CAP_PLAYER: i32 = 1;
/// 
pub const CAP_SCRIPT_VARS: i32 = 2;
/// 
pub const CAP_STATS: i32 = 3;
/// 
pub const CAP_GANGS: i32 = 4;
/// 
pub const CAP_COLLECTIBLES: i32 = 5;
/// 
pub const CAP_BLIPS: i32 = 6;
/// 
pub const CAP_NOTIFY: i32 = 7;
/// 
pub const GANG_BALLAS: i32 = 0;
/// 
pub const GANG_GROVE: i32 = 1;
/// 
pub const GANG_VAGOS: i32 = 2;
/// 
pub const GANG_RIFA: i32 = 3;
/// 
pub const GANG_DA_NANG: i32 = 4;
/// 
pub const GANG_MAFIA: i32 = 5;
/// 
pub const GANG_TRIADS: i32 = 6;
/// 
pub const GANG_AZTECAS: i32 = 7;
/// 
pub const GANG_UNUSED_1: i32 = 8;
/// 
pub const GANG_UNUSED_2: i32 = 9;
/// the game's own: a zone's colour blends the first three gangs' (Ballas, Families, Vagos) by strength
pub const ZONE_COLOUR_OWNER: i32 = 0;
/// every gang's colour blends into a zone's, by strength (as ExGangWars)
pub const ZONE_COLOUR_DENSITY_BLEND: i32 = 1;
/// 
pub const COLLECTIBLE_TAG: i32 = 0;
/// 
pub const COLLECTIBLE_SNAPSHOT: i32 = 1;
/// 
pub const COLLECTIBLE_HORSESHOE: i32 = 2;
/// 
pub const COLLECTIBLE_OYSTER: i32 = 3;
/// 
pub const COLLECTIBLE_UNIQUE_JUMP: i32 = 4;
/// a plain coloured marker (the colour argument)
pub const BLIP_MARKER: i32 = 0;
/// 
pub const BLIP_TAG: i32 = 1;
/// 
pub const BLIP_CAMERA: i32 = 2;
/// 
pub const BLIP_HORSESHOE: i32 = 3;
/// 
pub const BLIP_OYSTER: i32 = 4;
/// 
pub const BLIP_JUMP: i32 = 5;
/// 
pub const ITEM_TEXT: i32 = 0;
/// 
pub const ITEM_ICON_TEXT: i32 = 1;
/// 
pub const ITEM_SEPARATOR: i32 = 2;

/// a position in metres (12 bytes)
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Vec3 {
    pub x: f32,
    pub y: f32,
    pub z: f32,
}
const _: () = assert!(core::mem::size_of::<Vec3>() == 12);

/// a gang territory zone (24 bytes)
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct ZoneInfo {
    pub centre_x: f32,
    pub centre_y: f32,
    pub owner: i32,
    pub densities: [u8; 10],
    pub reserved: [u8; 2],
}
const _: () = assert!(core::mem::size_of::<ZoneInfo>() == 24);

/// a collectible's place and state (16 bytes)
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Collectible {
    pub position: Vec3,
    pub collected: i32,
}
const _: () = assert!(core::mem::size_of::<Collectible>() == 16);

/// one line of a mod page (16 bytes)
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct PageItem {
    pub kind: i32,
    pub texture: i32,
    pub text: i32,
    pub text_len: i32,
}
const _: () = assert!(core::mem::size_of::<PageItem>() == 16);

/// A negative status from the host (`E_*`).
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Error(pub i32);
pub type Result<T> = core::result::Result<T, Error>;
#[inline]
fn status(r: i32) -> Result<i32> {
    if r < 0 { Err(Error(r)) } else { Ok(r) }
}

/// The raw imports, as the host defines them. Prefer the safe functions at the crate's root.
pub mod sys {
    use super::*;
    #[link(wasm_import_module = "gtasamf")]
    extern "C" {
        #[link_name = "api_version"]
        pub fn api_version() -> i32;
        #[link_name = "capability"]
        pub fn capability(id: i32) -> i32;
        #[link_name = "log"]
        pub fn log(level: i32, text: *const u8, text_len: u32) -> i32;
        #[link_name = "game_time_ms"]
        pub fn game_time_ms(out: *mut i64) -> i32;
        #[link_name = "frame_counter"]
        pub fn frame_counter(out: *mut i32) -> i32;
        #[link_name = "game_running"]
        pub fn game_running() -> i32;
        #[link_name = "player_position"]
        pub fn player_position(out: *mut Vec3) -> i32;
        #[link_name = "player_health"]
        pub fn player_health(out: *mut f32) -> i32;
        #[link_name = "player_armour"]
        pub fn player_armour(out: *mut f32) -> i32;
        #[link_name = "player_money"]
        pub fn player_money(out: *mut i32) -> i32;
        #[link_name = "player_wanted_level"]
        pub fn player_wanted_level(out: *mut i32) -> i32;
        #[link_name = "player_in_vehicle"]
        pub fn player_in_vehicle(out_model: *mut i32) -> i32;
        #[link_name = "script_global_i32"]
        pub fn script_global_i32(index: i32, out: *mut i32) -> i32;
        #[link_name = "script_global_f32"]
        pub fn script_global_f32(index: i32, out: *mut f32) -> i32;
        #[link_name = "stat_get"]
        pub fn stat_get(id: i32, out: *mut f32) -> i32;
        #[link_name = "zone_count"]
        pub fn zone_count(out: *mut i32) -> i32;
        #[link_name = "zone_get"]
        pub fn zone_get(zone: i32, out: *mut ZoneInfo) -> i32;
        #[link_name = "gangs_set_fightable"]
        pub fn gangs_set_fightable(gang: i32, on: i32) -> i32;
        #[link_name = "gangs_set_defensive_wars_anywhere"]
        pub fn gangs_set_defensive_wars_anywhere(on: i32) -> i32;
        #[link_name = "gangs_set_zone_colour_mode"]
        pub fn gangs_set_zone_colour_mode(mode: i32) -> i32;
        #[link_name = "collectible_count"]
        pub fn collectible_count(kind: i32, out: *mut i32) -> i32;
        #[link_name = "collectible_get"]
        pub fn collectible_get(kind: i32, index: i32, out: *mut Collectible) -> i32;
        #[link_name = "blip_add"]
        pub fn blip_add(position: *const Vec3, icon: i32, colour_rgba: i32, out: *mut i32) -> i32;
        #[link_name = "blip_move"]
        pub fn blip_move(blip: i32, position: *const Vec3) -> i32;
        #[link_name = "blip_set_always_visible"]
        pub fn blip_set_always_visible(blip: i32, on: i32) -> i32;
        #[link_name = "blip_remove"]
        pub fn blip_remove(blip: i32) -> i32;
        #[link_name = "notify"]
        pub fn notify(text: *const u8, text_len: u32, texture: i32, seconds: f32) -> i32;
        #[link_name = "help_message"]
        pub fn help_message(text: *const u8, text_len: u32) -> i32;
        #[link_name = "texture_load"]
        pub fn texture_load(path: *const u8, path_len: u32, out: *mut i32) -> i32;
        #[link_name = "texture_free"]
        pub fn texture_free(texture: i32) -> i32;
        #[link_name = "page_create"]
        pub fn page_create(title: *const u8, title_len: u32, out: *mut i32) -> i32;
        #[link_name = "page_set_items"]
        pub fn page_set_items(page: i32, items: *const PageItem, items_count: u32) -> i32;
        #[link_name = "setting_get_i32"]
        pub fn setting_get_i32(name: *const u8, name_len: u32, default_value: i32, out: *mut i32) -> i32;
        #[link_name = "setting_set_i32"]
        pub fn setting_set_i32(name: *const u8, name_len: u32, value: i32) -> i32;
        #[link_name = "setting_get_f32"]
        pub fn setting_get_f32(name: *const u8, name_len: u32, default_value: f32, out: *mut f32) -> i32;
        #[link_name = "setting_set_f32"]
        pub fn setting_set_f32(name: *const u8, name_len: u32, value: f32) -> i32;
        #[link_name = "setting_get_str"]
        pub fn setting_get_str(name: *const u8, name_len: u32, default_value: *const u8, default_value_len: u32, out: *mut u8, out_capacity: u32, out_len: *mut i32) -> i32;
        #[link_name = "setting_set_str"]
        pub fn setting_set_str(name: *const u8, name_len: u32, value: *const u8, value_len: u32) -> i32;
        #[link_name = "data_size"]
        pub fn data_size(out: *mut i32) -> i32;
        #[link_name = "data_read"]
        pub fn data_read(buffer: *mut u8, buffer_capacity: u32, out_read: *mut i32) -> i32;
        #[link_name = "data_write"]
        pub fn data_write(data: *const u8, data_len: u32) -> i32;
        #[link_name = "debug_i32"]
        pub fn debug_i32(name: *const u8, name_len: u32, variable: *mut i32, min: i32, max: i32) -> i32;
        #[link_name = "debug_f32"]
        pub fn debug_f32(name: *const u8, name_len: u32, variable: *mut f32, min: f32, max: f32) -> i32;
        #[link_name = "debug_bool"]
        pub fn debug_bool(name: *const u8, name_len: u32, variable: *mut i32) -> i32;
        #[link_name = "debug_text"]
        pub fn debug_text(name: *const u8, name_len: u32, buffer: *mut u8, buffer_capacity: u32) -> i32;
        #[link_name = "debug_action"]
        pub fn debug_action(name: *const u8, name_len: u32, id: i32) -> i32;
    }
}

/// The host interface version the core offers: major << 16 | minor. Phases: LMGU.
#[inline]
pub fn api_version() -> Result<i32> {
    status(unsafe { sys::api_version() })
}

/// 1 if the running build provides the capability (GTASAMF_CAP_*), 0 if not. Phases: LMGU.
#[inline]
pub fn capability(id: i32) -> Result<i32> {
    status(unsafe { sys::capability(id) })
}

/// Writes a MOD_LOG line attributed to the mod (at most 100 lines a second; more are dropped). Phases: LMGU.
#[inline]
pub fn log(level: i32, text: &str) -> Result<i32> {
    status(unsafe { sys::log(level, text.as_ptr(), text.len() as u32) })
}

/// The game clock in milliseconds. Phases: MG.
#[inline]
pub fn game_time_ms() -> Result<i64> {
    let mut out: i64 = Default::default();
    status(unsafe { sys::game_time_ms(&mut out) })?;
    Ok(out)
}

/// The game's frame counter. Phases: MG.
#[inline]
pub fn frame_counter() -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::frame_counter(&mut out) })?;
    Ok(out)
}

/// 1 while a game runs, 0 otherwise. Phases: LMGU.
#[inline]
pub fn game_running() -> Result<i32> {
    status(unsafe { sys::game_running() })
}

/// The player's position. Phases: G.
#[inline]
pub fn player_position() -> Result<Vec3> {
    let mut out: Vec3 = Default::default();
    status(unsafe { sys::player_position(&mut out) })?;
    Ok(out)
}

/// The player's health. Phases: G.
#[inline]
pub fn player_health() -> Result<f32> {
    let mut out: f32 = Default::default();
    status(unsafe { sys::player_health(&mut out) })?;
    Ok(out)
}

/// The player's armour. Phases: G.
#[inline]
pub fn player_armour() -> Result<f32> {
    let mut out: f32 = Default::default();
    status(unsafe { sys::player_armour(&mut out) })?;
    Ok(out)
}

/// The player's money. Phases: G.
#[inline]
pub fn player_money() -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::player_money(&mut out) })?;
    Ok(out)
}

/// The player's wanted level, 0 to 6. Phases: G.
#[inline]
pub fn player_wanted_level() -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::player_wanted_level(&mut out) })?;
    Ok(out)
}

/// The model of the vehicle the player is in, or -1 on foot. Phases: G.
#[inline]
pub fn player_in_vehicle() -> Result<i32> {
    let mut out_model: i32 = Default::default();
    status(unsafe { sys::player_in_vehicle(&mut out_model) })?;
    Ok(out_model)
}

/// A global variable of the main mission script, by index, as an integer. Phases: G.
#[inline]
pub fn script_global_i32(index: i32) -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::script_global_i32(index, &mut out) })?;
    Ok(out)
}

/// A global variable of the main mission script, by index, as a float. Phases: G.
#[inline]
pub fn script_global_f32(index: i32) -> Result<f32> {
    let mut out: f32 = Default::default();
    status(unsafe { sys::script_global_f32(index, &mut out) })?;
    Ok(out)
}

/// One of the game's statistics, by the game's stat id. Phases: G.
#[inline]
pub fn stat_get(id: i32) -> Result<f32> {
    let mut out: f32 = Default::default();
    status(unsafe { sys::stat_get(id, &mut out) })?;
    Ok(out)
}

/// How many gang territory zones there are. Phases: G.
#[inline]
pub fn zone_count() -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::zone_count(&mut out) })?;
    Ok(out)
}

/// A territory zone's centre, owner and gang densities. Phases: G.
#[inline]
pub fn zone_get(zone: i32) -> Result<ZoneInfo> {
    let mut out: ZoneInfo = Default::default();
    status(unsafe { sys::zone_get(zone, &mut out) })?;
    Ok(out)
}

/// Gang-war policy: whether a gang can be provoked into, and attack in, gang wars (the game's own: Ballas and Vagos). Phases: LMG.
#[inline]
pub fn gangs_set_fightable(gang: i32, on: i32) -> Result<i32> {
    status(unsafe { sys::gangs_set_fightable(gang, on) })
}

/// Gang-war policy: whether defensive wars can happen in any zone the player holds. Phases: LMG.
#[inline]
pub fn gangs_set_defensive_wars_anywhere(on: i32) -> Result<i32> {
    status(unsafe { sys::gangs_set_defensive_wars_anywhere(on) })
}

/// Gang-war policy: how the map colours territories (GTASAMF_ZONE_COLOUR_*). Phases: LMG.
#[inline]
pub fn gangs_set_zone_colour_mode(mode: i32) -> Result<i32> {
    status(unsafe { sys::gangs_set_zone_colour_mode(mode) })
}

/// How many collectibles of a kind (GTASAMF_COLLECTIBLE_*) exist. Phases: G.
#[inline]
pub fn collectible_count(kind: i32) -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::collectible_count(kind, &mut out) })?;
    Ok(out)
}

/// A collectible's position and whether it was collected. Phases: G.
#[inline]
pub fn collectible_get(kind: i32, index: i32) -> Result<Collectible> {
    let mut out: Collectible = Default::default();
    status(unsafe { sys::collectible_get(kind, index, &mut out) })?;
    Ok(out)
}

/// Adds a radar blip (GTASAMF_BLIP_*; the colour is used by BLIP_MARKER). Limit 64 per mod; removed at game restart and unload. Phases: G.
#[inline]
pub fn blip_add(position: &Vec3, icon: i32, colour_rgba: i32) -> Result<Handle> {
    let mut out: Handle = Default::default();
    status(unsafe { sys::blip_add(position, icon, colour_rgba, &mut out) })?;
    Ok(out)
}

/// Moves a blip. Phases: G.
#[inline]
pub fn blip_move(blip: Handle, position: &Vec3) -> Result<i32> {
    status(unsafe { sys::blip_move(blip, position) })
}

/// Shows the blip at the radar's edge when it's out of range. Phases: G.
#[inline]
pub fn blip_set_always_visible(blip: Handle, on: i32) -> Result<i32> {
    status(unsafe { sys::blip_set_always_visible(blip, on) })
}

/// Removes a blip. Phases: G.
#[inline]
pub fn blip_remove(blip: Handle) -> Result<i32> {
    status(unsafe { sys::blip_remove(blip) })
}

/// Shows a notification at the top right (text up to 256 bytes, an optional texture or 0, 1 to 10 seconds; 8 queued per mod). Phases: MG.
#[inline]
pub fn notify(text: &str, texture: Handle, seconds: f32) -> Result<i32> {
    status(unsafe { sys::notify(text.as_ptr(), text.len() as u32, texture, seconds) })
}

/// Shows the text in the game's own help box. Phases: G.
#[inline]
pub fn help_message(text: &str) -> Result<i32> {
    status(unsafe { sys::help_message(text.as_ptr(), text.len() as u32) })
}

/// Loads a PNG (up to 1024 pixels a side) from the mod's assets/ folder. Limit 32 per mod. Phases: LMG.
#[inline]
pub fn texture_load(path: &str) -> Result<Handle> {
    let mut out: Handle = Default::default();
    status(unsafe { sys::texture_load(path.as_ptr(), path.len() as u32, &mut out) })?;
    Ok(out)
}

/// Frees a texture. Phases: LMGU.
#[inline]
pub fn texture_free(texture: Handle) -> Result<i32> {
    status(unsafe { sys::texture_free(texture) })
}

/// Creates the mod's page in gtasamf's window (one per mod; title up to 64 bytes). Phases: LMG.
#[inline]
pub fn page_create(title: &str) -> Result<Handle> {
    let mut out: Handle = Default::default();
    status(unsafe { sys::page_create(title.as_ptr(), title.len() as u32, &mut out) })?;
    Ok(out)
}

/// Replaces the page's lines (up to 64 items, each text up to 256 bytes). Phases: LMG.
#[inline]
pub fn page_set_items(page: Handle, items: &[PageItem]) -> Result<i32> {
    status(unsafe { sys::page_set_items(page, items.as_ptr(), items.len() as u32) })
}

/// Reads a setting, or the default when it isn't set. Phases: LMGU.
#[inline]
pub fn setting_get_i32(name: &str, default_value: i32) -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::setting_get_i32(name.as_ptr(), name.len() as u32, default_value, &mut out) })?;
    Ok(out)
}

/// Writes a setting (kept between starts). Phases: LMGU.
#[inline]
pub fn setting_set_i32(name: &str, value: i32) -> Result<i32> {
    status(unsafe { sys::setting_set_i32(name.as_ptr(), name.len() as u32, value) })
}

/// Reads a setting, or the default. Phases: LMGU.
#[inline]
pub fn setting_get_f32(name: &str, default_value: f32) -> Result<f32> {
    let mut out: f32 = Default::default();
    status(unsafe { sys::setting_get_f32(name.as_ptr(), name.len() as u32, default_value, &mut out) })?;
    Ok(out)
}

/// Writes a setting. Phases: LMGU.
#[inline]
pub fn setting_set_f32(name: &str, value: f32) -> Result<i32> {
    status(unsafe { sys::setting_set_f32(name.as_ptr(), name.len() as u32, value) })
}

/// Reads a text setting (or the default) into the buffer; out_len gets its full length in bytes. Phases: LMGU.
#[inline]
pub fn setting_get_str(name: &str, default_value: &str, out: &mut [u8]) -> Result<i32> {
    let mut out_len: i32 = Default::default();
    status(unsafe { sys::setting_get_str(name.as_ptr(), name.len() as u32, default_value.as_ptr(), default_value.len() as u32, out.as_mut_ptr(), out.len() as u32, &mut out_len) })?;
    Ok(out_len)
}

/// Writes a text setting (up to 1 KiB). Phases: LMGU.
#[inline]
pub fn setting_set_str(name: &str, value: &str) -> Result<i32> {
    status(unsafe { sys::setting_set_str(name.as_ptr(), name.len() as u32, value.as_ptr(), value.len() as u32) })
}

/// The size of the mod's saved data, 0 when there's none. Phases: LMGU.
#[inline]
pub fn data_size() -> Result<i32> {
    let mut out: i32 = Default::default();
    status(unsafe { sys::data_size(&mut out) })?;
    Ok(out)
}

/// Reads the mod's saved data into the buffer. Phases: LMGU.
#[inline]
pub fn data_read(buffer: &mut [u8]) -> Result<i32> {
    let mut out_read: i32 = Default::default();
    status(unsafe { sys::data_read(buffer.as_mut_ptr(), buffer.len() as u32, &mut out_read) })?;
    Ok(out_read)
}

/// Replaces the mod's saved data (up to 1 MiB; written safely). Phases: LMGU.
#[inline]
pub fn data_write(data: &[u8]) -> Result<i32> {
    status(unsafe { sys::data_write(data.as_ptr(), data.len() as u32) })
}

/// Shows an integer variable in the debug menu, editable between min and max. Phases: LMG.
#[inline]
pub fn debug_i32(name: &str, variable: &'static mut i32, min: i32, max: i32) -> Result<i32> {
    status(unsafe { sys::debug_i32(name.as_ptr(), name.len() as u32, variable, min, max) })
}

/// Shows a float variable. Phases: LMG.
#[inline]
pub fn debug_f32(name: &str, variable: &'static mut f32, min: f32, max: f32) -> Result<i32> {
    status(unsafe { sys::debug_f32(name.as_ptr(), name.len() as u32, variable, min, max) })
}

/// Shows a toggle (0 or 1). Phases: LMG.
#[inline]
pub fn debug_bool(name: &str, variable: &'static mut i32) -> Result<i32> {
    status(unsafe { sys::debug_bool(name.as_ptr(), name.len() as u32, variable) })
}

/// Shows an editable text buffer. Phases: LMG.
#[inline]
pub fn debug_text(name: &str, buffer: &'static mut [u8]) -> Result<i32> {
    status(unsafe { sys::debug_text(name.as_ptr(), name.len() as u32, buffer.as_mut_ptr(), buffer.len() as u32) })
}

/// Shows a button; pressing it raises gtasamf_on_debug_action(id). Limit 128 debug entries per mod. Phases: LMG.
#[inline]
pub fn debug_action(name: &str, id: i32) -> Result<i32> {
    status(unsafe { sys::debug_action(name.as_ptr(), name.len() as u32, id) })
}
