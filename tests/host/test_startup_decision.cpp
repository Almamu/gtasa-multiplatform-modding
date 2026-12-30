// T042: build classification -> core startup outcome.
#include "doctest.h"

#include "common/build_catalog.h"
#include "common/startup_decision.h"
#include "gtasamf/boundary.h"

using namespace gtasamf;

TEST_CASE("supported build is ready") {
  CCatalogEntry e{{},
                  PLATFORM_PC_WIN32_X86,
                  "PC 1.0 US (compact)",
                  CLASSIFICATION_SUPPORTED,
                  "x"};
  CStartupDecision d = DecideStartup({CBuildMatch::MATCH_SUPPORTED, &e});
  CHECK(d.m_Outcome == CORE_OUTCOME_READY);
  CHECK(d.m_Level == LOG_LEVEL_INFO);
  CHECK(d.m_Reason == "supported build");
}

TEST_CASE("unsupported build is refused with its name") {
  CCatalogEntry e{
      {}, PLATFORM_PC_WIN32_X86, "PC 1.01 US", CLASSIFICATION_UNSUPPORTED, "x"};
  CStartupDecision d = DecideStartup({CBuildMatch::MATCH_UNSUPPORTED, &e});
  CHECK(d.m_Outcome == CORE_OUTCOME_REFUSED);
  CHECK(d.m_Level == LOG_LEVEL_WARN);
  CHECK(d.m_Reason == "build 'PC 1.01 US' is not supported");
}

TEST_CASE("unknown build is refused") {
  CStartupDecision d = DecideStartup({CBuildMatch::MATCH_UNKNOWN, nullptr});
  CHECK(d.m_Outcome == CORE_OUTCOME_REFUSED);
  CHECK(d.m_Level == LOG_LEVEL_WARN);
  CHECK(d.m_Reason == "unknown build");
}

TEST_CASE("outcomes map to the boundary start codes") {
  CHECK(ToStartCode(CORE_OUTCOME_READY) == GTASAMF_START_READY);
  CHECK(ToStartCode(CORE_OUTCOME_REFUSED) == GTASAMF_START_REFUSED);
  CHECK(ToStartCode(CORE_OUTCOME_FAILED) == GTASAMF_START_FAILED);
}
