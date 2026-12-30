// Resource packs, mods' resources/ folders and modloader's mod folders (spec 008, research R1,
// data-model.md "Entry" and "Asset file", contracts/pack-format.md): finding them and classifying their
// files. Pure file-system reading; no game access.
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace gtasamf::resources {

enum class AssetKind {
    Named,   // a visual file matched by its name wherever it sits in the entry, as the game resolves
             // names across its archives (and as modloader does): the streaming slot of that name, and
             // any loose file of that name the game opens
    Archive, // an entry of an archive the game keeps apart, in a folder named like it: player.img/coach.dff
    Sound,   // <PAK>/Bank_N/sound_N.(wav|ogg), anywhere in the entry
    Track,   // <PAK>/Track_N.(ogg|wav), anywhere in the entry
    Ide,     // an .ide file an IDE line of the entry's .txt files names (modloader's loader lines): loaded
             // with the game's own IDE loader before the archives' directories are read
};

struct AssetFile {
    AssetKind kind = AssetKind::Named;
    // The index key (lower case): named files "name|infernus.txd", kept-apart archives' entries
    // "player.img|coach.dff", sounds "sfx|genrl|3|12" (pak, bank and sound, 1-based), tracks "stream|ch|4".
    std::string key;
    std::string archive; // Archive: the folder's name, "player.img" or "cuts.img"
    std::string entry;   // Named and Archive: the file name, lower case, "infernus.txd"
    std::string pak;     // sounds and tracks: the pak's name, lower case
    int bank = 0, sound = 0, track = 0; // 1-based, as the path spells them
    std::filesystem::path path;         // the file (for an archive's entry: the archive)
    std::uint64_t size = 0;
    std::uint64_t offset = 0;           // an archive's entry: its first byte in `path`
    bool in_archive = false;            // an entry of an .img in the pack (not a loose file of its own)
};

struct Problem {
    std::string file;    // relative to the entry's folder, '/'
    std::string problem; // duplicate | name-too-long | data-file-not-supported | unknown-file |
                         // undecodable | pak-assumed-genrl
};

struct Entry {
    std::string id; // the folder's name (packs), "mod:<mod id>", or "modloader:<folder>"
    bool is_mod = false;
    bool is_modloader = false;       // a mod folder in modloader/
    std::size_t not_served = 0;      // modloader mods: files gtasamf doesn't serve (scripts, data...), counted
    std::size_t archives = 0;        // .img files read as containers
    std::size_t archive_shadowed = 0; // archive entries another file of the same entry has (counted)
    int modloader_priority = 50;     // modloader.ini's (1-100), for the first time it's listed
    bool modloader_ignored = false;  // modloader.ini ignores it: listed off the first time
    std::filesystem::path folder;
    std::string name, author, version, description;
    std::vector<AssetFile> files;
    std::vector<Problem> problems;
};

// A mod's resources/ folder, as 006's mod manager knows it.
struct ModResources {
    std::string id, name, author, version, description;
    std::filesystem::path resources; // mods/<id>/resources
};

// modloader.ini (modloader's own settings in modloader/): the active profile's priorities (1-100, 50
// by default, 0 ignores), its ignored mods (wildcards), IgnoreAllMods, and ExcludeAllMods with IncludeMods.
struct ModloaderConfig {
    std::vector<std::pair<std::string, int>> priority; // lower-case mod folder name, priority
    std::vector<std::string> ignore, include;         // lower-case wildcards
    bool ignore_all = false, exclude_all = false;
    int priority_of(const std::string& mod) const;    // 0: ignored
};
ModloaderConfig parse_modloader_ini(std::string_view text);

// Every pack folder under `packs_dir` (in folder-name order), every mod's resources/ that exists, and
// (when `modloader_dir` isn't empty) every mod folder in modloader/, highest modloader.ini priority first.
std::vector<Entry> discover(const std::filesystem::path& packs_dir, const std::vector<ModResources>& mods,
                            const std::filesystem::path& modloader_dir = {});

// One folder's files (a pack's, a mod's resources/, a modloader mod's).
void scan(Entry& entry);

// pack.ini's [pack] section into the entry's name/author/version/description (limits as 006's mod.ini:
// name 64, author 256, version 32, description 1024 bytes). Returns false (and leaves the entry) if
// the text isn't valid.
bool parse_pack_ini(std::string_view text, Entry& entry);

// A path the game opens, lower case, '/', no "./", no leading '/'.
std::string normalise_path(std::string_view path);

// The index key a loose open of `path` looks up: "name|<file name>".
std::string named_key(std::string_view path);

} // namespace gtasamf::resources
