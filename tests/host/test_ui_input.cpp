// 005 T007: the UI's input from the game's pad state (core/common/ui/ui_input), with byte blobs in
// the decomp's CKeyboardState / CMouseControllerState layout.
#include "doctest.h"

#include <cstdint>
#include <cstring>
#include <vector>

#include "common/ui/ui_input.h"

using namespace gtasamf::ui;

namespace {

const PadLayout L = PadLayout::pc_lineage();

struct Pads {
    std::vector<unsigned char> new_kb, old_kb, new_mouse, old_mouse;
    Pads()
        : new_kb(L.kb_size), old_kb(L.kb_size), new_mouse(L.mouse_size), old_mouse(L.mouse_size)
    {
    }
    void key(std::vector<unsigned char>& kb, std::size_t off, std::int16_t v)
    {
        std::memcpy(kb.data() + off, &v, 2);
    }
    void move(float dx, float dy)
    {
        std::memcpy(new_mouse.data() + L.move_x, &dx, 4);
        std::memcpy(new_mouse.data() + L.move_y, &dy, 4);
    }
    UiInputFrame read(UiInput& in, int w = 640, int h = 480)
    {
        return in.read(new_kb.data(), old_kb.data(), new_mouse.data(), old_mouse.data(), L, w, h);
    }
};

} // namespace

TEST_CASE("the layout is the decomp's")
{
    CHECK(L.ascii == 0x18);
    CHECK(L.esc == 0x218);
    CHECK(L.numpad_enter == 0x23c);
    CHECK(L.enter == 0x25a);
    CHECK(L.kb_size == 0x270);
    CHECK(L.wheel == 8);
    CHECK(L.move_x == 12);
    CHECK(L.move_y == 16);
    CHECK(L.mouse_size == 20);
}

TEST_CASE("the cursor starts centred, follows the movement and stays on screen")
{
    Pads p;
    UiInput in;
    UiInputFrame f = p.read(in);
    CHECK(f.cursor_x == 320);
    CHECK(f.cursor_y == 240);
    p.move(50, -40);
    f = p.read(in);
    CHECK(f.cursor_x == 370);
    CHECK(f.cursor_y == 200);
    p.move(-10000, 10000);
    f = p.read(in);
    CHECK(f.cursor_x == 0);
    CHECK(f.cursor_y == 479);
}

TEST_CASE("buttons, wheel, clicks")
{
    Pads p;
    UiInput in;
    p.new_mouse[L.lmb] = 1;
    float wheel = 1.0f;
    std::memcpy(p.new_mouse.data() + L.wheel, &wheel, 4);
    UiInputFrame f = p.read(in);
    CHECK(f.buttons[0]);
    CHECK_FALSE(f.buttons[1]);
    CHECK(f.left_clicked);
    CHECK(f.wheel == 1.0f);
    p.old_mouse[L.lmb] = 1; // held, not newly down
    f = p.read(in);
    CHECK(f.buttons[0]);
    CHECK_FALSE(f.left_clicked);
}

TEST_CASE("F10 only when newly down; characters from kAscii with Shift")
{
    Pads p;
    UiInput in;
    p.key(p.new_kb, L.f1 + 9 * 2, 255);
    CHECK(p.read(in).f10_pressed);
    p.key(p.old_kb, L.f1 + 9 * 2, 255);
    CHECK_FALSE(p.read(in).f10_pressed);

    Pads q;
    UiInput in2;
    q.key(q.new_kb, L.ascii + 'A' * 2, 255);
    UiInputFrame f = q.read(in2);
    REQUIRE(f.chars.size() == 1);
    CHECK(f.chars[0] == 'a');
    q.key(q.new_kb, L.lshift, 255);
    UiInput in3;
    f = q.read(in3);
    REQUIRE(f.chars.size() == 1);
    CHECK(f.chars[0] == 'A');
    CHECK(f.shift);

    Pads r;
    r.key(r.new_kb, L.enter, 255);
    r.key(r.new_kb, L.backspace, 255);
    UiInput in4;
    f = r.read(in4);
    CHECK(f.enter);
    CHECK(f.backspace);
    CHECK(f.chars.empty());
}

TEST_CASE("swallow: the game sees no new key, no movement, no wheel")
{
    Pads p;
    p.key(p.new_kb, L.esc, 255);
    p.key(p.new_kb, L.ascii + 'W' * 2, 255);
    p.key(p.old_kb, L.ascii + 'S' * 2, 255);
    p.move(10, 10);
    float wheel = -1.0f;
    std::memcpy(p.new_mouse.data() + L.wheel, &wheel, 4);
    p.new_mouse[L.lmb] = 1;
    UiInput::swallow(p.new_kb.data(), p.old_kb.data(), p.new_mouse.data(), p.old_mouse.data(), L);
    CHECK(p.new_kb == p.old_kb);
    float x, y, w;
    std::memcpy(&x, p.new_mouse.data() + L.move_x, 4);
    std::memcpy(&y, p.new_mouse.data() + L.move_y, 4);
    std::memcpy(&w, p.new_mouse.data() + L.wheel, 4);
    CHECK(x == 0);
    CHECK(y == 0);
    CHECK(w == 0);
    CHECK(p.new_mouse[L.lmb] == p.old_mouse[L.lmb]);
}

TEST_CASE("held while swallowed: F10 and keys are newly down once, though the game's old state is stale")
{
    Pads p;
    UiInput in;
    p.key(p.new_kb, L.f1 + 9 * 2, 255);
    p.key(p.new_kb, L.ascii + 'X' * 2, 255);
    UiInputFrame f = p.read(in);
    CHECK(f.f10_pressed);
    CHECK(f.chars.size() == 1);
    f = p.read(in); // old still all up (swallowed), new still held
    CHECK_FALSE(f.f10_pressed);
    CHECK(f.chars.empty());
}

TEST_CASE("set_cursor: the next read is there, ignoring that frame's movement")
{
    Pads p;
    UiInput in;
    in.set_cursor(100, 50);
    p.move(30, 30);
    UiInputFrame f = p.read(in);
    CHECK(f.cursor_x == 100);
    CHECK(f.cursor_y == 50);
    f = p.read(in);
    CHECK(f.cursor_x == 130);
    CHECK(f.cursor_y == 80);
}
