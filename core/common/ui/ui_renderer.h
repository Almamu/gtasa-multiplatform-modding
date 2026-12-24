// Draws Dear ImGui through the game's RenderWare Im2D (specs/005-pause-menu-ui research R4,
// contracts/ui-renderer.md): one renderer for every build and renderer, since the game's own menus
// draw through Im2D everywhere. RenderWare is reached only through UiRwApi, so this file has no RW
// or OS headers and is host-tested against a fake table. Clip rectangles are applied on the CPU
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
inline constexpr int kStateTextureRaster = 1;
inline constexpr int kStateTextureAddress = 2;
inline constexpr int kStateZTestEnable = 6;
inline constexpr int kStateShadeMode = 7;
inline constexpr int kStateZWriteEnable = 8;
inline constexpr int kStateTextureFilter = 9;
inline constexpr int kStateSrcBlend = 10;
inline constexpr int kStateDestBlend = 11;
inline constexpr int kStateVertexAlphaEnable = 12;
inline constexpr int kStateFogEnable = 14;
inline constexpr int kStateCullMode = 20;

inline constexpr int kBlendSrcAlpha = 5;
inline constexpr int kBlendInvSrcAlpha = 6;
inline constexpr int kCullNone = 1;
inline constexpr int kAddressClamp = 3;
inline constexpr int kFilterLinear = 2;
inline constexpr int kShadeGouraud = 2;
inline constexpr int kPrimTriList = 3;

inline constexpr int kRasterTypeTexture = 4;
inline constexpr int kRasterFormat8888 = 0x500;
inline constexpr int kRasterLockWrite = 1;
inline constexpr int kRasterLockNoFetch = 4;
} // namespace rw

// What the renderer needs from the game's RenderWare (contracts/ui-renderer.md). Retail fills it
// from the symbols file and RW's device table; sa_modern passes its own at start (embed.h).
struct UiRwApi {
    void* (*raster_create)(int width, int height, int depth, int flags) = nullptr;
    unsigned char* (*raster_lock)(void* raster, int level, int flags) = nullptr;
    void (*raster_unlock)(void* raster) = nullptr;
    void (*raster_destroy)(void* raster) = nullptr;
    int (*raster_stride)(void* raster) = nullptr; // bytes a row, valid while locked
    int (*render_state_set)(int state, void* value) = nullptr;
    int (*render_state_get)(int state, void* value) = nullptr; // optional: restore states after
    int (*im2d_render_indexed)(int prim, void* verts, int nverts, unsigned short* indices,
                               int nindices) = nullptr;
    float (*near_screen_z)() = nullptr;
    float (*recip_near_z)() = nullptr;
    std::uint32_t vertex_size = 0;
    // argb: 0xAARRGGBB (RW's RwIm2DVertex colour)
    void (*write_vertex)(void* dst, float x, float y, float z, float rhw, std::uint32_t argb, float u,
                         float v) = nullptr;
    int raster_format = rw::kRasterFormat8888;
    bool bgra = true; // the locked 8888 raster's byte order is B, G, R, A (D3D9's A8R8G8B8)

    // "" when every member the renderer needs is set, else the first missing one's name.
    std::string missing() const;
};

// A vertex in screen space, as clipping sees it.
struct ClipVertex {
    float x, y, u, v;
    std::uint32_t col; // ImGui's packed colour (R in the low byte)
};
struct ClipRect {
    float x1, y1, x2, y2;
};

// Clips the triangle (a, b, c) to `rect` and appends the result as triangles to `out` (0, 3 or up
// to 7×3 vertices). Pure; exposed for the tests.
void clip_triangle(const ClipVertex& a, const ClipVertex& b, const ClipVertex& c,
                   const ClipRect& rect, std::vector<ClipVertex>& out);

// ImGui's colour (ABGR in memory order R,G,B,A) to RW's 0xAARRGGBB.
std::uint32_t imgui_to_argb(std::uint32_t col);

class UiRenderer {
public:
    // Checks the table; false (with reason()) when a member is missing.
    bool init(const UiRwApi& api);
    // Honours ImGui's texture requests (create, update, destroy) and draws the lists. Never throws;
    // a failed RW call makes the renderer unavailable (reason()).
    void render(ImDrawData* data);
    // Destroys every raster it created (release_rw false: forgets them, RW being gone).
    void shutdown(bool release_rw = true);

    bool available() const { return available_; }
    const std::string& reason() const { return reason_; }

private:
    void update_texture(ImTextureData* tex);
    bool upload(ImTextureData* tex, void* raster);
    void flush(void* raster);
    void fail(std::string why);

    UiRwApi api_;
    bool available_ = false;
    std::string reason_ = "not initialised";
    std::vector<void*> rasters_;
    std::vector<unsigned char> vbuf_;
    std::vector<unsigned short> ibuf_;
    std::vector<ClipVertex> scratch_;
};

} // namespace gtasamf::ui
