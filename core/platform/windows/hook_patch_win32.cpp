#include "hook_patch_win32.h"

#include <cstring>

#include <MinHook.h>

namespace gtasamf::pc {
namespace {

const IMAGE_SECTION_HEADER *sections(const unsigned char *base, WORD &count) {
  const auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(base);
  if (dos->e_magic != IMAGE_DOS_SIGNATURE)
    return nullptr;
  const auto *nt =
      reinterpret_cast<const IMAGE_NT_HEADERS *>(base + dos->e_lfanew);
  if (nt->Signature != IMAGE_NT_SIGNATURE)
    return nullptr;
  count = nt->FileHeader.NumberOfSections;
  return IMAGE_FIRST_SECTION(nt);
}

bool readable(DWORD protect) {
  if (protect & (PAGE_GUARD | PAGE_NOACCESS))
    return false;
  return (protect &
          (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
           PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
}

std::string status(const char *what, MH_STATUS s) {
  return std::string("minhook ") + what + " " + MH_StatusToString(s);
}

BOOL CALLBACK find_window(HWND hwnd, LPARAM out) {
  DWORD pid = 0;
  DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
  if (pid == GetCurrentProcessId() && GetWindow(hwnd, GW_OWNER) == nullptr) {
    *reinterpret_cast<DWORD *>(out) = tid;
    return FALSE;
  }
  return TRUE;
}

} // namespace

bool Win32CodePatcher::read(std::uint64_t addr, std::uint8_t *out,
                            std::size_t n) {
  const auto *p = reinterpret_cast<const unsigned char *>(
      static_cast<std::uintptr_t>(addr));
  MEMORY_BASIC_INFORMATION mbi{};
  if (VirtualQuery(p, &mbi, sizeof(mbi)) == 0 || mbi.State != MEM_COMMIT ||
      !readable(mbi.Protect))
    return false;
  const auto *region_end =
      static_cast<const unsigned char *>(mbi.BaseAddress) + mbi.RegionSize;
  if (p + n > region_end)
    return false;
  std::memcpy(out, p, n);
  return true;
}

bool Win32CodePatcher::is_code(std::uint64_t addr) {
  const auto *base =
      reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
  WORD count = 0;
  const IMAGE_SECTION_HEADER *s = base ? sections(base, count) : nullptr;
  const auto a = static_cast<std::uintptr_t>(addr);
  for (WORD i = 0; s && i < count; ++i) {
    const auto lo =
        reinterpret_cast<std::uintptr_t>(base) + s[i].VirtualAddress;
    const auto size =
        s[i].Misc.VirtualSize ? s[i].Misc.VirtualSize : s[i].SizeOfRawData;
    if (a >= lo && a < lo + size)
      return (s[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
  }
  return false;
}

bool Win32CodePatcher::on_main_thread() {
  return main_thread_ != 0 && GetCurrentThreadId() == main_thread_;
}

std::string Win32CodePatcher::hook(std::uint64_t addr, void *detour,
                                   void **trampoline) {
  if (!initialised_) {
    MH_STATUS s = MH_Initialize();
    if (s != MH_OK && s != MH_ERROR_ALREADY_INITIALIZED)
      return status("init", s);
    initialised_ = true;
  }
  void *target = reinterpret_cast<void *>(static_cast<std::uintptr_t>(addr));
  MH_STATUS s = MH_CreateHook(target, detour, trampoline);
  if (s != MH_OK)
    return status("create", s);
  s = MH_EnableHook(
      target); // suspends the process's other threads while it writes
  if (s != MH_OK) {
    MH_RemoveHook(target);
    return status("enable", s);
  }
  ++live_;
  return {};
}

std::string Win32CodePatcher::unhook(std::uint64_t addr) {
  void *target = reinterpret_cast<void *>(static_cast<std::uintptr_t>(addr));
  MH_STATUS s = MH_DisableHook(target); // writes the original bytes back
  if (s != MH_OK)
    return status("disable", s);
  s = MH_RemoveHook(target);
  if (s != MH_OK)
    return status("remove", s);
  --live_;
  return {};
}

void Win32CodePatcher::shutdown() {
  if (initialised_ && live_ == 0) {
    MH_Uninitialize();
    initialised_ = false;
  }
}

DWORD game_window_thread() {
  DWORD tid = 0;
  EnumWindows(&find_window, reinterpret_cast<LPARAM>(&tid));
  return tid;
}

} // namespace gtasamf::pc
