// T025: SHA-256 known-answer vectors (FIPS 180-2) and chunking independence.
#include "doctest.h"

#include <algorithm>
#include <string>

#include "common/sha256.h"

namespace {

std::string sha_hex(const std::string& s)
{
    gtasamf::Sha256 h;
    h.update(s.data(), s.size());
    return gtasamf::to_hex(h.finish());
}

} // namespace

TEST_CASE("FIPS 180-2 vectors")
{
    CHECK(sha_hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(sha_hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    CHECK(sha_hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") ==
          "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    CHECK(sha_hex(std::string(1000000, 'a')) ==
          "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
}

TEST_CASE("irregular chunking gives the same digest")
{
    const std::string data(1000000, 'a');
    const std::size_t sizes[] = {1, 63, 64, 65, 4096};
    gtasamf::Sha256 h;
    std::size_t pos = 0, i = 0;
    while (pos < data.size()) {
        std::size_t n = std::min(sizes[i++ % 5], data.size() - pos);
        h.update(data.data() + pos, n);
        pos += n;
    }
    std::string hex = gtasamf::to_hex(h.finish());
    CHECK(hex == "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
    CHECK(hex.size() == 64);
    CHECK(hex.find_first_not_of("0123456789abcdef") == std::string::npos);
}
