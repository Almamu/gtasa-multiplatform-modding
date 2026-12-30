// The retail PC 1.0 game backend for mods (spec 006, research R7, task T044):
// what mods read and change, through names from the symbols file and struct
// layouts from the decomp, kept in this file only (Principle III). A name the
// symbols file doesn't have turns off its capability. Every read of game memory
// happens inside a host function, which runs under the SEH guard (T038): a bad
// read is the calling mod's fault, never the game's crash. PC DLL only.
#pragma once

#include <cstdint>
#include <map>
#include <string>

#include "common/mods/mods_session.h"
#include "common/symbol_table.h"
#include "pc_gang_wars.h"

namespace gtasamf::pc {

class CPcGameBackend final : public mods::CLifecycleBackend {
public:
  // Resolves the names; call once, after the symbols file loaded.
  void Init(const CSymbolTable &table);
  // The names it looked for and didn't find, for the log ("" when all were
  // found).
  const std::string &Missing() const { return m_Missing; }

  bool Available(mods::eCapability c) const override;
  int64_t GameTimeMs() const override;
  int32_t FrameCounter() const override;

  std::optional<mods::CVec3> PlayerPosition() const override;
  std::optional<mods::CPlayerStatus> PlayerStatus() const override;
  std::optional<int32_t> PlayerVehicleModel() const override;
  std::optional<int32_t> ScriptGlobal(int32_t index) const override;
  std::optional<float> Stat(int32_t id) const override;
  int32_t ZoneCount() const override;
  std::optional<mods::CZoneSummary> Zone(int32_t index) const override;
  void ApplyGangPolicy(const mods::CGangPolicy &policy) override;
  int32_t CollectibleCount(mods::eCollectibleKind kind) const override;
  std::optional<mods::CCollectible> Collectible(mods::eCollectibleKind kind,
                                                int32_t index) const override;
  std::optional<int32_t> BlipAdd(const mods::CVec3 &at, int32_t icon,
                                 uint32_t rgba) override;
  void BlipMove(int32_t blip, const mods::CVec3 &at) override;
  void BlipAlwaysVisible(int32_t blip, bool on) override;
  void BlipRemove(int32_t blip) override;
  void HelpMessage(std::string_view utf8) override;

  // The gang-war functions' replace hooks (T045), installed while a mod's
  // policy differs.
  CPcGangWars &GangWars() { return m_GangWars; }

private:
  struct CBlip {
    int32_t m_nGame = -1; // the game's blip handle
    mods::CVec3 m_At;
    int32_t m_nIcon = 0;
    uint32_t m_nRgba = 0;
    bool m_bAlways = false;
  };
  bool Create(CBlip &b);
  uintptr_t Addr(const CSymbolTable &t, const char *pName);

  // resolved addresses (0: not in the symbols file)
  uintptr_t m_FindPlayerPed = 0, m_Players = 0, m_TimeMs = 0, m_Frames = 0;
  uintptr_t m_ScriptSpace = 0, m_GetStat = 0;
  uintptr_t m_NavZones = 0, m_NavZoneCount = 0, m_ZoneInfos = 0;
  uintptr_t m_Tags = 0, m_NumTags = 0, m_Pickups = 0, m_MiCamera = 0,
            m_MiHorseshoe = 0, m_MiOyster = 0;
  uintptr_t m_SetCoordBlip = 0, m_SetShortRangeBlip = 0, m_SetBlipSprite = 0,
            m_ClearBlip = 0;
  uintptr_t m_ChangeBlipColour = 0;
  uintptr_t m_SetHelp = 0;
  std::string m_Missing;
  std::map<int32_t, CBlip> m_Blips;
  int32_t m_nNextBlip = 1;
  CPcGangWars m_GangWars;
};

} // namespace gtasamf::pc
