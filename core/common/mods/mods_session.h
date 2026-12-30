// The process's mod session (spec 006, task T022): one ModManager, started by
// the core's start (both builds, after the UI line and before STARTUP_OUTCOME)
// and stopped first thing in its stop. Driven from the game's own points, the
// same on both builds (contracts/embed-game.md "Lifecycle"):
//   frame()     at the start of CGame::Process: retail's per-frame hook,
//   sa_modern's
//               gtasamf_embed_frame;
//   game_end()  at the start of CGame::Shutdown and CGame::ShutDownForRestart:
//   retail's
//               game-shutdown hooks, sa_modern's gtasamf_embed_game_end.
// Main thread only; every call is a no-op before start, after stop, or with
// mods unavailable.
#pragma once

#include <memory>
#include <optional>

#include "common/mods/game_backend.h"
#include "common/mods/mod_manager.h"
#include "common/mods/storage.h"
#include "common/resources/packs.h"

namespace gtasamf::mods {

// What each build tells the session about the game when it has no fuller
// backend: a game is running between its first frame and its end; every
// capability is unavailable. A build's backend may derive from it to keep these
// three and add capabilities (sa_modern's, over gtasamf_embed_game).
class CLifecycleBackend : public CGameBackend {
public:
  bool m_bRunning = false;
  int32_t m_nFrames = 0;
  int64_t m_nTimeMs = 0;

  bool Available(eCapability) const override { return false; }
  bool GameRunning() const override { return m_bRunning; }
  int64_t GameTimeMs() const override { return m_nTimeMs; }
  int32_t FrameCounter() const override { return m_nFrames; }
  std::optional<CVec3> PlayerPosition() const override { return std::nullopt; }
  std::optional<CPlayerStatus> PlayerStatus() const override {
    return std::nullopt;
  }
  std::optional<int32_t> PlayerVehicleModel() const override {
    return std::nullopt;
  }
  std::optional<int32_t> ScriptGlobal(int32_t) const override {
    return std::nullopt;
  }
  std::optional<float> Stat(int32_t) const override { return std::nullopt; }
  int32_t ZoneCount() const override { return 0; }
  std::optional<CZoneSummary> Zone(int32_t) const override {
    return std::nullopt;
  }
  void ApplyGangPolicy(const CGangPolicy &) override {}
  int32_t CollectibleCount(eCollectibleKind) const override { return 0; }
  std::optional<CCollectible> Collectible(eCollectibleKind,
                                          int32_t) const override {
    return std::nullopt;
  }
  std::optional<int32_t> BlipAdd(const CVec3 &, int32_t, uint32_t) override {
    return std::nullopt;
  }
  void BlipMove(int32_t, const CVec3 &) override {}
  void BlipAlwaysVisible(int32_t, bool) override {}
  void BlipRemove(int32_t) override {}
  void HelpMessage(std::string_view) override {}
};

namespace session {

// `backend`: the build's game backend, or nullptr for the lifecycle-only one.
// Logs the MODS lines.
void Start(const CStoragePaths &paths, bool devMode, CGameBackend *pBackend,
           ModLogSink log);
void Stop();
void Frame();           // the start of CGame::Process (a game is running)
void GameEnd();         // the start of CGame::Shutdown / ShutDownForRestart
CModManager *Manager(); // nullptr when not started

// 008: every mod's resources/ folder (mods/<folder>/resources), and the ids of
// those whose files count now (enabled and running; a disabled or faulted mod's
// don't, FR-010).
std::vector<resources::CModResources> ModResources();
std::vector<std::string> ActiveModIds();
bool GameRunning(); // a game is being played (between its first frame and its
                    // end)
void ResourcesFollow(); // 008: the resource session follows the running mods
                        // (called each frame and after a toggle)

} // namespace session

} // namespace gtasamf::mods
