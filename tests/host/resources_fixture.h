// Shared by the 008 resource tests: a scratch folder with packs, mods' resources/ and IMG archives
// written on the fly (no committed binaries), and a fake streaming table.
#pragma once

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>

#include "common/resources/resource_backend.h"

namespace resources_test {

namespace fs = std::filesystem;

struct Scratch {
    fs::path root;
    Scratch()
    {
        std::random_device rd;
        root = fs::temp_directory_path() / ("gtasamf-res-" + std::to_string(rd()) + std::to_string(rd()));
        fs::create_directories(root);
    }
    ~Scratch()
    {
        std::error_code ec;
        fs::remove_all(root, ec);
    }
    fs::path write(const std::string& rel, const std::string& bytes)
    {
        fs::path p = root / rel;
        fs::create_directories(p.parent_path());
        std::ofstream f(p, std::ios::binary);
        f << bytes;
        return p;
    }
};

struct ImgSpec {
    std::string name;
    std::uint32_t posn, size;
};

// A VER2 archive: the directory, then each entry's sectors filled with its first letter.
inline std::string make_img(const std::vector<ImgSpec>& entries)
{
    std::string out = "VER2";
    auto u32 = [&](std::uint32_t v) { for (int i = 0; i < 4; ++i) out.push_back(char((v >> (8 * i)) & 0xff)); };
    auto u16 = [&](std::uint16_t v) { out.push_back(char(v & 0xff)); out.push_back(char(v >> 8)); };
    u32(std::uint32_t(entries.size()));
    std::uint32_t end = 0;
    for (const ImgSpec& e : entries) {
        u32(e.posn);
        u16(std::uint16_t(e.size));
        u16(0);
        char name[24] = {};
        std::memcpy(name, e.name.data(), std::min<std::size_t>(e.name.size(), 23));
        out.append(name, 24);
        end = std::max(end, e.posn + e.size);
    }
    out.resize(std::size_t(end) * 2048, '\0');
    for (const ImgSpec& e : entries) std::memset(&out[std::size_t(e.posn) * 2048], e.name[0], std::size_t(e.size) * 2048);
    return out;
}

// The game's streaming table and archives, in memory.
struct FakeStreaming : gtasamf::resources::StreamingAccess {
    struct Archive {
        std::string name;
        fs::path path;
        std::uint32_t handle;
    };
    std::vector<Archive> archives;
    std::vector<gtasamf::resources::StreamingSlot> slots;
    std::uint32_t buffer = 16;
    bool can_grow = true;
    std::vector<std::pair<std::string, int>> by_name;

    int archive_count() const override { return int(archives.size()); }
    std::string archive_name(int i) const override { return archives[std::size_t(i)].name; }
    fs::path archive_path(int i) const override { return archives[std::size_t(i)].path; }
    std::uint32_t archive_handle(int i) const override { return archives[std::size_t(i)].handle; }
    int slot_count() const override { return int(slots.size()); }
    gtasamf::resources::StreamingSlot slot(int i) const override { return slots[std::size_t(i)]; }
    void set_slot(int i, int image, std::uint32_t posn, std::uint32_t size) override
    {
        slots[std::size_t(i)].image = image;
        slots[std::size_t(i)].posn = posn;
        slots[std::size_t(i)].size = size;
    }
    void set_next_on_cd(int i, int next) override { slots[std::size_t(i)].next_on_cd = next; }
    std::uint32_t buffer_sectors() const override { return buffer; }
    bool grow_buffer(std::uint32_t s) override
    {
        if (!can_grow) return false;
        buffer = std::max(buffer, s);
        return true;
    }
    int slot_for_name(std::string_view n) const override
    {
        for (auto& [name, slot] : by_name)
            if (name == n) return slot;
        return -1;
    }
};

} // namespace resources_test
