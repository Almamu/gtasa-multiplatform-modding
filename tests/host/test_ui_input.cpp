// 005 T007: the UI's input from the game's pad state (core/common/ui/ui_input),
// with byte blobs in the decomp's CKeyboardState / CMouseControllerState
// layout.
#include "doctest.h"

#include <cstdint>
#include <cstring>
#include <vector>

#include "common/ui/ui_input.h"

using namespace gtasamf::ui;

namespace {

const CPadLayout L = CPadLayout::PcLineage();

struct CPads {
  std::vector<unsigned char> m_NewKb, m_OldKb, m_NewMouse, m_OldMouse;
  CPads()
      : m_NewKb(L.m_nKbSize), m_OldKb(L.m_nKbSize), m_NewMouse(L.m_nMouseSize),
        m_OldMouse(L.m_nMouseSize) {}
  void Key(std::vector<unsigned char> &kb, size_t off, int16_t v) {
    std::memcpy(kb.data() + off, &v, 2);
  }
  void Move(float dx, float dy) {
    std::memcpy(m_NewMouse.data() + L.m_nMoveX, &dx, 4);
    std::memcpy(m_NewMouse.data() + L.m_nMoveY, &dy, 4);
  }
  CUiInputFrame Read(CUiInput &in, int w = 640, int h = 480) {
    return in.Read(m_NewKb.data(), m_OldKb.data(), m_NewMouse.data(),
                   m_OldMouse.data(), L, w, h);
  }
};

} // namespace

TEST_CASE("the layout is the decomp's") {
  CHECK(L.m_nAscii == 0x18);
  CHECK(L.m_nEsc == 0x218);
  CHECK(L.m_nNumpadEnter == 0x23c);
  CHECK(L.m_nEnter == 0x25a);
  CHECK(L.m_nKbSize == 0x270);
  CHECK(L.m_nWheel == 8);
  CHECK(L.m_nMoveX == 12);
  CHECK(L.m_nMoveY == 16);
  CHECK(L.m_nMouseSize == 20);
}

TEST_CASE(
    "the cursor starts centred, follows the movement and stays on screen") {
  CPads p;
  CUiInput in;
  CUiInputFrame f = p.Read(in);
  CHECK(f.m_fCursorX == 320);
  CHECK(f.m_fCursorY == 240);
  p.Move(50, -40);
  f = p.Read(in);
  CHECK(f.m_fCursorX == 370);
  CHECK(f.m_fCursorY == 200);
  p.Move(-10000, 10000);
  f = p.Read(in);
  CHECK(f.m_fCursorX == 0);
  CHECK(f.m_fCursorY == 479);
}

TEST_CASE("buttons, wheel, clicks") {
  CPads p;
  CUiInput in;
  p.m_NewMouse[L.m_nLmb] = 1;
  float wheel = 1.0f;
  std::memcpy(p.m_NewMouse.data() + L.m_nWheel, &wheel, 4);
  CUiInputFrame f = p.Read(in);
  CHECK(f.m_aButtons[0]);
  CHECK_FALSE(f.m_aButtons[1]);
  CHECK(f.m_bLeftClicked);
  CHECK(f.m_fWheel == 1.0f);
  p.m_OldMouse[L.m_nLmb] = 1; // held, not newly down
  f = p.Read(in);
  CHECK(f.m_aButtons[0]);
  CHECK_FALSE(f.m_bLeftClicked);
}

TEST_CASE("F10 only when newly down; characters from kAscii with Shift") {
  CPads p;
  CUiInput in;
  p.Key(p.m_NewKb, L.m_nF1 + 9 * 2, 255);
  CHECK(p.Read(in).m_bF10Pressed);
  p.Key(p.m_OldKb, L.m_nF1 + 9 * 2, 255);
  CHECK_FALSE(p.Read(in).m_bF10Pressed);

  CPads q;
  CUiInput in2;
  q.Key(q.m_NewKb, L.m_nAscii + 'A' * 2, 255);
  CUiInputFrame f = q.Read(in2);
  REQUIRE(f.m_Chars.size() == 1);
  CHECK(f.m_Chars[0] == 'a');
  q.Key(q.m_NewKb, L.m_nLshift, 255);
  CUiInput in3;
  f = q.Read(in3);
  REQUIRE(f.m_Chars.size() == 1);
  CHECK(f.m_Chars[0] == 'A');
  CHECK(f.m_bShift);

  CPads r;
  r.Key(r.m_NewKb, L.m_nEnter, 255);
  r.Key(r.m_NewKb, L.m_nBackspace, 255);
  CUiInput in4;
  f = r.Read(in4);
  CHECK(f.m_bEnter);
  CHECK(f.m_bBackspace);
  CHECK(f.m_Chars.empty());
}

TEST_CASE("swallow: the game sees no new key, no movement, no wheel") {
  CPads p;
  p.Key(p.m_NewKb, L.m_nEsc, 255);
  p.Key(p.m_NewKb, L.m_nAscii + 'W' * 2, 255);
  p.Key(p.m_OldKb, L.m_nAscii + 'S' * 2, 255);
  p.Move(10, 10);
  float wheel = -1.0f;
  std::memcpy(p.m_NewMouse.data() + L.m_nWheel, &wheel, 4);
  p.m_NewMouse[L.m_nLmb] = 1;
  CUiInput::Swallow(p.m_NewKb.data(), p.m_OldKb.data(), p.m_NewMouse.data(),
                    p.m_OldMouse.data(), L);
  CHECK(p.m_NewKb == p.m_OldKb);
  float x, y, w;
  std::memcpy(&x, p.m_NewMouse.data() + L.m_nMoveX, 4);
  std::memcpy(&y, p.m_NewMouse.data() + L.m_nMoveY, 4);
  std::memcpy(&w, p.m_NewMouse.data() + L.m_nWheel, 4);
  CHECK(x == 0);
  CHECK(y == 0);
  CHECK(w == 0);
  CHECK(p.m_NewMouse[L.m_nLmb] == p.m_OldMouse[L.m_nLmb]);
}

TEST_CASE("held while swallowed: F10 and keys are newly down once, though the "
          "game's old state is stale") {
  CPads p;
  CUiInput in;
  p.Key(p.m_NewKb, L.m_nF1 + 9 * 2, 255);
  p.Key(p.m_NewKb, L.m_nAscii + 'X' * 2, 255);
  CUiInputFrame f = p.Read(in);
  CHECK(f.m_bF10Pressed);
  CHECK(f.m_Chars.size() == 1);
  f = p.Read(in); // old still all up (swallowed), new still held
  CHECK_FALSE(f.m_bF10Pressed);
  CHECK(f.m_Chars.empty());
}

TEST_CASE(
    "set_cursor: the next read is there, ignoring that frame's movement") {
  CPads p;
  CUiInput in;
  in.SetCursor(100, 50);
  p.Move(30, 30);
  CUiInputFrame f = p.Read(in);
  CHECK(f.m_fCursorX == 100);
  CHECK(f.m_fCursorY == 50);
  f = p.Read(in);
  CHECK(f.m_fCursorX == 130);
  CHECK(f.m_fCursorY == 80);
}
