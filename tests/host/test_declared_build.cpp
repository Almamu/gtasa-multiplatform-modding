// T018: classification of an embedding host's declared identity
// (data-model.md).
#include "doctest.h"

#include <array>
#include <string>
#include <string_view>

#include "common/declared_build.h"
#include "common/target.h"

using namespace gtasamf;

namespace {
CDeclaredIdentity Good() {
  return {"sa_modern", "v1.4.0", "458ff002d", "linux-x86_64"};
}
CDeclaredMatch Run(const CDeclaredIdentity *pId) {
  return ClassifyDeclared(pId, "linux-x86_64", KnownProducts());
}
} // namespace

TEST_CASE("a complete sa_modern identity for this target is supported") {
  auto id = Good();
  auto m = Run(&id);
  CHECK(m.m_bSupported);
  CHECK(m.m_Reason.empty());
}

TEST_CASE("each rule refuses with its reason") {
  CHECK(Run(nullptr).m_Reason == "no identity from an embedding host");

  auto id = Good();
  id.m_Product = "";
  CHECK(Run(&id).m_Reason == "unknown product ''");
  id.m_Product = "other";
  CHECK(Run(&id).m_Reason == "unknown product 'other'");

  id = Good();
  id.m_Version = "";
  CHECK(Run(&id).m_Reason == "incomplete identity: missing version");

  id = Good();
  id.m_Revision = "";
  CHECK(Run(&id).m_Reason == "incomplete identity: missing revision");

  id = Good();
  id.m_Target = "linux-i386";
  auto m = Run(&id);
  CHECK_FALSE(m.m_bSupported);
  CHECK(m.m_Reason ==
        "target mismatch: declared linux-i386, core built for linux-x86_64");
}

TEST_CASE("the first failing rule wins") {
  CDeclaredIdentity id{"other", "", "", "macos-arm64"};
  CHECK(Run(&id).m_Reason == "unknown product 'other'");
  id.m_Product = "sa_modern";
  CHECK(Run(&id).m_Reason == "incomplete identity: missing version");
}

TEST_CASE("decisions") {
  CHECK(DecideStartup(CDeclaredMatch{true, {}}).m_Outcome ==
        CORE_OUTCOME_READY);
  auto d = DecideStartup(CDeclaredMatch{false, "unknown product 'x'"});
  CHECK(d.m_Outcome == CORE_OUTCOME_REFUSED);
  CHECK(d.m_Level == LOG_LEVEL_WARN);
  CHECK(d.m_Reason == "unknown product 'x'");
}

TEST_CASE("identify_declared reads ABI 1.1 info") {
  gtasamf_host_identity host{sizeof(host), "sa_modern", "v1", "abc",
                             CoreTarget()};
  gtasamf_loader_info info{};
  info.struct_size = sizeof(info);
  info.entrypoint = GTASAMF_ENTRYPOINT_EMBEDDED;
  info.host = &host;
  auto id = IdentifyDeclared(info);
  CHECK(id.m_Decision.m_Outcome == CORE_OUTCOME_READY);
  CHECK(id.m_Detected ==
        std::string("source=declared product=sa_modern version=v1 revision=abc "
                    "target=") +
            CoreTarget() + " class=supported");

  info.entrypoint = GTASAMF_ENTRYPOINT_ASI;
  CHECK(IdentifyDeclared(info).m_Decision.m_Reason ==
        "no identity from an embedding host");

  info.struct_size = GTASAMF_LOADER_INFO_V1_0_SIZE;
  CHECK(IdentifyDeclared(info).m_Decision.m_Outcome == CORE_OUTCOME_FAILED);
}
