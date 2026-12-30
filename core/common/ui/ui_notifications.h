// The mods' notifications and textures in gtasamf's UI (spec 006, US4, T043):
// - toasts at the top right, in play and in menus, from
// ModManager::notifications(): up to three at
//   once, each for its seconds, the rest queued;
// - mod textures (gtasamf_texture_load) as ImGui user textures, uploaded by
// 005's renderer when first
//   drawn and destroyed once their handle is gone.
// Called inside the UI's frames only (its ImGui context is current).
#pragma once

#include "common/mods/handles.h"
#include "common/ui/ui.h"
#include "imgui.h"

namespace gtasamf::mods {
class CModManager;
}

namespace gtasamf::ui {

inline constexpr int VISIBLE_TOASTS = 3;

// The ImGui texture for a mod's texture handle; false when the handle isn't
// live.
bool ModTexture(mods::CModManager &manager, mods::OwnerId owner,
                mods::Handle texture, ImTextureRef *pOut, ImVec2 *pSize);
// Once a frame: textures whose handle is gone are destroyed, then forgotten.
void CollectModTextures(mods::CModManager *pManager);

// Starts the toasts that may show, drops the expired ones (manager time). Pure;
// exposed for tests.
void UpdateToasts(mods::CModManager &manager);
// The overlay the mods session gives the UI (set_overlay).
void DrawSessionOverlay(CUiRect screen, bool inMenu);

} // namespace gtasamf::ui
