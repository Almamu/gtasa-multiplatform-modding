#include "pc_gang_wars.h"

#include <chrono>
#include <cstdint>
#include <cstring>
#include <type_traits>

#include "common/mods/gang_wars.h"

namespace gtasamf::pc {

namespace {

// TheText.Get(key): CText::Get is a member function (thiscall), the one member
// of the table that can't point at the game's function itself
char *(__thiscall *g_text_get)(void *pSelf, const char *pKey) = nullptr;
void *g_the_text = nullptr;
char *GTASAMF_CDECL TextGet(const char *pKey) {
  return g_text_get(g_the_text, pKey);
}

// --- the replace hooks' detours: the core's version, never the game's ---
void *g_tramp[5]; // MinHook's way back, unused by a replace hook
// the registry and each detour's target in it, so HOOK_REMOVED counts the calls
// like other hooks
CHookRegistry *g_registry = nullptr;
size_t g_target[5] = {SIZE_MAX, SIZE_MAX, SIZE_MAX, SIZE_MAX, SIZE_MAX};

template <int Slot, class F> auto Timed(F f) {
  struct CRecord {
    std::chrono::steady_clock::time_point m_Start =
        std::chrono::steady_clock::now();
    ~CRecord() {
      if (!g_registry)
        return;
      const auto us = std::chrono::duration_cast<std::chrono::microseconds>(
          std::chrono::steady_clock::now() - m_Start);
      g_registry->Fired(g_target[Slot], static_cast<uint64_t>(us.count()));
    }
  } record;
  return f();
}

void __cdecl AddKillDetour(int pedType) {
  Timed<0>([=] { mods::gang_wars::AddKillToProvocation(pedType); });
}
bool __cdecl PickZoneDetour() {
  return Timed<1>([] { return mods::gang_wars::PickZoneToAttack(); });
}
void __cdecl StartWarDetour() {
  Timed<2>([] { mods::gang_wars::StartOffensiveGangWar(); });
}
void __cdecl TerritoryDetour() {
  Timed<3>([] { mods::gang_wars::UpdateTerritoryUnderControlPercentage(); });
}
void __cdecl FillZonesDetour(bool switchOff) {
  Timed<4>([=] { mods::gang_wars::FillZonesWithGangColours(switchOff); });
}

constexpr const char *ADD_KILL =
    GTASAMF_SYMBOL("CGangWars::AddKillToProvocation(int)",
                   "?AddKillToProvocation@CGangWars@@SAXH@Z");
constexpr const char *PICK_ZONE = GTASAMF_SYMBOL(
    "CGangWars::PickZoneToAttack()", "?PickZoneToAttack@CGangWars@@SA_NXZ");
constexpr const char *START_WAR =
    GTASAMF_SYMBOL("CGangWars::StartOffensiveGangWar()",
                   "?StartOffensiveGangWar@CGangWars@@SAXXZ");
constexpr const char *TERRITORY =
    GTASAMF_SYMBOL("CGangWars::UpdateTerritoryUnderControlPercentage()",
                   "?UpdateTerritoryUnderControlPercentage@CGangWars@@SAXXZ");
constexpr const char *FILL_ZONES =
    GTASAMF_SYMBOL("CTheZones::FillZonesWithGangColours(bool)",
                   "?FillZonesWithGangColours@CTheZones@@SAX_N@Z");

} // namespace

bool CPcGangWars::Init(const CSymbolTable &t) {
  bool ok = true;
  // a named address as the member's type; a missing one turns the capability
  // off
  auto named = [&](auto &member, const char *pName, bool required = true) {
    CLookupResult r = t.Lookup(pName);
    if (r.m_Status == LOOKUP_FOUND)
      member = reinterpret_cast<std::remove_reference_t<decltype(member)>>(
          static_cast<uintptr_t>(r.m_nAddress));
    else if (required)
      ok = false;
  };
  gtasamf_embed_gang_wars &g = m_Access;
  std::memset(&g, 0, sizeof g);
  g.struct_size = sizeof g;
  named(g.NavigationZoneArray,
        GTASAMF_SYMBOL("CTheZones::NavigationZoneArray",
                       "?NavigationZoneArray@CTheZones@@2PAVCZone@@A"));
  named(g.TotalNumberOfNavigationZones,
        GTASAMF_SYMBOL("CTheZones::TotalNumberOfNavigationZones",
                       "?TotalNumberOfNavigationZones@CTheZones@@2GA"));
  named(g.ZoneInfoArray,
        GTASAMF_SYMBOL("CTheZones::ZoneInfoArray",
                       "?ZoneInfoArray@CTheZones@@2PAVCZoneInfo@@A"));
  named(g.TotalNumberOfZoneInfos,
        GTASAMF_SYMBOL("CTheZones::TotalNumberOfZoneInfos",
                       "?TotalNumberOfZoneInfos@CTheZones@@2GA"));
  named(g.bCanTriggerGangWarWhenOnAMission,
        GTASAMF_SYMBOL("CGangWars::bCanTriggerGangWarWhenOnAMission",
                       "?bCanTriggerGangWarWhenOnAMission@CGangWars@@2_NA"));
  named(g.Provocation, GTASAMF_SYMBOL("CGangWars::Provocation",
                                      "?Provocation@CGangWars@@2MA"));
  named(g.NumSpecificZones, GTASAMF_SYMBOL("CGangWars::NumSpecificZones",
                                           "?NumSpecificZones@CGangWars@@2HA"));
  named(g.aSpecificZones, GTASAMF_SYMBOL("CGangWars::aSpecificZones",
                                         "?aSpecificZones@CGangWars@@2PAHA"));
  named(g.Gang1, GTASAMF_SYMBOL("CGangWars::Gang1", "?Gang1@CGangWars@@2HA"));
  named(g.Gang2, GTASAMF_SYMBOL("CGangWars::Gang2", "?Gang2@CGangWars@@2HA"));
  named(g.pZoneInfoToFightOver,
        GTASAMF_SYMBOL("CGangWars::pZoneInfoToFightOver",
                       "?pZoneInfoToFightOver@CGangWars@@2PAVCZoneInfo@@A"));
  named(g.pZoneToFightOver,
        GTASAMF_SYMBOL("CGangWars::pZoneToFightOver",
                       "?pZoneToFightOver@CGangWars@@2PAVCZone@@A"));
  named(g.PointOfAttack,
        GTASAMF_SYMBOL("CGangWars::PointOfAttack",
                       "?PointOfAttack@CGangWars@@2VCVector@@A"));
  named(g.CoorsOfPlayerAtStartOfWar,
        GTASAMF_SYMBOL("CGangWars::CoorsOfPlayerAtStartOfWar",
                       "?CoorsOfPlayerAtStartOfWar@CGangWars@@2VCVector@@A"));
  named(g.Difficulty,
        GTASAMF_SYMBOL("CGangWars::Difficulty", "?Difficulty@CGangWars@@2MA"));
  named(g.TerritoryUnderControlPercentage,
        GTASAMF_SYMBOL("CGangWars::TerritoryUnderControlPercentage",
                       "?TerritoryUnderControlPercentage@CGangWars@@2MA"));
  named(g.State, GTASAMF_SYMBOL("CGangWars::State", "?State@CGangWars@@2HA"));
  named(g.State2,
        GTASAMF_SYMBOL("CGangWars::State2", "?State2@CGangWars@@2HA"));
  named(g.TimeStarted, GTASAMF_SYMBOL("CGangWars::TimeStarted",
                                      "?TimeStarted@CGangWars@@2IA"));
  named(g.WarFerocity, GTASAMF_SYMBOL("CGangWars::WarFerocity",
                                      "?WarFerocity@CGangWars@@2HA"));
  named(g.bTrainingMission,
        GTASAMF_SYMBOL("CGangWars::bTrainingMission",
                       "?bTrainingMission@CGangWars@@2_NA"));
  named(g.pDriveByCar,
        GTASAMF_SYMBOL(
            "pDriveByCar",
            "?pDriveByCar@@3PAVCAutomobile@@A")); // a file-scope global in
                                                  // gangwars.cpp
  named(g.GangRatings, GTASAMF_SYMBOL("CGangWars::GangRatings",
                                      "?GangRatings@CGangWars@@2PAHA"));
  named(g.GangRatingStrength,
        GTASAMF_SYMBOL("CGangWars::GangRatingStrength",
                       "?GangRatingStrength@CGangWars@@2PAHA"));
  named(g.gaGangColoursR,
        GTASAMF_SYMBOL("gaGangColoursR", "?gaGangColoursR@@3PAEA"));
  named(g.gaGangColoursG,
        GTASAMF_SYMBOL("gaGangColoursG", "?gaGangColoursG@@3PAEA"));
  named(g.gaGangColoursB,
        GTASAMF_SYMBOL("gaGangColoursB", "?gaGangColoursB@@3PAEA"));
  named(g.m_snTimeInMilliseconds,
        GTASAMF_SYMBOL("CTimer::m_snTimeInMilliseconds",
                       "?m_snTimeInMilliseconds@CTimer@@2IA"));
  // the game's own functions: the same signatures, cdecl
  named(g.IsPlayerOnAMission,
        GTASAMF_SYMBOL("CTheScripts::IsPlayerOnAMission()",
                       "?IsPlayerOnAMission@CTheScripts@@SAEXZ"));
  named(g.InitSequence, GTASAMF_SYMBOL("CCarCtrl::InitSequence(int)",
                                       "?InitSequence@CCarCtrl@@SAXH@Z"));
  named(g.FindSequenceElement,
        GTASAMF_SYMBOL("CCarCtrl::FindSequenceElement(int)",
                       "?FindSequenceElement@CCarCtrl@@SAHH@Z"));
  named(g.Calc2DDistanceBetween2Zones,
        GTASAMF_SYMBOL(
            "CTheZones::Calc2DDistanceBetween2Zones(CZone*,CZone*)",
            "?Calc2DDistanceBetween2Zones@CTheZones@@SAMPAVCZone@@0@Z"));
  named(g.FindPlayerCoors,
        GTASAMF_SYMBOL("FindPlayerCoors(int)",
                       "?FindPlayerCoors@@YA?AVCVector@@H@Z"));
  named(g.GetZoneInfo,
        GTASAMF_SYMBOL("CTheZones::GetZoneInfo(CVector const*,CZone**)",
                       "?GetZoneInfo@CTheZones@@SAPAVCZoneInfo@@PBVCVector@@"
                       "PAPAVCZone@@@Z"));
  named(g.CanPlayerStartAGangWarHere,
        GTASAMF_SYMBOL(
            "CGangWars::CanPlayerStartAGangWarHere(CZoneInfo*)",
            "?CanPlayerStartAGangWarHere@CGangWars@@SAEPAVCZoneInfo@@@Z"));
  named(g.GetStatValue, GTASAMF_SYMBOL("CStats::GetStatValue(unsigned short)",
                                       "?GetStatValue@CStats@@SAMG@Z"));
  named(g.SetStatValue,
        GTASAMF_SYMBOL("CStats::SetStatValue(unsigned short,float)",
                       "?SetStatValue@CStats@@SAXGM@Z"));
  named(g.AddMessage,
        GTASAMF_SYMBOL(
            "CMessages::AddMessage(char*,unsigned int,unsigned short,bool)",
            "?AddMessage@CMessages@@SAXPADIG_N@Z"));
  named(g.AddToPreviousBriefArray,
        GTASAMF_SYMBOL("CMessages::AddToPreviousBriefArray(char*,int,int,int,"
                       "int,int,int,char*)",
                       "?AddToPreviousBriefArray@CMessages@@SAXPADHHHHHH0@Z"));
  named(g.ClearTheStreets, GTASAMF_SYMBOL("CGangWars::ClearTheStreets()",
                                          "?ClearTheStreets@CGangWars@@SAXXZ"));
  named(g.TellGangMembersTo,
        GTASAMF_SYMBOL("CGangWars::TellGangMembersTo(int)",
                       "?TellGangMembersTo@CGangWars@@SAXH@Z"));
  // TheText.Get(key): a member function (thiscall), so through text_get
  named(g_text_get,
        GTASAMF_SYMBOL("CText::Get(char const*)", "?Get@CText@@QAEPADPBD@Z"));
  named(g_the_text, GTASAMF_SYMBOL("TheText", "?TheText@@3VCText@@A"));
  g.text_get = &TextGet;

  m_Functions.clear();
  for (const char *pName :
       {ADD_KILL, PICK_ZONE, START_WAR, TERRITORY, FILL_ZONES}) {
    CLookupResult r = t.Lookup(pName);
    if (r.m_Status == LOOKUP_FOUND)
      m_Functions.push_back({pName, r.m_nAddress});
    else
      ok = false;
  }
  m_bAvailable = ok;
  mods::gang_wars::SetAccess(ok ? &m_Access : nullptr);
  return ok;
}

void CPcGangWars::SetPatcher(CCodePatcher *pPatcher, Log log) {
  m_pPatcher = pPatcher;
  m_Log = std::move(log);
}

void CPcGangWars::Apply(const mods::CGangPolicy &policy) {
  const bool differs = policy != mods::CGangPolicy::GameDefault();
  if (!m_bAvailable || !m_pPatcher)
    return;
  if (differs && !m_Registry) {
    std::vector<CHookTargetSpec> specs = {
        {HOOK_POINT_GANG_POLICY, ADD_KILL,
         reinterpret_cast<void *>(&AddKillDetour), &g_tramp[0], HOOK_REPLACE},
        {HOOK_POINT_GANG_POLICY, PICK_ZONE,
         reinterpret_cast<void *>(&PickZoneDetour), &g_tramp[1], HOOK_REPLACE},
        {HOOK_POINT_GANG_POLICY, START_WAR,
         reinterpret_cast<void *>(&StartWarDetour), &g_tramp[2], HOOK_REPLACE},
        {HOOK_POINT_GANG_POLICY, TERRITORY,
         reinterpret_cast<void *>(&TerritoryDetour), &g_tramp[3], HOOK_REPLACE},
        {HOOK_POINT_GANG_POLICY, FILL_ZONES,
         reinterpret_cast<void *>(&FillZonesDetour), &g_tramp[4], HOOK_REPLACE},
    };
    m_Registry = std::make_unique<CHookRegistry>(*m_pPatcher);
    auto lookup = [this](std::string_view n) {
      for (const auto &[name, address] : m_Functions)
        if (name == n)
          return CLookupResult{LOOKUP_FOUND, address};
      return CLookupResult{LOOKUP_MISSING, 0};
    };
    m_Registry->InstallAll(specs, lookup);
    const char *slots[5] = {ADD_KILL, PICK_ZONE, START_WAR, TERRITORY,
                            FILL_ZONES};
    for (size_t i = 0; i < m_Registry->Targets().size(); ++i)
      for (int s = 0; s < 5; ++s)
        if (m_Registry->Targets()[i].m_Name == slots[s])
          g_target[s] = i;
    g_registry = m_Registry.get();
    for (const CHookTarget &target : m_Registry->Targets())
      if (m_Log)
        m_Log(FormatHookLine(target));
  } else if (!differs && m_Registry) {
    Remove();
  }
}

void CPcGangWars::Remove() {
  if (!m_Registry)
    return;
  g_registry = nullptr;
  for (size_t &t : g_target)
    t = SIZE_MAX;
  m_Registry->RemoveAll();
  for (const CHookTarget &target : m_Registry->Targets())
    if (m_Log && (target.m_State == TARGET_REMOVED ||
                  target.m_State == TARGET_RESTORE_FAILED))
      m_Log(FormatHookRemoved(target, -1));
  m_Registry.reset();
}

} // namespace gtasamf::pc
