// Spec 008: the resource-pack session.
#include "common/resources/resources_session.h"
#include "common/resources/path_text.h"

#include <algorithm>
#include <memory>
#include <mutex>
#include <set>

#include <fstream>
#include <iterator>
#include <map>
#include <unordered_map>

#include "common/resources/data_cache.h"
#include "common/resources/data_kinds.h"
#include "common/resources/data_merge.h"
#include "common/resources/gta_dat.h"
#include "common/resources/loose_files.h"

#ifndef GTASAMF_CORE_VERSION
#define GTASAMF_CORE_VERSION "0.0.0"
#endif
#ifndef GTASAMF_CORE_REVISION
#define GTASAMF_CORE_REVISION ""
#endif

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
  fs::path m_Modloader; // the modloader folder in use, or empty
  std::string m_ModloaderState =
      "absent"; // used | absent | skipped-modloader-installed
  bool m_bRemapPending = false;
  std::string m_Note;
  // spec 009: the host's verdicts (FR-008), and the data files as the start set
  // them (FR-010): by key "name|<file>"
  std::set<std::string> m_Checked;
  std::map<std::string, std::string> m_Refused; // id -> reason
  struct CServed {
    fs::path m_Path;
    int m_nFrom = 1; // 1: one entry's file; 2: merged or generated
    std::vector<std::string> m_Ids; // highest first
  };
  std::unordered_map<std::string, CServed> m_Data;
  std::map<std::string, fs::path> m_GameData; // the game's data files by name
  std::map<std::string, std::vector<CDataFileState>> m_DataStates; // by id
  const CIndex *m_pStartIndex = nullptr; // kept alive by m_Holder
  // the models' last providers (gtasamf/provenance.tsv), and this load's
  // hidden items
  CProvenance m_Provenance;
  std::vector<CMissingItem> m_Missing;
  size_t m_nMissingDropped = 0;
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
  // the host's check, once per enabled entry before it's used (spec 009 FR-008)
  if (g->m_Kinds.m_CheckEntry)
    for (const CListItem &i : effective) {
      if (!i.m_bEnabled || !g->m_Checked.insert(i.m_Id).second)
        continue;
      for (const CEntry &en : found)
        if (en.m_Id == i.m_Id) {
          std::string reason;
          if (!g->m_Kinds.m_CheckEntry(en, reason)) {
            g->m_Refused[i.m_Id] =
                reason.empty() ? std::string("refused by the game") : reason;
            Write(LOG_LEVEL_WARN, "PACK_REFUSED",
                  "id=" + i.m_Id + " reason=" + Qstr(g->m_Refused[i.m_Id]));
          }
          break;
        }
    }
  for (CListItem &i : effective)
    if (g->m_Refused.count(i.m_Id))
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
  add(k.m_bData, "data");
  add(k.m_bIpl, "ipl");
  return s;
}

// Spec 009: the data files a start serves (research R1, R3-R6).
class CDataStart {
public:
  static bool EndsWith(std::string_view s, std::string_view suffix) {
    return s.size() >= suffix.size() &&
           s.substr(s.size() - suffix.size()) == suffix;
  }

  static std::string Lower(std::string s) {
    for (char &c : s)
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
  }

  static std::string ReadAll(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return {std::istreambuf_iterator<char>(in),
            std::istreambuf_iterator<char>()};
  }

  // The game's data files by name, under its data folder (any case)
  static std::map<std::string, fs::path> GameDataFiles(const fs::path &root) {
    std::map<std::string, fs::path> files;
    std::error_code ec;
    for (fs::directory_iterator it(root, ec), end; !ec && it != end;
         it.increment(ec)) {
      if (!it->is_directory(ec) || Lower(Utf8(it->path().filename())) != "data")
        continue;
      for (fs::recursive_directory_iterator d(it->path(), ec), e2;
           !ec && d != e2; d.increment(ec))
        if (d->is_regular_file(ec)) {
          const std::string name = Lower(Utf8(d->path().filename()));
          if (CDataKinds::RuleOf(name) != DATA_RULE_NONE)
            files.emplace(name, d->path());
        }
    }
    return files;
  }

  static bool IsBinaryIpl(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    char magic[4] = {};
    in.read(magic, 4);
    return in.gcount() == 4 && std::string_view(magic, 4) == "bnry";
  }

  // Spec 009: what each data key serves this start (research R1, R3-R6). Run
  // once, after the start's index: data files don't change while the game runs.
  static void Build(const CIndex *pIdx) {
    if (!g->m_Kinds.m_bData || !pIdx)
      return;
    g->m_GameData = GameDataFiles(g->m_Paths.m_GameRoot);
    struct CCopy {
      size_t m_nEntry;
      const CAssetFile *m_pFile;
    };
    std::map<std::string, std::vector<CCopy>> copies; // highest first
    std::vector<std::string> ideLines, iplLines;      // lowest first
    std::vector<std::string> lineIds;
    for (size_t e = pIdx->m_Entries.size(); e-- > 0;) {
      if (!pIdx->m_State[e].m_bEnabled)
        continue;
      const CEntry &en = pIdx->m_Entries[e];
      ideLines.insert(ideLines.end(), en.m_IdeLines.begin(),
                      en.m_IdeLines.end());
      iplLines.insert(iplLines.end(), en.m_IplLines.begin(),
                      en.m_IplLines.end());
      if (!en.m_IdeLines.empty() || !en.m_IplLines.empty())
        lineIds.insert(lineIds.begin(), en.m_Id);
    }
    for (size_t e = 0; e < pIdx->m_Entries.size(); ++e) {
      if (!pIdx->m_State[e].m_bEnabled)
        continue;
      for (const CAssetFile &f : pIdx->m_Entries[e].m_Files) {
        if (f.m_Kind != ASSET_DATA || f.m_bInArchive)
          continue;
        if (CDataKinds::IsNeverOpened(f.m_Entry)) {
          Write(LOG_LEVEL_INFO, "DATA_UNUSED",
                "id=" + pIdx->m_Entries[e].m_Id + " file=" + Qstr(f.m_Entry));
          continue;
        }
        if (EndsWith(f.m_Entry, ".ipl") && IsBinaryIpl(f.m_Path))
          continue; // a streamed IPL: the archives' (research R2)
        copies[f.m_Key].push_back({e, &f});
      }
    }
    auto idOf = [&](size_t e) { return pIdx->m_Entries[e].m_Id; };
    auto state = [&](size_t e, const std::string &key, const char *pState,
                     size_t dropped = 0) {
      g->m_DataStates[idOf(e)].push_back({key, pState, dropped});
    };
    // gta.dat in effect, and the files it and the loader lines name (FR-004)
    const auto gtaCopies = copies.find("name|gta.dat");
    const fs::path gtaGame =
        g->m_GameData.count("gta.dat") ? g->m_GameData["gta.dat"] : fs::path();
    const fs::path gtaBase = gtaCopies != copies.end()
                                 ? gtaCopies->second.front().m_pFile->m_Path
                                 : gtaGame;
    std::set<std::string> named = CGtaDat::NamedFiles(ReadAll(gtaBase));
    named.insert(ideLines.begin(), ideLines.end());
    named.insert(iplLines.begin(), iplLines.end());
    if (g->m_GameData.count("default.dat"))
      for (const std::string &n :
           CGtaDat::NamedFiles(ReadAll(g->m_GameData["default.dat"])))
        named.insert(n);

    // the version and the build's revision: a merge rule can change between
    // builds of one version
    const CDataCache cache(g->m_Paths.m_StateDir / "cache" / "data",
                           std::string(GTASAMF_CORE_VERSION) + "+" +
                               GTASAMF_CORE_REVISION);
    for (auto &[key, list] : copies) {
      const std::string name = key.substr(5); // after "name|"
      if ((EndsWith(name, ".ide") || EndsWith(name, ".ipl")) &&
          !g->m_GameData.count(name) && !named.count(name)) {
        for (const CCopy &c : list) {
          Write(LOG_LEVEL_WARN, "DATA_NOT_LOADED",
                "id=" + idOf(c.m_nEntry) + " file=" + Qstr(name));
          state(c.m_nEntry, key, "not-loaded");
        }
        continue;
      }
      CState::CServed served;
      const bool merge =
          list.size() > 1 && CDataKinds::RuleOf(name) == DATA_RULE_MERGE;
      if (!merge) {
        served.m_Path = list.front().m_pFile->m_Path;
        served.m_Ids = {idOf(list.front().m_nEntry)};
        state(list.front().m_nEntry, key, "used");
        for (size_t i = 1; i < list.size(); ++i)
          state(list[i].m_nEntry, key, "overridden");
        g->m_Data[key] = served;
        if (key != "name|gta.dat")
          Write(LOG_LEVEL_INFO, "DATA_FILE",
                "key=" + Qstr(key) +
                    " from=entry ids=" + Qstr(served.m_Ids[0]) + " cache=none");
        continue;
      }
      // two or more copies of a mergeable file: three-way against the game's
      std::vector<fs::path> inputs;
      std::string order;
      const auto game = g->m_GameData.find(name);
      if (game != g->m_GameData.end())
        inputs.push_back(game->second);
      order = game != g->m_GameData.end() ? "game" : "none";
      std::vector<std::string> texts;
      for (const CCopy &c : list) {
        inputs.push_back(c.m_pFile->m_Path);
        texts.push_back(ReadAll(c.m_pFile->m_Path));
        served.m_Ids.push_back(idOf(c.m_nEntry));
        order += "," + idOf(c.m_nEntry);
      }
      const CDataMergeResult merged = CDataMerge::Merge(
          CDataKinds::FormatOf(name),
          game != g->m_GameData.end() ? ReadAll(game->second) : std::string(),
          texts);
      std::optional<fs::path> out = cache.Find(name, inputs, order);
      const bool hit = out.has_value();
      if (!out)
        out = cache.Store(name, inputs, order, merged.m_Text);
      if (!out) {
        Write(LOG_LEVEL_WARN, "PACK_PROBLEM",
              "file=" + Qstr(name) + " problem=cache-unwritable");
        continue;
      }
      served.m_Path = *out;
      served.m_nFrom = 2;
      g->m_Data[key] = served;
      std::string ids;
      for (const std::string &i : served.m_Ids)
        ids += (ids.empty() ? "" : ",") + i;
      Write(LOG_LEVEL_INFO, "DATA_FILE",
            "key=" + Qstr(key) + " from=merge ids=" + Qstr(ids) +
                " cache=" + (hit ? "hit" : "built"));
      size_t n = 0;
      for (const CDataConflict &c : merged.m_Conflicts) {
        if (++n > 200) {
          Write(LOG_LEVEL_INFO, "DATA_CONFLICT",
                "key=" + Qstr(key) +
                    " more=" + std::to_string(merged.m_Conflicts.size() - 200));
          break;
        }
        std::string others;
        for (size_t o : c.m_Others)
          others += (others.empty() ? "" : ",") + served.m_Ids[o];
        Write(LOG_LEVEL_INFO, "DATA_CONFLICT",
              "key=" + Qstr(key) + " record=" + Qstr(c.m_Record) + " winner=" +
                  served.m_Ids[c.m_nWinner] + " others=" + Qstr(others));
      }
      for (size_t c = 0; c < list.size(); ++c) {
        state(list[c].m_nEntry, key, "merged", merged.m_Dropped[c]);
        if (merged.m_Dropped[c])
          Write(LOG_LEVEL_INFO, "DATA_DROPPED",
                "key=" + Qstr(key) + " id=" + served.m_Ids[c] +
                    " dropped=" + std::to_string(merged.m_Dropped[c]));
        for (size_t line : merged.m_Malformed[c])
          Write(LOG_LEVEL_WARN, "DATA_LINE",
                "key=" + Qstr(key) + " id=" + served.m_Ids[c] +
                    " file=" + Qstr(Utf8(list[c].m_pFile->m_Path.filename())) +
                    " line=" + std::to_string(line));
      }
    }
    // gta.dat: the one in effect, or generated with the loader lines (research
    // R5)
    const bool fromEntry = gtaCopies != copies.end();
    if (!ideLines.empty() || !iplLines.empty()) {
      std::string order = "ide";
      for (const std::string &l : ideLines)
        order += "," + l;
      order += ";ipl";
      for (const std::string &l : iplLines)
        order += "," + l;
      const std::vector<fs::path> inputs{gtaBase};
      std::optional<fs::path> out = cache.Find("gta.dat", inputs, order);
      if (!out)
        out = cache.Store(
            "gta.dat", inputs, order,
            CGtaDat::Generate(ReadAll(gtaBase), ideLines, iplLines));
      if (out) {
        CState::CServed served;
        served.m_Path = *out;
        served.m_nFrom = 2;
        if (fromEntry)
          served.m_Ids.push_back(idOf(gtaCopies->second.front().m_nEntry));
        for (const std::string &id : lineIds)
          if (std::find(served.m_Ids.begin(), served.m_Ids.end(), id) ==
              served.m_Ids.end())
            served.m_Ids.push_back(id);
        g->m_Data["name|gta.dat"] = served;
      }
      Write(LOG_LEVEL_INFO, "DATA_GTA_DAT",
            std::string("from=generated") +
                (fromEntry ? " id=" + idOf(gtaCopies->second.front().m_nEntry)
                           : std::string()) +
                " ide_lines=" + std::to_string(ideLines.size()) +
                " ipl_lines=" + std::to_string(iplLines.size()));
    } else {
      Write(LOG_LEVEL_INFO, "DATA_GTA_DAT",
            std::string("from=") + (fromEntry ? "entry" : "game") +
                (fromEntry ? " id=" + idOf(gtaCopies->second.front().m_nEntry)
                           : std::string()) +
                " ide_lines=0 ipl_lines=0");
    }
  }
};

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
  g->m_pStartIndex = g->m_Holder.Current();
  g->m_Provenance.Load(paths.m_StateDir / "provenance.tsv");
  if (g->m_pStartIndex && g->m_Provenance.Update(*g->m_pStartIndex))
    g->m_Provenance.Save(paths.m_StateDir / "provenance.tsv");
  CDataStart::Build(g->m_pStartIndex);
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
  // spec 008 loaded the packs' IDE files here; since spec 009 they're lines of
  // the generated gta.dat (research R5), which the game reads itself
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
  // spec 009: a data file is the start's (FR-010), whatever the order now
  const std::string looseKey = LooseKey(path, g->m_Paths.m_GameRoot, cwd);
  const std::string dataKey =
      looseKey.empty() ? std::string() : NamedKey(looseKey);
  if (!dataKey.empty() &&
      CDataKinds::RuleOf(dataKey.substr(5)) != DATA_RULE_NONE) {
    if (mode.find('w') != std::string_view::npos ||
        mode.find('a') != std::string_view::npos ||
        mode.find('+') != std::string_view::npos)
      return std::nullopt;
    auto it = g->m_Data.find(dataKey);
    if (it == g->m_Data.end() || fs::path(path).lexically_normal() ==
                                     it->second.m_Path.lexically_normal())
      return std::nullopt;
    Write(LOG_LEVEL_DEBUG, "PACK_SERVED",
          "key=" + Qstr(dataKey) +
              " kind=" + (it->second.m_nFrom == 2 ? "merged" : "data"));
    return it->second.m_Path;
  }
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
                       "textures loaded at start, and data "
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

std::string RefusedReason(const std::string &id) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return {};
  auto it = g->m_Refused.find(id);
  return it == g->m_Refused.end() ? std::string() : it->second;
}

std::vector<CDataFileState> DataFiles(const std::string &id) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return {};
  auto it = g->m_DataStates.find(id);
  return it == g->m_DataStates.end() ? std::vector<CDataFileState>{}
                                     : it->second;
}

std::vector<CEntryInfo> EntriesInUse() {
  std::vector<CEntryInfo> out;
  if (!g || !g->m_pStartIndex)
    return out;
  const CIndex *pIdx = g->m_pStartIndex;
  for (size_t e = 0; e < pIdx->m_Entries.size(); ++e)
    if (pIdx->m_State[e].m_bEnabled) {
      const CEntry &en = pIdx->m_Entries[e];
      out.push_back(
          {en.m_Id,
           en.m_Name.empty() ? Utf8(en.m_Folder.filename()) : en.m_Name,
           en.m_Version, en.m_Folder});
    }
  return out;
}

void MissingBegin() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  g->m_Missing.clear();
  g->m_nMissingDropped = 0;
}

void MissingReport(std::string_view kind, std::string_view name,
                   std::string_view where) {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  if (!g)
    return;
  CMissingItem item{std::string(kind), std::string(name), std::string(where),
                    g->m_Provenance.Find(name)};
  Write(LOG_LEVEL_INFO, "SAVE_MISSING",
        "kind=" + Qstr(item.m_Kind) + " name=" + Qstr(item.m_Name) +
            " where=" + Qstr(item.m_Where) + " last=" +
            (item.m_LastProvider ? Qstr(item.m_LastProvider->m_Id)
                                 : std::string("none")));
  if (g->m_Missing.size() < MISSING_ITEMS_MAX)
    g->m_Missing.push_back(std::move(item));
  else
    ++g->m_nMissingDropped;
}

std::vector<CMissingItem> Missing() {
  std::lock_guard<std::mutex> lock(g_ui_mutex);
  return g ? g->m_Missing : std::vector<CMissingItem>{};
}

int DataSource(std::string_view file, std::vector<std::string> &ids) {
  ids.clear();
  if (!g || !g->m_pStartIndex)
    return -1;
  std::string name(file);
  const size_t slash = name.find_last_of("\\/");
  if (slash != std::string::npos)
    name.erase(0, slash + 1);
  name = CDataStart::Lower(name);
  auto it = g->m_Data.find("name|" + name);
  if (it != g->m_Data.end()) {
    ids = it->second.m_Ids;
    return it->second.m_nFrom;
  }
  return g->m_GameData.count(name) ? 0 : -1;
}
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
