#include "hook_patch_win32.h"

#include <cstring>

#include <MinHook.h>

namespace gtasamf::pc {
namespace {

const IMAGE_SECTION_HEADER *Sections(const unsigned char *pBase, WORD &count) {
  const auto *pDos = reinterpret_cast<const IMAGE_DOS_HEADER *>(pBase);
  if (pDos->e_magic != IMAGE_DOS_SIGNATURE)
    return nullptr;
  const auto *pNt =
      reinterpret_cast<const IMAGE_NT_HEADERS *>(pBase + pDos->e_lfanew);
  if (pNt->Signature != IMAGE_NT_SIGNATURE)
    return nullptr;
  count = pNt->FileHeader.NumberOfSections;
  return IMAGE_FIRST_SECTION(pNt);
}

bool Readable(DWORD protect) {
  if (protect & (PAGE_GUARD | PAGE_NOACCESS))
    return false;
  return (protect &
          (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
           PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
}

std::string Status(const char *pWhat, MH_STATUS s) {
  return std::string("minhook ") + pWhat + " " + MH_StatusToString(s);
}

BOOL CALLBACK find_window(HWND pHwnd, LPARAM out) {
  DWORD pid = 0;
  DWORD tid = GetWindowThreadProcessId(pHwnd, &pid);
  if (pid == GetCurrentProcessId() && GetWindow(pHwnd, GW_OWNER) == nullptr) {
    *reinterpret_cast<DWORD *>(out) = tid;
    return FALSE;
  }
  return TRUE;
}

} // namespace

bool CWin32CodePatcher::Read(uint64_t addr, uint8_t *pOut, size_t n) {
  const auto *p_ =
      reinterpret_cast<const unsigned char *>(static_cast<uintptr_t>(addr));
  MEMORY_BASIC_INFORMATION mbi{};
  if (VirtualQuery(p_, &mbi, sizeof(mbi)) == 0 || mbi.State != MEM_COMMIT ||
      !Readable(mbi.Protect))
    return false;
  const auto *pRegionEnd =
      static_cast<const unsigned char *>(mbi.BaseAddress) + mbi.RegionSize;
  if (p_ + n > pRegionEnd)
    return false;
  std::memcpy(pOut, p_, n);
  return true;
}

bool CWin32CodePatcher::IsCode(uint64_t addr) {
  const auto *pBase =
      reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
  WORD count = 0;
  const IMAGE_SECTION_HEADER *pS = pBase ? Sections(pBase, count) : nullptr;
  const auto a = static_cast<uintptr_t>(addr);
  for (WORD i = 0; pS && i < count; ++i) {
    const auto lo = reinterpret_cast<uintptr_t>(pBase) + pS[i].VirtualAddress;
    const auto size =
        pS[i].Misc.VirtualSize ? pS[i].Misc.VirtualSize : pS[i].SizeOfRawData;
    if (a >= lo && a < lo + size)
      return (pS[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
  }
  return false;
}

bool CWin32CodePatcher::OnMainThread() {
  return m_nMainThread != 0 && GetCurrentThreadId() == m_nMainThread;
}

std::string CWin32CodePatcher::Hook(uint64_t addr, void *pDetour,
                                    void **pTrampoline) {
  if (!m_bInitialised) {
    MH_STATUS s = MH_Initialize();
    if (s != MH_OK && s != MH_ERROR_ALREADY_INITIALIZED)
      return Status("init", s);
    m_bInitialised = true;
  }
  void *pTarget = reinterpret_cast<void *>(static_cast<uintptr_t>(addr));
  MH_STATUS s = MH_CreateHook(pTarget, pDetour, pTrampoline);
  if (s != MH_OK)
    return Status("create", s);
  s = MH_EnableHook(
      pTarget); // suspends the process's other threads while it writes
  if (s != MH_OK) {
    MH_RemoveHook(pTarget);
    return Status("enable", s);
  }
  ++m_nLive;
  return {};
}

std::string CWin32CodePatcher::Unhook(uint64_t addr) {
  void *pTarget = reinterpret_cast<void *>(static_cast<uintptr_t>(addr));
  MH_STATUS s = MH_DisableHook(pTarget); // writes the original bytes back
  if (s != MH_OK)
    return Status("disable", s);
  s = MH_RemoveHook(pTarget);
  if (s != MH_OK)
    return Status("remove", s);
  --m_nLive;
  return {};
}

void CWin32CodePatcher::Shutdown() {
  if (m_bInitialised && m_nLive == 0) {
    MH_Uninitialize();
    m_bInitialised = false;
  }
}

DWORD GameWindowThread() {
  DWORD tid = 0;
  EnumWindows(&find_window, reinterpret_cast<LPARAM>(&tid));
  return tid;
}

} // namespace gtasamf::pc
