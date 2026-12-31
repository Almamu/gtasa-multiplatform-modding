// Resource packs, mods' resources/ folders and modloader's mod folders (spec
// 008, research R1, data-model.md "Entry" and "Asset file",
// contracts/pack-format.md): finding them and classifying their files. Pure
// file-system reading; no game access.
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace gtasamf::resources {

enum eAssetKind {
  ASSET_NAMED, // a visual file matched by its name wherever it sits in the
               // entry, as the game resolves names across its archives (and as
               // modloader does): the streaming slot of that name, and any
               // loose file of that name the game opens
  ASSET_ARCHIVE, // an entry of an archive the game keeps apart, in a folder
                 // named like it: player.img/coach.dff
  ASSET_SOUND,   // <PAK>/Bank_N/sound_N.(wav|ogg), anywhere in the entry
  ASSET_TRACK,   // <PAK>/Track_N.(ogg|wav), anywhere in the entry
  ASSET_DATA,    // a data file (spec 009, contracts/data-files.md): .ide, .ipl,
                 // gta.dat, handling.cfg..., matched by its name where the game
                 // opens it, or (a binary .ipl) where it streams it
};

struct CAssetFile {
  eAssetKind m_Kind = ASSET_NAMED;
  // The index key (lower case): named files "name|infernus.txd", kept-apart
  // archives' entries "player.img|coach.dff", sounds "sfx|genrl|3|12" (pak,
  // bank and sound, 1-based), tracks "stream|ch|4".
  std::string m_Key;
  std::string
      m_Archive; // Archive: the folder's name, "player.img" or "cuts.img"
  std::string
      m_Entry; // Named and Archive: the file name, lower case, "infernus.txd"
  std::string m_Pak; // sounds and tracks: the pak's name, lower case
  int m_nBank = 0, m_nSound = 0,
      m_nTrack = 0; // 1-based, as the path spells them
  std::filesystem::path
      m_Path; // the file (for an archive's entry: the archive)
  uint64_t m_nSize = 0;
  uint64_t m_nOffset = 0; // an archive's entry: its first byte in `path`
  bool m_bInArchive =
      false; // an entry of an .img in the pack (not a loose file of its own)
};

struct CProblem {
  std::string m_File;    // relative to the entry's folder, '/'
  std::string m_Problem; // duplicate | name-too-long | data-file-not-supported
                         // | unknown-file | undecodable | pak-assumed-genrl
};

struct CEntry {
  std::string m_Id; // the folder's name (packs), "mod:<mod id>", or
                    // "modloader:<folder>"
  bool m_bIsMod = false;
  bool m_bIsModloader = false; // a mod folder in modloader/
  size_t m_nNotServed = 0;     // modloader mods: files gtasamf doesn't serve
                               // (scripts, data...), counted
  size_t m_nArchives = 0;      // .img files read as containers
  size_t m_nArchiveShadowed =
      0; // archive entries another file of the same entry has (counted)
  int m_nModloaderPriority =
      50; // modloader.ini's (1-100), for the first time it's listed
  bool m_bModloaderIgnored =
      false; // modloader.ini ignores it: listed off the first time
  std::filesystem::path m_Folder;
  std::string m_Name, m_Author, m_Version, m_Description;
  std::vector<CAssetFile> m_Files;
  std::vector<CProblem> m_Problems;
  // modloader's loader lines in the entry's .txt files (spec 009, research
  // R5): the file names IDE <path> and IPL <path> give, lower case, in order
  std::vector<std::string> m_IdeLines, m_IplLines;
};

// A mod's resources/ folder, as 006's mod manager knows it.
struct CModResources {
  std::string m_Id, m_Name, m_Author, m_Version, m_Description;
  std::filesystem::path m_Resources; // mods/<id>/resources
};

// modloader.ini (modloader's own settings in modloader/): the active profile's
// priorities (1-100, 50 by default, 0 ignores), its ignored mods (wildcards),
// IgnoreAllMods, and ExcludeAllMods with IncludeMods.
struct CModloaderConfig {
  std::vector<std::pair<std::string, int>>
      m_Priority; // lower-case mod folder name, priority
  std::vector<std::string> m_Ignore, m_Include; // lower-case wildcards
  bool m_bIgnoreAll = false, m_bExcludeAll = false;
  int PriorityOf(const std::string &mod) const; // 0: ignored
};
CModloaderConfig ParseModloaderIni(std::string_view text);

// Every pack folder under `packs_dir` (in folder-name order), every mod's
// resources/ that exists, and (when `modloader_dir` isn't empty) every mod
// folder in modloader/, highest modloader.ini priority first.
std::vector<CEntry> Discover(const std::filesystem::path &packsDir,
                             const std::vector<CModResources> &mods,
                             const std::filesystem::path &modloaderDir = {});

// One folder's files (a pack's, a mod's resources/, a modloader mod's).
void Scan(CEntry &entry);

// pack.ini's [pack] section into the entry's name/author/version/description
// (limits as 006's mod.ini: name 64, author 256, version 32, description 1024
// bytes). Returns false (and leaves the entry) if the text isn't valid.
bool ParsePackIni(std::string_view text, CEntry &entry);

// A path the game opens, lower case, '/', no "./", no leading '/'.
std::string NormalisePath(std::string_view path);

// The index key a loose open of `path` looks up: "name|<file name>".
std::string NamedKey(std::string_view path);

} // namespace gtasamf::resources
