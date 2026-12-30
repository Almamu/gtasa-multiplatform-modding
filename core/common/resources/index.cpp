// Spec 008: building and publishing the index.
#include "common/resources/index.h"

#include <algorithm>
#include <map>

namespace gtasamf::resources {

std::shared_ptr<const Index> build_index(std::vector<Entry> entries, const std::vector<ListItem>& order)
{
    auto idx = std::make_shared<Index>();
    std::map<std::string, std::size_t> by_id;
    for (std::size_t i = 0; i < entries.size(); ++i) by_id[entries[i].id] = i;
    std::vector<bool> enabled;
    for (const ListItem& item : order) {
        auto it = by_id.find(item.id);
        if (it == by_id.end()) continue;
        idx->entries.push_back(std::move(entries[it->second]));
        enabled.push_back(item.enabled);
        by_id.erase(it);
    }
    idx->state.resize(idx->entries.size());
    std::map<std::string, Conflict> conflicts;
    for (std::size_t e = 0; e < idx->entries.size(); ++e) {
        EntryState& st = idx->state[e];
        st.enabled = enabled[e];
        st.files = idx->entries[e].files.size();
        if (!st.enabled) continue;
        for (const AssetFile& f : idx->entries[e].files) {
            auto [it, inserted] = idx->files.try_emplace(f.key, IndexedFile{&f, static_cast<int>(e)});
            if (inserted) {
                ++st.in_use;
                continue;
            }
            st.overridden.push_back(f.key);
            Conflict& c = conflicts[f.key];
            c.key = f.key;
            c.winner = it->second.entry;
            c.others.push_back(static_cast<int>(e));
        }
    }
    for (auto& [key, c] : conflicts) idx->conflicts.push_back(std::move(c));
    return idx;
}

void IndexHolder::publish(std::shared_ptr<const Index> next)
{
    const Index* raw = next.get();
    {
        std::lock_guard<std::mutex> lock(keep_mutex_);
        keep_.push_back(std::move(next));
    }
    current_.store(raw, std::memory_order_release);
}

void IndexHolder::clear()
{
    current_.store(nullptr, std::memory_order_release);
    std::lock_guard<std::mutex> lock(keep_mutex_);
    keep_.clear();
}

} // namespace gtasamf::resources
