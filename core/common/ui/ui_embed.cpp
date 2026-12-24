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
