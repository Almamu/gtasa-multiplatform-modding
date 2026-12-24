// 005 T006: the ImGui → RenderWare Im2D renderer (core/common/ui/ui_renderer) against a fake RW that
// records calls, rasters and vertices; and its CPU clipping.
#include "doctest.h"

#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>

#include "common/ui/ui_renderer.h"
#include "imgui.h"

using namespace gtasamf::ui;

namespace {

struct FakeVertex {
    float x, y, z, rhw;
    std::uint32_t argb;
    float u, v;
};
static_assert(sizeof(FakeVertex) == 28, "PC's RwIm2DVertex");

struct FakeRaster {
    int w, h;
    std::vector<unsigned char> pixels;
    bool locked = false;
};

struct FakeRw {
    std::vector<FakeRaster*> rasters;
    std::map<int, std::intptr_t> state; // current render states
    std::vector<int> prims;
    std::vector<FakeVertex> verts;       // every vertex drawn
    std::vector<void*> draw_rasters;     // the texture raster at each draw
    bool fail_create = false;
    int destroyed = 0;
} g;

void* create(int w, int h, int, int)
{
    if (g.fail_create) return nullptr;
    auto* r = new FakeRaster{w, h, std::vector<unsigned char>(static_cast<std::size_t>(w) * h * 4)};
    g.rasters.push_back(r);
    return r;
}
unsigned char* lock(void* r, int, int)
{
    auto* fr = static_cast<FakeRaster*>(r);
    fr->locked = true;
    return fr->pixels.data();
}
void unlock(void* r) { static_cast<FakeRaster*>(r)->locked = false; }
void destroy(void* r)
{
    ++g.destroyed;
    for (auto& p : g.rasters)
        if (p == r) {
            delete p;
            p = nullptr;
        }
}
int stride(void* r) { return static_cast<FakeRaster*>(r)->w * 4; }
int set_state(int s, void* v)
{
    g.state[s] = reinterpret_cast<std::intptr_t>(v);
    return 1;
}
int get_state(int s, void* out)
{
    *static_cast<std::intptr_t*>(out) = g.state.count(s) ? g.state[s] : 0;
    return 1;
}
int draw(int prim, void* verts, int n, unsigned short* idx, int ni)
{
    g.prims.push_back(prim);
    g.draw_rasters.push_back(reinterpret_cast<void*>(g.state[rw::kStateTextureRaster]));
    auto* v = static_cast<FakeVertex*>(verts);
    for (int i = 0; i < ni; ++i) {
        REQUIRE(idx[i] < n);
        g.verts.push_back(v[idx[i]]);
    }
    return 1;
}
float nearz() { return 0.5f; }
float recipz() { return 2.0f; }
void write(void* dst, float x, float y, float z, float rhw, std::uint32_t argb, float u, float v)
{
    FakeVertex fv{x, y, z, rhw, argb, u, v};
    std::memcpy(dst, &fv, sizeof(fv));
}

UiRwApi api()
{
    UiRwApi a;
    a.raster_create = &create;
    a.raster_lock = &lock;
    a.raster_unlock = &unlock;
    a.raster_destroy = &destroy;
    a.raster_stride = &stride;
    a.render_state_set = &set_state;
    a.render_state_get = &get_state;
    a.im2d_render_indexed = &draw;
    a.near_screen_z = &nearz;
    a.recip_near_z = &recipz;
    a.vertex_size = sizeof(FakeVertex);
    a.write_vertex = &write;
    return a;
}

void reset() { g = FakeRw{}; }

// One ImGui frame with a filled rectangle and some text on the foreground list.
void frame(UiRenderer& r, ImVec2 clip_min = ImVec2(0, 0), ImVec2 clip_max = ImVec2(640, 480))
{
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(640, 480);
    io.DeltaTime = 1.0f / 60;
    ImGui::NewFrame();
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    dl->PushClipRect(clip_min, clip_max);
    dl->AddRectFilled(ImVec2(10, 400), ImVec2(200, 460), IM_COL32(255, 0, 0, 128));
    dl->AddText(ImVec2(12, 420), IM_COL32(255, 255, 255, 255), "gtasamf 0.3.0");
    dl->PopClipRect();
    ImGui::Render();
    r.render(ImGui::GetDrawData());
}

struct Context {
    Context()
    {
        reset();
        ImGui::CreateContext();
        ImGui::GetIO().BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
        ImGui::GetIO().IniFilename = nullptr;
    }
    ~Context() { ImGui::DestroyContext(); }
};

} // namespace

TEST_CASE("the table must be complete")
{
    UiRwApi a;
    CHECK(a.missing() == "raster_create");
    a = api();
    CHECK(a.missing().empty());
    a.write_vertex = nullptr;
    CHECK(a.missing() == "write_vertex");
    a = api();
    a.render_state_get = nullptr; // optional
    CHECK(a.missing().empty());
    UiRenderer r;
    UiRwApi broken = api();
    broken.im2d_render_indexed = nullptr;
    CHECK_FALSE(r.init(broken));
    CHECK(r.reason() == "rw-api-incomplete im2d_render_indexed");
}

TEST_CASE("colours: ImGui ABGR to RW ARGB")
{
    CHECK(imgui_to_argb(IM_COL32(0x11, 0x22, 0x33, 0x44)) == 0x44112233u);
    CHECK(imgui_to_argb(IM_COL32(255, 0, 0, 128)) == 0x80ff0000u);
}

TEST_CASE("clipping: inside unchanged, outside dropped, crossing split inside the rectangle")
{
    const ClipRect rect{0, 0, 100, 100};
    std::vector<ClipVertex> out;
    ClipVertex a{10, 10, 0, 0, 0xffffffff}, b{90, 10, 1, 0, 0xffffffff}, c{10, 90, 0, 1, 0xffffffff};
    clip_triangle(a, b, c, rect, out);
    REQUIRE(out.size() == 3);
    CHECK(out[0].x == 10);
    CHECK(out[1].u == 1);

    out.clear();
    ClipVertex d{110, 10, 0, 0, 0}, e{190, 10, 0, 0, 0}, f{110, 90, 0, 0, 0};
    clip_triangle(d, e, f, rect, out);
    CHECK(out.empty());

    out.clear();
    ClipVertex g1{50, 50, 0, 0, 0xff0000ff}, g2{150, 50, 1, 0, 0xff0000ff}, g3{50, 150, 0, 1, 0xff0000ff};
    clip_triangle(g1, g2, g3, rect, out);
    REQUIRE(out.size() >= 3);
    CHECK(out.size() % 3 == 0);
    for (const ClipVertex& v : out) {
        CHECK(v.x >= 0);
        CHECK(v.x <= 100.0001f);
        CHECK(v.y >= 0);
        CHECK(v.y <= 100.0001f);
        CHECK(v.u >= 0);
        CHECK(v.u <= 0.5001f); // interpolated: at x=100 the edge is half way
    }
}

TEST_CASE("a frame: the atlas becomes a raster, triangles drawn, states set and restored")
{
    Context ctx;
    g.state[rw::kStateZTestEnable] = 1; // the game's states before the UI draws
    g.state[rw::kStateTextureRaster] = 0x1234;
    UiRenderer r;
    REQUIRE(r.init(api()));
    frame(r);
    CHECK(r.available());
    REQUIRE(g.rasters.size() >= 1); // the font atlas
    CHECK(g.rasters[0]->w > 0);
    CHECK_FALSE(g.rasters[0]->locked);
    REQUIRE_FALSE(g.prims.empty());
    for (int p : g.prims) CHECK(p == rw::kPrimTriList);
    CHECK(g.verts.size() % 3 == 0);
    CHECK(g.verts.size() >= 6);
    bool red = false;
    for (const FakeVertex& v : g.verts) {
        CHECK(v.z == 0.5f);
        CHECK(v.rhw == 2.0f);
        red = red || v.argb == 0x80ff0000u;
    }
    CHECK(red);
    for (void* tex : g.draw_rasters) CHECK(tex == g.rasters[0]); // drawn with the atlas
    CHECK(g.state[rw::kStateZTestEnable] == 1);                  // restored
    CHECK(g.state[rw::kStateTextureRaster] == 0x1234);
    r.shutdown();
    CHECK(g.destroyed >= 1);
}

TEST_CASE("clip rectangles reach the output: nothing drawn outside them")
{
    Context ctx;
    UiRenderer r;
    REQUIRE(r.init(api()));
    frame(r, ImVec2(0, 0), ImVec2(100, 430)); // cuts the rectangle and text
    REQUIRE_FALSE(g.verts.empty());
    for (const FakeVertex& v : g.verts) {
        CHECK(v.x <= 100.001f);
        CHECK(v.y <= 430.001f);
    }
    r.shutdown();
}

TEST_CASE("a failing raster_create makes the renderer unavailable, without throwing or drawing")
{
    Context ctx;
    g.fail_create = true;
    UiRenderer r;
    REQUIRE(r.init(api()));
    frame(r);
    CHECK_FALSE(r.available());
    CHECK(r.reason() == "atlas-failed");
    CHECK(g.prims.empty());
    r.shutdown();
}
