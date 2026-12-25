// The retail PC 1.0 game backend for mods (spec 006, research R7, task T044): what mods read and
// change, through names from the symbols file and struct layouts from the decomp, kept in this file
// only (Principle III). A name the symbols file doesn't have turns off its capability. Every read of
// game memory happens inside a host function, which runs under the SEH guard (T038): a bad read is
// the calling mod's fault, never the game's crash. PC DLL only.
#pragma once

#include <cstdint>
#include <map>
#include <string>

#include "common/mods/mods_session.h"
#include "common/symbol_table.h"
#include "pc_gang_wars.h"

namespace gtasamf::pc {

class PcGameBackend final : public mods::LifecycleBackend {
public:
    // Resolves the names; call once, after the symbols file loaded.
    void init(const SymbolTable& table);
    // The names it looked for and didn't find, for the log ("" when all were found).
    const std::string& missing() const { return missing_; }

    bool available(mods::Capability c) const override;
    std::int64_t game_time_ms() const override;
    std::int32_t frame_counter() const override;

    std::optional<mods::Vec3> player_position() const override;
    std::optional<mods::PlayerStatus> player_status() const override;
    std::optional<std::int32_t> player_vehicle_model() const override;
    std::optional<std::int32_t> script_global(std::int32_t index) const override;
    std::optional<float> stat(std::int32_t id) const override;
    std::int32_t zone_count() const override;
    std::optional<mods::ZoneInfo> zone(std::int32_t index) const override;
    void apply_gang_policy(const mods::GangPolicy& policy) override;
    std::int32_t collectible_count(mods::CollectibleKind kind) const override;
    std::optional<mods::Collectible> collectible(mods::CollectibleKind kind, std::int32_t index) const override;
    std::optional<std::int32_t> blip_add(const mods::Vec3& at, std::int32_t icon, std::uint32_t rgba) override;
    void blip_move(std::int32_t blip, const mods::Vec3& at) override;
    void blip_always_visible(std::int32_t blip, bool on) override;
    void blip_remove(std::int32_t blip) override;
    void help_message(std::string_view utf8) override;

    // The gang-war functions' replace hooks (T045), installed while a mod's policy differs.
    PcGangWars& gang_wars() { return gang_wars_; }

private:
    struct Blip {
        std::int32_t game = -1; // the game's blip handle
        mods::Vec3 at;
        std::int32_t icon = 0;
        std::uint32_t rgba = 0;
        bool always = false;
    };
    bool create(Blip& b);
    std::uintptr_t addr(const SymbolTable& t, const char* name);

    // resolved addresses (0: not in the symbols file)
    std::uintptr_t find_player_ped_ = 0, players_ = 0, time_ms_ = 0, frames_ = 0;
    std::uintptr_t script_space_ = 0, get_stat_ = 0;
    std::uintptr_t nav_zones_ = 0, nav_zone_count_ = 0, zone_infos_ = 0;
    std::uintptr_t tags_ = 0, num_tags_ = 0, pickups_ = 0, mi_camera_ = 0, mi_horseshoe_ = 0, mi_oyster_ = 0;
    std::uintptr_t set_coord_blip_ = 0, set_short_range_blip_ = 0, set_blip_sprite_ = 0, clear_blip_ = 0;
    std::uintptr_t change_blip_colour_ = 0;
    std::uintptr_t set_help_ = 0;
    std::string missing_;
    std::map<std::int32_t, Blip> blips_;
    std::int32_t next_blip_ = 1;
    PcGangWars gang_wars_;
};

} // namespace gtasamf::pc
