// The game values' lookup (spec 007, research R5) over the generated table.
#include "common/mods/game_values.h"

#include <algorithm>
#include <iterator>

namespace gtasamf::game_values {
namespace {

struct CGameValueEntry {
  const char *m_pName;
  int32_t m_nValue;
  uint8_t m_nFlags; // 1 alias, 2 invented, 4 deprecated or kept
};
struct CGameValueSet {
  const char *m_pName;
  uint32_t m_nFirst; // its span of kGameValueEntries (and of kGameValueByName)
  uint32_t m_nCount;
};

#include "common/mods/game_values.inc"

constexpr uint8_t ALIAS = 1;

const CGameValueSet *FindSet(std::string_view set) {
  const auto *pEnd = std::end(GAME_VALUE_SETS);
  const auto *pIt =
      std::lower_bound(std::begin(GAME_VALUE_SETS), pEnd, set,
                       [](const CGameValueSet &s, std::string_view n) {
                         return std::string_view(s.m_pName) < n;
                       });
  return pIt != pEnd && std::string_view(pIt->m_pName) == set ? pIt : nullptr;
}

} // namespace

std::optional<int32_t> Find(std::string_view set, std::string_view entry) {
  const CGameValueSet *pS = FindSet(set);
  if (!pS)
    return std::nullopt;
  const uint32_t *pBegin = GAME_VALUE_BY_NAME + pS->m_nFirst;
  const uint32_t *pEnd = pBegin + pS->m_nCount;
  const uint32_t *pIt =
      std::lower_bound(pBegin, pEnd, entry, [](uint32_t i, std::string_view n) {
        return std::string_view(GAME_VALUE_ENTRIES[i].m_pName) < n;
      });
  if (pIt == pEnd ||
      std::string_view(GAME_VALUE_ENTRIES[*pIt].m_pName) != entry)
    return std::nullopt;
  return GAME_VALUE_ENTRIES[*pIt].m_nValue;
}

bool HasSet(std::string_view set) { return FindSet(set) != nullptr; }

uint32_t Count(std::string_view set) {
  const CGameValueSet *pS = FindSet(set);
  return pS ? pS->m_nCount : 0;
}

std::optional<CEntry> EntryAt(std::string_view set, uint32_t index) {
  const CGameValueSet *pS = FindSet(set);
  if (!pS || index >= pS->m_nCount)
    return std::nullopt;
  const CGameValueEntry &e = GAME_VALUE_ENTRIES[pS->m_nFirst + index];
  return CEntry{e.m_pName, e.m_nValue};
}

std::optional<std::string_view> NameOf(std::string_view set, int32_t value) {
  const CGameValueSet *pS = FindSet(set);
  if (!pS)
    return std::nullopt;
  for (uint32_t i = 0; i < pS->m_nCount; ++i) {
    const CGameValueEntry &e = GAME_VALUE_ENTRIES[pS->m_nFirst + i];
    if (e.m_nValue == value && !(e.m_nFlags & ALIAS))
      return std::string_view(e.m_pName);
  }
  return std::nullopt;
}

} // namespace gtasamf::game_values
