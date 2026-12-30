#include "common/session_log.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <string>

namespace gtasamf {

// How long a flush or close waits for a write the writer thread has under way
// (a slow or stuck disk) before it gives up. Only at stop, exit and the core's
// fatal paths: a game thread's write() never waits.
constexpr std::chrono::milliseconds WRITE_WAIT{2000};

struct CSessionLog::CState {
  std::unique_ptr<CLogFile> m_File;
  CSessionLog::Clock m_pClock = nullptr;
  size_t m_nCap = 0;

  std::timed_mutex
      m_WriteLock; // held while bytes go to the file; taken before queue_lock
  std::mutex m_QueueLock;
  std::condition_variable m_Wake;    // the writer: lines queued, or stop
  std::condition_variable m_Stopped; // the closer: the writer has left its loop
  std::string m_Queue;               // whole lines waiting, in order
  std::string m_Spare;            // the batch being written (under write_lock)
  uint64_t m_nDroppedPending = 0; // dropped since the last LOG_DROPPED line
  uint64_t m_nDroppedTotal = 0;
  bool m_bStop = false;
  bool m_bLoopDone = false;
};

namespace {

using State = CSessionLog::CState;

gtasamf_i32 ToLevel(eLogLevel level) {
  switch (level) {
  case LOG_LEVEL_DEBUG:
    return GTASAMF_LOG_DEBUG;
  case LOG_LEVEL_INFO:
    return GTASAMF_LOG_INFO;
  case LOG_LEVEL_WARN:
    return GTASAMF_LOG_WARN;
  case LOG_LEVEL_ERROR:
    return GTASAMF_LOG_ERROR;
  }
  return GTASAMF_LOG_ERROR;
}

// Writes everything queued, then the LOG_DROPPED line for what a full queue
// dropped after it. The caller holds write_lock.
void Drain(State &s) noexcept {
  try {
    uint64_t dropped = 0;
    {
      std::lock_guard<std::mutex> lk(s.m_QueueLock);
      s.m_Spare.swap(s.m_Queue); // the queue keeps the spare's capacity: no
                                 // allocation next time
      dropped = s.m_nDroppedPending;
      s.m_nDroppedPending = 0;
    }
    if (dropped)
      s.m_Spare +=
          FormatLogLine(s.m_pClock(), LOG_LEVEL_WARN, "core", "LOG_DROPPED",
                        "lines=" + std::to_string(dropped) +
                            " reason=\"the session log's queue was full\"");
    if (!s.m_Spare.empty() && s.m_File)
      s.m_File->Append(s.m_Spare);
    // a log write that fails is dropped: nothing may throw out of the log
    // NOLINTNEXTLINE(bugprone-empty-catch)
  } catch (...) {
  }
  s.m_Spare.clear();
}

void WriterLoop(std::shared_ptr<State> s) noexcept {
  for (;;) {
    {
      std::unique_lock<std::mutex> lk(s->m_QueueLock);
      s->m_Wake.wait(lk, [&] {
        return s->m_bStop || !s->m_Queue.empty() || s->m_nDroppedPending;
      });
      if (s->m_bStop)
        break; // the closer writes what is left itself
    }
    std::lock_guard<std::timed_mutex> w(s->m_WriteLock);
    Drain(*s);
  }
  std::lock_guard<std::mutex> lk(s->m_QueueLock);
  s->m_bLoopDone = true;
  s->m_Stopped.notify_all();
}

// flush() on the calling thread: waits only for a write under way, and gives up
// after kWriteWait.
void FlushState(State &s, std::chrono::milliseconds wait) noexcept {
  if (!s.m_WriteLock.try_lock_for(wait))
    return;
  Drain(s);
  s.m_WriteLock.unlock();
}

} // namespace

CHostLog HostLogFrom(const gtasamf_loader_info &info) noexcept {
  if (info.struct_size < GTASAMF_LOADER_INFO_V1_2_SIZE)
    return {};
  return {info.host_log, info.host_log_user};
}

CSessionLog::CSessionLog(Clock pClock, size_t queueBytes) noexcept
    : m_pClock(pClock), m_nQueueBytes(queueBytes) {}

CSessionLog::~CSessionLog() {
  // Never closed (a static destroyed at exit without stop): never
  // std::terminate on a joinable thread. The thread keeps its state alive.
  if (m_Thread.joinable())
    m_Thread.detach();
}

void CSessionLog::Open(std::unique_ptr<CLogFile> file, CHostLog host) noexcept {
  Close();
  std::lock_guard<std::mutex> order(m_Order);
  try {
    auto s = std::make_shared<CState>();
    s->m_File = std::move(file);
    s->m_pClock = m_pClock;
    s->m_nCap = m_nQueueBytes;
    m_State = std::move(s);
  } catch (...) {
    m_State.reset();
  }
  m_Host = host;
  m_bAsync = false;
  m_bThreadFailed = false;
}

void CSessionLog::WriteNow(const std::string &line) noexcept {
  CState &s = *m_State;
  if (!s.m_WriteLock.try_lock_for(WRITE_WAIT))
    return;
  Drain(s); // anything queued goes first
  if (s.m_File && !line.empty())
    s.m_File->Append(line);
  s.m_WriteLock.unlock();
}

void CSessionLog::Write(eLogLevel level, std::string_view event,
                        std::string_view message) noexcept {
  try {
    std::lock_guard<std::mutex> order(m_Order);
    if (!m_State && !m_Host.m_pFn)
      return;
    std::string line = FormatLogLine(m_pClock(), level, "core", event, message);
    if (m_Host.m_pFn) {
      line[line.size() - 2] = '\0'; // the same text, without its CRLF
      m_Host.m_pFn(m_Host.m_pUser, ToLevel(level), line.c_str());
      line[line.size() - 2] = '\r';
    }
    if (!m_State || !m_State->m_File)
      return;
    if (!m_bAsync || m_bThreadFailed)
      return WriteNow(line);

    CState &s = *m_State;
    bool notify = false;
    {
      std::lock_guard<std::mutex> lk(s.m_QueueLock);
      if (s.m_Queue.size() + line.size() > s.m_nCap) {
        ++s.m_nDroppedPending;
        ++s.m_nDroppedTotal;
      } else {
        notify = s.m_Queue.empty();
        s.m_Queue += line;
      }
    }
    if (!m_Thread.joinable()) {
      try {
        m_Thread = std::thread(WriterLoop, m_State);
      } catch (...) {
        m_bThreadFailed = true; // no thread: written at once, as before
        return WriteNow(std::string());
      }
    } else if (notify) {
      s.m_Wake.notify_one();
    }
    // a log write that fails is dropped: nothing may throw out of the log
    // NOLINTNEXTLINE(bugprone-empty-catch)
  } catch (...) {
  }
}

void CSessionLog::GoAsync() noexcept {
  std::lock_guard<std::mutex> order(m_Order);
  m_bAsync = true;
}

void CSessionLog::GoSync() noexcept {
  std::lock_guard<std::mutex> order(m_Order);
  m_bAsync = false;
  if (m_State)
    FlushState(*m_State, WRITE_WAIT);
}

void CSessionLog::Flush() noexcept {
  std::lock_guard<std::mutex> order(m_Order);
  if (m_State)
    FlushState(*m_State, WRITE_WAIT);
}

void CSessionLog::Close(eCloseMode mode) noexcept {
  std::lock_guard<std::mutex> order(m_Order);
  m_Host = {};
  m_bAsync = false;
  if (!m_State)
    return;
  std::shared_ptr<CState> s = std::move(m_State);
  bool threadGone = !m_Thread.joinable();
  if (!threadGone) {
    {
      std::lock_guard<std::mutex> lk(s->m_QueueLock);
      s->m_bStop = true;
    }
    s->m_Wake.notify_one();
  }
  // The rest is written here, by the caller: at process exit the writer may
  // already be gone.
  FlushState(*s, mode == CLOSE_ABANDON ? std::chrono::milliseconds(100)
                                       : WRITE_WAIT);
  if (!threadGone) {
    if (mode != CLOSE_ABANDON) {
      std::unique_lock<std::mutex> lk(s->m_QueueLock);
      threadGone =
          s->m_Stopped.wait_for(lk, WRITE_WAIT, [&] { return s->m_bLoopDone; });
    }
    if (threadGone && mode == CLOSE_JOIN)
      m_Thread.join();
    else
      m_Thread.detach();
  }
  // A writer still in a write keeps the state (and the open file) alive until
  // it leaves.
  if (threadGone)
    s->m_File.reset();
}

uint64_t CSessionLog::Dropped() const noexcept {
  std::lock_guard<std::mutex> order(m_Order);
  CState *pS = m_State.get();
  if (!pS)
    return 0;
  std::lock_guard<std::mutex> lk(pS->m_QueueLock);
  return pS->m_nDroppedTotal;
}

} // namespace gtasamf
