// The core's session log (contracts/log-format.md), shared by every backend:
// each line is formatted where it is logged, handed to the host's logger if
// there is one (ABI 1.2), and appended to session.log through the backend's
// LogFile.
//
// - During start() and stop() the file is written at once, on the calling
// thread, as before: the
//   loader's lines come before and after the core's in the same file, and
//   start() may run under the Windows loader lock, where the core must not
//   create threads.
// - In between (go_async), a line is queued and a writer thread of the log's
// own writes it, so a
//   game thread never waits on the disk. The thread starts with the first
//   queued line. The queue is bounded: a full queue drops the line and counts
//   it, and the file then says LOG_DROPPED.
// - flush() writes everything queued before it returns, on the calling thread
// (it never waits on
//   the writer thread, only on a write the thread has under way). go_sync() and
//   close() flush.
//
// Never throws; failures are silent (logging must never affect the game).
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>

#include "common/log_format.h"
#include "gtasamf/boundary.h"

namespace gtasamf {

// Where the backend writes the session log's bytes: whole lines, one call per
// batch. Destroying it closes the file.
class CLogFile {
public:
  virtual ~CLogFile() = default;
  virtual void Append(std::string_view bytes) noexcept = 0;
};

struct CHostLog {
  gtasamf_host_log_fn m_pFn = nullptr;
  void *m_pUser = nullptr;
};

// The host's logger from the loader's info: only an ABI 1.2 (or later) info has
// one.
CHostLog HostLogFrom(const gtasamf_loader_info &info) noexcept;

class CSessionLog {
public:
  using Clock =
      gtasamf_time (*)() noexcept; // local time, for each line's timestamp
  static constexpr size_t DEFAULT_QUEUE_BYTES = 256 * 1024;

  explicit CSessionLog(Clock pClock,
                       size_t queueBytes = DEFAULT_QUEUE_BYTES) noexcept;
  ~CSessionLog();
  CSessionLog(const CSessionLog &) = delete;
  CSessionLog &operator=(const CSessionLog &) = delete;

  // file may be null (no session.log: only the host's logger, if any, gets the
  // lines).
  void Open(std::unique_ptr<CLogFile> file, CHostLog host) noexcept;
  void Write(eLogLevel level, std::string_view event,
             std::string_view message) noexcept;

  void GoAsync() noexcept; // from now on the file's lines are queued for the
                           // writer thread
  void GoSync() noexcept;  // flush, then write at once again
  void Flush() noexcept;

  enum eCloseMode {
    CLOSE_JOIN,    // wait for the writer thread to finish (up to 2 s), as at a
                   // normal exit
    CLOSE_DETACH,  // wait for it to stop writing, but don't join it (under the
                   // Windows loader lock)
    CLOSE_ABANDON, // don't wait at all: the process is exiting and the thread
                   // is already gone
  };
  // Flushes, stops the writer thread and closes the file. The host's logger is
  // never called after close() returns.
  void Close(eCloseMode mode = CLOSE_JOIN) noexcept;

  uint64_t
  Dropped() const noexcept; // lines dropped for a full queue since open()
  bool WriterStarted() const noexcept { return m_Thread.joinable(); }

  struct CState; // shared with the writer thread, which may outlive a close()
                 // that gave up

private:
  void WriteNow(const std::string &line) noexcept;

  Clock m_pClock;
  size_t m_nQueueBytes;
  std::shared_ptr<CState> m_State;
  CHostLog m_Host;
  mutable std::mutex m_Order; // the host gets the lines in the file's order
  bool m_bAsync = false;
  bool m_bThreadFailed = false;
  std::thread m_Thread;
};

} // namespace gtasamf
