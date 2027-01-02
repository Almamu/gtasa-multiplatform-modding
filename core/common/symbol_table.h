// The symbols the core holds after loading the game build's symbols file, and
// the lookup later features use (specs/003-asi-symbol-loading, data-model.md,
// contracts/symbol-lookup.md). Internal to the core: never part of the
// loader↔core ABI or the host interface, never given to mods. Platform-neutral.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "common/modding_file.h"
#include "common/sha256.h"
#include "common/symbols_file.h"

namespace gtasamf {

// The running main module's image: every symbol must land in [base, base +
// size).
struct CImageRange {
  uint64_t m_nBase = 0;
  uint64_t m_nSize = 0;
};

enum eSymbolsReason {
  SYMBOLS_NOT_LOADED,
  SYMBOLS_MISSING,
  SYMBOLS_UNREADABLE,
  SYMBOLS_MISMATCH,
  SYMBOLS_DAMAGED
};

enum eLookupStatus {
  LOOKUP_FOUND,
  LOOKUP_MISSING,
  LOOKUP_AMBIGUOUS,
  LOOKUP_UNAVAILABLE
};

// A symbol as code names it: its stable key (the symbols file's `key:` field),
// then, after a tab, its decorated name for a file without keys. lookup() tries
// the key first. Keys don't change when a member's access, static, virtual,
// return type or calling convention does (contracts/symbols-file-format.md,
// Keys); decorated names do.
#define GTASAMF_SYMBOL(key, decorated) key "\t" decorated

// A name for logs: the key of a GTASAMF_SYMBOL, else the name.
inline std::string_view SymbolDisplay(std::string_view name) {
  return name.substr(0, name.find('\t'));
}

struct CLookupResult {
  eLookupStatus m_Status = LOOKUP_UNAVAILABLE;
  uint64_t m_nAddress = 0; // only meaningful when Found
};

const char *ToString(eSymbolsReason reason);
const char *ToString(eLookupStatus status);

class CSymbolTable {
public:
  // Not loaded: every lookup is unavailable.
  CSymbolTable() = default;

  // From a parsed file: loaded, or unavailable with reason Mismatch (the build
  // line's sha256 isn't the running exe's) or Damaged (an address outside
  // `image`, with its line).
  static CSymbolTable Build(const CSymbolsFile &file, CImageRange image,
                            const Sha256Digest &exeSha);

  // From a parsed SDK v1 game manifest (spec 010): the same outcomes, with the
  // manifest's identity (build_id vs the running exe's SHA-256) and its RVA
  // address semantics (relocatable: actual base + rva; fixed: image_base +
  // rva). BuildLine() carries "<generator> <target_triple>" (either part
  // omitted when absent; both absent: "modding format_version=1") and
  // Revision() the source_revision, for the log (010's log-format-delta).
  static CSymbolTable Build(const CModdingManifest &manifest, CImageRange image,
                            const Sha256Digest &exeSha);

  // For the reasons the backend finds before parsing (Missing, Unreadable,
  // Damaged).
  static CSymbolTable Unavailable(eSymbolsReason reason,
                                  std::string detail = {}, uint32_t line = 0);

  CLookupResult Lookup(std::string_view name) const;

  // Frees the table; every later lookup is unavailable.
  void Release();

  bool Loaded() const { return m_bLoaded; }
  eSymbolsReason Reason() const { return m_Reason; }
  const std::string &Detail() const { return m_Detail; }
  uint32_t Line() const { return m_nLine; }

  size_t SymbolCount() const { return m_Entries.size(); }
  size_t AmbiguousCount() const { return m_nAmbiguousNames; }
  size_t MemoryBytes() const;

  // From the file's build line (also set on a Mismatch).
  const std::string &BuildLine() const { return m_BuildRaw; }
  const std::string &Revision() const {
    return m_Revision;
  } // empty when the file has none
  const Sha256Digest &FileSha256() const { return m_FileSha; }
  const Sha256Digest &ExeSha256() const { return m_ExeSha; }

private:
  // One name at an address, before sorting (both Builds).
  struct CItem {
    std::string_view m_Name;
    uint64_t m_nAddress;
  };

  // The shared tail of both Builds: sort by name then address, collapse
  // identical entries, mark the names at several addresses ambiguous, and mark
  // the table loaded. The identity fields must be set already.
  void Assemble(std::vector<CItem> &items);

  struct CEntry {
    uint32_t m_nNameOffset;
    uint32_t m_nNameLength;
    uint64_t m_nAddress; // in the running process
    bool m_bAmbiguous;
  };

  std::string_view NameOf(const CEntry &e) const {
    return std::string_view(m_Names).substr(e.m_nNameOffset, e.m_nNameLength);
  }

  bool m_bLoaded = false;
  eSymbolsReason m_Reason = SYMBOLS_NOT_LOADED;
  std::string m_Detail;
  uint32_t m_nLine = 0;

  std::string m_Names; // every name, back to back
  std::vector<CEntry>
      m_Entries; // sorted by name, then address; identical lines collapsed
  size_t m_nAmbiguousNames = 0;

  std::string m_BuildRaw;
  std::string m_Revision;
  Sha256Digest m_FileSha{};
  Sha256Digest m_ExeSha{};
};

} // namespace gtasamf
