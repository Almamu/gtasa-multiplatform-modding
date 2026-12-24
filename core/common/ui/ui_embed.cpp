#include "common/ui/ui_embed.h"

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
gtasamf::ui::Ui* g_ui = nullptr;

// The host's table through UiRwApi's plain functions.
void* raster_create(int w, int h, int d, int f) { return g_rw.raster_create(w, h, d, f); }
unsigned char* raster_lock(void* r, int level, int f) { return g_rw.raster_lock(r, level, f); }
void raster_unlock(void* r) { g_rw.raster_unlock(r); }
void raster_destroy(void* r) { g_rw.raster_destroy(r); }
int raster_stride(void* r) { return g_rw.raster_stride(r); }
int state_set(int s, void* v) { return g_rw.render_state_set(s, v); }
int state_get(int s, void* v) { return g_rw.render_state_get(s, v); }
int im2d(int p, void* v, int n, unsigned short* i, int ni) { return g_rw.im2d_render_indexed(p, v, n, i, ni); }
float near_z() { return g_rw.near_screen_z(); }
float recip_near() { return g_rw.recip_near_z(); }
void write_vertex(void* dst, float x, float y, float z, float rhw, std::uint32_t argb, float u, float v)
{
    g_rw.write_vertex(dst, x, y, z, rhw, argb, u, v);
}


} // namespace

extern "C" void gtasamf_ui_embed_set_rw(const gtasamf_embed_rw* rw)
{
    g_have_rw = rw && rw->struct_size >= sizeof(gtasamf_embed_rw);
    if (g_have_rw) std::memcpy(&g_rw, rw, sizeof g_rw);
}

namespace gtasamf::ui {

void embed_start(const UiInfo& info, Ui::Log log)
{
    if (g_ui) return;
    if (!g_have_rw) {
        if (log) log(LogLevel::Warn, "UI", "state=unavailable reason=rw-table-missing");
        return;
    }
    UiRwApi api;
    // a member the host left NULL stays NULL: UiRwApi::missing() names it
    if (g_rw.raster_create) api.raster_create = &raster_create;
    if (g_rw.raster_lock) api.raster_lock = &raster_lock;
    if (g_rw.raster_unlock) api.raster_unlock = &raster_unlock;
    if (g_rw.raster_destroy) api.raster_destroy = &raster_destroy;
    if (g_rw.raster_stride) api.raster_stride = &raster_stride;
    if (g_rw.render_state_set) api.render_state_set = &state_set;
    if (g_rw.render_state_get) api.render_state_get = &state_get;
    if (g_rw.im2d_render_indexed) api.im2d_render_indexed = &im2d;
    if (g_rw.near_screen_z) api.near_screen_z = &near_z;
    if (g_rw.recip_near_z) api.recip_near_z = &recip_near;
    if (g_rw.write_vertex) api.write_vertex = &write_vertex;
    api.vertex_size = g_rw.vertex_size;
    api.raster_format = g_rw.raster_format;
    api.bgra = g_rw.pixel_order == 0;

    static Ui ui;
#if defined(_WIN32)
    UiGuard guard = &gtasamf::pc::seh_guard;
#else
    UiGuard guard = &default_guard;
#endif
    const bool ok = ui.init(
        api, PadLayout::pc_lineage(), info, std::move(log),
        [] {
            return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
                                                  std::chrono::steady_clock::now().time_since_epoch())
                                                  .count());
        },
        guard);
    if (ok) g_ui = &ui;
}

void embed_stop()
{
    if (!g_ui) return;
    g_ui->shutdown(false);
    g_ui = nullptr;
}

} // namespace gtasamf::ui

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_after_update_pads(void* new_keyboard,
                                                                    const void* old_keyboard,
                                                                    void* new_mouse, const void* old_mouse,
                                                                    gtasamf_i32 screen_w, gtasamf_i32 screen_h,
                                                                    gtasamf_i32 cursor_x, gtasamf_i32 cursor_y)
{
    using namespace gtasamf::ui;
    if (!g_ui || !g_ui->available() || !new_keyboard || !old_keyboard || !new_mouse || !old_mouse)
        return 0;
    if (cursor_x >= 0 && cursor_y >= 0)
        g_ui->set_menu_cursor(static_cast<float>(cursor_x), static_cast<float>(cursor_y));
    if (!g_ui->after_update_pads(new_keyboard, old_keyboard, new_mouse, old_mouse, screen_w, screen_h))
        return 0;
    UiInput::swallow(new_keyboard, old_keyboard, new_mouse, old_mouse, PadLayout::pc_lineage());
    return 1;
}

extern "C" void GTASAMF_CDECL gtasamf_embed_after_draw_menu(gtasamf_i32 menu_active, gtasamf_u32 game_state)
{
    if (!g_ui || !g_ui->available()) return;
    g_ui->after_draw_menu(menu_active != 0, game_state);
}

extern "C" void GTASAMF_CDECL gtasamf_embed_menu_area(gtasamf_i32 x, gtasamf_i32 y, gtasamf_i32 w, gtasamf_i32 h)
{
    if (!g_ui) return;
    g_ui->set_menu_area(static_cast<float>(x), static_cast<float>(y), static_cast<float>(w), static_cast<float>(h));
}

// 006: the mods' lifecycle (contracts/embed-game.md "Lifecycle"); dt is measured by the core.
extern "C" void GTASAMF_CDECL gtasamf_embed_frame(void) { gtasamf::mods::session::frame(); }

extern "C" void GTASAMF_CDECL gtasamf_embed_game_end(void) { gtasamf::mods::session::game_end(); }

// --- 006: the game table (contracts/embed-game.md) ---

namespace {

gtasamf_embed_game g_game;
bool g_have_game = false;

// The mods' game backend over the host's table; the lifecycle part (running, frames, time) comes
// from the frame calls. A NULL entry turns off its capability.
class EmbedGameBackend final : public gtasamf::mods::LifecycleBackend {
public:
    bool available(gtasamf::mods::Capability c) const override
    {
        using gtasamf::mods::Capability;
        const gtasamf_embed_game& g = g_game;
        switch (c) {
        case Capability::Player: return g.player_position && g.player_status && g.player_vehicle_model;
        case Capability::ScriptVars: return g.script_global != nullptr;
        case Capability::Stats: return g.stat_get != nullptr;
        case Capability::Gangs: return g.zone_count && g.zone_info;
        case Capability::Collectibles: return g.collectible_count && g.collectible_get;
        case Capability::Blips: return g.blip_add && g.blip_move && g.blip_always_visible && g.blip_remove;
        case Capability::Notify: return g.help_message != nullptr;
        }
        return false;
    }
    std::optional<gtasamf::mods::Vec3> player_position() const override
    {
        float p[3];
        if (!g_game.player_position || !g_game.player_position(p)) return std::nullopt;
        return gtasamf::mods::Vec3{p[0], p[1], p[2]};
    }
    std::optional<gtasamf::mods::PlayerStatus> player_status() const override
    {
        gtasamf::mods::PlayerStatus s;
        if (!g_game.player_status || !g_game.player_status(&s.health, &s.armour, &s.money, &s.wanted)) return std::nullopt;
        return s;
    }
    std::optional<std::int32_t> player_vehicle_model() const override
    {
        if (!g_game.player_vehicle_model || !player_position()) return std::nullopt;
        return g_game.player_vehicle_model();
    }
    std::optional<std::int32_t> script_global(std::int32_t index) const override
    {
        gtasamf_i32 v = 0;
        if (!g_game.script_global || !g_game.script_global(index, &v)) return std::nullopt;
        return v;
    }
    std::optional<float> stat(std::int32_t id) const override
    {
        float v = 0;
        if (!g_game.stat_get || !g_game.stat_get(id, &v)) return std::nullopt;
        return v;
    }
    std::int32_t zone_count() const override { return g_game.zone_count ? g_game.zone_count() : 0; }
    std::optional<gtasamf::mods::ZoneInfo> zone(std::int32_t i) const override
    {
        float c[2];
        gtasamf::mods::ZoneInfo z;
        if (!g_game.zone_info || !g_game.zone_info(i, c, z.densities.data(), &z.owner)) return std::nullopt;
        z.centre_x = c[0];
        z.centre_y = c[1];
        return z;
    }
    void apply_gang_policy(const gtasamf::mods::GangPolicy&) override {} // the game asks (gang_policy)
    std::int32_t collectible_count(gtasamf::mods::CollectibleKind k) const override
    {
        return g_game.collectible_count ? g_game.collectible_count(static_cast<gtasamf_i32>(k)) : 0;
    }
    std::optional<gtasamf::mods::Collectible> collectible(gtasamf::mods::CollectibleKind k, std::int32_t i) const override
    {
        float p[3];
        gtasamf_i32 done = 0;
        if (!g_game.collectible_get || !g_game.collectible_get(static_cast<gtasamf_i32>(k), i, p, &done)) return std::nullopt;
        return gtasamf::mods::Collectible{{p[0], p[1], p[2]}, done != 0};
    }
    std::optional<std::int32_t> blip_add(const gtasamf::mods::Vec3& at, std::int32_t icon, std::uint32_t rgba) override
    {
        const float p[3] = {at.x, at.y, at.z};
        if (!g_game.blip_add) return std::nullopt;
        gtasamf_i32 b = g_game.blip_add(p, icon, rgba);
        if (b < 0) return std::nullopt;
        return b;
    }
    void blip_move(std::int32_t b, const gtasamf::mods::Vec3& at) override
    {
        const float p[3] = {at.x, at.y, at.z};
        if (g_game.blip_move) g_game.blip_move(b, p);
    }
    void blip_always_visible(std::int32_t b, bool on) override
    {
        if (g_game.blip_always_visible) g_game.blip_always_visible(b, on ? 1 : 0);
    }
    void blip_remove(std::int32_t b) override
    {
        if (g_game.blip_remove) g_game.blip_remove(b);
    }
    void help_message(std::string_view utf8) override
    {
        if (!g_game.help_message) return;
        std::string s(utf8);
        g_game.help_message(s.c_str());
    }
};

EmbedGameBackend g_embed_backend;

} // namespace

extern "C" void gtasamf_ui_embed_set_game(const gtasamf_embed_game* game)
{
    std::memset(&g_game, 0, sizeof g_game);
    g_have_game = game && game->struct_size >= sizeof(gtasamf_u32);
    // a host built with an older header passes a smaller table: its missing members stay NULL
    if (g_have_game) std::memcpy(&g_game, game, game->struct_size < sizeof g_game ? game->struct_size : sizeof g_game);
}

namespace gtasamf::ui {

mods::GameBackend* embed_game_backend() { return g_have_game ? &g_embed_backend : nullptr; }

} // namespace gtasamf::ui

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_gang_policy(gtasamf_i32 what, gtasamf_i32 gang)
{
    gtasamf::mods::ModManager* m = gtasamf::mods::session::manager();
    const gtasamf::mods::GangPolicy p = m ? m->policy() : gtasamf::mods::GangPolicy::game_default();
    switch (what) {
    case 0: return gang >= 0 && gang < gtasamf::mods::kGangCount && p.fightable[static_cast<std::size_t>(gang)] ? 1 : 0;
    case 1: return p.defensive_wars_anywhere ? 1 : 0;
    case 2: return p.zone_colour_mode;
    default: return 0;
    }
}

extern "C" void GTASAMF_CDECL gtasamf_embed_after_hud_draw(gtasamf_i32 screen_w, gtasamf_i32 screen_h)
{
    if (g_ui && g_ui->available()) g_ui->after_hud_draw(screen_w, screen_h);
}
