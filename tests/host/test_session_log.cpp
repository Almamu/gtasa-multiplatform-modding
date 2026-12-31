// gtasamf#4: the core's session log (core/common/session_log): written at once
// during start and stop, off the logging thread in between, the host's logger,
// the bounded queue and the flushes.
#include "doctest.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "common/session_log.h"

using namespace gtasamf;
using Clock = std::chrono::steady_clock;

namespace {

gtasamf_time FixedTime() noexcept { return {2026, 12, 23, 18, 5, 9, 42}; }

// What a LogFile was given, and on which thread; a closed gate holds each
// append.
struct CFileRecord {
  std::mutex m_M;
  std::condition_variable m_Cv;
  std::string m_Bytes;
  std::vector<std::thread::id> m_Threads;
  bool m_bGateOpen = true;
  bool m_bClosed = false;
  std::atomic<int> m_Waiting{0};

  void OpenGate() {
    std::lock_guard<std::mutex> lk(m_M);
    m_bGateOpen = true;
    m_Cv.notify_all();
  }
  std::string Text() {
    std::lock_guard<std::mutex> lk(m_M);
    return m_Bytes;
  }
};

class CRecordingFile final : public CLogFile {
public:
  explicit CRecordingFile(std::shared_ptr<CFileRecord> r) : m_R(std::move(r)) {}
  ~CRecordingFile() override {
    std::lock_guard<std::mutex> lk(m_R->m_M);
    m_R->m_bClosed = true;
  }
  void Append(std::string_view b) noexcept override {
    std::unique_lock<std::mutex> lk(m_R->m_M);
    ++m_R->m_Waiting;
    m_R->m_Cv.wait(lk, [&] { return m_R->m_bGateOpen; });
    --m_R->m_Waiting;
    m_R->m_Bytes.append(b.data(), b.size());
    m_R->m_Threads.push_back(std::this_thread::get_id());
  }

private:
  std::shared_ptr<CFileRecord> m_R;
};

struct CHostRecord {
  std::mutex m_M;
  std::vector<std::pair<int, std::string>> m_Lines;
};

void HostFn(void *pUser, gtasamf_i32 level, const char *pLine) {
  auto *pH = static_cast<CHostRecord *>(pUser);
  std::lock_guard<std::mutex> lk(pH->m_M);
  pH->m_Lines.emplace_back(level, pLine);
}

std::string Line(eLogLevel level, const char *pEvent, const char *pMessage) {
  return FormatLogLine(FixedTime(), level, "core", pEvent, pMessage);
}

std::unique_ptr<CLogFile> FileFor(const std::shared_ptr<CFileRecord> &r) {
  return std::make_unique<CRecordingFile>(r);
}

} // namespace

TEST_CASE(
    "before go_async, each line is written at once on the calling thread") {
  auto r = std::make_shared<CFileRecord>();
  CSessionLog log(&FixedTime);
  log.Open(FileFor(r), {});
  log.Write(LOG_LEVEL_INFO, "CORE_START", "core=0.3.0");
  CHECK(r->Text() == Line(LOG_LEVEL_INFO, "CORE_START", "core=0.3.0"));
  log.Write(LOG_LEVEL_WARN, "X", "a\nb");
  CHECK(r->Text() == Line(LOG_LEVEL_INFO, "CORE_START", "core=0.3.0") +
                         Line(LOG_LEVEL_WARN, "X", "a\nb"));
  CHECK(r->m_Threads.size() == 2);
  CHECK(r->m_Threads[0] == std::this_thread::get_id());
  CHECK_FALSE(log.WriterStarted());
  log.Close();
  CHECK(r->m_bClosed);
}

TEST_CASE(
    "the host's logger gets each line as the file has it, without its CRLF") {
  auto r = std::make_shared<CFileRecord>();
  CHostRecord h;
  CSessionLog log(&FixedTime);
  log.Open(FileFor(r), {&HostFn, &h});
  log.Write(LOG_LEVEL_DEBUG, "A", "1");
  log.Write(LOG_LEVEL_INFO, "B", "2");
  log.GoAsync();
  log.Write(LOG_LEVEL_WARN, "C", "3");
  log.Write(LOG_LEVEL_ERROR, "D", "4\r\n");
  log.Close();
  REQUIRE(h.m_Lines.size() == 4);
  std::string joined;
  const int levels[] = {GTASAMF_LOG_DEBUG, GTASAMF_LOG_INFO, GTASAMF_LOG_WARN,
                        GTASAMF_LOG_ERROR};
  for (size_t i = 0; i < 4; ++i) {
    CHECK(h.m_Lines[i].first == levels[i]);
    CHECK(h.m_Lines[i].second.find('\r') == std::string::npos);
    CHECK(h.m_Lines[i].second.find('\n') == std::string::npos);
    joined += h.m_Lines[i].second + "\r\n";
  }
  CHECK(joined == r->Text());
  const std::string tail =
      "[core] D: 4\\r\\n"; // CR/LF in a message are escaped, as in the file
  CHECK(h.m_Lines[3].second.compare(h.m_Lines[3].second.size() - tail.size(),
                                    tail.size(), tail) == 0);
}

TEST_CASE("without a file, the host's logger still gets the lines") {
  CHostRecord h;
  CSessionLog log(&FixedTime);
  log.Open(nullptr, {&HostFn, &h});
  log.GoAsync();
  log.Write(LOG_LEVEL_INFO, "A", "1");
  log.Close();
  log.Write(LOG_LEVEL_INFO, "B", "after close");
  REQUIRE(h.m_Lines.size() == 1);
  CHECK(h.m_Lines[0].second + "\r\n" == Line(LOG_LEVEL_INFO, "A", "1"));
  CHECK_FALSE(log.WriterStarted());
}

TEST_CASE("after go_async, a slow disk never holds the logging thread") {
  auto r = std::make_shared<CFileRecord>();
  CSessionLog log(&FixedTime);
  log.Open(FileFor(r), {});
  log.GoAsync();
  CHECK_FALSE(
      log.WriterStarted()); // the thread starts with the first queued line
  r->m_bGateOpen = false; // every write now waits until the test opens the gate
  auto t0 = Clock::now();
  for (int i = 0; i < 200; ++i)
    log.Write(LOG_LEVEL_INFO, "TICK", std::to_string(i).c_str());
  auto took = Clock::now() - t0;
  CHECK(took < std::chrono::milliseconds(
                   500)); // the disk is stuck: only queueing happened
  CHECK(log.WriterStarted());
  // the writer thread takes its first batch and waits at the stuck disk; on a
  // busy machine it may not have run yet, and a flush now would drain the queue
  // on this thread instead (the check below is about the writer's write)
  for (int i = 0; i < 5000 && r->m_Waiting.load() == 0; ++i)
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  CHECK(r->m_Waiting.load() > 0);
  r->OpenGate();
  log.Flush();
  std::string expect;
  for (int i = 0; i < 200; ++i)
    expect += Line(LOG_LEVEL_INFO, "TICK", std::to_string(i).c_str());
  CHECK(r->Text() == expect);
  CHECK(r->m_Threads.front() !=
        std::this_thread::get_id()); // the writer thread wrote the first
  CHECK(log.Dropped() == 0);
  log.Close();
  CHECK(r->m_bClosed);
  CHECK_FALSE(log.WriterStarted());
}

TEST_CASE(
    "a full queue drops lines, counts them, and the file says LOG_DROPPED") {
  auto r = std::make_shared<CFileRecord>();
  size_t one = Line(LOG_LEVEL_INFO, "TICK", "0").size();
  CSessionLog log(&FixedTime, one * 4); // room for four lines
  log.Open(FileFor(r), {});
  log.GoAsync();
  r->m_bGateOpen = false;
  log.Write(LOG_LEVEL_INFO, "TICK",
            "0"); // taken by the writer, which then waits at the gate
  while (r->m_Waiting.load() == 0)
    std::this_thread::yield();
  for (int i = 1; i <= 10; ++i)
    log.Write(LOG_LEVEL_INFO, "TICK", std::to_string(i % 10).c_str());
  CHECK(log.Dropped() == 6); // 1..4 queued, 5..10 dropped
  r->OpenGate();
  log.Flush();
  log.Write(LOG_LEVEL_INFO, "AFTER", "x");
  log.Close();
  std::string expect;
  for (int i = 0; i <= 4; ++i)
    expect += Line(LOG_LEVEL_INFO, "TICK", std::to_string(i).c_str());
  expect += Line(LOG_LEVEL_WARN, "LOG_DROPPED",
                 "lines=6 reason=\"the session log's queue was full\"");
  expect += Line(LOG_LEVEL_INFO, "AFTER", "x");
  CHECK(r->Text() == expect);
}

TEST_CASE("go_sync writes what is queued, then writes at once again") {
  auto r = std::make_shared<CFileRecord>();
  CSessionLog log(&FixedTime);
  log.Open(FileFor(r), {});
  log.GoAsync();
  for (int i = 0; i < 50; ++i)
    log.Write(LOG_LEVEL_INFO, "TICK", "q");
  log.GoSync();
  CHECK(r->Text().size() == 50 * Line(LOG_LEVEL_INFO, "TICK", "q").size());
  log.Write(LOG_LEVEL_INFO, "SHUTDOWN", "state=ready");
  CHECK(r->Text().size() ==
        50 * Line(LOG_LEVEL_INFO, "TICK", "q").size() +
            Line(LOG_LEVEL_INFO, "SHUTDOWN", "state=ready").size());
  CHECK(r->m_Threads.back() == std::this_thread::get_id());
  log.Close();
}

TEST_CASE("lines from several threads all arrive, each thread's in its order") {
  auto r = std::make_shared<CFileRecord>();
  CHostRecord h;
  CSessionLog log(&FixedTime);
  log.Open(FileFor(r), {&HostFn, &h});
  log.GoAsync();
  std::vector<std::thread> threads;
  threads.reserve(4);
  for (int t = 0; t < 4; ++t)
    threads.emplace_back([&log, t] {
      for (int i = 0; i < 250; ++i)
        log.Write(LOG_LEVEL_INFO, "T",
                  (std::to_string(t) + ":" + std::to_string(i)).c_str());
    });
  for (auto &t : threads)
    t.join();
  log.Close();
  std::string hostText;
  for (auto &l : h.m_Lines)
    hostText += l.second + "\r\n";
  CHECK(hostText == r->Text()); // the host's order is the file's
  int next[4] = {0, 0, 0, 0};
  size_t at = 0;
  std::string text = r->Text();
  int lines = 0;
  while ((at = text.find("] T: ", at)) != std::string::npos) {
    at += 5;
    int t = text[at] - '0';
    int i = std::stoi(text.substr(at + 2));
    CHECK(i == next[t]);
    next[t] = i + 1;
    ++lines;
  }
  CHECK(lines == 1000);
}

TEST_CASE("close gives up on a writer stuck in a write instead of hanging") {
  auto r = std::make_shared<CFileRecord>();
  CSessionLog log(&FixedTime);
  log.Open(FileFor(r), {});
  log.GoAsync();
  r->m_bGateOpen = false;
  log.Write(LOG_LEVEL_INFO, "STUCK", "1");
  while (r->m_Waiting.load() == 0)
    std::this_thread::yield();
  auto t0 = Clock::now();
  log.Close(CSessionLog::CLOSE_DETACH);
  CHECK(Clock::now() - t0 < std::chrono::seconds(6));
  CHECK_FALSE(r->m_bClosed); // the stuck writer keeps its file
  r->OpenGate();             // it finishes and lets go of it
  for (int i = 0; i < 200 && !r->Text().size(); ++i)
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  CHECK(r->Text() == Line(LOG_LEVEL_INFO, "STUCK", "1"));
}

TEST_CASE("host_log_from reads the host's logger from ABI 1.2 info only") {
  gtasamf_loader_info info{};
  int user = 0;
  info.host_log = &HostFn;
  info.host_log_user = &user;
  info.struct_size = sizeof(info);
  CHECK(HostLogFrom(info).m_pFn == &HostFn);
  CHECK(HostLogFrom(info).m_pUser == &user);
  info.struct_size = GTASAMF_LOADER_INFO_V1_1_SIZE;
  CHECK(HostLogFrom(info).m_pFn == nullptr);
}
