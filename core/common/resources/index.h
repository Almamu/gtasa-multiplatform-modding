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

struct CIndexedFile {
  const CAssetFile *m_pFile = nullptr; // owned by Index::entries
  int m_nEntry = -1;                   // index into Index::entries
};

struct CConflict {
  std::string m_Key;
  int m_nWinner = -1;
  std::vector<int> m_Others;
};

struct CEntryState {
  bool m_bEnabled = false;
  size_t m_nFiles = 0, m_nInUse = 0;
  std::vector<std::string> m_Overridden; // keys a higher entry supplies
};

struct CIndex {
  std::vector<CEntry>
      m_Entries; // in priority order, highest first (enabled and disabled)
  std::vector<CEntryState> m_State; // per entry
  std::unordered_map<std::string, CIndexedFile> m_Files;
  std::vector<CConflict>
      m_Conflicts; // keys several enabled entries have, by key

  const CIndexedFile *Find(const std::string &key) const {
    auto it = m_Files.find(key);
    return it == m_Files.end() ? nullptr : &it->second;
  }
};

// Builds the index for these entries in this order (ListItem order; entries not
// listed are skipped).
std::shared_ptr<const CIndex> BuildIndex(std::vector<CEntry> entries,
                                         const std::vector<CListItem> &order);

// The current index, swapped atomically. Readers get a raw pointer valid until
// stop(): a replaced index is kept (changes are rare and user-driven) and freed
// only when the session ends.
class CIndexHolder {
public:
  const CIndex *Current() const {
    return m_Current.load(std::memory_order_acquire);
  }
  void Publish(std::shared_ptr<const CIndex> next);
  void Clear(); // only when no game thread can be reading (the session's stop)

private:
  std::atomic<const CIndex *> m_Current{nullptr};
  std::mutex m_KeepMutex;
  std::vector<std::shared_ptr<const CIndex>> m_Keep;
};

} // namespace gtasamf::resources
