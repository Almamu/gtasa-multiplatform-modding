#include "common/ui/ui_notifications.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>

#include "common/mods/mod_manager.h"
#include "common/mods/mods_session.h"
#include "imgui_internal.h"

namespace gtasamf::ui {

namespace {

struct CCached {
  mods::OwnerId m_Owner;
  mods::Handle m_Handle;
  const mods::CTexture *m_pSource; // to notice a slot reused by another texture
  std::unique_ptr<ImTextureData> m_Tex;
  bool m_bDying = false;
};

std::vector<CCached> &Cache() {
  static std::vector<CCached> c;
  return c;
}

} // namespace

bool ModTexture(mods::CModManager &manager, mods::OwnerId owner, mods::Handle h,
                ImTextureRef *pOut, ImVec2 *pSize) {
  mods::CTexture *pT = manager.Textures().Get(owner, h);
  if (!pT || pT->m_Rgba.empty())
    return false;
  for (CCached &c : Cache())
    if (!c.m_bDying && c.m_Owner == owner && c.m_Handle == h &&
        c.m_pSource == pT) {
      *pOut = c.m_Tex->GetTexRef();
      *pSize = ImVec2(static_cast<float>(pT->m_nWidth),
                      static_cast<float>(pT->m_nHeight));
      return true;
    }
  CCached c{owner, h, pT, std::make_unique<ImTextureData>(), false};
  c.m_Tex->Create(ImTextureFormat_RGBA32, pT->m_nWidth, pT->m_nHeight);
  std::memcpy(c.m_Tex->GetPixels(), pT->m_Rgba.data(), pT->m_Rgba.size());
  c.m_Tex->Status = ImTextureStatus_WantCreate;
  ImGui::RegisterUserTexture(c.m_Tex.get());
  *pOut = c.m_Tex->GetTexRef();
  *pSize = ImVec2(static_cast<float>(pT->m_nWidth),
                  static_cast<float>(pT->m_nHeight));
  Cache().push_back(std::move(c));
  return true;
}

void CollectModTextures(mods::CModManager *pManager) {
  auto &all = Cache();
  for (auto it = all.begin(); it != all.end();) {
    if (!it->m_bDying) {
      mods::CTexture *pT =
          pManager ? pManager->Textures().Get(it->m_Owner, it->m_Handle)
                   : nullptr;
      if (pT == it->m_pSource && pT) {
        ++it;
        continue;
      }
      it->m_bDying = true;
      if (it->m_Tex->Status == ImTextureStatus_OK)
        it->m_Tex->Status = ImTextureStatus_WantDestroy;
    }
    // the renderer destroys the raster at the next render; never created:
    // nothing to destroy
    if (it->m_Tex->Status == ImTextureStatus_Destroyed ||
        it->m_Tex->Status == ImTextureStatus_WantCreate) {
      ImGui::UnregisterUserTexture(it->m_Tex.get());
      it = all.erase(it);
    } else {
      ++it;
    }
  }
}

void UpdateToasts(mods::CModManager &manager) {
  auto &q = manager.Notifications();
  const int64_t now = manager.NowMs();
  for (auto it = q.begin(); it != q.end();)
    if (it->m_nUntilMs != 0 && it->m_nUntilMs <= now)
      it = q.erase(it);
    else
      ++it;
  int showing = 0;
  for (mods::CNotification &n : q) {
    if (showing >= VISIBLE_TOASTS)
      break;
    if (n.m_nUntilMs == 0)
      n.m_nUntilMs = now + static_cast<int64_t>(n.m_fSeconds * 1000.0f);
    ++showing;
  }
}

void DrawSessionOverlay(CUiRect screen, bool inMenu) {
  (void)inMenu;
  mods::CModManager *pManager = mods::session::Manager();
  CollectModTextures(pManager);
  if (!pManager)
    return;
  UpdateToasts(*pManager);
  const float scale = std::max(1.0f, screen.m_fH / 1080.0f);
  const float margin = 16.0f * scale, width = 420.0f * scale;
  // below the game's HUD (weapon, clock, money and wanted stars fill the top
  // right fifth)
  float y = screen.m_fY + screen.m_fH * 0.22f;
  int i = 0;
  for (const mods::CNotification &n : pManager->Notifications()) {
    if (n.m_nUntilMs == 0 || i >= VISIBLE_TOASTS)
      break;
    const mods::CModRecord *pM = pManager->Record(n.m_Owner);
    ImGui::SetNextWindowPos(ImVec2(screen.m_fX + screen.m_fW - margin, y),
                            ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::SetNextWindowSizeConstraints(ImVec2(width, 0),
                                        ImVec2(width, screen.m_fH / 3));
    ImGui::SetNextWindowBgAlpha(0.80f);
    char id[32];
    std::snprintf(id, sizeof id, "##toast%d", i++);
    if (ImGui::Begin(id, nullptr,
                     ImGuiWindowFlags_NoDecoration |
                         ImGuiWindowFlags_AlwaysAutoResize |
                         ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoNav |
                         ImGuiWindowFlags_NoFocusOnAppearing |
                         ImGuiWindowFlags_NoSavedSettings)) {
      ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase *
                                   1.5f); // readable over the game
      ImTextureRef tex;
      ImVec2 size;
      if (n.m_Texture && pManager->Textures().Get(n.m_Owner, n.m_Texture) &&
          ModTexture(*pManager, n.m_Owner, n.m_Texture, &tex, &size)) {
        const float side = 40.0f * scale;
        ImGui::Image(tex, ImVec2(side, side * size.y / std::max(1.0f, size.x)));
        ImGui::SameLine();
      }
      ImGui::BeginGroup();
      if (pM)
        ImGui::TextDisabled("%s", pM->m_Manifest.m_Ini.m_Name.c_str());
      ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + width - 80.0f * scale);
      ImGui::TextUnformatted(n.m_Text.c_str());
      ImGui::PopTextWrapPos();
      ImGui::EndGroup();
      y += ImGui::GetWindowHeight() + 8.0f * scale;
      ImGui::PopFont();
    }
    ImGui::End();
  }
}

} // namespace gtasamf::ui
