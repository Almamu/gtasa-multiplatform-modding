// Spec 009: merging the game's data files as modloader's data plugin does
// (research R3, contracts/data-files.md). Each entry ships a whole edited copy;
// the merge is three-way against the game's file: a record a copy changed beats
// the game's; between copies that changed it differently, the less common value
// wins, then the highest entry; a record the game has and any copy lacks is
// removed. Pure text in, text out; no files.
#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include "common/resources/data_kinds.h"

namespace gtasamf::resources {

struct CDataLine {
  std::string m_Text;        // the line as written, without its line end
  std::string m_Section;     // "objs", "car"..., or "" (sectionless formats)
  std::string m_Key;         // the record's key; empty: not a record
  std::string m_Value;       // the fields as the game reads them, normalised
  bool m_bSectionEnd = false; // the line that ends its section ("end")
  bool m_bFileEnd = false;    // ";the end" (handling.cfg, object.dat)
};

struct CDataParsed {
  std::vector<CDataLine> m_Lines;
  std::vector<size_t> m_Malformed; // 1-based line numbers of unreadable records
  bool m_bCrlf = false;            // its lines end in "\r\n"
};

struct CDataConflict {
  std::string m_Record;      // "cars:INFERNUS", "objs:400"
  size_t m_nWinner = 0;      // copy index (0: the highest entry)
  std::vector<size_t> m_Others;
};

struct CDataMergeResult {
  std::string m_Text;                    // the merged file
  std::vector<CDataConflict> m_Conflicts;
  std::vector<size_t> m_Dropped;         // per copy: the game's records it removed
  std::vector<std::vector<size_t>> m_Malformed; // per copy: lines left out
};

class CDataMerge {
public:
  static CDataParsed Parse(eDataFormat format, std::string_view text);
  // `copies`: the entries' files, highest priority first.
  static CDataMergeResult Merge(eDataFormat format, std::string_view game,
                                const std::vector<std::string> &copies);

private:
  static std::string Normalise(std::string_view fields);
};

} // namespace gtasamf::resources
