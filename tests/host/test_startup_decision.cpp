// T042: build classification -> core startup outcome.
#include "doctest.h"

#include "common/build_catalog.h"
#include "common/startup_decision.h"
#include "gtasamf/boundary.h"

using namespace gtasamf;

TEST_CASE("supported build is ready") {
  CatalogEntry e{{},
                 Platform::PcWin32X86,
                 "PC 1.0 US (compact)",
                 Classification::Supported,
                 "x"};
  StartupDecision d = decide_startup({BuildMatch::Supported, &e});
  CHECK(d.outcome == CoreOutcome::Ready);
  CHECK(d.level == LogLevel::Info);
  CHECK(d.reason == "supported build");
}

TEST_CASE("unsupported build is refused with its name") {
  CatalogEntry e{
      {}, Platform::PcWin32X86, "PC 1.01 US", Classification::Unsupported, "x"};
  StartupDecision d = decide_startup({BuildMatch::Unsupported, &e});
  CHECK(d.outcome == CoreOutcome::Refused);
  CHECK(d.level == LogLevel::Warn);
  CHECK(d.reason == "build 'PC 1.01 US' is not supported");
}

TEST_CASE("unknown build is refused") {
  StartupDecision d = decide_startup({BuildMatch::Unknown, nullptr});
  CHECK(d.outcome == CoreOutcome::Refused);
  CHECK(d.level == LogLevel::Warn);
  CHECK(d.reason == "unknown build");
}

TEST_CASE("outcomes map to the boundary start codes") {
  CHECK(to_start_code(CoreOutcome::Ready) == GTASAMF_START_READY);
  CHECK(to_start_code(CoreOutcome::Refused) == GTASAMF_START_REFUSED);
  CHECK(to_start_code(CoreOutcome::Failed) == GTASAMF_START_FAILED);
}
