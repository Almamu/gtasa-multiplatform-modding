// Core log-line formatting (contracts/log-format.md). Platform-neutral.
// Must produce exactly the same bytes as loader/common/log_line for the same
// input.
#pragma once

#include <string>
#include <string_view>

#include "gtasamf/types.h"

namespace gtasamf {

enum eLogLevel {
  LOG_LEVEL_DEBUG,
  LOG_LEVEL_INFO,
  LOG_LEVEL_WARN,
  LOG_LEVEL_ERROR
};

// "<time> <LEVEL> [<component>] <event>: <message>\r\n", CR/LF in message
// escaped as \r / \n.
std::string FormatLogLine(const gtasamf_time &time, eLogLevel level,
                          std::string_view component, std::string_view event,
                          std::string_view message);

} // namespace gtasamf
