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
#include "common/resources/resources_session.h"

namespace gtasamf::ui {

struct CPackRow {
  std::string m_Id, m_Name, m_Folder, m_Author, m_Version, m_Description;
  bool m_bIsMod = false, m_bIsModloader = false;
  size_t m_nNotServed =
      0; // modloader mods: files gtasamf doesn't serve (scripts, data...)
  bool m_bOn = false;
  size_t m_nFiles = 0, m_nInUse = 0;
  std::vector<std::string> m_Overridden; // keys a higher entry supplies
  std::vector<std::string> m_Problems;   // "file: problem"
  // spec 009: the host's reason for not using it this start (FR-008), and its
  // data files as the start set them (FR-012)
  std::string m_Refused;
  std::vector<resources::session::CDataFileState> m_Data;
};

std::vector<CPackRow> PackRows(const resources::CIndex *pIndex);

// The order with item `i` moved by `delta` places (clamped); unchanged for an
// out-of-range i.
std::vector<resources::CListItem>
MoveItem(std::vector<resources::CListItem> order, size_t i, int delta);
// The order with item `i` turned on or off.
std::vector<resources::CListItem>
ToggleItem(std::vector<resources::CListItem> order, size_t i, bool on);

// Draws the page's contents (inside the Mods window's "Resource packs" tab),
// driving the session.
void DrawResourcePacksPage(bool inGame);

// The "Missing from this save" page: what the last load hid because no
// installed entry has it, by kind then name.
std::vector<resources::session::CMissingItem>
SortedMissing(std::vector<resources::session::CMissingItem> items);
void DrawSaveMissingPage();

} // namespace gtasamf::ui
