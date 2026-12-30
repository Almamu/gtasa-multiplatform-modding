#include "win32_log.h"

static HANDLE g_log = INVALID_HANDLE_VALUE;

bool loader_log_open(const WCHAR *path) {
  loader_log_close();
  g_log =
      CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                  NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
  return g_log != INVALID_HANDLE_VALUE;
}

void loader_log_time(gtasamf_time *t) {
  SYSTEMTIME st;
  GetLocalTime(&st);
  t->year = st.wYear;
  t->month = st.wMonth;
  t->day = st.wDay;
  t->hour = st.wHour;
  t->minute = st.wMinute;
  t->second = st.wSecond;
  t->millisecond = st.wMilliseconds;
}

void loader_log_append(const char *line, gtasamf_size n) {
  if (g_log == INVALID_HANDLE_VALUE)
    return;
  DWORD written = 0;
  WriteFile(g_log, line, (DWORD)n, &written, NULL);
}

void loader_log_write(int level, const char *event, const char *message) {
  if (g_log == INVALID_HANDLE_VALUE)
    return;
  gtasamf_time t;
  loader_log_time(&t);
  char line[1024];
  gtasamf_size n = gtasamf_format_log_line(line, sizeof(line), &t, level,
                                           "loader", event, message);
  loader_log_append(line, n);
}

void loader_log_close() {
  if (g_log != INVALID_HANDLE_VALUE)
    CloseHandle(g_log);
  g_log = INVALID_HANDLE_VALUE;
}

void loader_text_wide(gtasamf_text *t, const WCHAR *w) {
  char buf[1024];
  int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, buf, sizeof(buf), NULL, NULL);
  if (n <= 0)
    return;
  buf[sizeof(buf) - 1] = '\0';
  gtasamf_text_str(t, buf);
}
