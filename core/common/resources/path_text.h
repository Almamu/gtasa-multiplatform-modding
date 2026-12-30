// Paths as text for the resource layer (spec 008). A pack's file names can be anything the file system
// holds, so the core keeps them as UTF-8 and never uses path::string(), which on Windows converts to the
// ANSI code page and throws for a character that code page lacks (found with a pack name holding U+251C).
// Where the game itself must open a file (fopen, RwStreamOpen, its IDE loader, CAEDataStream), ansi()
// gives the code page's spelling, or nothing when it has none: the game's own file is used then.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace gtasamf::resources {

inline std::string utf8(const std::filesystem::path& p)
{
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

inline std::string utf8_generic(const std::filesystem::path& p) // '/' separators
{
    const std::u8string s = p.generic_u8string();
    return std::string(s.begin(), s.end());
}

inline std::filesystem::path from_utf8(std::string_view s)
{
    return std::filesystem::path(std::u8string(reinterpret_cast<const char8_t*>(s.data()),
                                               reinterpret_cast<const char8_t*>(s.data()) + s.size()));
}

// The path in the ANSI code page the game's narrow file calls use, or nothing if a character has no
// spelling there.
std::optional<std::string> ansi(const std::filesystem::path& p);

} // namespace gtasamf::resources
