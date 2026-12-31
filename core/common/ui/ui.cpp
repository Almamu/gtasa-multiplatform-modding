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

// The Mods window: the mods session's, or a note that there are no mods in this
// session.
void DrawModsWindow(const CUiInfo &info, const std::string &label,
                    CUiRect area) {
  if (g_mods_window)
    return g_mods_window(info, label, area);
  ImGui::SetNextWindowPos(ImVec2(area.m_fX + 320, area.m_fY + 20),
                          ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(620, 120), ImGuiCond_FirstUseEver);
  if (ImGui::Begin(MODS_WINDOW_TITLE))
    ImGui::TextWrapped("Mods are unavailable in this session.");
  ImGui::End();
}

// The debug menu: the mods session's, or the same note.
void DrawDebugWindow(const CUiInfo &info, const std::string &label,
                     CUiRect area) {
  if (g_debug_window)
    return g_debug_window(info, label, area);
  ImGui::SetNextWindowPos(ImVec2(area.m_fX + 340, area.m_fY + 60),
                          ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(620, 120), ImGuiCond_FirstUseEver);
  if (ImGui::Begin(DEBUG_WINDOW_TITLE))
    ImGui::TextWrapped("Mods are unavailable in this session.");
  ImGui::End();
}

} // namespace

void SetModsWindow(ModsWindowDraw pDraw) { g_mods_window = pDraw; }
void SetDebugWindow(ModsWindowDraw pDraw) { g_debug_window = pDraw; }
void SetOverlay(OverlayDraw pDraw) { g_overlay = pDraw; }

std::string NoticeLabel(const CUiInfo &info) {
  return info.m_Version.empty() ? info.m_Revision : info.m_Version;
}

std::string NoticeGame(const std::string &product, const std::string &version) {
  if (version.empty() || version == "unknown")
    return product;
  const bool digit = version[0] >= '0' && version[0] <= '9';
  return (product.empty() ? std::string() : product + " ") +
         (digit ? "v" : "") + version;
}

std::string NoticeText(const std::string &game, const std::string &label) {
  // ASCII hyphens: ImGui's built-in font has no dash
  std::string version = label;
  const bool isVersion =
      !version.empty() &&
      version.find_first_not_of("0123456789.") == std::string::npos;
  if (isVersion) {
    if (version.size() > 2 &&
        version.compare(version.size() - 2, 2, ".0") == 0 &&
        std::count(version.begin(), version.end(), '.') == 2)
      version.erase(version.size() - 2); // 0.7.0 -> 0.7
    version = "v" + version;
  }
  // two lines: the notice's box is spec 005's keep-out, 30% of the menu's
  // width, which one line with a host's version doesn't fit
  return (game.empty() ? std::string() : game + " - ") + "gtasamf " + version +
         "\n" + NOTICE_HINT;
}

CUiRect NoticeKeepOut(const CUiRect &area) {
  return {area.m_fX, area.m_fY + area.m_fH - 0.12f * area.m_fH,
          0.30f * area.m_fW, 0.12f * area.m_fH};
}

CUiRect NoticeKeepOut(int screenW, int screenH) {
  return NoticeKeepOut(
      CUiRect{0, 0, static_cast<float>(screenW), static_cast<float>(screenH)});
}

namespace {
float NoticePad(float textH) { return 0.25f * textH; }
} // namespace

CUiRect NoticeRect(float textW, float textH, const CUiRect &area) {
  const CUiRect keep = NoticeKeepOut(area);
  const float m = 0.015f * area.m_fH;
  const float pad = NoticePad(textH);
  CUiRect r;
  r.m_fW = std::min(textW + 2 * pad, keep.m_fW - m);
  r.m_fH = std::min(textH + 2 * pad, keep.m_fH - m);
  r.m_fX = area.m_fX + m;
  r.m_fY = area.m_fY + area.m_fH - m - r.m_fH;
  return r;
}

CUiRect NoticeRect(float textW, float textH, int screenW, int screenH) {
  return NoticeRect(
      textW, textH,
      CUiRect{0, 0, static_cast<float>(screenW), static_cast<float>(screenH)});
}

int DefaultGuard(void (*pFn)(void *), void *pArg, unsigned long *pCode) {
  try {
    pFn(pArg);
    return 0;
  } catch (...) {
    if (pCode)
      *pCode = 0;
    return 1;
  }
}

CUi::CUi() = default;
CUi::~CUi() { Shutdown(); }

void CUi::WriteLog(eLogLevel level, const char *pEvent,
                   const std::string &message) {
  if (m_Log)
    m_Log(level, pEvent, message);
}

bool CUi::Init(const CUiRwApi &rw, const CPadLayout &pads, const CUiInfo &info,
               Log log, Clock clock, UiGuard pGuard) {
  m_Log = std::move(log);
  m_Clock = std::move(clock);
  m_pGuard = pGuard ? pGuard : &DefaultGuard;
  m_Pads = pads;
  m_Info = info;
  m_Label = NoticeLabel(info);
  m_Game = info.m_Game;
  if (!m_Renderer.Init(rw)) {
    this->WriteLog(LOG_LEVEL_WARN, "UI",
                   "state=unavailable reason=" + m_Renderer.Reason());
    return false;
  }

  ImGuiContext *pPrevious = ImGui::GetCurrentContext();
  ImGuiContext *pCtx = ImGui::CreateContext();
  m_pCtx = pCtx;
  ImGuiIO &io = ImGui::GetIO();
  io.IniFilename = nullptr; // nothing written next to the game (FR: no files)
  io.LogFilename = nullptr;
  io.BackendRendererName = "gtasamf-rw-im2d";
  io.BackendPlatformName = "gtasamf-cpad";
  io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
  io.ConfigErrorRecovery = true;
  io.ConfigErrorRecoveryEnableAssert = false;
  io.ConfigErrorRecoveryEnableDebugLog = false;
  io.ConfigErrorRecoveryEnableTooltip = false;
  // recovered errors (a panel left a Begin open) are reported as
  // UI_PANEL_FAULT, not asserted
  pCtx->ErrorCallback = [](ImGuiContext *, void *, const char *) {};
  ImGui::StyleColorsDark();
  if (pPrevious)
    ImGui::SetCurrentContext(pPrevious);

  RegisterPanel("core/mods", MODS_WINDOW_TITLE,
                [this] { DrawModsWindow(m_Info, m_Label, MenuArea()); });
  RegisterPanel(
      "core/debug", DEBUG_WINDOW_TITLE,
      [this] { DrawDebugWindow(m_Info, m_Label, MenuArea()); }, false);

  m_bAvailable = true;
  m_nLastUs = m_Clock ? m_Clock() : 0;
  this->WriteLog(LOG_LEVEL_INFO, "UI",
                 "state=available renderer=rw-im2d label=\"" + m_Label + "\"");
  return true;
}

void CUi::Shutdown(bool releaseRw) {
  if (!m_pCtx)
    return;
  if (!m_bStatsLogged && m_Stats.m_nMenuFrames > 0) {
    m_bStatsLogged = true;
    char buf[200];
    std::snprintf(
        buf, sizeof buf,
        "menu_frames=%llu notice_frames=%llu ui_frames=%llu avg_us=%llu "
        "max_us=%llu",
        static_cast<unsigned long long>(m_Stats.m_nMenuFrames),
        static_cast<unsigned long long>(m_Stats.m_nNoticeFrames),
        static_cast<unsigned long long>(m_Stats.m_nUiFrames),
        static_cast<unsigned long long>(m_Stats.m_nTotalUs /
                                        m_Stats.m_nMenuFrames),
        static_cast<unsigned long long>(m_Stats.m_nMaxUs));
    WriteLog(LOG_LEVEL_INFO, "UI_STATS", buf);
  }
  m_Renderer.Shutdown(releaseRw);
  ImGuiContext *pCtx = static_cast<ImGuiContext *>(m_pCtx);
  ImGuiContext *pPrevious = ImGui::GetCurrentContext();
  ImGui::DestroyContext(pCtx);
  if (pPrevious && pPrevious != pCtx)
    ImGui::SetCurrentContext(pPrevious);
  m_pCtx = nullptr;
  m_bAvailable = false;
  m_bOpen = false;
  m_Panels.clear();
}

CUiRect CUi::MenuArea() const {
  const float sw = static_cast<float>(m_nScreenW),
              sh = static_cast<float>(m_nScreenH);
  if (m_Area.m_fW <= 0 || m_Area.m_fH <= 0)
    return {0, 0, sw, sh};
  const float x = std::clamp(m_Area.m_fX, 0.0f, sw - 1),
              y = std::clamp(m_Area.m_fY, 0.0f, sh - 1);
  return {x, y, std::min(m_Area.m_fW, sw - x), std::min(m_Area.m_fH, sh - y)};
}

void CUi::SetOpen(bool open, const char *pBy) {
  if (open == m_bOpen)
    return;
  m_bOpen = open;
  WriteLog(LOG_LEVEL_INFO, open ? "UI_OPEN" : "UI_CLOSE",
           std::string("by=") + pBy);
}

bool CUi::AfterUpdatePads(const void *pNewKb, const void *pOldKb,
                          const void *pNewMouse, const void *pOldMouse,
                          int screenW, int screenH) {
  if (!m_bAvailable)
    return false;
  ++m_nFrameNo;
  m_nScreenW = std::max(screenW, 1);
  m_nScreenH = std::max(screenH, 1);
  m_Frame = m_Input.Read(pNewKb, pOldKb, pNewMouse, pOldMouse, m_Pads,
                         m_nScreenW, m_nScreenH);
  { // the game's cursor can't leave its menu's area: neither does the UI's
    const CUiRect a = MenuArea();
    m_Frame.m_fCursorX =
        std::clamp(m_Frame.m_fCursorX, a.m_fX, a.m_fX + a.m_fW - 1);
    m_Frame.m_fCursorY =
        std::clamp(m_Frame.m_fCursorY, a.m_fY, a.m_fY + a.m_fH - 1);
  }
  m_bHaveFrame = true;

  // the game drew its menu on the last frame: it is on screen now
  const bool menuUp = m_bMenuSeen && m_nMenuFrameNo + 1 >= m_nFrameNo;
  bool toggled = false;
  if (!menuUp) {
    if (m_bOpen)
      SetOpen(false, "menu-closed");
    return false;
  }
  if (m_Frame.m_bF10Pressed) {
    SetOpen(!m_bOpen, "key");
    toggled = true;
  } else if (!m_bOpen && m_Frame.m_bLeftClicked && m_Notice.m_fW > 0 &&
             m_Notice.Contains(m_Frame.m_fCursorX, m_Frame.m_fCursorY)) {
    SetOpen(true, "click");
    toggled = true;
  }
  if (m_bOpen) {
    ImGui::SetCurrentContext(static_cast<ImGuiContext *>(m_pCtx));
    CUiInput::Feed(ImGui::GetIO(), m_Frame);
  }
  return m_bOpen || toggled;
}

namespace {

struct CPanelCall {
  const std::function<void()> *m_Draw;
  std::string m_What;
};

void CallPanel(void *pArg) {
  auto *pC = static_cast<CPanelCall *>(pArg);
  try {
    (*pC->m_Draw)();
  } catch (const std::exception &) {
    pC->m_What = "exception";
    throw;
  }
}

} // namespace

void CUi::DrawWindowList() {
  const CUiRect a = MenuArea();
  ImGui::SetNextWindowPos(ImVec2(a.m_fX + 20, a.m_fY + 20),
                          ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(280, 0), ImGuiCond_FirstUseEver);
  bool keep = true;
  if (ImGui::Begin("gtasamf", &keep, ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::Text("gtasamf %s", m_Label.c_str());
    if (!m_Info.m_Build.empty())
      ImGui::TextDisabled("%s", m_Info.m_Build.c_str());
    ImGui::Separator();
    for (CPanel &p : m_Panels) {
      ImGui::PushID(p.m_nId);
      if (!p.m_bEnabled)
        ImGui::BeginDisabled();
      ImGui::Checkbox(p.m_Title.c_str(), &p.m_bShown);
      if (!p.m_bEnabled) {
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
  if (!keep)
    SetOpen(false, "window");
}

void CUi::DrawPanels() {
  // A panel may be (un)registered from inside a draw: walk by id.
  std::vector<int> ids;
  ids.reserve(m_Panels.size());
  for (const CPanel &p : m_Panels)
    ids.push_back(p.m_nId);
  for (int id : ids) {
    auto it = std::find_if(m_Panels.begin(), m_Panels.end(),
                           [&](const CPanel &p) { return p.m_nId == id; });
    if (it == m_Panels.end() || !it->m_bEnabled || !it->m_bShown)
      continue;
    const Draw draw = it->m_Draw; // a copy: the panel may unregister itself
    ImGuiErrorRecoveryState state;
    ImGui::ErrorRecoveryStoreState(&state);
    CPanelCall call{&draw, {}};
    unsigned long code = 0;
    const int r = m_pGuard(&CallPanel, &call, &code);
    if (r == 0)
      continue;
    ImGui::ErrorRecoveryTryToRecoverState(&state);
    it = std::find_if(m_Panels.begin(), m_Panels.end(),
                      [&](const CPanel &p) { return p.m_nId == id; });
    if (it == m_Panels.end())
      continue;
    it->m_bEnabled = false;
    std::string fault = "exception";
    if (r == 2) {
      char buf[32];
      std::snprintf(buf, sizeof buf, "seh 0x%08lx", code);
      fault = buf;
    }
    WriteLog(LOG_LEVEL_ERROR, "UI_PANEL_FAULT",
             "panel=\"" + it->m_Title + "\" owner=" + it->m_Owner +
                 " fault=" + fault + " action=disabled");
  }
}

void CUi::AfterDrawMenu(bool menuActive, uint32_t gameState) {
  (void)gameState; // logged by the platform; both menus behave the same
  if (!m_bAvailable || !menuActive)
    return;
  m_bMenuSeen = true;
  m_nMenuFrameNo = m_nFrameNo;
  ++m_Stats.m_nMenuFrames;
  const uint64_t t0 = m_Clock ? m_Clock() : 0;
  BeginFrame(t0);
  ImGui::GetIO().MouseDrawCursor =
      m_bOpen; // on top of the windows, where the game's cursor is

  // the notice, bottom-left, shortened to fit its box
  std::string text = NoticeText(m_Game, m_Label);
  ImVec2 size = ImGui::CalcTextSize(text.c_str());
  const CUiRect area = MenuArea();
  CUiRect box = NoticeRect(size.x, size.y, area);
  const float pad = NoticePad(size.y);
  if (size.x > box.m_fW - 2 * pad && !m_Game.empty()) {
    // on a small screen: the game on a line of its own
    text = m_Game + "\n" + NoticeText("", m_Label);
    size = ImGui::CalcTextSize(text.c_str());
    box = NoticeRect(size.x, size.y, area);
  }
  if (size.x > box.m_fW - 2 * pad || size.y > box.m_fH - 2 * pad) {
    // then the game goes
    text = NoticeText("", m_Label);
    size = ImGui::CalcTextSize(text.c_str());
    box = NoticeRect(size.x, size.y, area);
  }
  if (size.x >
      box.m_fW - 2 * pad) { // then the hint, then the label is shortened
    text = "gtasamf " + m_Label;
    size = ImGui::CalcTextSize(text.c_str());
    box = NoticeRect(size.x, size.y, area);
  }
  if (size.x > box.m_fW - 2 * pad) {
    std::string l = m_Label;
    while (!l.empty()) {
      l.pop_back();
      text = "gtasamf " + l + "...";
      size = ImGui::CalcTextSize(text.c_str());
      if (size.x <= box.m_fW - 2 * pad)
        break;
    }
    if (size.x > box.m_fW - 2 * pad) {
      text = "gtasamf";
      size = ImGui::CalcTextSize(text.c_str());
    }
  }
  m_Notice = box;
  ImDrawList *pDl = ImGui::GetForegroundDrawList();
  pDl->PushClipRect(ImVec2(box.m_fX, box.m_fY),
                    ImVec2(box.m_fX + box.m_fW, box.m_fY + box.m_fH));
  pDl->AddRectFilled(ImVec2(box.m_fX, box.m_fY),
                     ImVec2(box.m_fX + box.m_fW, box.m_fY + box.m_fH),
                     IM_COL32(0, 0, 0, 150), pad);
  pDl->AddText(ImVec2(box.m_fX + pad, box.m_fY + (box.m_fH - size.y) / 2),
               IM_COL32(230, 230, 230, 255), text.c_str());
  pDl->PopClipRect();

  if (m_bOpen) {
    ++m_Stats.m_nUiFrames;
    DrawWindowList();
    DrawPanels();
  }
  DrawOverlay(true);
  EndFrame(t0);
  if (m_bAvailable)
    ++m_Stats.m_nNoticeFrames;
}

void CUi::BeginFrame(uint64_t t0) {
  ImGui::SetCurrentContext(static_cast<ImGuiContext *>(m_pCtx));
  ImGuiIO &io = ImGui::GetIO();
  io.DisplaySize =
      ImVec2(static_cast<float>(m_nScreenW), static_cast<float>(m_nScreenH));
  float dt = t0 > m_nLastUs ? static_cast<float>(t0 - m_nLastUs) / 1e6f : 0.0f;
  if (dt <= 0.0f || dt > 0.25f)
    dt = 1.0f / 60;
  io.DeltaTime = dt;
  m_nLastUs = t0;
  io.MouseDrawCursor = false;
  ImGui::GetStyle().FontScaleMain =
      std::max(1.0f, static_cast<float>(m_nScreenH) / 1080.0f);
  ImGui::NewFrame();
}

void CUi::EndFrame(uint64_t t0) {
  ImGui::Render();
  m_Renderer.Render(ImGui::GetDrawData());
  if (!m_Renderer.Available()) {
    m_bAvailable = false;
    SetOpen(false, "window");
    WriteLog(LOG_LEVEL_WARN, "UI",
             "state=unavailable reason=" + m_Renderer.Reason());
  }
  const uint64_t t1 = m_Clock ? m_Clock() : t0;
  const uint64_t us = t1 > t0 ? t1 - t0 : 0;
  m_Stats.m_nTotalUs += us;
  m_Stats.m_nMaxUs = std::max(m_Stats.m_nMaxUs, us);
}

namespace {
struct COverlayCall {
  CUiRect m_Screen;
  bool m_bInMenu;
};
void CallOverlay(void *p_) {
  auto *pC = static_cast<COverlayCall *>(p_);
  if (g_overlay)
    g_overlay(pC->m_Screen, pC->m_bInMenu);
}
} // namespace

// The mods' notifications, on top; a fault disables the overlay for the session
// (logged once).
void CUi::DrawOverlay(bool inMenu) {
  if (!g_overlay || m_bOverlayFaulted)
    return;
  ImGuiErrorRecoveryState state;
  ImGui::ErrorRecoveryStoreState(&state);
  COverlayCall call{
      {0, 0, static_cast<float>(m_nScreenW), static_cast<float>(m_nScreenH)},
      inMenu};
  unsigned long code = 0;
  const int r = m_pGuard(&CallOverlay, &call, &code);
  if (r == 0)
    return;
  ImGui::ErrorRecoveryTryToRecoverState(&state);
  m_bOverlayFaulted = true;
  char buf[32];
  std::snprintf(buf, sizeof buf, "seh 0x%08lx", code);
  WriteLog(LOG_LEVEL_ERROR, "UI_PANEL_FAULT",
           std::string("panel=\"notifications\" owner=core/mods fault=") +
               (r == 2 ? buf : "exception") + " action=disabled");
}

void CUi::AfterHudDraw(int screenW, int screenH) {
  if (!m_bAvailable || !g_overlay || m_bOverlayFaulted)
    return;
  if (m_bMenuSeen && m_nMenuFrameNo == m_nFrameNo)
    return; // the menu's frame drew it already
  if (screenW > 0 && screenH > 0) {
    m_nScreenW = screenW;
    m_nScreenH = screenH;
  }
  const uint64_t t0 = m_Clock ? m_Clock() : 0;
  BeginFrame(t0);
  DrawOverlay(false);
  EndFrame(t0);
}

int CUi::RegisterPanel(const std::string &owner, const std::string &title,
                       Draw draw, bool shown) {
  CPanel p;
  p.m_nId = m_nNextPanel++;
  p.m_Owner = owner;
  p.m_Title = title;
  p.m_Draw = std::move(draw);
  p.m_bShown = shown;
  m_Panels.push_back(std::move(p));
  return m_Panels.back().m_nId;
}

void CUi::UnregisterPanel(int id) {
  m_Panels.erase(std::remove_if(m_Panels.begin(), m_Panels.end(),
                                [&](const CPanel &p) { return p.m_nId == id; }),
                 m_Panels.end());
}

} // namespace gtasamf::ui
