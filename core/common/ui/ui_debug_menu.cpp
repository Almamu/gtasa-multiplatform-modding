#include "common/ui/ui_debug_menu.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "common/mods/mods_session.h"
#include "common/ui/ui_mods_window.h"
#include "imgui.h"

namespace gtasamf::ui {

std::vector<DebugSection> debug_sections(mods::ModManager& manager)
{
    std::vector<DebugSection> sections;
    manager.debug_entries().for_each([&](mods::Handle h, mods::OwnerId owner, mods::DebugEntry& e) {
        const mods::ModRecord* m = manager.record(owner);
        if (!m || m->state != mods::ModState::Running) return;
        auto it = std::find_if(sections.begin(), sections.end(), [&](const DebugSection& s) { return s.owner == owner; });
        if (it == sections.end()) {
            DebugSection s;
            s.owner = owner;
            s.id = m->id;
            s.name = m->manifest.ini.name.empty() ? m->folder : m->manifest.ini.name;
            sections.push_back(std::move(s));
            it = sections.end() - 1;
        }
        DebugRow r;
        r.handle = h;
        r.kind = e.kind;
        r.name = e.name;
        r.imin = e.imin;
        r.imax = e.imax;
        r.fmin = e.fmin;
        r.fmax = e.fmax;
        r.capacity = e.capacity;
        r.action = e.action;
        switch (e.kind) {
        case mods::DebugKind::I32:
        case mods::DebugKind::Bool: manager.debug_read(owner, h, &r.i, 4); break;
        case mods::DebugKind::F32: manager.debug_read(owner, h, &r.f, 4); break;
        case mods::DebugKind::Text: {
            std::string buf(e.capacity, '\0');
            if (manager.debug_read(owner, h, buf.data(), e.capacity)) r.text.assign(buf.c_str());
            break;
        }
        case mods::DebugKind::Action: break;
        }
        it->rows.push_back(std::move(r));
    });
    std::sort(sections.begin(), sections.end(), [](const DebugSection& a, const DebugSection& b) { return a.id < b.id; });
    return sections;
}

std::vector<FrameworkRow> framework_rows(const mods::ModManager& manager)
{
    const std::vector<ModRow> states = mods_rows(manager);
    std::vector<FrameworkRow> rows;
    for (std::size_t i = 0; i < manager.mods().size(); ++i) {
        const mods::ModRecord& m = *manager.mods()[i];
        const mods::CallStats& f = m.stats[static_cast<int>(mods::Event::Frame)];
        FrameworkRow r;
        r.id = m.id;
        r.name = states[i].name;
        r.state = states[i].state;
        r.frames = f.calls;
        r.avg_us = f.calls ? f.total_us / f.calls : 0;
        r.max_us = f.max_us;
        r.faults = m.faults;
        rows.push_back(std::move(r));
    }
    return rows;
}

namespace {

const mods::DebugEntry* entry(mods::ModManager& manager, mods::OwnerId owner, mods::Handle h)
{
    return manager.debug_entries().get(owner, h);
}

} // namespace

bool debug_set_i32(mods::ModManager& manager, mods::OwnerId owner, mods::Handle h, std::int32_t value)
{
    const mods::DebugEntry* e = entry(manager, owner, h);
    if (!e || e->kind != mods::DebugKind::I32) return false;
    value = std::clamp(value, e->imin, e->imax);
    return manager.debug_write(owner, h, &value, 4);
}

bool debug_set_f32(mods::ModManager& manager, mods::OwnerId owner, mods::Handle h, float value)
{
    const mods::DebugEntry* e = entry(manager, owner, h);
    if (!e || e->kind != mods::DebugKind::F32 || !std::isfinite(value)) return false;
    value = std::clamp(value, e->fmin, e->fmax);
    return manager.debug_write(owner, h, &value, 4);
}

bool debug_set_bool(mods::ModManager& manager, mods::OwnerId owner, mods::Handle h, bool value)
{
    const mods::DebugEntry* e = entry(manager, owner, h);
    if (!e || e->kind != mods::DebugKind::Bool) return false;
    const std::int32_t v = value ? 1 : 0;
    return manager.debug_write(owner, h, &v, 4);
}

bool debug_set_text(mods::ModManager& manager, mods::OwnerId owner, mods::Handle h, const std::string& value)
{
    const mods::DebugEntry* e = entry(manager, owner, h);
    if (!e || e->kind != mods::DebugKind::Text || e->capacity == 0) return false;
    std::string buf(e->capacity, '\0');
    std::memcpy(buf.data(), value.data(), std::min<std::size_t>(value.size(), e->capacity - 1));
    return manager.debug_write(owner, h, buf.data(), e->capacity);
}

void draw_debug_window(mods::ModManager* manager, const UiInfo& info, const std::string& label, UiRect area)
{
    ImGui::SetNextWindowPos(ImVec2(area.x + 340, area.y + 60), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(560, 420), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin(kDebugWindowTitle)) {
        ImGui::End();
        return;
    }
    ImGui::Text("gtasamf %s", label.c_str());
    if (!info.build.empty()) ImGui::TextDisabled("%s", info.build.c_str());
    ImGui::Separator();
    if (!manager || !manager->started()) {
        ImGui::TextWrapped("Mods are unavailable in this session.");
        ImGui::End();
        return;
    }

    const std::vector<DebugSection> sections = debug_sections(*manager);
    if (sections.empty()) ImGui::TextDisabled("No running mod has debug entries.");
    for (const DebugSection& s : sections) {
        ImGui::PushID(s.owner);
        if (ImGui::CollapsingHeader(s.name.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
            for (const DebugRow& r : s.rows) {
                ImGui::PushID(r.handle);
                switch (r.kind) {
                case mods::DebugKind::I32: {
                    int v = r.i;
                    if (ImGui::SliderInt(r.name.c_str(), &v, r.imin, r.imax)) debug_set_i32(*manager, s.owner, r.handle, v);
                    break;
                }
                case mods::DebugKind::F32: {
                    float v = r.f;
                    if (ImGui::SliderFloat(r.name.c_str(), &v, r.fmin, r.fmax)) debug_set_f32(*manager, s.owner, r.handle, v);
                    break;
                }
                case mods::DebugKind::Bool: {
                    bool v = r.i != 0;
                    if (ImGui::Checkbox(r.name.c_str(), &v)) debug_set_bool(*manager, s.owner, r.handle, v);
                    break;
                }
                case mods::DebugKind::Text: {
                    std::string buf = r.text;
                    buf.resize(std::max<std::size_t>(r.capacity, 1), '\0');
                    if (ImGui::InputText(r.name.c_str(), buf.data(), buf.size()))
                        debug_set_text(*manager, s.owner, r.handle, std::string(buf.c_str()));
                    break;
                }
                case mods::DebugKind::Action:
                    if (ImGui::Button(r.name.c_str())) manager->debug_action(s.owner, r.action);
                    break;
                }
                ImGui::PopID();
            }
        }
        ImGui::PopID();
    }

    // the framework's own state (FR-020)
    if (ImGui::CollapsingHeader("gtasamf", ImGuiTreeNodeFlags_DefaultOpen) &&
        ImGui::BeginTable("framework", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Mod");
        ImGui::TableSetupColumn("State");
        ImGui::TableSetupColumn("Frames", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Per frame (avg / max)", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Faults", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableHeadersRow();
        for (const FrameworkRow& r : framework_rows(*manager)) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(r.name.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(r.state.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%llu", static_cast<unsigned long long>(r.frames));
            ImGui::TableNextColumn();
            ImGui::Text("%llu / %llu us", static_cast<unsigned long long>(r.avg_us), static_cast<unsigned long long>(r.max_us));
            ImGui::TableNextColumn();
            ImGui::Text("%u", r.faults);
        }
        ImGui::EndTable();
    }
    ImGui::End();
}

void draw_session_debug_window(const UiInfo& info, const std::string& label, UiRect area)
{
    draw_debug_window(mods::session::manager(), info, label, area);
}

} // namespace gtasamf::ui
