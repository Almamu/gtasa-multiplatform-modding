// A scriptable GameBackend for the host tests (spec 006): tests set the state,
// the host interface reads it, and the calls that change the game are recorded.
#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "common/mods/game_backend.h"

namespace gtasamf::mods {

class CFakeGameBackend final : public CGameBackend {
public:
  // --- the state tests set ---
  std::set<eCapability> m_Unavailable;
  bool m_bRunning = false;
  int64_t m_nTimeMs = 0;
  int32_t m_nFrames = 0;
  std::optional<CVec3> m_Position;
  std::optional<CPlayerStatus> m_Status;
  int32_t m_nVehicleModel = -1;
  std::map<int32_t, int32_t> m_Globals;
  std::map<int32_t, float> m_Stats;
  std::vector<CZoneSummary> m_Zones;
  std::vector<CCollectible> m_aCollectibles[COLLECTIBLE_KINDS];

  // --- what the core did ---
  struct CBlip {
    CVec3 m_At;
    int32_t m_nIcon = 0;
    uint32_t m_nRgba = 0;
    bool m_bAlwaysVisible = false;
  };
  std::map<int32_t, CBlip> m_Blips;
  int32_t m_nNextBlip = 1;
  std::vector<std::string> m_HelpMessages;
  CGangPolicy m_Policy = CGangPolicy::GameDefault();
  int m_nPolicyApplied = 0;

  bool Available(eCapability c) const override {
    return m_Unavailable.count(c) == 0;
  }
  bool GameRunning() const override { return m_bRunning; }
  int64_t GameTimeMs() const override { return m_nTimeMs; }
  int32_t FrameCounter() const override { return m_nFrames; }

  std::optional<CVec3> PlayerPosition() const override {
    return m_bRunning ? m_Position : std::nullopt;
  }
  std::optional<CPlayerStatus> PlayerStatus() const override {
    return m_bRunning ? m_Status : std::nullopt;
  }
  std::optional<int32_t> PlayerVehicleModel() const override {
    if (!m_bRunning || !m_Position)
      return std::nullopt;
    return m_nVehicleModel;
  }

  std::optional<int32_t> ScriptGlobal(int32_t index) const override {
    auto it = m_Globals.find(index);
    if (it == m_Globals.end())
      return std::nullopt;
    return it->second;
  }
  std::optional<float> Stat(int32_t id) const override {
    auto it = m_Stats.find(id);
    if (it == m_Stats.end())
      return std::nullopt;
    return it->second;
  }

  int32_t ZoneCount() const override {
    return static_cast<int32_t>(m_Zones.size());
  }
  std::optional<CZoneSummary> Zone(int32_t i) const override {
    if (i < 0 || i >= ZoneCount())
      return std::nullopt;
    return m_Zones[static_cast<size_t>(i)];
  }
  void ApplyGangPolicy(const CGangPolicy &p) override {
    m_Policy = p;
    ++m_nPolicyApplied;
  }

  int32_t CollectibleCount(eCollectibleKind k) const override {
    return static_cast<int32_t>(m_aCollectibles[static_cast<int>(k)].size());
  }
  std::optional<CCollectible> Collectible(eCollectibleKind k,
                                          int32_t i) const override {
    const auto &v = m_aCollectibles[static_cast<int>(k)];
    if (i < 0 || i >= static_cast<int32_t>(v.size()))
      return std::nullopt;
    return v[static_cast<size_t>(i)];
  }

  std::optional<int32_t> BlipAdd(const CVec3 &at, int32_t icon,
                                 uint32_t rgba) override {
    if (!m_bRunning)
      return std::nullopt;
    int32_t id = m_nNextBlip++;
    m_Blips[id] = {at, icon, rgba, false};
    return id;
  }
  void BlipMove(int32_t b, const CVec3 &at) override {
    if (auto it = m_Blips.find(b); it != m_Blips.end())
      it->second.m_At = at;
  }
  void BlipAlwaysVisible(int32_t b, bool on) override {
    if (auto it = m_Blips.find(b); it != m_Blips.end())
      it->second.m_bAlwaysVisible = on;
  }
  void BlipRemove(int32_t b) override { m_Blips.erase(b); }

  void HelpMessage(std::string_view utf8) override {
    m_HelpMessages.emplace_back(utf8);
  }
};

} // namespace gtasamf::mods
