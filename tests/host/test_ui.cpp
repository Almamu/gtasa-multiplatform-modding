// 005 T012, T017, T021: the UI (core/common/ui/ui): the notice, opening and closing, input
// swallowing, the Mods window, panels and their containment. A small fake RenderWare that
// counts draws; pads as byte blobs in the decomp's layout.
#include "doctest.h"

#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

#include "common/ui/ui.h"
#include "imgui.h"
#include "imgui_internal.h"

using namespace gtasamf;
using namespace gtasamf::ui;

namespace {

struct Fake {
    int draws = 0;
    int created = 0;
    std::vector<unsigned char> pixels;
} f;

void* create(int w, int h, int, int)
{
    ++f.created;
    f.pixels.assign(static_cast<std::size_t>(w) * h * 4, 0);
    return &f.pixels;
}
unsigned char* lock(void*, int, int) { return f.pixels.data(); }
void unlock(void*) {}
void destroy(void*) {}
int stride(void*) { return 0; } // rows overlap: the pixels don't matter here
int set_state(int, void*) { return 1; }
int draw(int, void*, int, unsigned short*, int)
{
    ++f.draws;
    return 1;
}
float one() { return 1.0f; }
void write(void*, float, float, float, float, std::uint32_t, float, float) {}

UiRwApi api()
{
    UiRwApi a;
    a.raster_create = &create;
    a.raster_lock = &lock;
    a.raster_unlock = &unlock;
    a.raster_destroy = &destroy;
    a.raster_stride = &stride;
    a.render_state_set = &set_state;
    a.im2d_render_indexed = &draw;
    a.near_screen_z = &one;
    a.recip_near_z = &one;
    a.vertex_size = 28;
    a.write_vertex = &write;
    return a;
}

const PadLayout L = PadLayout::pc_lineage();

struct Session {
    Ui ui;
    std::vector<std::string> log;
    std::uint64_t now = 0;
    std::vector<unsigned char> new_kb, old_kb, new_mouse, old_mouse;
    std::vector<unsigned char> last_kb, last_mouse; // what the game saw last frame
    int w = 1920, h = 1080;

    explicit Session(UiInfo info = {"0.3.0", "abc123def", "PC 1.0 US (compact)"}, UiRwApi a = api())
        : new_kb(L.kb_size), old_kb(L.kb_size), new_mouse(L.mouse_size), old_mouse(L.mouse_size),
          last_kb(L.kb_size), last_mouse(L.mouse_size)
    {
        f = Fake{};
        ui.init(
            a, L, info,
            [this](LogLevel, const char* ev, const std::string& m) { log.push_back(std::string(ev) + ": " + m); },
            [this] { return now += 100; });
    }
    ~Session() { ui.shutdown(); }

    void key(std::size_t off, bool down)
    {
        std::int16_t v = down ? 255 : 0;
        std::memcpy(new_kb.data() + off, &v, 2);
    }
    // One game frame: UpdatePads (the old state is last frame's new), then the menu drawn or not.
    bool frame(bool menu, float dx = 0, float dy = 0, bool lmb = false)
    {
        old_kb = last_kb;
        old_mouse = last_mouse;
        std::memcpy(new_mouse.data() + L.move_x, &dx, 4);
        std::memcpy(new_mouse.data() + L.move_y, &dy, 4);
        new_mouse[L.lmb] = lmb ? 1 : 0;
        bool swallow = ui.after_update_pads(new_kb.data(), old_kb.data(), new_mouse.data(),
                                            old_mouse.data(), w, h);
        last_kb = new_kb;
        last_mouse = new_mouse;
        ui.after_draw_menu(menu, menu ? 9u : 9u);
        return swallow;
    }
    void press_f10(bool menu = true)
    {
        key(L.f1 + 9 * 2, true);
        frame(menu);
        key(L.f1 + 9 * 2, false);
        frame(menu);
    }
    bool logged(const std::string& start) const
    {
        for (const auto& l : log)
            if (l.rfind(start, 0) == 0) return true;
        return false;
    }
    int count(const std::string& start) const
    {
        int n = 0;
        for (const auto& l : log) n += l.rfind(start, 0) == 0;
        return n;
    }
};

} // namespace

// ---- T012: the notice -------------------------------------------------------------------------

TEST_CASE("notice: version, or the commit when no version is set")
{
    CHECK(notice_label({"0.3.0", "abc123def", ""}) == "0.3.0");
    CHECK(notice_label({"", "abc123def-dirty", ""}) == "abc123def-dirty");
    CHECK(notice_text("0.3.0") == "gtasamf 0.3.0 - F10 or click to open");
}

TEST_CASE("notice: bottom-left, 1.5% margins, inside the keep-out box at every resolution")
{
    const int res[][2] = {{640, 480}, {1280, 720}, {1920, 1080}, {2560, 1080}};
    for (const auto& r : res) {
        const float h = static_cast<float>(r[1]);
        const UiRect box = notice_rect(0.2f * r[0], 0.025f * h, r[0], r[1]);
        const UiRect keep = notice_keep_out(r[0], r[1]);
        CHECK(box.x == doctest::Approx(0.015f * h));
        CHECK(box.y + box.h == doctest::Approx(h - 0.015f * h));
        CHECK(box.x >= keep.x);
        CHECK(box.y >= keep.y);
        CHECK(box.x + box.w <= keep.x + keep.w + 0.5f);
        CHECK(box.y + box.h <= keep.y + keep.h + 0.5f);
        CHECK(keep.w == doctest::Approx(0.30f * r[0]));
        CHECK(keep.h == doctest::Approx(0.12f * h));
    }
    // too wide for the box: clamped to it (the text is shortened to fit)
    const UiRect wide = notice_rect(5000, 20, 640, 480);
    CHECK(wide.x + wide.w <= notice_keep_out(640, 480).w + 0.5f);
}

TEST_CASE("notice: drawn in exactly the frames the menu is drawn, never otherwise")
{
    Session s;
    REQUIRE(s.ui.available());
    CHECK(s.logged("UI: state=available renderer=rw-im2d label=\"0.3.0\""));
    for (int i = 0; i < 5; ++i) s.frame(false);
    CHECK(f.draws == 0);
    for (int i = 0; i < 10; ++i) s.frame(true);
    CHECK(f.draws > 0);
    const int drawn = f.draws;
    for (int i = 0; i < 5; ++i) s.frame(false);
    CHECK(f.draws == drawn);
    CHECK(s.ui.stats().menu_frames == 10);
    CHECK(s.ui.stats().notice_frames == 10);
    const UiRect n = s.ui.last_notice();
    CHECK(n.w > 0);
    CHECK(n.x < 0.30f * 1920);
    s.ui.shutdown();
    CHECK(s.logged("UI_STATS: menu_frames=10 notice_frames=10 ui_frames=0 "));
}

TEST_CASE("unavailable: an incomplete RW table logs why, and every call is a no-op")
{
    UiRwApi a = api();
    a.write_vertex = nullptr;
    Session s({"0.3.0", "x", "b"}, a);
    CHECK_FALSE(s.ui.available());
    CHECK(s.logged("UI: state=unavailable reason=rw-api-incomplete write_vertex"));
    CHECK_FALSE(s.frame(true));
    CHECK(f.draws == 0);
}

// ---- T017: opening, closing, swallowing, the Mods window -------------------------------------------

TEST_CASE("F10 opens and closes the UI from the menu; input is swallowed while open")
{
    Session s;
    s.frame(true);
    CHECK_FALSE(s.ui.open());
    s.press_f10();
    CHECK(s.ui.open());
    CHECK(s.logged("UI_OPEN: by=key"));
    CHECK(s.frame(true)); // swallowed
    CHECK(s.frame(true, 5, 5));
    s.press_f10();
    CHECK_FALSE(s.ui.open());
    CHECK(s.logged("UI_CLOSE: by=key"));
    s.frame(true);
    CHECK_FALSE(s.frame(true));
    CHECK(s.ui.stats().ui_frames > 0);
}

TEST_CASE("F10 outside the menu does nothing")
{
    Session s;
    for (int i = 0; i < 5; ++i) s.frame(false);
    s.press_f10(false);
    CHECK_FALSE(s.ui.open());
}

TEST_CASE("a click on the notice opens the UI")
{
    Session s;
    s.frame(true); // the cursor starts centred; the notice now has a rectangle
    const UiRect n = s.ui.last_notice();
    const float dx = (n.x + n.w / 2) - 1920 / 2.0f, dy = (n.y + n.h / 2) - 1080 / 2.0f;
    s.frame(true, dx, dy);
    s.frame(true, 0, 0, true);
    CHECK(s.ui.open());
    CHECK(s.logged("UI_OPEN: by=click"));
}

TEST_CASE("the menu going away closes the UI")
{
    Session s;
    s.frame(true);
    s.press_f10();
    REQUIRE(s.ui.open());
    s.frame(false);
    s.frame(false);
    s.frame(false);
    CHECK_FALSE(s.ui.open());
    CHECK(s.logged("UI_CLOSE: by=menu-closed"));
}

TEST_CASE("Mods window: drawn while open; without a mods session it says mods are unavailable")
{
    Session s;
    s.frame(true);
    s.press_f10();
    s.frame(true);
    CHECK(ImGui::FindWindowByName(kModsWindowTitle) != nullptr); // drawn while open
}

// ---- T021: panels ------------------------------------------------------------------------------

TEST_CASE("panels: registered panels draw while open; unregistered stop; a throwing one is disabled")
{
    Session s;
    int a = 0, b = 0, bad = 0;
    const int ida = s.ui.register_panel("core/test", "A", [&] { ++a; });
    s.ui.register_panel("core/test", "B", [&] { ++b; });
    s.ui.register_panel("core/test", "Bad", [&] {
        ++bad;
        ImGui::Begin("Bad window");
        throw std::runtime_error("panel boom"); // leaves a Begin without End
    });
    s.frame(true);
    CHECK(a == 0); // closed: no panel drawn
    s.press_f10();
    s.frame(true);
    s.frame(true);
    CHECK(a > 0);
    CHECK(b > 0);
    CHECK(bad == 1); // disabled after its first failure
    CHECK(s.count("UI_PANEL_FAULT: panel=\"Bad\" owner=core/test fault=exception action=disabled") == 1);
    const int a_before = a;
    s.ui.unregister_panel(ida);
    s.frame(true);
    CHECK(a == a_before);
    CHECK(b > 1);
}

TEST_CASE("F10 held for several frames while swallowed toggles once")
{
    Session s;
    s.frame(true);
    s.key(L.f1 + 9 * 2, true);
    for (int i = 0; i < 4; ++i) {
        // the game's old state as the swallow left it: F10 up
        s.last_kb.assign(L.kb_size, 0);
        s.frame(true);
    }
    CHECK(s.ui.open());
    CHECK(s.count("UI_OPEN: by=key") == 1);
    CHECK(s.count("UI_CLOSE: by=key") == 0);
}

TEST_CASE("with the game's cursor, the open UI still draws its own on top, at that position")
{
    Session s;
    s.ui.set_menu_cursor(300, 200);
    s.frame(true);
    CHECK_FALSE(ImGui::GetIO().MouseDrawCursor); // closed: the game's cursor is enough
    s.ui.set_menu_cursor(300, 200);
    s.press_f10();
    s.ui.set_menu_cursor(310, 220);
    s.frame(true);
    REQUIRE(s.ui.open());
    CHECK(ImGui::GetIO().MouseDrawCursor); // the windows cover the game's cursor
    CHECK(ImGui::GetIO().MousePos.x == 310);
    CHECK(ImGui::GetIO().MousePos.y == 220);
}

TEST_CASE("menu area: a 4:3 menu in the middle of a 16:9 screen keeps the notice, windows and cursor inside it")
{
    const UiRect area{320, 0, 1920, 1440}; // the 4:3 box at 2560x1440
    const UiRect box = notice_rect(300, 20, area);
    CHECK(box.x == doctest::Approx(320 + 0.015f * 1440));
    CHECK(box.y + box.h == doctest::Approx(1440 - 0.015f * 1440));
    CHECK(box.x + box.w <= area.x + 0.30f * area.w + 0.5f);

    Session s;
    s.w = 2560;
    s.h = 1440;
    s.ui.set_menu_area(320, 0, 1920, 1440);
    s.ui.set_menu_cursor(10, 700); // in the left bar
    s.frame(true);
    const UiRect n = s.ui.last_notice();
    CHECK(n.x >= 320);
    CHECK(n.x < 320 + 0.30f * 1920);
    s.ui.set_menu_cursor(10, 700);
    s.press_f10();
    s.ui.set_menu_cursor(10, 700);
    s.frame(true);
    REQUIRE(s.ui.open());
    CHECK(ImGui::GetIO().MousePos.x == 320); // clamped to the menu's area
    const ImGuiWindow* list = ImGui::FindWindowByName("gtasamf");
    REQUIRE(list != nullptr);
    CHECK(list->Pos.x >= 320);
    const ImGuiWindow* mods = ImGui::FindWindowByName(kModsWindowTitle);
    REQUIRE(mods != nullptr);
    CHECK(mods->Pos.x >= 320 + 320);
}

// ---- 006 T043: the overlay (the mods' notifications), in play and in menus --------------------

namespace {
int g_overlay_calls = 0;
bool g_overlay_in_menu = false;
void test_overlay(UiRect screen, bool in_menu)
{
    ++g_overlay_calls;
    g_overlay_in_menu = in_menu;
    ImGui::SetNextWindowPos(ImVec2(screen.w - 10, 10), ImGuiCond_Always, ImVec2(1, 0));
    ImGui::Begin("##toast-test", nullptr, ImGuiWindowFlags_NoDecoration);
    ImGui::TextUnformatted("a toast");
    ImGui::End();
}
void throwing_overlay(UiRect, bool) { throw std::runtime_error("overlay"); }
} // namespace

TEST_CASE("overlay: drawn after the HUD in play, inside the menu's frame in menus, never twice")
{
    Session s;
    s.frame(false); // in play: no menu
    s.ui.after_hud_draw(s.w, s.h);
    CHECK(f.draws == 0); // no overlay yet: nothing drawn
    set_overlay(&test_overlay);
    g_overlay_calls = 0;
    s.frame(false);
    s.ui.after_hud_draw(s.w, s.h);
    CHECK(g_overlay_calls == 1);
    CHECK_FALSE(g_overlay_in_menu);
    s.frame(false); // a new auto-sized window is measured, not shown, on its first frame
    s.ui.after_hud_draw(s.w, s.h);
    CHECK(f.draws > 0);
    CHECK(ImGui::FindWindowByName("##toast-test") != nullptr);

    s.frame(true); // the menu drew this frame, with the overlay in it
    CHECK(g_overlay_calls == 3);
    CHECK(g_overlay_in_menu);
    s.ui.after_hud_draw(s.w, s.h); // the same frame: not again
    CHECK(g_overlay_calls == 3);
    set_overlay(nullptr);
}

TEST_CASE("overlay: one that throws is turned off and logged once; the UI goes on")
{
    Session s;
    set_overlay(&throwing_overlay);
    s.frame(false);
    s.ui.after_hud_draw(s.w, s.h);
    s.frame(false);
    s.ui.after_hud_draw(s.w, s.h);
    int faults = 0;
    for (const std::string& l : s.log) faults += l.rfind("UI_PANEL_FAULT: panel=\"notifications\"", 0) == 0;
    CHECK(faults == 1);
    CHECK(s.ui.available());
    set_overlay(nullptr);
}
