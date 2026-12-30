// Portable streaming SHA-256 (FIPS 180-4). Platform-neutral.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace gtasamf {

using Sha256Digest = std::array<uint8_t, 32>;

class CSha256 {
public:
  CSha256();
  void Update(const void *pData, size_t size);
  Sha256Digest Finish();

private:
  void Block(const uint8_t *p_);

  std::array<uint32_t, 8> m_H;
  std::array<uint8_t, 64> m_Buf{};
  size_t m_nBufLen = 0;
  uint64_t m_nTotal = 0;
};

// 64 lowercase hex characters.
std::string ToHex(const Sha256Digest &digest);

} // namespace gtasamf
