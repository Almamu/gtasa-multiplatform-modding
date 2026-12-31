// Spec 009: gta.dat and the entries' loader lines (research R5). The game loads
// what gta.dat names in its order; an entry's IDE <path> and IPL <path> loader
// lines go into a generated gta.dat, after its last IDE line and its last IPL
// line, so the game loads them the same way.
#pragma once

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace gtasamf::resources {

class CGtaDat {
public:
  // `base`: the gta.dat in effect. `ide`, `ipl`: file names (lower case),
  // lowest-priority entry first. Each goes in as "IDE DATA\GTASAMF\<name>",
  // which the game opens and gtasamf serves by name.
  static std::string Generate(std::string_view base,
                              const std::vector<std::string> &ide,
                              const std::vector<std::string> &ipl);
  // The file names (lower case) its IDE and IPL lines give.
  static std::set<std::string> NamedFiles(std::string_view text);

private:
  // "IDE" or "IPL" when the line is one of them, else empty.
  static std::string LineTag(std::string_view line);
};

} // namespace gtasamf::resources
