// Which entry last provided each model name, across sessions
// (gtasamf/provenance.tsv): so when a save names a model no installed entry has
// any more (sa_modern's dynamic model ids hide such items), the Mods window can
// say which pack or mod it came from. Updated at each start from the entries in
// use; a name no entry has any more keeps its last provider.
#pragma once

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <string_view>

#include "common/resources/index.h"

namespace gtasamf::resources {

struct CProvider {
  std::string m_Id;   // the entry's list id ("Vehicles Pack", "mod:...")
  std::string m_Name; // its pack.ini name, else its folder's
};

class CProvenance {
public:
  // Reads `path` (a missing or unreadable file: nothing known).
  void Load(const std::filesystem::path &path);
  // The enabled entries' models (.dff), highest priority first: each name's
  // provider becomes the highest entry that has it. True if anything changed.
  bool Update(const CIndex &index);
  // Writes `path` (a temporary file, then a rename); false if it couldn't.
  bool Save(const std::filesystem::path &path) const;
  // A model name, without its extension, any case ("supergt2").
  std::optional<CProvider> Find(std::string_view name) const;
  size_t Size() const { return m_Names.size(); }

private:
  static std::string Key(std::string_view name);
  std::map<std::string, CProvider> m_Names; // lower-case name -> provider
};

} // namespace gtasamf::resources
