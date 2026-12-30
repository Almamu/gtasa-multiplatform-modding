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
class LifecycleBackend : public GameBackend {
public:
  bool running = false;
  std::int32_t frames = 0;
  std::int64_t time_ms = 0;

  bool available(Capability) const override { return false; }
  bool game_running() const override { return running; }
  std::int64_t game_time_ms() const override { return time_ms; }
  std::int32_t frame_counter() const override { return frames; }
  std::optional<Vec3> player_position() const override { return std::nullopt; }
  std::optional<PlayerStatus> player_status() const override {
    return std::nullopt;
  }
  std::optional<std::int32_t> player_vehicle_model() const override {
    return std::nullopt;
  }
  std::optional<std::int32_t> script_global(std::int32_t) const override {
    return std::nullopt;
  }
  std::optional<float> stat(std::int32_t) const override {
    return std::nullopt;
  }
  std::int32_t zone_count() const override { return 0; }
  std::optional<ZoneInfo> zone(std::int32_t) const override {
    return std::nullopt;
  }
  void apply_gang_policy(const GangPolicy &) override {}
  std::int32_t collectible_count(CollectibleKind) const override { return 0; }
  std::optional<Collectible> collectible(CollectibleKind,
                                         std::int32_t) const override {
    return std::nullopt;
  }
  std::optional<std::int32_t> blip_add(const Vec3 &, std::int32_t,
                                       std::uint32_t) override {
    return std::nullopt;
  }
  void blip_move(std::int32_t, const Vec3 &) override {}
  void blip_always_visible(std::int32_t, bool) override {}
  void blip_remove(std::int32_t) override {}
  void help_message(std::string_view) override {}
};

namespace session {

// `backend`: the build's game backend, or nullptr for the lifecycle-only one.
// Logs the MODS lines.
void start(const StoragePaths &paths, bool dev_mode, GameBackend *backend,
           ModLogSink log);
void stop();
void frame();          // the start of CGame::Process (a game is running)
void game_end();       // the start of CGame::Shutdown / ShutDownForRestart
ModManager *manager(); // nullptr when not started

// 008: every mod's resources/ folder (mods/<folder>/resources), and the ids of
// those whose files count now (enabled and running; a disabled or faulted mod's
// don't, FR-010).
std::vector<resources::ModResources> mod_resources();
std::vector<std::string> active_mod_ids();
bool game_running(); // a game is being played (between its first frame and its
                     // end)
void resources_follow(); // 008: the resource session follows the running mods
                         // (called each frame and after a toggle)

} // namespace session

} // namespace gtasamf::mods
