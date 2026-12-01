// Build catalog and classification (contracts/build-catalog-format.md, data-model.md).
// The built-in table is generated from data/builds/*.tsv at build time.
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

enum class Platform { PcWin32X86 };
enum class Classification { Supported, Unsupported };

struct CatalogEntry {
    Sha256Digest sha256;
    Platform platform;
    const char* name;
    Classification classification;
    const char* source;
};

struct BuildMatch {
    enum Kind { Supported, Unsupported, Unknown } kind;
    const CatalogEntry* entry; // null when Unknown
};

std::span<const CatalogEntry> builtin_catalog();

// Pure: same platform and hash -> that row's classification; anything else -> Unknown.
BuildMatch classify(const Sha256Digest& sha, Platform platform,
                    std::span<const CatalogEntry> catalog);

const char* to_string(Platform platform);       // "pc-win32-x86"
const char* to_string(BuildMatch::Kind kind);   // "supported" / "unsupported" / "unknown"

// Test helper: parses a catalog TSV with the same rules as cmake/GenerateBuildCatalog.cmake.
struct ParsedCatalog {
    bool ok = false;
    std::string error;
    std::deque<std::string> strings; // owns the names/sources the entries point into
    std::vector<CatalogEntry> entries;
};
ParsedCatalog parse_catalog_tsv(std::string_view text);

} // namespace gtasamf
