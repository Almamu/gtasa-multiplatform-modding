// The priority list (spec 008, data-model.md "Priority list"): the entries in
// order, each on or off, saved in gtasamf/resourcepacks.ini on every change.
#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "common/resources/packs.h"

namespace gtasamf::resources {

struct CListItem {
  std::string m_Id;
  bool m_bEnabled = true;
};

// The saved order (empty for no file or an unreadable one).
std::vector<CListItem> LoadList(const std::filesystem::path &ini);
bool SaveList(const std::filesystem::path &ini,
              const std::vector<CListItem> &items);

// The saved order merged with what was found: items whose entry is gone are
// dropped; entries the list hasn't got are appended, enabled, at the bottom, in
// folder-name order (FR-007). `found` keeps discover()'s order (folder names,
// then mods). Returns the items, highest priority first.
std::vector<CListItem> MergeList(const std::vector<CListItem> &saved,
                                 const std::vector<CEntry> &found);

} // namespace gtasamf::resources
