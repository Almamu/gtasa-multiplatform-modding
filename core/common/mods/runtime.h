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

// One host function a module may import. `fn` is a raw native (WAMR's
// register_natives_raw form, `void(exec_env, uint64_t* args)`: one 64-bit slot
// per parameter, the result written to slot 0), so calls need no
// per-architecture assembly. Make one from a typed function with
// raw_native<&f>(), where f is `R f(E env, A... args)` (E a pointer type, A and
// R 32/64-bit ints or floats, R may be void). The signature is WAMR's, e.g.
// "(iii)i".
struct NativeFunction {
  const char *name;
  void *fn;
  const char *signature;
  void *attachment;
};

// Native faults inside host functions (task T038): every host function runs
// inside a guard (by default C++ exceptions only; on Windows the SEH guard of
// 005, set with set_native_guard). A fault goes to the handler, which ends the
// call as the calling mod's fault. Guard results: 0 ran, 1 threw (C++), 2
// faulted (SEH, *code = the exception code), as ui::UiGuard.
using NativeGuard = int (*)(void (*fn)(void *), void *arg, unsigned long *code);
using NativeFaultHandler = void (*)(void *exec_env, int kind,
                                    unsigned long code);
void set_native_guard(NativeGuard guard); // nullptr: the default (C++ only)
void set_native_fault_handler(
    NativeFaultHandler h); // nullptr: terminate with a generic message
int guarded_native(void (*fn)(void *), void *arg, void *exec_env);

namespace detail {
template <typename T> T from_slot(const std::uint64_t &slot) {
  T v;
  std::memcpy(
      &v, &slot,
      sizeof v); // little-endian hosts: the value sits at the slot's start
  return v;
}
template <auto F> struct RawThunk;
template <typename R, typename E, typename... A, R (*F)(E, A...)>
struct RawThunk<F> {
  template <std::size_t... I>
  static void call(void *env, std::uint64_t *args, std::index_sequence<I...>) {
    if constexpr (std::is_void_v<R>) {
      F(static_cast<E>(env), from_slot<A>(args[I])...);
    } else {
      R r = F(static_cast<E>(env), from_slot<A>(args[I])...);
      std::memcpy(&args[0], &r, sizeof r);
    }
  }
  struct Call {
    void *env;
    std::uint64_t *args;
  };
  static void run(void *p) {
    auto *c = static_cast<Call *>(p);
    call(c->env, c->args, std::index_sequence_for<A...>{});
  }
  static void entry(void *env, std::uint64_t *args) {
    Call c{env, args};
    if (guarded_native(&run, &c, env) != 0)
      std::memset(&args[0], 0, sizeof args[0]); // ends as a fault
  }
};
} // namespace detail

template <auto F> void *raw_native() {
  return reinterpret_cast<void *>(&detail::RawThunk<F>::entry);
}

struct Value {
  enum Kind : std::uint8_t { I32, I64, F32, F64 } kind = I32;
  union {
    std::int32_t i32;
    std::int64_t i64;
    float f32;
    double f64;
  };
  Value() : i64(0) {}
  static Value from_i32(std::int32_t v) {
    Value x;
    x.kind = I32;
    x.i32 = v;
    return x;
  }
  static Value from_f32(float v) {
    Value x;
    x.kind = F32;
    x.f32 = v;
    return x;
  }
};

struct CallResult {
  enum Status { Ok, NoExport, Trap, LimitReached, Error } status = Error;
  std::string
      message; // the engine's exception text for Trap/LimitReached/Error
  std::vector<Value> results;
};

struct InstanceLimits {
  std::uint32_t max_memory_pages = 256; // 16 MiB
  std::uint32_t stack_size = 64 * 1024;
};

class Instance {
public:
  virtual ~Instance() = default;
  virtual bool has_export(const char *name) const = 0;
  // Calls an export with at most `instruction_limit` instructions (0 = no
  // limit).
  virtual CallResult call(const char *name, const std::vector<Value> &args,
                          std::uint32_t num_results,
                          std::uint64_t instruction_limit) = 0;
  // Ends a running call as if it trapped (from a host function, or another
  // thread).
  virtual void terminate(std::string_view why) = 0;
  // The mod's memory: is [offset, offset+len) inside it, and where it lives in
  // the host.
  virtual bool valid(std::uint32_t offset, std::uint32_t len) const = 0;
  virtual std::uint8_t *native(std::uint32_t offset,
                               std::uint32_t len) = 0; // nullptr when invalid
  virtual std::uint32_t memory_bytes() const = 0;
  // Context for host functions: what Runtime::context_of() returns inside a
  // call.
  virtual void set_context(void *ctx) = 0;
};

class Module {
public:
  virtual ~Module() = default;
  virtual std::unique_ptr<Instance> instantiate(const InstanceLimits &limits,
                                                std::string *error) = 0;
};

class Runtime {
public:
  virtual ~Runtime() = default;
  // Registers the functions modules may import from `module_name`. The array
  // must stay alive as long as the runtime (it isn't copied by the engine).
  virtual bool register_natives(const char *module_name, NativeFunction *fns,
                                std::size_t count) = 0;
  virtual std::unique_ptr<Module> load(std::vector<std::uint8_t> bytes,
                                       std::string *error) = 0;

  // Inside a host function: the calling instance's context (set_context), and
  // the instance.
  static void *context_of(void *exec_env);
  static Instance *instance_of(void *exec_env);

  // WAMR's engine; nullptr (with `error`) if it can't start.
  static std::unique_ptr<Runtime> create(std::string *error);
};

using ModEngine = Runtime; // tasks.md's name for the engine interface

// Instruction limits (research R2): per event, for on_loaded/on_game_start, ×10
// for script mods.
inline constexpr std::uint64_t kEventInstructions = 5'000'000;
inline constexpr std::uint64_t kStartInstructions = 50'000'000;
inline constexpr std::uint64_t kScriptMultiplier = 10;
inline constexpr std::uint32_t kCompiledMemoryPages = 256; // 16 MiB
inline constexpr std::uint32_t kScriptMemoryPages = 512;   // 32 MiB
// WAMR's own stack for a call (operand and frame stack, not the module's
// linear-memory stack)
inline constexpr std::uint32_t kCompiledStackBytes = 64 * 1024;
inline constexpr std::uint32_t kScriptStackBytes = 1024 * 1024;

// The internal WASI subset of research R14, for gtasamf's own language-runtime
// modules only: fd_write (stdout/stderr go to `write_line`, one call per line),
// clock_time_get, random_get, proc_exit (terminates the call), empty args and
// environ. Compiled mods can't reach it: the checks reject any import outside
// "gtasamf".
struct WasiSink {
  virtual ~WasiSink() = default;
  virtual void write_line(int fd, std::string_view line) = 0;
};
// Registers "wasi_snapshot_preview1" with the engine. The calling instance's
// context (set_context) must then point at a WasiSink, or be null (output
// dropped).
bool register_wasi_subset(Runtime &rt);

} // namespace gtasamf::mods
