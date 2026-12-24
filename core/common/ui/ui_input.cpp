#include "common/ui/ui_input.h"

#include <algorithm>
#include <cstring>

#include "imgui.h"

namespace gtasamf::ui {

PadLayout PadLayout::pc_lineage()
{
    // The decomp's src/Game/Core/Pad.h, in int16 slots: kFunc[12], kAscii[256] (slot 12), then kESC
    // (268) … kNUMPAD_ENTER (286, "0x23c") … kENTER (301, "0x25a"), kLSHIFT (302) … 312 slots.
    auto k = [](std::size_t slot) { return slot * 2; };
    PadLayout l{};
    l.kb_size = k(312);
    l.f1 = k(0);
    l.ascii = k(12);
    l.esc = k(268);
    l.del = k(270);
    l.home = k(271);
    l.end = k(272);
    l.up = k(275);
    l.down = k(276);
    l.left = k(277);
    l.right = k(278);
    l.numpad_enter = k(286);
    l.backspace = k(298);
    l.tab = k(299);
    l.enter = k(301);
    l.lshift = k(302);
    l.rshift = k(303);
    l.lctrl = k(305);
    l.rctrl = k(306);
    l.lalt = k(307);
    l.ralt = k(308);
    // bool8 ×7, then float m_fWheelMoved, RwV2d m_AmountMoved
    l.mouse_size = 20;
    l.lmb = 0;
    l.rmb = 1;
    l.mmb = 2;
    l.wheel = 8;
    l.move_x = 12;
    l.move_y = 16;
    return l;
}

namespace {

bool key(const void* kb, std::size_t off)
{
    std::int16_t v;
    std::memcpy(&v, static_cast<const unsigned char*>(kb) + off, 2);
    return v != 0;
}

float f32(const void* p, std::size_t off)
{
    float v;
    std::memcpy(&v, static_cast<const unsigned char*>(p) + off, 4);
    return v;
}

bool byte(const void* p, std::size_t off) { return static_cast<const unsigned char*>(p)[off] != 0; }

} // namespace

UiInputFrame UiInput::read(const void* new_kb, const void* old_kb, const void* new_mouse,
                           const void* old_mouse, const PadLayout& l, int screen_w, int screen_h)
{
    UiInputFrame f;
    const float w = static_cast<float>(std::max(screen_w, 1));
    const float h = static_cast<float>(std::max(screen_h, 1));
    if (absolute_) {
        absolute_ = false;
    } else if (cx_ < 0 || cy_ < 0) {
        cx_ = w / 2;
        cy_ = h / 2;
    } else {
        cx_ += f32(new_mouse, l.move_x);
        cy_ += f32(new_mouse, l.move_y);
    }
    cx_ = std::clamp(cx_, 0.0f, w - 1);
    cy_ = std::clamp(cy_, 0.0f, h - 1);
    f.cursor_x = cx_;
    f.cursor_y = cy_;

    f.buttons[0] = byte(new_mouse, l.lmb);
    f.buttons[1] = byte(new_mouse, l.rmb);
    f.buttons[2] = byte(new_mouse, l.mmb);
    f.left_clicked = f.buttons[0] && !byte(old_mouse, l.lmb) && !last_lmb_;
    last_lmb_ = f.buttons[0];
    const unsigned char* last = last_kb_.size() == l.kb_size ? last_kb_.data() : nullptr;
    auto was_down = [&](std::size_t off) { return key(old_kb, off) || (last && key(last, off)); };
    f.wheel = f32(new_mouse, l.wheel);

    f.f10_pressed = key(new_kb, l.f1 + 9 * 2) && !was_down(l.f1 + 9 * 2);
    f.esc = key(new_kb, l.esc);
    f.enter = key(new_kb, l.enter) || key(new_kb, l.numpad_enter);
    f.backspace = key(new_kb, l.backspace);
    f.tab = key(new_kb, l.tab);
    f.del = key(new_kb, l.del);
    f.home = key(new_kb, l.home);
    f.end = key(new_kb, l.end);
    f.up = key(new_kb, l.up);
    f.down = key(new_kb, l.down);
    f.left = key(new_kb, l.left);
    f.right = key(new_kb, l.right);
    f.shift = key(new_kb, l.lshift) || key(new_kb, l.rshift);
    f.ctrl = key(new_kb, l.lctrl) || key(new_kb, l.rctrl);
    f.alt = key(new_kb, l.lalt) || key(new_kb, l.ralt);

    // printable keys newly down (English UI: letters follow Shift)
    for (unsigned int c = 32; c < 127; ++c) {
        const std::size_t off = l.ascii + c * 2;
        if (!key(new_kb, off) || was_down(off)) continue;
        unsigned int ch = c;
        if (ch >= 'A' && ch <= 'Z' && !f.shift) ch = ch - 'A' + 'a';
        else if (ch >= 'a' && ch <= 'z' && f.shift) ch = ch - 'a' + 'A';
        f.chars.push_back(ch);
    }
    const auto* nk = static_cast<const unsigned char*>(new_kb);
    last_kb_.assign(nk, nk + l.kb_size);
    return f;
}

void UiInput::feed(ImGuiIO& io, const UiInputFrame& f)
{
    io.AddMousePosEvent(f.cursor_x, f.cursor_y);
    for (int b = 0; b < 3; ++b) io.AddMouseButtonEvent(b, f.buttons[b]);
    if (f.wheel != 0) io.AddMouseWheelEvent(0, f.wheel);
    io.AddKeyEvent(ImGuiMod_Shift, f.shift);
    io.AddKeyEvent(ImGuiMod_Ctrl, f.ctrl);
    io.AddKeyEvent(ImGuiMod_Alt, f.alt);
    io.AddKeyEvent(ImGuiKey_Escape, f.esc);
    io.AddKeyEvent(ImGuiKey_Enter, f.enter);
    io.AddKeyEvent(ImGuiKey_Backspace, f.backspace);
    io.AddKeyEvent(ImGuiKey_Tab, f.tab);
    io.AddKeyEvent(ImGuiKey_Delete, f.del);
    io.AddKeyEvent(ImGuiKey_Home, f.home);
    io.AddKeyEvent(ImGuiKey_End, f.end);
    io.AddKeyEvent(ImGuiKey_UpArrow, f.up);
    io.AddKeyEvent(ImGuiKey_DownArrow, f.down);
    io.AddKeyEvent(ImGuiKey_LeftArrow, f.left);
    io.AddKeyEvent(ImGuiKey_RightArrow, f.right);
    for (unsigned int c : f.chars) io.AddInputCharacter(c);
}

void UiInput::swallow(void* new_kb, const void* old_kb, void* new_mouse, const void* old_mouse,
                      const PadLayout& l)
{
    std::memcpy(new_kb, old_kb, l.kb_size);
    auto* m = static_cast<unsigned char*>(new_mouse);
    const auto* o = static_cast<const unsigned char*>(old_mouse);
    std::memcpy(m, o, l.wheel); // the bool8 buttons (and their padding)
    const float zero = 0.0f;
    std::memcpy(m + l.wheel, &zero, 4);
    std::memcpy(m + l.move_x, &zero, 4);
    std::memcpy(m + l.move_y, &zero, 4);
}

} // namespace gtasamf::ui
