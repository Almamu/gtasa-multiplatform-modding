#include "common/symbol_table.h"

#include <algorithm>
#include <utility>

namespace gtasamf {

const char *ToString(eSymbolsReason reason) {
  switch (reason) {
  case SYMBOLS_NOT_LOADED:
    return "not-loaded";
  case SYMBOLS_MISSING:
    return "missing";
  case SYMBOLS_UNREADABLE:
    return "unreadable";
  case SYMBOLS_MISMATCH:
    return "mismatch";
  case SYMBOLS_DAMAGED:
    return "damaged";
  }
  return "?";
}

const char *ToString(eLookupStatus status) {
  switch (status) {
  case LOOKUP_FOUND:
    return "found";
  case LOOKUP_MISSING:
    return "missing";
  case LOOKUP_AMBIGUOUS:
    return "ambiguous";
  case LOOKUP_UNAVAILABLE:
    return "unavailable";
  }
  return "?";
}

CSymbolTable CSymbolTable::Unavailable(eSymbolsReason reason,
                                       std::string detail, uint32_t line) {
  CSymbolTable t;
  t.m_Reason = reason;
  t.m_Detail = std::move(detail);
  t.m_nLine = line;
  return t;
}

CSymbolTable CSymbolTable::Build(const CSymbolsFile &file, CImageRange image,
                                 const Sha256Digest &exeSha) {
  CSymbolTable t;
  t.m_BuildRaw = std::string(file.m_Build.m_Raw);
  t.m_Revision = file.m_Build.m_Revision ? std::string(*file.m_Build.m_Revision)
                                         : std::string();
  t.m_FileSha = file.m_Build.m_Sha256;
  t.m_ExeSha = exeSha;

  // FR-005: only the running executable's own file is used
  if (file.m_Build.m_Sha256 != exeSha) {
    t.m_Reason = SYMBOLS_MISMATCH;
    return t;
  }

  // research R4: a relocatable file moves by (actual base - its base); a fixed
  // one never moves
  const uint64_t delta = file.m_Build.m_Placement == PLACEMENT_RELOCATABLE
                             ? image.m_nBase - file.m_Build.m_nBase
                             : 0;

  struct CItem {
    std::string_view m_Name;
    uint64_t m_nAddress;
  };
  std::vector<CItem> items;
  items.reserve(file.m_Symbols.size());
  for (const CParsedSymbol &s : file.m_Symbols) {
    const uint64_t a = s.m_nAddress + delta;
    if (a < image.m_nBase || a - image.m_nBase >= image.m_nSize) {
      CSymbolTable bad =
          Unavailable(SYMBOLS_DAMAGED, "address outside the image", s.m_nLine);
      bad.m_BuildRaw = std::move(t.m_BuildRaw);
      bad.m_Revision = std::move(t.m_Revision);
      bad.m_FileSha = t.m_FileSha;
      bad.m_ExeSha = t.m_ExeSha;
      return bad;
    }
    items.push_back({s.m_Name, a});
    // the stable key is a name too (contracts/symbols-file-format.md, Keys):
    // code can find a symbol by either
    if (!s.m_Key.empty() && s.m_Key != s.m_Name)
      items.push_back({s.m_Key, a});
  }

  std::sort(items.begin(), items.end(), [](const CItem &x, const CItem &y) {
    return x.m_Name != y.m_Name ? x.m_Name < y.m_Name
                                : x.m_nAddress < y.m_nAddress;
  });
  // research R5: identical lines are one symbol
  items.erase(std::unique(items.begin(), items.end(),
                          [](const CItem &x, const CItem &y) {
                            return x.m_Name == y.m_Name &&
                                   x.m_nAddress == y.m_nAddress;
                          }),
              items.end());

  size_t total = 0;
  for (const CItem &i : items)
    total += i.m_Name.size();
  t.m_Names.reserve(total);
  t.m_Entries.reserve(items.size());
  for (const CItem &i : items) {
    t.m_Entries.push_back({static_cast<uint32_t>(t.m_Names.size()),
                           static_cast<uint32_t>(i.m_Name.size()), i.m_nAddress,
                           false});
    t.m_Names.append(i.m_Name);
  }

  // a name at two or more addresses is ambiguous
  for (size_t i = 0; i < t.m_Entries.size();) {
    size_t j = i + 1;
    while (j < t.m_Entries.size() &&
           t.NameOf(t.m_Entries[j]) == t.NameOf(t.m_Entries[i]))
      ++j;
    if (j - i > 1) {
      for (size_t k = i; k < j; ++k)
        t.m_Entries[k].m_bAmbiguous = true;
      ++t.m_nAmbiguousNames;
    }
    i = j;
  }

  t.m_bLoaded = true;
  t.m_Reason = SYMBOLS_NOT_LOADED;
  return t;
}

CLookupResult CSymbolTable::Lookup(std::string_view name) const {
  // "key\tdecorated" (GTASAMF_SYMBOL): the key first, the decorated name for a
  // file without keys
  if (size_t tab = name.find('\t'); tab != std::string_view::npos) {
    CLookupResult r = Lookup(name.substr(0, tab));
    if (r.m_Status != LOOKUP_MISSING)
      return r;
    return Lookup(name.substr(tab + 1));
  }
  if (!m_bLoaded)
    return {LOOKUP_UNAVAILABLE, 0};
  auto it = std::lower_bound(
      m_Entries.begin(), m_Entries.end(), name,
      [this](const CEntry &e, std::string_view n) { return NameOf(e) < n; });
  if (it == m_Entries.end() || NameOf(*it) != name)
    return {LOOKUP_MISSING, 0};
  if (it->m_bAmbiguous)
    return {LOOKUP_AMBIGUOUS, 0};
  return {LOOKUP_FOUND, it->m_nAddress};
}

void CSymbolTable::Release() {
  std::string().swap(m_Names);
  std::vector<CEntry>().swap(m_Entries);
  m_nAmbiguousNames = 0;
  m_bLoaded = false;
  m_Reason = SYMBOLS_NOT_LOADED;
}

size_t CSymbolTable::MemoryBytes() const {
  return m_Names.capacity() + m_Entries.capacity() * sizeof(CEntry) +
         m_BuildRaw.capacity() + m_Revision.capacity() + m_Detail.capacity();
}

} // namespace gtasamf
