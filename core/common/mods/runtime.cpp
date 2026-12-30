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

class CWamrInstance final : public CInstance {
public:
  CWamrInstance(wasm_module_inst_t pInst, wasm_exec_env_t pEnv)
      : m_Inst(pInst), m_Env(pEnv) {
    wasm_runtime_set_user_data(m_Env, this);
  }
  ~CWamrInstance() override {
    if (m_Env)
      wasm_runtime_destroy_exec_env(m_Env);
    if (m_Inst)
      wasm_runtime_deinstantiate(m_Inst);
  }

  bool HasExport(const char *pName) const override {
    return wasm_runtime_lookup_function(m_Inst, pName) != nullptr;
  }

  CCallResult Call(const char *pName, const std::vector<CValue> &args,
                   uint32_t numResults, uint64_t instructionLimit) override {
    CCallResult r;
    wasm_function_inst_t pFn = wasm_runtime_lookup_function(m_Inst, pName);
    if (!pFn) {
      r.m_Status = CCallResult::CALL_NO_EXPORT;
      return r;
    }
    std::vector<wasm_val_t> in(args.size());
    for (size_t i = 0; i < args.size(); ++i) {
      switch (args[i].m_Kind) {
      case CValue::VALUE_I32:
        in[i].kind = WASM_I32;
        in[i].of.i32 = args[i].m_nI32;
        break;
      case CValue::VALUE_I64:
        in[i].kind = WASM_I64;
        in[i].of.i64 = args[i].m_nI64;
        break;
      case CValue::VALUE_F32:
        in[i].kind = WASM_F32;
        in[i].of.f32 = args[i].m_fF32;
        break;
      case CValue::VALUE_F64:
        in[i].kind = WASM_F64;
        in[i].of.f64 = args[i].m_fF64;
        break;
      }
    }
    std::vector<wasm_val_t> out(numResults);
    int limit = instructionLimit == 0 || instructionLimit > 0x7FFFFFFF
                    ? -1
                    : static_cast<int>(instructionLimit);
    wasm_runtime_set_instruction_count_limit(m_Env, limit);
    bool ok = wasm_runtime_call_wasm_a(m_Env, pFn, numResults, out.data(),
                                       static_cast<uint32_t>(in.size()),
                                       in.empty() ? nullptr : in.data());
    if (!ok) {
      const char *pEx = wasm_runtime_get_exception(m_Inst);
      r.m_Message = pEx ? pEx : "unknown failure";
      r.m_Status = r.m_Message.find("instruction limit") != std::string::npos
                       ? CCallResult::CALL_LIMIT_REACHED
                       : CCallResult::CALL_TRAP;
      wasm_runtime_clear_exception(m_Inst);
      return r;
    }
    r.m_Status = CCallResult::CALL_OK;
    for (wasm_val_t &v : out) {
      CValue x;
      switch (v.kind) {
      case WASM_I32:
        x.m_Kind = CValue::VALUE_I32;
        x.m_nI32 = v.of.i32;
        break;
      case WASM_I64:
        x.m_Kind = CValue::VALUE_I64;
        x.m_nI64 = v.of.i64;
        break;
      case WASM_F32:
        x.m_Kind = CValue::VALUE_F32;
        x.m_fF32 = v.of.f32;
        break;
      default:
        x.m_Kind = CValue::VALUE_F64;
        x.m_fF64 = v.of.f64;
        break;
      }
      r.m_Results.push_back(x);
    }
    return r;
  }

  void Terminate(std::string_view why) override {
    std::string msg(why);
    wasm_runtime_set_exception(m_Inst, msg.c_str());
  }

  // WAMR's check raises "out of bounds memory access" on the instance when it
  // fails. A host function answers a bad pointer with GTASAMF_E_ARG instead of
  // a trap, so the exception is cleared again, unless one was already pending
  // (terminate) before the check.
  bool Check(uint32_t offset, uint32_t len) const {
    bool pending = wasm_runtime_get_exception(m_Inst) != nullptr;
    bool ok = wasm_runtime_validate_app_addr(m_Inst, offset, len);
    if (!ok && !pending)
      wasm_runtime_clear_exception(m_Inst);
    return ok;
  }

  bool Valid(uint32_t offset, uint32_t len) const override {
    return Check(offset, len);
  }

  uint8_t *Native(uint32_t offset, uint32_t len) override {
    if (!Check(offset, len))
      return nullptr;
    return static_cast<uint8_t *>(
        wasm_runtime_addr_app_to_native(m_Inst, offset));
  }

  uint32_t MemoryBytes() const override {
    wasm_memory_inst_t pMem = wasm_runtime_get_default_memory(m_Inst);
    if (!pMem)
      return 0;
    return static_cast<uint32_t>(wasm_memory_get_cur_page_count(pMem) *
                                 wasm_memory_get_bytes_per_page(pMem));
  }

  void SetContext(void *pCtx) override { m_pContext = pCtx; }
  void *Context() const { return m_pContext; }

private:
  wasm_module_inst_t m_Inst;
  wasm_exec_env_t m_Env;
  void *m_pContext = nullptr;
};

class CWamrModule final : public CModule {
public:
  CWamrModule(wasm_module_t pM, std::vector<uint8_t> bytes)
      : m_Module(pM), m_Bytes(std::move(bytes)) {}
  ~CWamrModule() override {
    if (m_Module)
      wasm_runtime_unload(m_Module);
  }

  std::unique_ptr<CInstance> Instantiate(const CInstanceLimits &limits,
                                         std::string *pError) override {
    char err[256] = {};
    InstantiationArgs args;
    std::memset(&args, 0, sizeof args);
    args.default_stack_size = limits.m_nStackSize;
    args.host_managed_heap_size = 0;
    args.max_memory_pages = limits.m_nMaxMemoryPages;
    wasm_module_inst_t pInst =
        wasm_runtime_instantiate_ex(m_Module, &args, err, sizeof err);
    if (!pInst) {
      if (pError)
        *pError = err;
      return nullptr;
    }
    wasm_exec_env_t pEnv =
        wasm_runtime_create_exec_env(pInst, limits.m_nStackSize);
    if (!pEnv) {
      wasm_runtime_deinstantiate(pInst);
      if (pError)
        *pError = "can't create an execution environment";
      return nullptr;
    }
    return std::make_unique<CWamrInstance>(pInst, pEnv);
  }

private:
  wasm_module_t m_Module;
  std::vector<uint8_t> m_Bytes; // WAMR may keep pointers into the loaded bytes
};

class CWamrRuntime final : public CRuntime {
public:
  ~CWamrRuntime() override {
    std::lock_guard<std::mutex> lock(g_init_mutex);
    for (auto &r : m_Registered)
      wasm_runtime_unregister_natives(r.first.c_str(), r.second);
    if (--g_init_count == 0)
      wasm_runtime_destroy();
  }

  bool RegisterNatives(const char *pModuleName, CNativeFunction *pFns,
                       size_t count) override {
    static_assert(sizeof(CNativeFunction) == sizeof(NativeSymbol),
                  "NativeFunction mirrors WAMR's NativeSymbol");
    auto *pSyms = reinterpret_cast<NativeSymbol *>(pFns);
    if (!wasm_runtime_register_natives_raw(pModuleName, pSyms,
                                           static_cast<uint32_t>(count)))
      return false;
    m_Registered.push_back({pModuleName, pSyms});
    return true;
  }

  std::unique_ptr<CModule> Load(std::vector<uint8_t> bytes,
                                std::string *pError) override {
    char err[256] = {};
    wasm_module_t pM = wasm_runtime_load(
        bytes.data(), static_cast<uint32_t>(bytes.size()), err, sizeof err);
    if (!pM) {
      if (pError)
        *pError = err;
      return nullptr;
    }
    return std::make_unique<CWamrModule>(pM, std::move(bytes));
  }

  bool Start(std::string *pError) {
    std::lock_guard<std::mutex> lock(g_init_mutex);
    if (g_init_count == 0) {
      RuntimeInitArgs init;
      std::memset(&init, 0, sizeof init);
      init.mem_alloc_type = Alloc_With_System_Allocator;
      if (!wasm_runtime_full_init(&init)) {
        if (pError)
          *pError = "WAMR failed to start";
        return false;
      }
      wasm_runtime_set_log_level(
          WASM_LOG_LEVEL_ERROR); // WAMR's own warnings go to stdout otherwise
    }
    ++g_init_count;
    return true;
  }

private:
  std::vector<std::pair<std::string, NativeSymbol *>> m_Registered;
};

} // namespace

void *CRuntime::ContextOf(void *pExecEnv) {
  auto *pInst = static_cast<CWamrInstance *>(
      wasm_runtime_get_user_data(static_cast<wasm_exec_env_t>(pExecEnv)));
  return pInst ? pInst->Context() : nullptr;
}

CInstance *CRuntime::InstanceOf(void *pExecEnv) {
  return static_cast<CWamrInstance *>(
      wasm_runtime_get_user_data(static_cast<wasm_exec_env_t>(pExecEnv)));
}

std::unique_ptr<CRuntime> CRuntime::Create(std::string *pError) {
  auto r = std::make_unique<CWamrRuntime>();
  if (!r->Start(pError))
    return nullptr;
  return r;
}

// --- the WASI subset (research R14) ---

namespace {

constexpr int32_t WASI_SUCCESS = 0, WASI_BADF = 8, WASI_FAULT = 21,
                  WASI_INVAL = 28;

int32_t wasi_fd_write(wasm_exec_env_t pEnv, int32_t fd, uint32_t iovs,
                      uint32_t iovsLen, uint32_t nwritten) {
  CInstance *pInst = CRuntime::InstanceOf(pEnv);
  if (!pInst)
    return WASI_FAULT;
  if (fd != 1 && fd != 2)
    return WASI_BADF;
  if (iovsLen > 1024)
    return WASI_INVAL;
  uint8_t *pVec = pInst->Native(iovs, iovsLen * 8);
  uint8_t *pOut = pInst->Native(nwritten, 4);
  if ((!pVec && iovsLen) || !pOut)
    return WASI_FAULT;
  std::string text;
  uint32_t total = 0;
  for (uint32_t i = 0; i < iovsLen; ++i) {
    uint32_t buf, len;
    std::memcpy(&buf, pVec + i * 8, 4);
    std::memcpy(&len, pVec + i * 8 + 4, 4);
    uint8_t *p_ = pInst->Native(buf, len);
    if (!p_ && len)
      return WASI_FAULT;
    if (len)
      text.append(reinterpret_cast<const char *>(p_), len);
    total += len;
  }
  if (auto *pSink = static_cast<CWasiSink *>(CRuntime::ContextOf(pEnv))) {
    size_t at = 0;
    while (
        at <
        text.size()) { // one call per line; a partial last line is written too
      size_t nl = text.find('\n', at);
      size_t end = nl == std::string::npos ? text.size() : nl;
      pSink->WriteLine(fd, std::string_view(text).substr(at, end - at));
      at = nl == std::string::npos ? text.size() : nl + 1;
    }
  }
  std::memcpy(pOut, &total, 4);
  return WASI_SUCCESS;
}

int32_t wasi_clock_time_get(wasm_exec_env_t pEnv, int32_t clock, int64_t,
                            uint32_t out) {
  CInstance *pInst = CRuntime::InstanceOf(pEnv);
  uint8_t *p_ = pInst ? pInst->Native(out, 8) : nullptr;
  if (!p_)
    return WASI_FAULT;
  using namespace std::chrono;
  uint64_t ns =
      clock == 0
          ? static_cast<uint64_t>(duration_cast<nanoseconds>(
                                      system_clock::now().time_since_epoch())
                                      .count())
          : static_cast<uint64_t>(duration_cast<nanoseconds>(
                                      steady_clock::now().time_since_epoch())
                                      .count());
  std::memcpy(p_, &ns, 8);
  return WASI_SUCCESS;
}

int32_t wasi_random_get(wasm_exec_env_t pEnv, uint32_t buf, uint32_t len) {
  CInstance *pInst = CRuntime::InstanceOf(pEnv);
  uint8_t *p_ = pInst ? pInst->Native(buf, len) : nullptr;
  if (!p_ && len)
    return WASI_FAULT;
  static thread_local std::mt19937_64 rng{std::random_device{}()};
  for (uint32_t i = 0; i < len; ++i)
    p_[i] = static_cast<uint8_t>(rng());
  return WASI_SUCCESS;
}

void wasi_proc_exit(wasm_exec_env_t pEnv, int32_t code) {
  if (CInstance *pInst = CRuntime::InstanceOf(pEnv))
    pInst->Terminate("proc_exit(" + std::to_string(code) + ")");
}

int32_t wasi_sizes_get(wasm_exec_env_t pEnv, uint32_t count, uint32_t size) {
  CInstance *pInst = CRuntime::InstanceOf(pEnv);
  uint8_t *pC = pInst ? pInst->Native(count, 4) : nullptr;
  uint8_t *pS = pInst ? pInst->Native(size, 4) : nullptr;
  if (!pC || !pS)
    return WASI_FAULT;
  std::memset(pC, 0, 4);
  std::memset(pS, 0, 4);
  return WASI_SUCCESS;
}

int32_t wasi_get_empty(wasm_exec_env_t, uint32_t, uint32_t) {
  return WASI_SUCCESS;
}
// What a libc may also import: fail cleanly rather than fail instantiation.
int32_t wasi_fd_close(wasm_exec_env_t, int32_t) { return WASI_BADF; }
int32_t wasi_fd_seek(wasm_exec_env_t, int32_t, int64_t, int32_t, uint32_t) {
  return WASI_BADF;
}
int32_t wasi_fd_fdstat_get(wasm_exec_env_t, int32_t, uint32_t) {
  return WASI_BADF;
}
// Files: wasi-libc's start-up and stdio ask for these; there are none (no
// preopens, nothing to open).
constexpr int32_t WASI_NOT_CAPABLE = 76;
int32_t wasi_fd_fdstat_set_flags(wasm_exec_env_t, int32_t, int32_t) {
  return WASI_BADF;
}
int32_t wasi_fd_prestat_get(wasm_exec_env_t, int32_t, uint32_t) {
  return WASI_BADF;
}
int32_t wasi_fd_prestat_dir_name(wasm_exec_env_t, int32_t, uint32_t, uint32_t) {
  return WASI_BADF;
}
int32_t wasi_fd_read(wasm_exec_env_t, int32_t, uint32_t, uint32_t, uint32_t) {
  return WASI_BADF;
}
int32_t wasi_fd_renumber(wasm_exec_env_t, int32_t, int32_t) {
  return WASI_BADF;
}
int32_t wasi_path_open(wasm_exec_env_t, int32_t, int32_t, uint32_t, uint32_t,
                       int32_t, int64_t, int64_t, int32_t, uint32_t) {
  return WASI_NOT_CAPABLE;
}

CNativeFunction g_wasi[] = {
    {"fd_write", RawNative<&wasi_fd_write>(), "(iiii)i", nullptr},
    {"clock_time_get", RawNative<&wasi_clock_time_get>(), "(iIi)i", nullptr},
    {"random_get", RawNative<&wasi_random_get>(), "(ii)i", nullptr},
    {"proc_exit", RawNative<&wasi_proc_exit>(), "(i)", nullptr},
    {"args_sizes_get", RawNative<&wasi_sizes_get>(), "(ii)i", nullptr},
    {"args_get", RawNative<&wasi_get_empty>(), "(ii)i", nullptr},
    {"environ_sizes_get", RawNative<&wasi_sizes_get>(), "(ii)i", nullptr},
    {"environ_get", RawNative<&wasi_get_empty>(), "(ii)i", nullptr},
    {"fd_close", RawNative<&wasi_fd_close>(), "(i)i", nullptr},
    {"fd_seek", RawNative<&wasi_fd_seek>(), "(iIii)i", nullptr},
    {"fd_fdstat_get", RawNative<&wasi_fd_fdstat_get>(), "(ii)i", nullptr},
    {"fd_fdstat_set_flags", RawNative<&wasi_fd_fdstat_set_flags>(), "(ii)i",
     nullptr},
    {"fd_prestat_get", RawNative<&wasi_fd_prestat_get>(), "(ii)i", nullptr},
    {"fd_prestat_dir_name", RawNative<&wasi_fd_prestat_dir_name>(), "(iii)i",
     nullptr},
    {"fd_read", RawNative<&wasi_fd_read>(), "(iiii)i", nullptr},
    {"fd_renumber", RawNative<&wasi_fd_renumber>(), "(ii)i", nullptr},
    {"path_open", RawNative<&wasi_path_open>(), "(iiiiiIIii)i", nullptr},
};

} // namespace

bool RegisterWasiSubset(CRuntime &rt) {
  return rt.RegisterNatives("wasi_snapshot_preview1", g_wasi,
                            sizeof g_wasi / sizeof g_wasi[0]);
}

} // namespace gtasamf::mods

// --- native faults in host functions (T038) ---

namespace gtasamf::mods {
namespace {

int CppGuard(void (*pFn)(void *), void *pArg, unsigned long *) {
  try {
    pFn(pArg);
    return 0;
  } catch (...) {
    return 1;
  }
}

NativeGuard g_guard = &CppGuard;
NativeFaultHandler g_fault_handler = nullptr;

} // namespace

void SetNativeGuard(NativeGuard pGuard) {
  g_guard = pGuard ? pGuard : &CppGuard;
}
void SetNativeFaultHandler(NativeFaultHandler pH) { g_fault_handler = pH; }

int GuardedNative(void (*pFn)(void *), void *pArg, void *pExecEnv) {
  unsigned long code = 0;
  int r = g_guard(pFn, pArg, &code);
  if (r != 0) {
    if (g_fault_handler)
      g_fault_handler(pExecEnv, r, code);
    else if (CInstance *pInst = CRuntime::InstanceOf(pExecEnv))
      pInst->Terminate("a host function faulted");
  }
  return r;
}

} // namespace gtasamf::mods
