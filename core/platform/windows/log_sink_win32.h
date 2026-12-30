// The session log's file on Windows (research R7), for common/session_log:
// appended to through a handle of its own, shared with the loader's. Never
// throws; failures are silent.
#pragma once

#include <memory>

#include "common/session_log.h"

namespace gtasamf::pc {

// Opens path for appending. Null for a null path or a failure: no session.log.
std::unique_ptr<CLogFile> OpenLogFile(const wchar_t *pPath) noexcept;

gtasamf_time LocalTime() noexcept;

} // namespace gtasamf::pc
