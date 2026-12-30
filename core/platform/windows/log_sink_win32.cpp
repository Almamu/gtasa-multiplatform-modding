#include "log_sink_win32.h"

#include <new>
#include <windows.h>

namespace gtasamf::pc {
namespace {

class CWin32LogFile final : public CLogFile {
public:
  explicit CWin32LogFile(HANDLE pHandle) : m_hHandle(pHandle) {}
  ~CWin32LogFile() override { CloseHandle(m_hHandle); }
  void Append(std::string_view bytes) noexcept override {
    DWORD written = 0;
    WriteFile(m_hHandle, bytes.data(), static_cast<DWORD>(bytes.size()),
              &written, nullptr);
  }

private:
  HANDLE m_hHandle;
};

} // namespace

std::unique_ptr<CLogFile> OpenLogFile(const wchar_t *pPath) noexcept {
  if (!pPath || !*pPath)
    return nullptr;
  HANDLE pH =
      CreateFileW(pPath, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                  nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (pH == INVALID_HANDLE_VALUE)
    return nullptr;
  std::unique_ptr<CLogFile> file(new (std::nothrow) CWin32LogFile(pH));
  if (!file)
    CloseHandle(pH);
  return file;
}

gtasamf_time LocalTime() noexcept {
  SYSTEMTIME st;
  GetLocalTime(&st);
  return {st.wYear,   st.wMonth,  st.wDay,         st.wHour,
          st.wMinute, st.wSecond, st.wMilliseconds};
}

} // namespace gtasamf::pc
