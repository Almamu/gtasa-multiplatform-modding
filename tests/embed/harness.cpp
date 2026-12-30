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

void check(bool ok, const std::string &what) {
  if (!ok) {
    std::printf("FAIL: %s\n", what.c_str());
    ++g_failures;
  }
}

// "EVENT: message" of each line, without the timestamp, level and component.
std::vector<std::string> read_events(const std::string &file) {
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

std::vector<std::string> session() {
  return read_events(g_log_dir + "/session.log");
}

bool has(const std::vector<std::string> &ev, const std::string &prefix) {
  for (auto &e : ev)
    if (e.rfind(prefix, 0) == 0)
      return true;
  return false;
}

int count(const std::vector<std::string> &ev, const std::string &prefix) {
  int n = 0;
  for (auto &e : ev)
    n += e.rfind(prefix, 0) == 0;
  return n;
}

// Each prefix appears, in this order.
void expect_order(const std::vector<std::string> &ev,
                  const std::vector<std::string> &prefixes) {
  std::size_t at = 0;
  for (auto &p : prefixes) {
    while (at < ev.size() && ev[at].rfind(p, 0) != 0)
      ++at;
    check(at < ev.size(), "in order: " + p);
    if (at < ev.size())
      ++at;
  }
}

void dump(const std::vector<std::string> &ev) {
  for (auto &e : ev)
    std::printf("  | %s\n", e.c_str());
}

std::string g_user_dir;

gtasamf_embed_host host(const char *product = "sa_modern",
                        const char *user_dir = nullptr) {
  gtasamf_embed_host h{};
  h.struct_size = sizeof(h);
  h.product = product;
  h.version = "v0.0.0-test";
  h.revision = "0123abc";
  h.user_dir = user_dir ? user_dir : g_user_dir.c_str();
  return h;
}

std::string target() {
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

void expect_ready_session(const std::vector<std::string> &ev) {
  expect_order(
      ev,
      {"SESSION_START: loader=", "HANDSHAKE: loader_abi=1.2 core_abi=1.2",
       "CORE_START: core=",
       "BUILD_DETECTED: source=declared product=sa_modern version=v0.0.0-test "
       "revision=0123abc target=" +
           target() + " class=supported",
       "STARTUP_OUTCOME: ready", "STARTUP_RESULT: code=0 (ready)"});
  check(has(ev, "SESSION_START: loader=") &&
            ev[0].find("entrypoint=embedded target=" + target()) !=
                std::string::npos,
        "SESSION_START names the embedded entrypoint and target");
}

int run_ready() {
  gtasamf_embed_host h = host();
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_stop();
  gtasamf_embed_stop();
  auto ev = session();
  expect_ready_session(ev);
  check(count(ev, "SHUTDOWN: state=ready") == 1, "one SHUTDOWN: state=ready");
  if (g_failures)
    dump(ev);
  return 0;
}

int run_rotation() {
  auto before = session(); // the previous run's session
  run_ready();
  auto prev = read_events(g_log_dir + "/session.prev.log");
  check(!before.empty() && prev == before,
        "session.prev.log holds the previous session");
  return 0;
}

int run_restart() {
  gtasamf_embed_host h = host();
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "first start ready");
  auto n = session().size();
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY,
        "second start returns the first result");
  check(session().size() == n, "second start logs nothing");
  gtasamf_embed_stop();
  return 0;
}

int run_refused(const char *product, const char *reason) {
  gtasamf_embed_host h = host(product);
  check(gtasamf_embed_start(&h) == GTASAMF_START_REFUSED,
        "start returns refused");
  gtasamf_embed_stop();
  auto ev = session();
  check(has(ev,
            std::string("STARTUP_OUTCOME: refused reason=\"") + reason + "\""),
        std::string("refused because ") + reason);
  check(has(ev, "STARTUP_RESULT: code=1 (refused)"), "STARTUP_RESULT code=1");
  check(count(ev, "SHUTDOWN: state=refused") == 1, "SHUTDOWN: state=refused");
  if (g_failures)
    dump(ev);
  return 0;
}

int run_fault(const char *what) {
  gtasamf_embed_host h = host();
  check(gtasamf_embed_start(&h) == GTASAMF_START_FAILED,
        "start returns failed");
  gtasamf_embed_stop();
  auto ev = session();
  check(
      has(ev, std::string("STARTUP_OUTCOME: failed reason=\"internal fault ") +
                  what),
      std::string("failed with internal fault ") + what);
  check(count(ev, "SHUTDOWN: state=failed") == 1, "SHUTDOWN: state=failed");
  if (g_failures)
    dump(ev);
  std::printf("alive\n");
  return 0;
}

// gtasamf#4: the host's logger gets every line of the session, as session.log
// has it.
std::vector<std::string> g_host_lines;
std::vector<int> g_host_levels;
void *g_host_user = nullptr;

void GTASAMF_CDECL host_log(void *user, gtasamf_i32 level, const char *line) {
  g_host_user = user;
  g_host_levels.push_back(level);
  g_host_lines.push_back(line);
}

std::vector<std::string> raw_lines(const std::string &file) {
  std::vector<std::string> out;
  std::ifstream in(file, std::ios::binary);
  std::string line;
  while (std::getline(in, line)) {
    check(!line.empty() && line.back() == '\r',
          "session.log lines end in CRLF");
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    out.push_back(line);
  }
  return out;
}

int run_host_log() {
  int user = 0;
  gtasamf_embed_host h = host();
  h.log = &host_log;
  h.log_user = &user;
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_stop();
  std::size_t n = g_host_lines.size();
  gtasamf_embed_stop();
  check(g_host_lines.size() == n, "nothing after stop");
  auto file = raw_lines(g_log_dir + "/session.log");
  check(!file.empty() && g_host_lines == file,
        "the host's logger got session.log's lines");
  check(g_host_user == &user, "log_user is passed back");
  check(g_host_levels.size() == n && n > 0 &&
            g_host_levels[0] == GTASAMF_LOG_INFO,
        "levels are passed");
  expect_ready_session(session());
  if (g_failures) {
    dump(session());
    for (auto &l : g_host_lines)
      std::printf("  host| %s\n", l.c_str());
  }
  return 0;
}

// A host built with the 0.2 header passes the smaller struct: no logger is read
// past it.
int run_host_log_v1() {
  gtasamf_embed_host h = host();
  h.struct_size = GTASAMF_EMBED_HOST_V1_SIZE;
  h.log = &host_log;
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_stop();
  check(g_host_lines.empty(), "a V1 host's logger field is never read");
  expect_ready_session(session());
  return 0;
}

#if !defined(_WIN32)
int run_host_log_no_file() {
  gtasamf_embed_host h = host();
  h.user_dir = nullptr;
  h.log = &host_log;
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY,
        "start without user_dir is ready");
  gtasamf_embed_stop();
  check(!g_host_lines.empty(), "the host got the lines");
  std::vector<std::string> ev;
  for (auto &l : g_host_lines) {
    auto b = l.find("] ");
    ev.push_back(b == std::string::npos ? l : l.substr(b + 2));
  }
  expect_ready_session(ev);
  check(count(ev, "SHUTDOWN: state=ready") == 1, "the host got SHUTDOWN");
  return 0;
}

int run_no_user_dir() {
  gtasamf_embed_host h = host();
  h.user_dir = nullptr;
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY,
        "start without user_dir is ready");
  gtasamf_embed_stop();
  struct stat st;
  check(stat((g_user_dir + "/gtasamf").c_str(), &st) != 0,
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
  check(m != nullptr, "note_dll.dll loads");
}

int run_duplicate(bool before) {
  if (before)
    load_note_dll();
  gtasamf_embed_host h = host();
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "embedded start ready");
  if (!before)
    load_note_dll();
  gtasamf_embed_stop();
  auto ev = session();
  check(count(ev, "SESSION_START:") == 1, "one session");
  check(count(ev, "DUPLICATE: entrypoint=asi path=") == 1,
        "one DUPLICATE from the asi");
  check(
      has(ev, "DUPLICATE: entrypoint=asi path=") &&
          [&] {
            for (auto &e : ev)
              if (e.rfind("DUPLICATE:", 0) == 0)
                return e.find("note_dll.dll action=\"ignored: the game embeds "
                              "gtasamf\"") != std::string::npos;
            return false;
          }(),
      "DUPLICATE names the dll and the action");
  if (before)
    expect_order(ev, {"SESSION_START:", "DUPLICATE: entrypoint=asi",
                      "STARTUP_OUTCOME: ready"});
  else
    expect_order(ev, {"SESSION_START:", "STARTUP_RESULT: code=0",
                      "DUPLICATE: entrypoint=asi"});
  if (g_failures)
    dump(ev);
  return 0;
}

int run_mutex_held() {
  std::wstring name =
      L"Local\\gtasamf.loader." + std::to_wstring(GetCurrentProcessId());
  HANDLE m = CreateMutexW(nullptr, FALSE, name.c_str());
  check(m != nullptr, "test mutex created");
  gtasamf_embed_host h = host();
  check(gtasamf_embed_start(&h) == GTASAMF_START_REFUSED,
        "start refused: session held");
  gtasamf_embed_stop();
  auto ev = session();
  check(count(ev, "DUPLICATE: entrypoint=embedded") == 1,
        "DUPLICATE: entrypoint=embedded");
  check(count(ev, "SESSION_START:") == 0, "no session started");
  if (g_failures)
    dump(ev);
  return 0;
}
#endif

// ---- 005 T025: the UI through the embed API
// ------------------------------------------------

std::vector<unsigned char> g_pixels;
int g_draws = 0, g_rasters = 0;
void *fake_create(int w, int h, int, int) {
  ++g_rasters;
  g_pixels.assign(static_cast<std::size_t>(w) * h * 4, 0);
  return &g_pixels;
}
unsigned char *fake_lock(void *, int, int) { return g_pixels.data(); }
void fake_unlock(void *) {}
void fake_destroy(void *) {}
int fake_stride(void *) { return 0; }
int fake_set(int, void *) { return 1; }
int fake_draw(int, void *, int, unsigned short *, int) { return ++g_draws, 1; }
float fake_one() { return 1.0f; }
void fake_write(void *, float, float, float, float, gtasamf_u32, float, float) {
}

gtasamf_embed_rw fake_rw() {
  gtasamf_embed_rw rw{};
  rw.struct_size = sizeof(rw);
  rw.raster_create = &fake_create;
  rw.raster_lock = &fake_lock;
  rw.raster_unlock = &fake_unlock;
  rw.raster_destroy = &fake_destroy;
  rw.raster_stride = &fake_stride;
  rw.render_state_set = &fake_set;
  rw.im2d_render_indexed = &fake_draw;
  rw.near_screen_z = &fake_one;
  rw.recip_near_z = &fake_one;
  rw.vertex_size = 28;
  rw.write_vertex = &fake_write;
  rw.raster_format = 0x500;
  return rw;
}

// CPad's four states (CKeyboardState 0x270 bytes, CMouseControllerState 20), as
// the game has them
struct Pads {
  std::vector<unsigned char> kb = std::vector<unsigned char>(0x270),
                             old_kb = kb;
  std::vector<unsigned char> mouse = std::vector<unsigned char>(20),
                             old_mouse = mouse;
  // one game frame: CPad::UpdatePads (old = last new), then the call; returns
  // its result
  int update(bool f10) {
    old_kb = kb;
    old_mouse = mouse;
    kb[18] = f10 ? 0xff : 0;   // kFunc[9], F10
    kb[0x18 + 2 * 'W'] = 0xff; // a key held, which a swallow must hide
    return gtasamf_embed_after_update_pads(kb.data(), old_kb.data(),
                                           mouse.data(), old_mouse.data(), 640,
                                           480, 100, 100);
  }
};

int run_ui() {
  Pads p;
  check(p.update(false) == 0, "before start: no-op");
  gtasamf_embed_after_draw_menu(1, 9);
  check(g_draws == 0, "before start: nothing drawn");

  gtasamf_embed_rw rw = fake_rw();
  gtasamf_embed_host h = host();
  h.rw = &rw;
  gtasamf_embed_menu_area(80, 0, 480, 480); // before start: a no-op
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_menu_area(80, 0, 480, 480); // the menu in a box in the middle
  for (int i = 0; i < 3; ++i) {
    check(p.update(false) == 0, "closed: the game keeps its input");
    gtasamf_embed_after_draw_menu(1, 9);
  }
  check(g_draws > 0, "the notice is drawn through the host's Im2D");
  check(g_rasters == 1, "one raster: the font atlas");
  check(p.update(true) == 1, "F10 in the menu: swallowed (opens)");
  gtasamf_embed_after_draw_menu(1, 9);
  check(p.update(false) == 1, "open: swallowed");
  check(p.kb == p.old_kb, "swallowed: new keyboard = old");
  gtasamf_embed_after_draw_menu(1, 9);
  p.update(false);
  gtasamf_embed_after_draw_menu(0, 9); // the menu closed
  p.update(false);
  gtasamf_embed_stop();
  const int draws = g_draws;
  check(p.update(true) == 0, "after stop: no-op");
  gtasamf_embed_after_draw_menu(1, 9);
  check(g_draws == draws, "after stop: nothing drawn");

  auto ev = session();
  expect_ready_session(ev);
  expect_order(
      ev,
      {"BUILD_DETECTED:", "UI: state=available renderer=rw-im2d label=",
       "STARTUP_OUTCOME: ready", "UI_OPEN: by=key", "UI_CLOSE: by=menu-closed",
       "UI_STATS: menu_frames=5 notice_frames=5 ui_frames=2 ",
       "SHUTDOWN: state=ready"});
  if (g_failures)
    dump(ev);
  return 0;
}

int run_ui_none() {
  Pads p;
  gtasamf_embed_host h = host(); // rw NULL
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_after_draw_menu(1, 9);
  check(p.update(true) == 0, "no table: no-op");
  gtasamf_embed_after_draw_menu(1, 9);
  gtasamf_embed_stop();
  auto ev = session();
  expect_order(ev, {"UI: state=unavailable reason=rw-table-missing",
                    "STARTUP_OUTCOME: ready"});
  check(count(ev, "UI_OPEN") == 0, "never opens");
  check(g_draws == 0, "nothing drawn");
  if (g_failures)
    dump(ev);
  return 0;
}

// 006 T030: the mods' lifecycle through the embed calls
// (contracts/embed-game.md "Lifecycle"): the test and conformance mods in the
// mods folder, a game of 5 frames, its end, and the stop. Without a game table
// every capability is unavailable, so the conformance mods check plausibility
// only.
int run_mods() {
  namespace fs = std::filesystem;
#if defined(_WIN32)
  const fs::path mods = fs::path(exe_dir()) / "mods";
#else
  const fs::path mods = fs::path(g_user_dir) / "mods";
#endif
  const char *ids[] = {"conformance-c",   "conformance-cpp",  "conformance-js",
                       "conformance-lua", "conformance-rust", "test-lifecycle"};
  std::error_code ec;
  fs::remove_all(mods, ec);
  fs::create_directories(mods);
  for (const char *id : ids)
    fs::copy(fs::path(GTASAMF_TEST_MODS_DIR) / id, mods / id,
             fs::copy_options::recursive);

  gtasamf_embed_frame(); // before start: no-ops
  gtasamf_embed_game_end();
  gtasamf_embed_host h = host();
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  for (int i = 0; i < 5; ++i)
    gtasamf_embed_frame();
  gtasamf_embed_game_end();
  gtasamf_embed_game_end(); // once only
  gtasamf_embed_stop();
  gtasamf_embed_frame(); // after stop: a no-op

  auto ev = session();
  expect_ready_session(ev);
  expect_order(
      ev, {"MODS: state=available runtime=wamr-2.4.6 api=1.1 "
           "languages=c,cpp,rust,lua-5.5.1,"
           "quickjs-ng-0.19.0 dev_mode=off folder=",
           "MOD_CAPABILITY: player=unavailable", "MOD_FOUND: id=conformance-c ",
           "MOD_LOADED: id=conformance-c ", "STARTUP_OUTCOME: ready",
           "MOD_LOG: id=test-lifecycle on_game_start mid_game=0 running=1",
           "MOD_LOG: id=test-lifecycle on_game_end frames=5",
           "MOD_UNLOADED: id=conformance-c",
           "MOD_STATS: id=conformance-c frames=5 ", "SHUTDOWN: state=ready"});
  check(has(ev, "MODS: state=available") && count(ev, "MOD_FOUND:") == 6,
        "six mods found");
  check(count(ev, "MOD_LOADED:") == 6, "six mods loaded");
  check(count(ev, "MOD_FAULT:") == 0, "no faults");
  check(count(ev, "MOD_LOG: id=test-lifecycle on_game_end") == 1,
        "one game end");
  for (const char *id : ids) {
    if (std::string(id) == "test-lifecycle")
      continue;
    check(has(ev, "MOD_LOG: id=" + std::string(id) + " DONE " + id + " pass="),
          std::string(id) + " finished");
    for (auto &e : ev)
      if (e.rfind("MOD_LOG: id=" + std::string(id) + " DONE", 0) == 0)
        check(e.find(" fail=0") != std::string::npos, e);
    check(count(ev, "MOD_LOG: id=" + std::string(id) + " FAIL") == 0,
          std::string(id) + " has no failures");
  }
  if (g_failures)
    dump(ev);
  return 0;
}

// 006 T047: the host's game table (contracts/embed-game.md) with the
// conformance known state; the C conformance mod checks every capability
// strictly through it, and the gang policy and the after-HUD call reach the
// game.
namespace fake_game {
int blips = 0, help = 0;
int position(gtasamf_cvector *p) {
  p->x = KS_POS_X;
  p->y = KS_POS_Y;
  p->z = KS_POS_Z;
  return 1;
}
int status(float *h, float *a, gtasamf_i32 *m, gtasamf_i32 *w) {
  *h = KS_HEALTH;
  *a = KS_ARMOUR;
  *m = KS_MONEY;
  *w = KS_WANTED;
  return 1;
}
gtasamf_i32 vehicle() { return KS_VEHICLE; }
int global(gtasamf_i32 i, gtasamf_i32 *out) {
  float f = KS_GLOBAL_F32;
  if (i == KS_GLOBAL_I32_INDEX)
    *out = KS_GLOBAL_I32;
  else if (i == KS_GLOBAL_F32_INDEX)
    std::memcpy(out, &f, 4);
  else
    return 0;
  return 1;
}
int stat(gtasamf_i32 id, float *out) {
  if (id != KS_STAT_ID)
    return 0;
  *out = KS_STAT;
  return 1;
}
gtasamf_i32 zones() { return KS_ZONES; }
int zone(gtasamf_i32 z, float c[2], gtasamf_u8 d[10], gtasamf_i32 *owner) {
  if (z < 0 || z >= KS_ZONES)
    return 0;
  std::memset(d, 0, 10);
  c[0] = z == 0 ? KS_ZONE0_X : 0;
  c[1] = z == 0 ? KS_ZONE0_Y : 0;
  *owner = z == 0 ? KS_ZONE0_OWNER : -1;
  if (z == 0)
    d[KS_ZONE0_OWNER] = KS_ZONE0_GROVE_DENSITY;
  return 1;
}
gtasamf_i32 count(gtasamf_i32 kind) { return kind == 0 ? KS_TAGS : 0; }
int get(gtasamf_i32 kind, gtasamf_i32 i, gtasamf_cvector *p,
        gtasamf_i32 *done) {
  if (kind != 0 || i < 0 || i >= KS_TAGS)
    return 0;
  p->x = i == 0 ? KS_TAG0_X : 2;
  p->y = p->z = 0;
  *done = i == 0;
  return 1;
}
gtasamf_i32 blip_add(const gtasamf_cvector *, gtasamf_i32, gtasamf_u32) {
  return ++blips;
}
void blip_move(gtasamf_i32, const gtasamf_cvector *) {}
void blip_visible(gtasamf_i32, gtasamf_i32) {}
void blip_remove(gtasamf_i32) { --blips; }
void help_message(const char *) { ++help; }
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
const gtasamf_u8 colours[10] = {0};
char gxt[] = "text";
gtasamf_bool8 GTASAMF_CDECL on_mission() { return 0; }
void GTASAMF_CDECL init_sequence(gtasamf_i32) {}
gtasamf_i32 GTASAMF_CDECL sequence(gtasamf_i32 e) { return e; }
float GTASAMF_CDECL zone_distance(gtasamf_czone *, gtasamf_czone *) {
  return 0;
}
gtasamf_cvector GTASAMF_CDECL player_coors(gtasamf_i32) {
  gtasamf_cvector v = {KS_POS_X, KS_POS_Y, KS_POS_Z};
  return v;
}
gtasamf_czone_info *GTASAMF_CDECL zone_info_at(const gtasamf_cvector *,
                                               gtasamf_czone **z) {
  *z = (gtasamf_czone *)gw_zones;
  return (gtasamf_czone_info *)gw_zone_infos;
}
gtasamf_bool8 GTASAMF_CDECL can_start(gtasamf_czone_info *) { return 1; }
float GTASAMF_CDECL get_stat_value(gtasamf_u16) { return 0; }
void GTASAMF_CDECL set_stat_value(gtasamf_u16, float) {}
char *GTASAMF_CDECL text_get(const char *) { return gxt; }
void GTASAMF_CDECL add_message(char *, gtasamf_u32, gtasamf_u16,
                               gtasamf_bool8) {}
void GTASAMF_CDECL add_brief(char *, gtasamf_i32, gtasamf_i32, gtasamf_i32,
                             gtasamf_i32, gtasamf_i32, gtasamf_i32, char *) {}
void GTASAMF_CDECL clear_streets() {}
void GTASAMF_CDECL tell_gang(gtasamf_i32) {}

gtasamf_embed_gang_wars gang_wars_table() {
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
  w.gaGangColoursR = w.gaGangColoursG = w.gaGangColoursB = colours;
  w.m_snTimeInMilliseconds = &time_ms;
  w.IsPlayerOnAMission = &on_mission;
  w.InitSequence = &init_sequence;
  w.FindSequenceElement = &sequence;
  w.Calc2DDistanceBetween2Zones = &zone_distance;
  w.FindPlayerCoors = &player_coors;
  w.GetZoneInfo = &zone_info_at;
  w.CanPlayerStartAGangWarHere = &can_start;
  w.GetStatValue = &get_stat_value;
  w.SetStatValue = &set_stat_value;
  w.text_get = &text_get;
  w.AddMessage = &add_message;
  w.AddToPreviousBriefArray = &add_brief;
  w.ClearTheStreets = &clear_streets;
  w.TellGangMembersTo = &tell_gang;
  return w;
}
} // namespace fake_game

int run_embed_game() {
  namespace fs = std::filesystem;
#if defined(_WIN32)
  const fs::path base = fs::path(exe_dir());
#else
  const fs::path base = fs::path(g_user_dir);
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
  g.player_position = &position;
  g.player_status = &status;
  g.player_vehicle_model = &vehicle;
  g.script_global = &global;
  g.stat_get = &stat;
  g.zone_count = &zones;
  g.zone_info = &zone;
  g.collectible_count = &count;
  g.collectible_get = &get;
  g.blip_add = &fake_game::blip_add;
  g.blip_move = &fake_game::blip_move;
  g.blip_always_visible = &blip_visible;
  g.blip_remove = &fake_game::blip_remove;
  g.help_message = &help_message;
  gtasamf_embed_gang_wars gw = gang_wars_table();
  g.gang_wars = &gw;
  gtasamf_embed_host h = host();
  h.game = &g;

  gtasamf_i32 picked = 0;
  check(gtasamf_embed_pick_zone_to_attack(&picked) == 0,
        "before start: the game's own functions run");
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  // the mod set a policy in on_loaded: gtasamf's versions run instead of the
  // game's
  check(gtasamf_embed_pick_zone_to_attack(&picked) == 1,
        "a policy: gtasamf runs PickZoneToAttack");
  check(gtasamf_embed_fill_zones_with_gang_colours(0) == 1,
        "and FillZonesWithGangColours");
  check(gtasamf_embed_update_territory_under_control_percentage() == 1,
        "and the territory count");
  check(gtasamf_embed_add_kill_to_provocation(7) == 1 && provocation == 1.0f,
        "a Ballas kill provokes (PEDTYPE_GANG1)");
  for (int i = 0; i < 5; ++i) {
    gtasamf_embed_frame();
    gtasamf_embed_after_hud_draw(640, 480); // no UI table: a no-op
  }
  check(blips == 1, "the kept blip is in the game");
  check(help == 1, "the help message reached the game");
  gtasamf_embed_game_end();
  check(blips == 0, "blips go with the game");
  gtasamf_embed_stop();
  check(gtasamf_embed_fill_zones_with_gang_colours(0) == 0,
        "after stop: the game's own functions again");

  auto ev = session();
  expect_order(ev, {"MOD_CAPABILITY: player=available script_vars=available "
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
      check(e.find(" fail=1") != std::string::npos, e);
  check(count(ev, "MOD_LOG: id=conformance-c FAIL") == 1 &&
            has(ev, "MOD_LOG: id=conformance-c FAIL on_debug_action.count"),
        "no failures but the unpressed debug button");
  if (g_failures)
    dump(ev);
  return 0;
}

// --- 008: the resources table (contracts/embed-resources.md), driven through
// each core entry ---
namespace fake_streaming {
struct Slot {
  gtasamf_i32 image, status, next;
  gtasamf_u32 posn, size;
};
Slot slots[4] = {{0, 0, -1, 0, 0},
                 {0, 0, -1, 0, 0},
                 {0, 0, -1, 1, 1},
                 {0, 0, -1, 0, 0}}; // slot 2: infernus.txd
gtasamf_u32 buffer = 2;
int completions = 0, completion_errors = 0;
gtasamf_i32 archive_count() { return 1; }
const char *archive_name(gtasamf_i32) { return "MODELS\\GTA3.IMG"; }
gtasamf_u32 archive_handle(gtasamf_i32) { return 3; }
gtasamf_i32 slot_count() { return 4; }
void slot_get(gtasamf_i32 i, gtasamf_i32 *image, gtasamf_u32 *posn,
              gtasamf_u32 *size, gtasamf_i32 *status, gtasamf_i32 *next) {
  *image = slots[i].image;
  *posn = slots[i].posn;
  *size = slots[i].size;
  *status = slots[i].status;
  *next = slots[i].next;
}
void slot_set(gtasamf_i32 i, gtasamf_i32 image, gtasamf_u32 posn,
              gtasamf_u32 size) {
  slots[i].image = image;
  slots[i].posn = posn;
  slots[i].size = size;
}
void slot_set_next(gtasamf_i32 i, gtasamf_i32 next) { slots[i].next = next; }
gtasamf_u32 buffer_sectors() { return buffer; }
gtasamf_i32 buffer_grow(gtasamf_u32 s) {
  if (s > buffer)
    buffer = s;
  return 1;
}
gtasamf_i32 slot_for_name(const char *) { return -1; }
void cd_complete(gtasamf_i32, gtasamf_i32 error) {
  ++completions;
  completion_errors += error;
}
int ides = 0;
std::string last_ide;
void load_ide(const char *path) {
  ++ides;
  last_ide = path;
}

// a VER2 archive with one entry, infernus.txd at sector 1 (one sector)
std::string img() {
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

int run_resources() {
  namespace fs = std::filesystem;
#if defined(_WIN32)
  const fs::path base = fs::path(exe_dir());
#else
  const fs::path base = fs::path(g_user_dir);
#endif
  std::error_code ec;
  fs::create_directories(base / "game" / "models", ec);
  std::ofstream(base / "game" / "models" / "gta3.img", std::ios::binary)
      << fake_streaming::img(); // lower case on disk
  fs::create_directories(base / "resourcepacks" / "p" / "models" / "gta3.img",
                         ec);
  std::ofstream(base / "resourcepacks" / "p" / "models" / "gta3.img" /
                    "infernus.txd",
                std::ios::binary)
      << std::string(5000, 'X'); // three sectors
  std::ofstream(base / "resourcepacks" / "p" / "models" / "hud.txd",
                std::ios::binary)
      << "hud";
  std::ofstream(base / "resourcepacks" / "p" / "loader.txt")
      << "IDE DATA/MAPS/extra.ide\n";
  std::ofstream(base / "resourcepacks" / "p" / "extra.ide") << "txdp\nend\n";
  const std::string game_dir = (base / "game").string();

  using namespace fake_streaming;
  gtasamf_embed_resources r;
  std::memset(&r, 0, sizeof r);
  r.struct_size = sizeof r;
  r.calls = GTASAMF_EMBED_RES_LOOSE | GTASAMF_EMBED_RES_SOUNDS;
  r.game_dir = game_dir.c_str();
  r.archive_count = &archive_count;
  r.archive_name = &archive_name;
  r.archive_handle = &archive_handle;
  r.slot_count = &slot_count;
  r.slot_get = &slot_get;
  r.slot_set = &slot_set;
  r.slot_set_next_on_cd = &slot_set_next;
  r.buffer_sectors = &buffer_sectors;
  r.buffer_grow = &buffer_grow;
  r.slot_for_name = &slot_for_name;
  r.cd_complete = &cd_complete;
  r.load_ide = &load_ide;
  gtasamf_embed_game g;
  std::memset(&g, 0, sizeof g);
  g.struct_size = sizeof g;
  g.resources = &r;
  gtasamf_embed_host h = host();
  h.game = &g;

  char out[1024];
  check(gtasamf_embed_open_path("models\\hud.txd", "rb", out, sizeof out) == 0,
        "before start: nothing served");
  check(gtasamf_embed_start(&h) == GTASAMF_START_READY, "start returns ready");
  gtasamf_embed_cd_directories_begin();
  check(ides == 1 && last_ide.find("extra.ide") != std::string::npos,
        "the pack's IDE file went to the game's loader");
  gtasamf_embed_cd_directory_loaded(0);
  gtasamf_embed_cd_directories_done();
  check(slots[2].size == 3 && slots[2].posn == 1 && slots[2].image == 0,
        "the entry keeps its place, three sectors");
  check(buffer >= 3, "the streaming buffer grew for it");

  std::vector<char> buf(3 * 2048, 'z');
  gtasamf_i32 result = -1;
  check(gtasamf_embed_cd_read(0, buf.data(), (3u << 24) | 1u, 3) == 1,
        "a read at the entry's position is the core's");
  gtasamf_i32 busy = gtasamf_embed_cd_busy(0);
  check(
      busy == 1 || busy == 0,
      "the channel is the core's while its read goes on or waits to be taken");
  check(gtasamf_embed_cd_busy(1) == -1, "another channel isn't");
  check(gtasamf_embed_cd_sync(0, &result) == 1 && result == 0,
        "sync waits for it: done");
  check(buf[0] == 'X' && buf[4999] == 'X' && buf[5000] == 0 &&
            buf[3 * 2048 - 1] == 0,
        "the pack's file, zero-padded");
  check(completions == 1 && completion_errors == 0,
        "cd_complete told the host");
  check(gtasamf_embed_cd_status(0, &result) == 0,
        "the channel is the game's again");
  check(gtasamf_embed_cd_busy(0) == -1,
        "and isn't the core's once its result is taken");
  check(gtasamf_embed_cd_read(0, buf.data(), (3u << 24) | 7u, 1) == 0,
        "another position is the game's");
  gtasamf_i32 size = 0;
  check(gtasamf_embed_request_file_size((3u << 24) | 1u, 0, &size) == 0 ||
            size == 3,
        "request_file_size answers sizes only");

  check(gtasamf_embed_open_path("models\\hud.txd", "rb", out, sizeof out) ==
                1 &&
            std::string(out).find("hud.txd") != std::string::npos &&
            std::string(out).find("resourcepacks") != std::string::npos,
        "a loose file opens the pack's");
  check(gtasamf_embed_open_path("models\\fonts.txd", "rb", out, sizeof out) ==
            0,
        "a file no pack has is the game's");
  check(gtasamf_embed_open_path("models\\hud.txd", "rb", out, 4) == 0,
        "a path that doesn't fit isn't half-written");
  const gtasamf_i16 *pcm = 0;
  gtasamf_u32 samples = 0, rate = 0;
  gtasamf_i32 loop = 0;
  check(gtasamf_embed_sound(0, 0, -1, &pcm, &samples, &rate, &loop) == 0,
        "no pack sound: the game's");
  check(gtasamf_embed_track(0, out, sizeof out) == 0,
        "tracks aren't called by this host: none");
  gtasamf_embed_stop();
  check(gtasamf_embed_cd_read(0, buf.data(), (3u << 24) | 1u, 3) == 0,
        "after stop: the game's");

  auto ev = session();
  check(has(ev, "PACKS: state=available"), "PACKS logged");
  for (auto &e : ev)
    if (e.rfind("PACKS:", 0) == 0)
      check(e.find("kinds=archives,loose,sounds") != std::string::npos &&
                e.find("tracks:not-called") != std::string::npos,
            e);
  check(has(ev, "PACK_FOUND: id=p kind=pack"), "the pack found");
  check(has(ev, "PACK_ARCHIVES: overridden=1"), "one archive entry overridden");
  check(has(ev, "PACK_AUDIO: banks=0 tracks=0 cache=none"),
        "the sounds kind read the (absent) lookup files");
  if (g_failures)
    dump(ev);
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
    run_ready();
  else if (c == "rotation")
    run_rotation();
  else if (c == "restart")
    run_restart();
  else if (c == "unknown_product")
    run_refused("other", "unknown product 'other'");
  else if (c == "refused_identity")
    run_refused("sa_modern", "incomplete identity: missing revision");
  else if (c == "fault")
    run_fault("(exception: test fault)");
  else if (c == "host_log")
    run_host_log();
  else if (c == "host_log_v1")
    run_host_log_v1();
  else if (c == "ui")
    run_ui();
  else if (c == "ui_none")
    run_ui_none();
  else if (c == "mods")
    run_mods();
  else if (c == "embed_game")
    run_embed_game();
  else if (c == "resources")
    run_resources();
#if !defined(_WIN32)
  else if (c == "no_user_dir")
    run_no_user_dir();
  else if (c == "host_log_no_file")
    run_host_log_no_file();
#else
  else if (c == "fault_seh")
    run_fault("(seh 0x");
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
