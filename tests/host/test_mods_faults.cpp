// 006 T037: the fault test mods (mods/test-faults/) next to a working one:
// rejections, faults contained and attributed (one MOD_FAULT each), cleanup
// (FR-012), and the working mod untouched.
#include "doctest.h"

#include "mods_fixture.h"

using namespace mods_test;

namespace {

const char *kAll[] = {
    "fault-not-a-module", "fault-wrong-major", "fault-bad-import",
    "fault-rt-import",    "fault-trap",        "fault-loop",
    "fault-memory-hog",   "fault-bad-pointer", "fault-bad-handle",
    "fault-lua-error",    "fault-js-throw",    "test-lifecycle"};

std::string fault_of(const ModsFixture &f, const std::string &id) {
  std::string out;
  int n = 0;
  for (const Line &l : f.lines)
    if (l.event == "MOD_FAULT" && l.message.rfind("id=" + id + " ", 0) == 0) {
      out = l.message;
      ++n;
    }
  CHECK_MESSAGE(n <= 1, id << " has " << n << " MOD_FAULT lines");
  return out;
}

struct Run : ModsFixture {
  Run() {
    for (const char *id : kAll)
      install(id);
    REQUIRE(start());
    run_frames(120);
    manager.game_end();
  }
};

} // namespace

TEST_CASE("faults: bad modules are rejected with their reasons") {
  Run f;
  CHECK(f.has(
      "MOD_REJECTED",
      "id=fault-not-a-module reason=\"mod.wasm isn't a WebAssembly module"));
  CHECK(f.has("MOD_REJECTED", "id=fault-wrong-major reason=\"targets host "
                              "interface 2.0; this gtasamf offers 1.1\""));
  CHECK(f.has("MOD_REJECTED",
              "id=fault-bad-import reason=\"imports gtasamf.no_such_function, "
              "which the host interface doesn't define\""));
  // 007 T015: the game values' runtime-only lookup can't be imported by a
  // compiled mod
  CHECK(f.has("MOD_REJECTED",
              "id=fault-rt-import reason=\"imports gtasamf_rt.game_value: mods "
              "may import only from gtasamf\""));
  CHECK(f.events("MOD_LOADED").size() == 8);
}

TEST_CASE(
    "faults: each fault is one MOD_FAULT naming the mod, where and what") {
  Run f;
  CHECK(fault_of(f, "fault-trap").find("in=gtasamf_on_frame fault=\"") !=
        std::string::npos);
  CHECK(fault_of(f, "fault-trap").find("unreachable") != std::string::npos);
  CHECK(fault_of(f, "fault-loop")
            .find("in=gtasamf_on_frame fault=\"instruction limit reached "
                  "(5000000)\"") != std::string::npos);
  CHECK(fault_of(f, "fault-bad-pointer")
            .find("in=gtasamf_log fault=\"argument outside the mod's memory "
                  "(ptr=4294967040 len=1000)\"") != std::string::npos);
  CHECK(fault_of(f, "fault-lua-error")
            .find("in=gtasamf_on_frame fault=\"main.lua:7: attempt to index") !=
        std::string::npos);
  CHECK(fault_of(f, "fault-js-throw")
            .find("in=gtasamf_on_frame fault=\"Error: deliberate failure") !=
        std::string::npos);
  for (const char *id : {"fault-trap", "fault-loop", "fault-bad-pointer",
                         "fault-lua-error", "fault-js-throw"}) {
    CHECK_MESSAGE(fault_of(f, id).find(" action=disabled") != std::string::npos,
                  id);
    CHECK(f.has("MOD_DISABLED", std::string("id=") + id + " by=fault"));
    const ModRecord *m = f.manager.find(id);
    REQUIRE(m);
    CHECK(m->state == ModState::Failed);
    CHECK(m->instance == nullptr); // torn down (FR-012)
    CHECK(m->faults == 1);
    CHECK(m->stats[static_cast<int>(Event::Frame)].calls ==
          3); // nothing after the fault
  }
}

TEST_CASE("faults: what isn't a fault isn't treated as one") {
  Run f;
  CHECK(fault_of(f, "fault-memory-hog").empty());
  CHECK(f.has("MOD_LOG",
              "id=fault-memory-hog memory pages=256")); // the 16 MiB cap
  CHECK(f.has("MOD_LOG", "id=fault-memory-hog still running"));
  CHECK(fault_of(f, "fault-bad-handle").empty());
  CHECK(
      f.has("MOD_LOG",
            "id=fault-bad-handle texture_free(12345)=-2")); // GTASAMF_E_HANDLE
  CHECK(f.has("MOD_LOG", "id=fault-bad-handle texture_free(0)=-2"));
  CHECK(f.has("MOD_LOG", "id=fault-bad-handle still running"));
}

TEST_CASE("faults: the working mod keeps running through all of it") {
  Run f;
  auto log = f.mod_log("test-lifecycle");
  CHECK(std::find(log.begin(), log.end(), "on_frame n=100 dt_ms=33") !=
        log.end());
  CHECK(log.back() == "on_game_end frames=120");
  CHECK(f.manager.find("test-lifecycle")->state == ModState::Running);
  f.manager.stop();
  CHECK(f.has("MOD_STATS", "id=fault-trap frames=3 "));
  CHECK(f.has("MOD_STATS", "id=fault-trap frames=3 avg_us="));
  for (const Line &l : f.events("MOD_STATS"))
    if (l.message.rfind("id=fault-trap ", 0) == 0)
      CHECK(l.message.find("faults=1") != std::string::npos);
}

TEST_CASE(
    "faults: a faulted mod stays off until the player turns it on again") {
  Run f;
  CHECK(f.manager.find("fault-trap")->state == ModState::Failed);
  REQUIRE(f.manager.set_enabled("fault-trap", true));
  CHECK(f.manager.find("fault-trap")->state == ModState::Running);
  f.run_frames(3); // a new game: it faults again on its third frame, logged
                   // once per session
  CHECK(f.manager.find("fault-trap")->state == ModState::Failed);
  int n = 0;
  for (const Line &l : f.events("MOD_FAULT"))
    n += l.message.rfind("id=fault-trap ", 0) == 0;
  CHECK(n == 1);
}
