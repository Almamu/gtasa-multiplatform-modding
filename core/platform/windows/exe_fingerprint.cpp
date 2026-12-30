#include "exe_fingerprint.h"

#include <vector>
#include <windows.h>

namespace gtasamf::pc {
namespace {

std::wstring ModulePath(HMODULE pModule) {
  std::wstring path(MAX_PATH, L'\0');
  while (path.size() <= 32768) {
    DWORD n = GetModuleFileNameW(pModule, path.data(),
                                 static_cast<DWORD>(path.size()));
    if (n == 0)
      return {};
    if (n < path.size()) {
      path.resize(n);
      return path;
    }
    path.resize(path.size() * 2);
  }
  return {};
}

std::string ErrorText(const char *pWhat, DWORD code) {
  return std::string(pWhat) + " (error " + std::to_string(code) + ")";
}

} // namespace

std::optional<CFingerprint> FingerprintGameExe(std::string &error) {
  CFingerprint fp;
  fp.m_ExePath = ModulePath(nullptr);
  if (fp.m_ExePath.empty()) {
    error = ErrorText("cannot get the game executable path", GetLastError());
    return std::nullopt;
  }

  LARGE_INTEGER freq{}, begin{}, end{};
  QueryPerformanceFrequency(&freq);
  QueryPerformanceCounter(&begin);

  HANDLE pFile = CreateFileW(fp.m_ExePath.c_str(), GENERIC_READ,
                             FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                             OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
  if (pFile == INVALID_HANDLE_VALUE) {
    error = ErrorText("cannot open the game executable", GetLastError());
    return std::nullopt;
  }
  CSha256 hasher;
  std::vector<unsigned char> chunk(1 << 20);
  for (;;) {
    DWORD read = 0;
    if (!ReadFile(pFile, chunk.data(), static_cast<DWORD>(chunk.size()), &read,
                  nullptr)) {
      DWORD code = GetLastError();
      CloseHandle(pFile);
      error = ErrorText("cannot read the game executable", code);
      return std::nullopt;
    }
    if (read == 0)
      break;
    hasher.Update(chunk.data(), read);
  }
  CloseHandle(pFile);
  fp.m_Sha256 = hasher.Finish();

  QueryPerformanceCounter(&end);
  if (freq.QuadPart > 0)
    fp.m_nHashMs = static_cast<uint32_t>((end.QuadPart - begin.QuadPart) *
                                         1000 / freq.QuadPart);

  // PE header details of the loaded image, for the log only.
  const auto *pBase =
      reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
  const auto *pDos = reinterpret_cast<const IMAGE_DOS_HEADER *>(pBase);
  if (pBase && pDos->e_magic == IMAGE_DOS_SIGNATURE) {
    const auto *pNt =
        reinterpret_cast<const IMAGE_NT_HEADERS32 *>(pBase + pDos->e_lfanew);
    if (pNt->Signature == IMAGE_NT_SIGNATURE) {
      fp.m_nPeTimestamp = pNt->FileHeader.TimeDateStamp;
      fp.m_nImageSize = pNt->OptionalHeader.SizeOfImage;
    }
  }
  return fp;
}

} // namespace gtasamf::pc
