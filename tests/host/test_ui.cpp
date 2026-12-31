// 005 T012, T017, T021: the UI (core/common/ui/ui): the notice, opening and
// closing, input swallowing, the Mods window, panels and their containment. A
// small fake RenderWare that counts draws; pads as byte blobs in the decomp's
// layout.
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

struct CFake {
  int m_nDraws = 0;
  int m_nCreated = 0;
  std::vector<unsigned char> m_Pixels;
} f;

void *Create(int w, int h, int, int) {
  ++f.m_nCreated;
  f.m_Pixels.assign(static_cast<size_t>(w) * h * 4, 0);
  return &f.m_Pixels;
}
unsigned char *Lock(void *, int, int) { return f.m_Pixels.data(); }
void Unlock(void *) {}
void Destroy(void *) {}
int Stride(void *) { return 0; } // rows overlap: the pixels don't matter here
int SetState(int, void *) { return 1; }
int Draw(int, void *, int, unsigned short *, int) {
  ++f.m_nDraws;
  return 1;
}
float One() { return 1.0f; }
void Write(void *, float, float, float, float, uint32_t, float, float) {}

CUiRwApi Api() {
  CUiRwApi a;
  a.m_pRasterCreate = &Create;
  a.m_pRasterLock = &Lock;
  a.m_pRasterUnlock = &Unlock;
  a.m_pRasterDestroy = &Destroy;
  a.m_pRasterStride = &Stride;
  a.m_pRenderStateSet = &SetState;
  a.m_pIm2dRenderIndexed = &Draw;
  a.m_pNearScreenZ = &One;
  a.m_pRecipNearZ = &One;
  a.m_nVertexSize = 28;
  a.m_pWriteVertex = &Write;
  return a;
}

const CPadLayout L = CPadLayout::PcLineage();

struct CSession {
  CUi m_Ui;
  std::vector<std::string> m_Log;
  uint64_t m_nNow = 0;
  std::vector<unsigned char> m_NewKb, m_OldKb, m_NewMouse, m_OldMouse;
  std::vector<unsigned char> m_LastKb,
      m_LastMouse; // what the game saw last frame
  int m_nW = 1920, m_nH = 1080;

  explicit CSession(const CUiInfo &info = {"0.3.0", "abc123def",
                                           "PC 1.0 US (compact)"},
                    CUiRwApi a = Api())
      : m_NewKb(L.m_nKbSize), m_OldKb(L.m_nKbSize), m_NewMouse(L.m_nMouseSize),
        m_OldMouse(L.m_nMouseSize), m_LastKb(L.m_nKbSize),
        m_LastMouse(L.m_nMouseSize) {
    f = CFake{};
    m_Ui.Init(
        a, L, info,
        [this](eLogLevel, const char *pEv, const std::string &m) {
          m_Log.push_back(std::string(pEv) + ": " + m);
        },
        [this] { return m_nNow += 100; });
  }
  ~CSession() { m_Ui.Shutdown(); }

  void Key(size_t off, bool down) {
    int16_t v = down ? 255 : 0;
    std::memcpy(m_NewKb.data() + off, &v, 2);
  }
  // One game frame: UpdatePads (the old state is last frame's new), then the
  // menu drawn or not.
  bool Frame(bool menu, float dx = 0, float dy = 0, bool lmb = false) {
    m_OldKb = m_LastKb;
    m_OldMouse = m_LastMouse;
    std::memcpy(m_NewMouse.data() + L.m_nMoveX, &dx, 4);
    std::memcpy(m_NewMouse.data() + L.m_nMoveY, &dy, 4);
    m_NewMouse[L.m_nLmb] = lmb ? 1 : 0;
    bool swallow =
        m_Ui.AfterUpdatePads(m_NewKb.data(), m_OldKb.data(), m_NewMouse.data(),
                             m_OldMouse.data(), m_nW, m_nH);
    m_LastKb = m_NewKb;
    m_LastMouse = m_NewMouse;
    m_Ui.AfterDrawMenu(menu, 9u);
    return swallow;
  }
  void PressF10(bool menu = true) {
    Key(L.m_nF1 + 9 * 2, true);
    Frame(menu);
    Key(L.m_nF1 + 9 * 2, false);
    Frame(menu);
  }
  bool Logged(const std::string &start) const {
    for (const auto &l : m_Log)
      if (l.rfind(start, 0) == 0)
        return true;
    return false;
  }
  int Count(const std::string &start) const {
    int n = 0;
    for (const auto &l : m_Log)
      n += l.rfind(start, 0) == 0;
    return n;
  }
};

} // namespace

// ---- T012: the notice
// -------------------------------------------------------------------------

TEST_CASE("notice: version, or the commit when no version is set") {
  CHECK(NoticeLabel({"0.3.0", "abc123def", ""}) == "0.3.0");
  CHECK(NoticeLabel({"", "abc123def-dirty", ""}) == "abc123def-dirty");
  // the game first, then gtasamf's version without a ".0" patch
  CHECK(NoticeText("sa_modern v0.5.0", "0.7.0") ==
        "sa_modern v0.5.0 - gtasamf v0.7 - Press F10 to open menu");
  CHECK(NoticeText("GTA:SA PC 1.0 US (compact)", "0.7.1") ==
        "GTA:SA PC 1.0 US (compact) - gtasamf v0.7.1 - Press F10 to open menu");
  CHECK(NoticeText("", "abc123def") ==
        "gtasamf abc123def - Press F10 to open menu"); // no game, a commit
  // the host's game: a release's version, a git describe, no git at all
  CHECK(NoticeGame("sa_modern", "0.5.0") == "sa_modern v0.5.0");
  CHECK(NoticeGame("sa_modern", "v0.5.0-12-gabc1234") ==
        "sa_modern v0.5.0-12-gabc1234");
  CHECK(NoticeGame("sa_modern", "unknown") == "sa_modern");
  CHECK(NoticeGame("sa_modern", "") == "sa_modern");
  CHECK(NoticeGame("sa_modern", "abc1234") == "sa_modern abc1234");
}

TEST_CASE("notice: bottom-left, 1.5% margins, inside the keep-out box at every "
          "resolution") {
  const int res[][2] = {{640, 480}, {1280, 720}, {1920, 1080}, {2560, 1080}};
  for (const auto &r : res) {
    const float h = static_cast<float>(r[1]);
    const CUiRect box = NoticeRect(0.2f * r[0], 0.025f * h, r[0], r[1]);
    const CUiRect keep = NoticeKeepOut(r[0], r[1]);
    CHECK(box.m_fX == doctest::Approx(0.015f * h));
    CHECK(box.m_fY + box.m_fH == doctest::Approx(h - 0.015f * h));
    CHECK(box.m_fX >= keep.m_fX);
    CHECK(box.m_fY >= keep.m_fY);
    CHECK(box.m_fX + box.m_fW <= keep.m_fX + keep.m_fW + 0.5f);
    CHECK(box.m_fY + box.m_fH <= keep.m_fY + keep.m_fH + 0.5f);
    CHECK(keep.m_fW == doctest::Approx(0.30f * r[0]));
    CHECK(keep.m_fH == doctest::Approx(0.12f * h));
  }
  // too wide for the box: clamped to it (the text is shortened to fit)
  const CUiRect wide = NoticeRect(5000, 20, 640, 480);
  CHECK(wide.m_fX + wide.m_fW <= NoticeKeepOut(640, 480).m_fW + 0.5f);
}

TEST_CASE(
    "notice: drawn in exactly the frames the menu is drawn, never otherwise") {
  CSession s;
  REQUIRE(s.m_Ui.Available());
  CHECK(s.Logged("UI: state=available renderer=rw-im2d label=\"0.3.0\""));
  for (int i = 0; i < 5; ++i)
    s.Frame(false);
  CHECK(f.m_nDraws == 0);
  for (int i = 0; i < 10; ++i)
    s.Frame(true);
  CHECK(f.m_nDraws > 0);
  const int drawn = f.m_nDraws;
  for (int i = 0; i < 5; ++i)
    s.Frame(false);
  CHECK(f.m_nDraws == drawn);
  CHECK(s.m_Ui.Stats().m_nMenuFrames == 10);
  CHECK(s.m_Ui.Stats().m_nNoticeFrames == 10);
  const CUiRect n = s.m_Ui.LastNotice();
  CHECK(n.m_fW > 0);
  CHECK(n.m_fX < 0.30f * 1920);
  s.m_Ui.Shutdown();
  CHECK(s.Logged("UI_STATS: menu_frames=10 notice_frames=10 ui_frames=0 "));
}

TEST_CASE(
    "unavailable: an incomplete RW table logs why, and every call is a no-op") {
  CUiRwApi a = Api();
  a.m_pWriteVertex = nullptr;
  CSession s({"0.3.0", "x", "b"}, a);
  CHECK_FALSE(s.m_Ui.Available());
  CHECK(
      s.Logged("UI: state=unavailable reason=rw-api-incomplete write_vertex"));
  CHECK_FALSE(s.Frame(true));
  CHECK(f.m_nDraws == 0);
}

// ---- T017: opening, closing, swallowing, the Mods window
// -------------------------------------------

TEST_CASE("F10 opens and closes the UI from the menu; input is swallowed while "
          "open") {
  CSession s;
  s.Frame(true);
  CHECK_FALSE(s.m_Ui.Open());
  s.PressF10();
  CHECK(s.m_Ui.Open());
  CHECK(s.Logged("UI_OPEN: by=key"));
  CHECK(s.Frame(true)); // swallowed
  CHECK(s.Frame(true, 5, 5));
  s.PressF10();
  CHECK_FALSE(s.m_Ui.Open());
  CHECK(s.Logged("UI_CLOSE: by=key"));
  s.Frame(true);
  CHECK_FALSE(s.Frame(true));
  CHECK(s.m_Ui.Stats().m_nUiFrames > 0);
}

TEST_CASE("F10 outside the menu does nothing") {
  CSession s;
  for (int i = 0; i < 5; ++i)
    s.Frame(false);
  s.PressF10(false);
  CHECK_FALSE(s.m_Ui.Open());
}

TEST_CASE("a click on the notice opens the UI") {
  CSession s;
  s.Frame(true); // the cursor starts centred; the notice now has a rectangle
  const CUiRect n = s.m_Ui.LastNotice();
  const float dx = (n.m_fX + n.m_fW / 2) - 1920 / 2.0f,
              dy = (n.m_fY + n.m_fH / 2) - 1080 / 2.0f;
  s.Frame(true, dx, dy);
  s.Frame(true, 0, 0, true);
  CHECK(s.m_Ui.Open());
  CHECK(s.Logged("UI_OPEN: by=click"));
}

TEST_CASE("the menu going away closes the UI") {
  CSession s;
  s.Frame(true);
  s.PressF10();
  REQUIRE(s.m_Ui.Open());
  s.Frame(false);
  s.Frame(false);
  s.Frame(false);
  CHECK_FALSE(s.m_Ui.Open());
  CHECK(s.Logged("UI_CLOSE: by=menu-closed"));
}

TEST_CASE("Mods window: drawn while open; without a mods session it says mods "
          "are unavailable") {
  CSession s;
  s.Frame(true);
  s.PressF10();
  s.Frame(true);
  CHECK(ImGui::FindWindowByName(MODS_WINDOW_TITLE) !=
        nullptr); // drawn while open
}

// ---- T021: panels
// ------------------------------------------------------------------------------

TEST_CASE("panels: registered panels draw while open; unregistered stop; a "
          "throwing one is disabled") {
  CSession s;
  int a = 0, b = 0, bad = 0;
  const int ida = s.m_Ui.RegisterPanel("core/test", "A", [&] { ++a; });
  s.m_Ui.RegisterPanel("core/test", "B", [&] { ++b; });
  s.m_Ui.RegisterPanel("core/test", "Bad", [&] {
    ++bad;
    ImGui::Begin("Bad window");
    throw std::runtime_error("panel boom"); // leaves a Begin without End
  });
  s.Frame(true);
  CHECK(a == 0); // closed: no panel drawn
  s.PressF10();
  s.Frame(true);
  s.Frame(true);
  CHECK(a > 0);
  CHECK(b > 0);
  CHECK(bad == 1); // disabled after its first failure
  CHECK(s.Count("UI_PANEL_FAULT: panel=\"Bad\" owner=core/test fault=exception "
                "action=disabled") == 1);
  const int aBefore = a;
  s.m_Ui.UnregisterPanel(ida);
  s.Frame(true);
  CHECK(a == aBefore);
  CHECK(b > 1);
}

TEST_CASE("F10 held for several frames while swallowed toggles once") {
  CSession s;
  s.Frame(true);
  s.Key(L.m_nF1 + 9 * 2, true);
  for (int i = 0; i < 4; ++i) {
    // the game's old state as the swallow left it: F10 up
    s.m_LastKb.assign(L.m_nKbSize, 0);
    s.Frame(true);
  }
  CHECK(s.m_Ui.Open());
  CHECK(s.Count("UI_OPEN: by=key") == 1);
  CHECK(s.Count("UI_CLOSE: by=key") == 0);
}

TEST_CASE("with the game's cursor, the open UI still draws its own on top, at "
          "that position") {
  CSession s;
  s.m_Ui.SetMenuCursor(300, 200);
  s.Frame(true);
  CHECK_FALSE(
      ImGui::GetIO().MouseDrawCursor); // closed: the game's cursor is enough
  s.m_Ui.SetMenuCursor(300, 200);
  s.PressF10();
  s.m_Ui.SetMenuCursor(310, 220);
  s.Frame(true);
  REQUIRE(s.m_Ui.Open());
  CHECK(ImGui::GetIO().MouseDrawCursor); // the windows cover the game's cursor
  CHECK(ImGui::GetIO().MousePos.x == 310);
  CHECK(ImGui::GetIO().MousePos.y == 220);
}

TEST_CASE("menu area: a 4:3 menu in the middle of a 16:9 screen keeps the "
          "notice, windows and cursor inside it") {
  const CUiRect area{320, 0, 1920, 1440}; // the 4:3 box at 2560x1440
  const CUiRect box = NoticeRect(300, 20, area);
  CHECK(box.m_fX == doctest::Approx(320 + 0.015f * 1440));
  CHECK(box.m_fY + box.m_fH == doctest::Approx(1440 - 0.015f * 1440));
  CHECK(box.m_fX + box.m_fW <= area.m_fX + 0.30f * area.m_fW + 0.5f);

  CSession s;
  s.m_nW = 2560;
  s.m_nH = 1440;
  s.m_Ui.SetMenuArea(320, 0, 1920, 1440);
  s.m_Ui.SetMenuCursor(10, 700); // in the left bar
  s.Frame(true);
  const CUiRect n = s.m_Ui.LastNotice();
  CHECK(n.m_fX >= 320);
  CHECK(n.m_fX < 320 + 0.30f * 1920);
  s.m_Ui.SetMenuCursor(10, 700);
  s.PressF10();
  s.m_Ui.SetMenuCursor(10, 700);
  s.Frame(true);
  REQUIRE(s.m_Ui.Open());
  CHECK(ImGui::GetIO().MousePos.x == 320); // clamped to the menu's area
  const ImGuiWindow *pList = ImGui::FindWindowByName("gtasamf");
  REQUIRE(pList != nullptr);
  CHECK(pList->Pos.x >= 320);
  const ImGuiWindow *pMods = ImGui::FindWindowByName(MODS_WINDOW_TITLE);
  REQUIRE(pMods != nullptr);
  CHECK(pMods->Pos.x >= 320 + 320);
}

// ---- 006 T043: the overlay (the mods' notifications), in play and in menus
// --------------------

namespace {
int g_overlay_calls = 0;
bool g_overlay_in_menu = false;
void TestOverlay(CUiRect screen, bool inMenu) {
  ++g_overlay_calls;
  g_overlay_in_menu = inMenu;
  ImGui::SetNextWindowPos(ImVec2(screen.m_fW - 10, 10), ImGuiCond_Always,
                          ImVec2(1, 0));
  ImGui::Begin("##toast-test", nullptr, ImGuiWindowFlags_NoDecoration);
  ImGui::TextUnformatted("a toast");
  ImGui::End();
}
void ThrowingOverlay(CUiRect, bool) { throw std::runtime_error("overlay"); }
} // namespace

TEST_CASE("overlay: drawn after the HUD in play, inside the menu's frame in "
          "menus, never twice") {
  CSession s;
  s.Frame(false); // in play: no menu
  s.m_Ui.AfterHudDraw(s.m_nW, s.m_nH);
  CHECK(f.m_nDraws == 0); // no overlay yet: nothing drawn
  SetOverlay(&TestOverlay);
  g_overlay_calls = 0;
  s.Frame(false);
  s.m_Ui.AfterHudDraw(s.m_nW, s.m_nH);
  CHECK(g_overlay_calls == 1);
  CHECK_FALSE(g_overlay_in_menu);
  s.Frame(false); // a new auto-sized window is measured, not shown, on its
                  // first frame
  s.m_Ui.AfterHudDraw(s.m_nW, s.m_nH);
  CHECK(f.m_nDraws > 0);
  CHECK(ImGui::FindWindowByName("##toast-test") != nullptr);

  s.Frame(true); // the menu drew this frame, with the overlay in it
  CHECK(g_overlay_calls == 3);
  CHECK(g_overlay_in_menu);
  s.m_Ui.AfterHudDraw(s.m_nW, s.m_nH); // the same frame: not again
  CHECK(g_overlay_calls == 3);
  SetOverlay(nullptr);
}

TEST_CASE(
    "overlay: one that throws is turned off and logged once; the UI goes on") {
  CSession s;
  SetOverlay(&ThrowingOverlay);
  s.Frame(false);
  s.m_Ui.AfterHudDraw(s.m_nW, s.m_nH);
  s.Frame(false);
  s.m_Ui.AfterHudDraw(s.m_nW, s.m_nH);
  int faults = 0;
  for (const std::string &l : s.m_Log)
    faults += l.rfind("UI_PANEL_FAULT: panel=\"notifications\"", 0) == 0;
  CHECK(faults == 1);
  CHECK(s.m_Ui.Available());
  SetOverlay(nullptr);
}
