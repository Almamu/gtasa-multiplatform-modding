#include "common/log_format.h"

namespace gtasamf {
namespace {

void AppendPadded(std::string &out, unsigned value, int width) {
  std::string digits = std::to_string(value);
  if (static_cast<int>(digits.size()) < width)
    out.append(width - digits.size(), '0');
  out += digits;
}

std::string_view LevelName(eLogLevel level) {
  switch (level) {
  case LOG_LEVEL_DEBUG:
    return "DEBUG";
  case LOG_LEVEL_INFO:
    return "INFO ";
  case LOG_LEVEL_WARN:
    return "WARN ";
  case LOG_LEVEL_ERROR:
    return "ERROR";
  }
  return "ERROR";
}

} // namespace

std::string FormatLogLine(const gtasamf_time &t, eLogLevel level,
                          std::string_view component, std::string_view event,
                          std::string_view message) {
  std::string line;
  line.reserve(64 + event.size() + message.size());
  AppendPadded(line, t.year, 4);
  line += '-';
  AppendPadded(line, t.month, 2);
  line += '-';
  AppendPadded(line, t.day, 2);
  line += 'T';
  AppendPadded(line, t.hour, 2);
  line += ':';
  AppendPadded(line, t.minute, 2);
  line += ':';
  AppendPadded(line, t.second, 2);
  line += '.';
  AppendPadded(line, t.millisecond, 3);
  line += ' ';
  line += LevelName(level);
  line += " [";
  line += component;
  line += "] ";
  line += event;
  line += ": ";
  for (char c : message) {
    if (c == '\r')
      line += "\\r";
    else if (c == '\n')
      line += "\\n";
    else
      line += c;
  }
  line += "\r\n";
  return line;
}

} // namespace gtasamf
