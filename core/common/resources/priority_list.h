// The priority list (spec 008, data-model.md "Priority list"): the entries in
// order, each on or off, saved in gtasamf/resourcepacks.ini on every change.
#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "common/resources/packs.h"

namespace gtasamf::resources {

struct ListItem {
  std::string id;
  bool enabled = true;
};

// The saved order (empty for no file or an unreadable one).
std::vector<ListItem> load_list(const std::filesystem::path &ini);
bool save_list(const std::filesystem::path &ini,
               const std::vector<ListItem> &items);

// The saved order merged with what was found: items whose entry is gone are
// dropped; entries the list hasn't got are appended, enabled, at the bottom, in
// folder-name order (FR-007). `found` keeps discover()'s order (folder names,
// then mods). Returns the items, highest priority first.
std::vector<ListItem> merge_list(const std::vector<ListItem> &saved,
                                 const std::vector<Entry> &found);

} // namespace gtasamf::resources
