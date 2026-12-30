// Spec 009: the game's data files by name.
#include "common/resources/data_kinds.h"

namespace gtasamf::resources {
namespace {

bool EndsWith(std::string_view s, std::string_view suffix) {
  return s.size() >= suffix.size() &&
         s.substr(s.size() - suffix.size()) == suffix;
}

} // namespace

bool CDataKinds::IsLeftOut(std::string_view name) {
  // scripts, paths, recordings, text, effects: a later spec (spec.md
  // Assumptions)
  if (EndsWith(name, ".scm") || EndsWith(name, ".rrr") ||
      EndsWith(name, ".gxt") || EndsWith(name, ".fxp") ||
      EndsWith(name, ".fxs"))
    return true;
  return name.rfind("nodes", 0) == 0 && EndsWith(name, ".dat");
}

bool CDataKinds::IsNeverOpened(std::string_view name) {
  return EndsWith(name, ".zon");
}

eDataFormat CDataKinds::FormatOf(std::string_view name) {
  if (EndsWith(name, ".ide"))
    return DATA_FORMAT_IDE;
  if (name == "handling.cfg")
    return DATA_FORMAT_HANDLING;
  if (name == "carcols.dat")
    return DATA_FORMAT_CARCOLS;
  if (name == "object.dat")
    return DATA_FORMAT_OBJECT;
  return DATA_FORMAT_OTHER;
}

eDataRule CDataKinds::RuleOf(std::string_view name) {
  if (IsLeftOut(name))
    return DATA_RULE_NONE;
  if (FormatOf(name) != DATA_FORMAT_OTHER)
    return DATA_RULE_MERGE;
  if (EndsWith(name, ".ipl") || EndsWith(name, ".zon") ||
      EndsWith(name, ".dat") || EndsWith(name, ".cfg"))
    return DATA_RULE_OVERRIDE; // gta.dat, timecyc.dat, ped.dat...
  return DATA_RULE_NONE;
}

} // namespace gtasamf::resources
