#include "common/ui/ui_renderer.h"

#include <algorithm>
#include <cstdint>
#include <cstring>

#include "imgui.h"

namespace gtasamf::ui {

std::string UiRwApi::missing() const
{
    if (!raster_create) return "raster_create";
    if (!raster_lock) return "raster_lock";
    if (!raster_unlock) return "raster_unlock";
    if (!raster_destroy) return "raster_destroy";
    if (!raster_stride) return "raster_stride";
    if (!render_state_set) return "render_state_set";
    if (!im2d_render_indexed) return "im2d_render_indexed";
    if (!near_screen_z) return "near_screen_z";
    if (!recip_near_z) return "recip_near_z";
    if (vertex_size == 0) return "vertex_size";
    if (!write_vertex) return "write_vertex";
    return {};
}

std::uint32_t imgui_to_argb(std::uint32_t col)
{
    const std::uint32_t r = (col >> IM_COL32_R_SHIFT) & 0xff;
    const std::uint32_t g = (col >> IM_COL32_G_SHIFT) & 0xff;
    const std::uint32_t b = (col >> IM_COL32_B_SHIFT) & 0xff;
    const std::uint32_t a = (col >> IM_COL32_A_SHIFT) & 0xff;
    return (a << 24) | (r << 16) | (g << 8) | b;
}

namespace {

ClipVertex lerp(const ClipVertex& a, const ClipVertex& b, float t)
{
    ClipVertex r;
    r.x = a.x + (b.x - a.x) * t;
    r.y = a.y + (b.y - a.y) * t;
    r.u = a.u + (b.u - a.u) * t;
    r.v = a.v + (b.v - a.v) * t;
    std::uint32_t c = 0;
    for (int s = 0; s < 32; s += 8) {
        const float ca = static_cast<float>((a.col >> s) & 0xff);
        const float cb = static_cast<float>((b.col >> s) & 0xff);
        c |= static_cast<std::uint32_t>(ca + (cb - ca) * t + 0.5f) << s;
    }
    r.col = c;
    return r;
}

// One Sutherland–Hodgman pass against the half-plane where dist(v) >= 0.
template <typename Dist>
void clip_pass(const std::vector<ClipVertex>& in, std::vector<ClipVertex>& out, Dist dist)
{
    out.clear();
    const std::size_t n = in.size();
    for (std::size_t i = 0; i < n; ++i) {
        const ClipVertex& cur = in[i];
        const ClipVertex& nxt = in[(i + 1) % n];
        const float dc = dist(cur), dn = dist(nxt);
        if (dc >= 0) out.push_back(cur);
        if ((dc >= 0) != (dn >= 0)) out.push_back(lerp(cur, nxt, dc / (dc - dn)));
    }
}

} // namespace

void clip_triangle(const ClipVertex& a, const ClipVertex& b, const ClipVertex& c,
                   const ClipRect& rect, std::vector<ClipVertex>& out)
{
    auto inside = [&](const ClipVertex& v) {
        return v.x >= rect.x1 && v.x <= rect.x2 && v.y >= rect.y1 && v.y <= rect.y2;
    };
    if (inside(a) && inside(b) && inside(c)) {
        out.push_back(a);
        out.push_back(b);
        out.push_back(c);
        return;
    }
    // trivially outside one edge
    if ((a.x < rect.x1 && b.x < rect.x1 && c.x < rect.x1) ||
        (a.x > rect.x2 && b.x > rect.x2 && c.x > rect.x2) ||
        (a.y < rect.y1 && b.y < rect.y1 && c.y < rect.y1) ||
        (a.y > rect.y2 && b.y > rect.y2 && c.y > rect.y2))
        return;

    std::vector<ClipVertex> p{a, b, c}, q;
    clip_pass(p, q, [&](const ClipVertex& v) { return v.x - rect.x1; });
    clip_pass(q, p, [&](const ClipVertex& v) { return rect.x2 - v.x; });
    clip_pass(p, q, [&](const ClipVertex& v) { return v.y - rect.y1; });
    clip_pass(q, p, [&](const ClipVertex& v) { return rect.y2 - v.y; });
    for (std::size_t i = 1; i + 1 < p.size(); ++i) { // a convex polygon: a fan
        out.push_back(p[0]);
        out.push_back(p[i]);
        out.push_back(p[i + 1]);
    }
}

bool UiRenderer::init(const UiRwApi& api)
{
    const std::string m = api.missing();
    if (!m.empty()) {
        fail("rw-api-incomplete " + m);
        return false;
    }
    api_ = api;
    available_ = true;
    reason_.clear();
    return true;
}

void UiRenderer::fail(std::string why)
{
    available_ = false;
    reason_ = std::move(why);
}

bool UiRenderer::upload(ImTextureData* tex, void* raster)
{
    unsigned char* dst = api_.raster_lock(raster, 0, rw::kRasterLockWrite | rw::kRasterLockNoFetch);
    if (!dst) return false;
    const int pitch = api_.raster_stride(raster);
    const unsigned char* src = tex->Pixels;
    for (int y = 0; y < tex->Height; ++y) {
        unsigned char* row = dst + static_cast<std::ptrdiff_t>(y) * pitch;
        for (int x = 0; x < tex->Width; ++x) {
            const unsigned char* s =
                tex->BytesPerPixel == 4 ? src + (static_cast<std::size_t>(y) * tex->Width + x) * 4 : nullptr;
            unsigned char r, g, b, a;
            if (s) {
                r = s[0], g = s[1], b = s[2], a = s[3];
            } else { // Alpha8: white with alpha
                r = g = b = 255;
                a = src[static_cast<std::size_t>(y) * tex->Width + x];
            }
            unsigned char* d = row + x * 4;
            if (api_.bgra) {
                d[0] = b, d[1] = g, d[2] = r, d[3] = a;
            } else {
                d[0] = r, d[1] = g, d[2] = b, d[3] = a;
            }
        }
    }
    api_.raster_unlock(raster);
    return true;
}

void UiRenderer::update_texture(ImTextureData* tex)
{
    switch (tex->Status) {
    case ImTextureStatus_WantCreate: {
        void* raster = api_.raster_create(tex->Width, tex->Height, 32,
                                          rw::kRasterTypeTexture | api_.raster_format);
        if (!raster || !upload(tex, raster)) {
            if (raster) api_.raster_destroy(raster);
            fail("atlas-failed");
            return;
        }
        rasters_.push_back(raster);
        tex->SetTexID(static_cast<ImTextureID>(reinterpret_cast<std::uintptr_t>(raster)));
        tex->SetStatus(ImTextureStatus_OK);
        break;
    }
    case ImTextureStatus_WantUpdates: {
        void* raster = reinterpret_cast<void*>(static_cast<std::uintptr_t>(tex->GetTexID()));
        if (!raster || !upload(tex, raster)) { // the whole texture: updates are rare and small
            fail("atlas-failed");
            return;
        }
        tex->SetStatus(ImTextureStatus_OK);
        break;
    }
    case ImTextureStatus_WantDestroy: {
        void* raster = reinterpret_cast<void*>(static_cast<std::uintptr_t>(tex->GetTexID()));
        if (raster) {
            api_.raster_destroy(raster);
            rasters_.erase(std::remove(rasters_.begin(), rasters_.end(), raster), rasters_.end());
        }
        tex->SetTexID(ImTextureID_Invalid);
        tex->SetStatus(ImTextureStatus_Destroyed);
        break;
    }
    default:
        break;
    }
}

void UiRenderer::flush(void* raster)
{
    if (ibuf_.empty()) return;
    api_.render_state_set(rw::kStateTextureRaster, raster);
    api_.im2d_render_indexed(rw::kPrimTriList, vbuf_.data(),
                             static_cast<int>(vbuf_.size() / api_.vertex_size), ibuf_.data(),
                             static_cast<int>(ibuf_.size()));
    vbuf_.clear();
    ibuf_.clear();
}

void UiRenderer::render(ImDrawData* data)
{
    if (!available_ || !data) return;
    if (data->Textures)
        for (ImTextureData* tex : *data->Textures) {
            if (tex->Status != ImTextureStatus_OK) update_texture(tex);
            if (!available_) return;
        }
    if (data->CmdLists.Size == 0) return;

    // the game's states, put back after (research R4)
    static const int kStates[] = {rw::kStateTextureRaster, rw::kStateTextureAddress,
                                  rw::kStateZTestEnable,   rw::kStateShadeMode,
                                  rw::kStateZWriteEnable,  rw::kStateTextureFilter,
                                  rw::kStateSrcBlend,      rw::kStateDestBlend,
                                  rw::kStateVertexAlphaEnable, rw::kStateFogEnable,
                                  rw::kStateCullMode};
    std::intptr_t saved[sizeof(kStates) / sizeof(kStates[0])] = {};
    if (api_.render_state_get)
        for (std::size_t i = 0; i < sizeof(kStates) / sizeof(kStates[0]); ++i)
            api_.render_state_get(kStates[i], &saved[i]);

    auto set = [&](int s, std::intptr_t v) { api_.render_state_set(s, reinterpret_cast<void*>(v)); };
    set(rw::kStateZTestEnable, 0);
    set(rw::kStateZWriteEnable, 0);
    set(rw::kStateShadeMode, rw::kShadeGouraud);
    set(rw::kStateVertexAlphaEnable, 1);
    set(rw::kStateSrcBlend, rw::kBlendSrcAlpha);
    set(rw::kStateDestBlend, rw::kBlendInvSrcAlpha);
    set(rw::kStateFogEnable, 0);
    set(rw::kStateCullMode, rw::kCullNone);
    set(rw::kStateTextureAddress, rw::kAddressClamp);
    set(rw::kStateTextureFilter, rw::kFilterLinear);

    const float z = api_.near_screen_z();
    const float rhw = api_.recip_near_z();
    const ImVec2 off = data->DisplayPos;
    const ImVec2 scale = data->FramebufferScale;

    for (int n = 0; n < data->CmdLists.Size; ++n) {
        const ImDrawList* list = data->CmdLists[n];
        for (const ImDrawCmd& cmd : list->CmdBuffer) {
            if (cmd.UserCallback) continue;
            void* raster = reinterpret_cast<void*>(static_cast<std::uintptr_t>(cmd.GetTexID()));
            const ClipRect rect{(cmd.ClipRect.x - off.x) * scale.x, (cmd.ClipRect.y - off.y) * scale.y,
                                (cmd.ClipRect.z - off.x) * scale.x, (cmd.ClipRect.w - off.y) * scale.y};
            if (rect.x2 <= rect.x1 || rect.y2 <= rect.y1) continue;
            for (unsigned int e = 0; e + 2 < cmd.ElemCount; e += 3) {
                ClipVertex tri[3];
                for (int k = 0; k < 3; ++k) {
                    const ImDrawVert& v =
                        list->VtxBuffer[cmd.VtxOffset + list->IdxBuffer[cmd.IdxOffset + e + k]];
                    tri[k] = {(v.pos.x - off.x) * scale.x, (v.pos.y - off.y) * scale.y, v.uv.x,
                              v.uv.y, v.col};
                }
                scratch_.clear();
                clip_triangle(tri[0], tri[1], tri[2], rect, scratch_);
                if (ibuf_.size() + scratch_.size() > 0xFFF0) flush(raster); // 16-bit indices
                for (const ClipVertex& cv : scratch_) {
                    const std::size_t at = vbuf_.size();
                    vbuf_.resize(at + api_.vertex_size);
                    api_.write_vertex(vbuf_.data() + at, cv.x, cv.y, z, rhw, imgui_to_argb(cv.col),
                                      cv.u, cv.v);
                    ibuf_.push_back(static_cast<unsigned short>(at / api_.vertex_size));
                }
            }
            flush(raster);
        }
    }

    if (api_.render_state_get)
        for (std::size_t i = 0; i < sizeof(kStates) / sizeof(kStates[0]); ++i)
            set(kStates[i], saved[i]);
}

void UiRenderer::shutdown(bool release_rw)
{
    if (release_rw)
        for (void* r : rasters_) api_.raster_destroy(r);
    rasters_.clear();
    available_ = false;
    reason_ = "shut down";
}

} // namespace gtasamf::ui
