// Spec 008: the Resource packs page (contracts/window.md).
#include "common/ui/ui_resource_packs.h"
#include "common/resources/path_text.h"

#include <algorithm>

#include "common/resources/resources_session.h"
#include "imgui.h"

namespace gtasamf::ui {

std::vector<CPackRow> PackRows(const resources::CIndex *pIndex) {
  std::vector<CPackRow> rows;
  if (!pIndex)
    return rows;
  for (size_t e = 0; e < pIndex->m_Entries.size(); ++e) {
    const resources::CEntry &en = pIndex->m_Entries[e];
    const resources::CEntryState &st = pIndex->m_State[e];
    CPackRow r;
    r.m_Id = en.m_Id;
    r.m_Name = en.m_Name;
    r.m_Folder = resources::Utf8(en.m_Folder.filename());
    if (en.m_bIsMod)
      r.m_Folder = "mods/" +
                   resources::Utf8(en.m_Folder.parent_path().filename()) +
                   "/resources";
    if (en.m_bIsModloader)
      r.m_Folder = "modloader/" + resources::Utf8(en.m_Folder.filename());
    r.m_bIsModloader = en.m_bIsModloader;
    r.m_nNotServed = en.m_nNotServed;
    r.m_Author = en.m_Author;
    r.m_Version = en.m_Version;
    r.m_Description = en.m_Description;
    r.m_bIsMod = en.m_bIsMod;
    r.m_bOn = st.m_bEnabled;
    r.m_nFiles = st.m_nFiles;
    r.m_nInUse = st.m_nInUse;
    r.m_Overridden = st.m_Overridden;
    r.m_Refused = resources::session::RefusedReason(en.m_Id);
    r.m_Data = resources::session::DataFiles(en.m_Id);
    for (const resources::CProblem &p : en.m_Problems)
      r.m_Problems.push_back(p.m_File + ": " + p.m_Problem);
    rows.push_back(std::move(r));
  }
  return rows;
}

std::vector<resources::CListItem>
MoveItem(std::vector<resources::CListItem> order, size_t i, int delta) {
  if (i >= order.size() || delta == 0)
    return order;
  const long target = std::clamp(long(i) + delta, 0L, long(order.size()) - 1);
  resources::CListItem item = order[i];
  order.erase(order.begin() + long(i));
  order.insert(order.begin() + target, item);
  return order;
}

std::vector<resources::CListItem>
ToggleItem(std::vector<resources::CListItem> order, size_t i, bool on) {
  if (i < order.size())
    order[i].m_bEnabled = on;
  return order;
}

void DrawResourcePacksPage(bool inGame) {
  namespace rs = resources::session;
  if (!rs::Started()) {
    ImGui::TextWrapped("Resource packs are unavailable in this session.");
    return;
  }
  const rs::CKinds k = rs::Kinds();
  auto kind = [](const char *pName, bool on) {
    ImGui::SameLine();
    if (on)
      ImGui::TextUnformatted(pName);
    else
      ImGui::TextDisabled("%s (unavailable)", pName);
  };
  ImGui::TextUnformatted("Serves:");
  kind("models and textures in archives", k.m_bArchives);
  kind("loose textures", k.m_bLoose);
  kind("sounds", k.m_bSounds);
  kind("radio tracks", k.m_bTracks);
  if (!k.m_Unavailable.empty() && ImGui::IsItemHovered())
    ImGui::SetTooltip("%s", k.m_Unavailable.c_str());

  const std::vector<CPackRow> rows = PackRows(rs::Index());
  std::vector<resources::CListItem> order = rs::Order();
  if (rows.empty()) {
    ImGui::TextWrapped("No resource packs. Put pack folders in:");
    ImGui::TextWrapped("%s", resources::Utf8(rs::PacksDir()).c_str());
    return;
  }
  ImGui::TextDisabled("Highest priority first: where two packs have the same "
                      "file, the higher one's is used.");
  std::vector<resources::CListItem> changed;
  if (ImGui::BeginTable("packs", 4,
                        ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                            ImGuiTableFlags_SizingStretchSame)) {
    ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Pack", ImGuiTableColumnFlags_WidthStretch, 1.4f);
    ImGui::TableSetupColumn("Files", ImGuiTableColumnFlags_WidthStretch, 1.6f);
    ImGui::TableHeadersRow();
    for (size_t i = 0; i < rows.size() && i < order.size(); ++i) {
      const CPackRow &r = rows[i];
      ImGui::PushID(static_cast<int>(i));
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      bool on = r.m_bOn;
      if (ImGui::Checkbox("##on", &on))
        changed = ToggleItem(order, i, on);
      ImGui::TableNextColumn();
      ImGui::BeginDisabled(i == 0);
      if (ImGui::ArrowButton("##up", ImGuiDir_Up))
        changed = MoveItem(order, i, -1);
      ImGui::EndDisabled();
      ImGui::SameLine();
      ImGui::BeginDisabled(i + 1 == rows.size());
      if (ImGui::ArrowButton("##down", ImGuiDir_Down))
        changed = MoveItem(order, i, +1);
      ImGui::EndDisabled();
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.m_Name.c_str());
      if (r.m_bIsMod) {
        ImGui::SameLine();
        ImGui::TextDisabled("(mod)");
      }
      if (r.m_bIsModloader) {
        ImGui::SameLine();
        ImGui::TextDisabled("(modloader)");
      }
      if (!r.m_Problems.empty()) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "(!)");
        if (ImGui::IsItemHovered()) {
          std::string tip;
          for (const std::string &p : r.m_Problems)
            tip += p + "\n";
          ImGui::SetTooltip("%s", tip.c_str());
        }
      }
      ImGui::TextDisabled("%s", r.m_Folder.c_str());
      if (!r.m_Refused.empty())
        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.4f, 1.0f),
                           "Not used this start: %s", r.m_Refused.c_str());
      ImGui::TableNextColumn();
      ImGui::Text("%zu files, %zu overridden by packs above", r.m_nFiles,
                  r.m_Overridden.size());
      if (r.m_nNotServed)
        ImGui::TextDisabled("%zu other files (scripts, plugins, readmes...) "
                            "aren't served",
                            r.m_nNotServed);
      if (!r.m_Data.empty() && ImGui::TreeNode("data files")) {
        // as the start set them (spec 009): data files change at the next
        // start
        for (const resources::session::CDataFileState &d : r.m_Data) {
          const std::string name = d.m_Key.substr(d.m_Key.find('|') + 1);
          if (d.m_nDropped)
            ImGui::BulletText("%s: %s, drops %zu of the game's records",
                              name.c_str(), d.m_State.c_str(), d.m_nDropped);
          else
            ImGui::BulletText("%s: %s", name.c_str(), d.m_State.c_str());
        }
        ImGui::TreePop();
      }
      if (!r.m_Overridden.empty() && ImGui::TreeNode("overridden")) {
        for (const std::string &key : r.m_Overridden)
          ImGui::BulletText("%s", key.c_str());
        ImGui::TreePop();
      }
      ImGui::PopID();
    }
    ImGui::EndTable();
  }
  if (!changed.empty())
    rs::SetOrder(changed, inGame); // saved at once
  const std::string note = rs::ChangeNote();
  if (!note.empty())
    ImGui::TextWrapped("%s", note.c_str());
}

std::vector<resources::session::CMissingItem>
SortedMissing(std::vector<resources::session::CMissingItem> items) {
  std::stable_sort(items.begin(), items.end(),
                   [](const resources::session::CMissingItem &a,
                      const resources::session::CMissingItem &b) {
                     return a.m_Kind != b.m_Kind ? a.m_Kind < b.m_Kind
                                                 : a.m_Name < b.m_Name;
                   });
  return items;
}

void DrawSaveMissingPage() {
  const auto items = SortedMissing(resources::session::Missing());
  ImGui::TextWrapped(
      "The last save names these, but no installed pack or mod has them, so "
      "the game hides them. They stay in the save: reinstall or turn on what "
      "provided them and they come back.");
  ImGui::Separator();
  if (ImGui::BeginTable("missing", 4,
                        ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH |
                            ImGuiTableFlags_ScrollY)) {
    ImGui::TableSetupColumn("Kind", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableSetupColumn("Where", ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableSetupColumn("Last provided by",
                            ImGuiTableColumnFlags_WidthStretch, 1.4f);
    ImGui::TableHeadersRow();
    for (const resources::session::CMissingItem &m : items) {
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(m.m_Kind.c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(m.m_Name.c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(m.m_Where.c_str());
      ImGui::TableNextColumn();
      if (m.m_LastProvider)
        ImGui::TextUnformatted(m.m_LastProvider->m_Name.c_str());
      else
        ImGui::TextDisabled("not known");
    }
    ImGui::EndTable();
  }
}

} // namespace gtasamf::ui
