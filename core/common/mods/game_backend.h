// What mods may read and change in the game, independent of the build (spec
// 006, research R7). One implementation per build: PC (symbols file), sa_modern
// (gtasamf_embed_game), fake (tests). The host interface (host_api.cpp) is
// written only against this, so it is the same everywhere (Principle III): no
// build's types or addresses appear here.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace gtasamf::mods {

// The host interface's GTASAMF_CAP_* values.
enum eCapability : int {
  CAPABILITY_PLAYER = 1,
  CAPABILITY_SCRIPT_VARS = 2,
  CAPABILITY_STATS = 3,
  CAPABILITY_GANGS = 4,
  CAPABILITY_COLLECTIBLES = 5,
  CAPABILITY_BLIPS = 6,
  CAPABILITY_NOTIFY = 7,
};
inline constexpr int CAPABILITY_COUNT = 7;

struct CVec3 {
  float m_fX = 0, m_fY = 0, m_fZ = 0;
};

struct CPlayerStatus {
  float m_fHealth = 0, m_fArmour = 0;
  int32_t m_nMoney = 0, m_nWanted = 0;
};

inline constexpr int GANG_COUNT = 10; // GTASAMF_GANG_*

struct CZoneSummary {
  float m_fCentreX = 0, m_fCentreY = 0;
  int32_t m_nOwner = -1; // the gang with the most density, -1 none
  std::array<uint8_t, GANG_COUNT> m_Densities{}; // 0..255 per gang
};

enum eCollectibleKind : int {
  COLLECTIBLE_TAG = 0,
  COLLECTIBLE_SNAPSHOT = 1,
  COLLECTIBLE_HORSESHOE = 2,
  COLLECTIBLE_OYSTER = 3,
  COLLECTIBLE_UNIQUE_JUMP = 4
};
inline constexpr int COLLECTIBLE_KINDS = 5;

struct CCollectible {
  CVec3 m_Position;
  bool m_bCollected = false;
};

// The gang-war policy (research R9). The defaults are the game's own rules:
// only Ballas and Vagos can be fought, defensive wars only in Grove's
// territory, zones coloured by owner.
struct CGangPolicy {
  std::array<bool, GANG_COUNT> m_Fightable{};
  bool m_bDefensiveWarsAnywhere = false;
  int m_nZoneColourMode = 0; // GTASAMF_ZONE_COLOUR_*

  static CGangPolicy GameDefault() {
    CGangPolicy p;
    p.m_Fightable[0] = true; // Ballas
    p.m_Fightable[2] = true; // Vagos
    return p;
  }
  bool operator==(const CGangPolicy &o) const {
    return m_Fightable == o.m_Fightable &&
           m_bDefensiveWarsAnywhere == o.m_bDefensiveWarsAnywhere &&
           m_nZoneColourMode == o.m_nZoneColourMode;
  }
  bool operator!=(const CGangPolicy &o) const { return !(*this == o); }
};

class CGameBackend {
public:
  virtual ~CGameBackend() = default;

  // Whether a capability works on this build; when not, its functions return
  // GTASAMF_E_UNAVAILABLE.
  virtual bool Available(eCapability c) const = 0;

  // A game is being played (not the front end, not loading).
  virtual bool GameRunning() const = 0;
  virtual int64_t GameTimeMs() const = 0;
  virtual int32_t FrameCounter() const = 0;

  // The player. nullopt when there's no player.
  virtual std::optional<CVec3> PlayerPosition() const = 0;
  virtual std::optional<CPlayerStatus> PlayerStatus() const = 0;
  virtual std::optional<int32_t> PlayerVehicleModel() const = 0; // -1 on foot

  // The main mission script's globals (index in 4-byte slots) and the stats.
  virtual std::optional<int32_t> ScriptGlobal(int32_t index) const = 0;
  virtual std::optional<float> Stat(int32_t id) const = 0;

  // Gang territories.
  virtual int32_t ZoneCount() const = 0;
  virtual std::optional<CZoneSummary> Zone(int32_t index) const = 0;
  // The policy the core keeps; the backend makes the game follow it (PC:
  // replace hooks on the five functions; sa_modern: the game asks
  // gtasamf_embed_gang_policy).
  virtual void ApplyGangPolicy(const CGangPolicy &policy) = 0;

  // Collectibles.
  virtual int32_t CollectibleCount(eCollectibleKind kind) const = 0;
  virtual std::optional<CCollectible> Collectible(eCollectibleKind kind,
                                                  int32_t index) const = 0;

  // The game's radar blips. The ids are the game's; the core maps them to mod
  // handles.
  virtual std::optional<int32_t> BlipAdd(const CVec3 &at, int32_t icon,
                                         uint32_t rgba) = 0;
  virtual void BlipMove(int32_t blip, const CVec3 &at) = 0;
  virtual void BlipAlwaysVisible(int32_t blip, bool on) = 0;
  virtual void BlipRemove(int32_t blip) = 0;

  // The game's help box.
  virtual void HelpMessage(std::string_view utf8) = 0;
};

} // namespace gtasamf::mods
