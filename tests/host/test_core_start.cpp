// T011, T054: the shared start/stop sequence (core/common/core_start) over a
// fake backend.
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

struct CFakeServices : CPlatformServices {
  std::vector<std::string> m_Lines; // "EVENT: message"
  int m_nOpened = 0, m_nClosed = 0, m_nIdentified = 0;
  bool m_bThrowInIdentify = false;
  CIdentification m_Result{
      {CORE_OUTCOME_READY, LOG_LEVEL_INFO, "supported build"},
      "source=fake class=supported"};

  void OpenLog(const gtasamf_loader_info &) override { ++m_nOpened; }
  void Write(eLogLevel, std::string_view ev, std::string_view msg) override {
    m_Lines.push_back(std::string(ev) + ": " + std::string(msg));
  }
  void CloseLog() override { ++m_nClosed; }
  CIdentification Identify(const gtasamf_loader_info &) override {
    ++m_nIdentified;
    if (m_bThrowInIdentify)
      throw std::runtime_error("boom");
    return m_Result;
  }
};

gtasamf_loader_info MakeInfo(gtasamf_u32 entrypoint = GTASAMF_ENTRYPOINT_ASI,
                             const gtasamf_host_identity *pHost = nullptr) {
  gtasamf_loader_info info{};
  info.struct_size = sizeof(info);
  info.abi_major = 1;
  info.abi_minor = 1;
  info.loader_version = "9.9.9";
  info.entrypoint = entrypoint;
  info.host = pHost;
  return info;
}

bool StartsWith(const std::string &s, const char *p_) {
  return s.rfind(p_, 0) == 0;
}

} // namespace

TEST_CASE("ready sequence") {
  CFakeServices f;
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
  REQUIRE(f.m_Lines.size() == 3);
  CHECK(StartsWith(f.m_Lines[0], "CORE_START: core="));
  CHECK(f.m_Lines[0].find(" loader=9.9.9") != std::string::npos);
  CHECK(f.m_Lines[1] == "BUILD_DETECTED: source=fake class=supported");
  CHECK(f.m_Lines[2] == "STARTUP_OUTCOME: ready");
}

TEST_CASE("refused sequence") {
  CFakeServices f;
  f.m_Result = {{CORE_OUTCOME_REFUSED, LOG_LEVEL_WARN, "unknown build"},
                "class=unknown"};
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_REFUSED);
  CHECK(f.m_Lines.back() ==
        "STARTUP_OUTCOME: refused reason=\"unknown build\"");
}

TEST_CASE("a repeat start returns the first result and logs nothing") {
  CFakeServices f;
  CCoreSession s(f);
  auto info = MakeInfo();
  s.StartGuarded(&info);
  auto n = f.m_Lines.size();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
  CHECK(f.m_Lines.size() == n);
  CHECK(f.m_nIdentified == 1);
}

TEST_CASE("stop logs SHUTDOWN once, and never without a start") {
  CFakeServices f;
  CCoreSession never(f);
  never.StopGuarded();
  CHECK(f.m_Lines.empty());

  CCoreSession s(f);
  auto info = MakeInfo();
  s.StartGuarded(&info);
  s.StopGuarded();
  s.StopGuarded();
  CHECK(f.m_Lines.back() == "SHUTDOWN: state=ready");
  int shutdowns = 0;
  for (auto &l : f.m_Lines)
    shutdowns += StartsWith(l, "SHUTDOWN:");
  CHECK(shutdowns == 1);
  CHECK(f.m_nClosed == 1);
}

TEST_CASE("an exception while identifying is contained as failed") {
  CFakeServices f;
  f.m_bThrowInIdentify = true;
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_FAILED);
  CHECK(f.m_Lines.back() ==
        "STARTUP_OUTCOME: failed reason=\"internal fault (exception: boom)\"");
}

TEST_CASE("bad info is failed without logging") {
  CFakeServices f;
  CCoreSession s(f);
  CHECK(s.StartGuarded(nullptr) == GTASAMF_START_FAILED);
  gtasamf_loader_info tiny{};
  tiny.struct_size = 4;
  CHECK(s.StartGuarded(&tiny) == GTASAMF_START_FAILED);
  CHECK(f.m_Lines.empty());
}

// T054 (FR-009): the start sequence never decides how to identify the game from
// the info it is given: a claim to be embedded reaches the backend's own
// identification step unchanged (the DLL's backend fingerprints; only the
// embedded build's backend reads `host`).
TEST_CASE("an embedded claim does not change identification") {
  CFakeServices f;
  CCoreSession s(f);
  gtasamf_host_identity id{sizeof(id), "sa_modern", "v1", "abc",
                           "linux-x86_64"};
  auto info = MakeInfo(GTASAMF_ENTRYPOINT_EMBEDDED, &id);
  CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
  CHECK(f.m_nIdentified == 1);
  CHECK(f.m_Lines[1] == "BUILD_DETECTED: source=fake class=supported");
}

// ---- 003 T007, T019: the symbols step (specs/003-asi-symbol-loading research
// R7) ------------

namespace {

const char *kShaHex =
    "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419";

struct CSymbolsServices : CFakeServices {
  std::string m_Text; // a symbols file to load, or empty to return `scripted`
  CSymbolsLoad m_Scripted;
  bool m_bApplicable = true;
  bool m_bThrowInSymbols = false;
  int m_nSymbolCalls = 0, m_nAfterCalls = 0;

  CSymbolsLoad LoadSymbols(const CIdentification &) override {
    ++m_nSymbolCalls;
    if (m_bThrowInSymbols)
      throw std::runtime_error("symbols boom");
    if (!m_bApplicable)
      return {};
    if (m_Text.empty())
      return std::move(m_Scripted);
    CSymbolsLoad l;
    l.m_bApplicable = true;
    l.m_Path = "C:\\Games\\gta_sa.symbols.txt";
    l.m_nLoadMs = 7;
    auto parsed = ParseSymbolsFile(m_Text);
    REQUIRE(std::holds_alternative<CSymbolsFile>(parsed));
    Sha256Digest sha{};
    for (int i = 0; i < 32; ++i) {
      unsigned v = 0;
      std::sscanf(kShaHex + 2 * i, "%2x", &v);
      sha[i] = static_cast<uint8_t>(v);
    }
    l.m_Table = CSymbolTable::Build(std::get<CSymbolsFile>(parsed),
                                    {0x400000, 0x100000}, sha);
    return l;
  }
  void AfterSymbols(const CSymbolTable &) override { ++m_nAfterCalls; }
};

std::string SymbolsText(const char *pExtra = "") {
  return std::string("# gta_sa.exe i386 PE, base 0x400000, fixed, sha256 ") +
         kShaHex + pExtra +
         "\n00401000 MD5Init\n00402000 Twice\n00403000 Twice\n";
}

CSymbolsLoad Unavailable(eSymbolsReason reason, std::string detail = {},
                         uint32_t line = 0) {
  CSymbolsLoad l;
  l.m_bApplicable = true;
  l.m_Path = "C:\\Games\\gta_sa.symbols.txt";
  l.m_Table = CSymbolTable::Unavailable(reason, std::move(detail), line);
  return l;
}

} // namespace

TEST_CASE("symbols: loaded between BUILD_DETECTED and STARTUP_OUTCOME, then "
          "looked up") {
  CSymbolsServices f;
  f.m_Text = SymbolsText(", revision 2e96fa9bc6f8");
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
  REQUIRE(f.m_Lines.size() == 4);
  CHECK(StartsWith(f.m_Lines[1], "BUILD_DETECTED:"));
  CHECK(f.m_Lines[2] ==
        "SYMBOLS: state=loaded path=C:\\Games\\gta_sa.symbols.txt symbols=3 "
        "ambiguous=1 "
        "build=\"gta_sa.exe i386 PE, base 0x400000, fixed, sha256 " +
            std::string(kShaHex) +
            ", revision 2e96fa9bc6f8\" revision=2e96fa9bc6f8 load_ms=7");
  CHECK(f.m_Lines[3] == "STARTUP_OUTCOME: ready");
  CHECK(f.m_nAfterCalls == 1);

  CHECK(s.Lookup("MD5Init").m_Status == LOOKUP_FOUND);
  CHECK(s.Lookup("MD5Init").m_nAddress == 0x401000);
  CHECK(s.Lookup("Twice").m_Status == LOOKUP_AMBIGUOUS);
  CHECK(s.Lookup("Nope").m_Status == LOOKUP_MISSING);

  s.StopGuarded();
  CHECK(f.m_Lines.back() == "SHUTDOWN: state=ready");
  CHECK(s.Lookup("MD5Init").m_Status == LOOKUP_UNAVAILABLE);
}

TEST_CASE("symbols: no revision field logs revision=none; an unknown field "
          "after it still parses") {
  CSymbolsServices f;
  f.m_Text = SymbolsText();
  CCoreSession s(f);
  auto info = MakeInfo();
  s.StartGuarded(&info);
  CHECK(f.m_Lines[2].find(" revision=none load_ms=7") != std::string::npos);

  CSymbolsServices g;
  g.m_Text = SymbolsText(", revision abc, foo bar");
  CCoreSession t(g);
  t.StartGuarded(&info);
  CHECK(g.m_Lines[2].find(" revision=abc load_ms=7") != std::string::npos);
}

TEST_CASE(
    "symbols: every unavailable reason still ends ready, with its fields") {
  struct CCase {
    CSymbolsLoad m_Load;
    std::string m_Expected;
  };
  CSymbolsLoad unreadable = Unavailable(SYMBOLS_UNREADABLE);
  unreadable.m_nOsError = 32;
  CCase cases[] = {
      {Unavailable(SYMBOLS_MISSING),
       "SYMBOLS: state=unavailable reason=missing "
       "path=C:\\Games\\gta_sa.symbols.txt"},
      {std::move(unreadable), "SYMBOLS: state=unavailable reason=unreadable "
                              "path=C:\\Games\\gta_sa.symbols.txt error=32"},
      {Unavailable(SYMBOLS_DAMAGED, "larger than 16 MiB"),
       "SYMBOLS: state=unavailable reason=damaged "
       "path=C:\\Games\\gta_sa.symbols.txt "
       "detail=\"larger than 16 MiB\""},
      {Unavailable(SYMBOLS_DAMAGED, "bad symbol line", 2),
       "SYMBOLS: state=unavailable reason=damaged "
       "path=C:\\Games\\gta_sa.symbols.txt line=2 "
       "detail=\"bad symbol line\""},
  };
  for (auto &c : cases) {
    CSymbolsServices f;
    f.m_Scripted = std::move(c.m_Load);
    CCoreSession s(f);
    auto info = MakeInfo();
    CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
    REQUIRE(f.m_Lines.size() == 4);
    CHECK(f.m_Lines[2] == c.m_Expected);
    CHECK(f.m_Lines[3] == "STARTUP_OUTCOME: ready");
    CHECK(f.m_nAfterCalls == 0);
    CHECK(s.Lookup("MD5Init").m_Status == LOOKUP_UNAVAILABLE);
  }
}

TEST_CASE("symbols: a mismatch logs both hashes") {
  CSymbolsServices f;
  f.m_Text = SymbolsText();
  // the fake's exe hash is kShaHex; give the file another one
  f.m_Text[60] = f.m_Text[60] == '0' ? '1' : '0';
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
  CHECK(StartsWith(f.m_Lines[2],
                   "SYMBOLS: state=unavailable reason=mismatch "
                   "path=C:\\Games\\gta_sa.symbols.txt file_sha256="));
  CHECK(f.m_Lines[2].find(std::string(" exe_sha256=") + kShaHex) !=
        std::string::npos);
}

TEST_CASE("symbols: refused builds and the embedded core load none") {
  CSymbolsServices f;
  f.m_Text = SymbolsText();
  f.m_Result = {{CORE_OUTCOME_REFUSED, LOG_LEVEL_WARN, "unknown build"},
                "class=unknown"};
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_REFUSED);
  CHECK(f.m_nSymbolCalls == 0);
  for (auto &l : f.m_Lines)
    CHECK_FALSE(StartsWith(l, "SYMBOLS:"));
  CHECK(s.Lookup("MD5Init").m_Status == LOOKUP_UNAVAILABLE);

  CSymbolsServices e;
  e.m_bApplicable = false; // the embedded backend: not applicable
  CCoreSession t(e);
  CHECK(t.StartGuarded(&info) == GTASAMF_START_READY);
  CHECK(e.m_nSymbolCalls == 1);
  for (auto &l : e.m_Lines)
    CHECK_FALSE(StartsWith(l, "SYMBOLS:"));
  CHECK(e.m_Lines.back() == "STARTUP_OUTCOME: ready");

  // the default PlatformServices::load_symbols is "not applicable" too
  CFakeServices d;
  CCoreSession u(d);
  CHECK(u.StartGuarded(&info) == GTASAMF_START_READY);
  CHECK(d.m_Lines.size() == 3);
}

TEST_CASE("symbols: an exception while loading is a failed start-up (a fault, "
          "not a bad file)") {
  CSymbolsServices f;
  f.m_bThrowInSymbols = true;
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_FAILED);
  CHECK(f.m_Lines.back() == "STARTUP_OUTCOME: failed reason=\"internal fault "
                            "(exception: symbols boom)\"");
  CHECK(s.Lookup("MD5Init").m_Status == LOOKUP_UNAVAILABLE);
}

// ---- 004 T009: the hooks step, after SYMBOLS and before STARTUP_OUTCOME;
// removal before SHUTDOWN

namespace {

struct CHookServices : CSymbolsServices {
  int m_nInstalls = 0, m_nRemovals = 0;
  bool m_bSawLoaded = false;
  std::vector<CHookLogLine> InstallHooks(const CSymbolTable &t) override {
    ++m_nInstalls;
    m_bSawLoaded = t.Loaded();
    if (!t.Loaded())
      return {{LOG_LEVEL_WARN, "HOOK",
               "point=game-init state=refused reason=symbols-unavailable"}};
    return {{LOG_LEVEL_INFO, "HOOK", "point=game-init state=installed"},
            {LOG_LEVEL_INFO, "HOOK", "point=per-frame state=installed"}};
  }
  std::vector<CHookLogLine> RemoveHooks() override {
    ++m_nRemovals;
    return {{LOG_LEVEL_INFO, "HOOK_REMOVED",
             "point=game-init calls=1 restored=yes"}};
  }
};

} // namespace

TEST_CASE("hooks: installed after SYMBOLS, before STARTUP_OUTCOME; removed "
          "before SHUTDOWN") {
  CHookServices f;
  f.m_Text = SymbolsText(", revision r");
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
  REQUIRE(f.m_Lines.size() == 6);
  CHECK(StartsWith(f.m_Lines[2], "SYMBOLS: state=loaded"));
  CHECK(f.m_Lines[3] == "HOOK: point=game-init state=installed");
  CHECK(f.m_Lines[4] == "HOOK: point=per-frame state=installed");
  CHECK(f.m_Lines[5] == "STARTUP_OUTCOME: ready");
  CHECK(f.m_bSawLoaded);
  s.StopGuarded();
  REQUIRE(f.m_Lines.size() == 8);
  CHECK(f.m_Lines[6] == "HOOK_REMOVED: point=game-init calls=1 restored=yes");
  CHECK(f.m_Lines[7] == "SHUTDOWN: state=ready");
  CHECK(f.m_nRemovals == 1);
}

TEST_CASE("hooks: with symbols unavailable each target still reports why; "
          "refused builds get none") {
  CHookServices f;
  f.m_Scripted = Unavailable(SYMBOLS_MISSING);
  CCoreSession s(f);
  auto info = MakeInfo();
  CHECK(s.StartGuarded(&info) == GTASAMF_START_READY);
  CHECK(f.m_nInstalls == 1);
  CHECK_FALSE(f.m_bSawLoaded);
  CHECK(f.m_Lines[3] ==
        "HOOK: point=game-init state=refused reason=symbols-unavailable");
  CHECK(f.m_Lines.back() == "STARTUP_OUTCOME: ready");

  CHookServices g;
  g.m_Text = SymbolsText();
  g.m_Result = {{CORE_OUTCOME_REFUSED, LOG_LEVEL_WARN, "unknown build"},
                "class=unknown"};
  CCoreSession t(g);
  CHECK(t.StartGuarded(&info) == GTASAMF_START_REFUSED);
  CHECK(g.m_nInstalls == 0);
  for (auto &l : g.m_Lines)
    CHECK_FALSE(StartsWith(l, "HOOK"));
}
