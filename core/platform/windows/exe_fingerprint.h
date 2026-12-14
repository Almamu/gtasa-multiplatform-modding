// Fingerprints the running game executable (research R3): SHA-256 of the file on disk.
#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "common/build_catalog.h"

namespace gtasamf::pc {

struct Fingerprint {
    Platform platform = Platform::PcWin32X86;
    Sha256Digest sha256{};
    std::uint32_t pe_timestamp = 0; // log detail only, never used to classify
    std::uint32_t image_size = 0;   // log detail only, never used to classify
    std::uint32_t hash_ms = 0;
    std::wstring exe_path;
};

// Returns nullopt and fills error (UTF-8) on any I/O failure.
std::optional<Fingerprint> fingerprint_game_exe(std::string& error);

} // namespace gtasamf::pc
