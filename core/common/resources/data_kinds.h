// Spec 009: the game's data files by name (data-model.md "Data kind", research
// R1, R3, R7): whether gtasamf serves one, and whether two entries' copies
// merge or the highest replaces the rest.
#pragma once

#include <string_view>

namespace gtasamf::resources {

enum eDataRule {
  DATA_RULE_NONE,     // not a data file gtasamf serves
  DATA_RULE_OVERRIDE, // the highest entry's whole file
  DATA_RULE_MERGE,    // merged by record when two or more entries have it
};

enum eDataFormat {
  DATA_FORMAT_OTHER,
  DATA_FORMAT_IDE,      // object definitions, by id
  DATA_FORMAT_HANDLING, // handling.cfg, by vehicle line
  DATA_FORMAT_CARCOLS,  // carcols.dat, colours by index and cars by name
  DATA_FORMAT_OBJECT,   // object.dat, by model name
};

class CDataKinds {
public:
  // A file name, lower case ("handling.cfg", "lan.ide").
  static eDataRule RuleOf(std::string_view name);
  static eDataFormat FormatOf(std::string_view name);
  // A data file this spec leaves out (main.scm, nodes*.dat, .rrr...): reported
  // data-file-not-supported, as spec 008 did for all of them.
  static bool IsLeftOut(std::string_view name);
  // San Andreas never opens it (.zon, research R7): counted unused.
  static bool IsNeverOpened(std::string_view name);
};

} // namespace gtasamf::resources
