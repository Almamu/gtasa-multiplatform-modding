// The WebAssembly engine behind an interface (spec 006, research R1/R2): load a
// module, instantiate it with a memory cap, call its exports under an
// instruction limit, read and write its memory with bounds checks, terminate
// it. Implemented over WAMR (runtime.cpp); a JIT engine could be added later
// behind the same interface without changing mods. No WAMR types leak out of
// this header.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace gtasamf::mods {

// One host function a module may import. `m_pFn` is a raw native (WAMR's
// register_natives_raw form, `void(exec_env, uint64_t* args)`: one 64-bit slot
// per parameter, the result written to slot 0), so calls need no
// per-architecture assembly. Make one from a typed function with
// RawNative<&f>(), where f is `R f(E env, A... args)` (E a pointer type, A and
// R 32/64-bit ints or floats, R may be void). The signature is WAMR's, e.g.
// "(iii)i".
struct CNativeFunction {
  const char *m_pName;
  void *m_pFn;
  const char *m_pSignature;
  void *m_pAttachment;
};

// Native faults inside host functions (task T038): every host function runs
// inside a guard (by default C++ exceptions only; on Windows the SEH guard of
// 005, set with set_native_guard). A fault goes to the handler, which ends the
// call as the calling mod's fault. Guard results: 0 ran, 1 threw (C++), 2
// faulted (SEH, *code = the exception code), as ui::UiGuard.
using NativeGuard = int (*)(void (*pFn)(void *), void *pArg,
                            unsigned long *pCode);
using NativeFaultHandler = void (*)(void *pExecEnv, int kind,
                                    unsigned long code);
void SetNativeGuard(NativeGuard pGuard); // nullptr: the default (C++ only)
void SetNativeFaultHandler(
    NativeFaultHandler pH); // nullptr: terminate with a generic message
int GuardedNative(void (*pFn)(void *), void *pArg, void *pExecEnv);

namespace detail {
template <typename T> T FromSlot(const uint64_t &slot) {
  T v;
  std::memcpy(
      &v, &slot,
      sizeof v); // little-endian hosts: the value sits at the slot's start
  return v;
}
template <auto F> struct RawThunk;
template <typename R, typename E, typename... A, R (*F)(E, A...)>
struct RawThunk<F> {
  template <size_t... I>
  static void Call(void *pEnv, uint64_t *pArgs, std::index_sequence<I...>) {
    if constexpr (std::is_void_v<R>) {
      F(static_cast<E>(pEnv), FromSlot<A>(pArgs[I])...);
    } else {
      R r = F(static_cast<E>(pEnv), FromSlot<A>(pArgs[I])...);
      std::memcpy(&pArgs[0], &r, sizeof r);
    }
  }
  struct CCall {
    void *m_pEnv;
    uint64_t *m_pArgs;
  };
  static void Run(void *p_) {
    auto *pC = static_cast<CCall *>(p_);
    Call(pC->m_pEnv, pC->m_pArgs, std::index_sequence_for<A...>{});
  }
  static void Entry(void *pEnv, uint64_t *pArgs) {
    CCall c{pEnv, pArgs};
    if (GuardedNative(&Run, &c, pEnv) != 0)
      std::memset(&pArgs[0], 0, sizeof pArgs[0]); // ends as a fault
  }
};
} // namespace detail

template <auto F> void *RawNative() {
  return reinterpret_cast<void *>(&detail::RawThunk<F>::Entry);
}

struct CValue {
  enum eKind : uint8_t {
    VALUE_I32,
    VALUE_I64,
    VALUE_F32,
    VALUE_F64
  } m_Kind = VALUE_I32;
  union {
    int32_t m_nI32;
    int64_t m_nI64;
    float m_fF32;
    double m_fF64;
  };
  CValue() : m_nI64(0) {}
  static CValue FromI32(int32_t v) {
    CValue x;
    x.m_Kind = VALUE_I32;
    x.m_nI32 = v;
    return x;
  }
  static CValue FromF32(float v) {
    CValue x;
    x.m_Kind = VALUE_F32;
    x.m_fF32 = v;
    return x;
  }
};

struct CCallResult {
  enum eStatus {
    CALL_OK,
    CALL_NO_EXPORT,
    CALL_TRAP,
    CALL_LIMIT_REACHED,
    CALL_ERROR
  } m_Status = CALL_ERROR;
  std::string
      m_Message; // the engine's exception text for Trap/LimitReached/Error
  std::vector<CValue> m_Results;
};

struct CInstanceLimits {
  uint32_t m_nMaxMemoryPages = 256; // 16 MiB
  uint32_t m_nStackSize = 64 * 1024;
};

class CInstance {
public:
  virtual ~CInstance() = default;
  virtual bool HasExport(const char *pName) const = 0;
  // Calls an export with at most `instruction_limit` instructions (0 = no
  // limit).
  virtual CCallResult Call(const char *pName, const std::vector<CValue> &args,
                           uint32_t numResults, uint64_t instructionLimit) = 0;
  // Ends a running call as if it trapped (from a host function, or another
  // thread).
  virtual void Terminate(std::string_view why) = 0;
  // The mod's memory: is [offset, offset+len) inside it, and where it lives in
  // the host.
  virtual bool Valid(uint32_t offset, uint32_t len) const = 0;
  virtual uint8_t *Native(uint32_t offset,
                          uint32_t len) = 0; // nullptr when invalid
  virtual uint32_t MemoryBytes() const = 0;
  // Context for host functions: what Runtime::context_of() returns inside a
  // call.
  virtual void SetContext(void *pCtx) = 0;
};

class CModule {
public:
  virtual ~CModule() = default;
  virtual std::unique_ptr<CInstance> Instantiate(const CInstanceLimits &limits,
                                                 std::string *pError) = 0;
};

class CRuntime {
public:
  virtual ~CRuntime() = default;
  // Registers the functions modules may import from `module_name`. The array
  // must stay alive as long as the runtime (it isn't copied by the engine).
  virtual bool RegisterNatives(const char *pModuleName, CNativeFunction *pFns,
                               size_t count) = 0;
  virtual std::unique_ptr<CModule> Load(std::vector<uint8_t> bytes,
                                        std::string *pError) = 0;

  // Inside a host function: the calling instance's context (set_context), and
  // the instance.
  static void *ContextOf(void *pExecEnv);
  static CInstance *InstanceOf(void *pExecEnv);

  // WAMR's engine; nullptr (with `error`) if it can't start.
  static std::unique_ptr<CRuntime> Create(std::string *pError);
};

using ModEngine = CRuntime; // tasks.md's name for the engine interface

// Instruction limits (research R2): per event, for on_loaded/on_game_start, ×10
// for script mods.
inline constexpr uint64_t EVENT_INSTRUCTIONS = 5'000'000;
inline constexpr uint64_t START_INSTRUCTIONS = 50'000'000;
inline constexpr uint64_t SCRIPT_MULTIPLIER = 10;
inline constexpr uint32_t COMPILED_MEMORY_PAGES = 256; // 16 MiB
inline constexpr uint32_t SCRIPT_MEMORY_PAGES = 512;   // 32 MiB
// WAMR's own stack for a call (operand and frame stack, not the module's
// linear-memory stack)
inline constexpr uint32_t COMPILED_STACK_BYTES = 64 * 1024;
inline constexpr uint32_t SCRIPT_STACK_BYTES = 1024 * 1024;

// The internal WASI subset of research R14, for gtasamf's own language-runtime
// modules only: fd_write (stdout/stderr go to `write_line`, one call per line),
// clock_time_get, random_get, proc_exit (terminates the call), empty args and
// environ. Compiled mods can't reach it: the checks reject any import outside
// "gtasamf".
struct CWasiSink {
  virtual ~CWasiSink() = default;
  virtual void WriteLine(int fd, std::string_view line) = 0;
};
// Registers "wasi_snapshot_preview1" with the engine. The calling instance's
// context (set_context) must then point at a WasiSink, or be null (output
// dropped).
bool RegisterWasiSubset(CRuntime &rt);

} // namespace gtasamf::mods
