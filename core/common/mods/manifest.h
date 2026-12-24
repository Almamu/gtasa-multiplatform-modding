// A mod's manifest and its checks (spec 006, data-model.md "Mod" and "Checks"; contracts/mod-package.md).
// Platform-neutral and pure: it works on a mod folder's contents already read into memory, so the
// host tests drive it directly. The mod manager reads the files and calls check_mod().
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gtasamf::mods {

enum class ModKind { Compiled, Lua, JavaScript };
const char* to_string(ModKind k); // "compiled", "lua", "javascript"

struct ApiVersion {
    int major = 0, minor = 0;
};

// mod.ini's [mod] section. language/entry/api are read only for loose scripts in developer mode.
struct ModIni {
    std::string id, name, author, version, description, homepage;
    std::string language, entry, api;
};

struct ScriptFile {
    std::string path;  // relative, '/'
    std::string bytes;
};

// The custom sections and the facts the checks need, read from a module without instantiating it.
struct ModuleInfo {
    bool valid = false;           // magic, version and section framing are right
    std::string error;            // why not, when !valid
    std::optional<std::string> api_section, script_section;
    std::optional<std::vector<ScriptFile>> files; // gtasamf.files, when present and well formed
    bool files_malformed = false;
    std::vector<std::string> target_features;      // from "target_features", e.g. "+simd128"
    bool has_tag_section = false;                  // exception handling
    bool has_functions = false;                    // a code section
    struct Import {
        std::string module, name;
        char kind = 0;          // 'f' function, 'm' memory, 't' table, 'g' global, 'x' tag
        std::string signature;  // functions: WAMR form, e.g. "(iii)i"
    };
    std::vector<Import> imports;
    std::optional<std::uint64_t> memory_min_pages; // defined or imported memory
};

ModuleInfo read_module(const std::vector<std::uint8_t>& wasm);

// "M.m", accepting repeats of the same string (each source file including the guest header adds a copy).
std::optional<ApiVersion> parse_api_version(std::string_view raw);
bool api_compatible(ApiVersion mod, ApiVersion core); // same major, minor ≤ core's

std::optional<ModIni> parse_ini(std::string_view text, std::string* error);
bool valid_id(std::string_view id);       // [a-z0-9._-]{1,64}
bool valid_setting_name(std::string_view name); // [A-Za-z0-9_.]{1,64}

// What a mod folder holds, as read by the manager.
struct ModFolder {
    std::string folder_name;
    std::optional<std::string> ini_text;             // mod.ini
    std::optional<std::vector<std::uint8_t>> wasm;   // mod.wasm
    std::uint64_t wasm_size = 0;                     // the file's size (checked before reading)
    std::optional<std::vector<ScriptFile>> loose;    // src/, read only in developer mode
};

// The import table the interface defines: name → WAMR signature (from host_api_table.inc).
using ImportLookup = std::function<std::optional<std::string>(std::string_view name)>;

struct Manifest {
    ModIni ini;
    ModKind kind = ModKind::Compiled;
    ApiVersion api;
    std::string entry;                  // script mods
    std::vector<ScriptFile> files;      // script mods
    std::vector<std::uint8_t> wasm;     // compiled mods: the module to instantiate
    bool loose = false;                 // developer mode: from src/
};

struct CheckResult {
    bool ok = false;
    std::string reason; // the first failed check, for MOD_REJECTED and the Mods window
    Manifest manifest;
};

inline constexpr std::uint64_t kMaxModuleBytes = 8ull * 1024 * 1024;
inline constexpr std::uint64_t kMaxMemoryPages = 256; // 16 MiB

// data-model.md "Checks (in order; the first failure is the reason)". The duplicate-id rule needs
// every folder, so the manager applies it.
CheckResult check_mod(const ModFolder& folder, ApiVersion core, const ImportLookup& imports,
                      bool dev_mode);

} // namespace gtasamf::mods
