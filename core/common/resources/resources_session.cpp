// Spec 008: the resource-pack session.
#include "common/resources/resources_session.h"
#include "common/resources/path_text.h"

#include <algorithm>
#include <memory>
#include <mutex>
#include <set>

#include "common/resources/loose_files.h"

namespace gtasamf::resources::session {
namespace fs = std::filesystem;
namespace {

struct State {
  Paths paths;
  Kinds kinds;
  LogSink log;
  std::vector<ModResources> mods;
  std::set<std::string>
      inactive_mods; // mods' entries that don't count (mod disabled or faulted)
  std::vector<ListItem> order;
  IndexHolder holder;
  StreamingAccess *access = nullptr;
  std::unique_ptr<StreamingOverrides> streaming;
  std::unique_ptr<AudioOverrides> audio;
  bool ides_loaded =
      false;          // once, before the game reads its archives' directories
  fs::path modloader; // the modloader folder in use, or empty
  std::string modloader_state =
      "absent"; // used | absent | skipped-modloader-installed
  bool remap_pending = false;
  std::string note;
};

std::unique_ptr<State> g;
std::mutex g_ui_mutex; // the window and the session's own calls (main thread;
                       // the lock is for safety)

void write(LogLevel level, const char *event, const std::string &message) {
  if (g && g->log)
    g->log(level, event, message);
}

std::string qstr(const std::string &s) {
  std::string out = "\"";
  for (char c : s)
    out += (c == '"' ? '\'' : c);
  return out + "\"";
}

// Rebuilds the index from disk for the current order; logs as
// contracts/log-format-delta.md says.
void rebuild(const char *changed) {
  std::vector<Entry> found =
      discover(g->paths.packs_dir, g->mods, g->modloader);
  g->order = merge_list(g->order, found);
  std::vector<ListItem> effective = g->order;
  for (ListItem &i : effective)
    if (g->inactive_mods.count(i.id.substr(i.id.rfind(':') + 1)) &&
        i.id.rfind("mod:", 0) == 0)
      i.enabled = false;
  auto idx = build_index(std::move(found), effective);
  std::string active;
  for (std::size_t e = 0; e < idx->entries.size(); ++e)
    if (idx->state[e].enabled)
      active += (active.empty() ? "" : ",") + idx->entries[e].id;
  if (std::string_view(changed) == "start") {
    for (std::size_t e = 0; e < idx->entries.size(); ++e) {
      const Entry &en = idx->entries[e];
      write(LogLevel::Info, "PACK_FOUND",
            "id=" + en.id + " kind=" +
                (en.is_mod         ? "mod"
                 : en.is_modloader ? "modloader"
                                   : "pack") +
                " name=" + qstr(en.name) +
                " files=" + std::to_string(en.files.size()) +
                " enabled=" + (idx->state[e].enabled ? "1" : "0") +
                " position=" + std::to_string(e + 1) +
                (en.is_modloader
                     ? " not_served=" + std::to_string(en.not_served)
                     : std::string()) +
                (en.archives ? " archives=" + std::to_string(en.archives) +
                                   " archive_shadowed=" +
                                   std::to_string(en.archive_shadowed)
                             : std::string()));
      for (const Problem &p : en.problems)
        write(LogLevel::Warn, "PACK_PROBLEM",
              "id=" + en.id + " file=" + qstr(p.file) +
                  " problem=" + p.problem);
      if (g->kinds.tracks && g->kinds.tracks_ogg_only)
        for (const AssetFile &f : en.files)
          if (f.kind == AssetKind::Track && f.path.extension() != ".ogg" &&
              f.path.extension() != ".OGG")
            write(LogLevel::Warn, "PACK_PROBLEM",
                  "id=" + en.id + " file=" + qstr(utf8(f.path.filename())) +
                      " problem=track-format-not-supported");
    }
  }
  write(LogLevel::Info, "PACK_ORDER",
        "order=" + qstr(active) + " changed=" + changed +
            (std::string_view(changed) == "start"
                 ? ""
                 : " applies=" + std::string(g->note.empty()
                                                 ? "now"
                                                 : "partly-at-restart")));
  std::size_t n = 0;
  for (const Conflict &c : idx->conflicts) {
    if (++n > 200) {
      write(LogLevel::Info, "PACK_CONFLICT",
            "more=" + std::to_string(idx->conflicts.size() - 200));
      break;
    }
    std::string others;
    for (int o : c.others)
      others += (others.empty() ? "" : ",") + idx->entries[std::size_t(o)].id;
    write(LogLevel::Info, "PACK_CONFLICT",
          "key=" + qstr(c.key) +
              " winner=" + idx->entries[std::size_t(c.winner)].id +
              " others=" + qstr(others));
  }
  g->holder.publish(std::move(idx));
  if (g->audio)
    g->audio->prepare(g->holder.current()); // tracks to the cache (Android)
}

std::string kinds_list(const Kinds &k) {
  std::string s;
  auto add = [&](bool on, const char *name) {
    if (on)
      s += (s.empty() ? "" : ",") + std::string(name);
  };
  add(k.archives, "archives");
  add(k.loose, "loose");
  add(k.sounds, "sounds");
  add(k.tracks, "tracks");
  add(k.ide, "ide");
  return s;
}

} // namespace

void start(const Paths &paths, const Kinds &kinds,
           std::vector<ModResources> mods,
           const std::vector<std::string> &active_mods, LogSink log) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  g = std::make_unique<State>();
  g->paths = paths;
  g->kinds = kinds;
  g->log = std::move(log);
  g->mods = std::move(mods);
  const std::set<std::string> active(active_mods.begin(), active_mods.end());
  for (const ModResources &m : g->mods)
    if (!active.count(m.id))
      g->inactive_mods.insert(m.id);
  g->order = load_list(paths.state_dir / "resourcepacks.ini");
  std::error_code ec;
  fs::create_directories(paths.packs_dir, ec);
  if (!paths.modloader_dir.empty() &&
      fs::is_directory(paths.modloader_dir, ec)) {
    const fs::path root = paths.modloader_dir.parent_path();
    if (fs::exists(root / "modloader.asi", ec) ||
        fs::exists(root / "scripts" / "modloader.asi", ec)) {
      g->modloader_state = "skipped-modloader-installed";
    } else {
      g->modloader = paths.modloader_dir;
      g->modloader_state = "used";
    }
  }
  std::vector<Entry> found = discover(paths.packs_dir, g->mods, g->modloader);
  write(LogLevel::Info, "PACKS",
        "state=available folder=" + qstr(utf8(paths.packs_dir)) + " found=" +
            std::to_string(found.size()) + " kinds=" + kinds_list(kinds) +
            (kinds.unavailable.empty()
                 ? ""
                 : " unavailable=" + qstr(kinds.unavailable)) +
            " modloader=" + g->modloader_state);
  if (kinds.sounds || kinds.tracks) {
    AudioKeys keys;
    keys.load(paths.game_root / "audio" / "CONFIG");
    std::unique_ptr<TrackCache> cache;
    if (kinds.tracks_as_wav)
      cache = std::make_unique<TrackCache>(
          paths.state_dir / "cache" / "audio", 2ull << 30,
          [](const std::string &m) {
            if (m.find("problem=") != std::string::npos)
              write(LogLevel::Warn, "PACK_PROBLEM", m);
            else
              write(LogLevel::Info, "PACK_CACHE", m);
          });
    write(LogLevel::Info, "PACK_AUDIO",
          "banks=" + std::to_string(keys.banks()) +
              " tracks=" + std::to_string(keys.tracks()) +
              " cache=" + (cache ? "wav" : "none"));
    g->audio = std::make_unique<AudioOverrides>(
        std::move(keys), std::move(cache),
        [](const std::string &m) { write(LogLevel::Warn, "PACK_PROBLEM", m); });
    g->audio->on_served([](const std::string &key, const char *kind) {
      write(LogLevel::Debug, "PACK_SERVED",
            "key=" + qstr(key) + " kind=" + kind);
    });
  }
  rebuild("start");
  save_list(paths.state_dir / "resourcepacks.ini", g->order);
}

void stop() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  if (g->streaming)
    g->streaming->stop();
  g->streaming.reset();
  g->audio.reset(); // the cache's thread stops first
  g->holder.clear();
  g.reset();
}

bool started() { return g != nullptr; }

const Index *index() { return g ? g->holder.current() : nullptr; }

AudioOverrides *audio() { return g ? g->audio.get() : nullptr; }

void set_streaming(StreamingAccess *access) {
  if (!g || !g->kinds.archives || !access)
    return;
  g->access = access;
  g->streaming = std::make_unique<StreamingOverrides>(*access);
  g->streaming->on_read_failed([](const std::string &m) {
    write(LogLevel::Warn, "PACK_PROBLEM", m + " problem=read-failed");
  });
  g->streaming->on_served([](const std::string &key) {
    write(LogLevel::Debug, "PACK_SERVED", "key=" + qstr(key) + " kind=archive");
  });
}

StreamingOverrides *streaming() { return g ? g->streaming.get() : nullptr; }

void directories_begin() {
  if (!g || g->ides_loaded)
    return;
  g->ides_loaded = true;
  const Index *idx = g->holder.current();
  if (!idx)
    return;
  // lowest priority first: a higher entry's definitions are read last, so
  // they're the ones that stay
  for (std::size_t e = idx->entries.size(); e-- > 0;) {
    if (!idx->state[e].enabled)
      continue;
    for (const AssetFile &f : idx->entries[e].files) {
      if (f.kind != AssetKind::Ide)
        continue;
      const bool ok =
          g->kinds.ide && g->kinds.load_ide && g->kinds.load_ide(f.path);
      write(ok ? LogLevel::Info : LogLevel::Warn, "PACK_IDE",
            "id=" + idx->entries[e].id + " file=" + qstr(f.entry) +
                " loaded=" + (ok ? "1" : "0"));
    }
  }
}

void directory_loaded(int image) {
  if (g && g->streaming)
    g->streaming->directory_loaded(g->holder.current(), image);
}

void directories_done() {
  if (!g || !g->streaming)
    return;
  g->streaming->directories_done(g->holder.current());
  for (const StreamingProblem &p : g->streaming->problems())
    write(LogLevel::Warn, "PACK_PROBLEM",
          "file=" + qstr(p.key) + " problem=" + p.problem);
  write(LogLevel::Info, "PACK_ARCHIVES",
        "overridden=" + std::to_string(g->streaming->overridden_count()) +
            " added=" + std::to_string(g->streaming->added_count()));
}

std::optional<fs::path> open_path(std::string_view path,
                                  std::string_view mode) {
  if (!g || !g->kinds.loose)
    return std::nullopt;
  // relative paths start from the game's current directory (CFileMgr::SetDir),
  // or its root when the current directory is outside it
  std::error_code ec;
  fs::path cwd = fs::current_path(ec);
  if (ec || loose_key(".", g->paths.game_root, cwd).empty() &&
                cwd.lexically_normal() != g->paths.game_root.lexically_normal())
    cwd = g->paths.game_root;
  auto sub = loose_substitute(g->holder.current(), path, mode,
                              g->paths.game_root, cwd);
  // the game opening a pack file we handed it (RwStreamOpen opens our path
  // through fopen): already ours
  if (sub && fs::path(path).lexically_normal() == sub->lexically_normal())
    return std::nullopt;
  if (sub)
    write(LogLevel::Debug, "PACK_SERVED",
          "key=" + qstr(loose_key(path, g->paths.game_root, cwd)) +
              " kind=loose");
  return sub;
}

void frame() {
  if (!g || !g->remap_pending)
    return;
  if (!g->streaming) {
    g->remap_pending = false;
    return;
  }
  g->remap_pending = g->streaming->remap(g->holder.current()) >
                     0; // slots in flight: next frame
}

std::vector<ListItem> order() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  return g ? g->order : std::vector<ListItem>{};
}

void set_order(const std::vector<ListItem> &order, bool in_game) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  g->order = order;
  save_list(g->paths.state_dir / "resourcepacks.ini", g->order);
  // what applies now and what waits (contracts/window.md)
  g->note = in_game ? "Textures and models change as the game loads them "
                      "again; sounds at their next play, "
                      "tracks at their next start. The HUD, fonts and other "
                      "textures loaded at start, and IDE "
                      "files, change at the next start."
                    : "";
  rebuild("ui");
  g->remap_pending = true;
}

std::string change_note() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  return g ? g->note : std::string();
}

Kinds kinds() { return g ? g->kinds : Kinds{}; }
fs::path packs_dir() { return g ? g->paths.packs_dir : fs::path(); }

void mods_changed(std::vector<ModResources> mods,
                  std::vector<std::string> active_ids) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  g->mods = std::move(mods);
  g->inactive_mods.clear();
  std::set<std::string> active(active_ids.begin(), active_ids.end());
  for (const ModResources &m : g->mods)
    if (!active.count(m.id))
      g->inactive_mods.insert(m.id);
  rebuild("mods");
  g->remap_pending = true;
}

} // namespace gtasamf::resources::session
