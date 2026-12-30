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

using LogSink = std::function<void(LogLevel, const char *event,
                                   const std::string &message)>;

struct Paths {
  std::filesystem::path
      packs_dir; // <game dir>/resourcepacks (retail), <user dir>/resourcepacks
  std::filesystem::path state_dir; // gtasamf/: resourcepacks.ini, cache/audio/
  std::filesystem::path
      game_root; // the folder the game's relative paths start from
  // modloader's mods folder (<game dir>/modloader): its mod folders are entries
  // too, unless modloader itself is installed (modloader.asi), which loads them
  // already. Empty: not looked at.
  std::filesystem::path modloader_dir;
};

// The build's call into the game's IDE loader (CFileLoader::LoadObjectTypes);
// false if it couldn't.
using IdeLoader = std::function<bool(const std::filesystem::path &file)>;

// What this build can serve (research R9); a kind left out is logged
// unavailable with its reason.
struct Kinds {
  bool archives = false, loose = false, sounds = false, tracks = false;
  bool tracks_as_wav = false; // the build plays replacement tracks only as WAV
                              // (the track cache, Android)
  bool tracks_ogg_only = false; // the build streams replacement tracks only as
                                // Ogg Vorbis (retail PC)
  bool ide =
      false; // the build can load a pack's IDE files with the game's loader
  IdeLoader load_ide;      // that loader (with ide)
  std::string unavailable; // "kind:reason,..."
};

// `active_mods`: the mods whose resources/ count (enabled and running); the
// others are listed but off.
void start(const Paths &paths, const Kinds &kinds,
           std::vector<ModResources> mods,
           const std::vector<std::string> &active_mods, LogSink log);
void stop();
bool started();

// The current index (nullptr before start, after stop, with no packs). Any
// thread.
const Index *index();

// --- the game's points
// --------------------------------------------------------------------------
void set_streaming(
    StreamingAccess *access);    // the build's streaming table (archives kind)
StreamingOverrides *streaming(); // nullptr without the archives kind
void directory_loaded(
    int image);           // CStreaming::LoadCdDirectory(char const*,int), after
void directories_begin(); // CStreaming::LoadCdDirectory(), before: the packs'
                          // IDE files
void directories_done();  // CStreaming::LoadCdDirectory(), after
// RwStreamOpen / CFileMgr::OpenFile, before: the pack file to open instead, or
// nothing.
std::optional<std::filesystem::path> open_path(std::string_view path,
                                               std::string_view mode);
void frame(); // the start of CGame::Process: applies a pending change live
              // (research R6)
// Sounds and tracks (nullptr without either kind): the game's lookup files read
// at start.
AudioOverrides *audio();

// --- the window
// ---------------------------------------------------------------------------------
std::vector<ListItem> order();
// Saves the new order (and on/off), rebuilds the index and applies what can
// apply now. `in_game`: a game is running (changes to once-loaded files then
// wait for a restart).
void set_order(const std::vector<ListItem> &order, bool in_game);
// The note under the list after a change in game, or empty
// (contracts/window.md).
std::string change_note();
Kinds kinds();
std::filesystem::path packs_dir();

// --- 006's mods
// ---------------------------------------------------------------------------------
// A mod was enabled, disabled, or faulted: its resources/ entry follows
// (FR-010).
void mods_changed(std::vector<ModResources> mods,
                  std::vector<std::string> active_ids);

} // namespace gtasamf::resources::session
