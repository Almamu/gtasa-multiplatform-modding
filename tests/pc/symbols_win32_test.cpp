// 003 T011, T016: the Windows symbols backend (core/platform/windows/symbols_win32) in a real
// process, without the game. The test exe plays the game: it writes a symbols file for its own
// image (its own SHA-256, and the address of one of its own variables), then loads it the way
// the PC core does and checks the looked-up address is that variable's.
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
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

std::wstring exe_path()
{
    wchar_t buf[MAX_PATH * 4];
    DWORD n = GetModuleFileNameW(nullptr, buf, static_cast<DWORD>(sizeof(buf) / sizeof(buf[0])));
    return std::wstring(buf, n);
}

Sha256Digest own_sha()
{
    HANDLE h = CreateFileW(exe_path().c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    REQUIRE(h != INVALID_HANDLE_VALUE);
    Sha256 sha;
    char buf[65536];
    DWORD n = 0;
    while (ReadFile(h, buf, sizeof(buf), &n, nullptr) && n) sha.update(buf, n);
    CloseHandle(h);
    return sha.finish();
}

// The PE header's preferred base, which the build line names for a relocatable image.
std::uint64_t preferred_base()
{
    const auto* base = reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    return nt->OptionalHeader.ImageBase;
}

std::wstring temp_file(const wchar_t* name)
{
    wchar_t dir[MAX_PATH];
    GetTempPathW(MAX_PATH, dir);
    return std::wstring(dir) + name;
}

void write_file(const std::wstring& path, const std::string& bytes)
{
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    REQUIRE(h != INVALID_HANDLE_VALUE);
    DWORD n = 0;
    if (!bytes.empty()) WriteFile(h, bytes.data(), static_cast<DWORD>(bytes.size()), &n, nullptr);
    CloseHandle(h);
}

std::string hex(std::uint64_t v)
{
    char buf[24];
    std::snprintf(buf, sizeof(buf), "%08llx", static_cast<unsigned long long>(v));
    return buf;
}

// A symbols file for this exe, as the decomp's linksymbols.py writes one for a relocatable link:
// addresses at the preferred base.
std::string own_symbols(const Sha256Digest& sha, const std::string& extra_lines = {})
{
    const std::uint64_t actual = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const std::uint64_t marker = reinterpret_cast<std::uintptr_t>(&g_symbols_marker);
    const std::uint64_t at_preferred = marker - actual + preferred_base();
    return "# symbols_win32_test.exe i386 PE, base 0x" + hex(preferred_base()) +
           ", relocatable, sha256 " + to_hex(sha) + ", revision test\n" + hex(at_preferred) +
           " g_symbols_marker\n" + extra_lines;
}

} // namespace

TEST_CASE("the exe's own symbols file next to it loads, and the marker is found")
{
    const Sha256Digest sha = own_sha();
    const std::wstring path = symbols_path_for_exe();
    REQUIRE(path.size() > 12);
    CHECK(path.substr(path.size() - 12) == L".symbols.txt");
    write_file(path, own_symbols(sha));

    SymbolsLoad l = load_symbols_win32(sha);
    DeleteFileW(path.c_str());
    CHECK(l.applicable);
    REQUIRE_MESSAGE(l.table.loaded(), to_string(l.table.reason()) << " line " << l.table.line()
                                                                   << " " << l.table.detail());
    CHECK(l.table.symbol_count() == 1);
    CHECK(l.table.revision() == "test");
    LookupResult r = l.table.lookup("g_symbols_marker");
    REQUIRE(r.status == LookupStatus::Found);
    CHECK(r.address == reinterpret_cast<std::uintptr_t>(&g_symbols_marker));
    CHECK(*reinterpret_cast<volatile int*>(static_cast<std::uintptr_t>(r.address)) == 0x5ca1ab1e);
    CHECK(l.load_ms < 1000);
}

TEST_CASE("the image range is the main module")
{
    ImageRange img = main_image_range();
    const std::uint64_t marker = reinterpret_cast<std::uintptr_t>(&g_symbols_marker);
    CHECK(img.base == reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)));
    CHECK(marker >= img.base);
    CHECK(marker - img.base < img.size);
}

TEST_CASE("failures: missing, mismatch, damaged, empty, too large, outside the image, unreadable")
{
    const Sha256Digest sha = own_sha();
    const ImageRange img = main_image_range();

    SUBCASE("missing")
    {
        SymbolsLoad l = load_symbols_file_win32(temp_file(L"gtasamf-no-such.symbols.txt"), img, sha);
        CHECK(l.table.reason() == SymbolsReason::Missing);
        CHECK(l.path.find("gtasamf-no-such.symbols.txt") != std::string::npos);
        CHECK(l.table.lookup("g_symbols_marker").status == LookupStatus::Unavailable);
    }
    SUBCASE("another exe's file")
    {
        Sha256Digest other = sha;
        other[5] ^= 1;
        std::wstring p = temp_file(L"gtasamf-mismatch.symbols.txt");
        write_file(p, own_symbols(other));
        SymbolsLoad l = load_symbols_file_win32(p, img, sha);
        DeleteFileW(p.c_str());
        CHECK(l.table.reason() == SymbolsReason::Mismatch);
        CHECK(l.table.file_sha256() == other);
        CHECK(l.table.exe_sha256() == sha);
    }
    SUBCASE("damaged line 2")
    {
        std::wstring p = temp_file(L"gtasamf-damaged.symbols.txt");
        std::string text = own_symbols(sha);
        text.replace(text.find('\n') + 1, 0, "zz");
        write_file(p, text);
        SymbolsLoad l = load_symbols_file_win32(p, img, sha);
        DeleteFileW(p.c_str());
        CHECK(l.table.reason() == SymbolsReason::Damaged);
        CHECK(l.table.line() == 2);
    }
    SUBCASE("a 0-byte file")
    {
        std::wstring p = temp_file(L"gtasamf-empty.symbols.txt");
        write_file(p, "");
        SymbolsLoad l = load_symbols_file_win32(p, img, sha);
        DeleteFileW(p.c_str());
        CHECK(l.table.reason() == SymbolsReason::Damaged);
        CHECK(l.table.detail() == "no build line");
    }
    SUBCASE("larger than 16 MiB, not read")
    {
        std::wstring p = temp_file(L"gtasamf-big.symbols.txt");
        HANDLE h = CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
        REQUIRE(h != INVALID_HANDLE_VALUE);
        LARGE_INTEGER at;
        at.QuadPart = 16LL * 1024 * 1024 + 1;
        SetFilePointerEx(h, at, nullptr, FILE_BEGIN);
        SetEndOfFile(h);
        CloseHandle(h);
        SymbolsLoad l = load_symbols_file_win32(p, img, sha);
        DeleteFileW(p.c_str());
        CHECK(l.table.reason() == SymbolsReason::Damaged);
        CHECK(l.table.detail() == "larger than 16 MiB");
    }
    SUBCASE("an address outside the image")
    {
        std::wstring p = temp_file(L"gtasamf-outside.symbols.txt");
        write_file(p, own_symbols(sha, hex(preferred_base() + img.size) + " past_the_end\n"));
        SymbolsLoad l = load_symbols_file_win32(p, img, sha);
        DeleteFileW(p.c_str());
        CHECK(l.table.reason() == SymbolsReason::Damaged);
        CHECK(l.table.line() == 3);
        CHECK(l.table.detail() == "address outside the image");
    }
    SUBCASE("unreadable: opened exclusively by another handle")
    {
        std::wstring p = temp_file(L"gtasamf-locked.symbols.txt");
        write_file(p, own_symbols(sha));
        HANDLE lock = CreateFileW(p.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                                  OPEN_EXISTING, 0, nullptr);
        REQUIRE(lock != INVALID_HANDLE_VALUE);
        SymbolsLoad l = load_symbols_file_win32(p, img, sha);
        CloseHandle(lock);
        DeleteFileW(p.c_str());
        CHECK(l.table.reason() == SymbolsReason::Unreadable);
        CHECK(l.os_error == ERROR_SHARING_VIOLATION);
    }
}
