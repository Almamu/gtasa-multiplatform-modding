// A scriptable GameBackend for the host tests (spec 006): tests set the state, the host interface
// reads it, and the calls that change the game are recorded.
#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "common/mods/game_backend.h"

namespace gtasamf::mods {

class FakeGameBackend final : public GameBackend {
public:
    // --- the state tests set ---
    std::set<Capability> unavailable;
    bool running = false;
    std::int64_t time_ms = 0;
    std::int32_t frames = 0;
    std::optional<Vec3> position;
    std::optional<PlayerStatus> status;
    std::int32_t vehicle_model = -1;
    std::map<std::int32_t, std::int32_t> globals;
    std::map<std::int32_t, float> stats;
    std::vector<ZoneInfo> zones;
    std::vector<Collectible> collectibles[kCollectibleKinds];

    // --- what the core did ---
    struct Blip {
        Vec3 at;
        std::int32_t icon = 0;
        std::uint32_t rgba = 0;
        bool always_visible = false;
    };
    std::map<std::int32_t, Blip> blips;
    std::int32_t next_blip = 1;
    std::vector<std::string> help_messages;
    GangPolicy policy = GangPolicy::game_default();
    int policy_applied = 0;

    bool available(Capability c) const override { return unavailable.count(c) == 0; }
    bool game_running() const override { return running; }
    std::int64_t game_time_ms() const override { return time_ms; }
    std::int32_t frame_counter() const override { return frames; }

    std::optional<Vec3> player_position() const override { return running ? position : std::nullopt; }
    std::optional<PlayerStatus> player_status() const override { return running ? status : std::nullopt; }
    std::optional<std::int32_t> player_vehicle_model() const override
    {
        if (!running || !position) return std::nullopt;
        return vehicle_model;
    }

    std::optional<std::int32_t> script_global(std::int32_t index) const override
    {
        auto it = globals.find(index);
        if (it == globals.end()) return std::nullopt;
        return it->second;
    }
    std::optional<float> stat(std::int32_t id) const override
    {
        auto it = stats.find(id);
        if (it == stats.end()) return std::nullopt;
        return it->second;
    }

    std::int32_t zone_count() const override { return static_cast<std::int32_t>(zones.size()); }
    std::optional<ZoneInfo> zone(std::int32_t i) const override
    {
        if (i < 0 || i >= zone_count()) return std::nullopt;
        return zones[static_cast<std::size_t>(i)];
    }
    void apply_gang_policy(const GangPolicy& p) override
    {
        policy = p;
        ++policy_applied;
    }

    std::int32_t collectible_count(CollectibleKind k) const override
    {
        return static_cast<std::int32_t>(collectibles[static_cast<int>(k)].size());
    }
    std::optional<Collectible> collectible(CollectibleKind k, std::int32_t i) const override
    {
        const auto& v = collectibles[static_cast<int>(k)];
        if (i < 0 || i >= static_cast<std::int32_t>(v.size())) return std::nullopt;
        return v[static_cast<std::size_t>(i)];
    }

    std::optional<std::int32_t> blip_add(const Vec3& at, std::int32_t icon, std::uint32_t rgba) override
    {
        if (!running) return std::nullopt;
        std::int32_t id = next_blip++;
        blips[id] = {at, icon, rgba, false};
        return id;
    }
    void blip_move(std::int32_t b, const Vec3& at) override
    {
        if (auto it = blips.find(b); it != blips.end()) it->second.at = at;
    }
    void blip_always_visible(std::int32_t b, bool on) override
    {
        if (auto it = blips.find(b); it != blips.end()) it->second.always_visible = on;
    }
    void blip_remove(std::int32_t b) override { blips.erase(b); }

    void help_message(std::string_view utf8) override { help_messages.emplace_back(utf8); }
};

} // namespace gtasamf::mods
