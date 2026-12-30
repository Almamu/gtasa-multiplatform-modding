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

class PcUi {
public:
  // Looks up every address and starts the UI. `lines` gets the `UI` line
  // (state=available or unavailable reason=…), to be logged after the HOOK
  // lines. hooks_ok: both after-targets installed (else `refused` names the
  // point).
  void init(const SymbolTable &table, bool hooks_ok, const std::string &refused,
            const ui::UiInfo &info, ui::Ui::Log log,
            std::vector<HookLogLine> &lines);
  // The after-hooks' work (main thread, inside 004's guard).
  void after_update_pads();
  void after_draw_menu();
  void
  after_hud_draw(); // 006: after CHud::Draw, in play: the mods' notifications
  // release_rw: at CGame::Shutdown, while RenderWare is alive; false at a later
  // stop.
  void shutdown(bool release_rw);

  ui::Ui &ui() { return ui_; }

private:
  ui::Ui ui_;
  ui::Ui::Log log_;
  std::vector<HookLogLine> *collect_ = nullptr;
  bool started_ = false;
  // the game's globals, from the symbols file
  unsigned char *rs_global_ =
      nullptr;                    // RsGlobal: screenWidth +4, screenHeight +8
  unsigned char *menu_ = nullptr; // FrontEndMenuManager: m_bMenuActive +0x5c,
                                  // WinMousePos +0xe0/+0xe4
  unsigned int *game_state_ = nullptr;
  unsigned char *new_kb_ = nullptr;
  unsigned char *old_kb_ = nullptr;
  unsigned char *new_mouse_ = nullptr;
  unsigned char *old_mouse_ = nullptr;
};

} // namespace gtasamf::pc
