// T011: loader (C++98) and core (C++20) formatters must produce identical log
// lines.
#include "doctest.h"

#include <string>

#include "common/log_format.h"
#include "log_line.h"

namespace {

const gtasamf_time kTime = {2026, 12, 1, 19, 25, 3, 120};

std::string loader_line(int level, const char *component, const char *event,
                        const char *msg) {
  char buf[1024];
  gtasamf_size n = gtasamf_format_log_line(buf, sizeof(buf), &kTime, level,
                                           component, event, msg);
  return std::string(buf, n);
}

} // namespace

TEST_CASE("log line has the contract format") {
  CHECK(
      loader_line(GTASAMF_LOG_INFO, "loader", "SESSION_START",
                  "loader=0.1.0") ==
      "2026-12-01T19:25:03.120 INFO  [loader] SESSION_START: loader=0.1.0\r\n");
  CHECK(
      loader_line(GTASAMF_LOG_WARN, "core", "BUILD_DETECTED",
                  "class=unknown") ==
      "2026-12-01T19:25:03.120 WARN  [core] BUILD_DETECTED: class=unknown\r\n");
  CHECK(loader_line(GTASAMF_LOG_ERROR, "loader", "CORE_NOT_FOUND", "x") ==
        "2026-12-01T19:25:03.120 ERROR [loader] CORE_NOT_FOUND: x\r\n");
  CHECK(loader_line(GTASAMF_LOG_DEBUG, "core", "E", "") ==
        "2026-12-01T19:25:03.120 DEBUG [core] E: \r\n");
}

TEST_CASE("embedded CR/LF are escaped") {
  CHECK(loader_line(GTASAMF_LOG_INFO, "loader", "E", "a\r\nb") ==
        "2026-12-01T19:25:03.120 INFO  [loader] E: a\\r\\nb\r\n");
}

TEST_CASE("loader and core formatters are byte-identical") {
  const struct {
    int loader_level;
    gtasamf::LogLevel core_level;
  } levels[] = {{GTASAMF_LOG_DEBUG, gtasamf::LogLevel::Debug},
                {GTASAMF_LOG_INFO, gtasamf::LogLevel::Info},
                {GTASAMF_LOG_WARN, gtasamf::LogLevel::Warn},
                {GTASAMF_LOG_ERROR, gtasamf::LogLevel::Error}};
  for (const char *component : {"loader", "core"}) {
    for (const auto &l : levels) {
      const char *msg = "path=C:\\Games\\GTASA \"quoted\" line1\r\nline2";
      CHECK(loader_line(l.loader_level, component, "SESSION_START", msg) ==
            gtasamf::format_log_line(kTime, l.core_level, component,
                                     "SESSION_START", msg));
    }
  }
}

TEST_CASE("loader formatter truncates but always ends the line") {
  char buf[48];
  std::string long_msg(200, 'x');
  gtasamf_size n =
      gtasamf_format_log_line(buf, sizeof(buf), &kTime, GTASAMF_LOG_INFO,
                              "loader", "E", long_msg.c_str());
  REQUIRE(n == sizeof(buf) - 1);
  CHECK(buf[n - 2] == '\r');
  CHECK(buf[n - 1] == '\n');
  CHECK(buf[n] == '\0');
  CHECK(gtasamf_format_log_line(buf, 2, &kTime, GTASAMF_LOG_INFO, "loader", "E",
                                "m") == 0);
}

TEST_CASE("text builder") {
  gtasamf_text t;
  gtasamf_text_init(&t);
  gtasamf_text_str(&t, "pid=");
  gtasamf_text_uint(&t, 4120);
  gtasamf_text_str(&t, " ts=");
  gtasamf_text_hex(&t, 0x42f1a9bu);
  gtasamf_text_str(&t, " zero=");
  gtasamf_text_uint(&t, 0);
  CHECK(std::string(t.buf) == "pid=4120 ts=0x042f1a9b zero=0");
}
