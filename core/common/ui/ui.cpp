#include "common/ui/ui.h"

#include <algorithm>
#include <cstdio>
#include <exception>

#include "imgui.h"
#include "imgui_internal.h"

namespace gtasamf::ui {

namespace {

ModsWindowDraw g_mods_window = nullptr;
ModsWindowDraw g_debug_window = nullptr;
OverlayDraw g_overlay = nullptr;

// The Mods window: the mods session's, or a note that there are no mods in this session.
void draw_mods_window(const UiInfo& info, const std::string& label, UiRect area)
{
    if (g_mods_window) return g_mods_window(info, label, area);
    ImGui::SetNextWindowPos(ImVec2(area.x + 320, area.y + 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(620, 120), ImGuiCond_FirstUseEver);
    if (ImGui::Begin(kModsWindowTitle)) ImGui::TextWrapped("Mods are unavailable in this session.");
    ImGui::End();
}

// The debug menu: the mods session's, or the same note.
void draw_debug_window(const UiInfo& info, const std::string& label, UiRect area)
{
    if (g_debug_window) return g_debug_window(info, label, area);
    ImGui::SetNextWindowPos(ImVec2(area.x + 340, area.y + 60), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(620, 120), ImGuiCond_FirstUseEver);
    if (ImGui::Begin(kDebugWindowTitle)) ImGui::TextWrapped("Mods are unavailable in this session.");
    ImGui::End();
}

} // namespace

void set_mods_window(ModsWindowDraw draw) { g_mods_window = draw; }
void set_debug_window(ModsWindowDraw draw) { g_debug_window = draw; }
void set_overlay(OverlayDraw draw) { g_overlay = draw; }

std::string notice_label(const UiInfo& info)
{
    return info.version.empty() ? info.revision : info.version;
}

std::string notice_text(const std::string& label)
{
    return "gtasamf " + label + " - F10 or click to open"; // ASCII: ImGui's built-in font has no dash
}

UiRect notice_keep_out(const UiRect& area)
{
    return {area.x, area.y + area.h - 0.12f * area.h, 0.30f * area.w, 0.12f * area.h};
}

UiRect notice_keep_out(int screen_w, int screen_h)
{
    return notice_keep_out(UiRect{0, 0, static_cast<float>(screen_w), static_cast<float>(screen_h)});
}

namespace {
float notice_pad(float text_h) { return 0.25f * text_h; }
} // namespace

UiRect notice_rect(float text_w, float text_h, const UiRect& area)
{
    const UiRect keep = notice_keep_out(area);
    const float m = 0.015f * area.h;
    const float pad = notice_pad(text_h);
    UiRect r;
    r.w = std::min(text_w + 2 * pad, keep.w - m);
    r.h = std::min(text_h + 2 * pad, keep.h - m);
    r.x = area.x + m;
    r.y = area.y + area.h - m - r.h;
    return r;
}

UiRect notice_rect(float text_w, float text_h, int screen_w, int screen_h)
{
    return notice_rect(text_w, text_h, UiRect{0, 0, static_cast<float>(screen_w), static_cast<float>(screen_h)});
}

int default_guard(void (*fn)(void*), void* arg, unsigned long* code)
{
    try {
        fn(arg);
        return 0;
    } catch (...) {
        if (code) *code = 0;
        return 1;
    }
}

Ui::Ui() = default;
Ui::~Ui() { shutdown(); }

void Ui::log(LogLevel level, const char* event, const std::string& message)
{
    if (log_) log_(level, event, message);
}

bool Ui::init(const UiRwApi& rw, const PadLayout& pads, const UiInfo& info, Log log, Clock clock,
              UiGuard guard)
{
    log_ = std::move(log);
    clock_ = std::move(clock);
    guard_ = guard ? guard : &default_guard;
    pads_ = pads;
    info_ = info;
    label_ = notice_label(info);
    if (!renderer_.init(rw)) {
        this->log(LogLevel::Warn, "UI", "state=unavailable reason=" + renderer_.reason());
        return false;
    }

    ImGuiContext* previous = ImGui::GetCurrentContext();
    ImGuiContext* ctx = ImGui::CreateContext();
    ctx_ = ctx;
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr; // nothing written next to the game (FR: no files)
    io.LogFilename = nullptr;
    io.BackendRendererName = "gtasamf-rw-im2d";
    io.BackendPlatformName = "gtasamf-cpad";
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
    io.ConfigErrorRecovery = true;
    io.ConfigErrorRecoveryEnableAssert = false;
    io.ConfigErrorRecoveryEnableDebugLog = false;
    io.ConfigErrorRecoveryEnableTooltip = false;
    // recovered errors (a panel left a Begin open) are reported as UI_PANEL_FAULT, not asserted
    ctx->ErrorCallback = [](ImGuiContext*, void*, const char*) {};
    ImGui::StyleColorsDark();
    if (previous) ImGui::SetCurrentContext(previous);

    register_panel("core/mods", kModsWindowTitle, [this] { draw_mods_window(info_, label_, menu_area()); });
    register_panel("core/debug", kDebugWindowTitle, [this] { draw_debug_window(info_, label_, menu_area()); }, false);

    available_ = true;
    last_us_ = clock_ ? clock_() : 0;
    this->log(LogLevel::Info, "UI", "state=available renderer=rw-im2d label=\"" + label_ + "\"");
    return true;
}

void Ui::shutdown(bool release_rw)
{
    if (!ctx_) return;
    if (!stats_logged_ && stats_.menu_frames > 0) {
        stats_logged_ = true;
        char buf[200];
        std::snprintf(buf, sizeof buf,
                      "menu_frames=%llu notice_frames=%llu ui_frames=%llu avg_us=%llu max_us=%llu",
                      static_cast<unsigned long long>(stats_.menu_frames),
                      static_cast<unsigned long long>(stats_.notice_frames),
                      static_cast<unsigned long long>(stats_.ui_frames),
                      static_cast<unsigned long long>(stats_.total_us / stats_.menu_frames),
                      static_cast<unsigned long long>(stats_.max_us));
        log(LogLevel::Info, "UI_STATS", buf);
    }
    renderer_.shutdown(release_rw);
    ImGuiContext* ctx = static_cast<ImGuiContext*>(ctx_);
    ImGuiContext* previous = ImGui::GetCurrentContext();
    ImGui::DestroyContext(ctx);
    if (previous && previous != ctx) ImGui::SetCurrentContext(previous);
    ctx_ = nullptr;
    available_ = false;
    open_ = false;
    panels_.clear();
}

UiRect Ui::menu_area() const
{
    const float sw = static_cast<float>(screen_w_), sh = static_cast<float>(screen_h_);
    if (area_.w <= 0 || area_.h <= 0) return {0, 0, sw, sh};
    const float x = std::clamp(area_.x, 0.0f, sw - 1), y = std::clamp(area_.y, 0.0f, sh - 1);
    return {x, y, std::min(area_.w, sw - x), std::min(area_.h, sh - y)};
}

void Ui::set_open(bool open, const char* by)
{
    if (open == open_) return;
    open_ = open;
    log(LogLevel::Info, open ? "UI_OPEN" : "UI_CLOSE", std::string("by=") + by);
}

bool Ui::after_update_pads(const void* new_kb, const void* old_kb, const void* new_mouse,
                           const void* old_mouse, int screen_w, int screen_h)
{
    if (!available_) return false;
    ++frame_no_;
    screen_w_ = std::max(screen_w, 1);
    screen_h_ = std::max(screen_h, 1);
    frame_ = input_.read(new_kb, old_kb, new_mouse, old_mouse, pads_, screen_w_, screen_h_);
    {   // the game's cursor can't leave its menu's area: neither does the UI's
        const UiRect a = menu_area();
        frame_.cursor_x = std::clamp(frame_.cursor_x, a.x, a.x + a.w - 1);
        frame_.cursor_y = std::clamp(frame_.cursor_y, a.y, a.y + a.h - 1);
    }
    have_frame_ = true;

    // the game drew its menu on the last frame: it is on screen now
    const bool menu_up = menu_seen_ && menu_frame_no_ + 1 >= frame_no_;
    bool toggled = false;
    if (!menu_up) {
        if (open_) set_open(false, "menu-closed");
        return false;
    }
    if (frame_.f10_pressed) {
        set_open(!open_, "key");
        toggled = true;
    } else if (!open_ && frame_.left_clicked && notice_.w > 0 &&
               notice_.contains(frame_.cursor_x, frame_.cursor_y)) {
        set_open(true, "click");
        toggled = true;
    }
    if (open_) {
        ImGui::SetCurrentContext(static_cast<ImGuiContext*>(ctx_));
        UiInput::feed(ImGui::GetIO(), frame_);
    }
    return open_ || toggled;
}

namespace {

struct PanelCall {
    const std::function<void()>* draw;
    std::string what;
};

void call_panel(void* arg)
{
    auto* c = static_cast<PanelCall*>(arg);
    try {
        (*c->draw)();
    } catch (const std::exception&) {
        c->what = "exception";
        throw;
    }
}

} // namespace

void Ui::draw_window_list()
{
    const UiRect a = menu_area();
    ImGui::SetNextWindowPos(ImVec2(a.x + 20, a.y + 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(280, 0), ImGuiCond_FirstUseEver);
    bool keep = true;
    if (ImGui::Begin("gtasamf", &keep, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("gtasamf %s", label_.c_str());
        if (!info_.build.empty()) ImGui::TextDisabled("%s", info_.build.c_str());
        ImGui::Separator();
        for (Panel& p : panels_) {
            ImGui::PushID(p.id);
            if (!p.enabled) ImGui::BeginDisabled();
            ImGui::Checkbox(p.title.c_str(), &p.shown);
            if (!p.enabled) {
                ImGui::SameLine();
                ImGui::TextDisabled("(disabled: failed)");
                ImGui::EndDisabled();
            }
            ImGui::PopID();
        }
        ImGui::Separator();
        ImGui::TextDisabled("F10 to close");
    }
    ImGui::End();
    if (!keep) set_open(false, "window");
}

void Ui::draw_panels()
{
    // A panel may be (un)registered from inside a draw: walk by id.
    std::vector<int> ids;
    for (const Panel& p : panels_) ids.push_back(p.id);
    for (int id : ids) {
        auto it = std::find_if(panels_.begin(), panels_.end(), [&](const Panel& p) { return p.id == id; });
        if (it == panels_.end() || !it->enabled || !it->shown) continue;
        const Draw draw = it->draw; // a copy: the panel may unregister itself
        ImGuiErrorRecoveryState state;
        ImGui::ErrorRecoveryStoreState(&state);
        PanelCall call{&draw, {}};
        unsigned long code = 0;
        const int r = guard_(&call_panel, &call, &code);
        if (r == 0) continue;
        ImGui::ErrorRecoveryTryToRecoverState(&state);
        it = std::find_if(panels_.begin(), panels_.end(), [&](const Panel& p) { return p.id == id; });
        if (it == panels_.end()) continue;
        it->enabled = false;
        std::string fault = "exception";
        if (r == 2) {
            char buf[32];
            std::snprintf(buf, sizeof buf, "seh 0x%08lx", code);
            fault = buf;
        }
        log(LogLevel::Error, "UI_PANEL_FAULT",
            "panel=\"" + it->title + "\" owner=" + it->owner + " fault=" + fault + " action=disabled");
    }
}

void Ui::after_draw_menu(bool menu_active, std::uint32_t game_state)
{
    (void)game_state; // logged by the platform; both menus behave the same
    if (!available_ || !menu_active) return;
    menu_seen_ = true;
    menu_frame_no_ = frame_no_;
    ++stats_.menu_frames;
    const std::uint64_t t0 = clock_ ? clock_() : 0;
    begin_frame(t0);
    ImGui::GetIO().MouseDrawCursor = open_; // on top of the windows, where the game's cursor is

    // the notice, bottom-left, shortened to fit its box
    std::string text = notice_text(label_);
    ImVec2 size = ImGui::CalcTextSize(text.c_str());
    const UiRect area = menu_area();
    UiRect box = notice_rect(size.x, size.y, area);
    const float pad = notice_pad(size.y);
    if (size.x > box.w - 2 * pad) { // the hint goes first, then the label is shortened
        text = "gtasamf " + label_;
        size = ImGui::CalcTextSize(text.c_str());
    }
    if (size.x > box.w - 2 * pad) {
        std::string l = label_;
        while (!l.empty()) {
            l.pop_back();
            text = "gtasamf " + l + "...";
            size = ImGui::CalcTextSize(text.c_str());
            if (size.x <= box.w - 2 * pad) break;
        }
        if (size.x > box.w - 2 * pad) {
            text = "gtasamf";
            size = ImGui::CalcTextSize(text.c_str());
        }
    }
    notice_ = box;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    dl->PushClipRect(ImVec2(box.x, box.y), ImVec2(box.x + box.w, box.y + box.h));
    dl->AddRectFilled(ImVec2(box.x, box.y), ImVec2(box.x + box.w, box.y + box.h),
                      IM_COL32(0, 0, 0, 150), pad);
    dl->AddText(ImVec2(box.x + pad, box.y + (box.h - size.y) / 2), IM_COL32(230, 230, 230, 255),
                text.c_str());
    dl->PopClipRect();

    if (open_) {
        ++stats_.ui_frames;
        draw_window_list();
        draw_panels();
    }
    draw_overlay(true);
    end_frame(t0);
    if (available_) ++stats_.notice_frames;
}

void Ui::begin_frame(std::uint64_t t0)
{
    ImGui::SetCurrentContext(static_cast<ImGuiContext*>(ctx_));
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(static_cast<float>(screen_w_), static_cast<float>(screen_h_));
    float dt = t0 > last_us_ ? static_cast<float>(t0 - last_us_) / 1e6f : 0.0f;
    if (dt <= 0.0f || dt > 0.25f) dt = 1.0f / 60;
    io.DeltaTime = dt;
    last_us_ = t0;
    io.MouseDrawCursor = false;
    ImGui::GetStyle().FontScaleMain = std::max(1.0f, static_cast<float>(screen_h_) / 1080.0f);
    ImGui::NewFrame();
}

void Ui::end_frame(std::uint64_t t0)
{
    ImGui::Render();
    renderer_.render(ImGui::GetDrawData());
    if (!renderer_.available()) {
        available_ = false;
        set_open(false, "window");
        log(LogLevel::Warn, "UI", "state=unavailable reason=" + renderer_.reason());
    }
    const std::uint64_t t1 = clock_ ? clock_() : t0;
    const std::uint64_t us = t1 > t0 ? t1 - t0 : 0;
    stats_.total_us += us;
    stats_.max_us = std::max(stats_.max_us, us);
}

namespace {
struct OverlayCall {
    UiRect screen;
    bool in_menu;
};
void call_overlay(void* p)
{
    auto* c = static_cast<OverlayCall*>(p);
    if (g_overlay) g_overlay(c->screen, c->in_menu);
}
} // namespace

// The mods' notifications, on top; a fault disables the overlay for the session (logged once).
void Ui::draw_overlay(bool in_menu)
{
    if (!g_overlay || overlay_faulted_) return;
    ImGuiErrorRecoveryState state;
    ImGui::ErrorRecoveryStoreState(&state);
    OverlayCall call{{0, 0, static_cast<float>(screen_w_), static_cast<float>(screen_h_)}, in_menu};
    unsigned long code = 0;
    const int r = guard_(&call_overlay, &call, &code);
    if (r == 0) return;
    ImGui::ErrorRecoveryTryToRecoverState(&state);
    overlay_faulted_ = true;
    char buf[32];
    std::snprintf(buf, sizeof buf, "seh 0x%08lx", code);
    log(LogLevel::Error, "UI_PANEL_FAULT",
        std::string("panel=\"notifications\" owner=core/mods fault=") + (r == 2 ? buf : "exception") +
            " action=disabled");
}

void Ui::after_hud_draw(int screen_w, int screen_h)
{
    if (!available_ || !g_overlay || overlay_faulted_) return;
    if (menu_seen_ && menu_frame_no_ == frame_no_) return; // the menu's frame drew it already
    if (screen_w > 0 && screen_h > 0) {
        screen_w_ = screen_w;
        screen_h_ = screen_h;
    }
    const std::uint64_t t0 = clock_ ? clock_() : 0;
    begin_frame(t0);
    draw_overlay(false);
    end_frame(t0);
}

int Ui::register_panel(const std::string& owner, const std::string& title, Draw draw, bool shown)
{
    Panel p;
    p.id = next_panel_++;
    p.owner = owner;
    p.title = title;
    p.draw = std::move(draw);
    p.shown = shown;
    panels_.push_back(std::move(p));
    return panels_.back().id;
}

void Ui::unregister_panel(int id)
{
    panels_.erase(std::remove_if(panels_.begin(), panels_.end(), [&](const Panel& p) { return p.id == id; }),
                  panels_.end());
}

} // namespace gtasamf::ui
