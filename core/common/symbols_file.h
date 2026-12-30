// The game build's symbols file, as the core reads it
// (specs/003-asi-symbol-loading, contracts/symbols-file-format.md). A pure
// parser: bytes in, the build line and the symbols out, or the first error with
// its line number. No OS access, no exceptions for bad input.
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "common/sha256.h"

namespace gtasamf {

// research R6: a larger file is damaged and isn't parsed
inline constexpr size_t SYMBOLS_FILE_MAX_BYTES = 16u * 1024u * 1024u;
// contracts/symbols-file-format.md: name = 1*1024 name-byte
inline constexpr size_t SYMBOL_NAME_MAX_BYTES = 1024;

enum ePlacement { PLACEMENT_FIXED, PLACEMENT_RELOCATABLE };

// What the file says it is for (its first non-empty line). Views point into the
// parsed bytes.
struct CBuildLine {
  std::string_view m_Exe, m_Arch, m_Format; // logged only (research R3)
  uint64_t m_nBase = 0;
  ePlacement m_Placement = PLACEMENT_FIXED;
  Sha256Digest m_Sha256{};
  std::optional<std::string_view>
      m_Revision;         // ", revision <value>" (gtasa-windows-matching#46)
  std::string_view m_Raw; // the line after "# ", without its line ending
};

struct CParsedSymbol {
  std::string_view m_Name; // the linker's name, byte for byte
  std::string_view m_Key;  // its stable key (the line's `key:` field), or empty
                           // (contracts/symbols-file-format.md, Keys)
  uint64_t m_nAddress = 0;
  uint32_t m_nLine = 0; // 1-based
};

struct CSymbolsFile {
  CBuildLine m_Build;
  std::vector<CParsedSymbol> m_Symbols;
};

enum eParseErrorKind {
  PARSE_ERROR_TOO_LARGE,
  PARSE_ERROR_NO_BUILD_LINE,
  PARSE_ERROR_BAD_BUILD_LINE,
  PARSE_ERROR_BAD_LINE,
  PARSE_ERROR_NO_SYMBOLS
};

struct CParseError {
  eParseErrorKind m_Kind = PARSE_ERROR_BAD_LINE;
  uint32_t m_nLine = 0; // 0 when the error isn't about one line
  std::string m_Detail; // for the log's detail="…"
};

// The result's views point into `bytes`, which must outlive it.
std::variant<CSymbolsFile, CParseError>
ParseSymbolsFile(std::string_view bytes);

} // namespace gtasamf
