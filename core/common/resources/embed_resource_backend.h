// Spec 008 on sa_modern: the resource layer over the host's
// gtasamf_embed_resources table (include/gtasamf/embed.h,
// contracts/embed-resources.md "sa_modern's game table"), and the core entries
// the game calls at the same functions retail hooks.
#pragma once

#include <filesystem>
#include <optional>

#include "common/resources/resource_backend.h"
#include "common/resources/resources_session.h"
#include "gtasamf/embed.h"

namespace gtasamf::resources::embed {

// The host's table (copied; NULL or too small: nothing is served). Called with
// the game table.
void set_table(const gtasamf_embed_resources *table);

session::Kinds kinds();       // from the table's members and `calls`
StreamingAccess *streaming(); // nullptr without the archives kind
// The path as UTF-8 into out[cap] (NUL-terminated); 0 if it doesn't fit.
gtasamf_i32 copy_path(const std::filesystem::path &p, char *out,
                      gtasamf_u32 cap);
std::optional<std::filesystem::path> game_dir();

// A path under `root` matched without regard to case, component by component
// (the game spells its archives "MODELS\GTA3.IMG"; Linux and macOS folders are
// case-sensitive). The plain join if nothing matches.
std::filesystem::path resolve_no_case(const std::filesystem::path &root,
                                      const std::string &relative);

} // namespace gtasamf::resources::embed
