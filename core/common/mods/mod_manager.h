// The mod manager (spec 006, data-model.md "Mod", contracts/log-format-delta.md): finds the mods in
// the mods folder, checks and loads them in id order, dispatches the lifecycle events on the main
// thread, keeps per-mod statistics and state, and unloads them at stop. Platform-neutral: the
// platform hands it a GameBackend, the folders and a log sink, and calls frame()/game_end().
// It also keeps what mods hand to gtasamf's UI (toasts, pages, debug entries, textures); the UI
// reads those through the accessors below.
#pragma once

#include <chrono>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "common/log_format.h"
#include "common/mods/game_backend.h"
#include "common/mods/handles.h"
#include "common/mods/host_api.h"
#include "common/mods/manifest.h"
#include "common/mods/runtime.h"
#include "common/mods/storage.h"

namespace gtasamf::mods {

enum class ModState { Failed, Checked, Running, Disabled };
const char* to_string(ModState s);

// Per callback kind: calls, total and max microseconds.
struct CallStats {
    std::uint64_t calls = 0, total_us = 0, max_us = 0;
    void add(std::uint64_t us)
    {
        ++calls;
        total_us += us;
        if (us > max_us) max_us = us;
    }
};

enum class Event { Loaded, GameStart, Frame, GameEnd, DebugAction, Unloading };
inline constexpr int kEventCount = 6;
const char* export_name(Event e); // "gtasamf_on_loaded", ...

struct ModRecord {
    std::string folder;        // the folder's name
    std::string id;            // the manifest's id, or the folder name when the check failed early
    Manifest manifest;
    ModState state = ModState::Failed;
    std::string failure;       // why it failed (check or fault)
    bool enabled = true;       // gtasamf/mods.ini
    std::uint32_t faults = 0;
    CallStats stats[kEventCount];

    // while running
    std::unique_ptr<Module> module;
    std::unique_ptr<Instance> instance;
    std::unique_ptr<ModContext> context;
    Settings settings;
    bool exports[kEventCount] = {};
    bool game_started = false; // on_game_start went out to this mod in the current game
    bool ran = false;          // was running at some point (MOD_STATS at stop)
};

// What mods give the UI (data-model.md "Mod page", "Notification", "Debug entry").
struct Texture {
    int width = 0, height = 0;
    std::vector<std::uint8_t> rgba;
};
struct PageItem {
    std::int32_t kind = 0; // GTASAMF_ITEM_*
    Handle texture = 0;
    std::string text;
};
struct Page {
    std::string title;
    std::vector<PageItem> items;
};
struct Notification {
    OwnerId owner = -1;
    std::string text;
    Handle texture = 0;
    float seconds = 0;
    std::int64_t until_ms = 0; // set when first shown (ModManager::now_ms); 0: still queued
};
enum class DebugKind { I32, F32, Bool, Text, Action };
struct DebugEntry {
    DebugKind kind = DebugKind::I32;
    std::string name;
    std::uint32_t offset = 0, capacity = 0; // into the mod's memory (not for actions)
    std::int32_t imin = 0, imax = 0, action = 0;
    float fmin = 0, fmax = 0;
};

inline constexpr std::size_t kMaxPageTitle = 64, kMaxPageItems = 64, kMaxItemText = 256;
inline constexpr std::size_t kMaxNotifyText = 256, kMaxNotifications = 8;
inline constexpr int kMaxTextureSide = 1024;
inline constexpr std::size_t kMaxDebugName = 64, kMaxDebugText = 4096;

struct ModManagerConfig {
    StoragePaths paths;
    bool dev_mode = false;
};

using ModLogSink = std::function<void(LogLevel, const char* event, const std::string& message)>;

class ModManager {
public:
    ModManager(GameBackend& backend, ModLogSink log);
    ~ModManager();
    ModManager(const ModManager&) = delete;
    ModManager& operator=(const ModManager&) = delete;

    // MODS, MOD_CAPABILITY, then per folder MOD_FOUND/MOD_REJECTED, and MOD_LOADED for each
    // enabled mod once its on_loaded returned. False (MODS state=unavailable) when the engine
    // can't start; the game goes on without mods.
    bool start(const ModManagerConfig& config);
    // on_unloading, MOD_UNLOADED, MOD_STATS for every mod that ran; then the engine stops.
    void stop();

    // Once per frame on the main thread. A game running now and not on the previous frame (or
    // after game_end) is a new game: on_game_start(0) first, then on_frame(dt).
    void frame(float dt_seconds);
    // The game shut down or restarted: on_game_end to every mod that got on_game_start.
    void game_end();
    // The player turns a mod on or off (research R12), at once: off sends on_unloading and removes
    // everything the mod made; on loads it (on_loaded, and on_game_start(1) during a game). Saved
    // in gtasamf/mods.ini. A mod that faulted is off until turned on again; one whose checks failed
    // can't be turned on. Returns false, with the reason, when nothing changed.
    bool set_enabled(std::string_view id, bool on, std::string* why = nullptr);
    // A debug-menu action of a mod (the UI).
    void debug_action(OwnerId owner, std::int32_t id);
    // The debug menu (T055): an entry's value, as the bytes it has in its mod's memory, read or
    // written between frames. False when the entry isn't a live one of `owner`, the mod isn't running,
    // or `size` is more than the entry holds.
    bool debug_read(OwnerId owner, Handle entry, void* out, std::uint32_t size);
    bool debug_write(OwnerId owner, Handle entry, const void* in, std::uint32_t size);

    bool started() const { return runtime_ != nullptr; }
    const std::vector<std::unique_ptr<ModRecord>>& mods() const { return mods_; }
    ModRecord* find(std::string_view id);
    ModRecord* record(OwnerId owner);
    const ModManagerConfig& config() const { return config_; }

    // --- for the host functions (host_api.cpp) ---
    GameBackend& backend() { return backend_; }
    void log(LogLevel level, const char* event, const std::string& message) { log_(level, event, message); }
    std::int64_t now_ms() const;
    std::int32_t frames() const { return frames_; }
    // A fatal argument or a native fault inside a host function: ends the current call as a
    // trap; the manager then disables the mod with this reason.
    void fault_in_call(ModContext& ctx, const char* where, const std::string& what);

    HandleTable<std::int32_t>& blips() { return blips_; } // value: the game's blip id
    HandleTable<Texture>& textures() { return textures_; }
    HandleTable<Page>& pages() { return pages_; }
    HandleTable<DebugEntry>& debug_entries() { return debug_; }
    std::deque<Notification>& notifications() { return notifications_; }

    // The shared gang-war policy (data-model.md): the last call wins. Returns kOverridden when
    // another running mod had set this field to a different value.
    std::int32_t set_policy_fightable(OwnerId owner, int gang, bool on);
    std::int32_t set_policy_defensive(OwnerId owner, bool on);
    std::int32_t set_policy_colour(OwnerId owner, int mode);
    const GangPolicy& policy() const { return policy_; }

private:
    void discover();
    void load(ModRecord& m);
    void unload(ModRecord& m, bool call_unloading);
    void release_handles(OwnerId owner);
    void save_enabled_states();
    // Calls an event export if the mod has it. False when the mod faulted (and is now failed).
    bool call(ModRecord& m, Event e, const std::vector<Value>& args, Phase phase);
    void on_fault(ModRecord& m, const char* in, const std::string& what);
    // Calls an export by name with a limit; false when the mod faulted.
    bool invoke(ModRecord& m, const char* name, const std::vector<Value>& args, std::uint64_t limit, Phase phase,
                CallStats* stats);
    // The language runtime of a script mod, parsed once (nullptr: not built into this core).
    Module* script_runtime(ModKind kind, std::string* error);

    // policy fields: 0..9 fightable[gang], 10 defensive, 11 colour
    struct PolicySet {
        OwnerId owner;
        int value;
        std::uint64_t seq;
    };
    std::int32_t set_policy(OwnerId owner, int field, int value);
    void recompute_policy();

    GameBackend& backend_;
    ModLogSink log_;
    ModManagerConfig config_;
    std::unique_ptr<Runtime> runtime_;
    std::unique_ptr<Module> lua_runtime_, js_runtime_;
    std::vector<std::unique_ptr<ModRecord>> mods_; // id order; the index is the OwnerId
    bool game_running_ = false;
    std::int32_t frames_ = 0;
    std::chrono::steady_clock::time_point epoch_ = std::chrono::steady_clock::now();

    HandleTable<std::int32_t> blips_{kMaxBlips};
    HandleTable<Texture> textures_{kMaxTextures};
    HandleTable<Page> pages_{kMaxPages};
    HandleTable<DebugEntry> debug_{kMaxDebugEntries};
    std::deque<Notification> notifications_;

    std::vector<PolicySet> policy_sets_[12];
    std::uint64_t policy_seq_ = 0;
    GangPolicy policy_ = GangPolicy::game_default();
};

} // namespace gtasamf::mods
