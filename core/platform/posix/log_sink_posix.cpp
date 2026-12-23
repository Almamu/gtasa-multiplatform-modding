#include "log_sink_posix.h"

#include <cstdio>
#include <ctime>
#include <new>
#include <sys/time.h>

namespace gtasamf::posix {
namespace {

class PosixLogFile final : public LogFile {
public:
    explicit PosixLogFile(std::FILE* file) : file_(file) {}
    ~PosixLogFile() override { std::fclose(file_); }
    void append(std::string_view bytes) noexcept override
    {
        std::fwrite(bytes.data(), 1, bytes.size(), file_);
        std::fflush(file_); // the glue appends to the same file through its own stream
    }

private:
    std::FILE* file_;
};

} // namespace

std::unique_ptr<LogFile> open_log_file(const char* path) noexcept
{
    if (!path || !*path) return nullptr;
    std::FILE* f = std::fopen(path, "ab");
    if (!f) return nullptr;
    std::unique_ptr<LogFile> file(new (std::nothrow) PosixLogFile(f));
    if (!file) std::fclose(f);
    return file;
}

gtasamf_time local_time() noexcept
{
    timeval tv{};
    gettimeofday(&tv, nullptr);
    std::tm lt{};
    time_t secs = tv.tv_sec;
    localtime_r(&secs, &lt);
    return {static_cast<gtasamf_u16>(lt.tm_year + 1900), static_cast<gtasamf_u16>(lt.tm_mon + 1),
            static_cast<gtasamf_u16>(lt.tm_mday),        static_cast<gtasamf_u16>(lt.tm_hour),
            static_cast<gtasamf_u16>(lt.tm_min),         static_cast<gtasamf_u16>(lt.tm_sec),
            static_cast<gtasamf_u16>(tv.tv_usec / 1000)};
}

} // namespace gtasamf::posix
