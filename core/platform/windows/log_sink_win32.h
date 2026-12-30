// The session log's file on Windows (research R7), for common/session_log:
// appended to through a handle of its own, shared with the loader's. Never
// throws; failures are silent.
#pragma once

#include <memory>

#include "common/session_log.h"

namespace gtasamf::pc {

// Opens path for appending. Null for a null path or a failure: no session.log.
std::unique_ptr<LogFile> open_log_file(const wchar_t *path) noexcept;

gtasamf_time local_time() noexcept;

} // namespace gtasamf::pc
