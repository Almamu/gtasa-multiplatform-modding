#include "exe_fingerprint.h"

#include <vector>
#include <windows.h>

namespace gtasamf::pc {
namespace {

std::wstring module_path(HMODULE module)
{
    std::wstring path(MAX_PATH, L'\0');
    while (path.size() <= 32768) {
        DWORD n = GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
        if (n == 0) return {};
        if (n < path.size()) {
            path.resize(n);
            return path;
        }
        path.resize(path.size() * 2);
    }
    return {};
}

std::string error_text(const char* what, DWORD code)
{
    return std::string(what) + " (error " + std::to_string(code) + ")";
}

} // namespace

std::optional<Fingerprint> fingerprint_game_exe(std::string& error)
{
    Fingerprint fp;
    fp.exe_path = module_path(nullptr);
    if (fp.exe_path.empty()) {
        error = error_text("cannot get the game executable path", GetLastError());
        return std::nullopt;
    }

    LARGE_INTEGER freq{}, begin{}, end{};
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&begin);

    HANDLE file = CreateFileW(fp.exe_path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        error = error_text("cannot open the game executable", GetLastError());
        return std::nullopt;
    }
    Sha256 hasher;
    std::vector<unsigned char> chunk(1 << 20);
    for (;;) {
        DWORD read = 0;
        if (!ReadFile(file, chunk.data(), static_cast<DWORD>(chunk.size()), &read, nullptr)) {
            DWORD code = GetLastError();
            CloseHandle(file);
            error = error_text("cannot read the game executable", code);
            return std::nullopt;
        }
        if (read == 0) break;
        hasher.update(chunk.data(), read);
    }
    CloseHandle(file);
    fp.sha256 = hasher.finish();

    QueryPerformanceCounter(&end);
    if (freq.QuadPart > 0)
        fp.hash_ms = static_cast<std::uint32_t>((end.QuadPart - begin.QuadPart) * 1000 / freq.QuadPart);

    // PE header details of the loaded image, for the log only.
    const auto* base = reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (base && dos->e_magic == IMAGE_DOS_SIGNATURE) {
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
        if (nt->Signature == IMAGE_NT_SIGNATURE) {
            fp.pe_timestamp = nt->FileHeader.TimeDateStamp;
            fp.image_size = nt->OptionalHeader.SizeOfImage;
        }
    }
    return fp;
}

} // namespace gtasamf::pc
