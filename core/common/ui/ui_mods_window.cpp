#include "common/ui/ui_mods_window.h"

#include <algorithm>

#include "common/mods/mod_manager.h"
#include "common/mods/mods_session.h"
#include "common/ui/ui_notifications.h"
#include "common/ui/ui_resource_packs.h"
#include "imgui.h"

namespace gtasamf::ui {

namespace {

const char *KindText(mods::eModKind k) {
  switch (k) {
  case mods::MOD_KIND_COMPILED:
    return "compiled";
  case mods::MOD_KIND_LUA:
    return "Lua";
  case mods::MOD_KIND_JAVA_SCRIPT:
    return "JavaScript";
  }
  return "?";
}

std::string Utf8(const std::filesystem::path &p) {
  auto u = p.u8string();
  return std::string(u.begin(), u.end());
}

} // namespace

std::vector<CModRow> ModsRows(const mods::CModManager &manager) {
  std::vector<CModRow> rows;
  for (const auto &m : manager.Mods()) {
    CModRow r;
    r.m_Id = m->m_Id;
    const bool checkFailed =
        m->m_State == mods::MOD_STATE_FAILED && m->m_nFaults == 0;
    r.m_Name = m->m_Manifest.m_Ini.m_Name.empty() ? m->m_Folder
                                                  : m->m_Manifest.m_Ini.m_Name;
    r.m_Author = m->m_Manifest.m_Ini.m_Author;
    r.m_Version = m->m_Manifest.m_Ini.m_Version;
    r.m_Description = m->m_Manifest.m_Ini.m_Description;
    r.m_Kind = checkFailed ? "" : KindText(m->m_Manifest.m_Kind);
    r.m_bLoose =
        m->m_Manifest.m_bLoose && m->m_State == mods::MOD_STATE_RUNNING;
    r.m_bCanToggle = !checkFailed;
    r.m_bOn = m->m_State == mods::MOD_STATE_RUNNING;
    switch (m->m_State) {
    case mods::MOD_STATE_RUNNING:
      r.m_State = "running";
      break;
    case mods::MOD_STATE_DISABLED:
    case mods::MOD_STATE_CHECKED:
      r.m_State = "off";
      break;
    case mods::MOD_STATE_FAILED:
      r.m_State =
          (checkFailed ? "failed: " : "stopped after a fault: ") + m->m_Failure;
      break;
    }
    rows.push_back(std::move(r));
  }
  return rows;
}

void DrawModsWindow(mods::CModManager *pManager, const CUiInfo &info,
                    const std::string &label, CUiRect area) {
  ImGui::SetNextWindowPos(ImVec2(area.m_fX + 320, area.m_fY + 20),
                          ImGuiCond_FirstUseEver); // beside the window list
  ImGui::SetNextWindowSize(ImVec2(800, 480), ImGuiCond_FirstUseEver);
  if (!ImGui::Begin(MODS_WINDOW_TITLE)) {
    ImGui::End();
    return;
  }
  ImGui::Text("gtasamf %s", label.c_str());
  if (!info.m_Build.empty())
    ImGui::TextDisabled("%s", info.m_Build.c_str());
  ImGui::Separator();
  // 008: two tabs, the mods and the resource packs
  if (!ImGui::BeginTabBar("top")) {
    ImGui::End();
    return;
  }
  if (ImGui::BeginTabItem("Resource packs", nullptr,
                          ImGuiTabItemFlags_Trailing)) { // after Mods
    DrawResourcePacksPage(mods::session::GameRunning());
    ImGui::EndTabItem();
  }
  // what the last load hid (sa_modern's dynamic model ids): only when there's
  // something
  if (const size_t missing = resources::session::Missing().size()) {
    const std::string tab =
        "Missing from this save (" + std::to_string(missing) + ")###missing";
    if (ImGui::BeginTabItem(tab.c_str(), nullptr, ImGuiTabItemFlags_Trailing)) {
      DrawSaveMissingPage();
      ImGui::EndTabItem();
    }
  }
  if (!ImGui::BeginTabItem("Mods")) {
    ImGui::EndTabBar();
    ImGui::End();
    return;
  }
  if (!pManager || !pManager->Started()) {
    ImGui::TextWrapped("Mods are unavailable in this session.");
    ImGui::EndTabItem();
    ImGui::EndTabBar();
    ImGui::End();
    return;
  }
  if (pManager->Config().m_bDevMode)
    ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f),
                       "Developer mode: scripts in a mod's src/ folder are "
                       "used instead of its packed ones.");

  const std::vector<CModRow> rows = ModsRows(*pManager);
  if (rows.empty()) {
    ImGui::TextWrapped("No mods found. Put each mod's folder in:");
    ImGui::TextWrapped("%s",
                       Utf8(pManager->Config().m_Paths.m_ModsDir).c_str());
  } else if (ImGui::BeginTable("mods", 6,
                               ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                   ImGuiTableFlags_SizingStretchSame)) {
    ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, 1.2f);
    ImGui::TableSetupColumn("Author", ImGuiTableColumnFlags_WidthStretch, 0.9f);
    ImGui::TableSetupColumn("Version", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Kind", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("State and description",
                            ImGuiTableColumnFlags_WidthStretch, 2.6f);
    ImGui::TableHeadersRow();
    for (size_t i = 0; i < rows.size(); ++i) {
      const CModRow &r = rows[i];
      ImGui::PushID(static_cast<int>(i));
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      bool on = r.m_bOn;
      ImGui::BeginDisabled(!r.m_bCanToggle);
      if (ImGui::Checkbox("##on", &on)) {
        pManager->SetEnabled(r.m_Id, on); // at once (research R12)
        mods::session::ResourcesFollow(); // 008: its resources/ too
      }
      ImGui::EndDisabled();
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.m_Name.c_str());
      if (r.m_bLoose) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "(loose scripts)");
      }
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.m_Author.c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.m_Version.c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.m_Kind.c_str());
      ImGui::TableNextColumn();
      if (r.m_State == "running")
        ImGui::TextUnformatted("running");
      else if (r.m_State == "off")
        ImGui::TextDisabled("off");
      else
        ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.4f, 1.0f), "%s",
                           r.m_State.c_str());
      if (!r.m_Description.empty())
        ImGui::TextWrapped("%s", r.m_Description.c_str());
      ImGui::PopID();
    }
    ImGui::EndTable();
  }

  // the mods' pages (US4), a tab each
  bool any = false;
  pManager->Pages().ForEach(
      [&](mods::Handle, mods::OwnerId, mods::CPage &) { any = true; });
  if (any && ImGui::BeginTabBar("pages")) {
    pManager->Pages().ForEach([&](mods::Handle h, mods::OwnerId owner,
                                  mods::CPage &p) {
      ImGui::PushID(h);
      if (ImGui::BeginTabItem(p.m_Title.c_str())) {
        for (const mods::CPageItem &it : p.m_Items) {
          if (it.m_nKind == 2) {
            ImGui::Separator();
            continue;
          }
          ImTextureRef tex;
          ImVec2 size;
          if (it.m_nKind == 1 &&
              ModTexture(*pManager, owner, it.m_Texture, &tex, &size)) {
            const float side = ImGui::GetTextLineHeight() * 1.5f;
            ImGui::Image(tex,
                         ImVec2(side * size.x / std::max(1.0f, size.y), side));
            ImGui::SameLine();
          }
          ImGui::TextWrapped("%s", it.m_Text.c_str());
        }
        ImGui::EndTabItem();
      }
      ImGui::PopID();
    });
    ImGui::EndTabBar();
  }
  ImGui::EndTabItem();
  ImGui::EndTabBar();
  ImGui::End();
}

void DrawSessionModsWindow(const CUiInfo &info, const std::string &label,
                           CUiRect area) {
  DrawModsWindow(mods::session::Manager(), info, label, area);
}

} // namespace gtasamf::ui
