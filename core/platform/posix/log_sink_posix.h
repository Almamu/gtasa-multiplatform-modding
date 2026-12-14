// Append-only session log writer for the core on Linux and macOS (UTF-8 paths, stdio).
// Never throws; failures are silent (logging must never affect start-up).
#pragma once

#include <cstdio>
#include <string_view>

#include "common/log_format.h"

namespace gtasamf::posix {

class PosixLogSink {
public:
    // A null or empty path, or an open failure, disables the sink.
    void open(const char* path) noexcept;
    void write(LogLevel level, std::string_view event, std::string_view message) noexcept;
    void close() noexcept;

private:
    std::FILE* file_ = nullptr;
};

} // namespace gtasamf::posix
