// Draws Dear ImGui through the game's RenderWare Im2D (specs/005-pause-menu-ui
// research R4, contracts/ui-renderer.md): one renderer for every build and
// renderer, since the game's own menus draw through Im2D everywhere. RenderWare
// is reached only through UiRwApi, so this file has no RW or OS headers and is
// host-tested against a fake table. Clip rectangles are applied on the CPU
// (RW 3.6 has no scissor state).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct ImDrawData;
struct ImTextureData;

namespace gtasamf::ui {

// RenderWare 3.6's values (the same in PC's RW and sa_modern's).
namespace rw {
inline constexpr int STATE_TEXTURE_RASTER = 1;
inline constexpr int STATE_TEXTURE_ADDRESS = 2;
inline constexpr int STATE_Z_TEST_ENABLE = 6;
inline constexpr int STATE_SHADE_MODE = 7;
inline constexpr int STATE_Z_WRITE_ENABLE = 8;
inline constexpr int STATE_TEXTURE_FILTER = 9;
inline constexpr int STATE_SRC_BLEND = 10;
inline constexpr int STATE_DEST_BLEND = 11;
inline constexpr int STATE_VERTEX_ALPHA_ENABLE = 12;
inline constexpr int STATE_FOG_ENABLE = 14;
inline constexpr int STATE_CULL_MODE = 20;

inline constexpr int BLEND_SRC_ALPHA = 5;
inline constexpr int BLEND_INV_SRC_ALPHA = 6;
inline constexpr int CULL_NONE = 1;
inline constexpr int ADDRESS_CLAMP = 3;
inline constexpr int FILTER_LINEAR = 2;
inline constexpr int SHADE_GOURAUD = 2;
inline constexpr int PRIM_TRI_LIST = 3;

inline constexpr int RASTER_TYPE_TEXTURE = 4;
inline constexpr int RASTER_FORMAT8888 = 0x500;
inline constexpr int RASTER_LOCK_WRITE = 1;
inline constexpr int RASTER_LOCK_NO_FETCH = 4;
} // namespace rw

// What the renderer needs from the game's RenderWare
// (contracts/ui-renderer.md). Retail fills it from the symbols file and RW's
// device table; sa_modern passes its own at start (embed.h).
struct CUiRwApi {
  void *(*m_pRasterCreate)(int width, int height, int depth,
                           int flags) = nullptr;
  unsigned char *(*m_pRasterLock)(void *pRaster, int level,
                                  int flags) = nullptr;
  void (*m_pRasterUnlock)(void *pRaster) = nullptr;
  void (*m_pRasterDestroy)(void *pRaster) = nullptr;
  int (*m_pRasterStride)(void *pRaster) =
      nullptr; // bytes a row, valid while locked
  int (*m_pRenderStateSet)(int state, void *pValue) = nullptr;
  int (*m_pRenderStateGet)(int state, void *pValue) =
      nullptr; // optional: restore states after
  int (*m_pIm2dRenderIndexed)(int prim, void *pVerts, int nverts,
                              unsigned short *pIndices, int nindices) = nullptr;
  float (*m_pNearScreenZ)() = nullptr;
  float (*m_pRecipNearZ)() = nullptr;
  uint32_t m_nVertexSize = 0;
  // argb: 0xAARRGGBB (RW's RwIm2DVertex colour)
  void (*m_pWriteVertex)(void *pDst, float x, float y, float z, float rhw,
                         uint32_t argb, float u, float v) = nullptr;
  int m_nRasterFormat = rw::RASTER_FORMAT8888;
  bool m_bBgra = true; // the locked 8888 raster's byte order is B, G, R, A
                       // (D3D9's A8R8G8B8)

  // "" when every member the renderer needs is set, else the first missing
  // one's name.
  std::string Missing() const;
};

// A vertex in screen space, as clipping sees it.
struct CClipVertex {
  float m_fX, m_fY, m_fU, m_fV;
  uint32_t m_nCol; // ImGui's packed colour (R in the low byte)
};
struct CClipRect {
  float m_fX1, m_fY1, m_fX2, m_fY2;
};

// Clips the triangle (a, b, c) to `rect` and appends the result as triangles to
// `out` (0, 3 or up to 7×3 vertices). Pure; exposed for the tests.
void ClipTriangle(const CClipVertex &a, const CClipVertex &b,
                  const CClipVertex &c, const CClipRect &rect,
                  std::vector<CClipVertex> &out);

// ImGui's colour (ABGR in memory order R,G,B,A) to RW's 0xAARRGGBB.
uint32_t ImguiToArgb(uint32_t col);

class CUiRenderer {
public:
  // Checks the table; false (with reason()) when a member is missing.
  bool Init(const CUiRwApi &api);
  // Honours ImGui's texture requests (create, update, destroy) and draws the
  // lists. Never throws; a failed RW call makes the renderer unavailable
  // (reason()).
  void Render(ImDrawData *pData);
  // Destroys every raster it created (release_rw false: forgets them, RW being
  // gone).
  void Shutdown(bool releaseRw = true);

  bool Available() const { return m_bAvailable; }
  const std::string &Reason() const { return m_Reason; }

private:
  void UpdateTexture(ImTextureData *pTex);
  bool Upload(ImTextureData *pTex, void *pRaster);
  void Flush(void *pRaster);
  void Fail(std::string why);

  CUiRwApi m_Api;
  bool m_bAvailable = false;
  std::string m_Reason = "not initialised";
  std::vector<void *> m_Rasters;
  std::vector<unsigned char> m_Vbuf;
  std::vector<unsigned short> m_Ibuf;
  std::vector<CClipVertex> m_Scratch;
};

} // namespace gtasamf::ui
