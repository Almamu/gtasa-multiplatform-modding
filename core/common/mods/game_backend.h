// What mods may read and change in the game, independent of the build (spec 006, research R7).
// One implementation per build: PC (symbols file), sa_modern (gtasamf_embed_game), fake (tests).
// The host interface (host_api.cpp) is written only against this, so it is the same everywhere
// (Principle III): no build's types or addresses appear here.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace gtasamf::mods {

// The host interface's GTASAMF_CAP_* values.
enum class Capability : int {
    Player = 1,
    ScriptVars = 2,
    Stats = 3,
    Gangs = 4,
    Collectibles = 5,
    Blips = 6,
    Notify = 7,
};
inline constexpr int kCapabilityCount = 7;

struct Vec3 {
    float x = 0, y = 0, z = 0;
};

struct PlayerStatus {
    float health = 0, armour = 0;
    std::int32_t money = 0, wanted = 0;
};

inline constexpr int kGangCount = 10; // GTASAMF_GANG_*

struct ZoneInfo {
    float centre_x = 0, centre_y = 0;
    std::int32_t owner = -1;                          // the gang with the most density, -1 none
    std::array<std::uint8_t, kGangCount> densities{}; // 0..255 per gang
};

enum class CollectibleKind : int { Tag = 0, Snapshot = 1, Horseshoe = 2, Oyster = 3, UniqueJump = 4 };
inline constexpr int kCollectibleKinds = 5;

struct Collectible {
    Vec3 position;
    bool collected = false;
};

// The gang-war policy (research R9). The defaults are the game's own rules: only Ballas and Vagos
// can be fought, defensive wars only in Grove's territory, zones coloured by owner.
struct GangPolicy {
    std::array<bool, kGangCount> fightable{};
    bool defensive_wars_anywhere = false;
    int zone_colour_mode = 0; // GTASAMF_ZONE_COLOUR_*

    static GangPolicy game_default()
    {
        GangPolicy p;
        p.fightable[0] = true; // Ballas
        p.fightable[2] = true; // Vagos
        return p;
    }
    bool operator==(const GangPolicy& o) const
    {
        return fightable == o.fightable && defensive_wars_anywhere == o.defensive_wars_anywhere &&
               zone_colour_mode == o.zone_colour_mode;
    }
    bool operator!=(const GangPolicy& o) const { return !(*this == o); }
};

class GameBackend {
public:
    virtual ~GameBackend() = default;

    // Whether a capability works on this build; when not, its functions return GTASAMF_E_UNAVAILABLE.
    virtual bool available(Capability c) const = 0;

    // A game is being played (not the front end, not loading).
    virtual bool game_running() const = 0;
    virtual std::int64_t game_time_ms() const = 0;
    virtual std::int32_t frame_counter() const = 0;

    // The player. nullopt when there's no player.
    virtual std::optional<Vec3> player_position() const = 0;
    virtual std::optional<PlayerStatus> player_status() const = 0;
    virtual std::optional<std::int32_t> player_vehicle_model() const = 0; // -1 on foot

    // The main mission script's globals (index in 4-byte slots) and the stats.
    virtual std::optional<std::int32_t> script_global(std::int32_t index) const = 0;
    virtual std::optional<float> stat(std::int32_t id) const = 0;

    // Gang territories.
    virtual std::int32_t zone_count() const = 0;
    virtual std::optional<ZoneInfo> zone(std::int32_t index) const = 0;
    // The policy the core keeps; the backend makes the game follow it (PC: replace hooks on the
    // five functions; sa_modern: the game asks gtasamf_embed_gang_policy).
    virtual void apply_gang_policy(const GangPolicy& policy) = 0;

    // Collectibles.
    virtual std::int32_t collectible_count(CollectibleKind kind) const = 0;
    virtual std::optional<Collectible> collectible(CollectibleKind kind, std::int32_t index) const = 0;

    // The game's radar blips. The ids are the game's; the core maps them to mod handles.
    virtual std::optional<std::int32_t> blip_add(const Vec3& at, std::int32_t icon, std::uint32_t rgba) = 0;
    virtual void blip_move(std::int32_t blip, const Vec3& at) = 0;
    virtual void blip_always_visible(std::int32_t blip, bool on) = 0;
    virtual void blip_remove(std::int32_t blip) = 0;

    // The game's help box.
    virtual void help_message(std::string_view utf8) = 0;
};

} // namespace gtasamf::mods
