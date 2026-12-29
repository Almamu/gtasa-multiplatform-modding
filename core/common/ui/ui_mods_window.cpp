#include "common/ui/ui_mods_window.h"

#include <algorithm>

#include "common/mods/mod_manager.h"
#include "common/mods/mods_session.h"
#include "common/ui/ui_notifications.h"
#include "common/ui/ui_resource_packs.h"
#include "imgui.h"

namespace gtasamf::ui {

namespace {

const char* kind_text(mods::ModKind k)
{
    switch (k) {
    case mods::ModKind::Compiled: return "compiled";
    case mods::ModKind::Lua: return "Lua";
    case mods::ModKind::JavaScript: return "JavaScript";
    }
    return "?";
}

std::string utf8(const std::filesystem::path& p)
{
    auto u = p.u8string();
    return std::string(u.begin(), u.end());
}

} // namespace

std::vector<ModRow> mods_rows(const mods::ModManager& manager)
{
    std::vector<ModRow> rows;
    for (const auto& m : manager.mods()) {
        ModRow r;
        r.id = m->id;
        const bool check_failed = m->state == mods::ModState::Failed && m->faults == 0;
        r.name = m->manifest.ini.name.empty() ? m->folder : m->manifest.ini.name;
        r.author = m->manifest.ini.author;
        r.version = m->manifest.ini.version;
        r.description = m->manifest.ini.description;
        r.kind = check_failed ? "" : kind_text(m->manifest.kind);
        r.loose = m->manifest.loose && m->state == mods::ModState::Running;
        r.can_toggle = !check_failed;
        r.on = m->state == mods::ModState::Running;
        switch (m->state) {
        case mods::ModState::Running: r.state = "running"; break;
        case mods::ModState::Disabled:
        case mods::ModState::Checked: r.state = "off"; break;
        case mods::ModState::Failed:
            r.state = (check_failed ? "failed: " : "stopped after a fault: ") + m->failure;
            break;
        }
        rows.push_back(std::move(r));
    }
    return rows;
}

void draw_mods_window(mods::ModManager* manager, const UiInfo& info, const std::string& label, UiRect area)
{
    ImGui::SetNextWindowPos(ImVec2(area.x + 320, area.y + 20), ImGuiCond_FirstUseEver); // beside the window list
    ImGui::SetNextWindowSize(ImVec2(800, 480), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin(kModsWindowTitle)) {
        ImGui::End();
        return;
    }
    ImGui::Text("gtasamf %s", label.c_str());
    if (!info.build.empty()) ImGui::TextDisabled("%s", info.build.c_str());
    ImGui::Separator();
    // 008: two tabs, the mods and the resource packs
    if (!ImGui::BeginTabBar("top")) {
        ImGui::End();
        return;
    }
    if (ImGui::BeginTabItem("Resource packs", nullptr, ImGuiTabItemFlags_Trailing)) { // after Mods
        draw_resource_packs_page(mods::session::game_running());
        ImGui::EndTabItem();
    }
    if (!ImGui::BeginTabItem("Mods")) {
        ImGui::EndTabBar();
        ImGui::End();
        return;
    }
    if (!manager || !manager->started()) {
        ImGui::TextWrapped("Mods are unavailable in this session.");
        ImGui::EndTabItem();
        ImGui::EndTabBar();
        ImGui::End();
        return;
    }
    if (manager->config().dev_mode)
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f),
                           "Developer mode: scripts in a mod's src/ folder are used instead of its packed ones.");

    const std::vector<ModRow> rows = mods_rows(*manager);
    if (rows.empty()) {
        ImGui::TextWrapped("No mods found. Put each mod's folder in:");
        ImGui::TextWrapped("%s", utf8(manager->config().paths.mods_dir).c_str());
    } else if (ImGui::BeginTable("mods", 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                                ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, 1.2f);
        ImGui::TableSetupColumn("Author", ImGuiTableColumnFlags_WidthStretch, 0.9f);
        ImGui::TableSetupColumn("Version", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Kind", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("State and description", ImGuiTableColumnFlags_WidthStretch, 2.6f);
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < rows.size(); ++i) {
            const ModRow& r = rows[i];
            ImGui::PushID(static_cast<int>(i));
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            bool on = r.on;
            ImGui::BeginDisabled(!r.can_toggle);
            if (ImGui::Checkbox("##on", &on)) {
                manager->set_enabled(r.id, on); // at once (research R12)
                mods::session::resources_follow(); // 008: its resources/ too
            }
            ImGui::EndDisabled();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(r.name.c_str());
            if (r.loose) {
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "(loose scripts)");
            }
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(r.author.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(r.version.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(r.kind.c_str());
            ImGui::TableNextColumn();
            if (r.state == "running") ImGui::TextUnformatted("running");
            else if (r.state == "off") ImGui::TextDisabled("off");
            else ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.4f, 1.0f), "%s", r.state.c_str());
            if (!r.description.empty()) ImGui::TextWrapped("%s", r.description.c_str());
            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    // the mods' pages (US4), a tab each
    bool any = false;
    manager->pages().for_each([&](mods::Handle, mods::OwnerId, mods::Page&) { any = true; });
    if (any && ImGui::BeginTabBar("pages")) {
        manager->pages().for_each([&](mods::Handle h, mods::OwnerId owner, mods::Page& p) {
            ImGui::PushID(h);
            if (ImGui::BeginTabItem(p.title.c_str())) {
                for (const mods::PageItem& it : p.items) {
                    if (it.kind == 2) {
                        ImGui::Separator();
                        continue;
                    }
                    ImTextureRef tex;
                    ImVec2 size;
                    if (it.kind == 1 && mod_texture(*manager, owner, it.texture, &tex, &size)) {
                        const float side = ImGui::GetTextLineHeight() * 1.5f;
                        ImGui::Image(tex, ImVec2(side * size.x / std::max(1.0f, size.y), side));
                        ImGui::SameLine();
                    }
                    ImGui::TextWrapped("%s", it.text.c_str());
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

void draw_session_mods_window(const UiInfo& info, const std::string& label, UiRect area)
{
    draw_mods_window(mods::session::manager(), info, label, area);
}

} // namespace gtasamf::ui
