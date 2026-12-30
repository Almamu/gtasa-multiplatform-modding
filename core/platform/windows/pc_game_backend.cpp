#include "pc_game_backend.h"

#include <algorithm>
#include <cstring>

namespace gtasamf::pc {

namespace {

// --- PC 1.0's layouts (the matching decomp, gtasa-windows-matching/src/Game)
// --- CPlaceable (Core/Placeable.h): CSimpleTransform m_transform @0x04 (its
// translate first), CMatrix* m_pMat @0x14; CMatrix's translate is its 4th row,
// @0x30.
constexpr size_t PLACEABLE_TRANSFORM = 0x04, PLACEABLE_MATRIX = 0x14,
                 MATRIX_TRANSLATE = 0x30;
// CEntity (Core/Entity.h): int16 m_nModelIndex @0x22.
constexpr size_t ENTITY_MODEL_INDEX = 0x22;
// CPed (Peds/Ped.h): CPedFlags @0x46c (bInVehicle: bit 8 of its first dword),
// CPlayerPedData* m_pPlayerData @0x480, float m_nHealth @0x540, float m_nArmour
// @0x548, CVehicle* m_pMyVehicle @0x58c.
constexpr size_t PED_FLAGS = 0x46c, PED_PLAYER_DATA = 0x480, PED_HEALTH = 0x540,
                 PED_ARMOUR = 0x548, PED_VEHICLE = 0x58c;
constexpr uint32_t PED_IN_VEHICLE_BIT = 1u << 8;
// CPlayerPedData (Core/player.h): CWanted* m_Wanted @0x00. CWanted
// (Core/Wanted.h): the star level (eWantedLevel m_WantedLevel) @0x2C.
constexpr size_t WANTED_STARS = 0x2c;
// CPlayerInfo (Core/player.h): Int32 Score (the money) @0xb8;
// CWorld::Players[0] is the player.
constexpr size_t PLAYER_INFO_MONEY = 0xb8;
// CTheScripts::ScriptSpace: 200000 bytes of main script, globals as 4-byte
// slots (Control/script.h).
constexpr int32_t SCRIPT_GLOBALS = 200000 / 4;
// CStats (Core/Stats.h): float stats 0-81, integer stats 120-342.
constexpr int32_t FLOAT_STATS = 82, FIRST_INT_STAT = 120, INT_STATS = 223;
// CZone (Core/zones.h, 0x20 bytes): Int16 x1,y1,z1,x2,y2,z2 @0x10, UInt16
// ZoneInfoIndex @0x1C. CZoneInfo (0x11 bytes): UInt8 aGangStrengths[10] @0x00.
constexpr size_t ZONE_SIZE = 0x20, ZONE_BOX = 0x10, ZONE_INFO_INDEX = 0x1c,
                 ZONE_INFO_SIZE = 0x11;
constexpr int32_t MAX_ZONES = 380;
// CTagManager (Control/tag.h): TagDesc { CEntity* m_pEntity; uint8 m_alpha; }
// (8 bytes), 150 of them; sprayed when m_alpha > 228.
constexpr size_t TAG_SIZE = 8;
constexpr uint32_t MAX_TAGS = 150;
constexpr uint8_t TAG_SPRAYED_ALPHA = 228;
// CPickup (Control/pickups.h, 0x20 bytes, 620 of them): Int16 CoorsX/Y/Z @0x10
// in eighths, UInt16 MI @0x18, UInt8 Type @0x1C (PICKUP_NONE 0 once collected
// and removed).
constexpr size_t PICKUP_SIZE = 0x20, PICKUP_COORS = 0x10, PICKUP_MODEL = 0x18,
                 PICKUP_TYPE = 0x1c;
constexpr int32_t NUM_PICKUPS = 620;
// CRadar (FrontEnd/Radar.h): BLIPTYPE_COORDS 4, BLIPDISPLAY_BLIPONLY 2,
// RADAR_SPRITE_SPRAY 63. Colours 0-8 are the radar's palette; any other value
// is RGBA (0xRRGGBBAA).
constexpr int BLIP_TYPE_COORDS = 4, BLIP_DISPLAY_BLIP_ONLY = 2,
              SPRITE_SPRAY = 63;

template <typename T> T Rd(uintptr_t a) {
  T v;
  std::memcpy(&v, reinterpret_cast<const void *>(a), sizeof v);
  return v;
}

struct CVectorPod {
  float m_fX, m_fY, m_fZ;
};
using FindPlayerPedFn = void *(__cdecl *)(int);
using GetStatFn = float(__cdecl *)(uint16_t);
using SetCoordBlipFn = int(__cdecl *)(int, CVectorPod, uint32_t, int, char *);
using SetBlipSpriteFn = void(__cdecl *)(int, int);
using ChangeBlipColourFn = void(__cdecl *)(int, uint32_t);
using ClearBlipFn = void(__cdecl *)(int);
using SetHelpFn = void(__cdecl *)(const char *, bool, bool, bool);

mods::CVec3 EntityPosition(uintptr_t e) {
  uintptr_t m = Rd<uintptr_t>(e + PLACEABLE_MATRIX);
  uintptr_t p = m ? m + MATRIX_TRANSLATE : e + PLACEABLE_TRANSFORM;
  return {Rd<float>(p), Rd<float>(p + 4), Rd<float>(p + 8)};
}

// The icons that have no radar sprite in SA: coloured blips (0xRRGGBBAA).
uint32_t IconColour(int32_t icon, uint32_t rgba) {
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

uintptr_t CPcGameBackend::Addr(const CSymbolTable &t, const char *pName) {
  CLookupResult r = t.Lookup(pName);
  if (r.m_Status == LOOKUP_FOUND)
    return static_cast<uintptr_t>(r.m_nAddress);
  if (!m_Missing.empty())
    m_Missing += ',';
  m_Missing += SymbolDisplay(pName);
  return 0;
}

void CPcGameBackend::Init(const CSymbolTable &t) {
  m_Missing.clear();
  m_FindPlayerPed =
      Addr(t, GTASAMF_SYMBOL("FindPlayerPed(int)",
                             "?FindPlayerPed@@YAPAVCPlayerPed@@H@Z"));
  m_Players = Addr(t, GTASAMF_SYMBOL("CWorld::Players",
                                     "?Players@CWorld@@2PAVCPlayerInfo@@A"));
  m_TimeMs = Addr(t, GTASAMF_SYMBOL("CTimer::m_snTimeInMilliseconds",
                                    "?m_snTimeInMilliseconds@CTimer@@2IA"));
  m_Frames = Addr(t, GTASAMF_SYMBOL("CTimer::m_FrameCounter",
                                    "?m_FrameCounter@CTimer@@2IA"));
  m_ScriptSpace = Addr(t, GTASAMF_SYMBOL("CTheScripts::ScriptSpace",
                                         "?ScriptSpace@CTheScripts@@2PAEA"));
  m_GetStat = Addr(t, GTASAMF_SYMBOL("CStats::GetStatValue(unsigned short)",
                                     "?GetStatValue@CStats@@SAMG@Z"));
  m_NavZones =
      Addr(t, GTASAMF_SYMBOL("CTheZones::NavigationZoneArray",
                             "?NavigationZoneArray@CTheZones@@2PAVCZone@@A"));
  m_NavZoneCount =
      Addr(t, GTASAMF_SYMBOL("CTheZones::TotalNumberOfNavigationZones",
                             "?TotalNumberOfNavigationZones@CTheZones@@2GA"));
  m_ZoneInfos =
      Addr(t, GTASAMF_SYMBOL("CTheZones::ZoneInfoArray",
                             "?ZoneInfoArray@CTheZones@@2PAVCZoneInfo@@A"));
  m_Tags = Addr(t, GTASAMF_SYMBOL("CTagManager::ms_tagDesc",
                                  "?ms_tagDesc@CTagManager@@0PAUTagDesc@1@A"));
  m_NumTags = Addr(t, GTASAMF_SYMBOL("CTagManager::ms_numTags",
                                     "?ms_numTags@CTagManager@@0IA"));
  m_Pickups = Addr(t, GTASAMF_SYMBOL("CPickups::aPickUps",
                                     "?aPickUps@CPickups@@2PAVCPickup@@A"));
  m_MiCamera =
      Addr(t, GTASAMF_SYMBOL("MI_PICKUP_CAMERA", "?MI_PICKUP_CAMERA@@3GA"));
  m_MiHorseshoe = Addr(t, GTASAMF_SYMBOL("MI_HORSESHOE", "?MI_HORSESHOE@@3GA"));
  m_MiOyster = Addr(t, GTASAMF_SYMBOL("MI_OYSTER", "?MI_OYSTER@@3GA"));
  m_SetCoordBlip =
      Addr(t, GTASAMF_SYMBOL("CRadar::SetCoordBlip(eBlipType,CVector,unsigned "
                             "int,eBlipDisplay,char*)",
                             "?SetCoordBlip@CRadar@@SAHW4eBlipType@@VCVector@@"
                             "IW4eBlipDisplay@@PAD@Z"));
  m_SetShortRangeBlip =
      Addr(t, GTASAMF_SYMBOL("CRadar::SetShortRangeCoordBlip(eBlipType,CVector,"
                             "unsigned int,eBlipDisplay,char*)",
                             "?SetShortRangeCoordBlip@CRadar@@SAHW4eBlipType@@"
                             "VCVector@@IW4eBlipDisplay@@PAD@Z"));
  m_SetBlipSprite = Addr(t, GTASAMF_SYMBOL("CRadar::SetBlipSprite(int,int)",
                                           "?SetBlipSprite@CRadar@@SAXHH@Z"));
  m_ChangeBlipColour =
      Addr(t, GTASAMF_SYMBOL("CRadar::ChangeBlipColour(int,unsigned int)",
                             "?ChangeBlipColour@CRadar@@SAXHI@Z"));
  m_ClearBlip = Addr(
      t, GTASAMF_SYMBOL("CRadar::ClearBlip(int)", "?ClearBlip@CRadar@@SAXH@Z"));
  m_SetHelp =
      Addr(t, GTASAMF_SYMBOL("CHud::SetHelpMessage(char const*,bool,bool,bool)",
                             "?SetHelpMessage@CHud@@SAXPBD_N11@Z"));
  // the gang-war functions' table (T045): off as a whole when a name is missing
  if (!m_GangWars.Init(t))
    m_Missing += m_Missing.empty() ? "gang-wars" : ",gang-wars";
}

bool CPcGameBackend::Available(mods::eCapability c) const {
  switch (c) {
  case mods::CAPABILITY_PLAYER:
    return m_FindPlayerPed && m_Players;
  case mods::CAPABILITY_SCRIPT_VARS:
    return m_ScriptSpace != 0;
  case mods::CAPABILITY_STATS:
    return m_GetStat != 0;
  case mods::CAPABILITY_GANGS:
    return m_NavZones && m_NavZoneCount && m_ZoneInfos &&
           m_GangWars.Available();
  case mods::CAPABILITY_COLLECTIBLES:
    return m_Tags && m_NumTags && m_Pickups && m_MiCamera && m_MiHorseshoe &&
           m_MiOyster;
  case mods::CAPABILITY_BLIPS:
    return m_SetCoordBlip && m_SetShortRangeBlip && m_SetBlipSprite &&
           m_ClearBlip && m_ChangeBlipColour;
  case mods::CAPABILITY_NOTIFY:
    return m_SetHelp != 0;
  }
  return false;
}

int64_t CPcGameBackend::GameTimeMs() const {
  return m_TimeMs ? static_cast<int64_t>(Rd<uint32_t>(m_TimeMs))
                  : CLifecycleBackend::GameTimeMs();
}

int32_t CPcGameBackend::FrameCounter() const {
  return m_Frames ? static_cast<int32_t>(Rd<uint32_t>(m_Frames))
                  : CLifecycleBackend::FrameCounter();
}

std::optional<mods::CVec3> CPcGameBackend::PlayerPosition() const {
  if (!m_bRunning || !m_FindPlayerPed)
    return std::nullopt;
  auto ped = reinterpret_cast<uintptr_t>(
      reinterpret_cast<FindPlayerPedFn>(m_FindPlayerPed)(-1));
  if (!ped)
    return std::nullopt;
  return EntityPosition(ped);
}

std::optional<mods::CPlayerStatus> CPcGameBackend::PlayerStatus() const {
  if (!m_bRunning || !m_FindPlayerPed || !m_Players)
    return std::nullopt;
  auto ped = reinterpret_cast<uintptr_t>(
      reinterpret_cast<FindPlayerPedFn>(m_FindPlayerPed)(-1));
  if (!ped)
    return std::nullopt;
  mods::CPlayerStatus s;
  s.m_fHealth = Rd<float>(ped + PED_HEALTH);
  s.m_fArmour = Rd<float>(ped + PED_ARMOUR);
  s.m_nMoney = Rd<int32_t>(m_Players + PLAYER_INFO_MONEY);
  uintptr_t data = Rd<uintptr_t>(ped + PED_PLAYER_DATA);
  uintptr_t wanted = data ? Rd<uintptr_t>(data) : 0;
  s.m_nWanted = wanted ? Rd<int32_t>(wanted + WANTED_STARS) : 0;
  return s;
}

std::optional<int32_t> CPcGameBackend::PlayerVehicleModel() const {
  if (!m_bRunning || !m_FindPlayerPed)
    return std::nullopt;
  auto ped = reinterpret_cast<uintptr_t>(
      reinterpret_cast<FindPlayerPedFn>(m_FindPlayerPed)(-1));
  if (!ped)
    return std::nullopt;
  uintptr_t veh = Rd<uintptr_t>(ped + PED_VEHICLE);
  if (!(Rd<uint32_t>(ped + PED_FLAGS) & PED_IN_VEHICLE_BIT) || !veh)
    return -1;
  return static_cast<int32_t>(Rd<int16_t>(veh + ENTITY_MODEL_INDEX));
}

std::optional<int32_t> CPcGameBackend::ScriptGlobal(int32_t index) const {
  if (!m_ScriptSpace || index < 0 || index >= SCRIPT_GLOBALS)
    return std::nullopt;
  return Rd<int32_t>(m_ScriptSpace + static_cast<uintptr_t>(index) * 4);
}

std::optional<float> CPcGameBackend::Stat(int32_t id) const {
  const bool valid = (id >= 0 && id < FLOAT_STATS) ||
                     (id >= FIRST_INT_STAT && id < FIRST_INT_STAT + INT_STATS);
  if (!m_GetStat || !valid)
    return std::nullopt;
  return reinterpret_cast<GetStatFn>(m_GetStat)(static_cast<uint16_t>(id));
}

int32_t CPcGameBackend::ZoneCount() const {
  if (!m_NavZoneCount)
    return 0;
  return std::min<int32_t>(Rd<uint16_t>(m_NavZoneCount), MAX_ZONES);
}

std::optional<mods::CZoneSummary> CPcGameBackend::Zone(int32_t i) const {
  if (!m_NavZones || !m_ZoneInfos || i < 0 || i >= ZoneCount())
    return std::nullopt;
  uintptr_t z = m_NavZones + static_cast<uintptr_t>(i) * ZONE_SIZE;
  mods::CZoneSummary out;
  out.m_fCentreX =
      (Rd<int16_t>(z + ZONE_BOX + 0) + Rd<int16_t>(z + ZONE_BOX + 6)) / 2.0f;
  out.m_fCentreY =
      (Rd<int16_t>(z + ZONE_BOX + 2) + Rd<int16_t>(z + ZONE_BOX + 8)) / 2.0f;
  uint16_t info = Rd<uint16_t>(z + ZONE_INFO_INDEX);
  if (info >= MAX_ZONES)
    return out;
  std::memcpy(
      out.m_Densities.data(),
      reinterpret_cast<const void *>(m_ZoneInfos + info * ZONE_INFO_SIZE), 10);
  int best = 0;
  for (int g = 0; g < mods::GANG_COUNT; ++g)
    if (out.m_Densities[static_cast<size_t>(g)] > best) {
      best = out.m_Densities[static_cast<size_t>(g)];
      out.m_nOwner = g;
    }
  return out;
}

// T045: the replace hooks at the five gang-war functions, while the policy
// differs from the game's
void CPcGameBackend::ApplyGangPolicy(const mods::CGangPolicy &policy) {
  m_GangWars.Apply(policy);
}

int32_t CPcGameBackend::CollectibleCount(mods::eCollectibleKind kind) const {
  if (kind == mods::COLLECTIBLE_TAG)
    return m_NumTags ? static_cast<int32_t>(
                           std::min(Rd<uint32_t>(m_NumTags), MAX_TAGS))
                     : 0;
  if (kind == mods::COLLECTIBLE_UNIQUE_JUMP)
    return 0; // the stunt-jump pool isn't in PC 1.0's symbols file
  int32_t n = 0;
  // pickups of the kind's model, in pool order
  uintptr_t miAddr = kind == mods::COLLECTIBLE_SNAPSHOT    ? m_MiCamera
                     : kind == mods::COLLECTIBLE_HORSESHOE ? m_MiHorseshoe
                                                           : m_MiOyster;
  if (!m_Pickups || !miAddr)
    return 0;
  const uint16_t mi = Rd<uint16_t>(miAddr);
  for (int32_t i = 0; i < NUM_PICKUPS; ++i)
    n += Rd<uint16_t>(m_Pickups + static_cast<uintptr_t>(i) * PICKUP_SIZE +
                      PICKUP_MODEL) == mi;
  return n;
}

std::optional<mods::CCollectible>
CPcGameBackend::Collectible(mods::eCollectibleKind kind, int32_t index) const {
  if (index < 0)
    return std::nullopt;
  if (kind == mods::COLLECTIBLE_TAG) {
    if (!m_Tags || index >= CollectibleCount(kind))
      return std::nullopt;
    uintptr_t t = m_Tags + static_cast<uintptr_t>(index) * TAG_SIZE;
    uintptr_t e = Rd<uintptr_t>(t);
    if (!e)
      return std::nullopt;
    return mods::CCollectible{EntityPosition(e),
                              Rd<uint8_t>(t + 4) > TAG_SPRAYED_ALPHA};
  }
  if (kind == mods::COLLECTIBLE_UNIQUE_JUMP)
    return std::nullopt;
  uintptr_t miAddr = kind == mods::COLLECTIBLE_SNAPSHOT    ? m_MiCamera
                     : kind == mods::COLLECTIBLE_HORSESHOE ? m_MiHorseshoe
                                                           : m_MiOyster;
  if (!m_Pickups || !miAddr)
    return std::nullopt;
  const uint16_t mi = Rd<uint16_t>(miAddr);
  int32_t seen = 0;
  for (int32_t i = 0; i < NUM_PICKUPS; ++i) {
    uintptr_t p = m_Pickups + static_cast<uintptr_t>(i) * PICKUP_SIZE;
    if (Rd<uint16_t>(p + PICKUP_MODEL) != mi)
      continue;
    if (seen++ != index)
      continue;
    mods::CVec3 at{Rd<int16_t>(p + PICKUP_COORS) / 8.0f,
                   Rd<int16_t>(p + PICKUP_COORS + 2) / 8.0f,
                   Rd<int16_t>(p + PICKUP_COORS + 4) / 8.0f};
    return mods::CCollectible{at, Rd<uint8_t>(p + PICKUP_TYPE) ==
                                      0}; // removed once collected
  }
  return std::nullopt;
}

bool CPcGameBackend::Create(CBlip &b) {
  auto pFn = reinterpret_cast<SetCoordBlipFn>(
      b.m_bAlways ? m_SetCoordBlip : m_SetShortRangeBlip);
  b.m_nGame =
      pFn(BLIP_TYPE_COORDS, CVectorPod{b.m_At.m_fX, b.m_At.m_fY, b.m_At.m_fZ},
          IconColour(b.m_nIcon, b.m_nRgba), BLIP_DISPLAY_BLIP_ONLY, nullptr);
  if (b.m_nGame < 0)
    return false;
  // SetCoordBlip ignores its colour (every new one is BLIP_COLOUR_DESTINATION,
  // light yellow); scripts recolour it, and so does gtasamf
  reinterpret_cast<ChangeBlipColourFn>(m_ChangeBlipColour)(
      b.m_nGame, IconColour(b.m_nIcon, b.m_nRgba));
  if (b.m_nIcon == 1)
    reinterpret_cast<SetBlipSpriteFn>(m_SetBlipSprite)(b.m_nGame,
                                                       SPRITE_SPRAY); // tag
  return true;
}

std::optional<int32_t> CPcGameBackend::BlipAdd(const mods::CVec3 &at,
                                               int32_t icon, uint32_t rgba) {
  if (!Available(mods::CAPABILITY_BLIPS))
    return std::nullopt;
  CBlip b;
  b.m_At = at;
  b.m_nIcon = icon;
  b.m_nRgba = rgba;
  if (!Create(b))
    return std::nullopt; // the radar is full
  int32_t id = m_nNextBlip++;
  m_Blips[id] = b;
  return id;
}

// CRadar has no call to move a coordinate blip or change its range: it's made
// again.
void CPcGameBackend::BlipMove(int32_t id, const mods::CVec3 &at) {
  auto it = m_Blips.find(id);
  if (it == m_Blips.end())
    return;
  reinterpret_cast<ClearBlipFn>(m_ClearBlip)(it->second.m_nGame);
  it->second.m_At = at;
  if (!Create(it->second))
    m_Blips.erase(it);
}

void CPcGameBackend::BlipAlwaysVisible(int32_t id, bool on) {
  auto it = m_Blips.find(id);
  if (it == m_Blips.end() || it->second.m_bAlways == on)
    return;
  reinterpret_cast<ClearBlipFn>(m_ClearBlip)(it->second.m_nGame);
  it->second.m_bAlways = on;
  if (!Create(it->second))
    m_Blips.erase(it);
}

void CPcGameBackend::BlipRemove(int32_t id) {
  auto it = m_Blips.find(id);
  if (it == m_Blips.end())
    return;
  if (m_bRunning)
    reinterpret_cast<ClearBlipFn>(m_ClearBlip)(
        it->second.m_nGame); // a new game cleared them all
  m_Blips.erase(it);
}

void CPcGameBackend::HelpMessage(std::string_view utf8) {
  if (!m_SetHelp)
    return;
  // the game copies the text into its own 400-byte buffer (FrontEnd/hud.cpp)
  std::string s(utf8.substr(0, 399));
  reinterpret_cast<SetHelpFn>(m_SetHelp)(s.c_str(), false, false, false);
}

} // namespace gtasamf::pc
