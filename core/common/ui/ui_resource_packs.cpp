// Spec 008: the Resource packs page (contracts/window.md).
#include "common/ui/ui_resource_packs.h"
#include "common/resources/path_text.h"

#include <algorithm>

#include "common/resources/resources_session.h"
#include "imgui.h"

namespace gtasamf::ui {

std::vector<PackRow> pack_rows(const resources::Index* index)
{
    std::vector<PackRow> rows;
    if (!index) return rows;
    for (std::size_t e = 0; e < index->entries.size(); ++e) {
        const resources::Entry& en = index->entries[e];
        const resources::EntryState& st = index->state[e];
        PackRow r;
        r.id = en.id;
        r.name = en.name;
        r.folder = resources::utf8(en.folder.filename());
        if (en.is_mod) r.folder = "mods/" + resources::utf8(en.folder.parent_path().filename()) + "/resources";
        if (en.is_modloader) r.folder = "modloader/" + resources::utf8(en.folder.filename());
        r.is_modloader = en.is_modloader;
        r.not_served = en.not_served;
        r.author = en.author;
        r.version = en.version;
        r.description = en.description;
        r.is_mod = en.is_mod;
        r.on = st.enabled;
        r.files = st.files;
        r.in_use = st.in_use;
        r.overridden = st.overridden;
        for (const resources::Problem& p : en.problems) r.problems.push_back(p.file + ": " + p.problem);
        rows.push_back(std::move(r));
    }
    return rows;
}

std::vector<resources::ListItem> move_item(std::vector<resources::ListItem> order, std::size_t i, int delta)
{
    if (i >= order.size() || delta == 0) return order;
    const long target = std::clamp(long(i) + delta, 0L, long(order.size()) - 1);
    resources::ListItem item = order[i];
    order.erase(order.begin() + long(i));
    order.insert(order.begin() + target, item);
    return order;
}

std::vector<resources::ListItem> toggle_item(std::vector<resources::ListItem> order, std::size_t i, bool on)
{
    if (i < order.size()) order[i].enabled = on;
    return order;
}

void draw_resource_packs_page(bool in_game)
{
    namespace rs = resources::session;
    if (!rs::started()) {
        ImGui::TextWrapped("Resource packs are unavailable in this session.");
        return;
    }
    const rs::Kinds k = rs::kinds();
    auto kind = [](const char* name, bool on) {
        ImGui::SameLine();
        if (on) ImGui::TextUnformatted(name);
        else ImGui::TextDisabled("%s (unavailable)", name);
    };
    ImGui::TextUnformatted("Serves:");
    kind("models and textures in archives", k.archives);
    kind("loose textures", k.loose);
    kind("sounds", k.sounds);
    kind("radio tracks", k.tracks);
    if (!k.unavailable.empty() && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", k.unavailable.c_str());

    const std::vector<PackRow> rows = pack_rows(rs::index());
    std::vector<resources::ListItem> order = rs::order();
    if (rows.empty()) {
        ImGui::TextWrapped("No resource packs. Put pack folders in:");
        ImGui::TextWrapped("%s", resources::utf8(rs::packs_dir()).c_str());
        return;
    }
    ImGui::TextDisabled("Highest priority first: where two packs have the same file, the higher one's is used.");
    std::vector<resources::ListItem> changed;
    if (ImGui::BeginTable("packs", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Pack", ImGuiTableColumnFlags_WidthStretch, 1.4f);
        ImGui::TableSetupColumn("Files", ImGuiTableColumnFlags_WidthStretch, 1.6f);
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < rows.size() && i < order.size(); ++i) {
            const PackRow& r = rows[i];
            ImGui::PushID(static_cast<int>(i));
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            bool on = r.on;
            if (ImGui::Checkbox("##on", &on)) changed = toggle_item(order, i, on);
            ImGui::TableNextColumn();
            ImGui::BeginDisabled(i == 0);
            if (ImGui::ArrowButton("##up", ImGuiDir_Up)) changed = move_item(order, i, -1);
            ImGui::EndDisabled();
            ImGui::SameLine();
            ImGui::BeginDisabled(i + 1 == rows.size());
            if (ImGui::ArrowButton("##down", ImGuiDir_Down)) changed = move_item(order, i, +1);
            ImGui::EndDisabled();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(r.name.c_str());
            if (r.is_mod) {
                ImGui::SameLine();
                ImGui::TextDisabled("(mod)");
            }
            if (r.is_modloader) {
                ImGui::SameLine();
                ImGui::TextDisabled("(modloader)");
            }
            if (!r.problems.empty()) {
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "(!)");
                if (ImGui::IsItemHovered()) {
                    std::string tip;
                    for (const std::string& p : r.problems) tip += p + "\n";
                    ImGui::SetTooltip("%s", tip.c_str());
                }
            }
            ImGui::TextDisabled("%s", r.folder.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%zu files, %zu overridden by packs above", r.files, r.overridden.size());
            if (r.not_served)
                ImGui::TextDisabled("%zu other files (scripts, data files...) aren't served: gtasamf serves models, textures and audio", r.not_served);
            if (!r.overridden.empty() && ImGui::TreeNode("overridden")) {
                for (const std::string& key : r.overridden) ImGui::BulletText("%s", key.c_str());
                ImGui::TreePop();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (!changed.empty()) rs::set_order(changed, in_game); // saved at once
    const std::string note = rs::change_note();
    if (!note.empty()) ImGui::TextWrapped("%s", note.c_str());
}

} // namespace gtasamf::ui
