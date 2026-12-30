// 007 T025 (SC-003): a script mod pays only for the game values it reads. The
// four mods/test-game-values mods: a Lua and a JavaScript mod that read
// nothing, and the same reading one model ID of 14,832. A table of every model
// in the runtime would be ~300 KB in each instance.
#include "doctest.h"

#include <chrono>
#include <string>

#include "common/mods/game_values.h"
#include "mods_fixture.h"

using namespace mods_test;

namespace {

// MOD_LOADED's memory_kib for the mod (its instance's linear memory after
// on_loaded), or -1.
long memory_kib(const ModsFixture &f, const std::string &id) {
  for (const Line &l : f.events("MOD_LOADED")) {
    if (l.message.rfind("id=" + id + " ", 0) != 0)
      continue;
    auto at = l.message.find("memory_kib=");
    if (at != std::string::npos)
      return std::stol(l.message.substr(at + 11));
  }
  return -1;
}

// The integer after `key=` in the mod's first GV log line, or -1.
long gv_field(const ModsFixture &f, const std::string &id,
              const std::string &key) {
  for (const std::string &t : f.mod_log(id)) {
    if (t.rfind("GV ", 0) != 0)
      continue;
    auto at = t.find(key + "=");
    if (at != std::string::npos)
      return std::stol(t.substr(at + key.size() + 1));
  }
  return -1;
}

} // namespace

TEST_CASE("game values: a script's memory grows only with the names it reads") {
  ModsFixture f;
  for (const char *id : {"test-gv-lua-none", "test-gv-lua-one",
                         "test-gv-js-none", "test-gv-js-one"})
    f.install(id);
  REQUIRE(f.start());
  // the reads worked
  CHECK(gv_field(f, "test-gv-lua-one", "value") == 411);
  CHECK(gv_field(f, "test-gv-js-one", "value") == 411);
  // Lua's own heap: the one read adds its set's table and one entry, well under
  // 4 KB
  const long grew = gv_field(f, "test-gv-lua-one", "grew_bytes");
  MESSAGE("Lua heap after reading models.infernus grew by " << grew
                                                            << " bytes");
  CHECK(grew >= 0);
  CHECK(grew < 4096);
  // the instances' linear memory: the same with and without the read (to the 64
  // KiB page)
  for (const char *lang : {"lua", "js"}) {
    const long none = memory_kib(f, std::string("test-gv-") + lang + "-none");
    const long one = memory_kib(f, std::string("test-gv-") + lang + "-one");
    MESSAGE(std::string(lang)
            << ": memory_kib none=" << none << " one=" << one);
    REQUIRE(none > 0);
    CHECK(one == none);
  }
}

TEST_CASE("game values: a lookup is fast (SC-003: a first read under 1 ms)") {
  using clock = std::chrono::steady_clock;
  const std::uint32_t n = gtasamf::game_values::count("models");
  REQUIRE(n == 14832);
  std::int64_t sum = 0;
  const auto t0 = clock::now();
  for (std::uint32_t i = 0; i < n; ++i) {
    auto e = gtasamf::game_values::entry_at("models", i);
    sum += *gtasamf::game_values::find("models", e->name);
  }
  const double us =
      std::chrono::duration<double, std::micro>(clock::now() - t0).count() / n;
  MESSAGE("models: " << us << " us a lookup (entry_at + find), over all " << n);
  CHECK(sum != 0);
  CHECK(us < 100.0); // the host's lookup; the 1 ms is the whole first read from
                     // a script, on the laptop
}
