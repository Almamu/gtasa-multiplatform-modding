// The game build's SDK v1 game manifest (gta_sa.modding.txt), as the core reads
// it (specs/010-modding-manifest, contracts/modding-file-format.md). A pure
// parser: bytes in, the manifest out, or the first error with its line number.
// No OS access, no exceptions for bad input.
//
// Only the sections the core consumes are read: [manifest] (identity and
// provenance), [abi] (image base and relocation) and [symbols] (RVA, linker
// name, optional key). Every other section is skipped without validation, and
// unknown keys and record attributes are accepted and ignored, so a newer
// exporter's additions don't damage the file.
//
// Errors reuse 003's CParseError (common/symbols_file.h); the kinds map to the
// manifest's blocks as: TOO_LARGE = the size limit, NO_BUILD_LINE = a missing
// [manifest]/[abi] required key, BAD_BUILD_LINE = a malformed or duplicated
// consumed key, BAD_LINE = a malformed record or setting line, NO_SYMBOLS = no
// symbol records. Every kind is logged as reason=damaged with its detail and
// line (contracts/log-format-delta.md).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "common/sha256.h"
#include "common/symbols_file.h"

namespace gtasamf {

// One `symbol` record of [symbols] (contracts/modding-file-format.md). The
// strings are unescaped and owned by the record.
struct CModdingSymbol {
  std::string m_Name;  // the linker's name, exactly as the record writes it
  std::string m_Key;   // its stable key (the record's key= attribute), or empty
  uint64_t m_nRva = 0; // the record's rva, relative to the image base
  uint32_t m_nLine = 0; // 1-based
};

// What the file says it is for, and how its addresses move.
struct CModdingManifest {
  std::string m_Generator; // [manifest] generator, logged; empty when absent
  std::string
      m_TargetTriple; // [manifest] target_triple, logged; empty when absent
  std::string
      m_SourceRevision; // [manifest] source_revision, logged; empty when absent
  Sha256Digest m_BuildId{};  // [manifest] build_id: the exact exe's SHA-256
  uint64_t m_nImageBase = 0; // [abi] image_base: the base RVAs are relative to
  bool m_bRelocatable = false; // [abi] relocatable: the address semantics
  std::vector<CModdingSymbol> m_Symbols;
};

// The result owns its strings; `bytes` need not outlive it.
std::variant<CModdingManifest, CParseError>
ParseModdingFile(std::string_view bytes);

} // namespace gtasamf
