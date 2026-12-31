// The framework's UI (specs/005-pause-menu-ui): the notice in the game's menu
// (pause or start-up), the Dear ImGui UI it opens, and the panel registry other
// parts of the framework (and later mods) draw into. Platform-neutral: the game
// reaches it through two calls per frame, made right after CPad::UpdatePads and
// right after drawMenu (retail: after-hooks; sa_modern: embed.h), and it draws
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
struct CUiInfo {
  std::string m_Version;  // GTASAMF_CORE_VERSION ("" when not set)
  std::string m_Revision; // GTASAMF_CORE_REVISION (short commit, "-dirty", or
                          // "unknown")
  std::string m_Build; // the detected game build, as the session log names it
  // The game and its version, first in the notice: the host's product and
  // version on an embedded build ("sa_modern v0.5.0"), the detected build on
  // retail ("GTA:SA PC 1.0 US (compact)"); empty: not shown.
  std::string m_Game;
};

// research R8: the version, or the commit when no version is set.
std::string NoticeLabel(const CUiInfo &info);
// "<game> - gtasamf v0.7" and, below it, "Press F10 to open menu" (two lines,
// "\n": one doesn't fit the keep-out box): a version's ".0" patch is left out;
// a label that isn't a version (a commit) is shown as it is.
inline constexpr const char *NOTICE_HINT = "Press F10 to open menu";
std::string NoticeText(const std::string &game, const std::string &label);
// The notice's game from a host's product and version: "sa_modern v0.5.0" for
// "0.5.0", "sa_modern v0.5.0-12-gabc" for a git describe ("v0.5.0-12-gabc"),
// and the product alone when the version is empty or "unknown" (a build without
// git).
std::string NoticeGame(const std::string &product, const std::string &version);

struct CUiRect {
  float m_fX, m_fY, m_fW, m_fH;
  bool Contains(float px, float py) const {
    return px >= m_fX && px < m_fX + m_fW && py >= m_fY && py < m_fY + m_fH;
  }
};
// The notice's box for a text of text_w × text_h pixels (data-model "position",
// "keep-out"): a margin of 1.5% of the screen height from the left and bottom
// edges; inside the left 30% of the width and the bottom 12% of the height.
CUiRect NoticeRect(float textW, float textH, int screenW, int screenH);
CUiRect NoticeKeepOut(int screenW, int screenH);
// The same inside the area the game draws its menu in (sa_modern's widescreen
// setting draws it as a 4:3 box in the middle of a wider screen): the margin
// is 1.5% of the area's height.
CUiRect NoticeRect(float textW, float textH, const CUiRect &area);
CUiRect NoticeKeepOut(const CUiRect &area);

// Runs fn(arg) guarded: 0 ran, 1 threw (C++), 2 faulted (SEH, where the
// platform catches it). The default guard catches C++ exceptions only; the
// Windows backends add SEH (as 004's dispatcher).
using UiGuard = int (*)(void (*pFn)(void *), void *pArg, unsigned long *pCode);
int DefaultGuard(void (*pFn)(void *), void *pArg, unsigned long *pCode);

struct CUiStats {
  uint64_t m_nMenuFrames = 0; // frames the game drew its menu
  uint64_t m_nNoticeFrames =
      0; // frames the notice was drawn (SC-001: = menu_frames)
  uint64_t m_nUiFrames = 0; // frames the UI was open
  uint64_t m_nTotalUs = 0, m_nMaxUs = 0;
};

class CUi {
public:
  using Log = std::function<void(eLogLevel, const char *pEvent,
                                 const std::string &message)>;
  using Clock = std::function<uint64_t()>; // microseconds, monotonic
  using Draw = std::function<void()>;

  CUi();
  ~CUi();
  CUi(const CUi &) = delete;
  CUi &operator=(const CUi &) = delete;

  // Creates the ImGui context and checks the renderer. Logs `UI state=available
  // …` or `state=unavailable reason=…`; false when unavailable (every later
  // call is then a no-op).
  bool Init(const CUiRwApi &rw, const CPadLayout &pads, const CUiInfo &info,
            Log log, Clock clock, UiGuard pGuard = &DefaultGuard);
  // Logs UI_STATS (if the menu was ever drawn), destroys the rasters (or, with
  // release_rw false, forgets them: RenderWare is already gone at process exit)
  // and the ImGui context.
  void Shutdown(bool releaseRw = true);

  // Right after CPad::UpdatePads: reads this frame's input, opens or closes the
  // UI (F10, a click on the notice, the menu gone). True when the game must not
  // see this frame's input: the caller swallows it (UiInput::swallow).
  bool AfterUpdatePads(const void *pNewKb, const void *pOldKb,
                       const void *pNewMouse, const void *pOldMouse,
                       int screenW, int screenH);
  // Right after drawMenu, inside the camera update: draws the notice (and the
  // UI when open) when the game drew its menu.
  void AfterDrawMenu(bool menuActive, uint32_t gameState);
  // 006: right after CHud::Draw, each frame in play (retail: an after-hook;
  // sa_modern: gtasamf_embed_after_hud_draw): draws the overlay (the mods'
  // notifications) when the menu didn't draw this frame. A no-op without an
  // overlay.
  void AfterHudDraw(int screenW, int screenH);

  // research R7: other parts of the framework (and later mods) add windows.
  // draw() calls ImGui itself (Begin/End). A panel that throws or faults is
  // disabled and logged once.
  int RegisterPanel(const std::string &owner, const std::string &title,
                    Draw draw, bool shown = true);
  void UnregisterPanel(int id);
  // The game's own cursor (screen pixels) for the next after_update_pads;
  // without it the UI follows the mouse's movement from the centre. Either way,
  // while open the UI draws its cursor there, on top of its windows: the game
  // draws its own with the menu, before the UI, so the windows cover it.
  void SetMenuCursor(float x, float y) { m_Input.SetCursor(x, y); }
  // Where the game draws its menu, in screen pixels, for the next frames
  // (sa_modern's widescreen setting: a 4:3 box in the middle; the game's cursor
  // can't leave it). The notice, the windows' first places and the cursor stay
  // inside it. Without it (or w/h <= 0), the whole screen.
  void SetMenuArea(float x, float y, float w, float h) {
    m_Area = {x, y, w, h};
  }
  CUiRect MenuArea() const;

  bool Available() const { return m_bAvailable; }
  bool Open() const { return m_bOpen; }
  const CUiStats &Stats() const { return m_Stats; }
  const CUiInfo &Info() const { return m_Info; }
  CUiRect LastNotice() const { return m_Notice; }

private:
  struct CPanel {
    int m_nId;
    std::string m_Owner, m_Title;
    Draw m_Draw;
    bool m_bEnabled = true; // false once its draw failed
    bool m_bShown = true;   // the window list's checkbox
  };
  void SetOpen(bool open, const char *pBy);
  void DrawPanels();
  void DrawWindowList();
  void DrawOverlay(bool inMenu);
  void BeginFrame(uint64_t t0);
  void EndFrame(uint64_t t0);
  bool m_bOverlayFaulted = false;
  void WriteLog(eLogLevel level, const char *pEvent,
                const std::string &message);

  bool m_bAvailable = false;
  bool m_bOpen = false;
  void *m_pCtx = nullptr; // ImGuiContext*
  CUiRenderer m_Renderer;
  CUiInput m_Input;
  CPadLayout m_Pads{};
  CUiInfo m_Info;
  Log m_Log;
  Clock m_Clock;
  UiGuard m_pGuard = &DefaultGuard;
  CUiInputFrame m_Frame;
  bool m_bHaveFrame = false;
  int m_nScreenW = 640, m_nScreenH = 480;
  uint64_t m_nFrameNo = 0, m_nMenuFrameNo = 0;
  bool m_bMenuSeen = false;
  uint64_t m_nLastUs = 0;
  CUiRect m_Notice{0, 0, 0, 0};
  CUiRect m_Area{0, 0, 0, 0};
  std::vector<CPanel> m_Panels;
  int m_nNextPanel = 1;
  CUiStats m_Stats;
  std::string m_Label;
  std::string m_Game; // CUiInfo::m_Game, before gtasamf's version
  bool m_bStatsLogged = false;
};

// 006: the Mods window (core/common/ui/ui_mods_window.cpp). The UI registers it
// as its first panel (owner core/mods); what it draws is set by the mods
// session when it starts, so the UI itself never depends on the mods code.
// Until then, or without mods, the window says they're unavailable.
inline constexpr const char *MODS_WINDOW_TITLE = "Mods";
using ModsWindowDraw = void (*)(const CUiInfo &info, const std::string &label,
                                CUiRect area);
void SetModsWindow(ModsWindowDraw pDraw);
// 006: the debug menu (core/common/ui/ui_debug_menu.cpp, US5): a panel of its
// own (owner core/debug), hidden until ticked in the window list, set by the
// mods session the same way.
inline constexpr const char *DEBUG_WINDOW_TITLE = "Debug";
void SetDebugWindow(ModsWindowDraw pDraw);

// 006: drawn on top of everything, in menus (in_menu) and in play
// (Ui::after_hud_draw): the mods' notifications. Set by the mods session;
// nullptr draws nothing.
using OverlayDraw = void (*)(CUiRect screen, bool inMenu);
void SetOverlay(OverlayDraw pDraw);

} // namespace gtasamf::ui
