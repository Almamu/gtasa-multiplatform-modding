// T025: SHA-256 known-answer vectors (FIPS 180-2) and chunking independence.
#include "doctest.h"

#include <algorithm>
#include <string>

#include "common/sha256.h"

namespace {

std::string ShaHex(const std::string &s) {
  gtasamf::CSha256 h;
  h.Update(s.data(), s.size());
  return gtasamf::ToHex(h.Finish());
}

} // namespace

TEST_CASE("FIPS 180-2 vectors") {
  CHECK(ShaHex("") ==
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
  CHECK(ShaHex("abc") ==
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
  CHECK(ShaHex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") ==
        "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
  CHECK(ShaHex(std::string(1000000, 'a')) ==
        "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
}

TEST_CASE("irregular chunking gives the same digest") {
  const std::string data(1000000, 'a');
  const size_t sizes[] = {1, 63, 64, 65, 4096};
  gtasamf::CSha256 h;
  size_t pos = 0, i = 0;
  while (pos < data.size()) {
    size_t n = std::min(sizes[i++ % 5], data.size() - pos);
    h.Update(data.data() + pos, n);
    pos += n;
  }
  std::string hex = gtasamf::ToHex(h.Finish());
  CHECK(hex ==
        "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
  CHECK(hex.size() == 64);
  CHECK(hex.find_first_not_of("0123456789abcdef") == std::string::npos);
}
