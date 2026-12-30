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
class ModManager;
}

namespace gtasamf::ui {

struct ModRow {
  std::string id, name, author, version, description;
  std::string kind;  // "compiled", "Lua", "JavaScript"
  std::string state; // "running", "off", "failed: <why>", "stopped after a
                     // fault: <why>"
  bool on = false;   // the toggle's position
  bool can_toggle = false; // false for a mod that failed its checks
  bool loose = false;      // developer mode: running loose scripts from src/
};

std::vector<ModRow> mods_rows(const mods::ModManager &manager);

// The window, for the given manager (nullptr: mods are unavailable).
void draw_mods_window(mods::ModManager *manager, const UiInfo &info,
                      const std::string &label, UiRect area);

// What the mods session hands the UI (set_mods_window): the window for the
// session's manager.
void draw_session_mods_window(const UiInfo &info, const std::string &label,
                              UiRect area);

} // namespace gtasamf::ui
