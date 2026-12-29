#include "common/mods/mods_session.h"

#include <algorithm>
#include <chrono>

#include "common/ui/ui_debug_menu.h"
#include "common/resources/resources_session.h"
#include "common/ui/ui_mods_window.h"
#include "common/ui/ui_notifications.h"
#if defined(_WIN32)
#include "platform/windows/ui_guard_win32.h"
#endif

namespace gtasamf::mods::session {

namespace {

struct State {
    LifecycleBackend lifecycle;
    GameBackend* backend = nullptr;
    LifecycleBackend* counters = nullptr; // the backend's lifecycle part, when it has one
    std::unique_ptr<ModManager> manager;
    std::chrono::steady_clock::time_point last_frame{};
    bool have_last = false;
    std::vector<std::string> active_seen; // 008: the mods whose resources/ counted last time
};

State& state()
{
    static State s;
    return s;
}

} // namespace

void start(const StoragePaths& paths, bool dev_mode, GameBackend* backend, ModLogSink log)
{
    State& s = state();
    if (s.manager) return;
#if defined(_WIN32)
    set_native_guard(&pc::seh_guard); // native faults in host functions: the calling mod's (T038)
#endif
    s.backend = backend ? backend : &s.lifecycle;
    s.counters = dynamic_cast<LifecycleBackend*>(s.backend);
    s.manager = std::make_unique<ModManager>(*s.backend, std::move(log));
    ModManagerConfig cfg;
    cfg.paths = paths;
    cfg.dev_mode = dev_mode;
    if (!s.manager->start(cfg)) s.manager.reset(); // MODS state=unavailable was logged
    s.active_seen = active_mod_ids(); // 008: what the resource session starts with
    ui::set_mods_window(&ui::draw_session_mods_window); // the Mods window shows this session
    ui::set_debug_window(&ui::draw_session_debug_window); // and the debug menu (US5)
    ui::set_overlay(&ui::draw_session_overlay);         // and its notifications, in menus and in play
}

void stop()
{
    State& s = state();
    if (!s.manager) return;
    s.manager->stop();
    s.manager.reset();
    if (s.counters) {
        s.counters->running = false;
        s.counters->frames = 0;
        s.counters->time_ms = 0;
    }
    s.counters = nullptr;
    s.have_last = false;
}

// 008: tells the resource session when the set of running mods changed (a toggle, a fault, FR-010)
void resources_follow()
{
    State& s = state();
    if (!s.manager || !resources::session::started()) return;
    std::vector<std::string> active = active_mod_ids();
    if (active == s.active_seen) return;
    s.active_seen = active;
    resources::session::mods_changed(mod_resources(), std::move(active));
}

void frame()
{
    State& s = state();
    if (!s.manager) return;
    auto now = std::chrono::steady_clock::now();
    float dt = s.have_last ? std::chrono::duration<float>(now - s.last_frame).count() : 0.0f;
    dt = std::clamp(dt, 0.0f, 0.25f); // a stall (loading, a breakpoint) isn't one huge step
    s.last_frame = now;
    s.have_last = true;
    if (s.counters) {
        s.counters->running = true;
        ++s.counters->frames;
        s.counters->time_ms += static_cast<std::int64_t>(dt * 1000.0f);
    }
    s.manager->frame(dt);
    resources_follow(); // 008: a mod that faulted this frame drops its resources/
}

void game_end()
{
    State& s = state();
    if (!s.manager) return;
    if (s.counters) s.counters->running = false;
    s.have_last = false;
    s.manager->game_end();
}

ModManager* manager() { return state().manager.get(); }

std::vector<resources::ModResources> mod_resources()
{
    std::vector<resources::ModResources> out;
    ModManager* m = state().manager.get();
    if (!m) return out;
    for (const auto& r : m->mods()) {
        resources::ModResources res;
        res.id = r->id;
        res.name = r->manifest.ini.name;
        res.author = r->manifest.ini.author;
        res.version = r->manifest.ini.version;
        res.description = r->manifest.ini.description;
        res.resources = m->config().paths.mods_dir / r->folder / "resources";
        out.push_back(std::move(res));
    }
    return out;
}

bool game_running()
{
    State& s = state();
    return s.backend && s.backend->game_running();
}

std::vector<std::string> active_mod_ids()
{
    std::vector<std::string> out;
    if (ModManager* m = state().manager.get())
        for (const auto& r : m->mods())
            if (r->enabled && r->state == ModState::Running) out.push_back(r->id);
    return out;
}

} // namespace gtasamf::mods::session
