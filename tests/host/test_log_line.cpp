// T011: loader (C++98) and core (C++20) formatters must produce identical log
// lines.
#include "doctest.h"

#include <string>

#include "common/log_format.h"
#include "log_line.h"

namespace {

const gtasamf_time TIME = {2026, 12, 1, 19, 25, 3, 120};

std::string LoaderLine(int level, const char *pComponent, const char *pEvent,
                       const char *pMsg) {
  char buf[1024];
  gtasamf_size n = gtasamf_format_log_line(buf, sizeof(buf), &TIME, level,
                                           pComponent, pEvent, pMsg);
  return std::string(buf, n);
}

} // namespace

TEST_CASE("log line has the contract format") {
  CHECK(
      LoaderLine(GTASAMF_LOG_INFO, "loader", "SESSION_START", "loader=0.1.0") ==
      "2026-12-01T19:25:03.120 INFO  [loader] SESSION_START: loader=0.1.0\r\n");
  CHECK(
      LoaderLine(GTASAMF_LOG_WARN, "core", "BUILD_DETECTED", "class=unknown") ==
      "2026-12-01T19:25:03.120 WARN  [core] BUILD_DETECTED: class=unknown\r\n");
  CHECK(LoaderLine(GTASAMF_LOG_ERROR, "loader", "CORE_NOT_FOUND", "x") ==
        "2026-12-01T19:25:03.120 ERROR [loader] CORE_NOT_FOUND: x\r\n");
  CHECK(LoaderLine(GTASAMF_LOG_DEBUG, "core", "E", "") ==
        "2026-12-01T19:25:03.120 DEBUG [core] E: \r\n");
}

TEST_CASE("embedded CR/LF are escaped") {
  CHECK(LoaderLine(GTASAMF_LOG_INFO, "loader", "E", "a\r\nb") ==
        "2026-12-01T19:25:03.120 INFO  [loader] E: a\\r\\nb\r\n");
}

TEST_CASE("loader and core formatters are byte-identical") {
  const struct {
    int m_nLoaderLevel;
    gtasamf::eLogLevel m_CoreLevel;
  } levels[] = {{GTASAMF_LOG_DEBUG, gtasamf::LOG_LEVEL_DEBUG},
                {GTASAMF_LOG_INFO, gtasamf::LOG_LEVEL_INFO},
                {GTASAMF_LOG_WARN, gtasamf::LOG_LEVEL_WARN},
                {GTASAMF_LOG_ERROR, gtasamf::LOG_LEVEL_ERROR}};
  for (const char *pComponent : {"loader", "core"}) {
    for (const auto &l : levels) {
      const char *pMsg = "path=C:\\Games\\GTASA \"quoted\" line1\r\nline2";
      CHECK(LoaderLine(l.m_nLoaderLevel, pComponent, "SESSION_START", pMsg) ==
            gtasamf::FormatLogLine(TIME, l.m_CoreLevel, pComponent,
                                   "SESSION_START", pMsg));
    }
  }
}

TEST_CASE("loader formatter truncates but always ends the line") {
  char buf[48];
  std::string longMsg(200, 'x');
  gtasamf_size n =
      gtasamf_format_log_line(buf, sizeof(buf), &TIME, GTASAMF_LOG_INFO,
                              "loader", "E", longMsg.c_str());
  REQUIRE(n == sizeof(buf) - 1);
  CHECK(buf[n - 2] == '\r');
  CHECK(buf[n - 1] == '\n');
  CHECK(buf[n] == '\0');
  CHECK(gtasamf_format_log_line(buf, 2, &TIME, GTASAMF_LOG_INFO, "loader", "E",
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
