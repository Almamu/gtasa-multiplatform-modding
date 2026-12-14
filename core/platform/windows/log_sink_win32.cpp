#include "log_sink_win32.h"

#include <windows.h>

namespace gtasamf::pc {

void Win32LogSink::open(const wchar_t* path) noexcept
{
    close();
    if (!path || !*path) return;
    HANDLE h = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) handle_ = h;
}

void Win32LogSink::write(LogLevel level, std::string_view event, std::string_view message) noexcept
{
    if (!handle_) return;
    try {
        SYSTEMTIME st;
        GetLocalTime(&st);
        gtasamf_time t{st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
                       st.wMilliseconds};
        std::string line = format_log_line(t, level, "core", event, message);
        DWORD written = 0;
        WriteFile(handle_, line.data(), static_cast<DWORD>(line.size()), &written, nullptr);
    } catch (...) {
        // Logging must never affect startup (FR-019).
    }
}

void Win32LogSink::close() noexcept
{
    if (handle_) CloseHandle(handle_);
    handle_ = nullptr;
}

} // namespace gtasamf::pc
