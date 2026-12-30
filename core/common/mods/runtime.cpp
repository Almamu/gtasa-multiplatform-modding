#include "common/mods/runtime.h"

#include <chrono>
#include <cstring>
#include <mutex>
#include <random>

#include "common/mods/wamr.h"

namespace gtasamf::mods {

namespace {

// WAMR's runtime is process-wide: started by the first Runtime, stopped with
// the last.
std::mutex g_init_mutex;
int g_init_count = 0;

class WamrInstance final : public Instance {
public:
  WamrInstance(wasm_module_inst_t inst, wasm_exec_env_t env)
      : inst_(inst), env_(env) {
    wasm_runtime_set_user_data(env_, this);
  }
  ~WamrInstance() override {
    if (env_)
      wasm_runtime_destroy_exec_env(env_);
    if (inst_)
      wasm_runtime_deinstantiate(inst_);
  }

  bool has_export(const char *name) const override {
    return wasm_runtime_lookup_function(inst_, name) != nullptr;
  }

  CallResult call(const char *name, const std::vector<Value> &args,
                  std::uint32_t num_results,
                  std::uint64_t instruction_limit) override {
    CallResult r;
    wasm_function_inst_t fn = wasm_runtime_lookup_function(inst_, name);
    if (!fn) {
      r.status = CallResult::NoExport;
      return r;
    }
    std::vector<wasm_val_t> in(args.size());
    for (std::size_t i = 0; i < args.size(); ++i) {
      switch (args[i].kind) {
      case Value::I32:
        in[i].kind = WASM_I32;
        in[i].of.i32 = args[i].i32;
        break;
      case Value::I64:
        in[i].kind = WASM_I64;
        in[i].of.i64 = args[i].i64;
        break;
      case Value::F32:
        in[i].kind = WASM_F32;
        in[i].of.f32 = args[i].f32;
        break;
      case Value::F64:
        in[i].kind = WASM_F64;
        in[i].of.f64 = args[i].f64;
        break;
      }
    }
    std::vector<wasm_val_t> out(num_results);
    int limit = instruction_limit == 0 || instruction_limit > 0x7FFFFFFF
                    ? -1
                    : static_cast<int>(instruction_limit);
    wasm_runtime_set_instruction_count_limit(env_, limit);
    bool ok = wasm_runtime_call_wasm_a(env_, fn, num_results, out.data(),
                                       static_cast<std::uint32_t>(in.size()),
                                       in.empty() ? nullptr : in.data());
    if (!ok) {
      const char *ex = wasm_runtime_get_exception(inst_);
      r.message = ex ? ex : "unknown failure";
      r.status = r.message.find("instruction limit") != std::string::npos
                     ? CallResult::LimitReached
                     : CallResult::Trap;
      wasm_runtime_clear_exception(inst_);
      return r;
    }
    r.status = CallResult::Ok;
    for (wasm_val_t &v : out) {
      Value x;
      switch (v.kind) {
      case WASM_I32:
        x.kind = Value::I32;
        x.i32 = v.of.i32;
        break;
      case WASM_I64:
        x.kind = Value::I64;
        x.i64 = v.of.i64;
        break;
      case WASM_F32:
        x.kind = Value::F32;
        x.f32 = v.of.f32;
        break;
      default:
        x.kind = Value::F64;
        x.f64 = v.of.f64;
        break;
      }
      r.results.push_back(x);
    }
    return r;
  }

  void terminate(std::string_view why) override {
    std::string msg(why);
    wasm_runtime_set_exception(inst_, msg.c_str());
  }

  // WAMR's check raises "out of bounds memory access" on the instance when it
  // fails. A host function answers a bad pointer with GTASAMF_E_ARG instead of
  // a trap, so the exception is cleared again, unless one was already pending
  // (terminate) before the check.
  bool check(std::uint32_t offset, std::uint32_t len) const {
    bool pending = wasm_runtime_get_exception(inst_) != nullptr;
    bool ok = wasm_runtime_validate_app_addr(inst_, offset, len);
    if (!ok && !pending)
      wasm_runtime_clear_exception(inst_);
    return ok;
  }

  bool valid(std::uint32_t offset, std::uint32_t len) const override {
    return check(offset, len);
  }

  std::uint8_t *native(std::uint32_t offset, std::uint32_t len) override {
    if (!check(offset, len))
      return nullptr;
    return static_cast<std::uint8_t *>(
        wasm_runtime_addr_app_to_native(inst_, offset));
  }

  std::uint32_t memory_bytes() const override {
    wasm_memory_inst_t mem = wasm_runtime_get_default_memory(inst_);
    if (!mem)
      return 0;
    return static_cast<std::uint32_t>(wasm_memory_get_cur_page_count(mem) *
                                      wasm_memory_get_bytes_per_page(mem));
  }

  void set_context(void *ctx) override { context_ = ctx; }
  void *context() const { return context_; }

private:
  wasm_module_inst_t inst_;
  wasm_exec_env_t env_;
  void *context_ = nullptr;
};

class WamrModule final : public Module {
public:
  WamrModule(wasm_module_t m, std::vector<std::uint8_t> bytes)
      : module_(m), bytes_(std::move(bytes)) {}
  ~WamrModule() override {
    if (module_)
      wasm_runtime_unload(module_);
  }

  std::unique_ptr<Instance> instantiate(const InstanceLimits &limits,
                                        std::string *error) override {
    char err[256] = {};
    InstantiationArgs args;
    std::memset(&args, 0, sizeof args);
    args.default_stack_size = limits.stack_size;
    args.host_managed_heap_size = 0;
    args.max_memory_pages = limits.max_memory_pages;
    wasm_module_inst_t inst =
        wasm_runtime_instantiate_ex(module_, &args, err, sizeof err);
    if (!inst) {
      if (error)
        *error = err;
      return nullptr;
    }
    wasm_exec_env_t env = wasm_runtime_create_exec_env(inst, limits.stack_size);
    if (!env) {
      wasm_runtime_deinstantiate(inst);
      if (error)
        *error = "can't create an execution environment";
      return nullptr;
    }
    return std::make_unique<WamrInstance>(inst, env);
  }

private:
  wasm_module_t module_;
  std::vector<std::uint8_t>
      bytes_; // WAMR may keep pointers into the loaded bytes
};

class WamrRuntime final : public Runtime {
public:
  ~WamrRuntime() override {
    std::lock_guard<std::mutex> lock(g_init_mutex);
    for (auto &r : registered_)
      wasm_runtime_unregister_natives(r.first.c_str(), r.second);
    if (--g_init_count == 0)
      wasm_runtime_destroy();
  }

  bool register_natives(const char *module_name, NativeFunction *fns,
                        std::size_t count) override {
    static_assert(sizeof(NativeFunction) == sizeof(NativeSymbol),
                  "NativeFunction mirrors WAMR's NativeSymbol");
    auto *syms = reinterpret_cast<NativeSymbol *>(fns);
    if (!wasm_runtime_register_natives_raw(module_name, syms,
                                           static_cast<std::uint32_t>(count)))
      return false;
    registered_.push_back({module_name, syms});
    return true;
  }

  std::unique_ptr<Module> load(std::vector<std::uint8_t> bytes,
                               std::string *error) override {
    char err[256] = {};
    wasm_module_t m = wasm_runtime_load(
        bytes.data(), static_cast<std::uint32_t>(bytes.size()), err,
        sizeof err);
    if (!m) {
      if (error)
        *error = err;
      return nullptr;
    }
    return std::make_unique<WamrModule>(m, std::move(bytes));
  }

  bool start(std::string *error) {
    std::lock_guard<std::mutex> lock(g_init_mutex);
    if (g_init_count == 0) {
      RuntimeInitArgs init;
      std::memset(&init, 0, sizeof init);
      init.mem_alloc_type = Alloc_With_System_Allocator;
      if (!wasm_runtime_full_init(&init)) {
        if (error)
          *error = "WAMR failed to start";
        return false;
      }
      wasm_runtime_set_log_level(
          WASM_LOG_LEVEL_ERROR); // WAMR's own warnings go to stdout otherwise
    }
    ++g_init_count;
    return true;
  }

private:
  std::vector<std::pair<std::string, NativeSymbol *>> registered_;
};

} // namespace

void *Runtime::context_of(void *exec_env) {
  auto *inst = static_cast<WamrInstance *>(
      wasm_runtime_get_user_data(static_cast<wasm_exec_env_t>(exec_env)));
  return inst ? inst->context() : nullptr;
}

Instance *Runtime::instance_of(void *exec_env) {
  return static_cast<WamrInstance *>(
      wasm_runtime_get_user_data(static_cast<wasm_exec_env_t>(exec_env)));
}

std::unique_ptr<Runtime> Runtime::create(std::string *error) {
  auto r = std::make_unique<WamrRuntime>();
  if (!r->start(error))
    return nullptr;
  return r;
}

// --- the WASI subset (research R14) ---

namespace {

constexpr std::int32_t kWasiSuccess = 0, kWasiBadf = 8, kWasiFault = 21,
                       kWasiInval = 28;

std::int32_t wasi_fd_write(wasm_exec_env_t env, std::int32_t fd,
                           std::uint32_t iovs, std::uint32_t iovs_len,
                           std::uint32_t nwritten) {
  Instance *inst = Runtime::instance_of(env);
  if (!inst)
    return kWasiFault;
  if (fd != 1 && fd != 2)
    return kWasiBadf;
  if (iovs_len > 1024)
    return kWasiInval;
  std::uint8_t *vec = inst->native(iovs, iovs_len * 8);
  std::uint8_t *out = inst->native(nwritten, 4);
  if ((!vec && iovs_len) || !out)
    return kWasiFault;
  std::string text;
  std::uint32_t total = 0;
  for (std::uint32_t i = 0; i < iovs_len; ++i) {
    std::uint32_t buf, len;
    std::memcpy(&buf, vec + i * 8, 4);
    std::memcpy(&len, vec + i * 8 + 4, 4);
    std::uint8_t *p = inst->native(buf, len);
    if (!p && len)
      return kWasiFault;
    if (len)
      text.append(reinterpret_cast<const char *>(p), len);
    total += len;
  }
  if (auto *sink = static_cast<WasiSink *>(Runtime::context_of(env))) {
    std::size_t at = 0;
    while (
        at <
        text.size()) { // one call per line; a partial last line is written too
      std::size_t nl = text.find('\n', at);
      std::size_t end = nl == std::string::npos ? text.size() : nl;
      sink->write_line(fd, std::string_view(text).substr(at, end - at));
      at = nl == std::string::npos ? text.size() : nl + 1;
    }
  }
  std::memcpy(out, &total, 4);
  return kWasiSuccess;
}

std::int32_t wasi_clock_time_get(wasm_exec_env_t env, std::int32_t clock,
                                 std::int64_t, std::uint32_t out) {
  Instance *inst = Runtime::instance_of(env);
  std::uint8_t *p = inst ? inst->native(out, 8) : nullptr;
  if (!p)
    return kWasiFault;
  using namespace std::chrono;
  std::uint64_t ns = clock == 0
                         ? static_cast<std::uint64_t>(
                               duration_cast<nanoseconds>(
                                   system_clock::now().time_since_epoch())
                                   .count())
                         : static_cast<std::uint64_t>(
                               duration_cast<nanoseconds>(
                                   steady_clock::now().time_since_epoch())
                                   .count());
  std::memcpy(p, &ns, 8);
  return kWasiSuccess;
}

std::int32_t wasi_random_get(wasm_exec_env_t env, std::uint32_t buf,
                             std::uint32_t len) {
  Instance *inst = Runtime::instance_of(env);
  std::uint8_t *p = inst ? inst->native(buf, len) : nullptr;
  if (!p && len)
    return kWasiFault;
  static thread_local std::mt19937_64 rng{std::random_device{}()};
  for (std::uint32_t i = 0; i < len; ++i)
    p[i] = static_cast<std::uint8_t>(rng());
  return kWasiSuccess;
}

void wasi_proc_exit(wasm_exec_env_t env, std::int32_t code) {
  if (Instance *inst = Runtime::instance_of(env))
    inst->terminate("proc_exit(" + std::to_string(code) + ")");
}

std::int32_t wasi_sizes_get(wasm_exec_env_t env, std::uint32_t count,
                            std::uint32_t size) {
  Instance *inst = Runtime::instance_of(env);
  std::uint8_t *c = inst ? inst->native(count, 4) : nullptr;
  std::uint8_t *s = inst ? inst->native(size, 4) : nullptr;
  if (!c || !s)
    return kWasiFault;
  std::memset(c, 0, 4);
  std::memset(s, 0, 4);
  return kWasiSuccess;
}

std::int32_t wasi_get_empty(wasm_exec_env_t, std::uint32_t, std::uint32_t) {
  return kWasiSuccess;
}
// What a libc may also import: fail cleanly rather than fail instantiation.
std::int32_t wasi_fd_close(wasm_exec_env_t, std::int32_t) { return kWasiBadf; }
std::int32_t wasi_fd_seek(wasm_exec_env_t, std::int32_t, std::int64_t,
                          std::int32_t, std::uint32_t) {
  return kWasiBadf;
}
std::int32_t wasi_fd_fdstat_get(wasm_exec_env_t, std::int32_t, std::uint32_t) {
  return kWasiBadf;
}
// Files: wasi-libc's start-up and stdio ask for these; there are none (no
// preopens, nothing to open).
constexpr std::int32_t kWasiNotCapable = 76;
std::int32_t wasi_fd_fdstat_set_flags(wasm_exec_env_t, std::int32_t,
                                      std::int32_t) {
  return kWasiBadf;
}
std::int32_t wasi_fd_prestat_get(wasm_exec_env_t, std::int32_t, std::uint32_t) {
  return kWasiBadf;
}
std::int32_t wasi_fd_prestat_dir_name(wasm_exec_env_t, std::int32_t,
                                      std::uint32_t, std::uint32_t) {
  return kWasiBadf;
}
std::int32_t wasi_fd_read(wasm_exec_env_t, std::int32_t, std::uint32_t,
                          std::uint32_t, std::uint32_t) {
  return kWasiBadf;
}
std::int32_t wasi_fd_renumber(wasm_exec_env_t, std::int32_t, std::int32_t) {
  return kWasiBadf;
}
std::int32_t wasi_path_open(wasm_exec_env_t, std::int32_t, std::int32_t,
                            std::uint32_t, std::uint32_t, std::int32_t,
                            std::int64_t, std::int64_t, std::int32_t,
                            std::uint32_t) {
  return kWasiNotCapable;
}

NativeFunction g_wasi[] = {
    {"fd_write", raw_native<&wasi_fd_write>(), "(iiii)i", nullptr},
    {"clock_time_get", raw_native<&wasi_clock_time_get>(), "(iIi)i", nullptr},
    {"random_get", raw_native<&wasi_random_get>(), "(ii)i", nullptr},
    {"proc_exit", raw_native<&wasi_proc_exit>(), "(i)", nullptr},
    {"args_sizes_get", raw_native<&wasi_sizes_get>(), "(ii)i", nullptr},
    {"args_get", raw_native<&wasi_get_empty>(), "(ii)i", nullptr},
    {"environ_sizes_get", raw_native<&wasi_sizes_get>(), "(ii)i", nullptr},
    {"environ_get", raw_native<&wasi_get_empty>(), "(ii)i", nullptr},
    {"fd_close", raw_native<&wasi_fd_close>(), "(i)i", nullptr},
    {"fd_seek", raw_native<&wasi_fd_seek>(), "(iIii)i", nullptr},
    {"fd_fdstat_get", raw_native<&wasi_fd_fdstat_get>(), "(ii)i", nullptr},
    {"fd_fdstat_set_flags", raw_native<&wasi_fd_fdstat_set_flags>(), "(ii)i",
     nullptr},
    {"fd_prestat_get", raw_native<&wasi_fd_prestat_get>(), "(ii)i", nullptr},
    {"fd_prestat_dir_name", raw_native<&wasi_fd_prestat_dir_name>(), "(iii)i",
     nullptr},
    {"fd_read", raw_native<&wasi_fd_read>(), "(iiii)i", nullptr},
    {"fd_renumber", raw_native<&wasi_fd_renumber>(), "(ii)i", nullptr},
    {"path_open", raw_native<&wasi_path_open>(), "(iiiiiIIii)i", nullptr},
};

} // namespace

bool register_wasi_subset(Runtime &rt) {
  return rt.register_natives("wasi_snapshot_preview1", g_wasi,
                             sizeof g_wasi / sizeof g_wasi[0]);
}

} // namespace gtasamf::mods

// --- native faults in host functions (T038) ---

namespace gtasamf::mods {
namespace {

int cpp_guard(void (*fn)(void *), void *arg, unsigned long *) {
  try {
    fn(arg);
    return 0;
  } catch (...) {
    return 1;
  }
}

NativeGuard g_guard = &cpp_guard;
NativeFaultHandler g_fault_handler = nullptr;

} // namespace

void set_native_guard(NativeGuard guard) {
  g_guard = guard ? guard : &cpp_guard;
}
void set_native_fault_handler(NativeFaultHandler h) { g_fault_handler = h; }

int guarded_native(void (*fn)(void *), void *arg, void *exec_env) {
  unsigned long code = 0;
  int r = g_guard(fn, arg, &code);
  if (r != 0) {
    if (g_fault_handler)
      g_fault_handler(exec_env, r, code);
    else if (Instance *inst = Runtime::instance_of(exec_env))
      inst->terminate("a host function faulted");
  }
  return r;
}

} // namespace gtasamf::mods
