// Archive entries served from packs (spec 008, research R2/R6, data-model.md "Streaming override").
// No stand-in archive: an overridden entry keeps its archive and position; its size becomes the pack
// file's and it's taken out of the game's batched reads (unchained on both sides); a read at its
// (archive, position) is served from the pack file on the core's own reader thread. Added entries get
// positions past their archive's end.
//
// Main thread: directory_loaded, directories_done, remap, read (the game's streaming code calls
// CdStreamRead on the main thread), status, sync, request_file_size. The reader thread only reads.
#pragma once

#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <set>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "common/resources/img_directory.h"
#include "common/resources/index.h"
#include "common/resources/resource_backend.h"

namespace gtasamf::resources {

struct StreamingProblem {
    std::string key;     // "models/gta3.img|infernus.txd"
    std::string problem; // shadowed | added-unused | unknown-archive | too-big-until-restart
};

class StreamingOverrides {
public:
    explicit StreamingOverrides(StreamingAccess& access);
    // A read the core couldn't make (the reader thread calls it): "key=... file=... offset=... sectors=... got=..."
    void on_read_failed(std::function<void(const std::string&)> report) { read_failed_ = std::move(report); }
    // The first read of each recorded entry (the game's thread that calls CdStreamRead): its key
    void on_served(std::function<void(const std::string&)> report) { served_ = std::move(report); }
    ~StreamingOverrides();

    // After the game loaded archive `image`'s directory (CStreaming::LoadCdDirectory(char const*,int),
    // after). Applies the index's entries for that archive.
    void directory_loaded(const Index* index, int image);
    // After every archive's directory (CStreaming::LoadCdDirectory(), after): added entries.
    void directories_done(const Index* index);
    // A new index while the game runs (research R6): slots not being loaded follow it; the others wait
    // for the next remap. Returns how many slots couldn't switch yet.
    int remap(const Index* index);

    // CdStreamRead(channel, buffer, posn, sectors): true if it was a recorded position (queued to the
    // reader); false: the game's own read.
    bool read(int channel, void* buffer, std::uint32_t posn, std::uint32_t sectors);
    // CdStreamGetStatus / CdStreamSync for a channel the core is reading for; nothing otherwise.
    std::optional<int> status(int channel);
    std::optional<int> sync(int channel);
    // Whether the core's read on `channel` is still going (true) or done with its result not yet taken (false);
    // nothing when the channel isn't the core's. Takes nothing (sa_modern's CdStreamWait).
    std::optional<bool> busy(int channel);
    // CStreaming::RequestFile(index, posn, size, image, flags): the recorded size for a player.img entry.
    // (The first request for an archive the game registered late, player.img, matches the packs' entries of it.)
    std::optional<std::uint32_t> request_file_size(std::uint32_t posn, int image);

    const std::vector<StreamingProblem>& problems() const { return problems_; }
    std::size_t overridden_count() const { return records_.size(); }
    std::size_t added_count() const { return added_; } // names no archive has, placed past an archive's end

    void stop(); // joins the reader

private:
    struct Record {
        int slot = -1;              // -1: not a streaming slot (player.img's are read by position)
        int image = 0;
        std::uint32_t posn = 0, sectors = 0;
        std::filesystem::path file;
        std::string key;
        std::uint64_t offset = 0; // the first byte in `file` (an entry of an archive in a pack)
    };
    struct Original {
        int image = 0;
        std::uint32_t posn = 0, size = 0;
        int next_on_cd = -1;
    };
    struct Job {
        int channel;
        void* buffer;
        std::filesystem::path file;
        std::uint32_t sectors;
        std::uint64_t offset;
        std::string key;
    };
    enum class Channel { Idle, Busy, Done, Failed };

    const ImgDirectory* directory(int image);
    void build_predecessors(); // who links to whom on CD, once per pass
    void unchain(int slot);
    void apply(int slot, const Record& r);
    void restore(int slot);
    void reader_main();
    void kept_apart(int image); // the index's entries of a kept-apart archive, by position, once per archive
    bool fits(std::uint32_t sectors);
    static std::uint32_t sectors_of(std::uint64_t bytes) { return std::uint32_t((bytes + kSectorBytes - 1) / kSectorBytes); }
    std::uint32_t read_position(int image, std::uint32_t posn) const;

    StreamingAccess& access_;
    std::map<int, ImgDirectory> directories_;       // by image
    std::unordered_map<std::uint32_t, Record> records_; // by read position (handle << 24 | posn)
    std::unordered_map<int, Original> originals_;   // slots the core changed: the game's own values
    std::map<int, std::uint32_t> next_added_;       // per image: the next free sector past its end
    std::vector<int> pred_;                         // per slot: the slot whose next on CD it is, or -1
    std::vector<StreamingProblem> problems_;
    std::set<std::string> matched_; // named keys applied to an archive's slot
    std::size_t added_ = 0;
    std::function<void(const std::string&)> read_failed_;
    std::function<void(const std::string&)> served_;
    std::set<std::string> served_keys_; // keys reported once
    const Index* kept_index_ = nullptr; // the latest index (snapshots live until the session stops)
    std::set<int> kept_checked_;         // archives kept_apart has looked at

    std::mutex mutex_;
    std::condition_variable cv_, done_cv_;
    std::deque<Job> jobs_;
    std::map<int, Channel> channels_;
    bool stopping_ = false;
    std::thread reader_;
};

} // namespace gtasamf::resources
