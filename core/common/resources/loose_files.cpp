// Spec 008: loose visual files (research R3).
#include "common/resources/loose_files.h"

#include "common/resources/packs.h"

namespace gtasamf::resources {
namespace fs = std::filesystem;

std::string loose_key(std::string_view path, const fs::path& game_root, const fs::path& cwd)
{
    std::string p(path);
    for (char& c : p)
        if (c == '\\') c = '/';
    fs::path full = fs::path(p).is_absolute() ? fs::path(p) : cwd / fs::path(p);
    std::error_code ec;
    fs::path rel = fs::relative(full.lexically_normal(), game_root.lexically_normal(), ec);
    if (ec || rel.empty()) return {};
    const std::string s = rel.generic_string();
    if (s == "." || s.rfind("..", 0) == 0) return {};
    return normalise_path(s);
}

std::optional<fs::path> loose_substitute(const Index* index, std::string_view path, std::string_view mode,
                                         const fs::path& game_root, const fs::path& cwd)
{
    if (!index || path.empty()) return std::nullopt;
    if (mode.find('w') != std::string_view::npos || mode.find('a') != std::string_view::npos ||
        mode.find('+') != std::string_view::npos)
        return std::nullopt;
    const std::string key = loose_key(path, game_root, cwd);
    if (key.empty()) return std::nullopt;
    // by its name (contracts/pack-format.md): a pack's hud.txd anywhere serves models/hud.txd
    const IndexedFile* f = index->find(named_key(key));
    if (!f || f->file->kind != AssetKind::Named) return std::nullopt;
    return f->file->path;
}

} // namespace gtasamf::resources
