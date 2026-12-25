// Opaque handles for what mods create (spec 006, data-model.md "Handles"; constitution VII): a
// 32-bit value, the slot's index + 1 in the low 16 bits and a generation in the high 16, so a stale
// handle never reaches a reused slot. Each handle belongs to one mod: any other mod gets "not found"
// (GTASAMF_E_HANDLE), as does a removed or made-up one. Limits are per mod.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace gtasamf::mods {

using Handle = std::int32_t;
using OwnerId = int; // the mod's slot in the manager

// data-model.md "Handles": blips 64, textures 32, page 1, debug entries 128 per mod.
inline constexpr std::size_t kMaxBlips = 64;
inline constexpr std::size_t kMaxTextures = 32;
inline constexpr std::size_t kMaxPages = 1;
inline constexpr std::size_t kMaxDebugEntries = 128;

template <typename T>
class HandleTable {
public:
    explicit HandleTable(std::size_t per_owner_limit) : limit_(per_owner_limit) {}

    // A new handle for `owner`, or nullopt at the owner's limit (GTASAMF_E_LIMIT).
    std::optional<Handle> create(OwnerId owner, T value)
    {
        if (count(owner) >= limit_) return std::nullopt;
        std::size_t i = 0;
        while (i < slots_.size() && slots_[i].live) ++i;
        if (i == slots_.size()) {
            if (slots_.size() >= 0xFFFF) return std::nullopt;
            slots_.push_back({});
        }
        Slot& s = slots_[i];
        s.live = true;
        s.owner = owner;
        s.generation = static_cast<std::uint16_t>(s.generation + 1 == 0 ? 1 : s.generation + 1);
        s.value = std::move(value);
        return static_cast<Handle>((static_cast<std::uint32_t>(s.generation) << 16) | static_cast<std::uint32_t>(i + 1));
    }

    // The value, or nullptr when `h` isn't a live handle of `owner`.
    T* get(OwnerId owner, Handle h)
    {
        Slot* s = find(owner, h);
        return s ? &s->value : nullptr;
    }

    bool remove(OwnerId owner, Handle h, const std::function<void(T&)>& on_remove = {})
    {
        Slot* s = find(owner, h);
        if (!s) return false;
        if (on_remove) on_remove(s->value);
        s->live = false;
        s->value = T{};
        return true;
    }

    // Removes all of `owner`'s handles (a mod unloaded or stopped).
    void remove_owner(OwnerId owner, const std::function<void(T&)>& on_remove = {})
    {
        for (Slot& s : slots_)
            if (s.live && s.owner == owner) {
                if (on_remove) on_remove(s.value);
                s.live = false;
                s.value = T{};
            }
    }

    std::size_t count(OwnerId owner) const
    {
        std::size_t n = 0;
        for (const Slot& s : slots_) n += s.live && s.owner == owner;
        return n;
    }

    template <typename F>
    void for_each(F&& f)
    {
        for (std::size_t i = 0; i < slots_.size(); ++i)
            if (slots_[i].live)
                f(static_cast<Handle>((static_cast<std::uint32_t>(slots_[i].generation) << 16) |
                                      static_cast<std::uint32_t>(i + 1)),
                  slots_[i].owner, slots_[i].value);
    }

private:
    struct Slot {
        bool live = false;
        OwnerId owner = -1;
        std::uint16_t generation = 0;
        T value{};
    };

    Slot* find(OwnerId owner, Handle h)
    {
        std::uint32_t u = static_cast<std::uint32_t>(h);
        std::uint32_t index = u & 0xFFFF;
        std::uint16_t gen = static_cast<std::uint16_t>(u >> 16);
        if (index == 0 || index > slots_.size()) return nullptr;
        Slot& s = slots_[index - 1];
        if (!s.live || s.generation != gen || s.owner != owner) return nullptr;
        return &s;
    }

    std::size_t limit_;
    std::vector<Slot> slots_;
};

} // namespace gtasamf::mods
