// The host interface's functions (spec 006, contracts/host-interface-v1.md),
// registered with the engine as module "gtasamf" from the generated table
// (host_api_table.inc). Every function checks, in order: the phase
// (GTASAMF_E_PHASE), the capability (GTASAMF_E_UNAVAILABLE), each ptr/len
// against the mod's memory (outside it is fatal: the mod faults), then its own
// arguments (GTASAMF_E_ARG and friends).
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

#include "common/mods/handles.h"
#include "common/mods/runtime.h"

namespace gtasamf::mods {

class CModManager;
struct CModRecord;

// The phase bits of the generated table: L1 M2 G4 U8.
enum ePhase : uint32_t {
  PHASE_LOADING = 1,
  PHASE_MENU = 2,
  PHASE_GAME = 4,
  PHASE_UNLOADING = 8
};
const char *PhaseName(ePhase p);

// The host interface's status codes (GTASAMF_OK, GTASAMF_E_*).
inline constexpr int32_t HOST_OK = 0, HOST_OVERRIDDEN = 1, HOST_E_PHASE = -1,
                         HOST_E_HANDLE = -2, HOST_E_ARG = -3, HOST_E_LIMIT = -4,
                         HOST_E_UNAVAILABLE = -5, HOST_E_NOT_FOUND = -6,
                         HOST_E_IO = -7;

// The instance context of every mod: what a host function knows about its
// caller.
struct CModContext final : CWasiSink {
  static constexpr uint32_t MAGIC =
      0x4D4F4443; // "MODC": a context the manager made
  uint32_t m_nMagic = MAGIC;
  CModManager *m_pManager = nullptr;
  CModRecord *m_pRecord = nullptr;
  OwnerId m_Owner = -1;
  CInstance *m_pInstance = nullptr;
  ePhase m_Phase = PHASE_MENU;
  const char *m_pCurrent = nullptr; // the export being called (MOD_FAULT in=)
  const char *m_pHostFn =
      nullptr; // the host function last entered (a native fault's in=)

  // gtasamf_log: 100 lines a second per mod
  int64_t m_nLogWindowMs = 0;
  int m_nLogLines = 0;
  int m_nLogDropped = 0;

  // set when a host function ends the call as a fault (a fatal argument)
  std::string m_FaultIn, m_FaultWhat;

  // script runtimes' stdout/stderr (the WASI subset) become MOD_LOG lines
  void WriteLine(int fd, std::string_view line) override;
};

// The "gtasamf" natives, for the engine. The array lives for the process.
bool RegisterHostApi(CRuntime &rt);
// "gtasamf_rt": the language runtimes' access to their mod's scripts (runtime
// modules only).
bool RegisterRuntimeApi(CRuntime &rt);
// The interface's WAMR signature for an import name (check_mod's ImportLookup).
std::optional<std::string> HostSignature(std::string_view name);

// gtasamf_log's text, as a MOD_LOG line, with the rate limit applied (also used
// by write_line).
void ModLog(CModContext &ctx, int32_t level, std::string_view text);

inline constexpr int LOG_LINES_PER_SECOND = 100;
inline constexpr size_t MAX_LOG_LINE = 1024;

} // namespace gtasamf::mods
