#include "common/log_format.h"

namespace gtasamf {
namespace {

void append_padded(std::string& out, unsigned value, int width)
{
    std::string digits = std::to_string(value);
    if (static_cast<int>(digits.size()) < width) out.append(width - digits.size(), '0');
    out += digits;
}

std::string_view level_name(LogLevel level)
{
    switch (level) {
    case LogLevel::Debug: return "DEBUG";
    case LogLevel::Info: return "INFO ";
    case LogLevel::Warn: return "WARN ";
    case LogLevel::Error: return "ERROR";
    }
    return "ERROR";
}

} // namespace

std::string format_log_line(const gtasamf_time& t, LogLevel level, std::string_view component,
                            std::string_view event, std::string_view message)
{
    std::string line;
    line.reserve(64 + event.size() + message.size());
    append_padded(line, t.year, 4);
    line += '-';
    append_padded(line, t.month, 2);
    line += '-';
    append_padded(line, t.day, 2);
    line += 'T';
    append_padded(line, t.hour, 2);
    line += ':';
    append_padded(line, t.minute, 2);
    line += ':';
    append_padded(line, t.second, 2);
    line += '.';
    append_padded(line, t.millisecond, 3);
    line += ' ';
    line += level_name(level);
    line += " [";
    line += component;
    line += "] ";
    line += event;
    line += ": ";
    for (char c : message) {
        if (c == '\r') line += "\\r";
        else if (c == '\n') line += "\\n";
        else line += c;
    }
    line += "\r\n";
    return line;
}

} // namespace gtasamf
