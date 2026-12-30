// The core's single record of every hook it installs in game code (constitution
// Principle IV; specs/004-asi-symbol-hooks, data-model.md,
// contracts/hook-registry.md). Platform-neutral: the writes go through a
// CodePatcher (the PC backend's, over MinHook), so this file is host-tested. PC
// DLL only: the embedded core hooks nothing.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "common/log_format.h"
#include "common/symbol_table.h"

namespace gtasamf {

// The lifecycle phases this feature hooks (spec FR-003).
// Menu and Input (005): after drawMenu and after CPad::UpdatePads, for the UI.
// 006: GangPolicy (the five gang-war functions replaced while a mod's policy
// differs from the game's) and HudDraw (after CHud::Draw: the mods'
// notifications in play). 008: Resources (the resource packs' points: archive
// reads, loose opens, sounds, tracks; contracts/embed-resources.md).
enum class HookPointId : std::uint8_t {
  GameInit,
  PerFrame,
  GameShutdown,
  Menu,
  Input,
  GangPolicy,
  HudDraw,
  Resources
};
inline constexpr std::size_t kHookPointCount = 8;
const char *
to_string(HookPointId id); // "game-init", "per-frame", "game-shutdown", "menu",
                           // "input", "gang-policy", "hud-draw", "resources"

// Before: the core runs, then the game's function (004). After: the game's
// function, then the core (005: the menu drawn, the pads read). Replace (006,
// FR-023): the detour runs instead of the game's function, a reimplementation
// from the decomp, and never calls the trampoline. Every kind hooks the
// function's first instruction only. The detour decides the order; the registry
// records it.
enum class HookKind : std::uint8_t { Before, After, Replace };

enum class TargetState { Pending, Installed, Refused, Removed, RestoreFailed };
const char *to_string(TargetState s);

// One game function to hook: what the PC backend's list says
// (contracts/hook-registry.md).
struct HookTargetSpec {
  HookPointId point;
  const char *name;  // linker name, as the symbols file spells it
  void *detour;      // the function MinHook jumps to
  void **trampoline; // where MinHook puts the way back into the original
  HookKind kind = HookKind::Before;
};

inline constexpr std::size_t kHookOriginalBytes = 16;

// One target on this run (data-model "HookTarget").
struct HookTarget {
  HookPointId point = HookPointId::GameInit;
  std::string name;
  HookKind kind = HookKind::Before;
  std::string owner; // who installed it (Principle IV): "core/<point id>" here
  std::uint64_t address = 0; // only from a `found` lookup
  std::array<std::uint8_t, kHookOriginalBytes>
      original{}; // read before hooking
  TargetState state = TargetState::Pending;
  std::string reason; // why it was refused, or why restoring failed
  std::uint64_t calls = 0;
  std::uint64_t total_us = 0;
  std::uint64_t max_us = 0;
};

enum class PointState { Installed, Partial, Unavailable };
const char *to_string(PointState s);

// Writes game code for the registry. The PC's is over MinHook
// (hook_patch_win32); tests fake it.
class CodePatcher {
public:
  virtual ~CodePatcher() = default;
  // Copies n bytes at addr; false when they can't be read.
  virtual bool read(std::uint64_t addr, std::uint8_t *out, std::size_t n) = 0;
  // Inside the game executable's code (an executable section of the main
  // module).
  virtual bool is_code(std::uint64_t addr) = 0;
  // On the thread that runs the game loop (research R4).
  virtual bool on_main_thread() = 0;
  // Hooks addr: "" on success, else the reason ("minhook MH_ERROR_...").
  virtual std::string hook(std::uint64_t addr, void *detour,
                           void **trampoline) = 0;
  // Undoes hook(): "" on success, else the reason.
  virtual std::string unhook(std::uint64_t addr) = 0;
};

using SymbolLookup = std::function<LookupResult(std::string_view)>;

class HookRegistry {
public:
  explicit HookRegistry(CodePatcher &patcher) : patcher_(patcher) {}

  // Every spec ends Installed or Refused (with the contract's reason); refusals
  // never throw and never change a byte. Targets keep the specs' order, so a
  // spec's index is its target's index.
  void install_all(const std::vector<HookTargetSpec> &specs,
                   const SymbolLookup &lookup);

  // Undoes every Installed target and checks the bytes read back equal the
  // originals: Removed, or RestoreFailed. Idempotent.
  void remove_all();

  // A detour ran: counts and times it (target = the spec's index).
  void fired(std::size_t target, std::uint64_t micros);

  // After a fault in a point's work (research R7): its work no longer runs.
  void disable(HookPointId point) {
    disabled_[static_cast<std::size_t>(point)] = true;
  }
  bool disabled(HookPointId point) const {
    return disabled_[static_cast<std::size_t>(point)];
  }

  const std::vector<HookTarget> &targets() const { return targets_; }
  PointState point_state(HookPointId point) const;

private:
  std::string check(const HookTargetSpec &spec, HookTarget &t,
                    const SymbolLookup &lookup);

  CodePatcher &patcher_;
  std::vector<HookTarget> targets_;
  std::array<bool, kHookPointCount> disabled_{};
};

// The HOOK and HOOK_REMOVED lines (contracts/log-format-delta.md).
struct HookLogLine {
  LogLevel level;
  std::string event;
  std::string message;
};
HookLogLine format_hook_line(const HookTarget &t);
// game_frames: the frame counter's increase over per-frame's calls (< 0:
// unknown; ignored for other points).
HookLogLine format_hook_removed(const HookTarget &t, long long game_frames);

} // namespace gtasamf
