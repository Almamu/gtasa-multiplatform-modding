#include "pc_game_backend.h"

#include <algorithm>
#include <cstring>

namespace gtasamf::pc {

namespace {

// --- PC 1.0's layouts (the matching decomp, gtasa-windows-matching/src/Game)
// --- CPlaceable (Core/Placeable.h): CSimpleTransform m_transform @0x04 (its
// translate first), CMatrix* m_pMat @0x14; CMatrix's translate is its 4th row,
// @0x30.
constexpr std::size_t kPlaceableTransform = 0x04, kPlaceableMatrix = 0x14,
                      kMatrixTranslate = 0x30;
// CEntity (Core/Entity.h): int16 m_nModelIndex @0x22.
constexpr std::size_t kEntityModelIndex = 0x22;
// CPed (Peds/Ped.h): CPedFlags @0x46c (bInVehicle: bit 8 of its first dword),
// CPlayerPedData* m_pPlayerData @0x480, float m_nHealth @0x540, float m_nArmour
// @0x548, CVehicle* m_pMyVehicle @0x58c.
constexpr std::size_t kPedFlags = 0x46c, kPedPlayerData = 0x480,
                      kPedHealth = 0x540, kPedArmour = 0x548,
                      kPedVehicle = 0x58c;
constexpr std::uint32_t kPedInVehicleBit = 1u << 8;
// CPlayerPedData (Core/player.h): CWanted* m_Wanted @0x00. CWanted
// (Core/Wanted.h): the star level (eWantedLevel m_WantedLevel) @0x2C.
constexpr std::size_t kWantedStars = 0x2c;
// CPlayerInfo (Core/player.h): Int32 Score (the money) @0xb8;
// CWorld::Players[0] is the player.
constexpr std::size_t kPlayerInfoMoney = 0xb8;
// CTheScripts::ScriptSpace: 200000 bytes of main script, globals as 4-byte
// slots (Control/script.h).
constexpr std::int32_t kScriptGlobals = 200000 / 4;
// CStats (Core/Stats.h): float stats 0-81, integer stats 120-342.
constexpr std::int32_t kFloatStats = 82, kFirstIntStat = 120, kIntStats = 223;
// CZone (Core/zones.h, 0x20 bytes): Int16 x1,y1,z1,x2,y2,z2 @0x10, UInt16
// ZoneInfoIndex @0x1C. CZoneInfo (0x11 bytes): UInt8 aGangStrengths[10] @0x00.
constexpr std::size_t kZoneSize = 0x20, kZoneBox = 0x10, kZoneInfoIndex = 0x1c,
                      kZoneInfoSize = 0x11;
constexpr std::int32_t kMaxZones = 380;
// CTagManager (Control/tag.h): TagDesc { CEntity* m_pEntity; uint8 m_alpha; }
// (8 bytes), 150 of them; sprayed when m_alpha > 228.
constexpr std::size_t kTagSize = 8;
constexpr std::uint32_t kMaxTags = 150;
constexpr std::uint8_t kTagSprayedAlpha = 228;
// CPickup (Control/pickups.h, 0x20 bytes, 620 of them): Int16 CoorsX/Y/Z @0x10
// in eighths, UInt16 MI @0x18, UInt8 Type @0x1C (PICKUP_NONE 0 once collected
// and removed).
constexpr std::size_t kPickupSize = 0x20, kPickupCoors = 0x10,
                      kPickupModel = 0x18, kPickupType = 0x1c;
constexpr std::int32_t kNumPickups = 620;
// CRadar (FrontEnd/Radar.h): BLIPTYPE_COORDS 4, BLIPDISPLAY_BLIPONLY 2,
// RADAR_SPRITE_SPRAY 63. Colours 0-8 are the radar's palette; any other value
// is RGBA (0xRRGGBBAA).
constexpr int kBlipTypeCoords = 4, kBlipDisplayBlipOnly = 2, kSpriteSpray = 63;

template <typename T> T rd(std::uintptr_t a) {
  T v;
  std::memcpy(&v, reinterpret_cast<const void *>(a), sizeof v);
  return v;
}

struct CVectorPod {
  float x, y, z;
};
using FindPlayerPedFn = void *(__cdecl *)(int);
using GetStatFn = float(__cdecl *)(std::uint16_t);
using SetCoordBlipFn = int(__cdecl *)(int, CVectorPod, std::uint32_t, int,
                                      char *);
using SetBlipSpriteFn = void(__cdecl *)(int, int);
using ChangeBlipColourFn = void(__cdecl *)(int, std::uint32_t);
using ClearBlipFn = void(__cdecl *)(int);
using SetHelpFn = void(__cdecl *)(const char *, bool, bool, bool);

mods::Vec3 entity_position(std::uintptr_t e) {
  std::uintptr_t m = rd<std::uintptr_t>(e + kPlaceableMatrix);
  std::uintptr_t p = m ? m + kMatrixTranslate : e + kPlaceableTransform;
  return {rd<float>(p), rd<float>(p + 4), rd<float>(p + 8)};
}

// The icons that have no radar sprite in SA: coloured blips (0xRRGGBBAA).
std::uint32_t icon_colour(std::int32_t icon, std::uint32_t rgba) {
  switch (icon) {
  case 2:
    return 0x4fa3ffffu; // camera: light blue
  case 3:
    return 0xffd200ffu; // horseshoe: gold
  case 4:
    return 0xf0f0f0ffu; // oyster: white
  case 5:
    return 0xff5a3cffu; // unique jump: orange
  default:
    return rgba;
  }
}

} // namespace

std::uintptr_t PcGameBackend::addr(const SymbolTable &t, const char *name) {
  LookupResult r = t.lookup(name);
  if (r.status == LookupStatus::Found)
    return static_cast<std::uintptr_t>(r.address);
  if (!missing_.empty())
    missing_ += ',';
  missing_ += symbol_display(name);
  return 0;
}

void PcGameBackend::init(const SymbolTable &t) {
  missing_.clear();
  find_player_ped_ =
      addr(t, GTASAMF_SYMBOL("FindPlayerPed(int)",
                             "?FindPlayerPed@@YAPAVCPlayerPed@@H@Z"));
  players_ = addr(t, GTASAMF_SYMBOL("CWorld::Players",
                                    "?Players@CWorld@@2PAVCPlayerInfo@@A"));
  time_ms_ = addr(t, GTASAMF_SYMBOL("CTimer::m_snTimeInMilliseconds",
                                    "?m_snTimeInMilliseconds@CTimer@@2IA"));
  frames_ = addr(t, GTASAMF_SYMBOL("CTimer::m_FrameCounter",
                                   "?m_FrameCounter@CTimer@@2IA"));
  script_space_ = addr(t, GTASAMF_SYMBOL("CTheScripts::ScriptSpace",
                                         "?ScriptSpace@CTheScripts@@2PAEA"));
  get_stat_ = addr(t, GTASAMF_SYMBOL("CStats::GetStatValue(unsigned short)",
                                     "?GetStatValue@CStats@@SAMG@Z"));
  nav_zones_ =
      addr(t, GTASAMF_SYMBOL("CTheZones::NavigationZoneArray",
                             "?NavigationZoneArray@CTheZones@@2PAVCZone@@A"));
  nav_zone_count_ =
      addr(t, GTASAMF_SYMBOL("CTheZones::TotalNumberOfNavigationZones",
                             "?TotalNumberOfNavigationZones@CTheZones@@2GA"));
  zone_infos_ =
      addr(t, GTASAMF_SYMBOL("CTheZones::ZoneInfoArray",
                             "?ZoneInfoArray@CTheZones@@2PAVCZoneInfo@@A"));
  tags_ = addr(t, GTASAMF_SYMBOL("CTagManager::ms_tagDesc",
                                 "?ms_tagDesc@CTagManager@@0PAUTagDesc@1@A"));
  num_tags_ = addr(t, GTASAMF_SYMBOL("CTagManager::ms_numTags",
                                     "?ms_numTags@CTagManager@@0IA"));
  pickups_ = addr(t, GTASAMF_SYMBOL("CPickups::aPickUps",
                                    "?aPickUps@CPickups@@2PAVCPickup@@A"));
  mi_camera_ =
      addr(t, GTASAMF_SYMBOL("MI_PICKUP_CAMERA", "?MI_PICKUP_CAMERA@@3GA"));
  mi_horseshoe_ = addr(t, GTASAMF_SYMBOL("MI_HORSESHOE", "?MI_HORSESHOE@@3GA"));
  mi_oyster_ = addr(t, GTASAMF_SYMBOL("MI_OYSTER", "?MI_OYSTER@@3GA"));
  set_coord_blip_ =
      addr(t, GTASAMF_SYMBOL("CRadar::SetCoordBlip(eBlipType,CVector,unsigned "
                             "int,eBlipDisplay,char*)",
                             "?SetCoordBlip@CRadar@@SAHW4eBlipType@@VCVector@@"
                             "IW4eBlipDisplay@@PAD@Z"));
  set_short_range_blip_ =
      addr(t, GTASAMF_SYMBOL("CRadar::SetShortRangeCoordBlip(eBlipType,CVector,"
                             "unsigned int,eBlipDisplay,char*)",
                             "?SetShortRangeCoordBlip@CRadar@@SAHW4eBlipType@@"
                             "VCVector@@IW4eBlipDisplay@@PAD@Z"));
  set_blip_sprite_ = addr(t, GTASAMF_SYMBOL("CRadar::SetBlipSprite(int,int)",
                                            "?SetBlipSprite@CRadar@@SAXHH@Z"));
  change_blip_colour_ =
      addr(t, GTASAMF_SYMBOL("CRadar::ChangeBlipColour(int,unsigned int)",
                             "?ChangeBlipColour@CRadar@@SAXHI@Z"));
  clear_blip_ = addr(
      t, GTASAMF_SYMBOL("CRadar::ClearBlip(int)", "?ClearBlip@CRadar@@SAXH@Z"));
  set_help_ =
      addr(t, GTASAMF_SYMBOL("CHud::SetHelpMessage(char const*,bool,bool,bool)",
                             "?SetHelpMessage@CHud@@SAXPBD_N11@Z"));
  // the gang-war functions' table (T045): off as a whole when a name is missing
  if (!gang_wars_.init(t))
    missing_ += missing_.empty() ? "gang-wars" : ",gang-wars";
}

bool PcGameBackend::available(mods::Capability c) const {
  using mods::Capability;
  switch (c) {
  case Capability::Player:
    return find_player_ped_ && players_;
  case Capability::ScriptVars:
    return script_space_ != 0;
  case Capability::Stats:
    return get_stat_ != 0;
  case Capability::Gangs:
    return nav_zones_ && nav_zone_count_ && zone_infos_ &&
           gang_wars_.available();
  case Capability::Collectibles:
    return tags_ && num_tags_ && pickups_ && mi_camera_ && mi_horseshoe_ &&
           mi_oyster_;
  case Capability::Blips:
    return set_coord_blip_ && set_short_range_blip_ && set_blip_sprite_ &&
           clear_blip_ && change_blip_colour_;
  case Capability::Notify:
    return set_help_ != 0;
  }
  return false;
}

std::int64_t PcGameBackend::game_time_ms() const {
  return time_ms_ ? static_cast<std::int64_t>(rd<std::uint32_t>(time_ms_))
                  : LifecycleBackend::game_time_ms();
}

std::int32_t PcGameBackend::frame_counter() const {
  return frames_ ? static_cast<std::int32_t>(rd<std::uint32_t>(frames_))
                 : LifecycleBackend::frame_counter();
}

std::optional<mods::Vec3> PcGameBackend::player_position() const {
  if (!running || !find_player_ped_)
    return std::nullopt;
  auto ped = reinterpret_cast<std::uintptr_t>(
      reinterpret_cast<FindPlayerPedFn>(find_player_ped_)(-1));
  if (!ped)
    return std::nullopt;
  return entity_position(ped);
}

std::optional<mods::PlayerStatus> PcGameBackend::player_status() const {
  if (!running || !find_player_ped_ || !players_)
    return std::nullopt;
  auto ped = reinterpret_cast<std::uintptr_t>(
      reinterpret_cast<FindPlayerPedFn>(find_player_ped_)(-1));
  if (!ped)
    return std::nullopt;
  mods::PlayerStatus s;
  s.health = rd<float>(ped + kPedHealth);
  s.armour = rd<float>(ped + kPedArmour);
  s.money = rd<std::int32_t>(players_ + kPlayerInfoMoney);
  std::uintptr_t data = rd<std::uintptr_t>(ped + kPedPlayerData);
  std::uintptr_t wanted = data ? rd<std::uintptr_t>(data) : 0;
  s.wanted = wanted ? rd<std::int32_t>(wanted + kWantedStars) : 0;
  return s;
}

std::optional<std::int32_t> PcGameBackend::player_vehicle_model() const {
  if (!running || !find_player_ped_)
    return std::nullopt;
  auto ped = reinterpret_cast<std::uintptr_t>(
      reinterpret_cast<FindPlayerPedFn>(find_player_ped_)(-1));
  if (!ped)
    return std::nullopt;
  std::uintptr_t veh = rd<std::uintptr_t>(ped + kPedVehicle);
  if (!(rd<std::uint32_t>(ped + kPedFlags) & kPedInVehicleBit) || !veh)
    return -1;
  return static_cast<std::int32_t>(rd<std::int16_t>(veh + kEntityModelIndex));
}

std::optional<std::int32_t>
PcGameBackend::script_global(std::int32_t index) const {
  if (!script_space_ || index < 0 || index >= kScriptGlobals)
    return std::nullopt;
  return rd<std::int32_t>(script_space_ +
                          static_cast<std::uintptr_t>(index) * 4);
}

std::optional<float> PcGameBackend::stat(std::int32_t id) const {
  const bool valid = (id >= 0 && id < kFloatStats) ||
                     (id >= kFirstIntStat && id < kFirstIntStat + kIntStats);
  if (!get_stat_ || !valid)
    return std::nullopt;
  return reinterpret_cast<GetStatFn>(get_stat_)(static_cast<std::uint16_t>(id));
}

std::int32_t PcGameBackend::zone_count() const {
  if (!nav_zone_count_)
    return 0;
  return std::min<std::int32_t>(rd<std::uint16_t>(nav_zone_count_), kMaxZones);
}

std::optional<mods::ZoneInfo> PcGameBackend::zone(std::int32_t i) const {
  if (!nav_zones_ || !zone_infos_ || i < 0 || i >= zone_count())
    return std::nullopt;
  std::uintptr_t z = nav_zones_ + static_cast<std::uintptr_t>(i) * kZoneSize;
  mods::ZoneInfo out;
  out.centre_x = (rd<std::int16_t>(z + kZoneBox + 0) +
                  rd<std::int16_t>(z + kZoneBox + 6)) /
                 2.0f;
  out.centre_y = (rd<std::int16_t>(z + kZoneBox + 2) +
                  rd<std::int16_t>(z + kZoneBox + 8)) /
                 2.0f;
  std::uint16_t info = rd<std::uint16_t>(z + kZoneInfoIndex);
  if (info >= kMaxZones)
    return out;
  std::memcpy(
      out.densities.data(),
      reinterpret_cast<const void *>(zone_infos_ + info * kZoneInfoSize), 10);
  int best = 0;
  for (int g = 0; g < mods::kGangCount; ++g)
    if (out.densities[static_cast<std::size_t>(g)] > best) {
      best = out.densities[static_cast<std::size_t>(g)];
      out.owner = g;
    }
  return out;
}

// T045: the replace hooks at the five gang-war functions, while the policy
// differs from the game's
void PcGameBackend::apply_gang_policy(const mods::GangPolicy &policy) {
  gang_wars_.apply(policy);
}

std::int32_t
PcGameBackend::collectible_count(mods::CollectibleKind kind) const {
  using mods::CollectibleKind;
  if (kind == CollectibleKind::Tag)
    return num_tags_ ? static_cast<std::int32_t>(
                           std::min(rd<std::uint32_t>(num_tags_), kMaxTags))
                     : 0;
  if (kind == CollectibleKind::UniqueJump)
    return 0; // the stunt-jump pool isn't in PC 1.0's symbols file
  std::int32_t n = 0;
  // pickups of the kind's model, in pool order
  std::uintptr_t mi_addr = kind == CollectibleKind::Snapshot    ? mi_camera_
                           : kind == CollectibleKind::Horseshoe ? mi_horseshoe_
                                                                : mi_oyster_;
  if (!pickups_ || !mi_addr)
    return 0;
  const std::uint16_t mi = rd<std::uint16_t>(mi_addr);
  for (std::int32_t i = 0; i < kNumPickups; ++i)
    n += rd<std::uint16_t>(pickups_ +
                           static_cast<std::uintptr_t>(i) * kPickupSize +
                           kPickupModel) == mi;
  return n;
}

std::optional<mods::Collectible>
PcGameBackend::collectible(mods::CollectibleKind kind,
                           std::int32_t index) const {
  using mods::CollectibleKind;
  if (index < 0)
    return std::nullopt;
  if (kind == CollectibleKind::Tag) {
    if (!tags_ || index >= collectible_count(kind))
      return std::nullopt;
    std::uintptr_t t = tags_ + static_cast<std::uintptr_t>(index) * kTagSize;
    std::uintptr_t e = rd<std::uintptr_t>(t);
    if (!e)
      return std::nullopt;
    return mods::Collectible{entity_position(e),
                             rd<std::uint8_t>(t + 4) > kTagSprayedAlpha};
  }
  if (kind == CollectibleKind::UniqueJump)
    return std::nullopt;
  std::uintptr_t mi_addr = kind == CollectibleKind::Snapshot    ? mi_camera_
                           : kind == CollectibleKind::Horseshoe ? mi_horseshoe_
                                                                : mi_oyster_;
  if (!pickups_ || !mi_addr)
    return std::nullopt;
  const std::uint16_t mi = rd<std::uint16_t>(mi_addr);
  std::int32_t seen = 0;
  for (std::int32_t i = 0; i < kNumPickups; ++i) {
    std::uintptr_t p = pickups_ + static_cast<std::uintptr_t>(i) * kPickupSize;
    if (rd<std::uint16_t>(p + kPickupModel) != mi)
      continue;
    if (seen++ != index)
      continue;
    mods::Vec3 at{rd<std::int16_t>(p + kPickupCoors) / 8.0f,
                  rd<std::int16_t>(p + kPickupCoors + 2) / 8.0f,
                  rd<std::int16_t>(p + kPickupCoors + 4) / 8.0f};
    return mods::Collectible{at, rd<std::uint8_t>(p + kPickupType) ==
                                     0}; // removed once collected
  }
  return std::nullopt;
}

bool PcGameBackend::create(Blip &b) {
  auto fn = reinterpret_cast<SetCoordBlipFn>(b.always ? set_coord_blip_
                                                      : set_short_range_blip_);
  b.game = fn(kBlipTypeCoords, CVectorPod{b.at.x, b.at.y, b.at.z},
              icon_colour(b.icon, b.rgba), kBlipDisplayBlipOnly, nullptr);
  if (b.game < 0)
    return false;
  // SetCoordBlip ignores its colour (every new one is BLIP_COLOUR_DESTINATION,
  // light yellow); scripts recolour it, and so does gtasamf
  reinterpret_cast<ChangeBlipColourFn>(change_blip_colour_)(
      b.game, icon_colour(b.icon, b.rgba));
  if (b.icon == 1)
    reinterpret_cast<SetBlipSpriteFn>(set_blip_sprite_)(b.game,
                                                        kSpriteSpray); // tag
  return true;
}

std::optional<std::int32_t> PcGameBackend::blip_add(const mods::Vec3 &at,
                                                    std::int32_t icon,
                                                    std::uint32_t rgba) {
  if (!available(mods::Capability::Blips))
    return std::nullopt;
  Blip b;
  b.at = at;
  b.icon = icon;
  b.rgba = rgba;
  if (!create(b))
    return std::nullopt; // the radar is full
  std::int32_t id = next_blip_++;
  blips_[id] = b;
  return id;
}

// CRadar has no call to move a coordinate blip or change its range: it's made
// again.
void PcGameBackend::blip_move(std::int32_t id, const mods::Vec3 &at) {
  auto it = blips_.find(id);
  if (it == blips_.end())
    return;
  reinterpret_cast<ClearBlipFn>(clear_blip_)(it->second.game);
  it->second.at = at;
  if (!create(it->second))
    blips_.erase(it);
}

void PcGameBackend::blip_always_visible(std::int32_t id, bool on) {
  auto it = blips_.find(id);
  if (it == blips_.end() || it->second.always == on)
    return;
  reinterpret_cast<ClearBlipFn>(clear_blip_)(it->second.game);
  it->second.always = on;
  if (!create(it->second))
    blips_.erase(it);
}

void PcGameBackend::blip_remove(std::int32_t id) {
  auto it = blips_.find(id);
  if (it == blips_.end())
    return;
  if (running)
    reinterpret_cast<ClearBlipFn>(clear_blip_)(
        it->second.game); // a new game cleared them all
  blips_.erase(it);
}

void PcGameBackend::help_message(std::string_view utf8) {
  if (!set_help_)
    return;
  // the game copies the text into its own 400-byte buffer (FrontEnd/hud.cpp)
  std::string s(utf8.substr(0, 399));
  reinterpret_cast<SetHelpFn>(set_help_)(s.c_str(), false, false, false);
}

} // namespace gtasamf::pc
