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
using RasterLockFn = unsigned char *(__cdecl *)(void *pRaster,
                                                unsigned char level, int mode);
using RasterUnlockFn = void *(__cdecl *)(void *pRaster);
using RasterDestroyFn = int(__cdecl *)(void *pRaster);
using StateSetFn = int(__cdecl *)(int state, void *pValue);
using StateGetFn = int(__cdecl *)(int state, void *pValue);
using Im2DIndexedFn = int(__cdecl *)(int prim, void *pVerts, int nverts,
                                     unsigned short *pIdx, int nidx);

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
constexpr size_t DEVICE = 0x10;
constexpr size_t STATE_SET = DEVICE + 0x10;
constexpr size_t STATE_GET = DEVICE + 0x14;
constexpr size_t IM2_D_INDEXED = DEVICE + 0x24;
constexpr size_t RASTER_STRIDE = 0x18; // RwRaster::stride, set by the lock

void *RasterCreate(int w, int h, int d, int f) { return g_create(w, h, d, f); }
unsigned char *RasterLock(void *pR, int level, int mode) {
  return g_lock(pR, static_cast<unsigned char>(level), mode);
}
void RasterUnlock(void *pR) { g_unlock(pR); }
void RasterDestroy(void *pR) { g_destroy(pR); }
int RasterStride(void *pR) {
  int32_t s;
  std::memcpy(&s, static_cast<unsigned char *>(pR) + RASTER_STRIDE, 4);
  return s;
}
template <typename Fn> Fn Device(size_t off) {
  unsigned char *pGlobals = *g_engine;
  Fn pFn = nullptr;
  if (pGlobals)
    std::memcpy(&pFn, pGlobals + off, sizeof pFn);
  return pFn;
}
int StateSet(int s, void *pV) {
  StateSetFn pFn = Device<StateSetFn>(STATE_SET);
  return pFn ? pFn(s, pV) : 0;
}
int StateGet(int s, void *pV) {
  StateGetFn pFn = Device<StateGetFn>(STATE_GET);
  return pFn ? pFn(s, pV) : 0;
}
int Im2d(int p, void *pV, int n, unsigned short *pI, int ni) {
  Im2DIndexedFn pFn = Device<Im2DIndexedFn>(IM2_D_INDEXED);
  return pFn ? pFn(p, pV, n, pI, ni) : 0;
}
float NearZ() { return *g_near_z; }
float RecipNear() { return *g_recip_near; }

// RwIm2DVertex on PC = RwD3D9Vertex
struct CD3D9Vertex {
  float m_fX, m_fY, m_fZ, m_fRhw;
  uint32_t m_nEmissive;
  float m_fU, m_fV;
};
static_assert(sizeof(CD3D9Vertex) == 28, "RwD3D9Vertex");
void WriteVertex(void *pDst, float x, float y, float z, float rhw,
                 uint32_t argb, float u, float v) {
  const CD3D9Vertex vx{x, y, z, rhw, argb, u, v};
  std::memcpy(pDst, &vx, sizeof vx);
}

template <typename T> T *At(const CSymbolTable &table, const char *pName) {
  const CLookupResult r = table.Lookup(pName);
  return r.m_Status == LOOKUP_FOUND
             ? reinterpret_cast<T *>(static_cast<uintptr_t>(r.m_nAddress))
             : nullptr;
}

} // namespace

void CPcUi::Init(const CSymbolTable &table, bool hooksOk,
                 const std::string &refused, const ui::CUiInfo &info,
                 ui::CUi::Log log, std::vector<CHookLogLine> &lines) {
  m_Log = std::move(log);
  if (!table.Loaded()) {
    lines.push_back(
        {LOG_LEVEL_WARN, "UI", "state=unavailable reason=symbols-unavailable"});
    return;
  }
  if (!hooksOk) {
    lines.push_back({LOG_LEVEL_WARN, "UI",
                     "state=unavailable reason=hook-refused " + refused});
    return;
  }

  struct CNeed {
    const char *m_pName;
    void **m_pOut;
  };
  const CNeed needs[] = {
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
       reinterpret_cast<void **>(&m_pRsGlobal)},
      {GTASAMF_SYMBOL("FrontEndMenuManager",
                      "?FrontEndMenuManager@@3VCMenuManager@@A"),
       reinterpret_cast<void **>(&m_pMenu)},
      {GTASAMF_SYMBOL("gGameState", "?gGameState@@3IA"),
       reinterpret_cast<void **>(&m_pGameState)},
      {GTASAMF_SYMBOL("CPad::NewKeyState",
                      "?NewKeyState@CPad@@2VCKeyboardState@@A"),
       reinterpret_cast<void **>(&m_pNewKb)},
      {GTASAMF_SYMBOL("CPad::OldKeyState",
                      "?OldKeyState@CPad@@2VCKeyboardState@@A"),
       reinterpret_cast<void **>(&m_pOldKb)},
      {GTASAMF_SYMBOL(
           "CPad::NewMouseControllerState",
           "?NewMouseControllerState@CPad@@2VCMouseControllerState@@A"),
       reinterpret_cast<void **>(&m_pNewMouse)},
      {GTASAMF_SYMBOL(
           "CPad::OldMouseControllerState",
           "?OldMouseControllerState@CPad@@2VCMouseControllerState@@A"),
       reinterpret_cast<void **>(&m_pOldMouse)},
  };
  for (const CNeed &n : needs) {
    *n.m_pOut = At<void>(table, n.m_pName);
    if (!*n.m_pOut) {
      lines.push_back({LOG_LEVEL_WARN, "UI",
                       std::string("state=unavailable reason=symbol-missing ") +
                           n.m_pName});
      return;
    }
  }
  ui::CUiRwApi api;
  api.m_pRasterCreate = &RasterCreate;
  api.m_pRasterLock = &RasterLock;
  api.m_pRasterUnlock = &RasterUnlock;
  api.m_pRasterDestroy = &RasterDestroy;
  api.m_pRasterStride = &RasterStride;
  api.m_pRenderStateSet = &StateSet;
  api.m_pRenderStateGet = &StateGet;
  api.m_pIm2dRenderIndexed = &Im2d;
  api.m_pNearScreenZ = &NearZ;
  api.m_pRecipNearZ = &RecipNear;
  api.m_nVertexSize = sizeof(CD3D9Vertex);
  api.m_pWriteVertex = &WriteVertex;
  api.m_bBgra = true;

  // the UI's start-up line goes after the HOOK lines; everything later straight
  // to the log
  m_Collect = &lines;
  m_bStarted = m_Ui.Init(
      api, ui::CPadLayout::PcLineage(), info,
      [this](eLogLevel level, const char *pEvent, const std::string &message) {
        if (m_Collect)
          m_Collect->push_back({level, pEvent, message});
        else if (m_Log)
          m_Log(level, pEvent, message);
      },
      [] {
        static LARGE_INTEGER f = [] {
          LARGE_INTEGER v;
          QueryPerformanceFrequency(&v);
          return v;
        }();
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t);
        return static_cast<uint64_t>(t.QuadPart * 1000000 / f.QuadPart);
      },
      &SehGuard);
  m_Collect = nullptr;
#if defined(GTASAMF_TEST_UI_FAULT_PANELS)
  if (m_bStarted) { // quickstart P6: both must be contained, logged once, and
                    // disabled
    m_Ui.RegisterPanel("core/test", "Test: throws", [] {
      ImGui::Begin("Test: throws");
      throw 1;
    });
    m_Ui.RegisterPanel("core/test", "Test: faults", [] {
      ImGui::Begin("Test: faults");
      *static_cast<volatile int *>(nullptr) = 1;
    });
  }
#endif
}

void CPcUi::AfterUpdatePads() {
  if (!m_bStarted || !m_Ui.Available())
    return;
  int32_t w, h;
  std::memcpy(&w, m_pRsGlobal + 4, 4);
  std::memcpy(&h, m_pRsGlobal + 8, 4);
  // WinMousePosX/Y: the Windows cursor, from WM_MOUSEMOVE (the menu's own
  // cursor follows it), so it moves while the UI swallows the pads
  int32_t mx = 0, my = 0;
  std::memcpy(&mx, m_pMenu + 0xe0, 4);
  std::memcpy(&my, m_pMenu + 0xe4, 4);
  m_Ui.SetMenuCursor(static_cast<float>(mx), static_cast<float>(my));
  if (m_Ui.AfterUpdatePads(m_pNewKb, m_pOldKb, m_pNewMouse, m_pOldMouse, w, h))
    ui::CUiInput::Swallow(m_pNewKb, m_pOldKb, m_pNewMouse, m_pOldMouse,
                          ui::CPadLayout::PcLineage());
}

void CPcUi::AfterDrawMenu() {
  if (!m_bStarted || !m_Ui.Available())
    return;
  m_Ui.AfterDrawMenu(m_pMenu[0x5c] != 0, *m_pGameState);
}

void CPcUi::Shutdown(bool releaseRw) {
  if (!m_bStarted)
    return;
  m_bStarted = false;
  m_Ui.Shutdown(releaseRw);
}

} // namespace gtasamf::pc

namespace gtasamf::pc {

void CPcUi::AfterHudDraw() {
  if (!m_bStarted || !m_Ui.Available() || !m_pRsGlobal)
    return;
  int w = 0, h = 0;
  std::memcpy(&w, m_pRsGlobal + 4, 4);
  std::memcpy(&h, m_pRsGlobal + 8, 4);
  m_Ui.AfterHudDraw(w, h);
}

} // namespace gtasamf::pc
