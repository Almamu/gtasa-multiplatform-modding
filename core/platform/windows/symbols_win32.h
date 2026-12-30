// Windows backend of the symbols step (specs/003-asi-symbol-loading research
// R1, R4, R6): finds the game build's symbols file next to the running exe,
// reads it within the size limit, and checks it against the running main
// module. Reads only: never writes game memory (FR-011).
#pragma once

#include <string>

#include "common/core_start.h"
#include "common/sha256.h"
#include "common/symbol_table.h"

namespace gtasamf::pc {

// <directory of the running exe>\<exe file name without its
// extension>.symbols.txt
std::wstring symbols_path_for_exe();

// The running main module: GetModuleHandleW(NULL) and its PE header's
// SizeOfImage.
ImageRange main_image_range();

// Loads `path` against `image` and the running exe's SHA-256: every outcome is
// a SymbolsLoad (missing, unreadable, too large, damaged, mismatch, loaded),
// with load_ms.
SymbolsLoad load_symbols_file_win32(const std::wstring &path, ImageRange image,
                                    const Sha256Digest &exe_sha);

// The PC DLL's symbols step: the two above for the running exe.
SymbolsLoad load_symbols_win32(const Sha256Digest &exe_sha);

#if defined(GTASAMF_TEST_SYMBOL_PROBE)
// Test only (quickstart S2, research R9): looks up three statically initialised
// game data, reads them (read only) and logs one SYMBOLS_PROBE line each.
void run_symbols_probe(const SymbolTable &table, PlatformServices &log);
#endif

} // namespace gtasamf::pc
