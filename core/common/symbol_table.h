// The symbols the core holds after loading the game build's symbols file, and the lookup later
// features use (specs/003-asi-symbol-loading, data-model.md, contracts/symbol-lookup.md).
// Internal to the core: never part of the loader↔core ABI or the host interface, never given to
// mods. Platform-neutral.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "common/sha256.h"
#include "common/symbols_file.h"

namespace gtasamf {

// The running main module's image: every symbol must land in [base, base + size).
struct ImageRange {
    std::uint64_t base = 0;
    std::uint64_t size = 0;
};

enum class SymbolsReason { NotLoaded, Missing, Unreadable, Mismatch, Damaged };

enum class LookupStatus { Found, Missing, Ambiguous, Unavailable };

// A symbol as code names it: its stable key (the symbols file's `key:` field), then, after a tab, its
// decorated name for a file without keys. lookup() tries the key first. Keys don't change when a
// member's access, static, virtual, return type or calling convention does (contracts/symbols-file-format.md,
// Keys); decorated names do.
#define GTASAMF_SYMBOL(key, decorated) key "\t" decorated

// A name for logs: the key of a GTASAMF_SYMBOL, else the name.
inline std::string_view symbol_display(std::string_view name) { return name.substr(0, name.find('\t')); }

struct LookupResult {
    LookupStatus status = LookupStatus::Unavailable;
    std::uint64_t address = 0; // only meaningful when Found
};

const char* to_string(SymbolsReason reason);
const char* to_string(LookupStatus status);

class SymbolTable {
public:
    // Not loaded: every lookup is unavailable.
    SymbolTable() = default;

    // From a parsed file: loaded, or unavailable with reason Mismatch (the build line's sha256
    // isn't the running exe's) or Damaged (an address outside `image`, with its line).
    static SymbolTable build(const SymbolsFile& file, ImageRange image, const Sha256Digest& exe_sha);

    // For the reasons the backend finds before parsing (Missing, Unreadable, Damaged).
    static SymbolTable unavailable(SymbolsReason reason, std::string detail = {},
                                   std::uint32_t line = 0);

    LookupResult lookup(std::string_view name) const;

    // Frees the table; every later lookup is unavailable.
    void release();

    bool loaded() const { return loaded_; }
    SymbolsReason reason() const { return reason_; }
    const std::string& detail() const { return detail_; }
    std::uint32_t line() const { return line_; }

    std::size_t symbol_count() const { return entries_.size(); }
    std::size_t ambiguous_count() const { return ambiguous_names_; }
    std::size_t memory_bytes() const;

    // From the file's build line (also set on a Mismatch).
    const std::string& build_line() const { return build_raw_; }
    const std::string& revision() const { return revision_; } // empty when the file has none
    const Sha256Digest& file_sha256() const { return file_sha_; }
    const Sha256Digest& exe_sha256() const { return exe_sha_; }

private:
    struct Entry {
        std::uint32_t name_offset;
        std::uint32_t name_length;
        std::uint64_t address; // in the running process
        bool ambiguous;
    };

    std::string_view name_of(const Entry& e) const
    {
        return std::string_view(names_).substr(e.name_offset, e.name_length);
    }

    bool loaded_ = false;
    SymbolsReason reason_ = SymbolsReason::NotLoaded;
    std::string detail_;
    std::uint32_t line_ = 0;

    std::string names_;           // every name, back to back
    std::vector<Entry> entries_;  // sorted by name, then address; identical lines collapsed
    std::size_t ambiguous_names_ = 0;

    std::string build_raw_;
    std::string revision_;
    Sha256Digest file_sha_{};
    Sha256Digest exe_sha_{};
};

} // namespace gtasamf
