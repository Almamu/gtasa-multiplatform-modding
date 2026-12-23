#include "symbols_win32.h"

#include <variant>
#include <windows.h>

#include "common/symbols_file.h"

namespace gtasamf::pc {
namespace {

std::string utf8(const std::wstring& w)
{
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), nullptr, 0,
                                nullptr, nullptr);
    if (n <= 0) return {};
    std::string s(static_cast<std::size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), s.data(), n, nullptr,
                        nullptr);
    return s;
}

std::uint32_t elapsed_ms(const LARGE_INTEGER& start)
{
    LARGE_INTEGER now, freq;
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&freq);
    return static_cast<std::uint32_t>((now.QuadPart - start.QuadPart) * 1000 / freq.QuadPart);
}

class Handle {
public:
    explicit Handle(HANDLE h) : h_(h) {}
    ~Handle()
    {
        if (h_ != INVALID_HANDLE_VALUE) CloseHandle(h_);
    }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    HANDLE get() const { return h_; }

private:
    HANDLE h_;
};

} // namespace

std::wstring symbols_path_for_exe()
{
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        DWORD n = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
        if (n == 0) return {};
        if (n < path.size()) {
            path.resize(n);
            break;
        }
        path.resize(path.size() * 2); // truncated: a long path
    }
    std::size_t slash = path.find_last_of(L"\\/");
    std::size_t dot = path.find_last_of(L'.');
    if (dot != std::wstring::npos && (slash == std::wstring::npos || dot > slash)) path.resize(dot);
    return path + L".symbols.txt";
}

ImageRange main_image_range()
{
    // research R4: the headers are read, never written
    const auto* base = reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    if (!base) return {};
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return {};
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return {};
    return {reinterpret_cast<std::uintptr_t>(base), nt->OptionalHeader.SizeOfImage};
}

SymbolsLoad load_symbols_file_win32(const std::wstring& path, ImageRange image,
                                    const Sha256Digest& exe_sha)
{
    LARGE_INTEGER start;
    QueryPerformanceCounter(&start);

    SymbolsLoad load;
    load.applicable = true;
    load.path = utf8(path);
    auto finish = [&](SymbolTable table) {
        load.table = std::move(table);
        load.load_ms = elapsed_ms(start);
        return std::move(load);
    };

    Handle file(CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                            FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
    if (file.get() == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND)
            return finish(SymbolTable::unavailable(SymbolsReason::Missing));
        load.os_error = err;
        return finish(SymbolTable::unavailable(SymbolsReason::Unreadable));
    }

    LARGE_INTEGER size;
    if (!GetFileSizeEx(file.get(), &size)) {
        load.os_error = GetLastError();
        return finish(SymbolTable::unavailable(SymbolsReason::Unreadable));
    }
    // research R6: a larger file isn't read at all
    if (size.QuadPart > static_cast<LONGLONG>(kSymbolsFileMaxBytes))
        return finish(SymbolTable::unavailable(SymbolsReason::Damaged, "larger than 16 MiB"));

    std::string bytes(static_cast<std::size_t>(size.QuadPart), '\0');
    std::size_t got = 0;
    while (got < bytes.size()) {
        DWORD n = 0;
        if (!ReadFile(file.get(), bytes.data() + got, static_cast<DWORD>(bytes.size() - got), &n,
                      nullptr)) {
            load.os_error = GetLastError();
            return finish(SymbolTable::unavailable(SymbolsReason::Unreadable));
        }
        if (n == 0) break; // shorter than its size said: parse what was read
        got += n;
    }
    bytes.resize(got);

    auto parsed = parse_symbols_file(bytes);
    if (auto* e = std::get_if<ParseError>(&parsed))
        return finish(SymbolTable::unavailable(SymbolsReason::Damaged, e->detail, e->line));
    return finish(SymbolTable::build(std::get<SymbolsFile>(parsed), image, exe_sha));
}

SymbolsLoad load_symbols_win32(const Sha256Digest& exe_sha)
{
    return load_symbols_file_win32(symbols_path_for_exe(), main_image_range(), exe_sha);
}

} // namespace gtasamf::pc
