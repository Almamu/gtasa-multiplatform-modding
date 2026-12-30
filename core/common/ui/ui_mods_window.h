// The Mods window (spec 006, US2, T034; replaces 005's mockup): every mod in
// the mods folder with its details and state, a toggle that takes effect at
// once (research R12), the developer-mode banner, and a tab per mod page (US4).
// The rows are built by a pure function so tests can check them without
// drawing.
#pragma once

#include <string>
#include <vector>

#include "common/ui/ui.h"

namespace gtasamf::mods {
class CModManager;
}

namespace gtasamf::ui {

struct CModRow {
  std::string m_Id, m_Name, m_Author, m_Version, m_Description;
  std::string m_Kind;  // "compiled", "Lua", "JavaScript"
  std::string m_State; // "running", "off", "failed: <why>", "stopped after a
                       // fault: <why>"
  bool m_bOn = false;  // the toggle's position
  bool m_bCanToggle = false; // false for a mod that failed its checks
  bool m_bLoose = false;     // developer mode: running loose scripts from src/
};

std::vector<CModRow> ModsRows(const mods::CModManager &manager);

// The window, for the given manager (nullptr: mods are unavailable).
void DrawModsWindow(mods::CModManager *pManager, const CUiInfo &info,
                    const std::string &label, CUiRect area);

// What the mods session hands the UI (set_mods_window): the window for the
// session's manager.
void DrawSessionModsWindow(const CUiInfo &info, const std::string &label,
                           CUiRect area);

} // namespace gtasamf::ui
