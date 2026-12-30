// What a build gives the resource layer (spec 008, research R10, contracts/embed-resources.md): the
// game's streaming table and archives for archive entries; the rest of the points come in as calls
// (loose opens, sounds, tracks). Retail implements it over named data (pc_resources.cpp), sa_modern
// over its game table (embed_resource_backend.cpp), host tests with a fake.
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

namespace gtasamf::resources {

struct StreamingSlot {
    int image = 0;
    std::uint32_t posn = 0; // sectors from the archive's start
    std::uint32_t size = 0; // sectors; 0 = no position
    int status = 0;         // STRINFO_NOTLOADED 0, LOADED 1, LOADREQUESTED 2, LOADING 3, LARGEFILE 4
    int next_on_cd = -1;
};

inline constexpr std::uint32_t kSectorBytes = 2048;
inline constexpr int kStatusNotLoaded = 0, kStatusLoaded = 1;

class StreamingAccess {
public:
    virtual ~StreamingAccess() = default;

    // the archives the game registered (ms_files): their names as the game spells them
    // ("MODELS\GTA3.IMG"), the file to read their directory from, and the read handle (the top byte of
    // a CdStreamRead position)
    virtual int archive_count() const = 0;
    virtual std::string archive_name(int image) const = 0;
    virtual std::filesystem::path archive_path(int image) const = 0;
    virtual std::uint32_t archive_handle(int image) const = 0;

    virtual int slot_count() const = 0;
    virtual StreamingSlot slot(int index) const = 0;
    virtual void set_slot(int index, int image, std::uint32_t posn, std::uint32_t size) = 0;
    virtual void set_next_on_cd(int index, int next) = 0;

    // the streaming buffer's size in sectors (the largest entry; one channel's half), and growing it
    // before the game allocates it (true if it was still possible)
    virtual std::uint32_t buffer_sectors() const = 0;
    virtual bool grow_buffer(std::uint32_t sectors) = 0;

    // the streaming slot of a model or texture dictionary the game knows by name but no archive has
    // (added entries, FR-003), or -1
    virtual int slot_for_name(std::string_view entry_name) const = 0;
    // A read the core made for `channel` finished (the reader thread), for a CdStream that waits on
    // completions; polling builds ignore it.
    virtual void read_completed(int /*channel*/, bool /*ok*/) {}
};

} // namespace gtasamf::resources
