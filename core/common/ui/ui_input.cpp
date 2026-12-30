#include "common/ui/ui_input.h"

#include <algorithm>
#include <cstring>

#include "imgui.h"

namespace gtasamf::ui {

CPadLayout CPadLayout::PcLineage() {
  // The decomp's src/Game/Core/Pad.h, in int16 slots: kFunc[12], kAscii[256]
  // (slot 12), then kESC (268) … kNUMPAD_ENTER (286, "0x23c") … kENTER (301,
  // "0x25a"), kLSHIFT (302) … 312 slots.
  auto k = [](size_t slot) { return slot * 2; };
  CPadLayout l{};
  l.m_nKbSize = k(312);
  l.m_nF1 = k(0);
  l.m_nAscii = k(12);
  l.m_nEsc = k(268);
  l.m_nDel = k(270);
  l.m_nHome = k(271);
  l.m_nEnd = k(272);
  l.m_nUp = k(275);
  l.m_nDown = k(276);
  l.m_nLeft = k(277);
  l.m_nRight = k(278);
  l.m_nNumpadEnter = k(286);
  l.m_nBackspace = k(298);
  l.m_nTab = k(299);
  l.m_nEnter = k(301);
  l.m_nLshift = k(302);
  l.m_nRshift = k(303);
  l.m_nLctrl = k(305);
  l.m_nRctrl = k(306);
  l.m_nLalt = k(307);
  l.m_nRalt = k(308);
  // bool8 ×7, then float m_fWheelMoved, RwV2d m_AmountMoved
  l.m_nMouseSize = 20;
  l.m_nLmb = 0;
  l.m_nRmb = 1;
  l.m_nMmb = 2;
  l.m_nWheel = 8;
  l.m_nMoveX = 12;
  l.m_nMoveY = 16;
  return l;
}

namespace {

bool Key(const void *pKb, size_t off) {
  int16_t v;
  std::memcpy(&v, static_cast<const unsigned char *>(pKb) + off, 2);
  return v != 0;
}

float F32(const void *p_, size_t off) {
  float v;
  std::memcpy(&v, static_cast<const unsigned char *>(p_) + off, 4);
  return v;
}

bool Byte(const void *p_, size_t off) {
  return static_cast<const unsigned char *>(p_)[off] != 0;
}

} // namespace

CUiInputFrame CUiInput::Read(const void *pNewKb, const void *pOldKb,
                             const void *pNewMouse, const void *pOldMouse,
                             const CPadLayout &l, int screenW, int screenH) {
  CUiInputFrame f;
  const float w = static_cast<float>(std::max(screenW, 1));
  const float h = static_cast<float>(std::max(screenH, 1));
  if (m_bAbsolute) {
    m_bAbsolute = false;
  } else if (m_fCx < 0 || m_fCy < 0) {
    m_fCx = w / 2;
    m_fCy = h / 2;
  } else {
    m_fCx += F32(pNewMouse, l.m_nMoveX);
    m_fCy += F32(pNewMouse, l.m_nMoveY);
  }
  m_fCx = std::clamp(m_fCx, 0.0f, w - 1);
  m_fCy = std::clamp(m_fCy, 0.0f, h - 1);
  f.m_fCursorX = m_fCx;
  f.m_fCursorY = m_fCy;

  f.m_aButtons[0] = Byte(pNewMouse, l.m_nLmb);
  f.m_aButtons[1] = Byte(pNewMouse, l.m_nRmb);
  f.m_aButtons[2] = Byte(pNewMouse, l.m_nMmb);
  f.m_bLeftClicked =
      f.m_aButtons[0] && !Byte(pOldMouse, l.m_nLmb) && !m_bLastLmb;
  m_bLastLmb = f.m_aButtons[0];
  const unsigned char *pLast =
      m_LastKb.size() == l.m_nKbSize ? m_LastKb.data() : nullptr;
  auto wasDown = [&](size_t off) {
    return Key(pOldKb, off) || (pLast && Key(pLast, off));
  };
  f.m_fWheel = F32(pNewMouse, l.m_nWheel);

  f.m_bF10Pressed = Key(pNewKb, l.m_nF1 + 9 * 2) && !wasDown(l.m_nF1 + 9 * 2);
  f.m_bEsc = Key(pNewKb, l.m_nEsc);
  f.m_bEnter = Key(pNewKb, l.m_nEnter) || Key(pNewKb, l.m_nNumpadEnter);
  f.m_bBackspace = Key(pNewKb, l.m_nBackspace);
  f.m_bTab = Key(pNewKb, l.m_nTab);
  f.m_bDel = Key(pNewKb, l.m_nDel);
  f.m_bHome = Key(pNewKb, l.m_nHome);
  f.m_bEnd = Key(pNewKb, l.m_nEnd);
  f.m_bUp = Key(pNewKb, l.m_nUp);
  f.m_bDown = Key(pNewKb, l.m_nDown);
  f.m_bLeft = Key(pNewKb, l.m_nLeft);
  f.m_bRight = Key(pNewKb, l.m_nRight);
  f.m_bShift = Key(pNewKb, l.m_nLshift) || Key(pNewKb, l.m_nRshift);
  f.m_bCtrl = Key(pNewKb, l.m_nLctrl) || Key(pNewKb, l.m_nRctrl);
  f.m_bAlt = Key(pNewKb, l.m_nLalt) || Key(pNewKb, l.m_nRalt);

  // printable keys newly down (English UI: letters follow Shift)
  for (unsigned int c = 32; c < 127; ++c) {
    const size_t off = l.m_nAscii + c * 2;
    if (!Key(pNewKb, off) || wasDown(off))
      continue;
    unsigned int ch = c;
    if (ch >= 'A' && ch <= 'Z' && !f.m_bShift)
      ch = ch - 'A' + 'a';
    else if (ch >= 'a' && ch <= 'z' && f.m_bShift)
      ch = ch - 'a' + 'A';
    f.m_Chars.push_back(ch);
  }
  const auto *pNk = static_cast<const unsigned char *>(pNewKb);
  m_LastKb.assign(pNk, pNk + l.m_nKbSize);
  return f;
}

void CUiInput::Feed(ImGuiIO &io, const CUiInputFrame &f) {
  io.AddMousePosEvent(f.m_fCursorX, f.m_fCursorY);
  for (int b = 0; b < 3; ++b)
    io.AddMouseButtonEvent(b, f.m_aButtons[b]);
  if (f.m_fWheel != 0)
    io.AddMouseWheelEvent(0, f.m_fWheel);
  io.AddKeyEvent(ImGuiMod_Shift, f.m_bShift);
  io.AddKeyEvent(ImGuiMod_Ctrl, f.m_bCtrl);
  io.AddKeyEvent(ImGuiMod_Alt, f.m_bAlt);
  io.AddKeyEvent(ImGuiKey_Escape, f.m_bEsc);
  io.AddKeyEvent(ImGuiKey_Enter, f.m_bEnter);
  io.AddKeyEvent(ImGuiKey_Backspace, f.m_bBackspace);
  io.AddKeyEvent(ImGuiKey_Tab, f.m_bTab);
  io.AddKeyEvent(ImGuiKey_Delete, f.m_bDel);
  io.AddKeyEvent(ImGuiKey_Home, f.m_bHome);
  io.AddKeyEvent(ImGuiKey_End, f.m_bEnd);
  io.AddKeyEvent(ImGuiKey_UpArrow, f.m_bUp);
  io.AddKeyEvent(ImGuiKey_DownArrow, f.m_bDown);
  io.AddKeyEvent(ImGuiKey_LeftArrow, f.m_bLeft);
  io.AddKeyEvent(ImGuiKey_RightArrow, f.m_bRight);
  for (unsigned int c : f.m_Chars)
    io.AddInputCharacter(c);
}

void CUiInput::Swallow(void *pNewKb, const void *pOldKb, void *pNewMouse,
                       const void *pOldMouse, const CPadLayout &l) {
  std::memcpy(pNewKb, pOldKb, l.m_nKbSize);
  auto *pM = static_cast<unsigned char *>(pNewMouse);
  const auto *pO = static_cast<const unsigned char *>(pOldMouse);
  std::memcpy(pM, pO, l.m_nWheel); // the bool8 buttons (and their padding)
  const float zero = 0.0f;
  std::memcpy(pM + l.m_nWheel, &zero, 4);
  std::memcpy(pM + l.m_nMoveX, &zero, 4);
  std::memcpy(pM + l.m_nMoveY, &zero, 4);
}

} // namespace gtasamf::ui
