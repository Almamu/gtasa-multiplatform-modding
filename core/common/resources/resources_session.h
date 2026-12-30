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

// The build's call into the game's IDE loader (CFileLoader::LoadObjectTypes);
// false if it couldn't.
using IdeLoader = std::function<bool(const std::filesystem::path &file)>;

// What this build can serve (research R9); a kind left out is logged
// unavailable with its reason.
struct CKinds {
  bool m_bArchives = false, m_bLoose = false, m_bSounds = false,
       m_bTracks = false;
  bool m_bTracksAsWav = false; // the build plays replacement tracks only as WAV
                               // (the track cache, Android)
  bool m_bTracksOggOnly = false; // the build streams replacement tracks only as
                                 // Ogg Vorbis (retail PC)
  bool m_bIde =
      false; // the build can load a pack's IDE files with the game's loader
  IdeLoader m_LoadIde;       // that loader (with ide)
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
void DirectoriesBegin(); // CStreaming::LoadCdDirectory(), before: the packs'
                         // IDE files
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

// --- 006's mods
// ---------------------------------------------------------------------------------
// A mod was enabled, disabled, or faulted: its resources/ entry follows
// (FR-010).
void ModsChanged(std::vector<CModResources> mods,
                 std::vector<std::string> activeIds);

} // namespace gtasamf::resources::session
