#include "common/ui/ui_debug_menu.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "common/mods/mods_session.h"
#include "common/ui/ui_mods_window.h"
#include "imgui.h"

namespace gtasamf::ui {

std::vector<CDebugSection> DebugSections(mods::CModManager &manager) {
  std::vector<CDebugSection> sections;
  manager.DebugEntries().ForEach(
      [&](mods::Handle h, mods::OwnerId owner, mods::CDebugEntry &e) {
        const mods::CModRecord *pM = manager.Record(owner);
        if (!pM || pM->m_State != mods::MOD_STATE_RUNNING)
          return;
        auto it = std::find_if(
            sections.begin(), sections.end(),
            [&](const CDebugSection &s) { return s.m_Owner == owner; });
        if (it == sections.end()) {
          CDebugSection s;
          s.m_Owner = owner;
          s.m_Id = pM->m_Id;
          s.m_Name = pM->m_Manifest.m_Ini.m_Name.empty()
                         ? pM->m_Folder
                         : pM->m_Manifest.m_Ini.m_Name;
          sections.push_back(std::move(s));
          it = sections.end() - 1;
        }
        CDebugRow r;
        r.m_Handle = h;
        r.m_Kind = e.m_Kind;
        r.m_Name = e.m_Name;
        r.m_nImin = e.m_nImin;
        r.m_nImax = e.m_nImax;
        r.m_fFmin = e.m_fFmin;
        r.m_fFmax = e.m_fFmax;
        r.m_nCapacity = e.m_nCapacity;
        r.m_nAction = e.m_nAction;
        switch (e.m_Kind) {
        case mods::DEBUG_KIND_I32:
        case mods::DEBUG_KIND_BOOL:
          manager.DebugRead(owner, h, &r.m_nI, 4);
          break;
        case mods::DEBUG_KIND_F32:
          manager.DebugRead(owner, h, &r.m_fF, 4);
          break;
        case mods::DEBUG_KIND_TEXT: {
          std::string buf(e.m_nCapacity, '\0');
          if (manager.DebugRead(owner, h, buf.data(), e.m_nCapacity))
            r.m_Text.assign(buf.c_str());
          break;
        }
        case mods::DEBUG_KIND_ACTION:
          break;
        }
        it->m_Rows.push_back(std::move(r));
      });
  std::sort(sections.begin(), sections.end(),
            [](const CDebugSection &a, const CDebugSection &b) {
              return a.m_Id < b.m_Id;
            });
  return sections;
}

std::vector<CFrameworkRow> FrameworkRows(const mods::CModManager &manager) {
  const std::vector<CModRow> states = ModsRows(manager);
  std::vector<CFrameworkRow> rows;
  for (size_t i = 0; i < manager.Mods().size(); ++i) {
    const mods::CModRecord &m = *manager.Mods()[i];
    const mods::CCallStats &f = m.m_aStats[static_cast<int>(mods::EVENT_FRAME)];
    CFrameworkRow r;
    r.m_Id = m.m_Id;
    r.m_Name = states[i].m_Name;
    r.m_State = states[i].m_State;
    r.m_nFrames = f.m_nCalls;
    r.m_nAvgUs = f.m_nCalls ? f.m_nTotalUs / f.m_nCalls : 0;
    r.m_nMaxUs = f.m_nMaxUs;
    r.m_nFaults = m.m_nFaults;
    rows.push_back(std::move(r));
  }
  return rows;
}

namespace {

const mods::CDebugEntry *Entry(mods::CModManager &manager, mods::OwnerId owner,
                               mods::Handle h) {
  return manager.DebugEntries().Get(owner, h);
}

} // namespace

bool DebugSetI32(mods::CModManager &manager, mods::OwnerId owner,
                 mods::Handle h, int32_t value) {
  const mods::CDebugEntry *pE = Entry(manager, owner, h);
  if (!pE || pE->m_Kind != mods::DEBUG_KIND_I32)
    return false;
  value = std::clamp(value, pE->m_nImin, pE->m_nImax);
  return manager.DebugWrite(owner, h, &value, 4);
}

bool DebugSetF32(mods::CModManager &manager, mods::OwnerId owner,
                 mods::Handle h, float value) {
  const mods::CDebugEntry *pE = Entry(manager, owner, h);
  if (!pE || pE->m_Kind != mods::DEBUG_KIND_F32 || !std::isfinite(value))
    return false;
  value = std::clamp(value, pE->m_fFmin, pE->m_fFmax);
  return manager.DebugWrite(owner, h, &value, 4);
}

bool DebugSetBool(mods::CModManager &manager, mods::OwnerId owner,
                  mods::Handle h, bool value) {
  const mods::CDebugEntry *pE = Entry(manager, owner, h);
  if (!pE || pE->m_Kind != mods::DEBUG_KIND_BOOL)
    return false;
  const int32_t v = value ? 1 : 0;
  return manager.DebugWrite(owner, h, &v, 4);
}

bool DebugSetText(mods::CModManager &manager, mods::OwnerId owner,
                  mods::Handle h, const std::string &value) {
  const mods::CDebugEntry *pE = Entry(manager, owner, h);
  if (!pE || pE->m_Kind != mods::DEBUG_KIND_TEXT || pE->m_nCapacity == 0)
    return false;
  std::string buf(pE->m_nCapacity, '\0');
  std::memcpy(buf.data(), value.data(),
              std::min<size_t>(value.size(), pE->m_nCapacity - 1));
  return manager.DebugWrite(owner, h, buf.data(), pE->m_nCapacity);
}

void DrawDebugWindow(mods::CModManager *pManager, const CUiInfo &info,
                     const std::string &label, CUiRect area) {
  ImGui::SetNextWindowPos(ImVec2(area.m_fX + 340, area.m_fY + 60),
                          ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(560, 420), ImGuiCond_FirstUseEver);
  if (!ImGui::Begin(DEBUG_WINDOW_TITLE)) {
    ImGui::End();
    return;
  }
  ImGui::Text("gtasamf %s", label.c_str());
  if (!info.m_Build.empty())
    ImGui::TextDisabled("%s", info.m_Build.c_str());
  ImGui::Separator();
  if (!pManager || !pManager->Started()) {
    ImGui::TextWrapped("Mods are unavailable in this session.");
    ImGui::End();
    return;
  }

  const std::vector<CDebugSection> sections = DebugSections(*pManager);
  if (sections.empty())
    ImGui::TextDisabled("No running mod has debug entries.");
  for (const CDebugSection &s : sections) {
    ImGui::PushID(s.m_Owner);
    if (ImGui::CollapsingHeader(s.m_Name.c_str(),
                                ImGuiTreeNodeFlags_DefaultOpen)) {
      for (const CDebugRow &r : s.m_Rows) {
        ImGui::PushID(r.m_Handle);
        switch (r.m_Kind) {
        case mods::DEBUG_KIND_I32: {
          int v = r.m_nI;
          if (ImGui::SliderInt(r.m_Name.c_str(), &v, r.m_nImin, r.m_nImax))
            DebugSetI32(*pManager, s.m_Owner, r.m_Handle, v);
          break;
        }
        case mods::DEBUG_KIND_F32: {
          float v = r.m_fF;
          if (ImGui::SliderFloat(r.m_Name.c_str(), &v, r.m_fFmin, r.m_fFmax))
            DebugSetF32(*pManager, s.m_Owner, r.m_Handle, v);
          break;
        }
        case mods::DEBUG_KIND_BOOL: {
          bool v = r.m_nI != 0;
          if (ImGui::Checkbox(r.m_Name.c_str(), &v))
            DebugSetBool(*pManager, s.m_Owner, r.m_Handle, v);
          break;
        }
        case mods::DEBUG_KIND_TEXT: {
          std::string buf = r.m_Text;
          buf.resize(std::max<size_t>(r.m_nCapacity, 1), '\0');
          if (ImGui::InputText(r.m_Name.c_str(), buf.data(), buf.size()))
            DebugSetText(*pManager, s.m_Owner, r.m_Handle,
                         std::string(buf.c_str()));
          break;
        }
        case mods::DEBUG_KIND_ACTION:
          if (ImGui::Button(r.m_Name.c_str()))
            pManager->DebugAction(s.m_Owner, r.m_nAction);
          break;
        }
        ImGui::PopID();
      }
    }
    ImGui::PopID();
  }

  // the framework's own state (FR-020)
  if (ImGui::CollapsingHeader("gtasamf", ImGuiTreeNodeFlags_DefaultOpen) &&
      ImGui::BeginTable("framework", 5,
                        ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
    ImGui::TableSetupColumn("Mod");
    ImGui::TableSetupColumn("State");
    ImGui::TableSetupColumn("Frames", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Per frame (avg / max)",
                            ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Faults", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableHeadersRow();
    for (const CFrameworkRow &r : FrameworkRows(*pManager)) {
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.m_Name.c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.m_State.c_str());
      ImGui::TableNextColumn();
      ImGui::Text("%llu", static_cast<unsigned long long>(r.m_nFrames));
      ImGui::TableNextColumn();
      ImGui::Text("%llu / %llu us", static_cast<unsigned long long>(r.m_nAvgUs),
                  static_cast<unsigned long long>(r.m_nMaxUs));
      ImGui::TableNextColumn();
      ImGui::Text("%u", r.m_nFaults);
    }
    ImGui::EndTable();
  }
  ImGui::End();
}

void DrawSessionDebugWindow(const CUiInfo &info, const std::string &label,
                            CUiRect area) {
  DrawDebugWindow(mods::session::Manager(), info, label, area);
}

} // namespace gtasamf::ui
