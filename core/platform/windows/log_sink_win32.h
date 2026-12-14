// Append-only session log writer for the core (research R7). Never throws; failures are silent.
#pragma once

#include <string_view>

#include "common/log_format.h"

namespace gtasamf::pc {

class Win32LogSink {
public:
    // Opens path for appending (shared with the loader). A null path or failure disables the sink.
    void open(const wchar_t* path) noexcept;
    void write(LogLevel level, std::string_view event, std::string_view message) noexcept;
    void close() noexcept;
    bool enabled() const noexcept { return handle_ != nullptr; }

private:
    void* handle_ = nullptr;
};

} // namespace gtasamf::pc
