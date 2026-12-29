// Resource packs and mods' resources/ folders (spec 008, research R1, data-model.md "Entry" and
// "Asset file", contracts/pack-format.md): finding them and classifying their files. Pure file-system
// reading; no game access.
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gtasamf::resources {

enum class AssetKind {
    Archive, // an entry of one of the game's archives: models/gta3.img/infernus.txd
    Loose,   // a loose visual file: models/hud.txd
    Sound,   // audio/sfx/<PAK>/Bank_NNN/sound_NNN.(wav|ogg)
    Track,   // audio/streams/<PAK>/Track_NNN.(ogg|wav)
};

struct AssetFile {
    AssetKind kind = AssetKind::Loose;
    // The index key (lower case, '/'): archive entries "models/gta3.img|infernus.txd", loose files
    // "models/hud.txd", sounds "sfx|genrl|3|12" (pak, bank and sound, 1-based), tracks "stream|ch|4".
    std::string key;
    std::string archive; // archive entries: "models/gta3.img"
    std::string entry;   // archive entries: "infernus.txd"
    std::string pak;     // sounds and tracks: the pak's name, lower case
    int bank = 0, sound = 0, track = 0; // 1-based, as the path spells them
    std::filesystem::path path;         // the file
    std::uint64_t size = 0;
};

struct Problem {
    std::string file; // relative to the entry's folder, '/'
    std::string problem; // duplicate | name-too-long | data-file-not-supported | unknown-file | undecodable
};

struct Entry {
    std::string id; // the folder's name (packs) or "mod:<mod id>"
    bool is_mod = false;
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

// Every pack folder under `packs_dir` (in folder-name order) and every mod's resources/ that exists.
std::vector<Entry> discover(const std::filesystem::path& packs_dir, const std::vector<ModResources>& mods);

// One folder's files (a pack's or a mod's resources/).
void scan(Entry& entry);

// pack.ini's [pack] section into the entry's name/author/version/description (limits as 006's mod.ini:
// name 64, author 256, version 32, description 1024 bytes). Returns false (and leaves the entry) if
// the text isn't valid.
bool parse_pack_ini(std::string_view text, Entry& entry);

// A path the game opens, as an index key for a loose file: lower case, '/', no "./", no leading '/'.
std::string normalise_path(std::string_view path);

} // namespace gtasamf::resources
