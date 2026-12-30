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

std::string FaultOf(const CModsFixture &f, const std::string &id) {
  std::string out;
  int n = 0;
  for (const CLine &l : f.m_Lines)
    if (l.m_Event == "MOD_FAULT" &&
        l.m_Message.rfind("id=" + id + " ", 0) == 0) {
      out = l.m_Message;
      ++n;
    }
  CHECK_MESSAGE(n <= 1, id << " has " << n << " MOD_FAULT lines");
  return out;
}

struct CRun : CModsFixture {
  CRun() {
    for (const char *pId : kAll)
      Install(pId);
    REQUIRE(Start());
    RunFrames(120);
    m_Manager.GameEnd();
  }
};

} // namespace

TEST_CASE("faults: bad modules are rejected with their reasons") {
  CRun f;
  CHECK(f.Has(
      "MOD_REJECTED",
      "id=fault-not-a-module reason=\"mod.wasm isn't a WebAssembly module"));
  CHECK(f.Has("MOD_REJECTED", "id=fault-wrong-major reason=\"targets host "
                              "interface 2.0; this gtasamf offers 1.1\""));
  CHECK(f.Has("MOD_REJECTED",
              "id=fault-bad-import reason=\"imports gtasamf.no_such_function, "
              "which the host interface doesn't define\""));
  // 007 T015: the game values' runtime-only lookup can't be imported by a
  // compiled mod
  CHECK(f.Has("MOD_REJECTED",
              "id=fault-rt-import reason=\"imports gtasamf_rt.game_value: mods "
              "may import only from gtasamf\""));
  CHECK(f.Events("MOD_LOADED").size() == 8);
}

TEST_CASE(
    "faults: each fault is one MOD_FAULT naming the mod, where and what") {
  CRun f;
  CHECK(FaultOf(f, "fault-trap").find("in=gtasamf_on_frame fault=\"") !=
        std::string::npos);
  CHECK(FaultOf(f, "fault-trap").find("unreachable") != std::string::npos);
  CHECK(FaultOf(f, "fault-loop")
            .find("in=gtasamf_on_frame fault=\"instruction limit reached "
                  "(5000000)\"") != std::string::npos);
  CHECK(FaultOf(f, "fault-bad-pointer")
            .find("in=gtasamf_log fault=\"argument outside the mod's memory "
                  "(ptr=4294967040 len=1000)\"") != std::string::npos);
  CHECK(FaultOf(f, "fault-lua-error")
            .find("in=gtasamf_on_frame fault=\"main.lua:7: attempt to index") !=
        std::string::npos);
  CHECK(FaultOf(f, "fault-js-throw")
            .find("in=gtasamf_on_frame fault=\"Error: deliberate failure") !=
        std::string::npos);
  for (const char *pId : {"fault-trap", "fault-loop", "fault-bad-pointer",
                          "fault-lua-error", "fault-js-throw"}) {
    CHECK_MESSAGE(FaultOf(f, pId).find(" action=disabled") != std::string::npos,
                  pId);
    CHECK(f.Has("MOD_DISABLED", std::string("id=") + pId + " by=fault"));
    const CModRecord *pM = f.m_Manager.Find(pId);
    REQUIRE(pM);
    CHECK(pM->m_State == MOD_STATE_FAILED);
    CHECK(pM->m_Instance == nullptr); // torn down (FR-012)
    CHECK(pM->m_nFaults == 1);
    CHECK(pM->m_aStats[static_cast<int>(EVENT_FRAME)].m_nCalls ==
          3); // nothing after the fault
  }
}

TEST_CASE("faults: what isn't a fault isn't treated as one") {
  CRun f;
  CHECK(FaultOf(f, "fault-memory-hog").empty());
  CHECK(f.Has("MOD_LOG",
              "id=fault-memory-hog memory pages=256")); // the 16 MiB cap
  CHECK(f.Has("MOD_LOG", "id=fault-memory-hog still running"));
  CHECK(FaultOf(f, "fault-bad-handle").empty());
  CHECK(
      f.Has("MOD_LOG",
            "id=fault-bad-handle texture_free(12345)=-2")); // GTASAMF_E_HANDLE
  CHECK(f.Has("MOD_LOG", "id=fault-bad-handle texture_free(0)=-2"));
  CHECK(f.Has("MOD_LOG", "id=fault-bad-handle still running"));
}

TEST_CASE("faults: the working mod keeps running through all of it") {
  CRun f;
  auto log = f.ModLog("test-lifecycle");
  CHECK(std::find(log.begin(), log.end(), "on_frame n=100 dt_ms=33") !=
        log.end());
  CHECK(log.back() == "on_game_end frames=120");
  CHECK(f.m_Manager.Find("test-lifecycle")->m_State == MOD_STATE_RUNNING);
  f.m_Manager.Stop();
  CHECK(f.Has("MOD_STATS", "id=fault-trap frames=3 "));
  CHECK(f.Has("MOD_STATS", "id=fault-trap frames=3 avg_us="));
  for (const CLine &l : f.Events("MOD_STATS"))
    if (l.m_Message.rfind("id=fault-trap ", 0) == 0)
      CHECK(l.m_Message.find("faults=1") != std::string::npos);
}

TEST_CASE(
    "faults: a faulted mod stays off until the player turns it on again") {
  CRun f;
  CHECK(f.m_Manager.Find("fault-trap")->m_State == MOD_STATE_FAILED);
  REQUIRE(f.m_Manager.SetEnabled("fault-trap", true));
  CHECK(f.m_Manager.Find("fault-trap")->m_State == MOD_STATE_RUNNING);
  f.RunFrames(3); // a new game: it faults again on its third frame, logged
                  // once per session
  CHECK(f.m_Manager.Find("fault-trap")->m_State == MOD_STATE_FAILED);
  int n = 0;
  for (const CLine &l : f.Events("MOD_FAULT"))
    n += l.m_Message.rfind("id=fault-trap ", 0) == 0;
  CHECK(n == 1);
}
