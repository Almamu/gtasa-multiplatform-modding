// A mod's manifest and its checks (spec 006, data-model.md "Mod" and "Checks";
// contracts/mod-package.md). Platform-neutral and pure: it works on a mod
// folder's contents already read into memory, so the host tests drive it
// directly. The mod manager reads the files and calls check_mod().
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

enum eModKind { MOD_KIND_COMPILED, MOD_KIND_LUA, MOD_KIND_JAVA_SCRIPT };
const char *ToString(eModKind k); // "compiled", "lua", "javascript"

struct CApiVersion {
  int m_nMajor = 0, m_nMinor = 0;
};

// mod.ini's [mod] section. language/entry/api are read only for loose scripts
// in developer mode.
struct CModIni {
  std::string m_Id, m_Name, m_Author, m_Version, m_Description, m_Homepage;
  std::string m_Language, m_Entry, m_Api;
};

struct CScriptFile {
  std::string m_Path; // relative, '/'
  std::string m_Bytes;
};

// The custom sections and the facts the checks need, read from a module without
// instantiating it.
struct CModuleInfo {
  bool m_bValid = false; // magic, version and section framing are right
  std::string m_Error;   // why not, when !valid
  std::optional<std::string> m_ApiSection, m_ScriptSection;
  std::optional<std::vector<CScriptFile>>
      m_Files; // gtasamf.files, when present and well formed
  bool m_bFilesMalformed = false;
  std::vector<std::string>
      m_TargetFeatures;          // from "target_features", e.g. "+simd128"
  bool m_bHasTagSection = false; // exception handling
  bool m_bHasFunctions = false;  // a code section
  struct CImport {
    std::string m_Module, m_Name;
    char m_cKind =
        0; // 'f' function, 'm' memory, 't' table, 'g' global, 'x' tag
    std::string m_Signature; // functions: WAMR form, e.g. "(iii)i"
  };
  std::vector<CImport> m_Imports;
  std::optional<uint64_t> m_MemoryMinPages; // defined or imported memory
};

CModuleInfo ReadModule(const std::vector<uint8_t> &wasm);

// "M.m", accepting repeats of the same string (each source file including the
// guest header adds a copy).
std::optional<CApiVersion> ParseApiVersion(std::string_view raw);
bool ApiCompatible(CApiVersion mod,
                   CApiVersion core); // same major, minor ≤ core's

std::optional<CModIni> ParseIni(std::string_view text, std::string *pError);
bool ValidId(std::string_view id);            // [a-z0-9._-]{1,64}
bool ValidSettingName(std::string_view name); // [A-Za-z0-9_.]{1,64}

// What a mod folder holds, as read by the manager.
struct CModFolder {
  std::string m_FolderName;
  std::optional<std::string> m_IniText;       // mod.ini
  std::optional<std::vector<uint8_t>> m_Wasm; // mod.wasm
  uint64_t m_nWasmSize = 0; // the file's size (checked before reading)
  std::optional<std::vector<CScriptFile>>
      m_Loose; // src/, read only in developer mode
};

// The import table the interface defines: name → WAMR signature (from
// host_api_table.inc).
using ImportLookup =
    std::function<std::optional<std::string>(std::string_view name)>;

struct CManifest {
  CModIni m_Ini;
  eModKind m_Kind = MOD_KIND_COMPILED;
  CApiVersion m_Api;
  std::string m_Entry;              // script mods
  std::vector<CScriptFile> m_Files; // script mods
  std::vector<uint8_t> m_Wasm;      // compiled mods: the module to instantiate
  bool m_bLoose = false;            // developer mode: from src/
};

struct CCheckResult {
  bool m_bOk = false;
  std::string
      m_Reason; // the first failed check, for MOD_REJECTED and the Mods window
  CManifest m_Manifest;
};

inline constexpr uint64_t MAX_MODULE_BYTES = 8ull * 1024 * 1024;
inline constexpr uint64_t MAX_MEMORY_PAGES = 256; // 16 MiB

// data-model.md "Checks (in order; the first failure is the reason)". The
// duplicate-id rule needs every folder, so the manager applies it.
CCheckResult CheckMod(const CModFolder &folder, CApiVersion core,
                      const ImportLookup &imports, bool devMode);

} // namespace gtasamf::mods
