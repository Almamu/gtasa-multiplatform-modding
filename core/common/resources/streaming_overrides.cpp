// Spec 008: archive entries from packs (research R2, R6).
#include "common/resources/streaming_overrides.h"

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
};

} // namespace

void StreamingOverrides::directory_loaded(const Index* index, int image)
{
    const ImgDirectory* dir = directory(image);
    if (!index || !dir) return;
    build_predecessors();
    const std::string archive = normalise_path(access_.archive_name(image));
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
        if (f.file->kind != AssetKind::Archive || f.file->archive != archive) continue;
        auto e = by_name.find(f.file->entry);
        if (e == by_name.end()) continue; // added: directories_done
        auto s = slot_at.find(e->second->posn);
        if (s == slot_at.end()) {
            problems_.push_back({key, "shadowed"});
            continue;
        }
        Record r{s->second, image, e->second->posn, sectors_of(f.file->size), f.file->path, key};
        if (r.sectors > access_.buffer_sectors()) access_.grow_buffer(r.sectors);
        apply(r.slot, r);
        records_[read_position(image, r.posn)] = r;
    }
}

void StreamingOverrides::directories_done(const Index* index)
{
    if (!index) return;
    build_predecessors();
    const int archives = access_.archive_count();
    std::unordered_map<std::string, int> image_of;
    for (int i = 0; i < archives; ++i) image_of[normalise_path(access_.archive_name(i))] = i;
    for (const auto& [key, f] : index->files) {
        if (f.file->kind != AssetKind::Archive) continue;
        auto img = image_of.find(f.file->archive);
        if (img == image_of.end()) {
            problems_.push_back({key, "unknown-archive"});
            continue;
        }
        const ImgDirectory* dir = directory(img->second);
        if (!dir) continue;
        const ImgEntry* entry = nullptr;
        for (const ImgEntry& e : dir->entries)
            if (e.name == f.file->entry) {
                entry = &e;
                break;
            }
        const std::uint32_t sectors = sectors_of(f.file->size);
        if (entry) {
            // an archive the game doesn't register its directory for (player.img): served by position
            const std::uint32_t at = read_position(img->second, entry->posn);
            if (!records_.count(at)) records_[at] = Record{-1, img->second, entry->posn, sectors, f.file->path, key};
            continue;
        }
        // added: a name the game knows (its data names it) but no archive has
        const int slot = access_.slot_for_name(f.file->entry);
        if (slot < 0 || access_.slot(slot).size != 0) {
            problems_.push_back({key, slot < 0 ? "added-unused" : "shadowed"});
            continue;
        }
        std::uint32_t& next = next_added_.try_emplace(img->second, dir->end_sector).first->second;
        Record r{slot, img->second, next, sectors, f.file->path, key};
        next += sectors;
        if (r.sectors > access_.buffer_sectors()) access_.grow_buffer(r.sectors);
        apply(slot, r);
        records_[read_position(r.image, r.posn)] = r;
    }
}

int StreamingOverrides::remap(const Index* index)
{
    // what the new index wants for every slot of every directory read so far
    std::unordered_map<int, Wanted> want;
    std::unordered_map<std::uint32_t, Record> positional; // player.img-style entries
    if (index) {
        for (auto& [image, dir] : directories_) {
            const std::string archive = normalise_path(access_.archive_name(image));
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
                if (f.file->kind != AssetKind::Archive || f.file->archive != archive) continue;
                auto e = by_name.find(f.file->entry);
                if (e == by_name.end()) continue;
                auto s = slot_at.find(e->second->posn);
                const std::uint32_t sectors = sectors_of(f.file->size);
                if (s == slot_at.end())
                    positional[read_position(image, e->second->posn)] =
                        Record{-1, image, e->second->posn, sectors, f.file->path, key};
                else
                    want[s->second] = Wanted{s->second, image, e->second->posn, sectors, f.file->path, key};
            }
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
        if (w != want.end() && w->second.file == r.file && w->second.sectors == r.sectors) {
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
        if (w.sectors > access_.buffer_sectors() && !access_.grow_buffer(w.sectors)) {
            problems_.push_back({w.key, "too-big-until-restart"});
            continue;
        }
        Record r{slot, w.image, w.posn, w.sectors, w.file, w.key};
        apply(slot, r);
        records_[read_position(w.image, w.posn)] = r;
    }
    for (auto& [at, r] : positional) records_[at] = r;
    return waiting;
}

bool StreamingOverrides::read(int channel, void* buffer, std::uint32_t posn, std::uint32_t sectors)
{
    auto it = records_.find(posn);
    if (it == records_.end()) return false;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        channels_[channel] = Channel::Busy;
        jobs_.push_back({channel, buffer, it->second.file, sectors});
    }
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

std::optional<std::uint32_t> StreamingOverrides::request_file_size(std::uint32_t posn, int image) const
{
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
    }
}

} // namespace gtasamf::resources
