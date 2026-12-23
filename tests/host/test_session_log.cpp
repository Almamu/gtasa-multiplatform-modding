// gtasamf#4: the core's session log (core/common/session_log): written at once during start and
// stop, off the logging thread in between, the host's logger, the bounded queue and the flushes.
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

gtasamf_time fixed_time() noexcept { return {2026, 12, 23, 18, 5, 9, 42}; }

// What a LogFile was given, and on which thread; a closed gate holds each append.
struct FileRecord {
    std::mutex m;
    std::condition_variable cv;
    std::string bytes;
    std::vector<std::thread::id> threads;
    bool gate_open = true;
    bool closed = false;
    std::atomic<int> waiting{0};

    void open_gate()
    {
        std::lock_guard<std::mutex> lk(m);
        gate_open = true;
        cv.notify_all();
    }
    std::string text()
    {
        std::lock_guard<std::mutex> lk(m);
        return bytes;
    }
};

class RecordingFile final : public LogFile {
public:
    explicit RecordingFile(std::shared_ptr<FileRecord> r) : r_(std::move(r)) {}
    ~RecordingFile() override
    {
        std::lock_guard<std::mutex> lk(r_->m);
        r_->closed = true;
    }
    void append(std::string_view b) noexcept override
    {
        std::unique_lock<std::mutex> lk(r_->m);
        ++r_->waiting;
        r_->cv.wait(lk, [&] { return r_->gate_open; });
        --r_->waiting;
        r_->bytes.append(b.data(), b.size());
        r_->threads.push_back(std::this_thread::get_id());
    }

private:
    std::shared_ptr<FileRecord> r_;
};

struct HostRecord {
    std::mutex m;
    std::vector<std::pair<int, std::string>> lines;
};

void host_fn(void* user, gtasamf_i32 level, const char* line)
{
    auto* h = static_cast<HostRecord*>(user);
    std::lock_guard<std::mutex> lk(h->m);
    h->lines.emplace_back(level, line);
}

std::string line(LogLevel level, const char* event, const char* message)
{
    return format_log_line(fixed_time(), level, "core", event, message);
}

std::unique_ptr<LogFile> file_for(const std::shared_ptr<FileRecord>& r)
{
    return std::make_unique<RecordingFile>(r);
}

} // namespace

TEST_CASE("before go_async, each line is written at once on the calling thread")
{
    auto r = std::make_shared<FileRecord>();
    SessionLog log(&fixed_time);
    log.open(file_for(r), {});
    log.write(LogLevel::Info, "CORE_START", "core=0.3.0");
    CHECK(r->text() == line(LogLevel::Info, "CORE_START", "core=0.3.0"));
    log.write(LogLevel::Warn, "X", "a\nb");
    CHECK(r->text() == line(LogLevel::Info, "CORE_START", "core=0.3.0") +
                           line(LogLevel::Warn, "X", "a\nb"));
    CHECK(r->threads.size() == 2);
    CHECK(r->threads[0] == std::this_thread::get_id());
    CHECK_FALSE(log.writer_started());
    log.close();
    CHECK(r->closed);
}

TEST_CASE("the host's logger gets each line as the file has it, without its CRLF")
{
    auto r = std::make_shared<FileRecord>();
    HostRecord h;
    SessionLog log(&fixed_time);
    log.open(file_for(r), {&host_fn, &h});
    log.write(LogLevel::Debug, "A", "1");
    log.write(LogLevel::Info, "B", "2");
    log.go_async();
    log.write(LogLevel::Warn, "C", "3");
    log.write(LogLevel::Error, "D", "4\r\n");
    log.close();
    REQUIRE(h.lines.size() == 4);
    std::string joined;
    const int levels[] = {GTASAMF_LOG_DEBUG, GTASAMF_LOG_INFO, GTASAMF_LOG_WARN, GTASAMF_LOG_ERROR};
    for (std::size_t i = 0; i < 4; ++i) {
        CHECK(h.lines[i].first == levels[i]);
        CHECK(h.lines[i].second.find('\r') == std::string::npos);
        CHECK(h.lines[i].second.find('\n') == std::string::npos);
        joined += h.lines[i].second + "\r\n";
    }
    CHECK(joined == r->text());
    const std::string tail = "[core] D: 4\\r\\n"; // CR/LF in a message are escaped, as in the file
    CHECK(h.lines[3].second.compare(h.lines[3].second.size() - tail.size(), tail.size(), tail) == 0);
}

TEST_CASE("without a file, the host's logger still gets the lines")
{
    HostRecord h;
    SessionLog log(&fixed_time);
    log.open(nullptr, {&host_fn, &h});
    log.go_async();
    log.write(LogLevel::Info, "A", "1");
    log.close();
    log.write(LogLevel::Info, "B", "after close");
    REQUIRE(h.lines.size() == 1);
    CHECK(h.lines[0].second + "\r\n" == line(LogLevel::Info, "A", "1"));
    CHECK_FALSE(log.writer_started());
}

TEST_CASE("after go_async, a slow disk never holds the logging thread")
{
    auto r = std::make_shared<FileRecord>();
    SessionLog log(&fixed_time);
    log.open(file_for(r), {});
    log.go_async();
    CHECK_FALSE(log.writer_started()); // the thread starts with the first queued line
    r->gate_open = false;              // every write now waits until the test opens the gate
    auto t0 = Clock::now();
    for (int i = 0; i < 200; ++i) log.write(LogLevel::Info, "TICK", std::to_string(i).c_str());
    auto took = Clock::now() - t0;
    CHECK(took < std::chrono::milliseconds(500)); // the disk is stuck: only queueing happened
    CHECK(log.writer_started());
    r->open_gate();
    log.flush();
    std::string expect;
    for (int i = 0; i < 200; ++i) expect += line(LogLevel::Info, "TICK", std::to_string(i).c_str());
    CHECK(r->text() == expect);
    CHECK(r->threads.front() != std::this_thread::get_id()); // the writer thread wrote the first
    CHECK(log.dropped() == 0);
    log.close();
    CHECK(r->closed);
    CHECK_FALSE(log.writer_started());
}

TEST_CASE("a full queue drops lines, counts them, and the file says LOG_DROPPED")
{
    auto r = std::make_shared<FileRecord>();
    std::size_t one = line(LogLevel::Info, "TICK", "0").size();
    SessionLog log(&fixed_time, one * 4); // room for four lines
    log.open(file_for(r), {});
    log.go_async();
    r->gate_open = false;
    log.write(LogLevel::Info, "TICK", "0"); // taken by the writer, which then waits at the gate
    while (r->waiting.load() == 0) std::this_thread::yield();
    for (int i = 1; i <= 10; ++i) log.write(LogLevel::Info, "TICK", std::to_string(i % 10).c_str());
    CHECK(log.dropped() == 6); // 1..4 queued, 5..10 dropped
    r->open_gate();
    log.flush();
    log.write(LogLevel::Info, "AFTER", "x");
    log.close();
    std::string expect;
    for (int i = 0; i <= 4; ++i) expect += line(LogLevel::Info, "TICK", std::to_string(i).c_str());
    expect += line(LogLevel::Warn, "LOG_DROPPED",
                   "lines=6 reason=\"the session log's queue was full\"");
    expect += line(LogLevel::Info, "AFTER", "x");
    CHECK(r->text() == expect);
}

TEST_CASE("go_sync writes what is queued, then writes at once again")
{
    auto r = std::make_shared<FileRecord>();
    SessionLog log(&fixed_time);
    log.open(file_for(r), {});
    log.go_async();
    for (int i = 0; i < 50; ++i) log.write(LogLevel::Info, "TICK", "q");
    log.go_sync();
    CHECK(r->text().size() == 50 * line(LogLevel::Info, "TICK", "q").size());
    log.write(LogLevel::Info, "SHUTDOWN", "state=ready");
    CHECK(r->text().size() == 50 * line(LogLevel::Info, "TICK", "q").size() +
                                  line(LogLevel::Info, "SHUTDOWN", "state=ready").size());
    CHECK(r->threads.back() == std::this_thread::get_id());
    log.close();
}

TEST_CASE("lines from several threads all arrive, each thread's in its order")
{
    auto r = std::make_shared<FileRecord>();
    HostRecord h;
    SessionLog log(&fixed_time);
    log.open(file_for(r), {&host_fn, &h});
    log.go_async();
    std::vector<std::thread> threads;
    for (int t = 0; t < 4; ++t)
        threads.emplace_back([&log, t] {
            for (int i = 0; i < 250; ++i)
                log.write(LogLevel::Info, "T", (std::to_string(t) + ":" + std::to_string(i)).c_str());
        });
    for (auto& t : threads) t.join();
    log.close();
    std::string host_text;
    for (auto& l : h.lines) host_text += l.second + "\r\n";
    CHECK(host_text == r->text()); // the host's order is the file's
    int next[4] = {0, 0, 0, 0};
    std::size_t at = 0;
    std::string text = r->text();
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

TEST_CASE("close gives up on a writer stuck in a write instead of hanging")
{
    auto r = std::make_shared<FileRecord>();
    SessionLog log(&fixed_time);
    log.open(file_for(r), {});
    log.go_async();
    r->gate_open = false;
    log.write(LogLevel::Info, "STUCK", "1");
    while (r->waiting.load() == 0) std::this_thread::yield();
    auto t0 = Clock::now();
    log.close(SessionLog::CloseMode::Detach);
    CHECK(Clock::now() - t0 < std::chrono::seconds(6));
    CHECK_FALSE(r->closed); // the stuck writer keeps its file
    r->open_gate();         // it finishes and lets go of it
    for (int i = 0; i < 200 && !r->text().size(); ++i)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    CHECK(r->text() == line(LogLevel::Info, "STUCK", "1"));
}

TEST_CASE("host_log_from reads the host's logger from ABI 1.2 info only")
{
    gtasamf_loader_info info{};
    int user = 0;
    info.host_log = &host_fn;
    info.host_log_user = &user;
    info.struct_size = sizeof(info);
    CHECK(host_log_from(info).fn == &host_fn);
    CHECK(host_log_from(info).user == &user);
    info.struct_size = GTASAMF_LOADER_INFO_V1_1_SIZE;
    CHECK(host_log_from(info).fn == nullptr);
}
