// The process's resource-pack session (spec 008): discovery, the priority list,
// the index and the archive overrides for one core run, and the log lines of
// contracts/log-format-delta.md. Started by the core's start after 006's mods
// session (it lists the mods' resources/), stopped before it. The game's points
// call in through the functions below; each build connects them (retail:
// pc_resources.cpp's hooks; sa_modern: its calls, through
// embed_resource_backend.cpp).
#pragma once

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "common/log_format.h"
#include "common/resources/audio_overrides.h"
#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "common/resources/priority_list.h"
#include "common/resources/provenance.h"
#include "common/resources/resource_backend.h"
#include "common/resources/streaming_overrides.h"

namespace gtasamf::resources::session {

using LogSink = std::function<void(eLogLevel, const char *pEvent,
                                   const std::string &message)>;

struct CPaths {
  std::filesystem::path
      m_PacksDir; // <game dir>/resourcepacks (retail), <user dir>/resourcepacks
  std::filesystem::path m_StateDir; // gtasamf/: resourcepacks.ini, cache/audio/
  std::filesystem::path
      m_GameRoot; // the folder the game's relative paths start from
  // modloader's mods folder (<game dir>/modloader): its mod folders are entries
  // too, unless modloader itself is installed (modloader.asi), which loads them
  // already. Empty: not looked at.
  std::filesystem::path m_ModloaderDir;
};

// The host's check of an entry before it's used (spec 009 FR-008): true to
// accept; false with a reason (UTF-8) to refuse it for this start.
using EntryCheck =
    std::function<bool(const CEntry &entry, std::string &reason)>;

// What this build can serve (research R9); a kind left out is logged
// unavailable with its reason.
struct CKinds {
  bool m_bArchives = false, m_bLoose = false, m_bSounds = false,
       m_bTracks = false;
  bool m_bTracksAsWav = false; // the build plays replacement tracks only as WAV
                               // (the track cache, Android)
  bool m_bTracksOggOnly = false; // the build streams replacement tracks only as
                                 // Ogg Vorbis (retail PC)
  // Spec 009: data files, served where the game opens them (needs loose's
  // point); streamed IPLs (needs archives').
  bool m_bData = false, m_bIpl = false;
  EntryCheck m_CheckEntry;   // the host's check (sa_modern), or none
  std::string m_Unavailable; // "kind:reason,..."
};

// `active_mods`: the mods whose resources/ count (enabled and running); the
// others are listed but off.
void Start(const CPaths &paths, const CKinds &kinds,
           std::vector<CModResources> mods,
           const std::vector<std::string> &activeMods, LogSink log);
void Stop();
bool Started();

// The current index (nullptr before start, after stop, with no packs). Any
// thread.
const CIndex *Index();

// --- the game's points
// --------------------------------------------------------------------------
void SetStreaming(
    CStreamingAccess *pAccess);   // the build's streaming table (archives kind)
CStreamingOverrides *Streaming(); // nullptr without the archives kind
void DirectoryLoaded(
    int image);          // CStreaming::LoadCdDirectory(char const*,int), after
void DirectoriesBegin(); // CStreaming::LoadCdDirectory(), before (spec 008's
                         // IDE files; since 009 they're in the generated
                         // gta.dat, so nothing)
void DirectoriesDone();  // CStreaming::LoadCdDirectory(), after
// RwStreamOpen / CFileMgr::OpenFile, before: the pack file to open instead, or
// nothing.
std::optional<std::filesystem::path> OpenPath(std::string_view path,
                                              std::string_view mode);
void Frame(); // the start of CGame::Process: applies a pending change live
              // (research R6)
// Sounds and tracks (nullptr without either kind): the game's lookup files read
// at start.
CAudioOverrides *Audio();

// --- the window
// ---------------------------------------------------------------------------------
std::vector<CListItem> Order();
// Saves the new order (and on/off), rebuilds the index and applies what can
// apply now. `in_game`: a game is running (changes to once-loaded files then
// wait for a restart).
void SetOrder(const std::vector<CListItem> &order, bool inGame);
// The note under the list after a change in game, or empty
// (contracts/window.md).
std::string ChangeNote();
CKinds Kinds();
std::filesystem::path PacksDir();
// The host's reason for refusing an entry this start, or empty (FR-008).
std::string RefusedReason(const std::string &id);
// An entry's data files as the start set them (FR-012): key, then how each is
// used: "used", "merged" (with others), "overridden" (by an entry above), or
// "not-loaded"; and the game's records its merged copies removed.
struct CDataFileState {
  std::string m_Key, m_State;
  size_t m_nDropped = 0;
};
std::vector<CDataFileState> DataFiles(const std::string &id);

// --- the host's queries (spec 009 FR-009), from the start's snapshot
// ---------------------------------
struct CEntryInfo {
  std::string m_Id, m_Name, m_Version;
  std::filesystem::path m_Folder;
};
std::vector<CEntryInfo> EntriesInUse();
// Where a data file in effect came from: 0 the game's, 1 one entry's, 2 a merge
// (ids highest first), -1 unknown. `file`: a file name or the game's path.
int DataSource(std::string_view file, std::vector<std::string> &ids);

// --- items a save names but no installed entry has (sa_modern's dynamic model
// ids hide them; the Mods window lists them)
// ------------------------------------------
struct CMissingItem {
  std::string m_Kind;  // "vehicle", "object", "pickup", "colour"...
  std::string m_Name;  // the model's (or colour's) name
  std::string m_Where; // "garage", "car generator"...
  std::optional<CProvider> m_LastProvider; // the entry that last provided it
};
// At the start of each load: the last load's list goes.
void MissingBegin();
// One hidden item of this load (at most MISSING_ITEMS_MAX are kept).
void MissingReport(std::string_view kind, std::string_view name,
                   std::string_view where);
std::vector<CMissingItem> Missing();
inline constexpr size_t MISSING_ITEMS_MAX = 1000;

// --- 006's mods
// ---------------------------------------------------------------------------------
// A mod was enabled, disabled, or faulted: its resources/ entry follows
// (FR-010).
void ModsChanged(std::vector<CModResources> mods,
                 std::vector<std::string> activeIds);

} // namespace gtasamf::resources::session
