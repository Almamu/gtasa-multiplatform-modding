// One frame's input for the UI, from the game's own pad state
// (specs/005-pause-menu-ui research R5, contracts/ui-renderer.md "UiInput").
// The game gathers keyboard and mouse into CPad::NewKeyState (CKeyboardState)
// and CPad::NewMouseControllerState (CMouseControllerState) on every platform;
// the core reads them right after CPad::UpdatePads and, while the UI is open,
// swallows them. Pure: the state blobs come in as bytes with their layout.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

struct ImGuiIO;

namespace gtasamf::ui {

// Where the fields are, in bytes. pc_lineage() is the layout of PC's CPad and
// sa_modern's (the decomp's Pad.h; 16-bit keys, so the same on 64-bit). Another
// game lineage (Android, PS2) gives its own.
struct CPadLayout {
  // CKeyboardState: int16 a key, non-zero = down
  size_t m_nKbSize;
  size_t m_nF1;    // kFunc[0]; F10 = f1 + 9 keys
  size_t m_nAscii; // kAscii[0]
  size_t m_nEsc, m_nDel, m_nHome, m_nEnd, m_nUp, m_nDown, m_nLeft, m_nRight,
      m_nBackspace, m_nTab, m_nEnter, m_nNumpadEnter;
  size_t m_nLshift, m_nRshift, m_nLctrl, m_nRctrl, m_nLalt, m_nRalt;
  // CMouseControllerState
  size_t m_nMouseSize;
  size_t m_nLmb, m_nRmb, m_nMmb; // bool8
  size_t m_nWheel;               // float
  size_t m_nMoveX, m_nMoveY;     // float, this frame's movement

  static CPadLayout PcLineage();
};

struct CUiInputFrame {
  float m_fCursorX = 0, m_fCursorY = 0;
  bool m_aButtons[3] = {};     // left, right, middle: down
  bool m_bLeftClicked = false; // left newly down
  float m_fWheel = 0;
  bool m_bF10Pressed = false; // F10 newly down
  std::vector<unsigned int> m_Chars;
  // named keys: down
  bool m_bEsc = false, m_bEnter = false, m_bBackspace = false, m_bTab = false,
       m_bDel = false, m_bHome = false, m_bEnd = false, m_bUp = false,
       m_bDown = false, m_bLeft = false, m_bRight = false;
  bool m_bShift = false, m_bCtrl = false, m_bAlt = false;
};

class CUiInput {
public:
  // Reads this frame (new) against the last (old); moves the cursor by the
  // mouse's movement, clamped to the screen.
  CUiInputFrame Read(const void *pNewKb, const void *pOldKb,
                     const void *pNewMouse, const void *pOldMouse,
                     const CPadLayout &layout, int screenW, int screenH);

  // Gives the frame to ImGui (mouse, buttons, wheel, keys, characters; ImGui
  // draws the cursor).
  static void Feed(ImGuiIO &io, const CUiInputFrame &f);

  // So the game sees no new input this frame: the keyboard as it was last
  // frame, the mouse's buttons as last frame with no movement or wheel.
  static void Swallow(void *pNewKb, const void *pOldKb, void *pNewMouse,
                      const void *pOldMouse, const CPadLayout &layout);

  // The cursor for the next read, in screen pixels (the menu's own cursor while
  // the UI is closed); that read then ignores the mouse's movement.
  void SetCursor(float x, float y) { m_fCx = x, m_fCy = y, m_bAbsolute = true; }

private:
  float m_fCx = -1, m_fCy = -1; // -1: centre on the first read
  // This reader's own last frame: while the UI swallows input the game's "old"
  // state is stale, so a key counts as newly down only if it was up in both.
  std::vector<unsigned char> m_LastKb;
  bool m_bLastLmb = false;
  bool m_bAbsolute = false;
};

} // namespace gtasamf::ui
