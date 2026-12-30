// Spec 008: loose visual files (research R3).
#include "common/resources/loose_files.h"
#include "common/resources/path_text.h"

#include "common/resources/packs.h"

namespace gtasamf::resources {
namespace fs = std::filesystem;

std::string LooseKey(std::string_view path, const fs::path &gameRoot,
                     const fs::path &cwd) {
  std::string p(path);
  for (char &c : p)
    if (c == '\\')
      c = '/';
  fs::path full = fs::path(p).is_absolute() ? fs::path(p) : cwd / fs::path(p);
  // lexical only: this runs on every file the game opens (the fopen hook), so
  // no file-system calls
  fs::path rel =
      full.lexically_normal().lexically_relative(gameRoot.lexically_normal());
  if (rel.empty())
    return {};
  const std::string s = Utf8Generic(rel);
  if (s == "." || s.rfind("..", 0) == 0)
    return {};
  return NormalisePath(s);
}

std::optional<fs::path> LooseSubstitute(const CIndex *pIndex,
                                        std::string_view path,
                                        std::string_view mode,
                                        const fs::path &gameRoot,
                                        const fs::path &cwd) {
  if (!pIndex || path.empty())
    return std::nullopt;
  if (mode.find('w') != std::string_view::npos ||
      mode.find('a') != std::string_view::npos ||
      mode.find('+') != std::string_view::npos)
    return std::nullopt;
  const std::string key = LooseKey(path, gameRoot, cwd);
  if (key.empty())
    return std::nullopt;
  // by its name (contracts/pack-format.md): a pack's hud.txd anywhere serves
  // models/hud.txd
  const CIndexedFile *pF = pIndex->Find(NamedKey(key));
  if (!pF || pF->m_pFile->m_Kind != ASSET_NAMED || pF->m_pFile->m_bInArchive)
    return std::nullopt; // a path to open: not inside an .img
  return pF->m_pFile->m_Path;
}

} // namespace gtasamf::resources
