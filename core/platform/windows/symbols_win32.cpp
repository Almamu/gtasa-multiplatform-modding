#include "symbols_win32.h"

#include <variant>
#include <windows.h>

#include "common/modding_file.h"
#include "common/symbols_file.h"
#include "common/symbols_sources.h"

namespace gtasamf::pc {
namespace {

std::string Utf8(const std::wstring &w) {
  if (w.empty())
    return {};
  int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()),
                              nullptr, 0, nullptr, nullptr);
  if (n <= 0)
    return {};
  std::string s(static_cast<size_t>(n), '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()),
                      s.data(), n, nullptr, nullptr);
  return s;
}

uint32_t ElapsedMs(const LARGE_INTEGER &start) {
  LARGE_INTEGER now, freq;
  QueryPerformanceCounter(&now);
  QueryPerformanceFrequency(&freq);
  return static_cast<uint32_t>((now.QuadPart - start.QuadPart) * 1000 /
                               freq.QuadPart);
}

class CHandle {
public:
  explicit CHandle(HANDLE pH) : m_hH(pH) {}
  ~CHandle() {
    if (m_hH != INVALID_HANDLE_VALUE)
      CloseHandle(m_hH);
  }
  CHandle(const CHandle &) = delete;
  CHandle &operator=(const CHandle &) = delete;
  HANDLE Get() const { return m_hH; }

private:
  HANDLE m_hH;
};

// The running exe's path without its extension: both symbols sources sit next
// to it under this stem (003 FR-002, 010 FR-002). Empty when the exe's path
// can't be had.
std::wstring ExeStemPath() {
  std::wstring path(MAX_PATH, L'\0');
  for (;;) {
    DWORD n = GetModuleFileNameW(nullptr, path.data(),
                                 static_cast<DWORD>(path.size()));
    if (n == 0)
      return {};
    if (n < path.size()) {
      path.resize(n);
      break;
    }
    path.resize(path.size() * 2); // truncated: a long path
  }
  size_t slash = path.find_last_of(L"\\/");
  size_t dot = path.find_last_of(L'.');
  if (dot != std::wstring::npos && (slash == std::wstring::npos || dot > slash))
    path.resize(dot);
  return path;
}

enum eReadResult { READ_OK, READ_MISSING, READ_UNREADABLE, READ_TOO_LARGE };

// The whole file at `path`, within SYMBOLS_FILE_MAX_BYTES (research R6: a
// larger file isn't read at all). On READ_UNREADABLE, osError is the system
// error.
eReadResult ReadWholeFile(const std::wstring &path, std::string &bytes,
                          DWORD &osError) {
  CHandle file(CreateFileW(
      path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
      FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
  if (file.Get() == INVALID_HANDLE_VALUE) {
    DWORD err = GetLastError();
    if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND)
      return READ_MISSING;
    osError = err;
    return READ_UNREADABLE;
  }

  LARGE_INTEGER size;
  if (!GetFileSizeEx(file.Get(), &size)) {
    osError = GetLastError();
    return READ_UNREADABLE;
  }
  if (size.QuadPart > static_cast<LONGLONG>(SYMBOLS_FILE_MAX_BYTES))
    return READ_TOO_LARGE;

  bytes.assign(static_cast<size_t>(size.QuadPart), '\0');
  size_t got = 0;
  while (got < bytes.size()) {
    DWORD n = 0;
    if (!ReadFile(file.Get(), bytes.data() + got,
                  static_cast<DWORD>(bytes.size() - got), &n, nullptr)) {
      osError = GetLastError();
      return READ_UNREADABLE;
    }
    if (n == 0)
      break; // shorter than its size said: parse what was read
    got += n;
  }
  bytes.resize(got);
  return READ_OK;
}

} // namespace

std::wstring SymbolsPathForExe() {
  std::wstring stem = ExeStemPath();
  return stem.empty() ? stem : stem + L".symbols.txt";
}

std::wstring ModdingPathForExe() {
  std::wstring stem = ExeStemPath();
  return stem.empty() ? stem : stem + L".modding.txt";
}

CImageRange MainImageRange() {
  // research R4: the headers are read, never written
  const auto *pBase =
      reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
  if (!pBase)
    return {};
  const auto *pDos = reinterpret_cast<const IMAGE_DOS_HEADER *>(pBase);
  if (pDos->e_magic != IMAGE_DOS_SIGNATURE)
    return {};
  const auto *pNt =
      reinterpret_cast<const IMAGE_NT_HEADERS *>(pBase + pDos->e_lfanew);
  if (pNt->Signature != IMAGE_NT_SIGNATURE)
    return {};
  return {reinterpret_cast<uintptr_t>(pBase), pNt->OptionalHeader.SizeOfImage};
}

CSymbolsLoad LoadSymbolsFileWin32(const std::wstring &path, CImageRange image,
                                  const Sha256Digest &exeSha) {
  LARGE_INTEGER start;
  QueryPerformanceCounter(&start);

  CSymbolsLoad load;
  load.m_bApplicable = true;
  load.m_Path = Utf8(path);
  auto finish = [&](CSymbolTable table) {
    load.m_Table = std::move(table);
    load.m_nLoadMs = ElapsedMs(start);
    return std::move(load);
  };

  std::string bytes;
  DWORD osError = 0;
  switch (ReadWholeFile(path, bytes, osError)) {
  case READ_MISSING:
    return finish(CSymbolTable::Unavailable(SYMBOLS_MISSING));
  case READ_UNREADABLE:
    load.m_nOsError = osError;
    return finish(CSymbolTable::Unavailable(SYMBOLS_UNREADABLE));
  case READ_TOO_LARGE:
    return finish(
        CSymbolTable::Unavailable(SYMBOLS_DAMAGED, "larger than 16 MiB"));
  case READ_OK:
    break;
  }

  auto parsed = ParseSymbolsFile(bytes);
  if (auto *pE = std::get_if<CParseError>(&parsed))
    return finish(
        CSymbolTable::Unavailable(SYMBOLS_DAMAGED, pE->m_Detail, pE->m_nLine));
  return finish(
      CSymbolTable::Build(std::get<CSymbolsFile>(parsed), image, exeSha));
}

CSymbolsLoad LoadModdingFileWin32(const std::wstring &path, CImageRange image,
                                  const Sha256Digest &exeSha) {
  LARGE_INTEGER start;
  QueryPerformanceCounter(&start);

  CSymbolsLoad load;
  load.m_bApplicable = true;
  load.m_Path = Utf8(path);
  auto finish = [&](CSymbolTable table) {
    load.m_Table = std::move(table);
    load.m_nLoadMs = ElapsedMs(start);
    return std::move(load);
  };

  std::string bytes;
  DWORD osError = 0;
  switch (ReadWholeFile(path, bytes, osError)) {
  case READ_MISSING:
    return finish(CSymbolTable::Unavailable(SYMBOLS_MISSING));
  case READ_UNREADABLE:
    load.m_nOsError = osError;
    return finish(CSymbolTable::Unavailable(SYMBOLS_UNREADABLE));
  case READ_TOO_LARGE:
    return finish(
        CSymbolTable::Unavailable(SYMBOLS_DAMAGED, "larger than 16 MiB"));
  case READ_OK:
    break;
  }

  auto parsed = ParseModdingFile(bytes);
  if (auto *pE = std::get_if<CParseError>(&parsed))
    return finish(
        CSymbolTable::Unavailable(SYMBOLS_DAMAGED, pE->m_Detail, pE->m_nLine));
  return finish(
      CSymbolTable::Build(std::get<CModdingManifest>(parsed), image, exeSha));
}

CSymbolsLoad LoadSymbolsWin32(const Sha256Digest &exeSha) {
  const CImageRange image = MainImageRange();
  // spec 010 FR-005: the manifest first; the legacy file is only read when the
  // manifest didn't load cleanly, and SelectSymbolsLoad chooses between two
  // failed loads.
  CSymbolsLoad modding =
      LoadModdingFileWin32(ModdingPathForExe(), image, exeSha);
  if (modding.m_Table.Loaded())
    return modding;
  return SelectSymbolsLoad(
      std::move(modding),
      LoadSymbolsFileWin32(SymbolsPathForExe(), image, exeSha));
}

} // namespace gtasamf::pc
