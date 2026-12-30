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

class ModManager;
struct ModRecord;

// The phase bits of the generated table: L1 M2 G4 U8.
enum Phase : std::uint32_t {
  PhaseLoading = 1,
  PhaseMenu = 2,
  PhaseGame = 4,
  PhaseUnloading = 8
};
const char *phase_name(Phase p);

// The host interface's status codes (GTASAMF_OK, GTASAMF_E_*).
inline constexpr std::int32_t kOk = 0, kOverridden = 1, kEPhase = -1,
                              kEHandle = -2, kEArg = -3, kELimit = -4,
                              kEUnavailable = -5, kENotFound = -6, kEIo = -7;

// The instance context of every mod: what a host function knows about its
// caller.
struct ModContext final : WasiSink {
  static constexpr std::uint32_t kMagic =
      0x4D4F4443; // "MODC": a context the manager made
  std::uint32_t magic = kMagic;
  ModManager *manager = nullptr;
  ModRecord *record = nullptr;
  OwnerId owner = -1;
  Instance *instance = nullptr;
  Phase phase = PhaseMenu;
  const char *current = nullptr; // the export being called (MOD_FAULT in=)
  const char *host_fn =
      nullptr; // the host function last entered (a native fault's in=)

  // gtasamf_log: 100 lines a second per mod
  std::int64_t log_window_ms = 0;
  int log_lines = 0;
  int log_dropped = 0;

  // set when a host function ends the call as a fault (a fatal argument)
  std::string fault_in, fault_what;

  // script runtimes' stdout/stderr (the WASI subset) become MOD_LOG lines
  void write_line(int fd, std::string_view line) override;
};

// The "gtasamf" natives, for the engine. The array lives for the process.
bool register_host_api(Runtime &rt);
// "gtasamf_rt": the language runtimes' access to their mod's scripts (runtime
// modules only).
bool register_runtime_api(Runtime &rt);
// The interface's WAMR signature for an import name (check_mod's ImportLookup).
std::optional<std::string> host_signature(std::string_view name);

// gtasamf_log's text, as a MOD_LOG line, with the rate limit applied (also used
// by write_line).
void mod_log(ModContext &ctx, std::int32_t level, std::string_view text);

inline constexpr int kLogLinesPerSecond = 100;
inline constexpr std::size_t kMaxLogLine = 1024;

} // namespace gtasamf::mods
