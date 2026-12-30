// The debug menu (spec 006, US5, T055; research R11): a window of gtasamf's
// own, not a mod. Each running mod's debug entries (integers, decimals,
// toggles, texts, actions) under its name, edited in place: a change is written
// to the mod's memory at once, so the mod sees it on its next frame. Below
// them, the framework's own section: every mod's state and time per frame
// (FR-020). The rows are built by pure functions so tests can check them
// without drawing.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "common/mods/mod_manager.h"
#include "common/ui/ui.h"

namespace gtasamf::ui {

struct DebugRow {
  mods::Handle handle = 0;
  mods::DebugKind kind = mods::DebugKind::I32;
  std::string name;
  std::int32_t i = 0, imin = 0, imax = 0; // an integer, or a toggle (0 or 1)
  float f = 0, fmin = 0, fmax = 0;
  std::string text;
  std::uint32_t capacity = 0; // a text's buffer, with its terminating NUL
  std::int32_t action = 0;
};

struct DebugSection {
  mods::OwnerId owner = -1;
  std::string id, name;
  std::vector<DebugRow> rows; // in registration order
};

struct FrameworkRow {
  std::string id, name, state; // state as the Mods window words it
  std::uint64_t frames = 0, avg_us = 0, max_us = 0;
  std::uint32_t faults = 0;
};

// The running mods that registered entries, with each entry's current value
// read from its mod.
std::vector<DebugSection> debug_sections(mods::ModManager &manager);
// Every mod, for the framework's section.
std::vector<FrameworkRow> framework_rows(const mods::ModManager &manager);

// A change from the menu, written to the mod's memory: an integer or a decimal
// is clamped to the entry's range, a toggle becomes 0 or 1, a text is cut to
// the buffer (always NUL-terminated). False when the entry is gone or its mod
// isn't running.
bool debug_set_i32(mods::ModManager &manager, mods::OwnerId owner,
                   mods::Handle entry, std::int32_t value);
bool debug_set_f32(mods::ModManager &manager, mods::OwnerId owner,
                   mods::Handle entry, float value);
bool debug_set_bool(mods::ModManager &manager, mods::OwnerId owner,
                    mods::Handle entry, bool value);
bool debug_set_text(mods::ModManager &manager, mods::OwnerId owner,
                    mods::Handle entry, const std::string &value);

// The window, for the given manager (nullptr: mods are unavailable).
void draw_debug_window(mods::ModManager *manager, const UiInfo &info,
                       const std::string &label, UiRect area);
// What the mods session hands the UI (set_debug_window): the window for the
// session's manager.
void draw_session_debug_window(const UiInfo &info, const std::string &label,
                               UiRect area);

} // namespace gtasamf::ui
