#include "log_sink_posix.h"

#include <ctime>
#include <string>
#include <sys/time.h>

namespace gtasamf::posix {

void PosixLogSink::open(const char* path) noexcept
{
    close();
    if (!path || !*path) return;
    file_ = std::fopen(path, "ab");
}

void PosixLogSink::write(LogLevel level, std::string_view event, std::string_view message) noexcept
{
    if (!file_) return;
    try {
        timeval tv{};
        gettimeofday(&tv, nullptr);
        std::tm lt{};
        time_t secs = tv.tv_sec;
        localtime_r(&secs, &lt);
        gtasamf_time t{static_cast<gtasamf_u16>(lt.tm_year + 1900),
                       static_cast<gtasamf_u16>(lt.tm_mon + 1),
                       static_cast<gtasamf_u16>(lt.tm_mday),
                       static_cast<gtasamf_u16>(lt.tm_hour),
                       static_cast<gtasamf_u16>(lt.tm_min),
                       static_cast<gtasamf_u16>(lt.tm_sec),
                       static_cast<gtasamf_u16>(tv.tv_usec / 1000)};
        std::string line = format_log_line(t, level, "core", event, message);
        std::fwrite(line.data(), 1, line.size(), file_);
        std::fflush(file_); // the glue appends to the same file through its own stream
    } catch (...) {
    }
}

void PosixLogSink::close() noexcept
{
    if (file_) std::fclose(file_);
    file_ = nullptr;
}

} // namespace gtasamf::posix
