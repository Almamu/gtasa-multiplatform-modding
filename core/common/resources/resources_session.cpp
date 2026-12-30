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

struct CState {
  CPaths m_Paths;
  CKinds m_Kinds;
  LogSink m_Log;
  std::vector<CModResources> m_Mods;
  std::set<std::string> m_InactiveMods; // mods' entries that don't count (mod
                                        // disabled or faulted)
  std::vector<CListItem> m_Order;
  CIndexHolder m_Holder;
  CStreamingAccess *m_pAccess = nullptr;
  std::unique_ptr<CStreamingOverrides> m_Streaming;
  std::unique_ptr<CAudioOverrides> m_Audio;
  bool m_bIdesLoaded =
      false;            // once, before the game reads its archives' directories
  fs::path m_Modloader; // the modloader folder in use, or empty
  std::string m_ModloaderState =
      "absent"; // used | absent | skipped-modloader-installed
  bool m_bRemapPending = false;
  std::string m_Note;
};

std::unique_ptr<CState> g;
std::mutex g_ui_mutex; // the window and the session's own calls (main thread;
                       // the lock is for safety)

void Write(eLogLevel level, const char *pEvent, const std::string &message) {
  if (g && g->m_Log)
    g->m_Log(level, pEvent, message);
}

std::string Qstr(const std::string &s) {
  std::string out = "\"";
  for (char c : s)
    out += (c == '"' ? '\'' : c);
  return out + "\"";
}

// Rebuilds the index from disk for the current order; logs as
// contracts/log-format-delta.md says.
void Rebuild(const char *pChanged) {
  std::vector<CEntry> found =
      Discover(g->m_Paths.m_PacksDir, g->m_Mods, g->m_Modloader);
  g->m_Order = MergeList(g->m_Order, found);
  std::vector<CListItem> effective = g->m_Order;
  for (CListItem &i : effective)
    if (g->m_InactiveMods.count(i.m_Id.substr(i.m_Id.rfind(':') + 1)) &&
        i.m_Id.rfind("mod:", 0) == 0)
      i.m_bEnabled = false;
  auto idx = BuildIndex(std::move(found), effective);
  std::string active;
  for (size_t e = 0; e < idx->m_Entries.size(); ++e)
    if (idx->m_State[e].m_bEnabled)
      active += (active.empty() ? "" : ",") + idx->m_Entries[e].m_Id;
  if (std::string_view(pChanged) == "start") {
    for (size_t e = 0; e < idx->m_Entries.size(); ++e) {
      const CEntry &en = idx->m_Entries[e];
      Write(LOG_LEVEL_INFO, "PACK_FOUND",
            "id=" + en.m_Id + " kind=" +
                (en.m_bIsMod         ? "mod"
                 : en.m_bIsModloader ? "modloader"
                                     : "pack") +
                " name=" + Qstr(en.m_Name) +
                " files=" + std::to_string(en.m_Files.size()) +
                " enabled=" + (idx->m_State[e].m_bEnabled ? "1" : "0") +
                " position=" + std::to_string(e + 1) +
                (en.m_bIsModloader
                     ? " not_served=" + std::to_string(en.m_nNotServed)
                     : std::string()) +
                (en.m_nArchives
                     ? " archives=" + std::to_string(en.m_nArchives) +
                           " archive_shadowed=" +
                           std::to_string(en.m_nArchiveShadowed)
                     : std::string()));
      for (const CProblem &p : en.m_Problems)
        Write(LOG_LEVEL_WARN, "PACK_PROBLEM",
              "id=" + en.m_Id + " file=" + Qstr(p.m_File) +
                  " problem=" + p.m_Problem);
      if (g->m_Kinds.m_bTracks && g->m_Kinds.m_bTracksOggOnly)
        for (const CAssetFile &f : en.m_Files)
          if (f.m_Kind == ASSET_TRACK && f.m_Path.extension() != ".ogg" &&
              f.m_Path.extension() != ".OGG")
            Write(LOG_LEVEL_WARN, "PACK_PROBLEM",
                  "id=" + en.m_Id + " file=" + Qstr(Utf8(f.m_Path.filename())) +
                      " problem=track-format-not-supported");
    }
  }
  Write(LOG_LEVEL_INFO, "PACK_ORDER",
        "order=" + Qstr(active) + " changed=" + pChanged +
            (std::string_view(pChanged) == "start"
                 ? ""
                 : " applies=" + std::string(g->m_Note.empty()
                                                 ? "now"
                                                 : "partly-at-restart")));
  size_t n = 0;
  for (const CConflict &c : idx->m_Conflicts) {
    if (++n > 200) {
      Write(LOG_LEVEL_INFO, "PACK_CONFLICT",
            "more=" + std::to_string(idx->m_Conflicts.size() - 200));
      break;
    }
    std::string others;
    for (int o : c.m_Others)
      others += (others.empty() ? "" : ",") + idx->m_Entries[size_t(o)].m_Id;
    Write(LOG_LEVEL_INFO, "PACK_CONFLICT",
          "key=" + Qstr(c.m_Key) +
              " winner=" + idx->m_Entries[size_t(c.m_nWinner)].m_Id +
              " others=" + Qstr(others));
  }
  g->m_Holder.Publish(std::move(idx));
  if (g->m_Audio)
    g->m_Audio->Prepare(g->m_Holder.Current()); // tracks to the cache (Android)
}

std::string KindsList(const CKinds &k) {
  std::string s;
  auto add = [&](bool on, const char *pName) {
    if (on)
      s += (s.empty() ? "" : ",") + std::string(pName);
  };
  add(k.m_bArchives, "archives");
  add(k.m_bLoose, "loose");
  add(k.m_bSounds, "sounds");
  add(k.m_bTracks, "tracks");
  add(k.m_bIde, "ide");
  return s;
}

} // namespace

void Start(const CPaths &paths, const CKinds &kinds,
           std::vector<CModResources> mods,
           const std::vector<std::string> &activeMods, LogSink log) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  g = std::make_unique<CState>();
  g->m_Paths = paths;
  g->m_Kinds = kinds;
  g->m_Log = std::move(log);
  g->m_Mods = std::move(mods);
  const std::set<std::string> active(activeMods.begin(), activeMods.end());
  for (const CModResources &m : g->m_Mods)
    if (!active.count(m.m_Id))
      g->m_InactiveMods.insert(m.m_Id);
  g->m_Order = LoadList(paths.m_StateDir / "resourcepacks.ini");
  std::error_code ec;
  fs::create_directories(paths.m_PacksDir, ec);
  if (!paths.m_ModloaderDir.empty() &&
      fs::is_directory(paths.m_ModloaderDir, ec)) {
    const fs::path root = paths.m_ModloaderDir.parent_path();
    if (fs::exists(root / "modloader.asi", ec) ||
        fs::exists(root / "scripts" / "modloader.asi", ec)) {
      g->m_ModloaderState = "skipped-modloader-installed";
    } else {
      g->m_Modloader = paths.m_ModloaderDir;
      g->m_ModloaderState = "used";
    }
  }
  std::vector<CEntry> found =
      Discover(paths.m_PacksDir, g->m_Mods, g->m_Modloader);
  Write(LOG_LEVEL_INFO, "PACKS",
        "state=available folder=" + Qstr(Utf8(paths.m_PacksDir)) + " found=" +
            std::to_string(found.size()) + " kinds=" + KindsList(kinds) +
            (kinds.m_Unavailable.empty()
                 ? ""
                 : " unavailable=" + Qstr(kinds.m_Unavailable)) +
            " modloader=" + g->m_ModloaderState);
  if (kinds.m_bSounds || kinds.m_bTracks) {
    CAudioKeys keys;
    keys.Load(paths.m_GameRoot / "audio" / "CONFIG");
    std::unique_ptr<CTrackCache> cache;
    if (kinds.m_bTracksAsWav)
      cache = std::make_unique<CTrackCache>(
          paths.m_StateDir / "cache" / "audio", 2ull << 30,
          [](const std::string &m) {
            if (m.find("problem=") != std::string::npos)
              Write(LOG_LEVEL_WARN, "PACK_PROBLEM", m);
            else
              Write(LOG_LEVEL_INFO, "PACK_CACHE", m);
          });
    Write(LOG_LEVEL_INFO, "PACK_AUDIO",
          "banks=" + std::to_string(keys.Banks()) +
              " tracks=" + std::to_string(keys.Tracks()) +
              " cache=" + (cache ? "wav" : "none"));
    g->m_Audio = std::make_unique<CAudioOverrides>(
        std::move(keys), std::move(cache),
        [](const std::string &m) { Write(LOG_LEVEL_WARN, "PACK_PROBLEM", m); });
    g->m_Audio->OnServed([](const std::string &key, const char *pKind) {
      Write(LOG_LEVEL_DEBUG, "PACK_SERVED",
            "key=" + Qstr(key) + " kind=" + pKind);
    });
  }
  Rebuild("start");
  SaveList(paths.m_StateDir / "resourcepacks.ini", g->m_Order);
}

void Stop() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  if (g->m_Streaming)
    g->m_Streaming->Stop();
  g->m_Streaming.reset();
  g->m_Audio.reset(); // the cache's thread stops first
  g->m_Holder.Clear();
  g.reset();
}

bool Started() { return g != nullptr; }

const CIndex *Index() { return g ? g->m_Holder.Current() : nullptr; }

CAudioOverrides *Audio() { return g ? g->m_Audio.get() : nullptr; }

void SetStreaming(CStreamingAccess *pAccess) {
  if (!g || !g->m_Kinds.m_bArchives || !pAccess)
    return;
  g->m_pAccess = pAccess;
  g->m_Streaming = std::make_unique<CStreamingOverrides>(*pAccess);
  g->m_Streaming->OnReadFailed([](const std::string &m) {
    Write(LOG_LEVEL_WARN, "PACK_PROBLEM", m + " problem=read-failed");
  });
  g->m_Streaming->OnServed([](const std::string &key) {
    Write(LOG_LEVEL_DEBUG, "PACK_SERVED", "key=" + Qstr(key) + " kind=archive");
  });
}

CStreamingOverrides *Streaming() { return g ? g->m_Streaming.get() : nullptr; }

void DirectoriesBegin() {
  if (!g || g->m_bIdesLoaded)
    return;
  g->m_bIdesLoaded = true;
  const CIndex *pIdx = g->m_Holder.Current();
  if (!pIdx)
    return;
  // lowest priority first: a higher entry's definitions are read last, so
  // they're the ones that stay
  for (size_t e = pIdx->m_Entries.size(); e-- > 0;) {
    if (!pIdx->m_State[e].m_bEnabled)
      continue;
    for (const CAssetFile &f : pIdx->m_Entries[e].m_Files) {
      if (f.m_Kind != ASSET_IDE)
        continue;
      const bool ok = g->m_Kinds.m_bIde && g->m_Kinds.m_LoadIde &&
                      g->m_Kinds.m_LoadIde(f.m_Path);
      Write(ok ? LOG_LEVEL_INFO : LOG_LEVEL_WARN, "PACK_IDE",
            "id=" + pIdx->m_Entries[e].m_Id + " file=" + Qstr(f.m_Entry) +
                " loaded=" + (ok ? "1" : "0"));
    }
  }
}

void DirectoryLoaded(int image) {
  if (g && g->m_Streaming)
    g->m_Streaming->DirectoryLoaded(g->m_Holder.Current(), image);
}

void DirectoriesDone() {
  if (!g || !g->m_Streaming)
    return;
  g->m_Streaming->DirectoriesDone(g->m_Holder.Current());
  for (const CStreamingProblem &p : g->m_Streaming->Problems())
    Write(LOG_LEVEL_WARN, "PACK_PROBLEM",
          "file=" + Qstr(p.m_Key) + " problem=" + p.m_Problem);
  Write(LOG_LEVEL_INFO, "PACK_ARCHIVES",
        "overridden=" + std::to_string(g->m_Streaming->OverriddenCount()) +
            " added=" + std::to_string(g->m_Streaming->AddedCount()));
}

std::optional<fs::path> OpenPath(std::string_view path, std::string_view mode) {
  if (!g || !g->m_Kinds.m_bLoose)
    return std::nullopt;
  // relative paths start from the game's current directory (CFileMgr::SetDir),
  // or its root when the current directory is outside it
  std::error_code ec;
  fs::path cwd = fs::current_path(ec);
  if (ec ||
      LooseKey(".", g->m_Paths.m_GameRoot, cwd).empty() &&
          cwd.lexically_normal() != g->m_Paths.m_GameRoot.lexically_normal())
    cwd = g->m_Paths.m_GameRoot;
  auto sub = LooseSubstitute(g->m_Holder.Current(), path, mode,
                             g->m_Paths.m_GameRoot, cwd);
  // the game opening a pack file we handed it (RwStreamOpen opens our path
  // through fopen): already ours
  if (sub && fs::path(path).lexically_normal() == sub->lexically_normal())
    return std::nullopt;
  if (sub)
    Write(LOG_LEVEL_DEBUG, "PACK_SERVED",
          "key=" + Qstr(LooseKey(path, g->m_Paths.m_GameRoot, cwd)) +
              " kind=loose");
  return sub;
}

void Frame() {
  if (!g || !g->m_bRemapPending)
    return;
  if (!g->m_Streaming) {
    g->m_bRemapPending = false;
    return;
  }
  g->m_bRemapPending = g->m_Streaming->Remap(g->m_Holder.Current()) >
                       0; // slots in flight: next frame
}

std::vector<CListItem> Order() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  return g ? g->m_Order : std::vector<CListItem>{};
}

void SetOrder(const std::vector<CListItem> &order, bool inGame) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  g->m_Order = order;
  SaveList(g->m_Paths.m_StateDir / "resourcepacks.ini", g->m_Order);
  // what applies now and what waits (contracts/window.md)
  g->m_Note = inGame ? "Textures and models change as the game loads them "
                       "again; sounds at their next play, "
                       "tracks at their next start. The HUD, fonts and other "
                       "textures loaded at start, and IDE "
                       "files, change at the next start."
                     : "";
  Rebuild("ui");
  g->m_bRemapPending = true;
}

std::string ChangeNote() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  return g ? g->m_Note : std::string();
}

CKinds Kinds() { return g ? g->m_Kinds : CKinds{}; }
fs::path PacksDir() { return g ? g->m_Paths.m_PacksDir : fs::path(); }

void ModsChanged(std::vector<CModResources> mods,
                 std::vector<std::string> activeIds) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  g->m_Mods = std::move(mods);
  g->m_InactiveMods.clear();
  std::set<std::string> active(activeIds.begin(), activeIds.end());
  for (const CModResources &m : g->m_Mods)
    if (!active.count(m.m_Id))
      g->m_InactiveMods.insert(m.m_Id);
  Rebuild("mods");
  g->m_bRemapPending = true;
}

} // namespace gtasamf::resources::session
