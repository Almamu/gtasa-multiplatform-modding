// An IMG archive's directory, read by the core itself (spec 008, research R2):
// what the game read from the same file, so the core can find an overridden
// entry's streaming slot by its position and put the game's own size back when
// a pack is turned off. Read-only; VER2 (San Andreas's) only.
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace gtasamf::resources {

struct ImgEntry {
  std::uint32_t posn = 0; // in 2048-byte sectors, from the archive's start
  std::uint32_t size =
      0; // in sectors (the game's: realSize when set, else the streaming size)
  std::string name; // lower case, as the directory spells it
};

struct ImgDirectory {
  std::vector<ImgEntry> entries;
  std::uint32_t end_sector = 0; // one past the last sector any entry uses
};

// Parses a VER2 directory from its first bytes (8 + 32 × count). Nothing for
// anything else.
std::optional<ImgDirectory> parse_img_directory(const std::uint8_t *bytes,
                                                std::size_t size);
std::optional<ImgDirectory>
read_img_directory(const std::filesystem::path &archive);

} // namespace gtasamf::resources
