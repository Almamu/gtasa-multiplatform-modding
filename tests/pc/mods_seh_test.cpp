// 006 T039: a host function that faults natively (an access violation) while serving a mod is
// contained by the SEH guard (005's ui_guard_win32) and reported as that call's fault; the process
// and the engine go on. Windows only: the real SEH, no game needed.
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <string>
#include <vector>

#include "common/mods/runtime.h"
#include "ui_guard_win32.h"

using namespace gtasamf::mods;

namespace {

int g_kind = 0;
unsigned long g_code = 0;

void on_fault(void* env, int kind, unsigned long code)
{
    g_kind = kind;
    g_code = code;
    if (Instance* inst = Runtime::instance_of(env)) inst->terminate("native fault");
}

std::int32_t host_crashes(void*, std::int32_t)
{
    volatile int* volatile p = nullptr;
    return *p; // an access violation inside a host function
}

std::int32_t host_ok(void*, std::int32_t v) { return v + 1; }

NativeFunction g_natives[] = {{"throws", raw_native<&host_crashes>(), "(i)i", nullptr},
                              {"ok", raw_native<&host_ok>(), "(i)i", nullptr}};

// (module (import "t2" "throws" (func (param i32) (result i32)))
//         (import "t2" "ok" (func (param i32) (result i32)))
//         (func (export "crash") (result i32) i32.const 1 call 0)
//         (func (export "fine") (result i32) i32.const 41 call 1))
const std::vector<std::uint8_t> kModule = {
    0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00, 0x01, 0x0a, 0x02, 0x60, 0x01, 0x7f, 0x01, 0x7f, 0x60, 0x00,
    0x01, 0x7f, 0x02, 0x15, 0x02, 0x02, 0x74, 0x32, 0x06, 0x74, 0x68, 0x72, 0x6f, 0x77, 0x73, 0x00, 0x00, 0x02,
    0x74, 0x32, 0x02, 0x6f, 0x6b, 0x00, 0x00, 0x03, 0x03, 0x02, 0x01, 0x01, 0x07, 0x10, 0x02, 0x05, 0x63, 0x72,
    0x61, 0x73, 0x68, 0x00, 0x02, 0x04, 0x66, 0x69, 0x6e, 0x65, 0x00, 0x03, 0x0a, 0x0f, 0x02, 0x06, 0x00, 0x41,
    0x01, 0x10, 0x00, 0x0b, 0x06, 0x00, 0x41, 0x29, 0x10, 0x01, 0x0b};

} // namespace

TEST_CASE("an access violation in a host function is that call's fault, and the engine goes on")
{
    set_native_guard(&gtasamf::pc::seh_guard);
    set_native_fault_handler(&on_fault);
    std::string err;
    auto rt = Runtime::create(&err);
    REQUIRE(rt);
    REQUIRE(rt->register_natives("t2", g_natives, 2));
    auto m = rt->load(kModule, &err);
    REQUIRE_MESSAGE(m, err);
    auto inst = m->instantiate(InstanceLimits{}, &err);
    REQUIRE_MESSAGE(inst, err);

    auto r = inst->call("crash", {}, 1, 1000000);
    CHECK(r.status == CallResult::Trap);
    CHECK(r.message.find("native fault") != std::string::npos);
    CHECK(g_kind == 2);
    CHECK(g_code == 0xC0000005ul); // EXCEPTION_ACCESS_VIOLATION

    auto ok = inst->call("fine", {}, 1, 1000000); // the same instance still works
    REQUIRE(ok.status == CallResult::Ok);
    CHECK(ok.results.at(0).i32 == 42);
    set_native_guard(nullptr);
    set_native_fault_handler(nullptr);
}
