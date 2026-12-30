// The Resource packs page (spec 008, US2, contracts/window.md): every pack and
// mod's resources/ in priority order with its state, a toggle, up/down to
// reorder; the kinds this build serves; the note after a change in game. Rows
// and reordering are pure functions so tests check them without drawing.
#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "common/resources/index.h"
#include "common/resources/priority_list.h"

namespace gtasamf::ui {

struct PackRow {
  std::string id, name, folder, author, version, description;
  bool is_mod = false, is_modloader = false;
  std::size_t not_served =
      0; // modloader mods: files gtasamf doesn't serve (scripts, data...)
  bool on = false;
  std::size_t files = 0, in_use = 0;
  std::vector<std::string> overridden; // keys a higher entry supplies
  std::vector<std::string> problems;   // "file: problem"
};

std::vector<PackRow> pack_rows(const resources::Index *index);

// The order with item `i` moved by `delta` places (clamped); unchanged for an
// out-of-range i.
std::vector<resources::ListItem>
move_item(std::vector<resources::ListItem> order, std::size_t i, int delta);
// The order with item `i` turned on or off.
std::vector<resources::ListItem>
toggle_item(std::vector<resources::ListItem> order, std::size_t i, bool on);

// Draws the page's contents (inside the Mods window's "Resource packs" tab),
// driving the session.
void draw_resource_packs_page(bool in_game);

} // namespace gtasamf::ui
