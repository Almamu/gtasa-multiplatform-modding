#include "common/session_log.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <string>

namespace gtasamf {

// How long a flush or close waits for a write the writer thread has under way (a slow or stuck
// disk) before it gives up. Only at stop, exit and the core's fatal paths: a game thread's
// write() never waits.
constexpr std::chrono::milliseconds kWriteWait{2000};

struct SessionLog::State {
    std::unique_ptr<LogFile> file;
    SessionLog::Clock clock = nullptr;
    std::size_t cap = 0;

    std::timed_mutex write_lock; // held while bytes go to the file; taken before queue_lock
    std::mutex queue_lock;
    std::condition_variable wake;    // the writer: lines queued, or stop
    std::condition_variable stopped; // the closer: the writer has left its loop
    std::string queue;               // whole lines waiting, in order
    std::string spare;               // the batch being written (under write_lock)
    std::uint64_t dropped_pending = 0; // dropped since the last LOG_DROPPED line
    std::uint64_t dropped_total = 0;
    bool stop = false;
    bool loop_done = false;
};

namespace {

using State = SessionLog::State;

gtasamf_i32 to_level(LogLevel level)
{
    switch (level) {
    case LogLevel::Debug: return GTASAMF_LOG_DEBUG;
    case LogLevel::Info: return GTASAMF_LOG_INFO;
    case LogLevel::Warn: return GTASAMF_LOG_WARN;
    case LogLevel::Error: return GTASAMF_LOG_ERROR;
    }
    return GTASAMF_LOG_ERROR;
}

// Writes everything queued, then the LOG_DROPPED line for what a full queue dropped after it.
// The caller holds write_lock.
void drain(State& s) noexcept
{
    try {
        std::uint64_t dropped = 0;
        {
            std::lock_guard<std::mutex> lk(s.queue_lock);
            s.spare.swap(s.queue); // the queue keeps the spare's capacity: no allocation next time
            dropped = s.dropped_pending;
            s.dropped_pending = 0;
        }
        if (dropped)
            s.spare += format_log_line(s.clock(), LogLevel::Warn, "core", "LOG_DROPPED",
                                       "lines=" + std::to_string(dropped) +
                                           " reason=\"the session log's queue was full\"");
        if (!s.spare.empty() && s.file) s.file->append(s.spare);
    } catch (...) {
    }
    s.spare.clear();
}

void writer_loop(std::shared_ptr<State> s) noexcept
{
    for (;;) {
        {
            std::unique_lock<std::mutex> lk(s->queue_lock);
            s->wake.wait(lk, [&] { return s->stop || !s->queue.empty() || s->dropped_pending; });
            if (s->stop) break; // the closer writes what is left itself
        }
        std::lock_guard<std::timed_mutex> w(s->write_lock);
        drain(*s);
    }
    std::lock_guard<std::mutex> lk(s->queue_lock);
    s->loop_done = true;
    s->stopped.notify_all();
}

// flush() on the calling thread: waits only for a write under way, and gives up after kWriteWait.
void flush_state(State& s, std::chrono::milliseconds wait) noexcept
{
    if (!s.write_lock.try_lock_for(wait)) return;
    drain(s);
    s.write_lock.unlock();
}

} // namespace

HostLog host_log_from(const gtasamf_loader_info& info) noexcept
{
    if (info.struct_size < GTASAMF_LOADER_INFO_V1_2_SIZE) return {};
    return {info.host_log, info.host_log_user};
}

SessionLog::SessionLog(Clock clock, std::size_t queue_bytes) noexcept
    : clock_(clock), queue_bytes_(queue_bytes)
{
}

SessionLog::~SessionLog()
{
    // Never closed (a static destroyed at exit without stop): never std::terminate on a joinable
    // thread. The thread keeps its state alive.
    if (thread_.joinable()) thread_.detach();
}

void SessionLog::open(std::unique_ptr<LogFile> file, HostLog host) noexcept
{
    close();
    std::lock_guard<std::mutex> order(order_);
    try {
        auto s = std::make_shared<State>();
        s->file = std::move(file);
        s->clock = clock_;
        s->cap = queue_bytes_;
        state_ = std::move(s);
    } catch (...) {
        state_.reset();
    }
    host_ = host;
    async_ = false;
    thread_failed_ = false;
}

void SessionLog::write_now(const std::string& line) noexcept
{
    State& s = *state_;
    if (!s.write_lock.try_lock_for(kWriteWait)) return;
    drain(s); // anything queued goes first
    if (s.file && !line.empty()) s.file->append(line);
    s.write_lock.unlock();
}

void SessionLog::write(LogLevel level, std::string_view event, std::string_view message) noexcept
{
    try {
        std::lock_guard<std::mutex> order(order_);
        if (!state_ && !host_.fn) return;
        std::string line = format_log_line(clock_(), level, "core", event, message);
        if (host_.fn) {
            line[line.size() - 2] = '\0'; // the same text, without its CRLF
            host_.fn(host_.user, to_level(level), line.c_str());
            line[line.size() - 2] = '\r';
        }
        if (!state_ || !state_->file) return;
        if (!async_ || thread_failed_) return write_now(line);

        State& s = *state_;
        bool notify = false;
        {
            std::lock_guard<std::mutex> lk(s.queue_lock);
            if (s.queue.size() + line.size() > s.cap) {
                ++s.dropped_pending;
                ++s.dropped_total;
            } else {
                notify = s.queue.empty();
                s.queue += line;
            }
        }
        if (!thread_.joinable()) {
            try {
                thread_ = std::thread(writer_loop, state_);
            } catch (...) {
                thread_failed_ = true; // no thread: written at once, as before
                return write_now(std::string());
            }
        } else if (notify) {
            s.wake.notify_one();
        }
    } catch (...) {
    }
}

void SessionLog::go_async() noexcept
{
    std::lock_guard<std::mutex> order(order_);
    async_ = true;
}

void SessionLog::go_sync() noexcept
{
    std::lock_guard<std::mutex> order(order_);
    async_ = false;
    if (state_) flush_state(*state_, kWriteWait);
}

void SessionLog::flush() noexcept
{
    std::lock_guard<std::mutex> order(order_);
    if (state_) flush_state(*state_, kWriteWait);
}

void SessionLog::close(CloseMode mode) noexcept
{
    std::lock_guard<std::mutex> order(order_);
    host_ = {};
    async_ = false;
    if (!state_) return;
    std::shared_ptr<State> s = std::move(state_);
    bool thread_gone = !thread_.joinable();
    if (!thread_gone) {
        {
            std::lock_guard<std::mutex> lk(s->queue_lock);
            s->stop = true;
        }
        s->wake.notify_one();
    }
    // The rest is written here, by the caller: at process exit the writer may already be gone.
    flush_state(*s, mode == CloseMode::Abandon ? std::chrono::milliseconds(100) : kWriteWait);
    if (!thread_gone) {
        if (mode != CloseMode::Abandon) {
            std::unique_lock<std::mutex> lk(s->queue_lock);
            thread_gone = s->stopped.wait_for(lk, kWriteWait, [&] { return s->loop_done; });
        }
        if (thread_gone && mode == CloseMode::Join) thread_.join();
        else thread_.detach();
    }
    // A writer still in a write keeps the state (and the open file) alive until it leaves.
    if (thread_gone) s->file.reset();
}

std::uint64_t SessionLog::dropped() const noexcept
{
    std::lock_guard<std::mutex> order(order_);
    State* s = state_.get();
    if (!s) return 0;
    std::lock_guard<std::mutex> lk(s->queue_lock);
    return s->dropped_total;
}

} // namespace gtasamf
