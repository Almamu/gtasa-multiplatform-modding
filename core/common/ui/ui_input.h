// One frame's input for the UI, from the game's own pad state (specs/005-pause-menu-ui research R5,
// contracts/ui-renderer.md "UiInput"). The game gathers keyboard and mouse into CPad::NewKeyState
// (CKeyboardState) and CPad::NewMouseControllerState (CMouseControllerState) on every platform; the
// core reads them right after CPad::UpdatePads and, while the UI is open, swallows them. Pure: the
// state blobs come in as bytes with their layout.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

struct ImGuiIO;

namespace gtasamf::ui {

// Where the fields are, in bytes. pc_lineage() is the layout of PC's CPad and sa_modern's (the decomp's
// Pad.h; 16-bit keys, so the same on 64-bit). Another game lineage (Android, PS2) gives its own.
struct PadLayout {
    // CKeyboardState: int16 a key, non-zero = down
    std::size_t kb_size;
    std::size_t f1;      // kFunc[0]; F10 = f1 + 9 keys
    std::size_t ascii;   // kAscii[0]
    std::size_t esc, del, home, end, up, down, left, right, backspace, tab, enter, numpad_enter;
    std::size_t lshift, rshift, lctrl, rctrl, lalt, ralt;
    // CMouseControllerState
    std::size_t mouse_size;
    std::size_t lmb, rmb, mmb; // bool8
    std::size_t wheel;         // float
    std::size_t move_x, move_y; // float, this frame's movement

    static PadLayout pc_lineage();
};

struct UiInputFrame {
    float cursor_x = 0, cursor_y = 0;
    bool buttons[3] = {};        // left, right, middle: down
    bool left_clicked = false;   // left newly down
    float wheel = 0;
    bool f10_pressed = false;    // F10 newly down
    std::vector<unsigned int> chars;
    // named keys: down
    bool esc = false, enter = false, backspace = false, tab = false, del = false, home = false,
         end = false, up = false, down = false, left = false, right = false;
    bool shift = false, ctrl = false, alt = false;
};

class UiInput {
public:
    // Reads this frame (new) against the last (old); moves the cursor by the mouse's movement,
    // clamped to the screen.
    UiInputFrame read(const void* new_kb, const void* old_kb, const void* new_mouse,
                      const void* old_mouse, const PadLayout& layout, int screen_w, int screen_h);

    // Gives the frame to ImGui (mouse, buttons, wheel, keys, characters; ImGui draws the cursor).
    static void feed(ImGuiIO& io, const UiInputFrame& f);

    // So the game sees no new input this frame: the keyboard as it was last frame, the mouse's
    // buttons as last frame with no movement or wheel.
    static void swallow(void* new_kb, const void* old_kb, void* new_mouse, const void* old_mouse,
                        const PadLayout& layout);

    // The cursor for the next read, in screen pixels (the menu's own cursor while the UI is closed);
    // that read then ignores the mouse's movement.
    void set_cursor(float x, float y) { cx_ = x, cy_ = y, absolute_ = true; }

private:
    float cx_ = -1, cy_ = -1; // -1: centre on the first read
    // This reader's own last frame: while the UI swallows input the game's "old" state is stale, so a
    // key counts as newly down only if it was up in both.
    std::vector<unsigned char> last_kb_;
    bool last_lmb_ = false;
    bool absolute_ = false;
};

} // namespace gtasamf::ui
