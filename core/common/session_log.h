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
class LogFile {
public:
  virtual ~LogFile() = default;
  virtual void append(std::string_view bytes) noexcept = 0;
};

struct HostLog {
  gtasamf_host_log_fn fn = nullptr;
  void *user = nullptr;
};

// The host's logger from the loader's info: only an ABI 1.2 (or later) info has
// one.
HostLog host_log_from(const gtasamf_loader_info &info) noexcept;

class SessionLog {
public:
  using Clock =
      gtasamf_time (*)() noexcept; // local time, for each line's timestamp
  static constexpr std::size_t default_queue_bytes = 256 * 1024;

  explicit SessionLog(Clock clock,
                      std::size_t queue_bytes = default_queue_bytes) noexcept;
  ~SessionLog();
  SessionLog(const SessionLog &) = delete;
  SessionLog &operator=(const SessionLog &) = delete;

  // file may be null (no session.log: only the host's logger, if any, gets the
  // lines).
  void open(std::unique_ptr<LogFile> file, HostLog host) noexcept;
  void write(LogLevel level, std::string_view event,
             std::string_view message) noexcept;

  void go_async() noexcept; // from now on the file's lines are queued for the
                            // writer thread
  void go_sync() noexcept;  // flush, then write at once again
  void flush() noexcept;

  enum class CloseMode {
    Join,   // wait for the writer thread to finish (up to 2 s), as at a normal
            // exit
    Detach, // wait for it to stop writing, but don't join it (under the Windows
            // loader lock)
    Abandon, // don't wait at all: the process is exiting and the thread is
             // already gone
  };
  // Flushes, stops the writer thread and closes the file. The host's logger is
  // never called after close() returns.
  void close(CloseMode mode = CloseMode::Join) noexcept;

  std::uint64_t
  dropped() const noexcept; // lines dropped for a full queue since open()
  bool writer_started() const noexcept { return thread_.joinable(); }

  struct State; // shared with the writer thread, which may outlive a close()
                // that gave up

private:
  void write_now(const std::string &line) noexcept;

  Clock clock_;
  std::size_t queue_bytes_;
  std::shared_ptr<State> state_;
  HostLog host_;
  mutable std::mutex order_; // the host gets the lines in the file's order
  bool async_ = false;
  bool thread_failed_ = false;
  std::thread thread_;
};

} // namespace gtasamf
