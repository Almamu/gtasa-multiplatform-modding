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
inline constexpr std::size_t kSymbolsFileMaxBytes = 16u * 1024u * 1024u;
// contracts/symbols-file-format.md: name = 1*1024 name-byte
inline constexpr std::size_t kSymbolNameMaxBytes = 1024;

enum class Placement { Fixed, Relocatable };

// What the file says it is for (its first non-empty line). Views point into the
// parsed bytes.
struct BuildLine {
  std::string_view exe, arch, format; // logged only (research R3)
  std::uint64_t base = 0;
  Placement placement = Placement::Fixed;
  Sha256Digest sha256{};
  std::optional<std::string_view>
      revision;         // ", revision <value>" (gtasa-windows-matching#46)
  std::string_view raw; // the line after "# ", without its line ending
};

struct ParsedSymbol {
  std::string_view name; // the linker's name, byte for byte
  std::string_view key;  // its stable key (the line's `key:` field), or empty
                         // (contracts/symbols-file-format.md, Keys)
  std::uint64_t address = 0;
  std::uint32_t line = 0; // 1-based
};

struct SymbolsFile {
  BuildLine build;
  std::vector<ParsedSymbol> symbols;
};

enum class ParseErrorKind {
  TooLarge,
  NoBuildLine,
  BadBuildLine,
  BadLine,
  NoSymbols
};

struct ParseError {
  ParseErrorKind kind = ParseErrorKind::BadLine;
  std::uint32_t line = 0; // 0 when the error isn't about one line
  std::string detail;     // for the log's detail="…"
};

// The result's views point into `bytes`, which must outlive it.
std::variant<SymbolsFile, ParseError>
parse_symbols_file(std::string_view bytes);

} // namespace gtasamf
