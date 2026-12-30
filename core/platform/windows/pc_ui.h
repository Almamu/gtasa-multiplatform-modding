// The retail PC's side of the UI (specs/005-pause-menu-ui, T014): RenderWare,
// the pads and the menu reached by the symbols file (Principle VIII), and the
// two after-hooks' work. Everything PC 1.0 specific about the UI lives here.
#pragma once

#include <string>
#include <vector>

#include "common/hook_registry.h"
#include "common/symbol_table.h"
#include "common/ui/ui.h"
#include "ui_guard_win32.h"

namespace gtasamf::pc {

class CPcUi {
public:
  // Looks up every address and starts the UI. `lines` gets the `UI` line
  // (state=available or unavailable reason=…), to be logged after the HOOK
  // lines. hooks_ok: both after-targets installed (else `refused` names the
  // point).
  void Init(const CSymbolTable &table, bool hooksOk, const std::string &refused,
            const ui::CUiInfo &info, ui::CUi::Log log,
            std::vector<CHookLogLine> &lines);
  // The after-hooks' work (main thread, inside 004's guard).
  void AfterUpdatePads();
  void AfterDrawMenu();
  void
  AfterHudDraw(); // 006: after CHud::Draw, in play: the mods' notifications
  // release_rw: at CGame::Shutdown, while RenderWare is alive; false at a later
  // stop.
  void Shutdown(bool releaseRw);

  ui::CUi &Ui() { return m_Ui; }

private:
  ui::CUi m_Ui;
  ui::CUi::Log m_Log;
  std::vector<CHookLogLine> *m_Collect = nullptr;
  bool m_bStarted = false;
  // the game's globals, from the symbols file
  unsigned char *m_pRsGlobal =
      nullptr;                      // RsGlobal: screenWidth +4, screenHeight +8
  unsigned char *m_pMenu = nullptr; // FrontEndMenuManager: m_bMenuActive +0x5c,
                                    // WinMousePos +0xe0/+0xe4
  unsigned int *m_pGameState = nullptr;
  unsigned char *m_pNewKb = nullptr;
  unsigned char *m_pOldKb = nullptr;
  unsigned char *m_pNewMouse = nullptr;
  unsigned char *m_pOldMouse = nullptr;
};

} // namespace gtasamf::pc
