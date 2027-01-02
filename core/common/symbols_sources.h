// The choice between the game build's two symbols sources (spec 010 FR-005):
// the SDK v1 game manifest (`<exe>.modding.txt`) and the legacy symbols file
// (`<exe>.symbols.txt`, spec 003). Platform-neutral and pure, so the host tests
// cover every combination; the PC backend only finds the files, loads each and
// calls this.
//
// Soft fallback: the manifest is used only when it loads cleanly; otherwise the
// legacy file is tried. When neither loads, the result reported is the
// manifest's failure when the manifest file exists (its reason isn't Missing),
// else the legacy file's; with neither file present, Missing with the
// manifest's path (the preferred source). Both inputs are one backend's two
// load attempts (m_bApplicable set); the chosen result is returned whole, so
// the log names the file the result came from (010's log-format-delta.md).
#pragma once

#include "common/core_start.h"

namespace gtasamf {

inline CSymbolsLoad SelectSymbolsLoad(CSymbolsLoad modding,
                                      CSymbolsLoad legacy) {
  if (modding.m_Table.Loaded())
    return modding;
  if (legacy.m_Table.Loaded())
    return legacy;
  if (modding.m_Table.Reason() != SYMBOLS_MISSING ||
      legacy.m_Table.Reason() == SYMBOLS_MISSING)
    return modding;
  return legacy;
}

} // namespace gtasamf
