// The embed harness (002 tasks T019, T034, T038): a stand-in host that links gtasamf_embed the
// way sa_modern does, runs one case and checks the session log. No game files needed.
// usage: harness <case> <case dir>   (exit 0 = pass)
// Each case runs from its own copy of this exe (RunCase.cmake): on Windows the log is next to the
// exe, which is the real location rule; on Linux/macOS it is under <case dir>/user.

#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "gtasamf/embed.h"

#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/stat.h>
#endif

namespace {

int g_failures = 0;
std::string g_log_dir;

void check(bool ok, const std::string& what)
{
    if (!ok) {
        std::printf("FAIL: %s\n", what.c_str());
        ++g_failures;
    }
}

// "EVENT: message" of each line, without the timestamp, level and component.
std::vector<std::string> read_events(const std::string& file)
{
    std::vector<std::string> out;
    std::ifstream in(file, std::ios::binary);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        auto b = line.find("] ");
        out.push_back(b == std::string::npos ? line : line.substr(b + 2));
    }
    return out;
}

std::vector<std::string> session() { return read_events(g_log_dir + "/session.log"); }

bool has(const std::vector<std::string>& ev, const std::string& prefix)
{
    for (auto& e : ev)
        if (e.rfind(prefix, 0) == 0) return true;
    return false;
}

int count(const std::vector<std::string>& ev, const std::string& prefix)
{
    int n = 0;
    for (auto& e : ev) n += e.rfind(prefix, 0) == 0;
    return n;
}

// Each prefix appears, in this order.
void expect_order(const std::vector<std::string>& ev, const std::vector<std::string>& prefixes)
{
    std::size_t at = 0;
    for (auto& p : prefixes) {
        while (at < ev.size() && ev[at].rfind(p, 0) != 0) ++at;
        check(at < ev.size(), "in order: " + p);
        if (at < ev.size()) ++at;
    }
}

void dump(const std::vector<std::string>& ev)
{
    for (auto& e : ev) std::printf("  | %s\n", e.c_str());
}

std::string g_user_dir;

gtasamf_embed_host host(const char* product = "sa_modern", const char* user_dir = nullptr)
{
    gtasamf_embed_host h{};
    h.struct_size = sizeof(h);
    h.product = product;
    h.version = "v0.0.0-test";
    h.revision = "0123abc";
    h.user_dir = user_dir ? user_dir : g_user_dir.c_str();
    return h;
}

std::string target()
{
#if defined(_WIN32)
#if defined(_WIN64)
    return "windows-x64";
#else
    return "windows-x86";
#endif
#elif defined(__APPLE__)
#if defined(__aarch64__)
    return "macos-arm64";
#else
    return "macos-x86_64";
#endif
#elif defined(__i386__)
    return "linux-i386";
#elif defined(__x86_64__)
    return "linux-x86_64";
#else
    return "linux-aarch64";
#endif
}

void expect_ready_session(const std::vector<std::string>& ev)
{
    expect_order(ev, {"SESSION_START: loader=", "HANDSHAKE: loader_abi=1.1 core_abi=1.1",
                      "CORE_START: core=",
                      "BUILD_DETECTED: source=declared product=sa_modern version=v0.0.0-test "
                      "revision=0123abc target=" + target() + " class=supported",
                      "STARTUP_OUTCOME: ready", "STARTUP_RESULT: code=0 (ready)"});
    check(has(ev, "SESSION_START: loader=") &&
              ev[0].find("entrypoint=embedded target=" + target()) != std::string::npos,
          "SESSION_START names the embedded entrypoint and target");
}

int run_ready()
{
    gtasamf_embed_host h = host();
    check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
    gtasamf_embed_stop();
    gtasamf_embed_stop();
    auto ev = session();
    expect_ready_session(ev);
    check(count(ev, "SHUTDOWN: state=ready") == 1, "one SHUTDOWN: state=ready");
    if (g_failures) dump(ev);
    return 0;
}

int run_rotation()
{
    auto before = session(); // the previous run's session
    run_ready();
    auto prev = read_events(g_log_dir + "/session.prev.log");
    check(!before.empty() && prev == before, "session.prev.log holds the previous session");
    return 0;
}

int run_restart()
{
    gtasamf_embed_host h = host();
    check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "first start ready");
    auto n = session().size();
    check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "second start returns the first result");
    check(session().size() == n, "second start logs nothing");
    gtasamf_embed_stop();
    return 0;
}

int run_refused(const char* product, const char* reason)
{
    gtasamf_embed_host h = host(product);
    check(gtasamf_embed_start(&h) == GTASAMF_START_REFUSED, "start returns refused");
    gtasamf_embed_stop();
    auto ev = session();
    check(has(ev, std::string("STARTUP_OUTCOME: refused reason=\"") + reason + "\""),
          std::string("refused because ") + reason);
    check(has(ev, "STARTUP_RESULT: code=1 (refused)"), "STARTUP_RESULT code=1");
    check(count(ev, "SHUTDOWN: state=refused") == 1, "SHUTDOWN: state=refused");
    if (g_failures) dump(ev);
    return 0;
}

int run_fault(const char* what)
{
    gtasamf_embed_host h = host();
    check(gtasamf_embed_start(&h) == GTASAMF_START_FAILED, "start returns failed");
    gtasamf_embed_stop();
    auto ev = session();
    check(has(ev, std::string("STARTUP_OUTCOME: failed reason=\"internal fault ") + what),
          std::string("failed with internal fault ") + what);
    check(count(ev, "SHUTDOWN: state=failed") == 1, "SHUTDOWN: state=failed");
    if (g_failures) dump(ev);
    std::printf("alive\n");
    return 0;
}

#if !defined(_WIN32)
int run_no_user_dir()
{
    gtasamf_embed_host h = host();
    h.user_dir = nullptr;
    check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start without user_dir is ready");
    gtasamf_embed_stop();
    struct stat st;
    check(stat((g_user_dir + "/gtasamf").c_str(), &st) != 0, "no log folder was made");
    return 0;
}
#endif

#if defined(_WIN32)
std::string exe_dir()
{
    char buf[MAX_PATH];
    DWORD n = GetModuleFileNameA(nullptr, buf, MAX_PATH);
    std::string s(buf, n);
    return s.substr(0, s.find_last_of("\\/"));
}

void load_note_dll()
{
    HMODULE m = LoadLibraryA((exe_dir() + "\\note_dll.dll").c_str());
    check(m != nullptr, "note_dll.dll loads");
}

int run_duplicate(bool before)
{
    if (before) load_note_dll();
    gtasamf_embed_host h = host();
    check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "embedded start ready");
    if (!before) load_note_dll();
    gtasamf_embed_stop();
    auto ev = session();
    check(count(ev, "SESSION_START:") == 1, "one session");
    check(count(ev, "DUPLICATE: entrypoint=asi path=") == 1, "one DUPLICATE from the asi");
    check(has(ev, "DUPLICATE: entrypoint=asi path=") &&
              [&] {
                  for (auto& e : ev)
                      if (e.rfind("DUPLICATE:", 0) == 0)
                          return e.find("note_dll.dll action=\"ignored: the game embeds gtasamf\"") !=
                                 std::string::npos;
                  return false;
              }(),
          "DUPLICATE names the dll and the action");
    if (before)
        expect_order(ev, {"SESSION_START:", "DUPLICATE: entrypoint=asi", "STARTUP_OUTCOME: ready"});
    else
        expect_order(ev, {"SESSION_START:", "STARTUP_RESULT: code=0", "DUPLICATE: entrypoint=asi"});
    if (g_failures) dump(ev);
    return 0;
}

int run_mutex_held()
{
    std::wstring name = L"Local\\gtasamf.loader." + std::to_wstring(GetCurrentProcessId());
    HANDLE m = CreateMutexW(nullptr, FALSE, name.c_str());
    check(m != nullptr, "test mutex created");
    gtasamf_embed_host h = host();
    check(gtasamf_embed_start(&h) == GTASAMF_START_REFUSED, "start refused: session held");
    gtasamf_embed_stop();
    auto ev = session();
    check(count(ev, "DUPLICATE: entrypoint=embedded") == 1, "DUPLICATE: entrypoint=embedded");
    check(count(ev, "SESSION_START:") == 0, "no session started");
    if (g_failures) dump(ev);
    return 0;
}
#endif

} // namespace

int main(int argc, char** argv)
{
    if (argc < 3) {
        std::printf("usage: harness <case> <case dir>\n");
        return 2;
    }
    std::string c = argv[1];
    g_user_dir = std::string(argv[2]) + "/user";
#if defined(_WIN32)
    g_log_dir = exe_dir() + "\\gtasamf\\logs";
#else
    mkdir(g_user_dir.c_str(), 0755);
    g_log_dir = g_user_dir + "/gtasamf/logs";
#endif

    if (c == "ready") run_ready();
    else if (c == "rotation") run_rotation();
    else if (c == "restart") run_restart();
    else if (c == "unknown_product") run_refused("other", "unknown product 'other'");
    else if (c == "refused_identity") run_refused("sa_modern", "incomplete identity: missing revision");
    else if (c == "fault") run_fault("(exception: test fault)");
#if !defined(_WIN32)
    else if (c == "no_user_dir") run_no_user_dir();
#else
    else if (c == "fault_seh") run_fault("(seh 0x");
    else if (c == "duplicate_before") run_duplicate(true);
    else if (c == "duplicate_after") run_duplicate(false);
    else if (c == "mutex_held") run_mutex_held();
#endif
    else {
        std::printf("unknown case %s\n", c.c_str());
        return 2;
    }
    std::printf("%s: %s (%d failure(s))\n", c.c_str(), g_failures ? "FAILED" : "ok", g_failures);
    return g_failures ? 1 : 0;
}
