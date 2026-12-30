#include "common/ui/ui_embed.h"
#include "common/resources/embed_resource_backend.h"

#include "common/mods/gang_wars.h"
#include "common/mods/mods_session.h"

#include <chrono>
#include <cstddef>
#include <cstring>

#if defined(_WIN32)
#include "platform/windows/ui_guard_win32.h"
#endif

namespace {

gtasamf_embed_rw g_rw;
bool g_have_rw = false;
gtasamf::ui::CUi *g_ui = nullptr;

// The host's table through UiRwApi's plain functions.
void *RasterCreate(int w, int h, int d, int f) {
  return g_rw.raster_create(w, h, d, f);
}
unsigned char *RasterLock(void *pR, int level, int f) {
  return g_rw.raster_lock(pR, level, f);
}
void RasterUnlock(void *pR) { g_rw.raster_unlock(pR); }
void RasterDestroy(void *pR) { g_rw.raster_destroy(pR); }
int RasterStride(void *pR) { return g_rw.raster_stride(pR); }
int StateSet(int s, void *pV) { return g_rw.render_state_set(s, pV); }
int StateGet(int s, void *pV) { return g_rw.render_state_get(s, pV); }
int Im2d(int p, void *pV, int n, unsigned short *pI, int ni) {
  return g_rw.im2d_render_indexed(p, pV, n, pI, ni);
}
float NearZ() { return g_rw.near_screen_z(); }
float RecipNear() { return g_rw.recip_near_z(); }
void WriteVertex(void *pDst, float x, float y, float z, float rhw,
                 uint32_t argb, float u, float v) {
  g_rw.write_vertex(pDst, x, y, z, rhw, argb, u, v);
}

} // namespace

extern "C" void gtasamf_ui_embed_set_rw(const gtasamf_embed_rw *pRw) {
  g_have_rw = pRw && pRw->struct_size >= sizeof(gtasamf_embed_rw);
  if (g_have_rw)
    std::memcpy(&g_rw, pRw, sizeof g_rw);
}

namespace gtasamf::ui {

void EmbedStart(const CUiInfo &info, CUi::Log log) {
  if (g_ui)
    return;
  if (!g_have_rw) {
    if (log)
      log(LOG_LEVEL_WARN, "UI", "state=unavailable reason=rw-table-missing");
    return;
  }
  CUiRwApi api;
  // a member the host left NULL stays NULL: UiRwApi::missing() names it
  if (g_rw.raster_create)
    api.m_pRasterCreate = &RasterCreate;
  if (g_rw.raster_lock)
    api.m_pRasterLock = &RasterLock;
  if (g_rw.raster_unlock)
    api.m_pRasterUnlock = &RasterUnlock;
  if (g_rw.raster_destroy)
    api.m_pRasterDestroy = &RasterDestroy;
  if (g_rw.raster_stride)
    api.m_pRasterStride = &RasterStride;
  if (g_rw.render_state_set)
    api.m_pRenderStateSet = &StateSet;
  if (g_rw.render_state_get)
    api.m_pRenderStateGet = &StateGet;
  if (g_rw.im2d_render_indexed)
    api.m_pIm2dRenderIndexed = &Im2d;
  if (g_rw.near_screen_z)
    api.m_pNearScreenZ = &NearZ;
  if (g_rw.recip_near_z)
    api.m_pRecipNearZ = &RecipNear;
  if (g_rw.write_vertex)
    api.m_pWriteVertex = &WriteVertex;
  api.m_nVertexSize = g_rw.vertex_size;
  api.m_nRasterFormat = g_rw.raster_format;
  api.m_bBgra = g_rw.pixel_order == 0;

  static CUi ui;
#if defined(_WIN32)
  UiGuard pGuard = &gtasamf::pc::SehGuard;
#else
  UiGuard pGuard = &DefaultGuard;
#endif
  const bool bOk = ui.Init(
      api, CPadLayout::PcLineage(), info, std::move(log),
      [] {
        return static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now().time_since_epoch())
                .count());
      },
      pGuard);
  if (bOk)
    g_ui = &ui;
}

void EmbedStop() {
  if (!g_ui)
    return;
  g_ui->Shutdown(false);
  g_ui = nullptr;
}

} // namespace gtasamf::ui

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_after_update_pads(
    void *pNewKeyboard, const void *pOldKeyboard, void *pNewMouse,
    const void *pOldMouse, gtasamf_i32 screenW, gtasamf_i32 screenH,
    gtasamf_i32 cursorX, gtasamf_i32 cursorY) {
  using namespace gtasamf::ui;
  if (!g_ui || !g_ui->Available() || !pNewKeyboard || !pOldKeyboard ||
      !pNewMouse || !pOldMouse)
    return 0;
  if (cursorX >= 0 && cursorY >= 0)
    g_ui->SetMenuCursor(static_cast<float>(cursorX),
                        static_cast<float>(cursorY));
  if (!g_ui->AfterUpdatePads(pNewKeyboard, pOldKeyboard, pNewMouse, pOldMouse,
                             screenW, screenH))
    return 0;
  CUiInput::Swallow(pNewKeyboard, pOldKeyboard, pNewMouse, pOldMouse,
                    CPadLayout::PcLineage());
  return 1;
}

extern "C" void GTASAMF_CDECL
gtasamf_embed_after_draw_menu(gtasamf_i32 menuActive, gtasamf_u32 gameState) {
  if (!g_ui || !g_ui->Available())
    return;
  g_ui->AfterDrawMenu(menuActive != 0, gameState);
}

extern "C" void GTASAMF_CDECL gtasamf_embed_menu_area(gtasamf_i32 x,
                                                      gtasamf_i32 y,
                                                      gtasamf_i32 w,
                                                      gtasamf_i32 h) {
  if (!g_ui)
    return;
  g_ui->SetMenuArea(static_cast<float>(x), static_cast<float>(y),
                    static_cast<float>(w), static_cast<float>(h));
}

// 006: the mods' lifecycle (contracts/embed-game.md "Lifecycle"); dt is
// measured by the core.
extern "C" void GTASAMF_CDECL gtasamf_embed_frame(void) {
  gtasamf::mods::session::Frame();
}

extern "C" void GTASAMF_CDECL gtasamf_embed_game_end(void) {
  gtasamf::mods::session::GameEnd();
}

// --- 006: the game table (contracts/embed-game.md) ---

namespace {

gtasamf_embed_game g_game;
bool g_have_game = false;

// The mods' game backend over the host's table; the lifecycle part (running,
// frames, time) comes from the frame calls. A NULL entry turns off its
// capability.
class CEmbedGameBackend final : public gtasamf::mods::CLifecycleBackend {
public:
  bool Available(gtasamf::mods::eCapability c) const override {
    using gtasamf::mods::eCapability;
    const gtasamf_embed_game &g = g_game;
    switch (c) {
    case gtasamf::mods::CAPABILITY_PLAYER:
      return g.player_position && g.player_status && g.player_vehicle_model;
    case gtasamf::mods::CAPABILITY_SCRIPT_VARS:
      return g.script_global != nullptr;
    case gtasamf::mods::CAPABILITY_STATS:
      return g.stat_get != nullptr;
    case gtasamf::mods::CAPABILITY_GANGS:
      return g.zone_count && g.zone_info && gtasamf::mods::gang_wars::Access();
    case gtasamf::mods::CAPABILITY_COLLECTIBLES:
      return g.collectible_count && g.collectible_get;
    case gtasamf::mods::CAPABILITY_BLIPS:
      return g.blip_add && g.blip_move && g.blip_always_visible &&
             g.blip_remove;
    case gtasamf::mods::CAPABILITY_NOTIFY:
      return g.help_message != nullptr;
    }
    return false;
  }
  std::optional<gtasamf::mods::CVec3> PlayerPosition() const override {
    gtasamf_cvector p;
    if (!g_game.player_position || !g_game.player_position(&p))
      return std::nullopt;
    return gtasamf::mods::CVec3{p.x, p.y, p.z};
  }
  std::optional<gtasamf::mods::CPlayerStatus> PlayerStatus() const override {
    gtasamf::mods::CPlayerStatus s;
    if (!g_game.player_status ||
        !g_game.player_status(&s.m_fHealth, &s.m_fArmour, &s.m_nMoney,
                              &s.m_nWanted))
      return std::nullopt;
    return s;
  }
  std::optional<int32_t> PlayerVehicleModel() const override {
    if (!g_game.player_vehicle_model || !PlayerPosition())
      return std::nullopt;
    return g_game.player_vehicle_model();
  }
  std::optional<int32_t> ScriptGlobal(int32_t index) const override {
    gtasamf_i32 v = 0;
    if (!g_game.script_global || !g_game.script_global(index, &v))
      return std::nullopt;
    return v;
  }
  std::optional<float> Stat(int32_t id) const override {
    float v = 0;
    if (!g_game.stat_get || !g_game.stat_get(id, &v))
      return std::nullopt;
    return v;
  }
  int32_t ZoneCount() const override {
    return g_game.zone_count ? g_game.zone_count() : 0;
  }
  std::optional<gtasamf::mods::CZoneSummary> Zone(int32_t i) const override {
    float c[2];
    gtasamf::mods::CZoneSummary z;
    if (!g_game.zone_info ||
        !g_game.zone_info(i, c, z.m_Densities.data(), &z.m_nOwner))
      return std::nullopt;
    z.m_fCentreX = c[0];
    z.m_fCentreY = c[1];
    return z;
  }
  // the game calls gtasamf_embed_<function> at the start of the five gang-war
  // functions
  void ApplyGangPolicy(const gtasamf::mods::CGangPolicy &) override {}
  int32_t CollectibleCount(gtasamf::mods::eCollectibleKind k) const override {
    return g_game.collectible_count
               ? g_game.collectible_count(static_cast<gtasamf_i32>(k))
               : 0;
  }
  std::optional<gtasamf::mods::CCollectible>
  Collectible(gtasamf::mods::eCollectibleKind k, int32_t i) const override {
    gtasamf_cvector p;
    gtasamf_i32 done = 0;
    if (!g_game.collectible_get ||
        !g_game.collectible_get(static_cast<gtasamf_i32>(k), i, &p, &done))
      return std::nullopt;
    return gtasamf::mods::CCollectible{{p.x, p.y, p.z}, done != 0};
  }
  std::optional<int32_t> BlipAdd(const gtasamf::mods::CVec3 &at, int32_t icon,
                                 uint32_t rgba) override {
    const gtasamf_cvector p = {at.m_fX, at.m_fY, at.m_fZ};
    if (!g_game.blip_add)
      return std::nullopt;
    gtasamf_i32 b = g_game.blip_add(&p, icon, rgba);
    if (b < 0)
      return std::nullopt;
    return b;
  }
  void BlipMove(int32_t b, const gtasamf::mods::CVec3 &at) override {
    const gtasamf_cvector p = {at.m_fX, at.m_fY, at.m_fZ};
    if (g_game.blip_move)
      g_game.blip_move(b, &p);
  }
  void BlipAlwaysVisible(int32_t b, bool on) override {
    if (g_game.blip_always_visible)
      g_game.blip_always_visible(b, on ? 1 : 0);
  }
  void BlipRemove(int32_t b) override {
    if (g_game.blip_remove)
      g_game.blip_remove(b);
  }
  void HelpMessage(std::string_view utf8) override {
    if (!g_game.help_message)
      return;
    std::string s(utf8);
    g_game.help_message(s.c_str());
  }
};

CEmbedGameBackend g_embed_backend;

} // namespace

extern "C" void gtasamf_ui_embed_set_game(const gtasamf_embed_game *pGame) {
  std::memset(&g_game, 0, sizeof g_game);
  g_have_game = pGame && pGame->struct_size >= sizeof(gtasamf_u32);
  // a host built with an older header passes a smaller table: its missing
  // members stay NULL
  if (g_have_game)
    std::memcpy(&g_game, pGame,
                pGame->struct_size < sizeof g_game ? pGame->struct_size
                                                   : sizeof g_game);
  // the gang-war functions' access table: complete, or the gangs capability is
  // off
  const gtasamf_embed_gang_wars *pGw = g_have_game ? g_game.gang_wars : nullptr;
  gtasamf::mods::gang_wars::SetAccess(
      pGw && pGw->struct_size >= sizeof(gtasamf_embed_gang_wars) ? pGw
                                                                 : nullptr);
  // 008: the resources table (NULL: no resource kind is served)
  gtasamf::resources::embed::SetTable(g_have_game ? g_game.resources : nullptr);
}

namespace gtasamf::ui {

mods::CGameBackend *EmbedGameBackend() {
  return g_have_game ? &g_embed_backend : nullptr;
}

} // namespace gtasamf::ui

// The five gang-war functions (contracts/embed-game.md): gtasamf's version runs
// while a mod's policy differs from the game's rules (1: the game returns);
// otherwise the game's own body runs (0).
extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_add_kill_to_provocation(gtasamf_i32 pedType) {
  if (!gtasamf::mods::gang_wars::Active())
    return 0;
  gtasamf::mods::gang_wars::AddKillToProvocation(pedType);
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_pick_zone_to_attack(gtasamf_i32 *pResult) {
  if (!pResult || !gtasamf::mods::gang_wars::Active())
    return 0;
  *pResult = gtasamf::mods::gang_wars::PickZoneToAttack() ? 1 : 0;
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_start_offensive_gang_war(void) {
  if (!gtasamf::mods::gang_wars::Active())
    return 0;
  gtasamf::mods::gang_wars::StartOffensiveGangWar();
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_update_territory_under_control_percentage(void) {
  if (!gtasamf::mods::gang_wars::Active())
    return 0;
  gtasamf::mods::gang_wars::UpdateTerritoryUnderControlPercentage();
  return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL
gtasamf_embed_fill_zones_with_gang_colours(gtasamf_i32 switchOff) {
  if (!gtasamf::mods::gang_wars::Active())
    return 0;
  gtasamf::mods::gang_wars::FillZonesWithGangColours(switchOff != 0);
  return 1;
}

extern "C" void GTASAMF_CDECL
gtasamf_embed_after_hud_draw(gtasamf_i32 screenW, gtasamf_i32 screenH) {
  if (g_ui && g_ui->Available())
    g_ui->AfterHudDraw(screenW, screenH);
}
