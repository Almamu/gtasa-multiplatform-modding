// The framework's UI (specs/005-pause-menu-ui): the notice in the game's menu (pause or start-up),
// the Dear ImGui UI it opens, and the panel registry other parts of the framework (and later mods)
// draw into. Platform-neutral: the game reaches it through two calls per frame, made right after
// CPad::UpdatePads and right after drawMenu (retail: after-hooks; sa_modern: embed.h), and it draws
// through UiRenderer (RenderWare Im2D). Called on the game's main thread only.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "common/log_format.h"
#include "common/ui/ui_input.h"
#include "common/ui/ui_renderer.h"

namespace gtasamf::ui {


// What the notice and the UI show about this session.
struct UiInfo {
    std::string version;  // GTASAMF_CORE_VERSION ("" when not set)
    std::string revision; // GTASAMF_CORE_REVISION (short commit, "-dirty", or "unknown")
    std::string build;    // the detected game build, as the session log names it
};

// research R8: the version, or the commit when no version is set.
std::string notice_label(const UiInfo& info);
// "gtasamf <label> - F10 or click to open"
std::string notice_text(const std::string& label);

struct UiRect {
    float x, y, w, h;
    bool contains(float px, float py) const { return px >= x && px < x + w && py >= y && py < y + h; }
};
// The notice's box for a text of text_w × text_h pixels (data-model "position", "keep-out"): a
// margin of 1.5% of the screen height from the left and bottom edges; inside the left 30% of the
// width and the bottom 12% of the height.
UiRect notice_rect(float text_w, float text_h, int screen_w, int screen_h);
UiRect notice_keep_out(int screen_w, int screen_h);
// The same inside the area the game draws its menu in (sa_modern's widescreen setting draws it as a
// 4:3 box in the middle of a wider screen): the margin is 1.5% of the area's height.
UiRect notice_rect(float text_w, float text_h, const UiRect& area);
UiRect notice_keep_out(const UiRect& area);

// Runs fn(arg) guarded: 0 ran, 1 threw (C++), 2 faulted (SEH, where the platform catches it). The
// default guard catches C++ exceptions only; the Windows backends add SEH (as 004's dispatcher).
using UiGuard = int (*)(void (*fn)(void*), void* arg, unsigned long* code);
int default_guard(void (*fn)(void*), void* arg, unsigned long* code);

struct UiStats {
    std::uint64_t menu_frames = 0;   // frames the game drew its menu
    std::uint64_t notice_frames = 0; // frames the notice was drawn (SC-001: = menu_frames)
    std::uint64_t ui_frames = 0;     // frames the UI was open
    std::uint64_t total_us = 0, max_us = 0;
};

class Ui {
public:
    using Log = std::function<void(LogLevel, const char* event, const std::string& message)>;
    using Clock = std::function<std::uint64_t()>; // microseconds, monotonic
    using Draw = std::function<void()>;

    Ui();
    ~Ui();
    Ui(const Ui&) = delete;
    Ui& operator=(const Ui&) = delete;

    // Creates the ImGui context and checks the renderer. Logs `UI state=available …` or
    // `state=unavailable reason=…`; false when unavailable (every later call is then a no-op).
    bool init(const UiRwApi& rw, const PadLayout& pads, const UiInfo& info, Log log, Clock clock,
              UiGuard guard = &default_guard);
    // Logs UI_STATS (if the menu was ever drawn), destroys the rasters (or, with release_rw false,
    // forgets them: RenderWare is already gone at process exit) and the ImGui context.
    void shutdown(bool release_rw = true);

    // Right after CPad::UpdatePads: reads this frame's input, opens or closes the UI (F10, a click on
    // the notice, the menu gone). True when the game must not see this frame's input: the caller
    // swallows it (UiInput::swallow).
    bool after_update_pads(const void* new_kb, const void* old_kb, const void* new_mouse,
                           const void* old_mouse, int screen_w, int screen_h);
    // Right after drawMenu, inside the camera update: draws the notice (and the UI when open) when
    // the game drew its menu.
    void after_draw_menu(bool menu_active, std::uint32_t game_state);
    // 006: right after CHud::Draw, each frame in play (retail: an after-hook; sa_modern:
    // gtasamf_embed_after_hud_draw): draws the overlay (the mods' notifications) when the menu
    // didn't draw this frame. A no-op without an overlay.
    void after_hud_draw(int screen_w, int screen_h);

    // research R7: other parts of the framework (and later mods) add windows. draw() calls ImGui
    // itself (Begin/End). A panel that throws or faults is disabled and logged once.
    int register_panel(const std::string& owner, const std::string& title, Draw draw, bool shown = true);
    void unregister_panel(int id);
    // The game's own cursor (screen pixels) for the next after_update_pads; without it the UI follows
    // the mouse's movement from the centre. Either way, while open the UI draws its cursor there, on top
    // of its windows: the game draws its own with the menu, before the UI, so the windows cover it.
    void set_menu_cursor(float x, float y) { input_.set_cursor(x, y); }
    // Where the game draws its menu, in screen pixels, for the next frames (sa_modern's widescreen setting:
    // a 4:3 box in the middle; the game's cursor can't leave it). The notice, the windows' first places and
    // the cursor stay inside it. Without it (or w/h <= 0), the whole screen.
    void set_menu_area(float x, float y, float w, float h) { area_ = {x, y, w, h}; }
    UiRect menu_area() const;

    bool available() const { return available_; }
    bool open() const { return open_; }
    const UiStats& stats() const { return stats_; }
    const UiInfo& info() const { return info_; }
    UiRect last_notice() const { return notice_; }

private:
    struct Panel {
        int id;
        std::string owner, title;
        Draw draw;
        bool enabled = true; // false once its draw failed
        bool shown = true;   // the window list's checkbox
    };
    void set_open(bool open, const char* by);
    void draw_panels();
    void draw_window_list();
    void draw_overlay(bool in_menu);
    void begin_frame(std::uint64_t t0);
    void end_frame(std::uint64_t t0);
    bool overlay_faulted_ = false;
    void log(LogLevel level, const char* event, const std::string& message);

    bool available_ = false;
    bool open_ = false;
    void* ctx_ = nullptr; // ImGuiContext*
    UiRenderer renderer_;
    UiInput input_;
    PadLayout pads_{};
    UiInfo info_;
    Log log_;
    Clock clock_;
    UiGuard guard_ = &default_guard;
    UiInputFrame frame_;
    bool have_frame_ = false;
    int screen_w_ = 640, screen_h_ = 480;
    std::uint64_t frame_no_ = 0, menu_frame_no_ = 0;
    bool menu_seen_ = false;
    std::uint64_t last_us_ = 0;
    UiRect notice_{0, 0, 0, 0};
    UiRect area_{0, 0, 0, 0};
    std::vector<Panel> panels_;
    int next_panel_ = 1;
    UiStats stats_;
    std::string label_;
    bool stats_logged_ = false;
};

// 006: the Mods window (core/common/ui/ui_mods_window.cpp). The UI registers it as its first panel
// (owner core/mods); what it draws is set by the mods session when it starts, so the UI itself never
// depends on the mods code. Until then, or without mods, the window says they're unavailable.
inline constexpr const char* kModsWindowTitle = "Mods";
using ModsWindowDraw = void (*)(const UiInfo& info, const std::string& label, UiRect area);
void set_mods_window(ModsWindowDraw draw);
// 006: the debug menu (core/common/ui/ui_debug_menu.cpp, US5): a panel of its own (owner core/debug),
// hidden until ticked in the window list, set by the mods session the same way.
inline constexpr const char* kDebugWindowTitle = "Debug";
void set_debug_window(ModsWindowDraw draw);

// 006: drawn on top of everything, in menus (in_menu) and in play (Ui::after_hud_draw): the mods'
// notifications. Set by the mods session; nullptr draws nothing.
using OverlayDraw = void (*)(UiRect screen, bool in_menu);
void set_overlay(OverlayDraw draw);

} // namespace gtasamf::ui
