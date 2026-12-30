#include "pc_ui.h"

#include <cstdint>
#include <cstring>
#include <windows.h>

#if defined(GTASAMF_TEST_UI_FAULT_PANELS)
#include "imgui.h"
#endif

namespace gtasamf::pc {
namespace {

// RenderWare 3.6 on PC (cdecl), by the symbols file
using RasterCreateFn = void *(__cdecl *)(int width, int height, int depth,
                                         int flags);
using RasterLockFn = unsigned char *(__cdecl *)(void *raster,
                                                unsigned char level, int mode);
using RasterUnlockFn = void *(__cdecl *)(void *raster);
using RasterDestroyFn = int(__cdecl *)(void *raster);
using StateSetFn = int(__cdecl *)(int state, void *value);
using StateGetFn = int(__cdecl *)(int state, void *value);
using Im2DIndexedFn = int(__cdecl *)(int prim, void *verts, int nverts,
                                     unsigned short *idx, int nidx);

RasterCreateFn g_create = nullptr;
RasterLockFn g_lock = nullptr;
RasterUnlockFn g_unlock = nullptr;
RasterDestroyFn g_destroy = nullptr;
unsigned char **g_engine =
    nullptr; // RwEngineInstance: null until RW is open, so read per call
float *g_near_z = nullptr;     // CSprite2d::NearScreenZ
float *g_recip_near = nullptr; // CSprite2d::RecipNearClip

// RwGlobals (RwEngineInstance): curCamera, curWorld, renderFrame, lightFrame,
// pad[2], then RwDevice {gammaCorrection, fpSystem, zBufferNear, zBufferFar,
// fpRenderStateSet, fpRenderStateGet, fpIm2DRenderLine, fpIm2DRenderTriangle,
// fpIm2DRenderPrimitive, fpIm2DRenderIndexedPrimitive, …}
constexpr std::size_t kDevice = 0x10;
constexpr std::size_t kStateSet = kDevice + 0x10;
constexpr std::size_t kStateGet = kDevice + 0x14;
constexpr std::size_t kIm2DIndexed = kDevice + 0x24;
constexpr std::size_t kRasterStride = 0x18; // RwRaster::stride, set by the lock

void *raster_create(int w, int h, int d, int f) { return g_create(w, h, d, f); }
unsigned char *raster_lock(void *r, int level, int mode) {
  return g_lock(r, static_cast<unsigned char>(level), mode);
}
void raster_unlock(void *r) { g_unlock(r); }
void raster_destroy(void *r) { g_destroy(r); }
int raster_stride(void *r) {
  std::int32_t s;
  std::memcpy(&s, static_cast<unsigned char *>(r) + kRasterStride, 4);
  return s;
}
template <typename Fn> Fn device(std::size_t off) {
  unsigned char *globals = *g_engine;
  Fn fn = nullptr;
  if (globals)
    std::memcpy(&fn, globals + off, sizeof fn);
  return fn;
}
int state_set(int s, void *v) {
  StateSetFn fn = device<StateSetFn>(kStateSet);
  return fn ? fn(s, v) : 0;
}
int state_get(int s, void *v) {
  StateGetFn fn = device<StateGetFn>(kStateGet);
  return fn ? fn(s, v) : 0;
}
int im2d(int p, void *v, int n, unsigned short *i, int ni) {
  Im2DIndexedFn fn = device<Im2DIndexedFn>(kIm2DIndexed);
  return fn ? fn(p, v, n, i, ni) : 0;
}
float near_z() { return *g_near_z; }
float recip_near() { return *g_recip_near; }

// RwIm2DVertex on PC = RwD3D9Vertex
struct D3D9Vertex {
  float x, y, z, rhw;
  std::uint32_t emissive;
  float u, v;
};
static_assert(sizeof(D3D9Vertex) == 28, "RwD3D9Vertex");
void write_vertex(void *dst, float x, float y, float z, float rhw,
                  std::uint32_t argb, float u, float v) {
  const D3D9Vertex vx{x, y, z, rhw, argb, u, v};
  std::memcpy(dst, &vx, sizeof vx);
}

template <typename T> T *at(const SymbolTable &table, const char *name) {
  const LookupResult r = table.lookup(name);
  return r.status == LookupStatus::Found
             ? reinterpret_cast<T *>(static_cast<std::uintptr_t>(r.address))
             : nullptr;
}

} // namespace

void PcUi::init(const SymbolTable &table, bool hooks_ok,
                const std::string &refused, const ui::UiInfo &info,
                ui::Ui::Log log, std::vector<HookLogLine> &lines) {
  log_ = std::move(log);
  if (!table.loaded()) {
    lines.push_back(
        {LogLevel::Warn, "UI", "state=unavailable reason=symbols-unavailable"});
    return;
  }
  if (!hooks_ok) {
    lines.push_back({LogLevel::Warn, "UI",
                     "state=unavailable reason=hook-refused " + refused});
    return;
  }

  struct Need {
    const char *name;
    void **out;
  };
  const Need needs[] = {
      {"RwRasterCreate", reinterpret_cast<void **>(&g_create)},
      {"RwRasterLock", reinterpret_cast<void **>(&g_lock)},
      {"RwRasterUnlock", reinterpret_cast<void **>(&g_unlock)},
      {"RwRasterDestroy", reinterpret_cast<void **>(&g_destroy)},
      {"RwEngineInstance", reinterpret_cast<void **>(&g_engine)},
      {GTASAMF_SYMBOL("CSprite2d::NearScreenZ", "?NearScreenZ@CSprite2d@@2MA"),
       reinterpret_cast<void **>(&g_near_z)},
      {GTASAMF_SYMBOL("CSprite2d::RecipNearClip",
                      "?RecipNearClip@CSprite2d@@2MA"),
       reinterpret_cast<void **>(&g_recip_near)},
      {GTASAMF_SYMBOL("RsGlobal", "?RsGlobal@@3URsGlobalType@@A"),
       reinterpret_cast<void **>(&rs_global_)},
      {GTASAMF_SYMBOL("FrontEndMenuManager",
                      "?FrontEndMenuManager@@3VCMenuManager@@A"),
       reinterpret_cast<void **>(&menu_)},
      {GTASAMF_SYMBOL("gGameState", "?gGameState@@3IA"),
       reinterpret_cast<void **>(&game_state_)},
      {GTASAMF_SYMBOL("CPad::NewKeyState",
                      "?NewKeyState@CPad@@2VCKeyboardState@@A"),
       reinterpret_cast<void **>(&new_kb_)},
      {GTASAMF_SYMBOL("CPad::OldKeyState",
                      "?OldKeyState@CPad@@2VCKeyboardState@@A"),
       reinterpret_cast<void **>(&old_kb_)},
      {GTASAMF_SYMBOL(
           "CPad::NewMouseControllerState",
           "?NewMouseControllerState@CPad@@2VCMouseControllerState@@A"),
       reinterpret_cast<void **>(&new_mouse_)},
      {GTASAMF_SYMBOL(
           "CPad::OldMouseControllerState",
           "?OldMouseControllerState@CPad@@2VCMouseControllerState@@A"),
       reinterpret_cast<void **>(&old_mouse_)},
  };
  for (const Need &n : needs) {
    *n.out = at<void>(table, n.name);
    if (!*n.out) {
      lines.push_back(
          {LogLevel::Warn, "UI",
           std::string("state=unavailable reason=symbol-missing ") + n.name});
      return;
    }
  }
  ui::UiRwApi api;
  api.raster_create = &raster_create;
  api.raster_lock = &raster_lock;
  api.raster_unlock = &raster_unlock;
  api.raster_destroy = &raster_destroy;
  api.raster_stride = &raster_stride;
  api.render_state_set = &state_set;
  api.render_state_get = &state_get;
  api.im2d_render_indexed = &im2d;
  api.near_screen_z = &near_z;
  api.recip_near_z = &recip_near;
  api.vertex_size = sizeof(D3D9Vertex);
  api.write_vertex = &write_vertex;
  api.bgra = true;

  // the UI's start-up line goes after the HOOK lines; everything later straight
  // to the log
  collect_ = &lines;
  started_ = ui_.init(
      api, ui::PadLayout::pc_lineage(), info,
      [this](LogLevel level, const char *event, const std::string &message) {
        if (collect_)
          collect_->push_back({level, event, message});
        else if (log_)
          log_(level, event, message);
      },
      [] {
        static LARGE_INTEGER f = [] {
          LARGE_INTEGER v;
          QueryPerformanceFrequency(&v);
          return v;
        }();
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t);
        return static_cast<std::uint64_t>(t.QuadPart * 1000000 / f.QuadPart);
      },
      &seh_guard);
  collect_ = nullptr;
#if defined(GTASAMF_TEST_UI_FAULT_PANELS)
  if (started_) { // quickstart P6: both must be contained, logged once, and
                  // disabled
    ui_.register_panel("core/test", "Test: throws", [] {
      ImGui::Begin("Test: throws");
      throw 1;
    });
    ui_.register_panel("core/test", "Test: faults", [] {
      ImGui::Begin("Test: faults");
      *static_cast<volatile int *>(nullptr) = 1;
    });
  }
#endif
}

void PcUi::after_update_pads() {
  if (!started_ || !ui_.available())
    return;
  std::int32_t w, h;
  std::memcpy(&w, rs_global_ + 4, 4);
  std::memcpy(&h, rs_global_ + 8, 4);
  // WinMousePosX/Y: the Windows cursor, from WM_MOUSEMOVE (the menu's own
  // cursor follows it), so it moves while the UI swallows the pads
  std::int32_t mx = 0, my = 0;
  std::memcpy(&mx, menu_ + 0xe0, 4);
  std::memcpy(&my, menu_ + 0xe4, 4);
  ui_.set_menu_cursor(static_cast<float>(mx), static_cast<float>(my));
  if (ui_.after_update_pads(new_kb_, old_kb_, new_mouse_, old_mouse_, w, h))
    ui::UiInput::swallow(new_kb_, old_kb_, new_mouse_, old_mouse_,
                         ui::PadLayout::pc_lineage());
}

void PcUi::after_draw_menu() {
  if (!started_ || !ui_.available())
    return;
  ui_.after_draw_menu(menu_[0x5c] != 0, *game_state_);
}

void PcUi::shutdown(bool release_rw) {
  if (!started_)
    return;
  started_ = false;
  ui_.shutdown(release_rw);
}

} // namespace gtasamf::pc

namespace gtasamf::pc {

void PcUi::after_hud_draw() {
  if (!started_ || !ui_.available() || !rs_global_)
    return;
  int w = 0, h = 0;
  std::memcpy(&w, rs_global_ + 4, 4);
  std::memcpy(&h, rs_global_ + 8, 4);
  ui_.after_hud_draw(w, h);
}

} // namespace gtasamf::pc
