// 006 T016: the engine wrapper (core/common/mods/runtime): load, instantiate with a memory cap,
// calls, traps, the instruction limit, host functions with context, bounds checks, the WASI subset.
#include "doctest.h"

#include <stdexcept>
#include <string>
#include <vector>

#include "common/mods/runtime.h"

using namespace gtasamf::mods;

namespace {

// wat2wasm of:
//   (module
//     (import "test" "host_add" (func $host_add (param i32 i32) (result i32)))
//     (import "wasi_snapshot_preview1" "fd_write" (func $fd_write (param i32 i32 i32 i32) (result i32)))
//     (memory (export "memory") 1 4)
//     (data (i32.const 16) "hello\nworld")
//     (func (export "answer") (result i32) i32.const 42)
//     (func (export "add_via_host") (param i32 i32) (result i32) local.get 0 local.get 1 call $host_add)
//     (func (export "spin") (loop $l br $l))
//     (func (export "boom") unreachable)
//     (func (export "grow") (param i32) (result i32) local.get 0 memory.grow)
//     (func (export "say") (result i32)
//       (i32.store (i32.const 0) (i32.const 16))
//       (i32.store (i32.const 4) (i32.const 11))
//       (call $fd_write (i32.const 1) (i32.const 0) (i32.const 1) (i32.const 8))))
const std::vector<std::uint8_t> kModule = {
    0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00, 0x01, 0x1b, 0x05, 0x60, 0x02, 0x7f, 0x7f, 0x01,
    0x7f, 0x60, 0x04, 0x7f, 0x7f, 0x7f, 0x7f, 0x01, 0x7f, 0x60, 0x00, 0x01, 0x7f, 0x60, 0x00, 0x00,
    0x60, 0x01, 0x7f, 0x01, 0x7f, 0x02, 0x33, 0x02, 0x04, 0x74, 0x65, 0x73, 0x74, 0x08, 0x68, 0x6f,
    0x73, 0x74, 0x5f, 0x61, 0x64, 0x64, 0x00, 0x00, 0x16, 0x77, 0x61, 0x73, 0x69, 0x5f, 0x73, 0x6e,
    0x61, 0x70, 0x73, 0x68, 0x6f, 0x74, 0x5f, 0x70, 0x72, 0x65, 0x76, 0x69, 0x65, 0x77, 0x31, 0x08,
    0x66, 0x64, 0x5f, 0x77, 0x72, 0x69, 0x74, 0x65, 0x00, 0x01, 0x03, 0x07, 0x06, 0x02, 0x00, 0x03,
    0x03, 0x04, 0x02, 0x05, 0x04, 0x01, 0x01, 0x01, 0x04, 0x07, 0x3d, 0x07, 0x06, 0x6d, 0x65, 0x6d,
    0x6f, 0x72, 0x79, 0x02, 0x00, 0x06, 0x61, 0x6e, 0x73, 0x77, 0x65, 0x72, 0x00, 0x02, 0x0c, 0x61,
    0x64, 0x64, 0x5f, 0x76, 0x69, 0x61, 0x5f, 0x68, 0x6f, 0x73, 0x74, 0x00, 0x03, 0x04, 0x73, 0x70,
    0x69, 0x6e, 0x00, 0x04, 0x04, 0x62, 0x6f, 0x6f, 0x6d, 0x00, 0x05, 0x04, 0x67, 0x72, 0x6f, 0x77,
    0x00, 0x06, 0x03, 0x73, 0x61, 0x79, 0x00, 0x07, 0x0a, 0x3d, 0x06, 0x04, 0x00, 0x41, 0x2a, 0x0b,
    0x08, 0x00, 0x20, 0x00, 0x20, 0x01, 0x10, 0x00, 0x0b, 0x07, 0x00, 0x03, 0x40, 0x0c, 0x00, 0x0b,
    0x0b, 0x03, 0x00, 0x00, 0x0b, 0x06, 0x00, 0x20, 0x00, 0x40, 0x00, 0x0b, 0x1a, 0x00, 0x41, 0x00,
    0x41, 0x10, 0x36, 0x02, 0x00, 0x41, 0x04, 0x41, 0x0b, 0x36, 0x02, 0x00, 0x41, 0x01, 0x41, 0x00,
    0x41, 0x01, 0x41, 0x08, 0x10, 0x01, 0x0b, 0x0b, 0x11, 0x01, 0x00, 0x41, 0x10, 0x0b, 0x0b, 0x68,
    0x65, 0x6c, 0x6c, 0x6f, 0x0a, 0x77, 0x6f, 0x72, 0x6c, 0x64,};

struct Ctx : WasiSink {
    int base = 0;
    std::vector<std::string> lines;
    void write_line(int, std::string_view l) override { lines.emplace_back(l); }
};

std::int32_t host_add(void* env, std::int32_t a, std::int32_t b)
{
    return a + b + static_cast<Ctx*>(Runtime::context_of(env))->base;
}

NativeFunction g_test[] = {{"host_add", raw_native<&host_add>(), "(ii)i", nullptr}};

struct Fixture {
    std::unique_ptr<Runtime> rt;
    std::unique_ptr<Module> mod;
    std::unique_ptr<Instance> inst;
    Ctx ctx;
    Fixture()
    {
        std::string err;
        rt = Runtime::create(&err);
        REQUIRE_MESSAGE(rt, err);
        REQUIRE(rt->register_natives("test", g_test, 1));
        REQUIRE(register_wasi_subset(*rt));
        mod = rt->load(kModule, &err);
        REQUIRE_MESSAGE(mod, err);
        InstanceLimits lim;
        lim.max_memory_pages = 2;
        inst = mod->instantiate(lim, &err);
        REQUIRE_MESSAGE(inst, err);
        inst->set_context(&ctx);
    }
};

} // namespace

TEST_CASE("engine: calls, results, missing exports")
{
    Fixture f;
    auto r = f.inst->call("answer", {}, 1, kEventInstructions);
    REQUIRE(r.status == CallResult::Ok);
    CHECK(r.results.at(0).i32 == 42);
    CHECK(f.inst->has_export("answer"));
    CHECK_FALSE(f.inst->has_export("nope"));
    CHECK(f.inst->call("nope", {}, 0, 0).status == CallResult::NoExport);
}

TEST_CASE("engine: host functions see the instance's context")
{
    Fixture f;
    f.ctx.base = 100;
    auto r = f.inst->call("add_via_host", {Value::from_i32(2), Value::from_i32(3)}, 1, kEventInstructions);
    REQUIRE(r.status == CallResult::Ok);
    CHECK(r.results.at(0).i32 == 105);
}

TEST_CASE("engine: a trap and the instruction limit are reported, and the instance stays usable")
{
    Fixture f;
    auto t = f.inst->call("boom", {}, 0, kEventInstructions);
    CHECK(t.status == CallResult::Trap);
    CHECK(t.message.find("unreachable") != std::string::npos);
    auto l = f.inst->call("spin", {}, 0, 100000);
    CHECK(l.status == CallResult::LimitReached);
    CHECK(f.inst->call("answer", {}, 1, kEventInstructions).results.at(0).i32 == 42);
}

TEST_CASE("engine: the memory cap and bounds-checked views")
{
    Fixture f;
    CHECK(f.inst->memory_bytes() == 65536u);
    CHECK(f.inst->valid(0, 65536));
    CHECK_FALSE(f.inst->valid(65530, 16));
    CHECK_FALSE(f.inst->valid(0xFFFFFFF0u, 32)); // wraps
    CHECK(f.inst->native(70000, 1) == nullptr);
    REQUIRE(f.inst->native(16, 5));
    CHECK(std::string(reinterpret_cast<char*>(f.inst->native(16, 5)), 5) == "hello");
    auto g = f.inst->call("grow", {Value::from_i32(1)}, 1, kEventInstructions);
    REQUIRE_MESSAGE(g.status == CallResult::Ok, g.message);
    CHECK(g.results.at(0).i32 == 1);
    CHECK(f.inst->call("grow", {Value::from_i32(1)}, 1, kEventInstructions).results.at(0).i32 == -1); // capped at 2
}

TEST_CASE("engine: the WASI subset's fd_write gives lines to the sink")
{
    Fixture f;
    auto r = f.inst->call("say", {}, 1, kEventInstructions);
    REQUIRE(r.status == CallResult::Ok);
    CHECK(r.results.at(0).i32 == 0);
    REQUIRE(f.ctx.lines.size() == 2);
    CHECK(f.ctx.lines[0] == "hello");
    CHECK(f.ctx.lines[1] == "world");
}

TEST_CASE("engine: a bad module is refused with WAMR's reason")
{
    std::string err;
    auto rt = Runtime::create(&err);
    REQUIRE(rt);
    CHECK(rt->load({0, 0x61, 0x73, 0x6d, 2, 0, 0, 0}, &err) == nullptr);
    CHECK_FALSE(err.empty());
}

TEST_CASE("engine: a failed bounds check doesn't poison the next call")
{
    Fixture f;
    CHECK_FALSE(f.inst->valid(0xFFFFFFF0u, 32));
    CHECK(f.inst->call("answer", {}, 1, kEventInstructions).status == CallResult::Ok);
}

namespace {
std::int32_t host_throws(void*, std::int32_t) { throw std::runtime_error("boom"); }
NativeFunction g_throwing[] = {{"throws", raw_native<&host_throws>(), "(i)i", nullptr}};
} // namespace

TEST_CASE("engine: a host function that throws ends the call as a fault, not the process")
{
    // (wat2wasm of: (import "t2" "throws" (func $t (param i32) (result i32)))
    //               (func (export "go") (result i32) i32.const 1 call $t))
    const std::vector<std::uint8_t> mod = {0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00, 0x01, 0x0a, 0x02, 0x60, 0x01,
                                           0x7f, 0x01, 0x7f, 0x60, 0x00, 0x01, 0x7f, 0x02, 0x0d, 0x01, 0x02, 0x74, 0x32,
                                           0x06, 0x74, 0x68, 0x72, 0x6f, 0x77, 0x73, 0x00, 0x00, 0x03, 0x02, 0x01, 0x01,
                                           0x07, 0x06, 0x01, 0x02, 0x67, 0x6f, 0x00, 0x01, 0x0a, 0x08, 0x01, 0x06, 0x00,
                                           0x41, 0x01, 0x10, 0x00, 0x0b};
    std::string err;
    auto rt = Runtime::create(&err);
    REQUIRE(rt);
    REQUIRE(rt->register_natives("t2", g_throwing, 1));
    auto m = rt->load(mod, &err);
    REQUIRE_MESSAGE(m, err);
    auto inst = m->instantiate(InstanceLimits{}, &err);
    REQUIRE(inst);
    Ctx ctx; // not a mod's context: the generic message
    inst->set_context(&ctx);
    auto r = inst->call("go", {}, 1, kEventInstructions);
    CHECK(r.status == CallResult::Trap);
    CHECK_FALSE(r.message.empty());
}
