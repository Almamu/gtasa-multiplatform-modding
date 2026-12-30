// Spec 008: archive entries from packs (research R2, R6).
#include "common/resources/streaming_overrides.h"
#include "common/resources/path_text.h"

#include <algorithm>
#include <cstring>
#include <fstream>

#include "common/resources/packs.h"

namespace gtasamf::resources {

StreamingOverrides::StreamingOverrides(StreamingAccess& access) : access_(access)
{
    reader_ = std::thread([this] { reader_main(); });
}

StreamingOverrides::~StreamingOverrides() { stop(); }

void StreamingOverrides::stop()
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (stopping_ && !reader_.joinable()) return;
        stopping_ = true;
    }
    cv_.notify_all();
    if (reader_.joinable()) reader_.join();
}

std::uint32_t StreamingOverrides::read_position(int image, std::uint32_t posn) const
{
    return (access_.archive_handle(image) << 24) | (posn & 0xffffffu);
}

const ImgDirectory* StreamingOverrides::directory(int image)
{
    auto it = directories_.find(image);
    if (it != directories_.end()) return &it->second;
    std::optional<ImgDirectory> d = read_img_directory(access_.archive_path(image));
    if (!d) return nullptr;
    return &directories_.emplace(image, std::move(*d)).first->second;
}

void StreamingOverrides::build_predecessors()
{
    const int count = access_.slot_count();
    pred_.assign(std::size_t(count), -1);
    for (int i = 0; i < count; ++i) {
        const int next = access_.slot(i).next_on_cd;
        if (next >= 0 && next < count) pred_[std::size_t(next)] = i;
    }
}

void StreamingOverrides::unchain(int slot)
{
    // a batched read spans a chain of entries assumed to sit one after another: an overridden entry
    // must be in none, so the link into it and the link out of it both go
    if (std::size_t(slot) < pred_.size() && pred_[std::size_t(slot)] >= 0) {
        access_.set_next_on_cd(pred_[std::size_t(slot)], -1);
        pred_[std::size_t(slot)] = -1;
    }
    const int next = access_.slot(slot).next_on_cd;
    if (next >= 0 && std::size_t(next) < pred_.size()) pred_[std::size_t(next)] = -1;
    access_.set_next_on_cd(slot, -1);
}

void StreamingOverrides::apply(int slot, const Record& r)
{
    if (!originals_.count(slot)) {
        StreamingSlot s = access_.slot(slot);
        originals_[slot] = {s.image, s.posn, s.size, s.next_on_cd};
    }
    access_.set_slot(slot, r.image, r.posn, r.sectors);
    unchain(slot);
}

void StreamingOverrides::restore(int slot)
{
    auto it = originals_.find(slot);
    if (it == originals_.end()) return;
    const Original& o = it->second;
    access_.set_slot(slot, o.image, o.posn, o.size);
    // the chain stays cut: a batch that's shorter is still right, only less efficient
    originals_.erase(it);
}

namespace {

struct Wanted {
    int slot = -1;
    int image = 0;
    std::uint32_t posn = 0, sectors = 0;
    std::filesystem::path file;
    std::string key;
    std::uint64_t offset = 0;
};

} // namespace

void StreamingOverrides::directory_loaded(const Index* index, int image)
{
    const ImgDirectory* dir = directory(image);
    if (!index || !dir) return;
    build_predecessors();
    std::unordered_map<std::string, const ImgEntry*> by_name;
    for (const ImgEntry& e : dir->entries) by_name.emplace(e.name, &e);
    // the slots this archive's entries went to (the first archive to register a name keeps it)
    std::unordered_map<std::uint32_t, int> slot_at;
    const int count = access_.slot_count();
    for (int i = 0; i < count; ++i) {
        StreamingSlot s = access_.slot(i);
        if (s.image == image && s.size != 0) slot_at.emplace(s.posn, i);
    }
    for (const auto& [key, f] : index->files) {
        // a name goes where the game put it: the slot of the first archive that has it (research R2)
        if (f.file->kind != AssetKind::Named || matched_.count(key)) continue;
        auto e = by_name.find(f.file->entry);
        if (e == by_name.end()) continue; // another archive's, added (directories_done), or a loose file
        auto s = slot_at.find(e->second->posn);
        if (s == slot_at.end()) continue; // an earlier archive's name, or not a streaming slot's
        Record r{s->second, image, e->second->posn, sectors_of(f.file->size), f.file->path, key, f.file->offset};
        if (!fits(r.sectors)) {
            problems_.push_back({key, "too-big-until-restart"});
            continue;
        }
        apply(r.slot, r);
        records_[read_position(image, r.posn)] = r;
        matched_.insert(key);
    }
}

void StreamingOverrides::directories_done(const Index* index)
{
    if (!index) return;
    kept_index_ = index;
    build_predecessors();
    const int archives = access_.archive_count();
    for (const auto& [key, f] : index->files) {
        const std::uint32_t sectors = sectors_of(f.file->size);
        if (f.file->kind == AssetKind::Archive) {
            // an archive the game keeps apart: cuts.img never streams; player.img is registered later
            // (CClothes::Init), so its entries are matched when the game first asks for one (kept_apart)
            if (f.file->archive != "player.img") problems_.push_back({key, "unknown-archive"});
            continue;
        }
        if (f.file->kind != AssetKind::Named || matched_.count(key)) continue;
        // added: a model or texture dictionary the game knows by name (its data names it) that no
        // archive has. A name nothing streams is a loose file's (hud.txd) or unused: nothing to say.
        const int slot = access_.slot_for_name(f.file->entry);
        if (slot < 0 || access_.slot(slot).size != 0) continue;
        const ImgDirectory* dir = archives > 0 ? directory(0) : nullptr; // added to the first archive
        if (!dir) continue;
        std::uint32_t& next = next_added_.try_emplace(0, dir->end_sector).first->second;
        Record r{slot, 0, next, sectors, f.file->path, key, f.file->offset};
        next += sectors;
        ++added_;
        if (!fits(r.sectors)) {
            problems_.push_back({key, "too-big-until-restart"});
            continue;
        }
        apply(slot, r);
        records_[read_position(r.image, r.posn)] = r;
        matched_.insert(key);
    }
}

int StreamingOverrides::remap(const Index* index)
{
    kept_index_ = index;
    // what the new index wants for every slot of every directory read so far
    std::unordered_map<int, Wanted> want;
    std::unordered_map<std::uint32_t, Record> positional; // player.img-style entries
    if (index) {
        std::set<std::string> chosen; // named keys given a slot: the first archive (by index) wins
        for (auto& [image, dir] : directories_) {
            std::string archive = normalise_path(access_.archive_name(image));
            if (std::size_t slash = archive.rfind('/'); slash != std::string::npos) archive.erase(0, slash + 1);
            std::unordered_map<std::string, const ImgEntry*> by_name;
            for (const ImgEntry& e : dir.entries) by_name.emplace(e.name, &e);
            std::unordered_map<std::uint32_t, int> slot_at;
            for (const auto& [slot, o] : originals_)
                if (o.image == image && o.size) slot_at.emplace(o.posn, slot);
            const int count = access_.slot_count();
            for (int i = 0; i < count; ++i) {
                StreamingSlot s = access_.slot(i);
                if (s.image == image && s.size != 0) slot_at.emplace(s.posn, i);
            }
            for (const auto& [key, f] : index->files) {
                const bool named = f.file->kind == AssetKind::Named;
                if (named ? chosen.count(key) != 0 : (f.file->kind != AssetKind::Archive || f.file->archive != archive))
                    continue;
                auto e = by_name.find(f.file->entry);
                if (e == by_name.end()) continue;
                auto s = slot_at.find(e->second->posn);
                const std::uint32_t sectors = sectors_of(f.file->size);
                if (named) {
                    if (s == slot_at.end()) continue; // not where the game streams this name from
                    chosen.insert(key);
                    want[s->second] = Wanted{s->second, image, e->second->posn, sectors, f.file->path, key, f.file->offset};
                } else if (s == slot_at.end()) {
                    positional[read_position(image, e->second->posn)] =
                        Record{-1, image, e->second->posn, sectors, f.file->path, key, f.file->offset};
                }
            }
        }
        // added entries (no archive has the name) stay while the index still has the same file; new
        // ones wait for the next start
        for (const auto& [at, r] : records_) {
            if (r.slot < 0 || chosen.count(r.key) || want.count(r.slot)) continue;
            const IndexedFile* f = index->find(r.key);
            if (f && f->file->path == r.file && f->file->offset == r.offset && sectors_of(f->file->size) == r.sectors)
                want[r.slot] = Wanted{r.slot, r.image, r.posn, r.sectors, r.file, r.key, r.offset};
        }
    }
    build_predecessors();
    int waiting = 0;
    // slots overridden now that the new index doesn't want, or wants with another file
    std::vector<std::uint32_t> drop;
    for (auto& [at, r] : records_) {
        if (r.slot < 0) {
            drop.push_back(at);
            continue;
        }
        auto w = want.find(r.slot);
        if (w != want.end() && w->second.file == r.file && w->second.offset == r.offset && w->second.sectors == r.sectors) {
            want.erase(w);
            continue;
        }
        const int status = access_.slot(r.slot).status;
        if (status != kStatusNotLoaded && status != kStatusLoaded) {
            ++waiting;
            if (w != want.end()) want.erase(w);
            continue;
        }
        if (w == want.end()) {
            restore(r.slot);
            drop.push_back(at);
        }
    }
    for (std::uint32_t at : drop) records_.erase(at);
    for (auto& [slot, w] : want) {
        const int status = access_.slot(slot).status;
        if (status != kStatusNotLoaded && status != kStatusLoaded) {
            ++waiting;
            continue;
        }
        if (!fits(w.sectors)) {
            problems_.push_back({w.key, "too-big-until-restart"});
            continue;
        }
        Record r{slot, w.image, w.posn, w.sectors, w.file, w.key, w.offset};
        apply(slot, r);
        records_[read_position(w.image, w.posn)] = r;
    }
    for (auto& [at, r] : positional) records_[at] = r;
    matched_.clear();
    for (const auto& [at, r] : records_) matched_.insert(r.key);
    return waiting;
}

bool StreamingOverrides::read(int channel, void* buffer, std::uint32_t posn, std::uint32_t sectors)
{
    auto it = records_.find(posn);
    if (it == records_.end()) {
        // a read past an archive's end, where only added entries are: one the records don't have
        for (const auto& [image, next] : next_added_) {
            if (!read_failed_ || (posn >> 24) != access_.archive_handle(image) || (posn & 0xffffffu) >= next) continue;
            const ImgDirectory* dir = directory(image);
            if (dir && (posn & 0xffffffu) >= dir->end_sector)
                read_failed_("key=\"?\" posn=" + std::to_string(posn) + " sectors=" + std::to_string(sectors) +
                             " records=" + std::to_string(records_.size()) + " unrecorded=1");
        }
        return false;
    }
    {
        std::lock_guard<std::mutex> lock(mutex_);
        channels_[channel] = Channel::Busy;
        jobs_.push_back({channel, buffer, it->second.file, sectors, it->second.offset, it->second.key});
    }
    if (served_ && served_keys_.insert(it->second.key).second) served_(it->second.key);
    cv_.notify_all();
    return true;
}

std::optional<int> StreamingOverrides::status(int channel)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = channels_.find(channel);
    if (it == channels_.end() || it->second == Channel::Idle) return std::nullopt;
    switch (it->second) {
    case Channel::Busy: return 255; // CDSTREAM_STATUS_READING
    case Channel::Failed: it->second = Channel::Idle; return 254; // CDSTREAM_STATUS_READ_ERROR, once
    default: it->second = Channel::Idle; return 0;
    }
}

std::optional<bool> StreamingOverrides::busy(int channel)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = channels_.find(channel);
    if (it == channels_.end() || it->second == Channel::Idle) return std::nullopt;
    return it->second == Channel::Busy;
}

std::optional<int> StreamingOverrides::sync(int channel)
{
    std::unique_lock<std::mutex> lock(mutex_);
    auto it = channels_.find(channel);
    if (it == channels_.end() || it->second == Channel::Idle) return std::nullopt;
    done_cv_.wait(lock, [&] { return it->second != Channel::Busy; });
    const int r = it->second == Channel::Failed ? 254 : 0;
    it->second = Channel::Idle;
    return r;
}

// A read of `sectors` fits the game's streaming buffer, growing it while that's still possible: a record must
// never ask the game to read more than its buffer holds.
bool StreamingOverrides::fits(std::uint32_t sectors)
{
    return sectors <= access_.buffer_sectors() || access_.grow_buffer(sectors);
}

void StreamingOverrides::kept_apart(int image)
{
    if (!kept_index_ || image < 0 || image >= access_.archive_count() || !kept_checked_.insert(image).second) return;
    std::string name = normalise_path(access_.archive_name(image));
    if (std::size_t slash = name.rfind('/'); slash != std::string::npos) name.erase(0, slash + 1);
    if (name != "player.img") return;
    const ImgDirectory* dir = directory(image);
    if (!dir) return;
    std::unordered_map<std::string, const ImgEntry*> by_name;
    for (const ImgEntry& e : dir->entries) by_name.emplace(e.name, &e);
    for (const auto& [key, f] : kept_index_->files) {
        if (f.file->kind != AssetKind::Archive || f.file->archive != name) continue;
        auto e = by_name.find(f.file->entry);
        if (e == by_name.end()) {
            problems_.push_back({key, "added-unused"}); // new clothes need the clothes' own data
            continue;
        }
        // the game reads it into its streaming buffer: never more than that holds (the buffer exists by now)
        if (!fits(sectors_of(f.file->size))) {
            problems_.push_back({key, "too-big-until-restart"});
            continue;
        }
        const std::uint32_t at = read_position(image, e->second->posn);
        if (!records_.count(at))
            records_[at] = Record{-1, image, e->second->posn, sectors_of(f.file->size), f.file->path, key, f.file->offset};
    }
}

std::optional<std::uint32_t> StreamingOverrides::request_file_size(std::uint32_t posn, int image)
{
    kept_apart(image);
    auto it = records_.find(read_position(image, posn));
    if (it == records_.end()) return std::nullopt;
    return it->second.sectors;
}

void StreamingOverrides::reader_main()
{
    for (;;) {
        Job job;
        {
            std::unique_lock<std::mutex> lock(mutex_);
            cv_.wait(lock, [&] { return stopping_ || !jobs_.empty(); });
            if (jobs_.empty()) return;
            job = std::move(jobs_.front());
            jobs_.pop_front();
        }
        const std::size_t capacity = std::size_t(job.sectors) * kSectorBytes;
        bool ok = false;
        std::ifstream f(job.file, std::ios::binary);
        if (f && job.offset) f.seekg(static_cast<std::streamoff>(job.offset));
        if (f) {
            f.read(static_cast<char*>(job.buffer), static_cast<std::streamsize>(capacity));
            const std::size_t got = static_cast<std::size_t>(f.gcount());
            std::memset(static_cast<char*>(job.buffer) + got, 0, capacity - got); // whole sectors
            ok = got > 0;
        }
        {
            std::lock_guard<std::mutex> lock(mutex_);
            channels_[job.channel] = ok ? Channel::Done : Channel::Failed;
        }
        done_cv_.notify_all();
        access_.read_completed(job.channel, ok);
        if (!ok && read_failed_)
            read_failed_("key=\"" + job.key + "\" file=\"" + utf8(job.file.filename()) + "\" offset=" +
                         std::to_string(job.offset) + " sectors=" + std::to_string(job.sectors) +
                         " opened=" + (f.is_open() ? "1" : "0"));
    }
}

} // namespace gtasamf::resources
