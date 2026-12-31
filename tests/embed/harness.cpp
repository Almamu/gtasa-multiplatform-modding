// The embed harness (002 tasks T019, T034, T038): a stand-in host that links
// gtasamf_embed the way sa_modern does, runs one case and checks the session
// log. No game files needed. usage: harness <case> <case dir>   (exit 0 = pass)
// Each case runs from its own copy of this exe (RunCase.cmake): on Windows the
// log is next to the exe, which is the real location rule; on Linux/macOS it is
// under <case dir>/user.

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "../../mods/conformance-c/known_state.h"
#include "gtasamf/embed.h"

#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/stat.h>
#endif

namespace {

int g_failures = 0;
std::string g_log_dir;

void Check(bool ok, const std::string &what) {
  if (!ok) {
    std::printf("FAIL: %s\n", what.c_str());
    ++g_failures;
  }
}

// "EVENT: message" of each line, without the timestamp, level and component.
std::vector<std::string> ReadEvents(const std::string &file) {
  std::vector<std::string> out;
  std::ifstream in(file, std::ios::binary);
  std::string line;
  while (std::getline(in, line)) {
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    auto b = line.find("] ");
    out.push_back(b == std::string::npos ? line : line.substr(b + 2));
  }
  return out;
}

std::vector<std::string> Session() {
  return ReadEvents(g_log_dir + "/session.log");
}

bool Has(const std::vector<std::string> &ev, const std::string &prefix) {
  for (auto &e : ev)
    if (e.rfind(prefix, 0) == 0)
      return true;
  return false;
}

int Count(const std::vector<std::string> &ev, const std::string &prefix) {
  int n = 0;
  for (auto &e : ev)
    n += e.rfind(prefix, 0) == 0;
  return n;
}

// Each prefix appears, in this order.
void ExpectOrder(const std::vector<std::string> &ev,
                 const std::vector<std::string> &prefixes) {
  size_t at = 0;
  for (auto &p : prefixes) {
    while (at < ev.size() && ev[at].rfind(p, 0) != 0)
      ++at;
    Check(at < ev.size(), "in order: " + p);
    if (at < ev.size())
      ++at;
  }
}

void Dump(const std::vector<std::string> &ev) {
  for (auto &e : ev)
    std::printf("  | %s\n", e.c_str());
}

std::string g_user_dir;

gtasamf_embed_host Host(const char *pProduct = "sa_modern",
                        const char *pUserDir = nullptr) {
  gtasamf_embed_host h{};
  h.struct_size = sizeof(h);
  h.product = pProduct;
  h.version = "v0.0.0-test";
  h.revision = "0123abc";
  h.user_dir = pUserDir ? pUserDir : g_user_dir.c_str();
  return h;
}

std::string Target() {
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

void ExpectReadySession(const std::vector<std::string> &ev) {
  ExpectOrder(
      ev,
      {"SESSION_START: loader=", "HANDSHAKE: loader_abi=1.2 core_abi=1.2",
       "CORE_START: core=",
       "BUILD_DETECTED: source=declared product=sa_modern version=v0.0.0-test "
       "revision=0123abc target=" +
           Target() + " class=supported",
       "STARTUP_OUTCOME: ready", "STARTUP_RESULT: code=0 (ready)"});
  Check(Has(ev, "SESSION_START: loader=") &&
            ev[0].find("entrypoint=embedded target=" + Target()) !=
                std::string::npos,
        "SESSION_START names the embedded entrypoint and target");
}

int RunReady() {
  gtasamf_embed_host h = Host();
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_stop();
  gtasamf_embed_stop();
  auto ev = Session();
  ExpectReadySession(ev);
  Check(Count(ev, "SHUTDOWN: state=ready") == 1, "one SHUTDOWN: state=ready");
  if (g_failures)
    Dump(ev);
  return 0;
}

int RunRotation() {
  auto before = Session(); // the previous run's session
  RunReady();
  auto prev = ReadEvents(g_log_dir + "/session.prev.log");
  Check(!before.empty() && prev == before,
        "session.prev.log holds the previous session");
  return 0;
}

int RunRestart() {
  gtasamf_embed_host h = Host();
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "first start ready");
  auto n = Session().size();
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY,
        "second start returns the first result");
  Check(Session().size() == n, "second start logs nothing");
  gtasamf_embed_stop();
  return 0;
}

int RunRefused(const char *pProduct, const char *pReason) {
  gtasamf_embed_host h = Host(pProduct);
  Check(gtasamf_embed_start(&h) == GTASAMF_START_REFUSED,
        "start returns refused");
  gtasamf_embed_stop();
  auto ev = Session();
  Check(Has(ev,
            std::string("STARTUP_OUTCOME: refused reason=\"") + pReason + "\""),
        std::string("refused because ") + pReason);
  Check(Has(ev, "STARTUP_RESULT: code=1 (refused)"), "STARTUP_RESULT code=1");
  Check(Count(ev, "SHUTDOWN: state=refused") == 1, "SHUTDOWN: state=refused");
  if (g_failures)
    Dump(ev);
  return 0;
}

int RunFault(const char *pWhat) {
  gtasamf_embed_host h = Host();
  Check(gtasamf_embed_start(&h) == GTASAMF_START_FAILED,
        "start returns failed");
  gtasamf_embed_stop();
  auto ev = Session();
  Check(
      Has(ev, std::string("STARTUP_OUTCOME: failed reason=\"internal fault ") +
                  pWhat),
      std::string("failed with internal fault ") + pWhat);
  Check(Count(ev, "SHUTDOWN: state=failed") == 1, "SHUTDOWN: state=failed");
  if (g_failures)
    Dump(ev);
  std::printf("alive\n");
  return 0;
}

// gtasamf#4: the host's logger gets every line of the session, as session.log
// has it.
std::vector<std::string> g_host_lines;
std::vector<int> g_host_levels;
void *g_host_user = nullptr;

void GTASAMF_CDECL HostLog(void *pUser, gtasamf_i32 level, const char *pLine) {
  g_host_user = pUser;
  g_host_levels.push_back(level);
  g_host_lines.push_back(pLine);
}

std::vector<std::string> RawLines(const std::string &file) {
  std::vector<std::string> out;
  std::ifstream in(file, std::ios::binary);
  std::string line;
  while (std::getline(in, line)) {
    Check(!line.empty() && line.back() == '\r',
          "session.log lines end in CRLF");
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    out.push_back(line);
  }
  return out;
}

int RunHostLog() {
  int user = 0;
  gtasamf_embed_host h = Host();
  h.log = &HostLog;
  h.log_user = &user;
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_stop();
  size_t n = g_host_lines.size();
  gtasamf_embed_stop();
  Check(g_host_lines.size() == n, "nothing after stop");
  auto file = RawLines(g_log_dir + "/session.log");
  Check(!file.empty() && g_host_lines == file,
        "the host's logger got session.log's lines");
  Check(g_host_user == &user, "log_user is passed back");
  Check(g_host_levels.size() == n && n > 0 &&
            g_host_levels[0] == GTASAMF_LOG_INFO,
        "levels are passed");
  ExpectReadySession(Session());
  if (g_failures) {
    Dump(Session());
    for (auto &l : g_host_lines)
      std::printf("  host| %s\n", l.c_str());
  }
  return 0;
}

// A host built with the 0.2 header passes the smaller struct: no logger is read
// past it.
int RunHostLogV1() {
  gtasamf_embed_host h = Host();
  h.struct_size = GTASAMF_EMBED_HOST_V1_SIZE;
  h.log = &HostLog;
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_stop();
  Check(g_host_lines.empty(), "a V1 host's logger field is never read");
  ExpectReadySession(Session());
  return 0;
}

#if !defined(_WIN32)
int RunHostLogNoFile() {
  gtasamf_embed_host h = Host();
  h.user_dir = nullptr;
  h.log = &HostLog;
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY,
        "start without user_dir is ready");
  gtasamf_embed_stop();
  Check(!g_host_lines.empty(), "the host got the lines");
  std::vector<std::string> ev;
  for (auto &l : g_host_lines) {
    auto b = l.find("] ");
    ev.push_back(b == std::string::npos ? l : l.substr(b + 2));
  }
  ExpectReadySession(ev);
  Check(Count(ev, "SHUTDOWN: state=ready") == 1, "the host got SHUTDOWN");
  return 0;
}

int RunNoUserDir() {
  gtasamf_embed_host h = Host();
  h.user_dir = nullptr;
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY,
        "start without user_dir is ready");
  gtasamf_embed_stop();
  struct stat st;
  Check(stat((g_user_dir + "/gtasamf").c_str(), &st) != 0,
        "no log folder was made");
  return 0;
}
#endif

#if defined(_WIN32)
std::string exe_dir() {
  char buf[MAX_PATH];
  DWORD n = GetModuleFileNameA(nullptr, buf, MAX_PATH);
  std::string s(buf, n);
  return s.substr(0, s.find_last_of("\\/"));
}

void load_note_dll() {
  HMODULE m = LoadLibraryA((exe_dir() + "\\note_dll.dll").c_str());
  Check(m != nullptr, "note_dll.dll loads");
}

int run_duplicate(bool before) {
  if (before)
    load_note_dll();
  gtasamf_embed_host h = Host();
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "embedded start ready");
  if (!before)
    load_note_dll();
  gtasamf_embed_stop();
  auto ev = Session();
  Check(Count(ev, "SESSION_START:") == 1, "one session");
  Check(Count(ev, "DUPLICATE: entrypoint=asi path=") == 1,
        "one DUPLICATE from the asi");
  Check(
      Has(ev, "DUPLICATE: entrypoint=asi path=") &&
          [&] {
            for (auto &e : ev)
              if (e.rfind("DUPLICATE:", 0) == 0)
                return e.find("note_dll.dll action=\"ignored: the game embeds "
                              "gtasamf\"") != std::string::npos;
            return false;
          }(),
      "DUPLICATE names the dll and the action");
  if (before)
    ExpectOrder(ev, {"SESSION_START:", "DUPLICATE: entrypoint=asi",
                     "STARTUP_OUTCOME: ready"});
  else
    ExpectOrder(ev, {"SESSION_START:", "STARTUP_RESULT: code=0",
                     "DUPLICATE: entrypoint=asi"});
  if (g_failures)
    Dump(ev);
  return 0;
}

int run_mutex_held() {
  std::wstring name =
      L"Local\\gtasamf.loader." + std::to_wstring(GetCurrentProcessId());
  HANDLE m = CreateMutexW(nullptr, FALSE, name.c_str());
  Check(m != nullptr, "test mutex created");
  gtasamf_embed_host h = Host();
  Check(gtasamf_embed_start(&h) == GTASAMF_START_REFUSED,
        "start refused: session held");
  gtasamf_embed_stop();
  auto ev = Session();
  Check(Count(ev, "DUPLICATE: entrypoint=embedded") == 1,
        "DUPLICATE: entrypoint=embedded");
  Check(Count(ev, "SESSION_START:") == 0, "no session started");
  if (g_failures)
    Dump(ev);
  return 0;
}
#endif

// ---- 005 T025: the UI through the embed API
// ------------------------------------------------

std::vector<unsigned char> g_pixels;
int g_draws = 0, g_rasters = 0;
void *FakeCreate(int w, int h, int, int) {
  ++g_rasters;
  g_pixels.assign(static_cast<size_t>(w) * h * 4, 0);
  return &g_pixels;
}
unsigned char *FakeLock(void *, int, int) { return g_pixels.data(); }
void FakeUnlock(void *) {}
void FakeDestroy(void *) {}
int FakeStride(void *) { return 0; }
int FakeSet(int, void *) { return 1; }
int FakeDraw(int, void *, int, unsigned short *, int) { return ++g_draws, 1; }
float FakeOne() { return 1.0f; }
void FakeWrite(void *, float, float, float, float, gtasamf_u32, float, float) {}

gtasamf_embed_rw FakeRw() {
  gtasamf_embed_rw rw{};
  rw.struct_size = sizeof(rw);
  rw.raster_create = &FakeCreate;
  rw.raster_lock = &FakeLock;
  rw.raster_unlock = &FakeUnlock;
  rw.raster_destroy = &FakeDestroy;
  rw.raster_stride = &FakeStride;
  rw.render_state_set = &FakeSet;
  rw.im2d_render_indexed = &FakeDraw;
  rw.near_screen_z = &FakeOne;
  rw.recip_near_z = &FakeOne;
  rw.vertex_size = 28;
  rw.write_vertex = &FakeWrite;
  rw.raster_format = 0x500;
  return rw;
}

// CPad's four states (CKeyboardState 0x270 bytes, CMouseControllerState 20), as
// the game has them
struct CPads {
  std::vector<unsigned char> m_Kb = std::vector<unsigned char>(0x270),
                             m_OldKb = m_Kb;
  std::vector<unsigned char> m_Mouse = std::vector<unsigned char>(20),
                             m_OldMouse = m_Mouse;
  // one game frame: CPad::UpdatePads (old = last new), then the call; returns
  // its result
  int Update(bool f10) {
    m_OldKb = m_Kb;
    m_OldMouse = m_Mouse;
    m_Kb[18] = f10 ? 0xff : 0;   // kFunc[9], F10
    m_Kb[0x18 + 2 * 'W'] = 0xff; // a key held, which a swallow must hide
    return gtasamf_embed_after_update_pads(m_Kb.data(), m_OldKb.data(),
                                           m_Mouse.data(), m_OldMouse.data(),
                                           640, 480, 100, 100);
  }
};

int RunUi() {
  CPads p;
  Check(p.Update(false) == 0, "before start: no-op");
  gtasamf_embed_after_draw_menu(1, 9);
  Check(g_draws == 0, "before start: nothing drawn");

  gtasamf_embed_rw rw = FakeRw();
  gtasamf_embed_host h = Host();
  h.rw = &rw;
  gtasamf_embed_menu_area(80, 0, 480, 480); // before start: a no-op
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_menu_area(80, 0, 480, 480); // the menu in a box in the middle
  for (int i = 0; i < 3; ++i) {
    Check(p.Update(false) == 0, "closed: the game keeps its input");
    gtasamf_embed_after_draw_menu(1, 9);
  }
  Check(g_draws > 0, "the notice is drawn through the host's Im2D");
  Check(g_rasters == 1, "one raster: the font atlas");
  Check(p.Update(true) == 1, "F10 in the menu: swallowed (opens)");
  gtasamf_embed_after_draw_menu(1, 9);
  Check(p.Update(false) == 1, "open: swallowed");
  Check(p.m_Kb == p.m_OldKb, "swallowed: new keyboard = old");
  gtasamf_embed_after_draw_menu(1, 9);
  p.Update(false);
  gtasamf_embed_after_draw_menu(0, 9); // the menu closed
  p.Update(false);
  gtasamf_embed_stop();
  const int draws = g_draws;
  Check(p.Update(true) == 0, "after stop: no-op");
  gtasamf_embed_after_draw_menu(1, 9);
  Check(g_draws == draws, "after stop: nothing drawn");

  auto ev = Session();
  ExpectReadySession(ev);
  ExpectOrder(ev,
              {"BUILD_DETECTED:", "UI: state=available renderer=rw-im2d label=",
               "STARTUP_OUTCOME: ready", "UI_OPEN: by=key",
               "UI_CLOSE: by=menu-closed",
               "UI_STATS: menu_frames=5 notice_frames=5 ui_frames=2 ",
               "SHUTDOWN: state=ready"});
  if (g_failures)
    Dump(ev);
  return 0;
}

int RunUiNone() {
  CPads p;
  gtasamf_embed_host h = Host(); // rw NULL
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_after_draw_menu(1, 9);
  Check(p.Update(true) == 0, "no table: no-op");
  gtasamf_embed_after_draw_menu(1, 9);
  gtasamf_embed_stop();
  auto ev = Session();
  ExpectOrder(ev, {"UI: state=unavailable reason=rw-table-missing",
                   "STARTUP_OUTCOME: ready"});
  Check(Count(ev, "UI_OPEN") == 0, "never opens");
  Check(g_draws == 0, "nothing drawn");
  if (g_failures)
    Dump(ev);
  return 0;
}

// 006 T030: the mods' lifecycle through the embed calls
// (contracts/embed-game.md "Lifecycle"): the test and conformance mods in the
// mods folder, a game of 5 frames, its end, and the stop. Without a game table
// every capability is unavailable, so the conformance mods check plausibility
// only.
int RunMods() {
  namespace fs = std::filesystem;
#if defined(_WIN32)
  const fs::path mods = fs::path(exe_dir()) / "mods";
#else
  // since 0.7.3 the mods are in the game folder: with no game_dir, the folder
  // the game runs from
  const fs::path mods = fs::path(g_user_dir) / "mods";
  std::filesystem::current_path(g_user_dir);
#endif
  const char *ids[] = {"conformance-c",   "conformance-cpp",  "conformance-js",
                       "conformance-lua", "conformance-rust", "test-lifecycle"};
  std::error_code ec;
  fs::remove_all(mods, ec);
  fs::create_directories(mods);
  for (const char *pId : ids)
    fs::copy(fs::path(GTASAMF_TEST_MODS_DIR) / pId, mods / pId,
             fs::copy_options::recursive);

  gtasamf_embed_frame(); // before start: no-ops
  gtasamf_embed_game_end();
  gtasamf_embed_host h = Host();
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  for (int i = 0; i < 5; ++i)
    gtasamf_embed_frame();
  gtasamf_embed_game_end();
  gtasamf_embed_game_end(); // once only
  gtasamf_embed_stop();
  gtasamf_embed_frame(); // after stop: a no-op

  auto ev = Session();
  ExpectReadySession(ev);
  ExpectOrder(
      ev, {"MODS: state=available runtime=wamr-2.4.6 api=1.1 "
           "languages=c,cpp,rust,lua-5.5.1,"
           "quickjs-ng-0.19.0 dev_mode=off folder=",
           "MOD_CAPABILITY: player=unavailable", "MOD_FOUND: id=conformance-c ",
           "MOD_LOADED: id=conformance-c ", "STARTUP_OUTCOME: ready",
           "MOD_LOG: id=test-lifecycle on_game_start mid_game=0 running=1",
           "MOD_LOG: id=test-lifecycle on_game_end frames=5",
           "MOD_UNLOADED: id=conformance-c",
           "MOD_STATS: id=conformance-c frames=5 ", "SHUTDOWN: state=ready"});
  Check(Has(ev, "MODS: state=available") && Count(ev, "MOD_FOUND:") == 6,
        "six mods found");
  Check(Count(ev, "MOD_LOADED:") == 6, "six mods loaded");
  Check(Count(ev, "MOD_FAULT:") == 0, "no faults");
  Check(Count(ev, "MOD_LOG: id=test-lifecycle on_game_end") == 1,
        "one game end");
  for (const char *pId : ids) {
    if (std::string(pId) == "test-lifecycle")
      continue;
    Check(
        Has(ev, "MOD_LOG: id=" + std::string(pId) + " DONE " + pId + " pass="),
        std::string(pId) + " finished");
    for (auto &e : ev)
      if (e.rfind("MOD_LOG: id=" + std::string(pId) + " DONE", 0) == 0)
        Check(e.find(" fail=0") != std::string::npos, e);
    Check(Count(ev, "MOD_LOG: id=" + std::string(pId) + " FAIL") == 0,
          std::string(pId) + " has no failures");
  }
  if (g_failures)
    Dump(ev);
  return 0;
}

// 006 T047: the host's game table (contracts/embed-game.md) with the
// conformance known state; the C conformance mod checks every capability
// strictly through it, and the gang policy and the after-HUD call reach the
// game.
namespace fake_game {
int blips = 0, help = 0;
int Position(gtasamf_cvector *p_) {
  p_->x = KS_POS_X;
  p_->y = KS_POS_Y;
  p_->z = KS_POS_Z;
  return 1;
}
int Status(float *pH, float *pA, gtasamf_i32 *pM, gtasamf_i32 *pW) {
  *pH = KS_HEALTH;
  *pA = KS_ARMOUR;
  *pM = KS_MONEY;
  *pW = KS_WANTED;
  return 1;
}
gtasamf_i32 Vehicle() { return KS_VEHICLE; }
int Global(gtasamf_i32 i, gtasamf_i32 *pOut) {
  float f = KS_GLOBAL_F32;
  if (i == KS_GLOBAL_I32_INDEX)
    *pOut = KS_GLOBAL_I32;
  else if (i == KS_GLOBAL_F32_INDEX)
    std::memcpy(pOut, &f, 4);
  else
    return 0;
  return 1;
}
int Stat(gtasamf_i32 id, float *pOut) {
  if (id != KS_STAT_ID)
    return 0;
  *pOut = KS_STAT;
  return 1;
}
gtasamf_i32 Zones() { return KS_ZONES; }
int Zone(gtasamf_i32 z, float pC[2], gtasamf_u8 pD[10], gtasamf_i32 *pOwner) {
  if (z < 0 || z >= KS_ZONES)
    return 0;
  std::memset(pD, 0, 10);
  pC[0] = z == 0 ? KS_ZONE0_X : 0;
  pC[1] = z == 0 ? KS_ZONE0_Y : 0;
  *pOwner = z == 0 ? KS_ZONE0_OWNER : -1;
  if (z == 0)
    pD[KS_ZONE0_OWNER] = KS_ZONE0_GROVE_DENSITY;
  return 1;
}
gtasamf_i32 Count(gtasamf_i32 kind) { return kind == 0 ? KS_TAGS : 0; }
int Get(gtasamf_i32 kind, gtasamf_i32 i, gtasamf_cvector *p_,
        gtasamf_i32 *pDone) {
  if (kind != 0 || i < 0 || i >= KS_TAGS)
    return 0;
  p_->x = i == 0 ? KS_TAG0_X : 2;
  p_->y = p_->z = 0;
  *pDone = i == 0;
  return 1;
}
gtasamf_i32 BlipAdd(const gtasamf_cvector *, gtasamf_i32, gtasamf_u32) {
  return ++blips;
}
void BlipMove(gtasamf_i32, const gtasamf_cvector *) {}
void BlipVisible(gtasamf_i32, gtasamf_i32) {}
void BlipRemove(gtasamf_i32) { --blips; }
void HelpMessage(const char *) { ++help; }
// the gang-war functions' access table (gtasamf_embed_gang_wars): storage for
// each static and stub functions; this case checks the table is taken (the
// gangs capability), not gang wars themselves
unsigned char gw_zones[2 * 0x20], gw_zone_infos[2 * 0x11];
gtasamf_u16 gw_zone_count = 2, zone_info_count = 2;
gtasamf_bool8 can_trigger, training;
float provocation, difficulty, territory;
gtasamf_i32 num_specific, specific[6], gang1, gang2, war_state, war_state2,
    ferocity, ratings[3], rating_strength[3];
gtasamf_czone_info *zone_info_to_fight;
gtasamf_czone *zone_to_fight;
gtasamf_cvector point_of_attack, coors_at_start;
gtasamf_u32 time_started, time_ms;
gtasamf_cautomobile *drive_by_car;
const gtasamf_u8 COLOURS[10] = {0};
char gxt[] = "text";
gtasamf_bool8 GTASAMF_CDECL OnMission() { return 0; }
void GTASAMF_CDECL InitSequence(gtasamf_i32) {}
gtasamf_i32 GTASAMF_CDECL Sequence(gtasamf_i32 e) { return e; }
float GTASAMF_CDECL ZoneDistance(gtasamf_czone *, gtasamf_czone *) { return 0; }
gtasamf_cvector GTASAMF_CDECL PlayerCoors(gtasamf_i32) {
  gtasamf_cvector v = {KS_POS_X, KS_POS_Y, KS_POS_Z};
  return v;
}
gtasamf_czone_info *GTASAMF_CDECL ZoneInfoAt(const gtasamf_cvector *,
                                             gtasamf_czone **pZ) {
  *pZ = (gtasamf_czone *)gw_zones;
  return (gtasamf_czone_info *)gw_zone_infos;
}
gtasamf_bool8 GTASAMF_CDECL CanStart(gtasamf_czone_info *) { return 1; }
float GTASAMF_CDECL GetStatValue(gtasamf_u16) { return 0; }
void GTASAMF_CDECL SetStatValue(gtasamf_u16, float) {}
char *GTASAMF_CDECL TextGet(const char *) { return gxt; }
void GTASAMF_CDECL AddMessage(char *, gtasamf_u32, gtasamf_u16, gtasamf_bool8) {
}
void GTASAMF_CDECL AddBrief(char *, gtasamf_i32, gtasamf_i32, gtasamf_i32,
                            gtasamf_i32, gtasamf_i32, gtasamf_i32, char *) {}
void GTASAMF_CDECL ClearStreets() {}
void GTASAMF_CDECL TellGang(gtasamf_i32) {}

gtasamf_embed_gang_wars GangWarsTable() {
  gtasamf_embed_gang_wars w;
  std::memset(&w, 0, sizeof w);
  w.struct_size = sizeof w;
  w.NavigationZoneArray = (gtasamf_czone *)gw_zones;
  w.TotalNumberOfNavigationZones = &gw_zone_count;
  w.ZoneInfoArray = (gtasamf_czone_info *)gw_zone_infos;
  w.TotalNumberOfZoneInfos = &zone_info_count;
  w.bCanTriggerGangWarWhenOnAMission = &can_trigger;
  w.Provocation = &provocation;
  w.NumSpecificZones = &num_specific;
  w.aSpecificZones = specific;
  w.Gang1 = &gang1;
  w.Gang2 = &gang2;
  w.pZoneInfoToFightOver = &zone_info_to_fight;
  w.pZoneToFightOver = &zone_to_fight;
  w.PointOfAttack = &point_of_attack;
  w.CoorsOfPlayerAtStartOfWar = &coors_at_start;
  w.Difficulty = &difficulty;
  w.TerritoryUnderControlPercentage = &territory;
  w.State = &war_state;
  w.State2 = &war_state2;
  w.TimeStarted = &time_started;
  w.WarFerocity = &ferocity;
  w.bTrainingMission = &training;
  w.pDriveByCar = &drive_by_car;
  w.GangRatings = ratings;
  w.GangRatingStrength = rating_strength;
  w.gaGangColoursR = w.gaGangColoursG = w.gaGangColoursB = COLOURS;
  w.m_snTimeInMilliseconds = &time_ms;
  w.IsPlayerOnAMission = &OnMission;
  w.InitSequence = &InitSequence;
  w.FindSequenceElement = &Sequence;
  w.Calc2DDistanceBetween2Zones = &ZoneDistance;
  w.FindPlayerCoors = &PlayerCoors;
  w.GetZoneInfo = &ZoneInfoAt;
  w.CanPlayerStartAGangWarHere = &CanStart;
  w.GetStatValue = &GetStatValue;
  w.SetStatValue = &SetStatValue;
  w.text_get = &TextGet;
  w.AddMessage = &AddMessage;
  w.AddToPreviousBriefArray = &AddBrief;
  w.ClearTheStreets = &ClearStreets;
  w.TellGangMembersTo = &TellGang;
  return w;
}
} // namespace fake_game

int RunEmbedGame() {
  namespace fs = std::filesystem;
#if defined(_WIN32)
  const fs::path base = fs::path(exe_dir());
#else
  const fs::path base = fs::path(g_user_dir);
  fs::current_path(base); // the game folder (no game_dir): where it runs from
#endif
  std::error_code ec;
  fs::remove_all(base / "mods", ec);
  fs::create_directories(base / "mods");
  fs::copy(fs::path(GTASAMF_TEST_MODS_DIR) / "conformance-c",
           base / "mods" / "conformance-c", fs::copy_options::recursive);
  fs::create_directories(base / "gtasamf" / "mod-data" / "conformance-c");
  std::ofstream(base / "gtasamf" / "mod-data" / "conformance-c" /
                "settings.ini")
      << "conformance.strict=1\n";

  using namespace fake_game;
  gtasamf_embed_game g;
  std::memset(&g, 0, sizeof g);
  g.struct_size = sizeof g;
  g.player_position = &Position;
  g.player_status = &Status;
  g.player_vehicle_model = &Vehicle;
  g.script_global = &Global;
  g.stat_get = &Stat;
  g.zone_count = &Zones;
  g.zone_info = &Zone;
  g.collectible_count = &Count;
  g.collectible_get = &Get;
  g.blip_add = &fake_game::BlipAdd;
  g.blip_move = &fake_game::BlipMove;
  g.blip_always_visible = &BlipVisible;
  g.blip_remove = &fake_game::BlipRemove;
  g.help_message = &HelpMessage;
  gtasamf_embed_gang_wars gw = GangWarsTable();
  g.gang_wars = &gw;
  gtasamf_embed_host h = Host();
  h.game = &g;

  gtasamf_i32 picked = 0;
  Check(gtasamf_embed_pick_zone_to_attack(&picked) == 0,
        "before start: the game's own functions run");
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  // the mod set a policy in on_loaded: gtasamf's versions run instead of the
  // game's
  Check(gtasamf_embed_pick_zone_to_attack(&picked) == 1,
        "a policy: gtasamf runs PickZoneToAttack");
  Check(gtasamf_embed_fill_zones_with_gang_colours(0) == 1,
        "and FillZonesWithGangColours");
  Check(gtasamf_embed_update_territory_under_control_percentage() == 1,
        "and the territory count");
  Check(gtasamf_embed_add_kill_to_provocation(7) == 1 && provocation == 1.0f,
        "a Ballas kill provokes (PEDTYPE_GANG1)");
  for (int i = 0; i < 5; ++i) {
    gtasamf_embed_frame();
    gtasamf_embed_after_hud_draw(640, 480); // no UI table: a no-op
  }
  Check(blips == 1, "the kept blip is in the game");
  Check(help == 1, "the help message reached the game");
  gtasamf_embed_game_end();
  Check(blips == 0, "blips go with the game");
  gtasamf_embed_stop();
  Check(gtasamf_embed_fill_zones_with_gang_colours(0) == 0,
        "after stop: the game's own functions again");

  auto ev = Session();
  ExpectOrder(ev, {"MOD_CAPABILITY: player=available script_vars=available "
                   "stats=available gangs=available "
                   "collectibles=available blips=available notify=available",
                   "MOD_LOADED: id=conformance-c",
                   "MOD_LOG: id=conformance-c PASS on_game_start",
                   "MOD_LOG: id=conformance-c DONE conformance-c",
                   "SHUTDOWN: state=ready"});
  // the one check that can't pass here: nothing presses the mod's debug button
  // (US5's debug menu)
  for (auto &e : ev)
    if (e.rfind("MOD_LOG: id=conformance-c DONE", 0) == 0)
      Check(e.find(" fail=1") != std::string::npos, e);
  Check(Count(ev, "MOD_LOG: id=conformance-c FAIL") == 1 &&
            Has(ev, "MOD_LOG: id=conformance-c FAIL on_debug_action.count"),
        "no failures but the unpressed debug button");
  if (g_failures)
    Dump(ev);
  return 0;
}

// --- 008: the resources table (contracts/embed-resources.md), driven through
// each core entry ---
namespace fake_streaming {
struct CSlot {
  gtasamf_i32 m_Image, m_Status, m_Next;
  gtasamf_u32 m_Posn, m_Size;
};
CSlot slots[4] = {{0, 0, -1, 0, 0},
                  {0, 0, -1, 0, 0},
                  {0, 0, -1, 1, 1},
                  {0, 0, -1, 0, 0}}; // slot 2: infernus.txd
gtasamf_u32 buffer = 2;
int completions = 0, completion_errors = 0;
gtasamf_i32 ArchiveCount() { return 1; }
const char *ArchiveName(gtasamf_i32) { return "MODELS\\GTA3.IMG"; }
gtasamf_u32 ArchiveHandle(gtasamf_i32) { return 3; }
gtasamf_i32 SlotCount() { return 4; }
void SlotGet(gtasamf_i32 i, gtasamf_i32 *pImage, gtasamf_u32 *pPosn,
             gtasamf_u32 *pSize, gtasamf_i32 *pStatus, gtasamf_i32 *pNext) {
  *pImage = slots[i].m_Image;
  *pPosn = slots[i].m_Posn;
  *pSize = slots[i].m_Size;
  *pStatus = slots[i].m_Status;
  *pNext = slots[i].m_Next;
}
void SlotSet(gtasamf_i32 i, gtasamf_i32 image, gtasamf_u32 posn,
             gtasamf_u32 size) {
  slots[i].m_Image = image;
  slots[i].m_Posn = posn;
  slots[i].m_Size = size;
}
void SlotSetNext(gtasamf_i32 i, gtasamf_i32 next) { slots[i].m_Next = next; }
gtasamf_u32 BufferSectors() { return buffer; }
gtasamf_i32 BufferGrow(gtasamf_u32 s) {
  if (s > buffer)
    buffer = s;
  return 1;
}
gtasamf_i32 SlotForName(const char *) { return -1; }
void CdComplete(gtasamf_i32, gtasamf_i32 error) {
  ++completions;
  completion_errors += error;
}
int ides = 0;
void LoadIde(const char *) { ++ides; } // spec 009: no longer called
std::vector<std::string> checked;
gtasamf_i32 CheckEntry(const char *pFolder, const char *const *pFiles,
                       gtasamf_u32 count, char *pReason, gtasamf_u32 cap) {
  checked.push_back(pFolder);
  const std::string folder(pFolder);
  if (folder.find("a-refused") == std::string::npos)
    return 1;
  bool hasHud = false;
  for (gtasamf_u32 i = 0; i < count; ++i)
    hasHud |= std::string(pFiles[i]).find("hud.txd") != std::string::npos;
  std::snprintf(pReason, cap, "%s", hasHud ? "mixed disc files" : "no hud");
  return 0;
}

// a VER2 archive with one entry, infernus.txd at sector 1 (one sector)
std::string Img() {
  std::string out = "VER2";
  auto u32 = [&](gtasamf_u32 v) {
    for (int i = 0; i < 4; ++i)
      out.push_back(char((v >> (8 * i)) & 0xff));
  };
  u32(1);
  u32(1);
  out.push_back(1);
  out.push_back(0);
  out.push_back(0);
  out.push_back(0);
  char name[24] = "infernus.txd";
  out.append(name, 24);
  out.resize(2 * 2048, 'g');
  return out;
}
} // namespace fake_streaming

int RunResources() {
  namespace fs = std::filesystem;
#if defined(_WIN32)
  const fs::path base = fs::path(exe_dir());
#else
  const fs::path base = fs::path(g_user_dir);
#endif
  std::error_code ec;
  fs::create_directories(base / "game" / "models", ec);
  std::ofstream(base / "game" / "models" / "gta3.img", std::ios::binary)
      << fake_streaming::Img(); // lower case on disk
  fs::create_directories(
      base / "game" / "resourcepacks" / "p" / "models" / "gta3.img", ec);
  std::ofstream(base / "game" / "resourcepacks" / "p" / "models" / "gta3.img" /
                    "infernus.txd",
                std::ios::binary)
      << std::string(5000, 'X'); // three sectors
  std::ofstream(base / "game" / "resourcepacks" / "p" / "models" / "hud.txd",
                std::ios::binary)
      << "hud";
  std::ofstream(base / "game" / "resourcepacks" / "p" / "loader.txt")
      << "IDE DATA/MAPS/extra.ide\n";
  std::ofstream(base / "game" / "resourcepacks" / "p" / "extra.ide")
      << "txdp\nend\n";
  // spec 009: the game's gta.dat, and a pack the host refuses (sorted first:
  // it would win if it were used)
  fs::create_directories(base / "game" / "data", ec);
  std::ofstream(base / "game" / "data" / "gta.dat", std::ios::binary)
      << "IDE DATA\\VEHICLES.IDE\nIPL DATA\\MAPS\\A.IPL\n";
  fs::create_directories(
      base / "game" / "resourcepacks" / "a-refused" / "models", ec);
  std::ofstream(base / "game" / "resourcepacks" / "a-refused" / "models" /
                    "hud.txd",
                std::ios::binary)
      << "refused";
  const std::string gameDir = (base / "game").string();

  using namespace fake_streaming;
  gtasamf_embed_resources r;
  std::memset(&r, 0, sizeof r);
  r.struct_size = sizeof r;
  r.calls = GTASAMF_EMBED_RES_LOOSE | GTASAMF_EMBED_RES_SOUNDS;
  r.game_dir = gameDir.c_str();
  r.archive_count = &ArchiveCount;
  r.archive_name = &ArchiveName;
  r.archive_handle = &ArchiveHandle;
  r.slot_count = &SlotCount;
  r.slot_get = &SlotGet;
  r.slot_set = &SlotSet;
  r.slot_set_next_on_cd = &SlotSetNext;
  r.buffer_sectors = &BufferSectors;
  r.buffer_grow = &BufferGrow;
  r.slot_for_name = &SlotForName;
  r.cd_complete = &CdComplete;
  r.load_ide = &LoadIde;
  r.check_entry = &CheckEntry;
  gtasamf_embed_game g;
  std::memset(&g, 0, sizeof g);
  g.struct_size = sizeof g;
  g.resources = &r;
  gtasamf_embed_host h = Host();
  h.game = &g;

  char out[1024];
  Check(gtasamf_embed_open_path("models\\hud.txd", "rb", out, sizeof out) == 0,
        "before start: nothing served");
  Check(gtasamf_embed_data_source("DATA\\GTA.DAT", 0, 0, 0) == -1,
        "before start: no data source");
  Check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_cd_directories_begin();
  Check(ides == 0, "load_ide isn't called (spec 009: the generated gta.dat)");
  Check(checked.size() == 2, "check_entry ran once per enabled entry");
  Check(gtasamf_embed_open_path("DATA\\GTA.DAT", "r", out, sizeof out) == 1,
        "gta.dat is the generated one");
  {
    std::ifstream dat(out, std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(dat),
                           std::istreambuf_iterator<char>()};
    Check(text == "IDE DATA\\VEHICLES.IDE\nIDE DATA\\GTASAMF\\extra.ide\n"
                  "IPL DATA\\MAPS\\A.IPL\n",
          "the pack's IDE line after the game's IDE lines: " + text);
  }
  Check(gtasamf_embed_open_path("DATA\\GTASAMF\\extra.ide", "rb", out,
                                sizeof out) == 1 &&
            std::string(out).find("extra.ide") != std::string::npos,
        "the IDE line's file is the pack's");
  {
    gtasamf_embed_entry entries[4];
    std::memset(entries, 0, sizeof entries);
    for (gtasamf_embed_entry &e : entries)
      e.struct_size = sizeof e;
    Check(gtasamf_embed_entries(entries, 4) == 1 &&
              std::string(entries[0].id) == "p" &&
              std::string(entries[0].folder).find("resourcepacks") !=
                  std::string::npos,
          "the entries in use: the refused one isn't");
    const char *ids[4] = {};
    gtasamf_u32 count = 0;
    Check(gtasamf_embed_data_source("DATA\\GTA.DAT", ids, 4, &count) == 2 &&
              count == 1 && std::string(ids[0]) == "p",
          "gta.dat's source: generated, from p's loader line");
    Check(gtasamf_embed_data_source("timecyc.dat", ids, 4, &count) == -1,
          "a data file nobody has: unknown");
  }
  gtasamf_embed_cd_directory_loaded(0);
  gtasamf_embed_cd_directories_done();
  Check(slots[2].m_Size == 3 && slots[2].m_Posn == 1 && slots[2].m_Image == 0,
        "the entry keeps its place, three sectors");
  Check(buffer >= 3, "the streaming buffer grew for it");

  std::vector<char> buf(3 * 2048, 'z');
  gtasamf_i32 result = -1;
  Check(gtasamf_embed_cd_read(0, buf.data(), (3u << 24) | 1u, 3) == 1,
        "a read at the entry's position is the core's");
  gtasamf_i32 busy = gtasamf_embed_cd_busy(0);
  Check(
      busy == 1 || busy == 0,
      "the channel is the core's while its read goes on or waits to be taken");
  Check(gtasamf_embed_cd_busy(1) == -1, "another channel isn't");
  Check(gtasamf_embed_cd_sync(0, &result) == 1 && result == 0,
        "sync waits for it: done");
  Check(buf[0] == 'X' && buf[4999] == 'X' && buf[5000] == 0 &&
            buf[3 * 2048 - 1] == 0,
        "the pack's file, zero-padded");
  Check(completions == 1 && completion_errors == 0,
        "cd_complete told the host");
  Check(gtasamf_embed_cd_status(0, &result) == 0,
        "the channel is the game's again");
  Check(gtasamf_embed_cd_busy(0) == -1,
        "and isn't the core's once its result is taken");
  Check(gtasamf_embed_cd_read(0, buf.data(), (3u << 24) | 7u, 1) == 0,
        "another position is the game's");
  gtasamf_i32 size = 0;
  Check(gtasamf_embed_request_file_size((3u << 24) | 1u, 0, &size) == 0 ||
            size == 3,
        "request_file_size answers sizes only");

  Check(gtasamf_embed_open_path("models\\hud.txd", "rb", out, sizeof out) ==
                1 &&
            std::string(out).find("hud.txd") != std::string::npos &&
            std::string(out).find("resourcepacks") != std::string::npos,
        "a loose file opens the pack's");
  Check(gtasamf_embed_open_path("models\\fonts.txd", "rb", out, sizeof out) ==
            0,
        "a file no pack has is the game's");
  Check(gtasamf_embed_open_path("models\\hud.txd", "rb", out, 4) == 0,
        "a path that doesn't fit isn't half-written");
  const gtasamf_i16 *pPcm = 0;
  gtasamf_u32 samples = 0, rate = 0;
  gtasamf_i32 loop = 0;
  Check(gtasamf_embed_sound(0, 0, -1, &pPcm, &samples, &rate, &loop) == 0,
        "no pack sound: the game's");
  Check(gtasamf_embed_track(0, out, sizeof out) == 0,
        "tracks aren't called by this host: none");
  // since 0.7: what a load hid (no installed entry has it)
  gtasamf_embed_missing_begin();
  gtasamf_embed_missing_report("vehicle", "supergt2", "garage");
  gtasamf_embed_missing_report("vehicle", 0, "garage"); // no name: ignored
  gtasamf_embed_stop();
  gtasamf_embed_missing_report("vehicle", "after", "stop"); // a no-op
  Check(gtasamf_embed_cd_read(0, buf.data(), (3u << 24) | 1u, 3) == 0,
        "after stop: the game's");

  auto ev = Session();
  Check(Has(ev, "PACKS: state=available"), "PACKS logged");
  for (auto &e : ev)
    if (e.rfind("PACKS:", 0) == 0)
      Check(e.find("kinds=archives,loose,sounds,data,ipl") !=
                    std::string::npos &&
                e.find("tracks:not-called") != std::string::npos,
            e);
  Check(Has(ev, "PACK_FOUND: id=p kind=pack"), "the pack found");
  Check(Has(ev, "PACK_REFUSED: id=a-refused reason=\"mixed disc files\""),
        "the refused entry and the host's reason logged");
  Check(Has(ev, "SAVE_MISSING: kind=\"vehicle\" name=\"supergt2\" "
                "where=\"garage\" last=none"),
        "a hidden item logged, its last provider unknown");
  Check(!Has(ev, "name=\"after\""), "nothing reported after stop");
  Check(Has(ev, "PACK_ARCHIVES: overridden=1"), "one archive entry overridden");
  Check(Has(ev, "PACK_AUDIO: banks=0 tracks=0 cache=none"),
        "the sounds kind read the (absent) lookup files");
  if (g_failures)
    Dump(ev);
  return 0;
}

} // namespace

int main(int argc, char **argv) {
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

  if (c == "ready")
    RunReady();
  else if (c == "rotation")
    RunRotation();
  else if (c == "restart")
    RunRestart();
  else if (c == "unknown_product")
    RunRefused("other", "unknown product 'other'");
  else if (c == "refused_identity")
    RunRefused("sa_modern", "incomplete identity: missing revision");
  else if (c == "fault")
    RunFault("(exception: test fault)");
  else if (c == "host_log")
    RunHostLog();
  else if (c == "host_log_v1")
    RunHostLogV1();
  else if (c == "ui")
    RunUi();
  else if (c == "ui_none")
    RunUiNone();
  else if (c == "mods")
    RunMods();
  else if (c == "embed_game")
    RunEmbedGame();
  else if (c == "resources")
    RunResources();
#if !defined(_WIN32)
  else if (c == "no_user_dir")
    RunNoUserDir();
  else if (c == "host_log_no_file")
    RunHostLogNoFile();
#else
  else if (c == "fault_seh")
    RunFault("(seh 0x");
  else if (c == "duplicate_before")
    run_duplicate(true);
  else if (c == "duplicate_after")
    run_duplicate(false);
  else if (c == "mutex_held")
    run_mutex_held();
#endif
  else {
    std::printf("unknown case %s\n", c.c_str());
    return 2;
  }
  std::printf("%s: %s (%d failure(s))\n", c.c_str(),
              g_failures ? "FAILED" : "ok", g_failures);
  return g_failures ? 1 : 0;
}
