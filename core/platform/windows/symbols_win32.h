// Windows backend of the symbols step (specs/003-asi-symbol-loading research
// R1, R4, R6, and 010-modding-manifest): finds the game build's symbols
// sources next to the running exe, reads them within the size limit, and
// checks them against the running main module. Reads only: never writes game
// memory (FR-011). Since spec 010 the SDK v1 game manifest
// (`<exe>.modding.txt`) is preferred over the legacy symbols file
// (`<exe>.symbols.txt`) under 010's soft fallback (FR-005).
#pragma once

#include <string>

#include "common/core_start.h"
#include "common/sha256.h"
#include "common/symbol_table.h"

namespace gtasamf::pc {

// <directory of the running exe>\<exe file name without its
// extension>.symbols.txt
std::wstring SymbolsPathForExe();

// <directory of the running exe>\<exe file name without its
// extension>.modding.txt (spec 010 FR-002)
std::wstring ModdingPathForExe();

// The running main module: GetModuleHandleW(NULL) and its PE header's
// SizeOfImage.
CImageRange MainImageRange();

// Loads the legacy symbols file at `path` against `image` and the running
// exe's SHA-256: every outcome is a SymbolsLoad (missing, unreadable, too
// large, damaged, mismatch, loaded), with load_ms.
CSymbolsLoad LoadSymbolsFileWin32(const std::wstring &path, CImageRange image,
                                  const Sha256Digest &exeSha);

// Loads the SDK v1 game manifest at `path` the same way (spec 010):
// ParseModdingFile + the table's manifest build.
CSymbolsLoad LoadModdingFileWin32(const std::wstring &path, CImageRange image,
                                  const Sha256Digest &exeSha);

// The PC DLL's symbols step: the manifest first; when it doesn't load cleanly,
// the legacy file; the choice between two failed loads is
// common/symbols_sources.h's SelectSymbolsLoad (spec 010 FR-005).
CSymbolsLoad LoadSymbolsWin32(const Sha256Digest &exeSha);

#if defined(GTASAMF_TEST_SYMBOL_PROBE)
// Test only (quickstart S2, research R9): looks up three statically initialised
// game data, reads them (read only) and logs one SYMBOLS_PROBE line each.
void RunSymbolsProbe(const CSymbolTable &table, CPlatformServices &log);
#endif

} // namespace gtasamf::pc
