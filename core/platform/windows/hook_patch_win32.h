// The PC's CodePatcher (specs/004-asi-symbol-hooks research R2, R4, R5): the
// only code in the core that changes game memory, through MinHook. Everything
// else asks the HookRegistry.
#pragma once

#include <cstdint>
#include <string>
#include <windows.h>

#include "common/hook_registry.h"

namespace gtasamf::pc {

class CWin32CodePatcher final : public CCodePatcher {
public:
  // main_thread: the thread that runs the game loop (0: unknown, so nothing is
  // hooked).
  explicit CWin32CodePatcher(DWORD mainThread) : m_nMainThread(mainThread) {}
  ~CWin32CodePatcher() override { Shutdown(); }
  CWin32CodePatcher(const CWin32CodePatcher &) = delete;
  CWin32CodePatcher &operator=(const CWin32CodePatcher &) = delete;

  bool Read(uint64_t addr, uint8_t *pOut, size_t n) override;
  bool IsCode(uint64_t addr) override;
  bool OnMainThread() override;
  std::string Hook(uint64_t addr, void *pDetour, void **pTrampoline) override;
  std::string Unhook(uint64_t addr) override;

  // Releases MinHook once no hook is left (also from the destructor).
  void Shutdown();

private:
  DWORD m_nMainThread;
  bool m_bInitialised = false;
  int m_nLive = 0;
};

// The thread that owns this process's top-level window (the game's), or 0 when
// there is none.
DWORD GameWindowThread();

} // namespace gtasamf::pc
