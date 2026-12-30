#include "common/symbol_table.h"

#include <algorithm>
#include <utility>

namespace gtasamf {

const char *to_string(SymbolsReason reason) {
  switch (reason) {
  case SymbolsReason::NotLoaded:
    return "not-loaded";
  case SymbolsReason::Missing:
    return "missing";
  case SymbolsReason::Unreadable:
    return "unreadable";
  case SymbolsReason::Mismatch:
    return "mismatch";
  case SymbolsReason::Damaged:
    return "damaged";
  }
  return "?";
}

const char *to_string(LookupStatus status) {
  switch (status) {
  case LookupStatus::Found:
    return "found";
  case LookupStatus::Missing:
    return "missing";
  case LookupStatus::Ambiguous:
    return "ambiguous";
  case LookupStatus::Unavailable:
    return "unavailable";
  }
  return "?";
}

SymbolTable SymbolTable::unavailable(SymbolsReason reason, std::string detail,
                                     std::uint32_t line) {
  SymbolTable t;
  t.reason_ = reason;
  t.detail_ = std::move(detail);
  t.line_ = line;
  return t;
}

SymbolTable SymbolTable::build(const SymbolsFile &file, ImageRange image,
                               const Sha256Digest &exe_sha) {
  SymbolTable t;
  t.build_raw_ = std::string(file.build.raw);
  t.revision_ =
      file.build.revision ? std::string(*file.build.revision) : std::string();
  t.file_sha_ = file.build.sha256;
  t.exe_sha_ = exe_sha;

  // FR-005: only the running executable's own file is used
  if (file.build.sha256 != exe_sha) {
    t.reason_ = SymbolsReason::Mismatch;
    return t;
  }

  // research R4: a relocatable file moves by (actual base - its base); a fixed
  // one never moves
  const std::uint64_t delta = file.build.placement == Placement::Relocatable
                                  ? image.base - file.build.base
                                  : 0;

  struct Item {
    std::string_view name;
    std::uint64_t address;
  };
  std::vector<Item> items;
  items.reserve(file.symbols.size());
  for (const ParsedSymbol &s : file.symbols) {
    const std::uint64_t a = s.address + delta;
    if (a < image.base || a - image.base >= image.size) {
      SymbolTable bad = unavailable(SymbolsReason::Damaged,
                                    "address outside the image", s.line);
      bad.build_raw_ = std::move(t.build_raw_);
      bad.revision_ = std::move(t.revision_);
      bad.file_sha_ = t.file_sha_;
      bad.exe_sha_ = t.exe_sha_;
      return bad;
    }
    items.push_back({s.name, a});
    // the stable key is a name too (contracts/symbols-file-format.md, Keys):
    // code can find a symbol by either
    if (!s.key.empty() && s.key != s.name)
      items.push_back({s.key, a});
  }

  std::sort(items.begin(), items.end(), [](const Item &x, const Item &y) {
    return x.name != y.name ? x.name < y.name : x.address < y.address;
  });
  // research R5: identical lines are one symbol
  items.erase(std::unique(items.begin(), items.end(),
                          [](const Item &x, const Item &y) {
                            return x.name == y.name && x.address == y.address;
                          }),
              items.end());

  std::size_t total = 0;
  for (const Item &i : items)
    total += i.name.size();
  t.names_.reserve(total);
  t.entries_.reserve(items.size());
  for (const Item &i : items) {
    t.entries_.push_back({static_cast<std::uint32_t>(t.names_.size()),
                          static_cast<std::uint32_t>(i.name.size()), i.address,
                          false});
    t.names_.append(i.name);
  }

  // a name at two or more addresses is ambiguous
  for (std::size_t i = 0; i < t.entries_.size();) {
    std::size_t j = i + 1;
    while (j < t.entries_.size() &&
           t.name_of(t.entries_[j]) == t.name_of(t.entries_[i]))
      ++j;
    if (j - i > 1) {
      for (std::size_t k = i; k < j; ++k)
        t.entries_[k].ambiguous = true;
      ++t.ambiguous_names_;
    }
    i = j;
  }

  t.loaded_ = true;
  t.reason_ = SymbolsReason::NotLoaded;
  return t;
}

LookupResult SymbolTable::lookup(std::string_view name) const {
  // "key\tdecorated" (GTASAMF_SYMBOL): the key first, the decorated name for a
  // file without keys
  if (std::size_t tab = name.find('\t'); tab != std::string_view::npos) {
    LookupResult r = lookup(name.substr(0, tab));
    if (r.status != LookupStatus::Missing)
      return r;
    return lookup(name.substr(tab + 1));
  }
  if (!loaded_)
    return {LookupStatus::Unavailable, 0};
  auto it = std::lower_bound(
      entries_.begin(), entries_.end(), name,
      [this](const Entry &e, std::string_view n) { return name_of(e) < n; });
  if (it == entries_.end() || name_of(*it) != name)
    return {LookupStatus::Missing, 0};
  if (it->ambiguous)
    return {LookupStatus::Ambiguous, 0};
  return {LookupStatus::Found, it->address};
}

void SymbolTable::release() {
  std::string().swap(names_);
  std::vector<Entry>().swap(entries_);
  ambiguous_names_ = 0;
  loaded_ = false;
  reason_ = SymbolsReason::NotLoaded;
}

std::size_t SymbolTable::memory_bytes() const {
  return names_.capacity() + entries_.capacity() * sizeof(Entry) +
         build_raw_.capacity() + revision_.capacity() + detail_.capacity();
}

} // namespace gtasamf
