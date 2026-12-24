#include "common/ui/ui_mockup_mods.h"

#include "common/ui/ui.h"
#include "imgui.h"

namespace gtasamf::ui {

MockupMods::MockupMods()
    : mods_{
          {"Better Traffic", "example-author", "1.2.0",
           "Denser, more varied traffic on every island.", true},
          {"Classic HUD", "someone-else", "0.9.1", "The radar and HUD as they looked in 2004.", true},
          {"Photo Mode", "a-third-person", "2.0.0", "Freeze the game and move the camera freely.",
           false},
          {"Weather Control", "example-author", "0.4.3", "Pick the weather from a menu.", false},
      }
{
}

void MockupMods::toggle(std::size_t i)
{
    if (i < mods_.size()) mods_[i].enabled = !mods_[i].enabled;
}

void MockupMods::draw(const UiInfo& info, const std::string& label, float origin_x, float origin_y)
{
    ImGui::SetNextWindowPos(ImVec2(origin_x + 320, origin_y + 20), ImGuiCond_FirstUseEver); // beside the window list
    ImGui::SetNextWindowSize(ImVec2(620, 300), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin(kTitle)) {
        ImGui::End();
        return;
    }
    ImGui::Text("gtasamf %s", label.c_str());
    if (!info.build.empty()) ImGui::TextDisabled("%s", info.build.c_str());
    ImGui::Separator();
    ImGui::TextWrapped("%s", kPreviewNote);
    ImGui::Spacing();
    if (ImGui::BeginTable("mods", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                         ImGuiTableFlags_SizingStretchSame)) {
        // explicit weights: SizingStretchProp weighs by last frame's widths, 0/0 on the first one
        ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, 1.2f);
        ImGui::TableSetupColumn("Author", ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableSetupColumn("Version", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Description", ImGuiTableColumnFlags_WidthStretch, 2.6f);
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < mods_.size(); ++i) {
            MockMod& m = mods_[i];
            ImGui::PushID(static_cast<int>(i));
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Checkbox("##on", &m.enabled);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(m.name.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(m.author.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(m.version.c_str());
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", m.description.c_str());
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::End();
}

} // namespace gtasamf::ui
