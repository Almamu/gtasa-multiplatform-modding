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

struct Cached {
    mods::OwnerId owner;
    mods::Handle handle;
    const mods::Texture* source; // to notice a slot reused by another texture
    std::unique_ptr<ImTextureData> tex;
    bool dying = false;
};

std::vector<Cached>& cache()
{
    static std::vector<Cached> c;
    return c;
}

} // namespace

bool mod_texture(mods::ModManager& manager, mods::OwnerId owner, mods::Handle h, ImTextureRef* out, ImVec2* size)
{
    mods::Texture* t = manager.textures().get(owner, h);
    if (!t || t->rgba.empty()) return false;
    for (Cached& c : cache())
        if (!c.dying && c.owner == owner && c.handle == h && c.source == t) {
            *out = c.tex->GetTexRef();
            *size = ImVec2(static_cast<float>(t->width), static_cast<float>(t->height));
            return true;
        }
    Cached c{owner, h, t, std::make_unique<ImTextureData>(), false};
    c.tex->Create(ImTextureFormat_RGBA32, t->width, t->height);
    std::memcpy(c.tex->GetPixels(), t->rgba.data(), t->rgba.size());
    c.tex->Status = ImTextureStatus_WantCreate;
    ImGui::RegisterUserTexture(c.tex.get());
    *out = c.tex->GetTexRef();
    *size = ImVec2(static_cast<float>(t->width), static_cast<float>(t->height));
    cache().push_back(std::move(c));
    return true;
}

void collect_mod_textures(mods::ModManager* manager)
{
    auto& all = cache();
    for (auto it = all.begin(); it != all.end();) {
        if (!it->dying) {
            mods::Texture* t = manager ? manager->textures().get(it->owner, it->handle) : nullptr;
            if (t == it->source && t) {
                ++it;
                continue;
            }
            it->dying = true;
            if (it->tex->Status == ImTextureStatus_OK) it->tex->Status = ImTextureStatus_WantDestroy;
        }
        // the renderer destroys the raster at the next render; never created: nothing to destroy
        if (it->tex->Status == ImTextureStatus_Destroyed || it->tex->Status == ImTextureStatus_WantCreate) {
            ImGui::UnregisterUserTexture(it->tex.get());
            it = all.erase(it);
        } else {
            ++it;
        }
    }
}

void update_toasts(mods::ModManager& manager)
{
    auto& q = manager.notifications();
    const std::int64_t now = manager.now_ms();
    for (auto it = q.begin(); it != q.end();)
        if (it->until_ms != 0 && it->until_ms <= now) it = q.erase(it);
        else ++it;
    int showing = 0;
    for (mods::Notification& n : q) {
        if (showing >= kVisibleToasts) break;
        if (n.until_ms == 0) n.until_ms = now + static_cast<std::int64_t>(n.seconds * 1000.0f);
        ++showing;
    }
}

void draw_session_overlay(UiRect screen, bool in_menu)
{
    (void)in_menu;
    mods::ModManager* manager = mods::session::manager();
    collect_mod_textures(manager);
    if (!manager) return;
    update_toasts(*manager);
    const float scale = std::max(1.0f, screen.h / 1080.0f);
    const float margin = 16.0f * scale, width = 420.0f * scale;
    // below the game's HUD (weapon, clock, money and wanted stars fill the top right fifth)
    float y = screen.y + screen.h * 0.22f;
    int i = 0;
    for (const mods::Notification& n : manager->notifications()) {
        if (n.until_ms == 0 || i >= kVisibleToasts) break;
        const mods::ModRecord* m = manager->record(n.owner);
        ImGui::SetNextWindowPos(ImVec2(screen.x + screen.w - margin, y), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
        ImGui::SetNextWindowSizeConstraints(ImVec2(width, 0), ImVec2(width, screen.h / 3));
        ImGui::SetNextWindowBgAlpha(0.80f);
        char id[32];
        std::snprintf(id, sizeof id, "##toast%d", i++);
        if (ImGui::Begin(id, nullptr,
                         ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs |
                             ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoFocusOnAppearing |
                             ImGuiWindowFlags_NoSavedSettings)) {
            ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.5f); // readable over the game
            ImTextureRef tex;
            ImVec2 size;
            if (n.texture && manager->textures().get(n.owner, n.texture) &&
                mod_texture(*manager, n.owner, n.texture, &tex, &size)) {
                const float side = 40.0f * scale;
                ImGui::Image(tex, ImVec2(side, side * size.y / std::max(1.0f, size.x)));
                ImGui::SameLine();
            }
            ImGui::BeginGroup();
            if (m) ImGui::TextDisabled("%s", m->manifest.ini.name.c_str());
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + width - 80.0f * scale);
            ImGui::TextUnformatted(n.text.c_str());
            ImGui::PopTextWrapPos();
            ImGui::EndGroup();
            y += ImGui::GetWindowHeight() + 8.0f * scale;
            ImGui::PopFont();
        }
        ImGui::End();
    }
}

} // namespace gtasamf::ui
