// The index (spec 008, data-model.md "Index", research R6/R7): for every key,
// the file of the highest enabled entry that has it; conflicts; per-entry
// counts. Immutable once built, so the game's threads (the streaming reader,
// the audio stream thread) read it without locks.
#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/resources/packs.h"
#include "common/resources/priority_list.h"

namespace gtasamf::resources {

struct IndexedFile {
  const AssetFile *file = nullptr; // owned by Index::entries
  int entry = -1;                  // index into Index::entries
};

struct Conflict {
  std::string key;
  int winner = -1;
  std::vector<int> others;
};

struct EntryState {
  bool enabled = false;
  std::size_t files = 0, in_use = 0;
  std::vector<std::string> overridden; // keys a higher entry supplies
};

struct Index {
  std::vector<Entry>
      entries; // in priority order, highest first (enabled and disabled)
  std::vector<EntryState> state; // per entry
  std::unordered_map<std::string, IndexedFile> files;
  std::vector<Conflict> conflicts; // keys several enabled entries have, by key

  const IndexedFile *find(const std::string &key) const {
    auto it = files.find(key);
    return it == files.end() ? nullptr : &it->second;
  }
};

// Builds the index for these entries in this order (ListItem order; entries not
// listed are skipped).
std::shared_ptr<const Index> build_index(std::vector<Entry> entries,
                                         const std::vector<ListItem> &order);

// The current index, swapped atomically. Readers get a raw pointer valid until
// stop(): a replaced index is kept (changes are rare and user-driven) and freed
// only when the session ends.
class IndexHolder {
public:
  const Index *current() const {
    return current_.load(std::memory_order_acquire);
  }
  void publish(std::shared_ptr<const Index> next);
  void clear(); // only when no game thread can be reading (the session's stop)

private:
  std::atomic<const Index *> current_{nullptr};
  std::mutex keep_mutex_;
  std::vector<std::shared_ptr<const Index>> keep_;
};

} // namespace gtasamf::resources
