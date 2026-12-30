// Opaque handles for what mods create (spec 006, data-model.md "Handles";
// constitution VII): a 32-bit value, the slot's index + 1 in the low 16 bits
// and a generation in the high 16, so a stale handle never reaches a reused
// slot. Each handle belongs to one mod: any other mod gets "not found"
// (GTASAMF_E_HANDLE), as does a removed or made-up one. Limits are per mod.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace gtasamf::mods {

using Handle = int32_t;
using OwnerId = int; // the mod's slot in the manager

// data-model.md "Handles": blips 64, textures 32, page 1, debug entries 128 per
// mod.
inline constexpr size_t MAX_BLIPS = 64;
inline constexpr size_t MAX_TEXTURES = 32;
inline constexpr size_t MAX_PAGES = 1;
inline constexpr size_t MAX_DEBUG_ENTRIES = 128;

template <typename T> class CHandleTable {
public:
  explicit CHandleTable(size_t perOwnerLimit) : m_nLimit(perOwnerLimit) {}

  // A new handle for `owner`, or nullopt at the owner's limit
  // (GTASAMF_E_LIMIT).
  std::optional<Handle> Create(OwnerId owner, T value) {
    if (Count(owner) >= m_nLimit)
      return std::nullopt;
    size_t i = 0;
    while (i < m_Slots.size() && m_Slots[i].m_bLive)
      ++i;
    if (i == m_Slots.size()) {
      if (m_Slots.size() >= 0xFFFF)
        return std::nullopt;
      m_Slots.push_back({});
    }
    CSlot &s = m_Slots[i];
    s.m_bLive = true;
    s.m_Owner = owner;
    s.m_nGeneration = static_cast<uint16_t>(
        s.m_nGeneration + 1 == 0 ? 1 : s.m_nGeneration + 1);
    s.m_Value = std::move(value);
    return static_cast<Handle>((static_cast<uint32_t>(s.m_nGeneration) << 16) |
                               static_cast<uint32_t>(i + 1));
  }

  // The value, or nullptr when `h` isn't a live handle of `owner`.
  T *Get(OwnerId owner, Handle h) {
    CSlot *pS = Find(owner, h);
    return pS ? &pS->m_Value : nullptr;
  }

  bool Remove(OwnerId owner, Handle h,
              const std::function<void(T &)> &onRemove = {}) {
    CSlot *pS = Find(owner, h);
    if (!pS)
      return false;
    if (onRemove)
      onRemove(pS->m_Value);
    pS->m_bLive = false;
    pS->m_Value = T{};
    return true;
  }

  // Removes all of `owner`'s handles (a mod unloaded or stopped).
  void RemoveOwner(OwnerId owner,
                   const std::function<void(T &)> &onRemove = {}) {
    for (CSlot &s : m_Slots)
      if (s.m_bLive && s.m_Owner == owner) {
        if (onRemove)
          onRemove(s.m_Value);
        s.m_bLive = false;
        s.m_Value = T{};
      }
  }

  size_t Count(OwnerId owner) const {
    size_t n = 0;
    for (const CSlot &s : m_Slots)
      n += s.m_bLive && s.m_Owner == owner;
    return n;
  }

  template <typename F> void ForEach(F &&f) {
    for (size_t i = 0; i < m_Slots.size(); ++i)
      if (m_Slots[i].m_bLive)
        f(static_cast<Handle>(
              (static_cast<uint32_t>(m_Slots[i].m_nGeneration) << 16) |
              static_cast<uint32_t>(i + 1)),
          m_Slots[i].m_Owner, m_Slots[i].m_Value);
  }

private:
  struct CSlot {
    bool m_bLive = false;
    OwnerId m_Owner = -1;
    uint16_t m_nGeneration = 0;
    T m_Value{};
  };

  CSlot *Find(OwnerId owner, Handle h) {
    uint32_t u = static_cast<uint32_t>(h);
    uint32_t index = u & 0xFFFF;
    uint16_t gen = static_cast<uint16_t>(u >> 16);
    if (index == 0 || index > m_Slots.size())
      return nullptr;
    CSlot &s = m_Slots[index - 1];
    if (!s.m_bLive || s.m_nGeneration != gen || s.m_Owner != owner)
      return nullptr;
    return &s;
  }

  size_t m_nLimit;
  std::vector<CSlot> m_Slots;
};

} // namespace gtasamf::mods
