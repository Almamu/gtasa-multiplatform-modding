// Spec 008: building and publishing the index.
#include "common/resources/index.h"

#include <algorithm>
#include <map>

namespace gtasamf::resources {

std::shared_ptr<const CIndex> BuildIndex(std::vector<CEntry> entries,
                                         const std::vector<CListItem> &order) {
  auto idx = std::make_shared<CIndex>();
  std::map<std::string, size_t> byId;
  for (size_t i = 0; i < entries.size(); ++i)
    byId[entries[i].m_Id] = i;
  std::vector<bool> enabled;
  for (const CListItem &item : order) {
    auto it = byId.find(item.m_Id);
    if (it == byId.end())
      continue;
    idx->m_Entries.push_back(std::move(entries[it->second]));
    enabled.push_back(item.m_bEnabled);
    byId.erase(it);
  }
  idx->m_State.resize(idx->m_Entries.size());
  std::map<std::string, CConflict> conflicts;
  for (size_t e = 0; e < idx->m_Entries.size(); ++e) {
    CEntryState &st = idx->m_State[e];
    st.m_bEnabled = enabled[e];
    st.m_nFiles = idx->m_Entries[e].m_Files.size();
    if (!st.m_bEnabled)
      continue;
    for (const CAssetFile &f : idx->m_Entries[e].m_Files) {
      auto [it, inserted] = idx->m_Files.try_emplace(
          f.m_Key, CIndexedFile{&f, static_cast<int>(e)});
      if (inserted) {
        ++st.m_nInUse;
        continue;
      }
      st.m_Overridden.push_back(f.m_Key);
      CConflict &c = conflicts[f.m_Key];
      c.m_Key = f.m_Key;
      c.m_nWinner = it->second.m_nEntry;
      c.m_Others.push_back(static_cast<int>(e));
    }
  }
  for (auto &[key, c] : conflicts)
    idx->m_Conflicts.push_back(std::move(c));
  return idx;
}

void CIndexHolder::Publish(std::shared_ptr<const CIndex> next) {
  const CIndex *pRaw = next.get();
  {
    std::lock_guard<std::mutex> lock(m_KeepMutex);
    m_Keep.push_back(std::move(next));
  }
  m_Current.store(pRaw, std::memory_order_release);
}

void CIndexHolder::Clear() {
  m_Current.store(nullptr, std::memory_order_release);
  std::lock_guard<std::mutex> lock(m_KeepMutex);
  m_Keep.clear();
}

} // namespace gtasamf::resources
