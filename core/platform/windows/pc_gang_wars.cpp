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
char *(__thiscall *g_text_get)(void *self, const char *key) = nullptr;
void *g_the_text = nullptr;
char *GTASAMF_CDECL text_get(const char *key) {
  return g_text_get(g_the_text, key);
}

// --- the replace hooks' detours: the core's version, never the game's ---
void *g_tramp[5]; // MinHook's way back, unused by a replace hook
// the registry and each detour's target in it, so HOOK_REMOVED counts the calls
// like other hooks
HookRegistry *g_registry = nullptr;
std::size_t g_target[5] = {SIZE_MAX, SIZE_MAX, SIZE_MAX, SIZE_MAX, SIZE_MAX};

template <int Slot, class F> auto timed(F f) {
  struct Record {
    std::chrono::steady_clock::time_point start =
        std::chrono::steady_clock::now();
    ~Record() {
      if (!g_registry)
        return;
      const auto us = std::chrono::duration_cast<std::chrono::microseconds>(
          std::chrono::steady_clock::now() - start);
      g_registry->fired(g_target[Slot], static_cast<std::uint64_t>(us.count()));
    }
  } record;
  return f();
}

void __cdecl add_kill_detour(int ped_type) {
  timed<0>([=] { mods::gang_wars::add_kill_to_provocation(ped_type); });
}
bool __cdecl pick_zone_detour() {
  return timed<1>([] { return mods::gang_wars::pick_zone_to_attack(); });
}
void __cdecl start_war_detour() {
  timed<2>([] { mods::gang_wars::start_offensive_gang_war(); });
}
void __cdecl territory_detour() {
  timed<3>(
      [] { mods::gang_wars::update_territory_under_control_percentage(); });
}
void __cdecl fill_zones_detour(bool switch_off) {
  timed<4>([=] { mods::gang_wars::fill_zones_with_gang_colours(switch_off); });
}

constexpr const char *kAddKill =
    GTASAMF_SYMBOL("CGangWars::AddKillToProvocation(int)",
                   "?AddKillToProvocation@CGangWars@@SAXH@Z");
constexpr const char *kPickZone = GTASAMF_SYMBOL(
    "CGangWars::PickZoneToAttack()", "?PickZoneToAttack@CGangWars@@SA_NXZ");
constexpr const char *kStartWar =
    GTASAMF_SYMBOL("CGangWars::StartOffensiveGangWar()",
                   "?StartOffensiveGangWar@CGangWars@@SAXXZ");
constexpr const char *kTerritory =
    GTASAMF_SYMBOL("CGangWars::UpdateTerritoryUnderControlPercentage()",
                   "?UpdateTerritoryUnderControlPercentage@CGangWars@@SAXXZ");
constexpr const char *kFillZones =
    GTASAMF_SYMBOL("CTheZones::FillZonesWithGangColours(bool)",
                   "?FillZonesWithGangColours@CTheZones@@SAX_N@Z");

} // namespace

bool PcGangWars::init(const SymbolTable &t) {
  bool ok = true;
  // a named address as the member's type; a missing one turns the capability
  // off
  auto named = [&](auto &member, const char *name, bool required = true) {
    LookupResult r = t.lookup(name);
    if (r.status == LookupStatus::Found)
      member = reinterpret_cast<std::remove_reference_t<decltype(member)>>(
          static_cast<std::uintptr_t>(r.address));
    else if (required)
      ok = false;
  };
  gtasamf_embed_gang_wars &g = access_;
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
  g.text_get = &text_get;

  functions_.clear();
  for (const char *name :
       {kAddKill, kPickZone, kStartWar, kTerritory, kFillZones}) {
    LookupResult r = t.lookup(name);
    if (r.status == LookupStatus::Found)
      functions_.push_back({name, r.address});
    else
      ok = false;
  }
  available_ = ok;
  mods::gang_wars::set_access(ok ? &access_ : nullptr);
  return ok;
}

void PcGangWars::set_patcher(CodePatcher *patcher, Log log) {
  patcher_ = patcher;
  log_ = std::move(log);
}

void PcGangWars::apply(const mods::GangPolicy &policy) {
  const bool differs = policy != mods::GangPolicy::game_default();
  if (!available_ || !patcher_)
    return;
  if (differs && !registry_) {
    std::vector<HookTargetSpec> specs = {
        {HookPointId::GangPolicy, kAddKill,
         reinterpret_cast<void *>(&add_kill_detour), &g_tramp[0],
         HookKind::Replace},
        {HookPointId::GangPolicy, kPickZone,
         reinterpret_cast<void *>(&pick_zone_detour), &g_tramp[1],
         HookKind::Replace},
        {HookPointId::GangPolicy, kStartWar,
         reinterpret_cast<void *>(&start_war_detour), &g_tramp[2],
         HookKind::Replace},
        {HookPointId::GangPolicy, kTerritory,
         reinterpret_cast<void *>(&territory_detour), &g_tramp[3],
         HookKind::Replace},
        {HookPointId::GangPolicy, kFillZones,
         reinterpret_cast<void *>(&fill_zones_detour), &g_tramp[4],
         HookKind::Replace},
    };
    registry_ = std::make_unique<HookRegistry>(*patcher_);
    auto lookup = [this](std::string_view n) {
      for (const auto &[name, address] : functions_)
        if (name == n)
          return LookupResult{LookupStatus::Found, address};
      return LookupResult{LookupStatus::Missing, 0};
    };
    registry_->install_all(specs, lookup);
    const char *slots[5] = {kAddKill, kPickZone, kStartWar, kTerritory,
                            kFillZones};
    for (std::size_t i = 0; i < registry_->targets().size(); ++i)
      for (int s = 0; s < 5; ++s)
        if (registry_->targets()[i].name == slots[s])
          g_target[s] = i;
    g_registry = registry_.get();
    for (const HookTarget &target : registry_->targets())
      if (log_)
        log_(format_hook_line(target));
  } else if (!differs && registry_) {
    remove();
  }
}

void PcGangWars::remove() {
  if (!registry_)
    return;
  g_registry = nullptr;
  for (std::size_t &t : g_target)
    t = SIZE_MAX;
  registry_->remove_all();
  for (const HookTarget &target : registry_->targets())
    if (log_ && (target.state == TargetState::Removed ||
                 target.state == TargetState::RestoreFailed))
      log_(format_hook_removed(target, -1));
  registry_.reset();
}

} // namespace gtasamf::pc
