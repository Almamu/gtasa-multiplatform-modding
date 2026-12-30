// Spec 008 on retail PC 1.0: the resource packs' hooks and the streaming table
// over named data (contracts/embed-resources.md). Every target is a function
// start or a datum from the symbols file, named by key (GTASAMF_SYMBOL); a kind
// is available only if all of its targets and data resolve.
#pragma once

#include <filesystem>
#include <functional>
#include <memory>
#include <vector>

#include "common/hook_registry.h"
#include "common/resources/resource_backend.h"
#include "common/resources/resources_session.h"
#include "common/symbol_table.h"

namespace gtasamf::pc {

class CPcResources {
public:
  using Log = std::function<void(const CHookLogLine &)>;

  // Hooks the targets of the archives, loose, sounds and tracks kinds; logs a
  // HOOK line per target.
  void Install(CCodePatcher &patcher, const CSymbolTable &table,
               const std::filesystem::path &gameRoot, Log log);
  void Remove(Log log);

  resources::session::CKinds Kinds() const { return m_Kinds; }
  resources::CStreamingAccess *Streaming();

private:
  resources::session::CKinds m_Kinds;
  std::unique_ptr<CHookRegistry> m_Archives, m_Loose, m_Sounds, m_Tracks;
};

} // namespace gtasamf::pc
