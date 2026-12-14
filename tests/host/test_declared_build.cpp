// T018: classification of an embedding host's declared identity (data-model.md).
#include "doctest.h"

#include <array>
#include <string>
#include <string_view>

#include "common/declared_build.h"
#include "common/target.h"

using namespace gtasamf;

namespace {
DeclaredIdentity good() { return {"sa_modern", "v1.4.0", "458ff002d", "linux-x86_64"}; }
DeclaredMatch run(const DeclaredIdentity* id)
{
    return classify_declared(id, "linux-x86_64", known_products());
}
} // namespace

TEST_CASE("a complete sa_modern identity for this target is supported")
{
    auto id = good();
    auto m = run(&id);
    CHECK(m.supported);
    CHECK(m.reason.empty());
}

TEST_CASE("each rule refuses with its reason")
{
    CHECK(run(nullptr).reason == "no identity from an embedding host");

    auto id = good();
    id.product = "";
    CHECK(run(&id).reason == "unknown product ''");
    id.product = "other";
    CHECK(run(&id).reason == "unknown product 'other'");

    id = good();
    id.version = "";
    CHECK(run(&id).reason == "incomplete identity: missing version");

    id = good();
    id.revision = "";
    CHECK(run(&id).reason == "incomplete identity: missing revision");

    id = good();
    id.target = "linux-i386";
    auto m = run(&id);
    CHECK_FALSE(m.supported);
    CHECK(m.reason == "target mismatch: declared linux-i386, core built for linux-x86_64");
}

TEST_CASE("the first failing rule wins")
{
    DeclaredIdentity id{"other", "", "", "macos-arm64"};
    CHECK(run(&id).reason == "unknown product 'other'");
    id.product = "sa_modern";
    CHECK(run(&id).reason == "incomplete identity: missing version");
}

TEST_CASE("decisions")
{
    CHECK(decide_startup(DeclaredMatch{true, {}}).outcome == CoreOutcome::Ready);
    auto d = decide_startup(DeclaredMatch{false, "unknown product 'x'"});
    CHECK(d.outcome == CoreOutcome::Refused);
    CHECK(d.level == LogLevel::Warn);
    CHECK(d.reason == "unknown product 'x'");
}

TEST_CASE("identify_declared reads ABI 1.1 info")
{
    gtasamf_host_identity host{sizeof(host), "sa_modern", "v1", "abc", core_target()};
    gtasamf_loader_info info{};
    info.struct_size = sizeof(info);
    info.entrypoint = GTASAMF_ENTRYPOINT_EMBEDDED;
    info.host = &host;
    auto id = identify_declared(info);
    CHECK(id.decision.outcome == CoreOutcome::Ready);
    CHECK(id.detected == std::string("source=declared product=sa_modern version=v1 revision=abc "
                                     "target=") + core_target() + " class=supported");

    info.entrypoint = GTASAMF_ENTRYPOINT_ASI;
    CHECK(identify_declared(info).decision.reason == "no identity from an embedding host");

    info.struct_size = GTASAMF_LOADER_INFO_V1_0_SIZE;
    CHECK(identify_declared(info).decision.outcome == CoreOutcome::Failed);
}
