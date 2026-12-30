// Fingerprints the running game executable (research R3): SHA-256 of the file
// on disk.
#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "common/build_catalog.h"

namespace gtasamf::pc {

struct CFingerprint {
  ePlatform m_Platform = PLATFORM_PC_WIN32_X86;
  Sha256Digest m_Sha256{};
  uint32_t m_nPeTimestamp = 0; // log detail only, never used to classify
  uint32_t m_nImageSize = 0;   // log detail only, never used to classify
  uint32_t m_nHashMs = 0;
  std::wstring m_ExePath;
};

// Returns nullopt and fills error (UTF-8) on any I/O failure.
std::optional<CFingerprint> FingerprintGameExe(std::string &error);

} // namespace gtasamf::pc
