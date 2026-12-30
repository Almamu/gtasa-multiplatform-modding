// Portable streaming SHA-256 (FIPS 180-4). Platform-neutral.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace gtasamf {

using Sha256Digest = std::array<uint8_t, 32>;

class Sha256 {
public:
  Sha256();
  void update(const void *data, size_t size);
  Sha256Digest finish();

private:
  void block(const uint8_t *p);

  std::array<uint32_t, 8> h_;
  std::array<uint8_t, 64> buf_{};
  size_t buf_len_ = 0;
  uint64_t total_ = 0;
};

// 64 lowercase hex characters.
std::string to_hex(const Sha256Digest &digest);

} // namespace gtasamf
