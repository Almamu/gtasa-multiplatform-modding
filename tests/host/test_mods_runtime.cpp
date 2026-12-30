// 006 T016: the engine wrapper (core/common/mods/runtime): load, instantiate
// with a memory cap, calls, traps, the instruction limit, host functions with
// context, bounds checks, the WASI subset.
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
//     (import "wasi_snapshot_preview1" "fd_write" (func $fd_write (param i32
//     i32 i32 i32) (result i32))) (memory (export "memory") 1 4) (data
//     (i32.const 16) "hello\nworld") (func (export "answer") (result i32)
//     i32.const 42) (func (export "add_via_host") (param i32 i32) (result i32)
//     local.get 0 local.get 1 call $host_add) (func (export "spin") (loop $l br
//     $l)) (func (export "boom") unreachable) (func (export "grow") (param i32)
//     (result i32) local.get 0 memory.grow) (func (export "say") (result i32)
//       (i32.store (i32.const 0) (i32.const 16))
//       (i32.store (i32.const 4) (i32.const 11))
//       (call $fd_write (i32.const 1) (i32.const 0) (i32.const 1) (i32.const
//       8))))
const std::vector<uint8_t> MODULE = {
    0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00, 0x01, 0x1b, 0x05, 0x60,
    0x02, 0x7f, 0x7f, 0x01, 0x7f, 0x60, 0x04, 0x7f, 0x7f, 0x7f, 0x7f, 0x01,
    0x7f, 0x60, 0x00, 0x01, 0x7f, 0x60, 0x00, 0x00, 0x60, 0x01, 0x7f, 0x01,
    0x7f, 0x02, 0x33, 0x02, 0x04, 0x74, 0x65, 0x73, 0x74, 0x08, 0x68, 0x6f,
    0x73, 0x74, 0x5f, 0x61, 0x64, 0x64, 0x00, 0x00, 0x16, 0x77, 0x61, 0x73,
    0x69, 0x5f, 0x73, 0x6e, 0x61, 0x70, 0x73, 0x68, 0x6f, 0x74, 0x5f, 0x70,
    0x72, 0x65, 0x76, 0x69, 0x65, 0x77, 0x31, 0x08, 0x66, 0x64, 0x5f, 0x77,
    0x72, 0x69, 0x74, 0x65, 0x00, 0x01, 0x03, 0x07, 0x06, 0x02, 0x00, 0x03,
    0x03, 0x04, 0x02, 0x05, 0x04, 0x01, 0x01, 0x01, 0x04, 0x07, 0x3d, 0x07,
    0x06, 0x6d, 0x65, 0x6d, 0x6f, 0x72, 0x79, 0x02, 0x00, 0x06, 0x61, 0x6e,
    0x73, 0x77, 0x65, 0x72, 0x00, 0x02, 0x0c, 0x61, 0x64, 0x64, 0x5f, 0x76,
    0x69, 0x61, 0x5f, 0x68, 0x6f, 0x73, 0x74, 0x00, 0x03, 0x04, 0x73, 0x70,
    0x69, 0x6e, 0x00, 0x04, 0x04, 0x62, 0x6f, 0x6f, 0x6d, 0x00, 0x05, 0x04,
    0x67, 0x72, 0x6f, 0x77, 0x00, 0x06, 0x03, 0x73, 0x61, 0x79, 0x00, 0x07,
    0x0a, 0x3d, 0x06, 0x04, 0x00, 0x41, 0x2a, 0x0b, 0x08, 0x00, 0x20, 0x00,
    0x20, 0x01, 0x10, 0x00, 0x0b, 0x07, 0x00, 0x03, 0x40, 0x0c, 0x00, 0x0b,
    0x0b, 0x03, 0x00, 0x00, 0x0b, 0x06, 0x00, 0x20, 0x00, 0x40, 0x00, 0x0b,
    0x1a, 0x00, 0x41, 0x00, 0x41, 0x10, 0x36, 0x02, 0x00, 0x41, 0x04, 0x41,
    0x0b, 0x36, 0x02, 0x00, 0x41, 0x01, 0x41, 0x00, 0x41, 0x01, 0x41, 0x08,
    0x10, 0x01, 0x0b, 0x0b, 0x11, 0x01, 0x00, 0x41, 0x10, 0x0b, 0x0b, 0x68,
    0x65, 0x6c, 0x6c, 0x6f, 0x0a, 0x77, 0x6f, 0x72, 0x6c, 0x64,
};

struct CCtx : CWasiSink {
  int m_nBase = 0;
  std::vector<std::string> m_Lines;
  void WriteLine(int, std::string_view l) override { m_Lines.emplace_back(l); }
};

int32_t host_add(void *pEnv, int32_t a, int32_t b) {
  return a + b + static_cast<CCtx *>(CRuntime::ContextOf(pEnv))->m_nBase;
}

CNativeFunction g_test[] = {
    {"host_add", RawNative<&host_add>(), "(ii)i", nullptr}};

struct CFixture {
  std::unique_ptr<CRuntime> m_Rt;
  std::unique_ptr<CModule> m_Mod;
  std::unique_ptr<CInstance> m_Inst;
  CCtx m_Ctx;
  CFixture() {
    std::string err;
    m_Rt = CRuntime::Create(&err);
    REQUIRE_MESSAGE(m_Rt, err);
    REQUIRE(m_Rt->RegisterNatives("test", g_test, 1));
    REQUIRE(RegisterWasiSubset(*m_Rt));
    m_Mod = m_Rt->Load(MODULE, &err);
    REQUIRE_MESSAGE(m_Mod, err);
    CInstanceLimits lim;
    lim.m_nMaxMemoryPages = 2;
    m_Inst = m_Mod->Instantiate(lim, &err);
    REQUIRE_MESSAGE(m_Inst, err);
    m_Inst->SetContext(&m_Ctx);
  }
};

} // namespace

TEST_CASE("engine: calls, results, missing exports") {
  CFixture f;
  auto r = f.m_Inst->Call("answer", {}, 1, EVENT_INSTRUCTIONS);
  REQUIRE(r.m_Status == CCallResult::CALL_OK);
  CHECK(r.m_Results.at(0).m_nI32 == 42);
  CHECK(f.m_Inst->HasExport("answer"));
  CHECK_FALSE(f.m_Inst->HasExport("nope"));
  CHECK(f.m_Inst->Call("nope", {}, 0, 0).m_Status ==
        CCallResult::CALL_NO_EXPORT);
}

TEST_CASE("engine: host functions see the instance's context") {
  CFixture f;
  f.m_Ctx.m_nBase = 100;
  auto r =
      f.m_Inst->Call("add_via_host", {CValue::FromI32(2), CValue::FromI32(3)},
                     1, EVENT_INSTRUCTIONS);
  REQUIRE(r.m_Status == CCallResult::CALL_OK);
  CHECK(r.m_Results.at(0).m_nI32 == 105);
}

TEST_CASE("engine: a trap and the instruction limit are reported, and the "
          "instance stays usable") {
  CFixture f;
  auto t = f.m_Inst->Call("boom", {}, 0, EVENT_INSTRUCTIONS);
  CHECK(t.m_Status == CCallResult::CALL_TRAP);
  CHECK(t.m_Message.find("unreachable") != std::string::npos);
  auto l = f.m_Inst->Call("spin", {}, 0, 100000);
  CHECK(l.m_Status == CCallResult::CALL_LIMIT_REACHED);
  CHECK(f.m_Inst->Call("answer", {}, 1, EVENT_INSTRUCTIONS)
            .m_Results.at(0)
            .m_nI32 == 42);
}

TEST_CASE("engine: the memory cap and bounds-checked views") {
  CFixture f;
  CHECK(f.m_Inst->MemoryBytes() == 65536u);
  CHECK(f.m_Inst->Valid(0, 65536));
  CHECK_FALSE(f.m_Inst->Valid(65530, 16));
  CHECK_FALSE(f.m_Inst->Valid(0xFFFFFFF0u, 32)); // wraps
  CHECK(f.m_Inst->Native(70000, 1) == nullptr);
  REQUIRE(f.m_Inst->Native(16, 5));
  CHECK(std::string(reinterpret_cast<char *>(f.m_Inst->Native(16, 5)), 5) ==
        "hello");
  auto g = f.m_Inst->Call("grow", {CValue::FromI32(1)}, 1, EVENT_INSTRUCTIONS);
  REQUIRE_MESSAGE(g.m_Status == CCallResult::CALL_OK, g.m_Message);
  CHECK(g.m_Results.at(0).m_nI32 == 1);
  CHECK(f.m_Inst->Call("grow", {CValue::FromI32(1)}, 1, EVENT_INSTRUCTIONS)
            .m_Results.at(0)
            .m_nI32 == -1); // capped at 2
}

TEST_CASE("engine: the WASI subset's fd_write gives lines to the sink") {
  CFixture f;
  auto r = f.m_Inst->Call("say", {}, 1, EVENT_INSTRUCTIONS);
  REQUIRE(r.m_Status == CCallResult::CALL_OK);
  CHECK(r.m_Results.at(0).m_nI32 == 0);
  REQUIRE(f.m_Ctx.m_Lines.size() == 2);
  CHECK(f.m_Ctx.m_Lines[0] == "hello");
  CHECK(f.m_Ctx.m_Lines[1] == "world");
}

TEST_CASE("engine: a bad module is refused with WAMR's reason") {
  std::string err;
  auto rt = CRuntime::Create(&err);
  REQUIRE(rt);
  CHECK(rt->Load({0, 0x61, 0x73, 0x6d, 2, 0, 0, 0}, &err) == nullptr);
  CHECK_FALSE(err.empty());
}

TEST_CASE("engine: a failed bounds check doesn't poison the next call") {
  CFixture f;
  CHECK_FALSE(f.m_Inst->Valid(0xFFFFFFF0u, 32));
  CHECK(f.m_Inst->Call("answer", {}, 1, EVENT_INSTRUCTIONS).m_Status ==
        CCallResult::CALL_OK);
}

namespace {
int32_t HostThrows(void *, int32_t) { throw std::runtime_error("boom"); }
CNativeFunction g_throwing[] = {
    {"throws", RawNative<&HostThrows>(), "(i)i", nullptr}};
} // namespace

TEST_CASE("engine: a host function that throws ends the call as a fault, not "
          "the process") {
  // (wat2wasm of: (import "t2" "throws" (func $t (param i32) (result i32)))
  //               (func (export "go") (result i32) i32.const 1 call $t))
  const std::vector<uint8_t> mod = {
      0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00, 0x01, 0x0a, 0x02, 0x60,
      0x01, 0x7f, 0x01, 0x7f, 0x60, 0x00, 0x01, 0x7f, 0x02, 0x0d, 0x01, 0x02,
      0x74, 0x32, 0x06, 0x74, 0x68, 0x72, 0x6f, 0x77, 0x73, 0x00, 0x00, 0x03,
      0x02, 0x01, 0x01, 0x07, 0x06, 0x01, 0x02, 0x67, 0x6f, 0x00, 0x01, 0x0a,
      0x08, 0x01, 0x06, 0x00, 0x41, 0x01, 0x10, 0x00, 0x0b};
  std::string err;
  auto rt = CRuntime::Create(&err);
  REQUIRE(rt);
  REQUIRE(rt->RegisterNatives("t2", g_throwing, 1));
  auto m = rt->Load(mod, &err);
  REQUIRE_MESSAGE(m, err);
  auto inst = m->Instantiate(CInstanceLimits{}, &err);
  REQUIRE(inst);
  CCtx ctx; // not a mod's context: the generic message
  inst->SetContext(&ctx);
  auto r = inst->Call("go", {}, 1, EVENT_INSTRUCTIONS);
  CHECK(r.m_Status == CCallResult::CALL_TRAP);
  CHECK_FALSE(r.m_Message.empty());
}
