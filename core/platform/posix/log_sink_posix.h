// The session log's file on Linux and macOS (UTF-8 paths, stdio), for
// common/session_log. Never throws; failures are silent (logging must never
// affect start-up).
#pragma once

#include <memory>

#include "common/session_log.h"

namespace gtasamf::posix {

// Opens path for appending (shared with the embed glue). Null for a null or
// empty path, or an open failure: no session.log.
std::unique_ptr<LogFile> open_log_file(const char *path) noexcept;

gtasamf_time local_time() noexcept;

} // namespace gtasamf::posix
