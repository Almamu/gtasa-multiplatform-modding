// The game's values by set (spec 007), as the script runtimes look them up
// through gtasamf_rt (contracts/bindings.md). Compiled mods get the same values
// as constants from the generated headers and never call this. Read-only data
// generated from api/game-values.tsv (game_values.inc); no allocation, no game
// access: available on every build, in every phase.
#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace gtasamf::game_values {

struct Entry {
  std::string_view name; // gtasamf's spelling (`ak47`)
  std::int32_t value;
};

// The value of `set`.`entry`, or nothing (no such set or entry).
std::optional<std::int32_t> find(std::string_view set, std::string_view entry);
// Whether `set` exists (a set no entry of which is in both decompilations
// doesn't).
bool has_set(std::string_view set);
// How many entries `set` has (0 for no such set).
std::uint32_t count(std::string_view set);
// The `index`th entry of `set` in the game's order, or nothing (no such set, or
// past the end).
std::optional<Entry> entry_at(std::string_view set, std::uint32_t index);
// The first name `set` gives `value` (aliases come after it), or nothing.
std::optional<std::string_view> name_of(std::string_view set,
                                        std::int32_t value);

} // namespace gtasamf::game_values
