// Loose visual files from packs (spec 008, research R3): a path the game opens for reading
// (RwStreamOpen, CFileMgr::OpenFile) becomes the pack file's when the index has its key. Paths are
// relative to the game's current directory (CFileMgr::SetDir changes it), so the key is the path
// relative to the game's root folder.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

#include "common/resources/index.h"

namespace gtasamf::resources {

// The pack file for `path` (absolute, or relative to `cwd`) under `game_root`, for read access only;
// nothing when the index hasn't got it, the path isn't a visual asset, or the mode writes.
std::optional<std::filesystem::path> loose_substitute(const Index* index, std::string_view path,
                                                      std::string_view mode, const std::filesystem::path& game_root,
                                                      const std::filesystem::path& cwd);

// The key a path has under the game's root ("models/hud.txd"), or empty when it's outside it.
std::string loose_key(std::string_view path, const std::filesystem::path& game_root, const std::filesystem::path& cwd);

} // namespace gtasamf::resources
