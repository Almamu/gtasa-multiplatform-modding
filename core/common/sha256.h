// Portable streaming SHA-256 (FIPS 180-4). Platform-neutral.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace gtasamf {

using Sha256Digest = std::array<std::uint8_t, 32>;

class Sha256 {
public:
    Sha256();
    void update(const void* data, std::size_t size);
    Sha256Digest finish();

private:
    void block(const std::uint8_t* p);

    std::array<std::uint32_t, 8> h_;
    std::array<std::uint8_t, 64> buf_{};
    std::size_t buf_len_ = 0;
    std::uint64_t total_ = 0;
};

// 64 lowercase hex characters.
std::string to_hex(const Sha256Digest& digest);

} // namespace gtasamf
