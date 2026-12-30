// 005 T006: the ImGui → RenderWare Im2D renderer (core/common/ui/ui_renderer)
// against a fake RW that records calls, rasters and vertices; and its CPU
// clipping.
#include "doctest.h"

#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>

#include "common/ui/ui_renderer.h"
#include "imgui.h"

using namespace gtasamf::ui;

namespace {

struct CFakeVertex {
  float m_fX, m_fY, m_fZ, m_fRhw;
  uint32_t m_nArgb;
  float m_fU, m_fV;
};
static_assert(sizeof(CFakeVertex) == 28, "PC's RwIm2DVertex");

struct CFakeRaster {
  int m_nW, m_nH;
  std::vector<unsigned char> m_Pixels;
  bool m_bLocked = false;
};

struct CFakeRw {
  std::vector<CFakeRaster *> m_Rasters;
  std::map<int, intptr_t> m_State; // current render states
  std::vector<int> m_Prims;
  std::vector<CFakeVertex> m_Verts;  // every vertex drawn
  std::vector<void *> m_DrawRasters; // the texture raster at each draw
  bool m_bFailCreate = false;
  int m_nDestroyed = 0;
} g;

void *Create(int w, int h, int, int) {
  if (g.m_bFailCreate)
    return nullptr;
  auto *pR = new CFakeRaster{
      w, h, std::vector<unsigned char>(static_cast<size_t>(w) * h * 4)};
  g.m_Rasters.push_back(pR);
  return pR;
}
unsigned char *Lock(void *pR, int, int) {
  auto *pFr = static_cast<CFakeRaster *>(pR);
  pFr->m_bLocked = true;
  return pFr->m_Pixels.data();
}
void Unlock(void *pR) { static_cast<CFakeRaster *>(pR)->m_bLocked = false; }
void Destroy(void *pR) {
  ++g.m_nDestroyed;
  for (auto &p : g.m_Rasters)
    if (p == pR) {
      delete p;
      p = nullptr;
    }
}
int Stride(void *pR) { return static_cast<CFakeRaster *>(pR)->m_nW * 4; }
int SetState(int s, void *pV) {
  g.m_State[s] = reinterpret_cast<intptr_t>(pV);
  return 1;
}
int GetState(int s, void *pOut) {
  *static_cast<intptr_t *>(pOut) = g.m_State.count(s) ? g.m_State[s] : 0;
  return 1;
}
int Draw(int prim, void *pVerts, int n, unsigned short *pIdx, int ni) {
  g.m_Prims.push_back(prim);
  g.m_DrawRasters.push_back(
      reinterpret_cast<void *>(g.m_State[rw::STATE_TEXTURE_RASTER]));
  auto *pV = static_cast<CFakeVertex *>(pVerts);
  for (int i = 0; i < ni; ++i) {
    REQUIRE(pIdx[i] < n);
    g.m_Verts.push_back(pV[pIdx[i]]);
  }
  return 1;
}
float Nearz() { return 0.5f; }
float Recipz() { return 2.0f; }
void Write(void *pDst, float x, float y, float z, float rhw, uint32_t argb,
           float u, float v) {
  CFakeVertex fv{x, y, z, rhw, argb, u, v};
  std::memcpy(pDst, &fv, sizeof(fv));
}

CUiRwApi Api() {
  CUiRwApi a;
  a.m_pRasterCreate = &Create;
  a.m_pRasterLock = &Lock;
  a.m_pRasterUnlock = &Unlock;
  a.m_pRasterDestroy = &Destroy;
  a.m_pRasterStride = &Stride;
  a.m_pRenderStateSet = &SetState;
  a.m_pRenderStateGet = &GetState;
  a.m_pIm2dRenderIndexed = &Draw;
  a.m_pNearScreenZ = &Nearz;
  a.m_pRecipNearZ = &Recipz;
  a.m_nVertexSize = sizeof(CFakeVertex);
  a.m_pWriteVertex = &Write;
  return a;
}

void Reset() { g = CFakeRw{}; }

// One ImGui frame with a filled rectangle and some text on the foreground list.
void Frame(CUiRenderer &r, ImVec2 clipMin = ImVec2(0, 0),
           ImVec2 clipMax = ImVec2(640, 480)) {
  ImGuiIO &io = ImGui::GetIO();
  io.DisplaySize = ImVec2(640, 480);
  io.DeltaTime = 1.0f / 60;
  ImGui::NewFrame();
  ImDrawList *pDl = ImGui::GetForegroundDrawList();
  pDl->PushClipRect(clipMin, clipMax);
  pDl->AddRectFilled(ImVec2(10, 400), ImVec2(200, 460),
                     IM_COL32(255, 0, 0, 128));
  pDl->AddText(ImVec2(12, 420), IM_COL32(255, 255, 255, 255), "gtasamf 0.3.0");
  pDl->PopClipRect();
  ImGui::Render();
  r.Render(ImGui::GetDrawData());
}

struct CContext {
  CContext() {
    Reset();
    ImGui::CreateContext();
    ImGui::GetIO().BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
    ImGui::GetIO().IniFilename = nullptr;
  }
  ~CContext() { ImGui::DestroyContext(); }
};

} // namespace

TEST_CASE("the table must be complete") {
  CUiRwApi a;
  CHECK(a.Missing() == "raster_create");
  a = Api();
  CHECK(a.Missing().empty());
  a.m_pWriteVertex = nullptr;
  CHECK(a.Missing() == "write_vertex");
  a = Api();
  a.m_pRenderStateGet = nullptr; // optional
  CHECK(a.Missing().empty());
  CUiRenderer r;
  CUiRwApi broken = Api();
  broken.m_pIm2dRenderIndexed = nullptr;
  CHECK_FALSE(r.Init(broken));
  CHECK(r.Reason() == "rw-api-incomplete im2d_render_indexed");
}

TEST_CASE("colours: ImGui ABGR to RW ARGB") {
  CHECK(ImguiToArgb(IM_COL32(0x11, 0x22, 0x33, 0x44)) == 0x44112233u);
  CHECK(ImguiToArgb(IM_COL32(255, 0, 0, 128)) == 0x80ff0000u);
}

TEST_CASE("clipping: inside unchanged, outside dropped, crossing split inside "
          "the rectangle") {
  const CClipRect rect{0, 0, 100, 100};
  std::vector<CClipVertex> out;
  CClipVertex a{10, 10, 0, 0, 0xffffffff}, b{90, 10, 1, 0, 0xffffffff},
      c{10, 90, 0, 1, 0xffffffff};
  ClipTriangle(a, b, c, rect, out);
  REQUIRE(out.size() == 3);
  CHECK(out[0].m_fX == 10);
  CHECK(out[1].m_fU == 1);

  out.clear();
  CClipVertex d{110, 10, 0, 0, 0}, e{190, 10, 0, 0, 0}, f{110, 90, 0, 0, 0};
  ClipTriangle(d, e, f, rect, out);
  CHECK(out.empty());

  out.clear();
  CClipVertex g1{50, 50, 0, 0, 0xff0000ff}, g2{150, 50, 1, 0, 0xff0000ff},
      g3{50, 150, 0, 1, 0xff0000ff};
  ClipTriangle(g1, g2, g3, rect, out);
  REQUIRE(out.size() >= 3);
  CHECK(out.size() % 3 == 0);
  for (const CClipVertex &v : out) {
    CHECK(v.m_fX >= 0);
    CHECK(v.m_fX <= 100.0001f);
    CHECK(v.m_fY >= 0);
    CHECK(v.m_fY <= 100.0001f);
    CHECK(v.m_fU >= 0);
    CHECK(v.m_fU <= 0.5001f); // interpolated: at x=100 the edge is half way
  }
}

TEST_CASE("a frame: the atlas becomes a raster, triangles drawn, states set "
          "and restored") {
  CContext ctx;
  g.m_State[rw::STATE_Z_TEST_ENABLE] =
      1; // the game's states before the UI draws
  g.m_State[rw::STATE_TEXTURE_RASTER] = 0x1234;
  CUiRenderer r;
  REQUIRE(r.Init(Api()));
  Frame(r);
  CHECK(r.Available());
  REQUIRE(g.m_Rasters.size() >= 1); // the font atlas
  CHECK(g.m_Rasters[0]->m_nW > 0);
  CHECK_FALSE(g.m_Rasters[0]->m_bLocked);
  REQUIRE_FALSE(g.m_Prims.empty());
  for (int p : g.m_Prims)
    CHECK(p == rw::PRIM_TRI_LIST);
  CHECK(g.m_Verts.size() % 3 == 0);
  CHECK(g.m_Verts.size() >= 6);
  bool red = false;
  for (const CFakeVertex &v : g.m_Verts) {
    CHECK(v.m_fZ == 0.5f);
    CHECK(v.m_fRhw == 2.0f);
    red = red || v.m_nArgb == 0x80ff0000u;
  }
  CHECK(red);
  for (void *pTex : g.m_DrawRasters)
    CHECK(pTex == g.m_Rasters[0]);                // drawn with the atlas
  CHECK(g.m_State[rw::STATE_Z_TEST_ENABLE] == 1); // restored
  CHECK(g.m_State[rw::STATE_TEXTURE_RASTER] == 0x1234);
  r.Shutdown();
  CHECK(g.m_nDestroyed >= 1);
}

TEST_CASE("clip rectangles reach the output: nothing drawn outside them") {
  CContext ctx;
  CUiRenderer r;
  REQUIRE(r.Init(Api()));
  Frame(r, ImVec2(0, 0), ImVec2(100, 430)); // cuts the rectangle and text
  REQUIRE_FALSE(g.m_Verts.empty());
  for (const CFakeVertex &v : g.m_Verts) {
    CHECK(v.m_fX <= 100.001f);
    CHECK(v.m_fY <= 430.001f);
  }
  r.Shutdown();
}

TEST_CASE("a failing raster_create makes the renderer unavailable, without "
          "throwing or drawing") {
  CContext ctx;
  g.m_bFailCreate = true;
  CUiRenderer r;
  REQUIRE(r.Init(Api()));
  Frame(r);
  CHECK_FALSE(r.Available());
  CHECK(r.Reason() == "atlas-failed");
  CHECK(g.m_Prims.empty());
  r.Shutdown();
}
