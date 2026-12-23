// T011, T054: the shared start/stop sequence (core/common/core_start) over a fake backend.
#include "doctest.h"

#include <cstdio>
#include <stdexcept>
#include <string>
#include <variant>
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

// ---- 003 T007, T019: the symbols step (specs/003-asi-symbol-loading research R7) ------------

namespace {

const char* kShaHex = "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";

struct SymbolsServices : FakeServices {
    std::string text; // a symbols file to load, or empty to return `scripted`
    SymbolsLoad scripted;
    bool applicable = true;
    bool throw_in_symbols = false;
    int symbol_calls = 0, after_calls = 0;

    SymbolsLoad load_symbols(const Identification&) override
    {
        ++symbol_calls;
        if (throw_in_symbols) throw std::runtime_error("symbols boom");
        if (!applicable) return {};
        if (text.empty()) return std::move(scripted);
        SymbolsLoad l;
        l.applicable = true;
        l.path = "C:\\Games\\gta_sa.symbols.txt";
        l.load_ms = 7;
        auto parsed = parse_symbols_file(text);
        REQUIRE(std::holds_alternative<SymbolsFile>(parsed));
        Sha256Digest sha{};
        for (int i = 0; i < 32; ++i) {
            unsigned v = 0;
            std::sscanf(kShaHex + 2 * i, "%2x", &v);
            sha[i] = static_cast<std::uint8_t>(v);
        }
        l.table = SymbolTable::build(std::get<SymbolsFile>(parsed), {0x400000, 0x100000}, sha);
        return l;
    }
    void after_symbols(const SymbolTable&) override { ++after_calls; }
};

std::string symbols_text(const char* extra = "")
{
    return std::string("# gta_sa.exe i386 PE, base 0x400000, fixed, sha256 ") + kShaHex + extra +
           "\n00401000 MD5Init\n00402000 Twice\n00403000 Twice\n";
}

SymbolsLoad unavailable(SymbolsReason reason, std::string detail = {}, std::uint32_t line = 0)
{
    SymbolsLoad l;
    l.applicable = true;
    l.path = "C:\\Games\\gta_sa.symbols.txt";
    l.table = SymbolTable::unavailable(reason, std::move(detail), line);
    return l;
}

} // namespace

TEST_CASE("symbols: loaded between BUILD_DETECTED and STARTUP_OUTCOME, then looked up")
{
    SymbolsServices f;
    f.text = symbols_text(", revision 2e96fa9bc6f8");
    CoreSession s(f);
    auto info = make_info();
    CHECK(s.start_guarded(&info) == GTASAMF_START_READY);
    REQUIRE(f.lines.size() == 4);
    CHECK(starts_with(f.lines[1], "BUILD_DETECTED:"));
    CHECK(f.lines[2] ==
          "SYMBOLS: state=loaded path=C:\\Games\\gta_sa.symbols.txt symbols=3 ambiguous=1 "
          "build=\"gta_sa.exe i386 PE, base 0x400000, fixed, sha256 " +
              std::string(kShaHex) + ", revision 2e96fa9bc6f8\" revision=2e96fa9bc6f8 load_ms=7");
    CHECK(f.lines[3] == "STARTUP_OUTCOME: ready");
    CHECK(f.after_calls == 1);

    CHECK(s.lookup("MD5Init").status == LookupStatus::Found);
    CHECK(s.lookup("MD5Init").address == 0x401000);
    CHECK(s.lookup("Twice").status == LookupStatus::Ambiguous);
    CHECK(s.lookup("Nope").status == LookupStatus::Missing);

    s.stop_guarded();
    CHECK(f.lines.back() == "SHUTDOWN: state=ready");
    CHECK(s.lookup("MD5Init").status == LookupStatus::Unavailable);
}

TEST_CASE("symbols: no revision field logs revision=none; an unknown field after it still parses")
{
    SymbolsServices f;
    f.text = symbols_text();
    CoreSession s(f);
    auto info = make_info();
    s.start_guarded(&info);
    CHECK(f.lines[2].find(" revision=none load_ms=7") != std::string::npos);

    SymbolsServices g;
    g.text = symbols_text(", revision abc, foo bar");
    CoreSession t(g);
    t.start_guarded(&info);
    CHECK(g.lines[2].find(" revision=abc load_ms=7") != std::string::npos);
}

TEST_CASE("symbols: every unavailable reason still ends ready, with its fields")
{
    struct Case {
        SymbolsLoad load;
        std::string expected;
    };
    SymbolsLoad unreadable = unavailable(SymbolsReason::Unreadable);
    unreadable.os_error = 32;
    Case cases[] = {
        {unavailable(SymbolsReason::Missing),
         "SYMBOLS: state=unavailable reason=missing path=C:\\Games\\gta_sa.symbols.txt"},
        {std::move(unreadable),
         "SYMBOLS: state=unavailable reason=unreadable path=C:\\Games\\gta_sa.symbols.txt error=32"},
        {unavailable(SymbolsReason::Damaged, "larger than 16 MiB"),
         "SYMBOLS: state=unavailable reason=damaged path=C:\\Games\\gta_sa.symbols.txt "
         "detail=\"larger than 16 MiB\""},
        {unavailable(SymbolsReason::Damaged, "bad symbol line", 2),
         "SYMBOLS: state=unavailable reason=damaged path=C:\\Games\\gta_sa.symbols.txt line=2 "
         "detail=\"bad symbol line\""},
    };
    for (auto& c : cases) {
        SymbolsServices f;
        f.scripted = std::move(c.load);
        CoreSession s(f);
        auto info = make_info();
        CHECK(s.start_guarded(&info) == GTASAMF_START_READY);
        REQUIRE(f.lines.size() == 4);
        CHECK(f.lines[2] == c.expected);
        CHECK(f.lines[3] == "STARTUP_OUTCOME: ready");
        CHECK(f.after_calls == 0);
        CHECK(s.lookup("MD5Init").status == LookupStatus::Unavailable);
    }
}

TEST_CASE("symbols: a mismatch logs both hashes")
{
    SymbolsServices f;
    f.text = symbols_text();
    // the fake's exe hash is kShaHex; give the file another one
    f.text[60] = f.text[60] == '0' ? '1' : '0';
    CoreSession s(f);
    auto info = make_info();
    CHECK(s.start_guarded(&info) == GTASAMF_START_READY);
    CHECK(starts_with(f.lines[2], "SYMBOLS: state=unavailable reason=mismatch path=C:\\Games\\gta_sa.symbols.txt file_sha256="));
    CHECK(f.lines[2].find(std::string(" exe_sha256=") + kShaHex) != std::string::npos);
}

TEST_CASE("symbols: refused builds and the embedded core load none")
{
    SymbolsServices f;
    f.text = symbols_text();
    f.result = {{CoreOutcome::Refused, LogLevel::Warn, "unknown build"}, "class=unknown"};
    CoreSession s(f);
    auto info = make_info();
    CHECK(s.start_guarded(&info) == GTASAMF_START_REFUSED);
    CHECK(f.symbol_calls == 0);
    for (auto& l : f.lines) CHECK_FALSE(starts_with(l, "SYMBOLS:"));
    CHECK(s.lookup("MD5Init").status == LookupStatus::Unavailable);

    SymbolsServices e;
    e.applicable = false; // the embedded backend: not applicable
    CoreSession t(e);
    CHECK(t.start_guarded(&info) == GTASAMF_START_READY);
    CHECK(e.symbol_calls == 1);
    for (auto& l : e.lines) CHECK_FALSE(starts_with(l, "SYMBOLS:"));
    CHECK(e.lines.back() == "STARTUP_OUTCOME: ready");

    // the default PlatformServices::load_symbols is "not applicable" too
    FakeServices d;
    CoreSession u(d);
    CHECK(u.start_guarded(&info) == GTASAMF_START_READY);
    CHECK(d.lines.size() == 3);
}

TEST_CASE("symbols: an exception while loading is a failed start-up (a fault, not a bad file)")
{
    SymbolsServices f;
    f.throw_in_symbols = true;
    CoreSession s(f);
    auto info = make_info();
    CHECK(s.start_guarded(&info) == GTASAMF_START_FAILED);
    CHECK(f.lines.back() ==
          "STARTUP_OUTCOME: failed reason=\"internal fault (exception: symbols boom)\"");
    CHECK(s.lookup("MD5Init").status == LookupStatus::Unavailable);
}
