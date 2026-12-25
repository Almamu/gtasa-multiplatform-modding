// Shared by the 006 mod tests: a scratch game folder (mods/ and gtasamf/), the pre-built test mods
// of tests/host/mods/, a fake backend and the log lines the manager wrote.
#pragma once

#include <filesystem>
#include <random>
#include <string>
#include <vector>

#include "common/mods/fake_game_backend.h"
#include "common/mods/mod_manager.h"

namespace mods_test {

namespace fs = std::filesystem;
using namespace gtasamf;
using namespace gtasamf::mods;

struct Line {
    LogLevel level;
    std::string event, message;
};

struct ModsFixture {
    fs::path root;
    FakeGameBackend game;
    std::vector<Line> lines;
    ModManager manager{game, [this](LogLevel l, const char* e, const std::string& m) { lines.push_back({l, e, m}); }};

    ModsFixture()
    {
        std::random_device rd;
        root = fs::temp_directory_path() / ("gtasamf-mods-" + std::to_string(rd()) + std::to_string(rd()));
        fs::create_directories(root / "mods");
        fs::create_directories(root / "gtasamf");
    }
    ~ModsFixture()
    {
        manager.stop();
        std::error_code ec;
        fs::remove_all(root, ec);
    }

    ModManagerConfig config(bool dev_mode = false) const
    {
        ModManagerConfig c;
        c.paths.mods_dir = root / "mods";
        c.paths.state_dir = root / "gtasamf";
        c.dev_mode = dev_mode;
        return c;
    }

    // Copies tests/host/mods/<id> into the scratch mods folder (as <folder>, default the id).
    void install(const std::string& id, const std::string& folder = "")
    {
        fs::copy(fs::path(GTASAMF_TEST_MODS_DIR) / id, root / "mods" / (folder.empty() ? id : folder),
                 fs::copy_options::recursive);
    }

    bool start(bool dev_mode = false) { return manager.start(config(dev_mode)); }

    // Starts a game: the next frame() is its first.
    void run_frames(int n, float dt = 1.0f / 30.0f)
    {
        game.running = true;
        for (int i = 0; i < n; ++i) {
            ++game.frames;
            game.time_ms += static_cast<std::int64_t>(dt * 1000);
            manager.frame(dt);
        }
    }

    std::vector<Line> events(const std::string& event) const
    {
        std::vector<Line> out;
        for (const Line& l : lines)
            if (l.event == event) out.push_back(l);
        return out;
    }
    // The MOD_LOG texts of one mod, without the "id=<id> " prefix.
    std::vector<std::string> mod_log(const std::string& id) const
    {
        std::vector<std::string> out;
        std::string prefix = "id=" + id + " ";
        for (const Line& l : lines)
            if (l.event == "MOD_LOG" && l.message.rfind(prefix, 0) == 0) out.push_back(l.message.substr(prefix.size()));
        return out;
    }
    bool has(const std::string& event, const std::string& part) const
    {
        for (const Line& l : lines)
            if (l.event == event && l.message.find(part) != std::string::npos) return true;
        return false;
    }
    // The index of the first line with this event and text, or -1.
    int index_of(const std::string& event, const std::string& part = "") const
    {
        for (std::size_t i = 0; i < lines.size(); ++i)
            if (lines[i].event == event && lines[i].message.find(part) != std::string::npos) return static_cast<int>(i);
        return -1;
    }
};

} // namespace mods_test
