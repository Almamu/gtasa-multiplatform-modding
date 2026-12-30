#include "log_sink_win32.h"

#include <new>
#include <windows.h>

namespace gtasamf::pc {
namespace {

class Win32LogFile final : public LogFile {
public:
  explicit Win32LogFile(HANDLE handle) : handle_(handle) {}
  ~Win32LogFile() override { CloseHandle(handle_); }
  void append(std::string_view bytes) noexcept override {
    DWORD written = 0;
    WriteFile(handle_, bytes.data(), static_cast<DWORD>(bytes.size()), &written,
              nullptr);
  }

private:
  HANDLE handle_;
};

} // namespace

std::unique_ptr<LogFile> open_log_file(const wchar_t *path) noexcept {
  if (!path || !*path)
    return nullptr;
  HANDLE h =
      CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                  nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return nullptr;
  std::unique_ptr<LogFile> file(new (std::nothrow) Win32LogFile(h));
  if (!file)
    CloseHandle(h);
  return file;
}

gtasamf_time local_time() noexcept {
  SYSTEMTIME st;
  GetLocalTime(&st);
  return {st.wYear,   st.wMonth,  st.wDay,         st.wHour,
          st.wMinute, st.wSecond, st.wMilliseconds};
}

} // namespace gtasamf::pc
