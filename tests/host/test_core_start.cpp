// T011, T054: the shared start/stop sequence (core/common/core_start) over a fake backend.
#include "doctest.h"

#include <stdexcept>
#include <string>
#include <vector>

#include "common/core_start.h"
#include "gtasamf/boundary.h"

using namespace gtasamf;

namespace {

struct FakeServices : PlatformServices {
    std::vector<std::string> lines; // "EVENT: message"
    int opened = 0, closed = 0, identified = 0;
    bool throw_in_identify = false;
    Identification result{{CoreOutcome::Ready, LogLevel::Info, "supported build"},
                          "source=fake class=supported"};

    void open_log(const gtasamf_loader_info&) override { ++opened; }
    void write(LogLevel, std::string_view ev, std::string_view msg) override
    {
        lines.push_back(std::string(ev) + ": " + std::string(msg));
    }
    void close_log() override { ++closed; }
    Identification identify(const gtasamf_loader_info&) override
    {
        ++identified;
        if (throw_in_identify) throw std::runtime_error("boom");
        return result;
    }
};

gtasamf_loader_info make_info(gtasamf_u32 entrypoint = GTASAMF_ENTRYPOINT_ASI,
                              const gtasamf_host_identity* host = nullptr)
{
    gtasamf_loader_info info{};
    info.struct_size = sizeof(info);
    info.abi_major = 1;
    info.abi_minor = 1;
    info.loader_version = "9.9.9";
    info.entrypoint = entrypoint;
    info.host = host;
    return info;
}

bool starts_with(const std::string& s, const char* p) { return s.rfind(p, 0) == 0; }

} // namespace

TEST_CASE("ready sequence")
{
    FakeServices f;
    CoreSession s(f);
    auto info = make_info();
    CHECK(s.start_guarded(&info) == GTASAMF_START_READY);
    REQUIRE(f.lines.size() == 3);
    CHECK(starts_with(f.lines[0], "CORE_START: core="));
    CHECK(f.lines[0].find(" loader=9.9.9") != std::string::npos);
    CHECK(f.lines[1] == "BUILD_DETECTED: source=fake class=supported");
    CHECK(f.lines[2] == "STARTUP_OUTCOME: ready");
}

TEST_CASE("refused sequence")
{
    FakeServices f;
    f.result = {{CoreOutcome::Refused, LogLevel::Warn, "unknown build"}, "class=unknown"};
    CoreSession s(f);
    auto info = make_info();
    CHECK(s.start_guarded(&info) == GTASAMF_START_REFUSED);
    CHECK(f.lines.back() == "STARTUP_OUTCOME: refused reason=\"unknown build\"");
}

TEST_CASE("a repeat start returns the first result and logs nothing")
{
    FakeServices f;
    CoreSession s(f);
    auto info = make_info();
    s.start_guarded(&info);
    auto n = f.lines.size();
    CHECK(s.start_guarded(&info) == GTASAMF_START_READY);
    CHECK(f.lines.size() == n);
    CHECK(f.identified == 1);
}

TEST_CASE("stop logs SHUTDOWN once, and never without a start")
{
    FakeServices f;
    CoreSession never(f);
    never.stop_guarded();
    CHECK(f.lines.empty());

    CoreSession s(f);
    auto info = make_info();
    s.start_guarded(&info);
    s.stop_guarded();
    s.stop_guarded();
    CHECK(f.lines.back() == "SHUTDOWN: state=ready");
    int shutdowns = 0;
    for (auto& l : f.lines) shutdowns += starts_with(l, "SHUTDOWN:");
    CHECK(shutdowns == 1);
    CHECK(f.closed == 1);
}

TEST_CASE("an exception while identifying is contained as failed")
{
    FakeServices f;
    f.throw_in_identify = true;
    CoreSession s(f);
    auto info = make_info();
    CHECK(s.start_guarded(&info) == GTASAMF_START_FAILED);
    CHECK(f.lines.back() == "STARTUP_OUTCOME: failed reason=\"internal fault (exception: boom)\"");
}

TEST_CASE("bad info is failed without logging")
{
    FakeServices f;
    CoreSession s(f);
    CHECK(s.start_guarded(nullptr) == GTASAMF_START_FAILED);
    gtasamf_loader_info tiny{};
    tiny.struct_size = 4;
    CHECK(s.start_guarded(&tiny) == GTASAMF_START_FAILED);
    CHECK(f.lines.empty());
}

// T054 (FR-009): the start sequence never decides how to identify the game from the info it is
// given: a claim to be embedded reaches the backend's own identification step unchanged (the DLL's
// backend fingerprints; only the embedded build's backend reads `host`).
TEST_CASE("an embedded claim does not change identification")
{
    FakeServices f;
    CoreSession s(f);
    gtasamf_host_identity id{sizeof(id), "sa_modern", "v1", "abc", "linux-x86_64"};
    auto info = make_info(GTASAMF_ENTRYPOINT_EMBEDDED, &id);
    CHECK(s.start_guarded(&info) == GTASAMF_START_READY);
    CHECK(f.identified == 1);
    CHECK(f.lines[1] == "BUILD_DETECTED: source=fake class=supported");
}
