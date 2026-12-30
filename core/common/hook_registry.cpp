#include "common/hook_registry.h"

#include <cstdio>

namespace gtasamf {

const char *ToString(eHookPointId id) {
  switch (id) {
  case HOOK_POINT_GAME_INIT:
    return "game-init";
  case HOOK_POINT_PER_FRAME:
    return "per-frame";
  case HOOK_POINT_GAME_SHUTDOWN:
    return "game-shutdown";
  case HOOK_POINT_MENU:
    return "menu";
  case HOOK_POINT_INPUT:
    return "input";
  case HOOK_POINT_GANG_POLICY:
    return "gang-policy";
  case HOOK_POINT_HUD_DRAW:
    return "hud-draw";
  case HOOK_POINT_RESOURCES:
    return "resources";
  }
  return "?";
}

const char *ToString(eTargetState s) {
  switch (s) {
  case TARGET_PENDING:
    return "pending";
  case TARGET_INSTALLED:
    return "installed";
  case TARGET_REFUSED:
    return "refused";
  case TARGET_REMOVED:
    return "removed";
  case TARGET_RESTORE_FAILED:
    return "restore-failed";
  }
  return "?";
}

const char *ToString(ePointState s) {
  switch (s) {
  case POINT_INSTALLED:
    return "installed";
  case POINT_PARTIAL:
    return "partial";
  case POINT_UNAVAILABLE:
    return "unavailable";
  }
  return "?";
}

// "" when the target may be hooked, else the contract's refusal reason. Nothing
// here writes.
std::string CHookRegistry::Check(const CHookTargetSpec &spec, CHookTarget &t,
                                 const SymbolLookup &lookup) {
  CLookupResult r = lookup(spec.m_pName);
  switch (r.m_Status) {
  case LOOKUP_FOUND:
    break;
  case LOOKUP_MISSING:
    return "missing";
  case LOOKUP_AMBIGUOUS:
    return "ambiguous";
  case LOOKUP_UNAVAILABLE:
    return "symbols-unavailable";
  }
  t.m_nAddress = r.m_nAddress;

  // each game function belongs to at most one point (spec edge case)
  for (const CHookTarget &other : m_Targets)
    if (other.m_State == TARGET_INSTALLED && other.m_nAddress == t.m_nAddress)
      return "duplicate-target";
  for (const CHookTarget &other : m_Targets)
    if (other.m_Name == t.m_Name && other.m_State != TARGET_REFUSED)
      return "duplicate-target";

  if (!m_Patcher.IsCode(t.m_nAddress))
    return "outside-code";
  if (!m_Patcher.Read(t.m_nAddress, t.m_Original.data(), t.m_Original.size()))
    return "outside-code";

  // research R3: a leading jmp or int3 means another tool already changed it
  const uint8_t first = t.m_Original[0];
  if (first == 0xE9 || first == 0xEB || first == 0xCC) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "already-patched %02x", first);
    return buf;
  }
  if (!m_Patcher.OnMainThread())
    return "not-main-thread";
  return {};
}

void CHookRegistry::InstallAll(const std::vector<CHookTargetSpec> &specs,
                               const SymbolLookup &lookup) {
  for (const CHookTargetSpec &spec : specs) {
    CHookTarget t;
    t.m_Point = spec.m_Point;
    t.m_Kind = spec.m_Kind;
    t.m_Name = spec.m_pName;
    t.m_Owner = std::string("core/") + ToString(spec.m_Point);
    std::string reason = Check(spec, t, lookup);
    if (reason.empty())
      reason = m_Patcher.Hook(t.m_nAddress, spec.m_pDetour, spec.m_pTrampoline);
    if (reason.empty()) {
      t.m_State = TARGET_INSTALLED;
    } else {
      t.m_State = TARGET_REFUSED;
      t.m_Reason = reason;
    }
    m_Targets.push_back(std::move(t));
  }
}

void CHookRegistry::RemoveAll() {
  for (CHookTarget &t : m_Targets) {
    if (t.m_State != TARGET_INSTALLED)
      continue;
    std::string err = m_Patcher.Unhook(t.m_nAddress);
    if (!err.empty()) {
      t.m_State = TARGET_RESTORE_FAILED;
      t.m_Reason = err;
      continue;
    }
    std::array<uint8_t, HOOK_ORIGINAL_BYTES> back{};
    if (!m_Patcher.Read(t.m_nAddress, back.data(), back.size()) ||
        back != t.m_Original) {
      t.m_State = TARGET_RESTORE_FAILED;
      t.m_Reason = "read-back mismatch";
      continue;
    }
    t.m_State = TARGET_REMOVED;
  }
}

void CHookRegistry::Fired(size_t target, uint64_t micros) {
  if (target >= m_Targets.size())
    return;
  CHookTarget &t = m_Targets[target];
  ++t.m_nCalls;
  t.m_nTotalUs += micros;
  if (micros > t.m_nMaxUs)
    t.m_nMaxUs = micros;
}

ePointState CHookRegistry::PointState(eHookPointId point) const {
  size_t all = 0, installed = 0;
  for (const CHookTarget &t : m_Targets) {
    if (t.m_Point != point)
      continue;
    ++all;
    if (t.m_State == TARGET_INSTALLED || t.m_State == TARGET_REMOVED)
      ++installed;
  }
  if (all == 0 || installed == 0)
    return POINT_UNAVAILABLE;
  return installed == all ? POINT_INSTALLED : POINT_PARTIAL;
}

namespace {

std::string HexAddress(uint64_t a) {
  char buf[24];
  std::snprintf(buf, sizeof(buf), "0x%08llx",
                static_cast<unsigned long long>(a));
  return buf;
}

std::string Head(const CHookTarget &t) {
  return std::string("point=") + ToString(t.m_Point) + " owner=" + t.m_Owner +
         " function=" + std::string(SymbolDisplay(t.m_Name));
}

} // namespace

CHookLogLine FormatHookLine(const CHookTarget &t) {
  if (t.m_State == TARGET_INSTALLED)
    return {LOG_LEVEL_INFO, "HOOK",
            Head(t) + " address=" + HexAddress(t.m_nAddress) +
                (t.m_Kind == HOOK_AFTER     ? " kind=after"
                 : t.m_Kind == HOOK_REPLACE ? " kind=replace"
                                            : "") +
                " state=installed"};
  return {LOG_LEVEL_WARN, "HOOK",
          Head(t) + " state=refused reason=" + t.m_Reason};
}

CHookLogLine FormatHookRemoved(const CHookTarget &t, long long gameFrames) {
  const bool ok = t.m_State == TARGET_REMOVED;
  std::string m = Head(t) + " calls=" + std::to_string(t.m_nCalls);
  if (t.m_Point == HOOK_POINT_PER_FRAME)
    m += " game_frames=" +
         (gameFrames < 0 ? std::string("unknown") : std::to_string(gameFrames));
  m += " avg_us=" + std::to_string(t.m_nCalls ? t.m_nTotalUs / t.m_nCalls : 0) +
       " max_us=" + std::to_string(t.m_nMaxUs) +
       " restored=" + (ok ? "yes" : "no");
  if (!ok && !t.m_Reason.empty())
    m += " reason=\"" + t.m_Reason + "\"";
  return {ok ? LOG_LEVEL_INFO : LOG_LEVEL_ERROR, "HOOK_REMOVED", m};
}

} // namespace gtasamf
