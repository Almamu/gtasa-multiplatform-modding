// The game values' lookup (spec 007, research R5) over the generated table.
#include "common/mods/game_values.h"

#include <algorithm>
#include <iterator>

namespace gtasamf::game_values {
namespace {

struct GameValueEntry {
  const char *name;
  std::int32_t value;
  std::uint8_t flags; // 1 alias, 2 invented, 4 deprecated or kept
};
struct GameValueSet {
  const char *name;
  std::uint32_t
      first; // its span of kGameValueEntries (and of kGameValueByName)
  std::uint32_t count;
};

#include "common/mods/game_values.inc"

constexpr std::uint8_t kAlias = 1;

const GameValueSet *find_set(std::string_view set) {
  const auto *end = std::end(kGameValueSets);
  const auto *it =
      std::lower_bound(std::begin(kGameValueSets), end, set,
                       [](const GameValueSet &s, std::string_view n) {
                         return std::string_view(s.name) < n;
                       });
  return it != end && std::string_view(it->name) == set ? it : nullptr;
}

} // namespace

std::optional<std::int32_t> find(std::string_view set, std::string_view entry) {
  const GameValueSet *s = find_set(set);
  if (!s)
    return std::nullopt;
  const std::uint32_t *begin = kGameValueByName + s->first;
  const std::uint32_t *end = begin + s->count;
  const std::uint32_t *it = std::lower_bound(
      begin, end, entry, [](std::uint32_t i, std::string_view n) {
        return std::string_view(kGameValueEntries[i].name) < n;
      });
  if (it == end || std::string_view(kGameValueEntries[*it].name) != entry)
    return std::nullopt;
  return kGameValueEntries[*it].value;
}

bool has_set(std::string_view set) { return find_set(set) != nullptr; }

std::uint32_t count(std::string_view set) {
  const GameValueSet *s = find_set(set);
  return s ? s->count : 0;
}

std::optional<Entry> entry_at(std::string_view set, std::uint32_t index) {
  const GameValueSet *s = find_set(set);
  if (!s || index >= s->count)
    return std::nullopt;
  const GameValueEntry &e = kGameValueEntries[s->first + index];
  return Entry{e.name, e.value};
}

std::optional<std::string_view> name_of(std::string_view set,
                                        std::int32_t value) {
  const GameValueSet *s = find_set(set);
  if (!s)
    return std::nullopt;
  for (std::uint32_t i = 0; i < s->count; ++i) {
    const GameValueEntry &e = kGameValueEntries[s->first + i];
    if (e.value == value && !(e.flags & kAlias))
      return std::string_view(e.name);
  }
  return std::nullopt;
}

} // namespace gtasamf::game_values
