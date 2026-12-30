// The debug menu (spec 006, US5, T055; research R11): a window of gtasamf's
// own, not a mod. Each running mod's debug entries (integers, decimals,
// toggles, texts, actions) under its name, edited in place: a change is written
// to the mod's memory at once, so the mod sees it on its next frame. Below
// them, the framework's own section: every mod's state and time per frame
// (FR-020). The rows are built by pure functions so tests can check them
// without drawing.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "common/mods/mod_manager.h"
#include "common/ui/ui.h"

namespace gtasamf::ui {

struct CDebugRow {
  mods::Handle m_Handle = 0;
  mods::eDebugKind m_Kind = mods::DEBUG_KIND_I32;
  std::string m_Name;
  int32_t m_nI = 0, m_nImin = 0,
          m_nImax = 0; // an integer, or a toggle (0 or 1)
  float m_fF = 0, m_fFmin = 0, m_fFmax = 0;
  std::string m_Text;
  uint32_t m_nCapacity = 0; // a text's buffer, with its terminating NUL
  int32_t m_nAction = 0;
};

struct CDebugSection {
  mods::OwnerId m_Owner = -1;
  std::string m_Id, m_Name;
  std::vector<CDebugRow> m_Rows; // in registration order
};

struct CFrameworkRow {
  std::string m_Id, m_Name, m_State; // state as the Mods window words it
  uint64_t m_nFrames = 0, m_nAvgUs = 0, m_nMaxUs = 0;
  uint32_t m_nFaults = 0;
};

// The running mods that registered entries, with each entry's current value
// read from its mod.
std::vector<CDebugSection> DebugSections(mods::CModManager &manager);
// Every mod, for the framework's section.
std::vector<CFrameworkRow> FrameworkRows(const mods::CModManager &manager);

// A change from the menu, written to the mod's memory: an integer or a decimal
// is clamped to the entry's range, a toggle becomes 0 or 1, a text is cut to
// the buffer (always NUL-terminated). False when the entry is gone or its mod
// isn't running.
bool DebugSetI32(mods::CModManager &manager, mods::OwnerId owner,
                 mods::Handle entry, int32_t value);
bool DebugSetF32(mods::CModManager &manager, mods::OwnerId owner,
                 mods::Handle entry, float value);
bool DebugSetBool(mods::CModManager &manager, mods::OwnerId owner,
                  mods::Handle entry, bool value);
bool DebugSetText(mods::CModManager &manager, mods::OwnerId owner,
                  mods::Handle entry, const std::string &value);

// The window, for the given manager (nullptr: mods are unavailable).
void DrawDebugWindow(mods::CModManager *pManager, const CUiInfo &info,
                     const std::string &label, CUiRect area);
// What the mods session hands the UI (set_debug_window): the window for the
// session's manager.
void DrawSessionDebugWindow(const CUiInfo &info, const std::string &label,
                            CUiRect area);

} // namespace gtasamf::ui
