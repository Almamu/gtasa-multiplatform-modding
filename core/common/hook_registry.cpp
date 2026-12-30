#include "common/hook_registry.h"

#include <cstdio>

namespace gtasamf {

const char *to_string(HookPointId id) {
  switch (id) {
  case HookPointId::GameInit:
    return "game-init";
  case HookPointId::PerFrame:
    return "per-frame";
  case HookPointId::GameShutdown:
    return "game-shutdown";
  case HookPointId::Menu:
    return "menu";
  case HookPointId::Input:
    return "input";
  case HookPointId::GangPolicy:
    return "gang-policy";
  case HookPointId::HudDraw:
    return "hud-draw";
  case HookPointId::Resources:
    return "resources";
  }
  return "?";
}

const char *to_string(TargetState s) {
  switch (s) {
  case TargetState::Pending:
    return "pending";
  case TargetState::Installed:
    return "installed";
  case TargetState::Refused:
    return "refused";
  case TargetState::Removed:
    return "removed";
  case TargetState::RestoreFailed:
    return "restore-failed";
  }
  return "?";
}

const char *to_string(PointState s) {
  switch (s) {
  case PointState::Installed:
    return "installed";
  case PointState::Partial:
    return "partial";
  case PointState::Unavailable:
    return "unavailable";
  }
  return "?";
}

// "" when the target may be hooked, else the contract's refusal reason. Nothing
// here writes.
std::string HookRegistry::check(const HookTargetSpec &spec, HookTarget &t,
                                const SymbolLookup &lookup) {
  LookupResult r = lookup(spec.name);
  switch (r.status) {
  case LookupStatus::Found:
    break;
  case LookupStatus::Missing:
    return "missing";
  case LookupStatus::Ambiguous:
    return "ambiguous";
  case LookupStatus::Unavailable:
    return "symbols-unavailable";
  }
  t.address = r.address;

  // each game function belongs to at most one point (spec edge case)
  for (const HookTarget &other : targets_)
    if (other.state == TargetState::Installed && other.address == t.address)
      return "duplicate-target";
  for (const HookTarget &other : targets_)
    if (other.name == t.name && other.state != TargetState::Refused)
      return "duplicate-target";

  if (!patcher_.is_code(t.address))
    return "outside-code";
  if (!patcher_.read(t.address, t.original.data(), t.original.size()))
    return "outside-code";

  // research R3: a leading jmp or int3 means another tool already changed it
  const std::uint8_t first = t.original[0];
  if (first == 0xE9 || first == 0xEB || first == 0xCC) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "already-patched %02x", first);
    return buf;
  }
  if (!patcher_.on_main_thread())
    return "not-main-thread";
  return {};
}

void HookRegistry::install_all(const std::vector<HookTargetSpec> &specs,
                               const SymbolLookup &lookup) {
  for (const HookTargetSpec &spec : specs) {
    HookTarget t;
    t.point = spec.point;
    t.kind = spec.kind;
    t.name = spec.name;
    t.owner = std::string("core/") + to_string(spec.point);
    std::string reason = check(spec, t, lookup);
    if (reason.empty())
      reason = patcher_.hook(t.address, spec.detour, spec.trampoline);
    if (reason.empty()) {
      t.state = TargetState::Installed;
    } else {
      t.state = TargetState::Refused;
      t.reason = reason;
    }
    targets_.push_back(std::move(t));
  }
}

void HookRegistry::remove_all() {
  for (HookTarget &t : targets_) {
    if (t.state != TargetState::Installed)
      continue;
    std::string err = patcher_.unhook(t.address);
    if (!err.empty()) {
      t.state = TargetState::RestoreFailed;
      t.reason = err;
      continue;
    }
    std::array<std::uint8_t, kHookOriginalBytes> back{};
    if (!patcher_.read(t.address, back.data(), back.size()) ||
        back != t.original) {
      t.state = TargetState::RestoreFailed;
      t.reason = "read-back mismatch";
      continue;
    }
    t.state = TargetState::Removed;
  }
}

void HookRegistry::fired(std::size_t target, std::uint64_t micros) {
  if (target >= targets_.size())
    return;
  HookTarget &t = targets_[target];
  ++t.calls;
  t.total_us += micros;
  if (micros > t.max_us)
    t.max_us = micros;
}

PointState HookRegistry::point_state(HookPointId point) const {
  std::size_t all = 0, installed = 0;
  for (const HookTarget &t : targets_) {
    if (t.point != point)
      continue;
    ++all;
    if (t.state == TargetState::Installed || t.state == TargetState::Removed)
      ++installed;
  }
  if (all == 0 || installed == 0)
    return PointState::Unavailable;
  return installed == all ? PointState::Installed : PointState::Partial;
}

namespace {

std::string hex_address(std::uint64_t a) {
  char buf[24];
  std::snprintf(buf, sizeof(buf), "0x%08llx",
                static_cast<unsigned long long>(a));
  return buf;
}

std::string head(const HookTarget &t) {
  return std::string("point=") + to_string(t.point) + " owner=" + t.owner +
         " function=" + std::string(symbol_display(t.name));
}

} // namespace

HookLogLine format_hook_line(const HookTarget &t) {
  if (t.state == TargetState::Installed)
    return {LogLevel::Info, "HOOK",
            head(t) + " address=" + hex_address(t.address) +
                (t.kind == HookKind::After     ? " kind=after"
                 : t.kind == HookKind::Replace ? " kind=replace"
                                               : "") +
                " state=installed"};
  return {LogLevel::Warn, "HOOK",
          head(t) + " state=refused reason=" + t.reason};
}

HookLogLine format_hook_removed(const HookTarget &t, long long game_frames) {
  const bool ok = t.state == TargetState::Removed;
  std::string m = head(t) + " calls=" + std::to_string(t.calls);
  if (t.point == HookPointId::PerFrame)
    m += " game_frames=" + (game_frames < 0 ? std::string("unknown")
                                            : std::to_string(game_frames));
  m += " avg_us=" + std::to_string(t.calls ? t.total_us / t.calls : 0) +
       " max_us=" + std::to_string(t.max_us) +
       " restored=" + (ok ? "yes" : "no");
  if (!ok && !t.reason.empty())
    m += " reason=\"" + t.reason + "\"";
  return {ok ? LogLevel::Info : LogLevel::Error, "HOOK_REMOVED", m};
}

} // namespace gtasamf
