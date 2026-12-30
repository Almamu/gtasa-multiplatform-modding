#include "common/ui/ui_renderer.h"

#include <algorithm>
#include <cstdint>
#include <cstring>

#include "imgui.h"

namespace gtasamf::ui {

std::string CUiRwApi::Missing() const {
  if (!m_pRasterCreate)
    return "raster_create";
  if (!m_pRasterLock)
    return "raster_lock";
  if (!m_pRasterUnlock)
    return "raster_unlock";
  if (!m_pRasterDestroy)
    return "raster_destroy";
  if (!m_pRasterStride)
    return "raster_stride";
  if (!m_pRenderStateSet)
    return "render_state_set";
  if (!m_pIm2dRenderIndexed)
    return "im2d_render_indexed";
  if (!m_pNearScreenZ)
    return "near_screen_z";
  if (!m_pRecipNearZ)
    return "recip_near_z";
  if (m_nVertexSize == 0)
    return "vertex_size";
  if (!m_pWriteVertex)
    return "write_vertex";
  return {};
}

uint32_t ImguiToArgb(uint32_t col) {
  const uint32_t r = (col >> IM_COL32_R_SHIFT) & 0xff;
  const uint32_t g = (col >> IM_COL32_G_SHIFT) & 0xff;
  const uint32_t b = (col >> IM_COL32_B_SHIFT) & 0xff;
  const uint32_t a = (col >> IM_COL32_A_SHIFT) & 0xff;
  return (a << 24) | (r << 16) | (g << 8) | b;
}

namespace {

CClipVertex Lerp(const CClipVertex &a, const CClipVertex &b, float t) {
  CClipVertex r;
  r.m_fX = a.m_fX + (b.m_fX - a.m_fX) * t;
  r.m_fY = a.m_fY + (b.m_fY - a.m_fY) * t;
  r.m_fU = a.m_fU + (b.m_fU - a.m_fU) * t;
  r.m_fV = a.m_fV + (b.m_fV - a.m_fV) * t;
  uint32_t c = 0;
  for (int s = 0; s < 32; s += 8) {
    const float ca = static_cast<float>((a.m_nCol >> s) & 0xff);
    const float cb = static_cast<float>((b.m_nCol >> s) & 0xff);
    c |= static_cast<uint32_t>(ca + (cb - ca) * t + 0.5f) << s;
  }
  r.m_nCol = c;
  return r;
}

// One Sutherland–Hodgman pass against the half-plane where dist(v) >= 0.
template <typename Dist>
void ClipPass(const std::vector<CClipVertex> &in, std::vector<CClipVertex> &out,
              Dist dist) {
  out.clear();
  const size_t n = in.size();
  for (size_t i = 0; i < n; ++i) {
    const CClipVertex &cur = in[i];
    const CClipVertex &nxt = in[(i + 1) % n];
    const float dc = dist(cur), dn = dist(nxt);
    if (dc >= 0)
      out.push_back(cur);
    if ((dc >= 0) != (dn >= 0))
      out.push_back(Lerp(cur, nxt, dc / (dc - dn)));
  }
}

} // namespace

void ClipTriangle(const CClipVertex &a, const CClipVertex &b,
                  const CClipVertex &c, const CClipRect &rect,
                  std::vector<CClipVertex> &out) {
  auto inside = [&](const CClipVertex &v) {
    return v.m_fX >= rect.m_fX1 && v.m_fX <= rect.m_fX2 &&
           v.m_fY >= rect.m_fY1 && v.m_fY <= rect.m_fY2;
  };
  if (inside(a) && inside(b) && inside(c)) {
    out.push_back(a);
    out.push_back(b);
    out.push_back(c);
    return;
  }
  // trivially outside one edge
  if ((a.m_fX < rect.m_fX1 && b.m_fX < rect.m_fX1 && c.m_fX < rect.m_fX1) ||
      (a.m_fX > rect.m_fX2 && b.m_fX > rect.m_fX2 && c.m_fX > rect.m_fX2) ||
      (a.m_fY < rect.m_fY1 && b.m_fY < rect.m_fY1 && c.m_fY < rect.m_fY1) ||
      (a.m_fY > rect.m_fY2 && b.m_fY > rect.m_fY2 && c.m_fY > rect.m_fY2))
    return;

  std::vector<CClipVertex> p{a, b, c}, q;
  ClipPass(p, q, [&](const CClipVertex &v) { return v.m_fX - rect.m_fX1; });
  ClipPass(q, p, [&](const CClipVertex &v) { return rect.m_fX2 - v.m_fX; });
  ClipPass(p, q, [&](const CClipVertex &v) { return v.m_fY - rect.m_fY1; });
  ClipPass(q, p, [&](const CClipVertex &v) { return rect.m_fY2 - v.m_fY; });
  for (size_t i = 1; i + 1 < p.size(); ++i) { // a convex polygon: a fan
    out.push_back(p[0]);
    out.push_back(p[i]);
    out.push_back(p[i + 1]);
  }
}

bool CUiRenderer::Init(const CUiRwApi &api) {
  const std::string m = api.Missing();
  if (!m.empty()) {
    Fail("rw-api-incomplete " + m);
    return false;
  }
  m_Api = api;
  m_bAvailable = true;
  m_Reason.clear();
  return true;
}

void CUiRenderer::Fail(std::string why) {
  m_bAvailable = false;
  m_Reason = std::move(why);
}

bool CUiRenderer::Upload(ImTextureData *pTex, void *pRaster) {
  if (!pTex->Pixels)
    return false;
  unsigned char *pDst = m_Api.m_pRasterLock(
      pRaster, 0, rw::RASTER_LOCK_WRITE | rw::RASTER_LOCK_NO_FETCH);
  if (!pDst)
    return false;
  const int pitch = m_Api.m_pRasterStride(pRaster);
  const unsigned char *pSrc = pTex->Pixels;
  for (int y = 0; y < pTex->Height; ++y) {
    unsigned char *pRow = pDst + static_cast<ptrdiff_t>(y) * pitch;
    for (int x = 0; x < pTex->Width; ++x) {
      const unsigned char *pS =
          pTex->BytesPerPixel == 4
              ? pSrc + (static_cast<size_t>(y) * pTex->Width + x) * 4
              : nullptr;
      unsigned char r, g, b, a;
      if (pS) {
        r = pS[0], g = pS[1], b = pS[2], a = pS[3];
      } else { // Alpha8: white with alpha
        r = g = b = 255;
        a = pSrc[static_cast<size_t>(y) * pTex->Width + x];
      }
      unsigned char *pD = pRow + x * 4;
      if (m_Api.m_bBgra) {
        pD[0] = b, pD[1] = g, pD[2] = r, pD[3] = a;
      } else {
        pD[0] = r, pD[1] = g, pD[2] = b, pD[3] = a;
      }
    }
  }
  m_Api.m_pRasterUnlock(pRaster);
  return true;
}

void CUiRenderer::UpdateTexture(ImTextureData *pTex) {
  switch (pTex->Status) {
  case ImTextureStatus_WantCreate: {
    void *pRaster =
        m_Api.m_pRasterCreate(pTex->Width, pTex->Height, 32,
                              rw::RASTER_TYPE_TEXTURE | m_Api.m_nRasterFormat);
    if (!pRaster || !Upload(pTex, pRaster)) {
      if (pRaster)
        m_Api.m_pRasterDestroy(pRaster);
      Fail("atlas-failed");
      return;
    }
    m_Rasters.push_back(pRaster);
    pTex->SetTexID(
        static_cast<ImTextureID>(reinterpret_cast<uintptr_t>(pRaster)));
    pTex->SetStatus(ImTextureStatus_OK);
    break;
  }
  case ImTextureStatus_WantUpdates: {
    void *pRaster =
        reinterpret_cast<void *>(static_cast<uintptr_t>(pTex->GetTexID()));
    if (!pRaster ||
        !Upload(pTex,
                pRaster)) { // the whole texture: updates are rare and small
      Fail("atlas-failed");
      return;
    }
    pTex->SetStatus(ImTextureStatus_OK);
    break;
  }
  case ImTextureStatus_WantDestroy: {
    void *pRaster =
        reinterpret_cast<void *>(static_cast<uintptr_t>(pTex->GetTexID()));
    if (pRaster) {
      m_Api.m_pRasterDestroy(pRaster);
      m_Rasters.erase(std::remove(m_Rasters.begin(), m_Rasters.end(), pRaster),
                      m_Rasters.end());
    }
    pTex->SetTexID(ImTextureID_Invalid);
    pTex->SetStatus(ImTextureStatus_Destroyed);
    break;
  }
  default:
    break;
  }
}

void CUiRenderer::Flush(void *pRaster) {
  if (m_Ibuf.empty())
    return;
  m_Api.m_pRenderStateSet(rw::STATE_TEXTURE_RASTER, pRaster);
  m_Api.m_pIm2dRenderIndexed(
      rw::PRIM_TRI_LIST, m_Vbuf.data(),
      static_cast<int>(m_Vbuf.size() / m_Api.m_nVertexSize), m_Ibuf.data(),
      static_cast<int>(m_Ibuf.size()));
  m_Vbuf.clear();
  m_Ibuf.clear();
}

void CUiRenderer::Render(ImDrawData *pData) {
  if (!m_bAvailable || !pData)
    return;
  if (pData->Textures)
    for (ImTextureData *pTex : *pData->Textures) {
      if (pTex->Status != ImTextureStatus_OK)
        UpdateTexture(pTex);
      if (!m_bAvailable)
        return;
    }
  if (pData->CmdLists.Size == 0)
    return;

  // the game's states, put back after (research R4)
  static const int kStates[] = {rw::STATE_TEXTURE_RASTER,
                                rw::STATE_TEXTURE_ADDRESS,
                                rw::STATE_Z_TEST_ENABLE,
                                rw::STATE_SHADE_MODE,
                                rw::STATE_Z_WRITE_ENABLE,
                                rw::STATE_TEXTURE_FILTER,
                                rw::STATE_SRC_BLEND,
                                rw::STATE_DEST_BLEND,
                                rw::STATE_VERTEX_ALPHA_ENABLE,
                                rw::STATE_FOG_ENABLE,
                                rw::STATE_CULL_MODE};
  intptr_t saved[sizeof(kStates) / sizeof(kStates[0])] = {};
  if (m_Api.m_pRenderStateGet)
    for (size_t i = 0; i < sizeof(kStates) / sizeof(kStates[0]); ++i)
      m_Api.m_pRenderStateGet(kStates[i], &saved[i]);

  auto set = [&](int s, intptr_t v) {
    m_Api.m_pRenderStateSet(s, reinterpret_cast<void *>(v));
  };
  set(rw::STATE_Z_TEST_ENABLE, 0);
  set(rw::STATE_Z_WRITE_ENABLE, 0);
  set(rw::STATE_SHADE_MODE, rw::SHADE_GOURAUD);
  set(rw::STATE_VERTEX_ALPHA_ENABLE, 1);
  set(rw::STATE_SRC_BLEND, rw::BLEND_SRC_ALPHA);
  set(rw::STATE_DEST_BLEND, rw::BLEND_INV_SRC_ALPHA);
  set(rw::STATE_FOG_ENABLE, 0);
  set(rw::STATE_CULL_MODE, rw::CULL_NONE);
  set(rw::STATE_TEXTURE_ADDRESS, rw::ADDRESS_CLAMP);
  set(rw::STATE_TEXTURE_FILTER, rw::FILTER_LINEAR);

  const float z = m_Api.m_pNearScreenZ();
  const float rhw = m_Api.m_pRecipNearZ();
  const ImVec2 off = pData->DisplayPos;
  const ImVec2 scale = pData->FramebufferScale;

  for (int n = 0; n < pData->CmdLists.Size; ++n) {
    const ImDrawList *pList = pData->CmdLists[n];
    for (const ImDrawCmd &cmd : pList->CmdBuffer) {
      if (cmd.UserCallback)
        continue;
      void *pRaster =
          reinterpret_cast<void *>(static_cast<uintptr_t>(cmd.GetTexID()));
      const CClipRect rect{(cmd.ClipRect.x - off.x) * scale.x,
                           (cmd.ClipRect.y - off.y) * scale.y,
                           (cmd.ClipRect.z - off.x) * scale.x,
                           (cmd.ClipRect.w - off.y) * scale.y};
      if (rect.m_fX2 <= rect.m_fX1 || rect.m_fY2 <= rect.m_fY1)
        continue;
      for (unsigned int e = 0; e + 2 < cmd.ElemCount; e += 3) {
        CClipVertex tri[3];
        for (int k = 0; k < 3; ++k) {
          const ImDrawVert &v =
              pList->VtxBuffer[cmd.VtxOffset +
                               pList->IdxBuffer[cmd.IdxOffset + e + k]];
          tri[k] = {(v.pos.x - off.x) * scale.x, (v.pos.y - off.y) * scale.y,
                    v.uv.x, v.uv.y, v.col};
        }
        m_Scratch.clear();
        ClipTriangle(tri[0], tri[1], tri[2], rect, m_Scratch);
        if (m_Ibuf.size() + m_Scratch.size() > 0xFFF0)
          Flush(pRaster); // 16-bit indices
        for (const CClipVertex &cv : m_Scratch) {
          const size_t at = m_Vbuf.size();
          m_Vbuf.resize(at + m_Api.m_nVertexSize);
          m_Api.m_pWriteVertex(m_Vbuf.data() + at, cv.m_fX, cv.m_fY, z, rhw,
                               ImguiToArgb(cv.m_nCol), cv.m_fU, cv.m_fV);
          m_Ibuf.push_back(
              static_cast<unsigned short>(at / m_Api.m_nVertexSize));
        }
      }
      Flush(pRaster);
    }
  }

  if (m_Api.m_pRenderStateGet)
    for (size_t i = 0; i < sizeof(kStates) / sizeof(kStates[0]); ++i)
      set(kStates[i], saved[i]);
}

void CUiRenderer::Shutdown(bool releaseRw) {
  if (releaseRw)
    for (void *pR : m_Rasters)
      m_Api.m_pRasterDestroy(pR);
  m_Rasters.clear();
  m_bAvailable = false;
  m_Reason = "shut down";
}

} // namespace gtasamf::ui
