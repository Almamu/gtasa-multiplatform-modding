// 003 T011, T016: the Windows symbols backend
// (core/platform/windows/symbols_win32) in a real process, without the game.
// The test exe plays the game: it writes a symbols file for its own image (its
// own SHA-256, and the address of one of its own variables), then loads it the
// way the PC core does and checks the looked-up address is that variable's.
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <windows.h>

#include "common/sha256.h"
#include "symbols_win32.h"

using namespace gtasamf;
using namespace gtasamf::pc;

// The variable the symbols file names.
extern "C" {
volatile int g_symbols_marker = 0x5ca1ab1e;
}

namespace {

std::wstring ExePath() {
  wchar_t buf[MAX_PATH * 4];
  DWORD n = GetModuleFileNameW(
      nullptr, buf, static_cast<DWORD>(sizeof(buf) / sizeof(buf[0])));
  return std::wstring(buf, n);
}

Sha256Digest OwnSha() {
  HANDLE pH = CreateFileW(ExePath().c_str(), GENERIC_READ, FILE_SHARE_READ,
                          nullptr, OPEN_EXISTING, 0, nullptr);
  REQUIRE(pH != INVALID_HANDLE_VALUE);
  CSha256 sha;
  char buf[65536];
  DWORD n = 0;
  while (ReadFile(pH, buf, sizeof(buf), &n, nullptr) && n)
    sha.Update(buf, n);
  CloseHandle(pH);
  return sha.Finish();
}

// The PE header's preferred base, which the build line names for a relocatable
// image.
uint64_t PreferredBase() {
  const auto *pBase =
      reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
  const auto *pDos = reinterpret_cast<const IMAGE_DOS_HEADER *>(pBase);
  const auto *pNt =
      reinterpret_cast<const IMAGE_NT_HEADERS *>(pBase + pDos->e_lfanew);
  return pNt->OptionalHeader.ImageBase;
}

std::wstring TempFile(const wchar_t *pName) {
  wchar_t dir[MAX_PATH];
  GetTempPathW(MAX_PATH, dir);
  return std::wstring(dir) + pName;
}

void WriteTestFile(const std::wstring &path, const std::string &bytes) {
  HANDLE pH = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                          CREATE_ALWAYS, 0, nullptr);
  REQUIRE(pH != INVALID_HANDLE_VALUE);
  DWORD n = 0;
  if (!bytes.empty())
    ::WriteFile(pH, bytes.data(), static_cast<DWORD>(bytes.size()), &n,
                nullptr);
  CloseHandle(pH);
}

std::string Hex(uint64_t v) {
  char buf[24];
  std::snprintf(buf, sizeof(buf), "%08llx", static_cast<unsigned long long>(v));
  return buf;
}

// A symbols file for this exe, as the decomp's linksymbols.py writes one for a
// relocatable link: addresses at the preferred base.
std::string OwnSymbols(const Sha256Digest &sha,
                       const std::string &extraLines = {}) {
  const uint64_t actual =
      reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
  const uint64_t marker = reinterpret_cast<uintptr_t>(&g_symbols_marker);
  const uint64_t atPreferred = marker - actual + PreferredBase();
  return "# symbols_win32_test.exe i386 PE, base 0x" + Hex(PreferredBase()) +
         ", relocatable, sha256 " + ToHex(sha) + ", revision test\n" +
         Hex(atPreferred) + " g_symbols_marker\n" + extraLines;
}

} // namespace

TEST_CASE(
    "the exe's own symbols file next to it loads, and the marker is found") {
  const Sha256Digest sha = OwnSha();
  const std::wstring path = SymbolsPathForExe();
  REQUIRE(path.size() > 12);
  CHECK(path.substr(path.size() - 12) == L".symbols.txt");
  WriteTestFile(path, OwnSymbols(sha));

  CSymbolsLoad l = LoadSymbolsWin32(sha);
  DeleteFileW(path.c_str());
  CHECK(l.m_bApplicable);
  REQUIRE_MESSAGE(l.m_Table.Loaded(), ToString(l.m_Table.Reason())
                                          << " line " << l.m_Table.Line() << " "
                                          << l.m_Table.Detail());
  CHECK(l.m_Table.SymbolCount() == 1);
  CHECK(l.m_Table.Revision() == "test");
  CLookupResult r = l.m_Table.Lookup("g_symbols_marker");
  REQUIRE(r.m_Status == LOOKUP_FOUND);
  CHECK(r.m_nAddress == reinterpret_cast<uintptr_t>(&g_symbols_marker));
  CHECK(*reinterpret_cast<volatile int *>(
            static_cast<uintptr_t>(r.m_nAddress)) == 0x5ca1ab1e);
  CHECK(l.m_nLoadMs < 1000);
}

TEST_CASE("the image range is the main module") {
  CImageRange img = MainImageRange();
  const uint64_t marker = reinterpret_cast<uintptr_t>(&g_symbols_marker);
  CHECK(img.m_nBase == reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)));
  CHECK(marker >= img.m_nBase);
  CHECK(marker - img.m_nBase < img.m_nSize);
}

TEST_CASE("failures: missing, mismatch, damaged, empty, too large, outside the "
          "image, unreadable") {
  const Sha256Digest sha = OwnSha();
  const CImageRange img = MainImageRange();

  SUBCASE("missing") {
    CSymbolsLoad l = LoadSymbolsFileWin32(
        TempFile(L"gtasamf-no-such.symbols.txt"), img, sha);
    CHECK(l.m_Table.Reason() == SYMBOLS_MISSING);
    CHECK(l.m_Path.find("gtasamf-no-such.symbols.txt") != std::string::npos);
    CHECK(l.m_Table.Lookup("g_symbols_marker").m_Status == LOOKUP_UNAVAILABLE);
  }
  SUBCASE("another exe's file") {
    Sha256Digest other = sha;
    other[5] ^= 1;
    std::wstring p = TempFile(L"gtasamf-mismatch.symbols.txt");
    WriteTestFile(p, OwnSymbols(other));
    CSymbolsLoad l = LoadSymbolsFileWin32(p, img, sha);
    DeleteFileW(p.c_str());
    CHECK(l.m_Table.Reason() == SYMBOLS_MISMATCH);
    CHECK(l.m_Table.FileSha256() == other);
    CHECK(l.m_Table.ExeSha256() == sha);
  }
  SUBCASE("damaged line 2") {
    std::wstring p = TempFile(L"gtasamf-damaged.symbols.txt");
    std::string text = OwnSymbols(sha);
    text.replace(text.find('\n') + 1, 0, "zz");
    WriteTestFile(p, text);
    CSymbolsLoad l = LoadSymbolsFileWin32(p, img, sha);
    DeleteFileW(p.c_str());
    CHECK(l.m_Table.Reason() == SYMBOLS_DAMAGED);
    CHECK(l.m_Table.Line() == 2);
  }
  SUBCASE("a 0-byte file") {
    std::wstring p = TempFile(L"gtasamf-empty.symbols.txt");
    WriteTestFile(p, "");
    CSymbolsLoad l = LoadSymbolsFileWin32(p, img, sha);
    DeleteFileW(p.c_str());
    CHECK(l.m_Table.Reason() == SYMBOLS_DAMAGED);
    CHECK(l.m_Table.Detail() == "no build line");
  }
  SUBCASE("larger than 16 MiB, not read") {
    std::wstring p = TempFile(L"gtasamf-big.symbols.txt");
    HANDLE pH = CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                            0, nullptr);
    REQUIRE(pH != INVALID_HANDLE_VALUE);
    LARGE_INTEGER at;
    at.QuadPart = 16LL * 1024 * 1024 + 1;
    SetFilePointerEx(pH, at, nullptr, FILE_BEGIN);
    SetEndOfFile(pH);
    CloseHandle(pH);
    CSymbolsLoad l = LoadSymbolsFileWin32(p, img, sha);
    DeleteFileW(p.c_str());
    CHECK(l.m_Table.Reason() == SYMBOLS_DAMAGED);
    CHECK(l.m_Table.Detail() == "larger than 16 MiB");
  }
  SUBCASE("an address outside the image") {
    std::wstring p = TempFile(L"gtasamf-outside.symbols.txt");
    WriteTestFile(p, OwnSymbols(sha, Hex(PreferredBase() + img.m_nSize) +
                                         " past_the_end\n"));
    CSymbolsLoad l = LoadSymbolsFileWin32(p, img, sha);
    DeleteFileW(p.c_str());
    CHECK(l.m_Table.Reason() == SYMBOLS_DAMAGED);
    CHECK(l.m_Table.Line() == 3);
    CHECK(l.m_Table.Detail() == "address outside the image");
  }
  SUBCASE("unreadable: opened exclusively by another handle") {
    std::wstring p = TempFile(L"gtasamf-locked.symbols.txt");
    WriteTestFile(p, OwnSymbols(sha));
    HANDLE pLock = CreateFileW(p.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                               nullptr, OPEN_EXISTING, 0, nullptr);
    REQUIRE(pLock != INVALID_HANDLE_VALUE);
    CSymbolsLoad l = LoadSymbolsFileWin32(p, img, sha);
    CloseHandle(pLock);
    DeleteFileW(p.c_str());
    CHECK(l.m_Table.Reason() == SYMBOLS_UNREADABLE);
    CHECK(l.m_nOsError == ERROR_SHARING_VIOLATION);
  }
}

// ---- 010 T009-T014: the game manifest and the soft fallback -----------------

namespace {

// A game manifest for this exe, as the decomp's game_manifest.py writes one:
// its own SHA-256 as build_id, and the marker's RVA (relocatable: the address
// is the actual base + rva). The record is line 11.
std::string OwnModding(const Sha256Digest &sha,
                       const std::string &extraRecords = {}) {
  const uint64_t actual =
      reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
  const uint64_t marker = reinterpret_cast<uintptr_t>(&g_symbols_marker);
  return "[manifest]\n"
         "format_version=1\n"
         "generator=\"test\"\n"
         "target_triple=\"i386-pc-windows-msvc\"\n"
         "build_id=\"" +
         ToHex(sha) +
         "\"\n"
         "source_revision=\"testrev\"\n"
         "[abi]\n"
         "relocatable=true\n"
         "image_base=0x" +
         Hex(PreferredBase()) +
         "\n"
         "[symbols]\n"
         "symbol rva=0x" +
         Hex(marker - actual) + " name=\"g_symbols_marker\" kind=unknown\n" +
         extraRecords;
}

void DeleteBoth() {
  DeleteFileW(ModdingPathForExe().c_str());
  DeleteFileW(SymbolsPathForExe().c_str());
}

bool EndsWith(const std::string &s, const char *pSuffix) {
  const size_t n = std::strlen(pSuffix);
  return s.size() >= n && s.compare(s.size() - n, n, pSuffix) == 0;
}

} // namespace

TEST_CASE("010 T009: the exe's own manifest next to it loads, and the marker "
          "is found") {
  DeleteBoth();
  const Sha256Digest sha = OwnSha();
  const std::wstring path = ModdingPathForExe();
  REQUIRE(path.size() > 12);
  CHECK(path.substr(path.size() - 12) == L".modding.txt");
  WriteTestFile(path, OwnModding(sha));

  CSymbolsLoad l = LoadSymbolsWin32(sha);
  DeleteBoth();
  CHECK(l.m_bApplicable);
  REQUIRE_MESSAGE(l.m_Table.Loaded(), ToString(l.m_Table.Reason())
                                          << " line " << l.m_Table.Line() << " "
                                          << l.m_Table.Detail());
  CHECK(EndsWith(l.m_Path, ".modding.txt"));
  CHECK(l.m_Table.SymbolCount() == 1);
  CHECK(l.m_Table.BuildLine() == "test i386-pc-windows-msvc");
  CHECK(l.m_Table.Revision() == "testrev");
  CLookupResult r = l.m_Table.Lookup("g_symbols_marker");
  REQUIRE(r.m_Status == LOOKUP_FOUND);
  CHECK(r.m_nAddress == reinterpret_cast<uintptr_t>(&g_symbols_marker));
  CHECK(l.m_nLoadMs < 1000);
}

TEST_CASE("010 T011: both files next to the exe: the manifest wins") {
  DeleteBoth();
  const Sha256Digest sha = OwnSha();
  WriteTestFile(ModdingPathForExe(), OwnModding(sha));
  // the legacy file names a second symbol the manifest doesn't have
  WriteTestFile(SymbolsPathForExe(),
                OwnSymbols(sha, Hex(PreferredBase()) + " legacy_only\n"));

  CSymbolsLoad l = LoadSymbolsWin32(sha);
  DeleteBoth();
  REQUIRE(l.m_Table.Loaded());
  CHECK(EndsWith(l.m_Path, ".modding.txt"));
  CHECK(l.m_Table.SymbolCount() == 1);
  CHECK(l.m_Table.Lookup("legacy_only").m_Status == LOOKUP_MISSING);
  CHECK(l.m_Table.Lookup("g_symbols_marker").m_nAddress ==
        reinterpret_cast<uintptr_t>(&g_symbols_marker));
}

TEST_CASE("010 T013: a broken manifest never costs a working legacy file") {
  DeleteBoth();
  const Sha256Digest sha = OwnSha();

  SUBCASE("a damaged manifest, a valid legacy file: the legacy file loads") {
    std::string text = OwnModding(sha);
    text.erase(text.find("rva=0x"), 5); // the record loses its rva
    WriteTestFile(ModdingPathForExe(), text);
    WriteTestFile(SymbolsPathForExe(), OwnSymbols(sha));
    CSymbolsLoad l = LoadSymbolsWin32(sha);
    DeleteBoth();
    REQUIRE(l.m_Table.Loaded());
    CHECK(EndsWith(l.m_Path, ".symbols.txt"));
    CHECK(l.m_Table.Lookup("g_symbols_marker").m_nAddress ==
          reinterpret_cast<uintptr_t>(&g_symbols_marker));
  }
  SUBCASE("a mismatched manifest, a valid legacy file: the legacy file loads") {
    Sha256Digest other = sha;
    other[5] ^= 1;
    WriteTestFile(ModdingPathForExe(), OwnModding(other));
    WriteTestFile(SymbolsPathForExe(), OwnSymbols(sha));
    CSymbolsLoad l = LoadSymbolsWin32(sha);
    DeleteBoth();
    REQUIRE(l.m_Table.Loaded());
    CHECK(EndsWith(l.m_Path, ".symbols.txt"));
  }
  SUBCASE("a damaged manifest and no legacy file: the manifest's damage") {
    std::string text = OwnModding(sha);
    text.erase(text.find("rva=0x"), 5);
    WriteTestFile(ModdingPathForExe(), text);
    CSymbolsLoad l = LoadSymbolsWin32(sha);
    DeleteBoth();
    CHECK(!l.m_Table.Loaded());
    CHECK(l.m_Table.Reason() == SYMBOLS_DAMAGED);
    CHECK(EndsWith(l.m_Path, ".modding.txt"));
    CHECK(l.m_Table.Line() == 11);
  }
  SUBCASE("no manifest and a damaged legacy file: the legacy file's damage") {
    std::string text = OwnSymbols(sha);
    text.replace(text.find('\n') + 1, 0, "zz");
    WriteTestFile(SymbolsPathForExe(), text);
    CSymbolsLoad l = LoadSymbolsWin32(sha);
    DeleteBoth();
    CHECK(!l.m_Table.Loaded());
    CHECK(l.m_Table.Reason() == SYMBOLS_DAMAGED);
    CHECK(EndsWith(l.m_Path, ".symbols.txt"));
    CHECK(l.m_Table.Line() == 2);
  }
  SUBCASE("neither file: missing, with the manifest's path") {
    CSymbolsLoad l = LoadSymbolsWin32(sha);
    CHECK(!l.m_Table.Loaded());
    CHECK(l.m_Table.Reason() == SYMBOLS_MISSING);
    CHECK(EndsWith(l.m_Path, ".modding.txt"));
  }
}
