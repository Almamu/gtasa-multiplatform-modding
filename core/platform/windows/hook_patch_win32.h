// The PC's CodePatcher (specs/004-asi-symbol-hooks research R2, R4, R5): the
// only code in the core that changes game memory, through MinHook. Everything
// else asks the HookRegistry.
#pragma once

#include <cstdint>
#include <string>
#include <windows.h>

#include "common/hook_registry.h"

namespace gtasamf::pc {

class Win32CodePatcher final : public CodePatcher {
public:
  // main_thread: the thread that runs the game loop (0: unknown, so nothing is
  // hooked).
  explicit Win32CodePatcher(DWORD main_thread) : main_thread_(main_thread) {}
  ~Win32CodePatcher() override { shutdown(); }
  Win32CodePatcher(const Win32CodePatcher &) = delete;
  Win32CodePatcher &operator=(const Win32CodePatcher &) = delete;

  bool read(std::uint64_t addr, std::uint8_t *out, std::size_t n) override;
  bool is_code(std::uint64_t addr) override;
  bool on_main_thread() override;
  std::string hook(std::uint64_t addr, void *detour,
                   void **trampoline) override;
  std::string unhook(std::uint64_t addr) override;

  // Releases MinHook once no hook is left (also from the destructor).
  void shutdown();

private:
  DWORD main_thread_;
  bool initialised_ = false;
  int live_ = 0;
};

// The thread that owns this process's top-level window (the game's), or 0 when
// there is none.
DWORD game_window_thread();

} // namespace gtasamf::pc
