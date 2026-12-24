// The mockup Mods window (specs/005-pause-menu-ui, US2): made-up mods with enable/disable toggles, to
// show what the UI will hold. Nothing is loaded or saved; the state lives in this object only. The
// UI registers it as its first panel (owner core/mockup).
#pragma once

#include <string>
#include <vector>

namespace gtasamf::ui {

struct UiInfo;

struct MockMod {
    std::string name, author, version, description;
    bool enabled;
};

class MockupMods {
public:
    static constexpr const char* kTitle = "Mods (preview)";
    static constexpr const char* kPreviewNote =
        "Preview: these mods are made up; nothing is loaded or saved.";

    MockupMods();
    const std::vector<MockMod>& mods() const { return mods_; }
    void toggle(std::size_t i);
    // The window (ImGui Begin/End), with gtasamf's version and the game's build in its header.
    // origin: the menu area's top-left (Ui::menu_area), where its first place is measured from.
    void draw(const UiInfo& info, const std::string& label, float origin_x = 0, float origin_y = 0);

private:
    std::vector<MockMod> mods_;
};

} // namespace gtasamf::ui
