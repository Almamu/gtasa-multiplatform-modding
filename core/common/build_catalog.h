// Build catalog and classification (contracts/build-catalog-format.md,
// data-model.md). The built-in table is generated from data/builds/*.tsv at
// build time.
#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "common/sha256.h"

namespace gtasamf {

enum ePlatform { PLATFORM_PC_WIN32_X86 };
enum eClassification { CLASSIFICATION_SUPPORTED, CLASSIFICATION_UNSUPPORTED };

struct CCatalogEntry {
  Sha256Digest m_Sha256;
  ePlatform m_Platform;
  const char *m_pName;
  eClassification m_Classification;
  const char *m_pSource;
};

struct CBuildMatch {
  enum eKind { MATCH_SUPPORTED, MATCH_UNSUPPORTED, MATCH_UNKNOWN } m_Kind;
  const CCatalogEntry *m_pEntry; // null when Unknown
};

std::span<const CCatalogEntry> BuiltinCatalog();

// Pure: same platform and hash -> that row's classification; anything else ->
// Unknown.
CBuildMatch Classify(const Sha256Digest &sha, ePlatform platform,
                     std::span<const CCatalogEntry> catalog);

const char *ToString(ePlatform platform); // "pc-win32-x86"
const char *
ToString(CBuildMatch::eKind kind); // "supported" / "unsupported" / "unknown"

// Test helper: parses a catalog TSV with the same rules as
// cmake/GenerateBuildCatalog.cmake.
struct CParsedCatalog {
  bool m_bOk = false;
  std::string m_Error;
  std::deque<std::string>
      m_Strings; // owns the names/sources the entries point into
  std::vector<CCatalogEntry> m_Entries;
};
CParsedCatalog ParseCatalogTsv(std::string_view text);

} // namespace gtasamf
