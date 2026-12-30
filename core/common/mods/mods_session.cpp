#include "common/mods/mods_session.h"

#include <algorithm>
#include <chrono>

#include "common/resources/resources_session.h"
#include "common/ui/ui_debug_menu.h"
#include "common/ui/ui_mods_window.h"
#include "common/ui/ui_notifications.h"
#if defined(_WIN32)
#include "platform/windows/ui_guard_win32.h"
#endif

namespace gtasamf::mods::session {

namespace {

struct CState {
  CLifecycleBackend m_Lifecycle;
  CGameBackend *m_pBackend = nullptr;
  CLifecycleBackend *m_pCounters =
      nullptr; // the backend's lifecycle part, when it has one
  std::unique_ptr<CModManager> m_Manager;
  std::chrono::steady_clock::time_point m_LastFrame{};
  bool m_bHaveLast = false;
  std::vector<std::string>
      m_ActiveSeen; // 008: the mods whose resources/ counted last time
};

CState &State() {
  static CState s;
  return s;
}

} // namespace

void Start(const CStoragePaths &paths, bool devMode, CGameBackend *pBackend,
           ModLogSink log) {
  CState &s = State();
  if (s.m_Manager)
    return;
#if defined(_WIN32)
  SetNativeGuard(&pc::SehGuard); // native faults in host functions: the
                                 // calling mod's (T038)
#endif
  s.m_pBackend = pBackend ? pBackend : &s.m_Lifecycle;
  s.m_pCounters = dynamic_cast<CLifecycleBackend *>(s.m_pBackend);
  s.m_Manager = std::make_unique<CModManager>(*s.m_pBackend, std::move(log));
  CModManagerConfig cfg;
  cfg.m_Paths = paths;
  cfg.m_bDevMode = devMode;
  if (!s.m_Manager->Start(cfg))
    s.m_Manager.reset();           // MODS state=unavailable was logged
  s.m_ActiveSeen = ActiveModIds(); // 008: what the resource session starts with
  ui::SetModsWindow(
      &ui::DrawSessionModsWindow); // the Mods window shows this session
  ui::SetDebugWindow(&ui::DrawSessionDebugWindow); // and the debug menu (US5)
  ui::SetOverlay(
      &ui::DrawSessionOverlay); // and its notifications, in menus and in play
}

void Stop() {
  CState &s = State();
  if (!s.m_Manager)
    return;
  s.m_Manager->Stop();
  s.m_Manager.reset();
  if (s.m_pCounters) {
    s.m_pCounters->m_bRunning = false;
    s.m_pCounters->m_nFrames = 0;
    s.m_pCounters->m_nTimeMs = 0;
  }
  s.m_pCounters = nullptr;
  s.m_bHaveLast = false;
}

// 008: tells the resource session when the set of running mods changed (a
// toggle, a fault, FR-010)
void ResourcesFollow() {
  CState &s = State();
  if (!s.m_Manager || !resources::session::Started())
    return;
  std::vector<std::string> active = ActiveModIds();
  if (active == s.m_ActiveSeen)
    return;
  s.m_ActiveSeen = active;
  resources::session::ModsChanged(ModResources(), std::move(active));
}

void Frame() {
  CState &s = State();
  if (!s.m_Manager)
    return;
  auto now = std::chrono::steady_clock::now();
  float dt = s.m_bHaveLast
                 ? std::chrono::duration<float>(now - s.m_LastFrame).count()
                 : 0.0f;
  dt = std::clamp(dt, 0.0f,
                  0.25f); // a stall (loading, a breakpoint) isn't one huge step
  s.m_LastFrame = now;
  s.m_bHaveLast = true;
  if (s.m_pCounters) {
    s.m_pCounters->m_bRunning = true;
    ++s.m_pCounters->m_nFrames;
    s.m_pCounters->m_nTimeMs += static_cast<int64_t>(dt * 1000.0f);
  }
  s.m_Manager->Frame(dt);
  ResourcesFollow(); // 008: a mod that faulted this frame drops its resources/
}

void GameEnd() {
  CState &s = State();
  if (!s.m_Manager)
    return;
  if (s.m_pCounters)
    s.m_pCounters->m_bRunning = false;
  s.m_bHaveLast = false;
  s.m_Manager->GameEnd();
}

CModManager *Manager() { return State().m_Manager.get(); }

std::vector<resources::CModResources> ModResources() {
  std::vector<resources::CModResources> out;
  CModManager *pM = State().m_Manager.get();
  if (!pM)
    return out;
  for (const auto &r : pM->Mods()) {
    resources::CModResources res;
    res.m_Id = r->m_Id;
    res.m_Name = r->m_Manifest.m_Ini.m_Name;
    res.m_Author = r->m_Manifest.m_Ini.m_Author;
    res.m_Version = r->m_Manifest.m_Ini.m_Version;
    res.m_Description = r->m_Manifest.m_Ini.m_Description;
    res.m_Resources =
        pM->Config().m_Paths.m_ModsDir / r->m_Folder / "resources";
    out.push_back(std::move(res));
  }
  return out;
}

bool GameRunning() {
  CState &s = State();
  return s.m_pBackend && s.m_pBackend->GameRunning();
}

std::vector<std::string> ActiveModIds() {
  std::vector<std::string> out;
  if (CModManager *pM = State().m_Manager.get())
    for (const auto &r : pM->Mods())
      if (r->m_bEnabled && r->m_State == MOD_STATE_RUNNING)
        out.push_back(r->m_Id);
  return out;
}

} // namespace gtasamf::mods::session
