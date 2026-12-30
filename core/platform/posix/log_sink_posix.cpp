#include "log_sink_posix.h"

#include <cstdio>
#include <ctime>
#include <new>
#include <sys/time.h>

namespace gtasamf::posix {
namespace {

class CPosixLogFile final : public CLogFile {
public:
  explicit CPosixLogFile(std::FILE *pFile) : m_pFile(pFile) {}
  ~CPosixLogFile() override { std::fclose(m_pFile); }
  void Append(std::string_view bytes) noexcept override {
    std::fwrite(bytes.data(), 1, bytes.size(), m_pFile);
    std::fflush(
        m_pFile); // the glue appends to the same file through its own stream
  }

private:
  std::FILE *m_pFile;
};

} // namespace

std::unique_ptr<CLogFile> OpenLogFile(const char *pPath) noexcept {
  if (!pPath || !*pPath)
    return nullptr;
  std::FILE *pF = std::fopen(pPath, "ab");
  if (!pF)
    return nullptr;
  std::unique_ptr<CLogFile> file(new (std::nothrow) CPosixLogFile(pF));
  if (!file)
    std::fclose(pF);
  return file;
}

gtasamf_time LocalTime() noexcept {
  timeval tv{};
  gettimeofday(&tv, nullptr);
  std::tm lt{};
  time_t secs = tv.tv_sec;
  localtime_r(&secs, &lt);
  return {static_cast<gtasamf_u16>(lt.tm_year + 1900),
          static_cast<gtasamf_u16>(lt.tm_mon + 1),
          static_cast<gtasamf_u16>(lt.tm_mday),
          static_cast<gtasamf_u16>(lt.tm_hour),
          static_cast<gtasamf_u16>(lt.tm_min),
          static_cast<gtasamf_u16>(lt.tm_sec),
          static_cast<gtasamf_u16>(tv.tv_usec / 1000)};
}

} // namespace gtasamf::posix
