// Retail's side of the gang-war policy (spec 006, research R9, task T045;
// constitution VIII): the core's five gang-war functions
// (common/mods/gang_wars) reach PC 1.0 through a gtasamf_embed_gang_wars filled
// from the symbols file, and run as **replace** hooks at the start of the
// game's five functions, installed while a mod's policy differs from the game's
// rules and removed when it's back to them. Only function-start hooks and named
// data. PC DLL only.
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "common/hook_registry.h"
#include "common/mods/game_backend.h"
#include "common/symbol_table.h"
#include "gtasamf/embed.h"

namespace gtasamf::pc {

class CPcGangWars {
public:
  using Log = std::function<void(const CHookLogLine &)>;

  // Resolves the names; false (the gangs capability off) when one is missing.
  bool Init(const CSymbolTable &table);
  bool Available() const { return m_bAvailable; }
  // Where the hooks go and where their HOOK lines are written; set once the
  // patcher exists.
  void SetPatcher(CCodePatcher *pPatcher, Log log);
  // Installs the replace hooks when the policy first differs from the game's,
  // removes them when it's back.
  void Apply(const mods::CGangPolicy &policy);
  // At stop: every hook removed (HOOK_REMOVED lines).
  void Remove();

private:
  bool m_bAvailable = false;
  gtasamf_embed_gang_wars m_Access{};
  std::vector<std::pair<std::string, uint64_t>>
      m_Functions; // the five, by name
  CCodePatcher *m_pPatcher = nullptr;
  Log m_Log;
  std::unique_ptr<CHookRegistry> m_Registry;
};

} // namespace gtasamf::pc
