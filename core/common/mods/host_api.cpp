#include "common/mods/host_api.h"
#include "common/mods/game_values.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "common/mods/mod_manager.h"
#include "common/mods/wamr.h"

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#if defined(__clang__) || defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "stb_image.h"
#if defined(__clang__) || defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace gtasamf::mods {

const char *PhaseName(ePhase p) {
  switch (p) {
  case PHASE_LOADING:
    return "loading";
  case PHASE_MENU:
    return "menu";
  case PHASE_GAME:
    return "game";
  case PHASE_UNLOADING:
    return "unloading";
  }
  return "?";
}

// --- the generated table ---

#define GTASAMF_HOST_DECLARE
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_DECLARE

namespace {

struct CEntryInfo {
  const char *m_pName;
  const char *m_pSignature;
  uint32_t m_nPhases;
  int m_nCapability;
};

constexpr CEntryInfo INFO[] = {
#define GTASAMF_HOST_ENTRY(n, fn, sig, ph, cap) {n, sig, ph, cap},
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_ENTRY
};
constexpr size_t COUNT = sizeof INFO / sizeof INFO[0];

CNativeFunction g_natives[] = {
#define GTASAMF_HOST_ENTRY(n, fn, sig, ph, cap) {n, nullptr, sig, nullptr},
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_ENTRY
};

void FillNatives() {
  size_t i = 0;
#define GTASAMF_HOST_ENTRY(n, f, sig, ph, cap)                                 \
  g_natives[i++].m_pFn = RawNative<&f>();
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_ENTRY
}

constexpr bool Same(const char *pA, const char *pB) {
  while (*pA && *pA == *pB)
    ++pA, ++pB;
  return *pA == *pB;
}
constexpr int index_of(const char *pName) {
  for (size_t i = 0; i < COUNT; ++i)
    if (Same(INFO[i].m_pName, pName))
      return static_cast<int>(i);
  return -1;
}

CModContext *ctx_of(wasm_exec_env_t pEnv) {
  return static_cast<CModContext *>(CRuntime::ContextOf(pEnv));
}

// phase, then capability
int32_t gate(CModContext *pC, int index) {
  if (!pC || !pC->m_pManager || index < 0)
    return HOST_E_ARG;
  const CEntryInfo &e = INFO[index];
  if (!(e.m_nPhases & pC->m_Phase))
    return HOST_E_PHASE;
  if (e.m_nCapability && !pC->m_pManager->Backend().Available(
                             static_cast<eCapability>(e.m_nCapability)))
    return HOST_E_UNAVAILABLE;
  return HOST_OK;
}

// Every function starts with this: the context, the phase and the capability.
#define GTASAMF_ENTER(nm)                                                      \
  static constexpr int kIndex = index_of(nm);                                  \
  static_assert(kIndex >= 0, "not in the host interface: " nm);                \
  CModContext *c = ctx_of(env);                                                \
  if (c)                                                                       \
    c->m_pHostFn = "gtasamf_" nm;                                              \
  if (int32_t gated = gate(c, kIndex); gated != HOST_OK)                       \
    return gated;                                                              \
  const char *const fn_name = "gtasamf_" nm;                                   \
  (void)fn_name

// The mod's memory at [ptr, ptr+len), or nullptr after faulting the mod (a
// fatal argument).
uint8_t *Mem(CModContext *pC, const char *pFn, uint32_t ptr, uint32_t len) {
  uint8_t *p_ = pC->m_pInstance->Native(ptr, len);
  if (!p_ && len == 0 && pC->m_pInstance->Valid(ptr, 0)) {
    static uint8_t empty;
    return &empty;
  }
  if (!p_)
    pC->m_pManager->FaultInCall(
        *pC, pFn,
        "argument outside the mod's memory (ptr=" + std::to_string(ptr) +
            " len=" + std::to_string(len) + ")");
  return p_;
}

template <typename T>
bool Put(CModContext *pC, const char *pFn, uint32_t ptr, const T &v) {
  uint8_t *p_ = Mem(pC, pFn, ptr, sizeof(T));
  if (!p_)
    return false;
  std::memcpy(p_, &v, sizeof(T));
  return true;
}

template <typename T>
bool Get(CModContext *pC, const char *pFn, uint32_t ptr, T &v) {
  uint8_t *p_ = Mem(pC, pFn, ptr, sizeof(T));
  if (!p_)
    return false;
  std::memcpy(&v, p_, sizeof(T));
  return true;
}

std::optional<std::string> Text(CModContext *pC, const char *pFn, uint32_t ptr,
                                uint32_t len) {
  uint8_t *p_ = Mem(pC, pFn, ptr, len);
  if (!p_)
    return std::nullopt;
  return std::string(reinterpret_cast<const char *>(p_), len);
}

int32_t AsI32(uint32_t v) { return static_cast<int32_t>(v); }

struct CGuestVec3 {
  float m_fX, m_fY, m_fZ;
};
static_assert(sizeof(CGuestVec3) == 12);
struct CGuestZoneInfo {
  float m_fCentreX, m_fCentreY;
  int32_t m_nOwner;
  uint8_t m_aDensities[10];
  uint8_t m_aReserved[2];
};
static_assert(sizeof(CGuestZoneInfo) == 24);
struct CGuestCollectible {
  CGuestVec3 m_Position;
  int32_t m_nCollected;
};
static_assert(sizeof(CGuestCollectible) == 16);
struct CGuestPageItem {
  int32_t m_nKind, m_nTexture, m_nText, m_nTextLen;
};
static_assert(sizeof(CGuestPageItem) == 16);

bool Finite(const CGuestVec3 &v) {
  return std::isfinite(v.m_fX) && std::isfinite(v.m_fY) &&
         std::isfinite(v.m_fZ);
}

CModManager &M(CModContext *pC) { return *pC->m_pManager; }
CGameBackend &B(CModContext *pC) { return pC->m_pManager->Backend(); }
CSettings &S(CModContext *pC) { return pC->m_pRecord->m_Settings; }
const std::string &IdOf(CModContext *pC) { return pC->m_pRecord->m_Id; }

int32_t SettingStatus(CSettings::eSet s) {
  switch (s) {
  case CSettings::SET_OK:
    return HOST_OK;
  case CSettings::SET_BAD_NAME:
    return HOST_E_ARG;
  case CSettings::SET_TOO_LONG:
    return HOST_E_ARG;
  case CSettings::SET_TOO_MANY:
    return HOST_E_LIMIT;
  }
  return HOST_E_ARG;
}

} // namespace

// --- the interface's lists ---

std::optional<std::string> HostSignature(std::string_view name) {
  for (const CEntryInfo &e : INFO)
    if (name == e.m_pName)
      return std::string(e.m_pSignature);
  return std::nullopt;
}

namespace {

// A host function threw or faulted natively while serving a mod (T038): that
// mod's fault.
void OnNativeFault(void *pEnv, int kind, unsigned long code) {
  CModContext *pC = ctx_of(static_cast<wasm_exec_env_t>(pEnv));
  char what[96];
  if (kind == 1)
    std::snprintf(what, sizeof what, "the host function threw an exception");
  else
    std::snprintf(what, sizeof what,
                  "the host function faulted natively (code 0x%08lx)", code);
  if (pC && pC->m_nMagic == CModContext::MAGIC && pC->m_pManager)
    pC->m_pManager->FaultInCall(
        *pC, pC->m_pHostFn ? pC->m_pHostFn : "a host function", what);
  else if (CInstance *pInst = CRuntime::InstanceOf(pEnv))
    pInst->Terminate(what);
}

} // namespace

bool RegisterHostApi(CRuntime &rt) {
  SetNativeFaultHandler(&OnNativeFault);
  static bool filled = (FillNatives(), true);
  (void)filled;
  return rt.RegisterNatives("gtasamf", g_natives, COUNT);
}

// --- logging ---

void ModLog(CModContext &ctx, int32_t level, std::string_view line) {
  int64_t now = ctx.m_pManager->NowMs();
  if (now - ctx.m_nLogWindowMs >= 1000) {
    if (ctx.m_nLogDropped)
      ctx.m_pManager->Log(LOG_LEVEL_WARN, "MOD_LOG",
                          "id=" + ctx.m_pRecord->m_Id + " (" +
                              std::to_string(ctx.m_nLogDropped) +
                              " lines dropped: more than 100 a second)");
    ctx.m_nLogWindowMs = now;
    ctx.m_nLogLines = 0;
    ctx.m_nLogDropped = 0;
  }
  if (++ctx.m_nLogLines > LOG_LINES_PER_SECOND) {
    ++ctx.m_nLogDropped;
    return;
  }
  std::string t(line.substr(0, MAX_LOG_LINE));
  for (char &ch : t)
    if (ch == '\r' || ch == '\n')
      ch = ' ';
  eLogLevel l = level <= 0   ? LOG_LEVEL_DEBUG
                : level == 1 ? LOG_LEVEL_INFO
                : level == 2 ? LOG_LEVEL_WARN
                             : LOG_LEVEL_ERROR;
  ctx.m_pManager->Log(l, "MOD_LOG", "id=" + ctx.m_pRecord->m_Id + " " + t);
}

void CModContext::WriteLine(int fd, std::string_view line) {
  ModLog(*this, fd == 2 ? 2 : 1, line);
}

// --- core ---

int32_t gtasamf_host_api_version(wasm_exec_env_t env) {
  GTASAMF_ENTER("api_version");
  return (GTASAMF_HOST_API_MAJOR << 16) | GTASAMF_HOST_API_MINOR;
}

int32_t gtasamf_host_capability(wasm_exec_env_t env, uint32_t id) {
  GTASAMF_ENTER("capability");
  int32_t i = AsI32(id);
  if (i < 1 || i > CAPABILITY_COUNT)
    return 0;
  return B(c).Available(static_cast<eCapability>(i)) ? 1 : 0;
}

int32_t gtasamf_host_log(wasm_exec_env_t env, uint32_t level, uint32_t ptr,
                         uint32_t len) {
  GTASAMF_ENTER("log");
  auto t = Text(c, fn_name, ptr, len);
  if (!t)
    return HOST_E_ARG;
  if (AsI32(level) < 0 || AsI32(level) > 3)
    return HOST_E_ARG;
  ModLog(*c, AsI32(level), *t);
  return HOST_OK;
}

int32_t gtasamf_host_game_time_ms(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("game_time_ms");
  return Put(c, fn_name, out, B(c).GameTimeMs()) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_frame_counter(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("frame_counter");
  return Put(c, fn_name, out, B(c).FrameCounter()) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_game_running(wasm_exec_env_t env) {
  GTASAMF_ENTER("game_running");
  return B(c).GameRunning() ? 1 : 0;
}

// --- player ---

int32_t gtasamf_host_player_position(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("player_position");
  if (!Mem(c, fn_name, out, sizeof(CGuestVec3)))
    return HOST_E_ARG;
  auto p = B(c).PlayerPosition();
  if (!p)
    return HOST_E_NOT_FOUND;
  return Put(c, fn_name, out, CGuestVec3{p->m_fX, p->m_fY, p->m_fZ})
             ? HOST_OK
             : HOST_E_ARG;
}

namespace {
template <typename T, typename F>
int32_t PlayerValue(CModContext *pC, const char *pFn, uint32_t out, F pick) {
  if (!Mem(pC, pFn, out, sizeof(T)))
    return HOST_E_ARG;
  auto s = B(pC).PlayerStatus();
  if (!s)
    return HOST_E_NOT_FOUND;
  return Put(pC, pFn, out, static_cast<T>(pick(*s))) ? HOST_OK : HOST_E_ARG;
}
} // namespace

int32_t gtasamf_host_player_health(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("player_health");
  return PlayerValue<float>(c, fn_name, out,
                            [](const CPlayerStatus &s) { return s.m_fHealth; });
}

int32_t gtasamf_host_player_armour(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("player_armour");
  return PlayerValue<float>(c, fn_name, out,
                            [](const CPlayerStatus &s) { return s.m_fArmour; });
}

int32_t gtasamf_host_player_money(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("player_money");
  return PlayerValue<int32_t>(
      c, fn_name, out, [](const CPlayerStatus &s) { return s.m_nMoney; });
}

int32_t gtasamf_host_player_wanted_level(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("player_wanted_level");
  return PlayerValue<int32_t>(
      c, fn_name, out, [](const CPlayerStatus &s) { return s.m_nWanted; });
}

int32_t gtasamf_host_player_in_vehicle(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("player_in_vehicle");
  if (!Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  auto v = B(c).PlayerVehicleModel();
  if (!v)
    return HOST_E_NOT_FOUND;
  return Put(c, fn_name, out, *v) ? HOST_OK : HOST_E_ARG;
}

// --- script globals, stats ---

int32_t gtasamf_host_script_global_i32(wasm_exec_env_t env, uint32_t index,
                                       uint32_t out) {
  GTASAMF_ENTER("script_global_i32");
  if (!Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  if (AsI32(index) < 0)
    return HOST_E_ARG;
  auto v = B(c).ScriptGlobal(AsI32(index));
  if (!v)
    return HOST_E_NOT_FOUND;
  return Put(c, fn_name, out, *v) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_script_global_f32(wasm_exec_env_t env, uint32_t index,
                                       uint32_t out) {
  GTASAMF_ENTER("script_global_f32");
  if (!Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  if (AsI32(index) < 0)
    return HOST_E_ARG;
  auto v = B(c).ScriptGlobal(AsI32(index));
  if (!v)
    return HOST_E_NOT_FOUND;
  float f;
  std::memcpy(&f, &*v, 4); // the same 4-byte slot, read as a float
  return Put(c, fn_name, out, f) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_stat_get(wasm_exec_env_t env, uint32_t id, uint32_t out) {
  GTASAMF_ENTER("stat_get");
  if (!Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  auto v = B(c).Stat(AsI32(id));
  if (!v)
    return HOST_E_NOT_FOUND;
  return Put(c, fn_name, out, *v) ? HOST_OK : HOST_E_ARG;
}

// --- gangs ---

int32_t gtasamf_host_zone_count(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("zone_count");
  return Put(c, fn_name, out, B(c).ZoneCount()) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_zone_get(wasm_exec_env_t env, uint32_t zone,
                              uint32_t out) {
  GTASAMF_ENTER("zone_get");
  if (!Mem(c, fn_name, out, sizeof(CGuestZoneInfo)))
    return HOST_E_ARG;
  auto z = B(c).Zone(AsI32(zone));
  if (!z)
    return HOST_E_NOT_FOUND;
  CGuestZoneInfo g{};
  g.m_fCentreX = z->m_fCentreX;
  g.m_fCentreY = z->m_fCentreY;
  g.m_nOwner = z->m_nOwner;
  std::memcpy(g.m_aDensities, z->m_Densities.data(), sizeof g.m_aDensities);
  return Put(c, fn_name, out, g) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_gangs_set_fightable(wasm_exec_env_t env, uint32_t gang,
                                         uint32_t on) {
  GTASAMF_ENTER("gangs_set_fightable");
  if (AsI32(gang) < 0 || AsI32(gang) >= GANG_COUNT || on > 1)
    return HOST_E_ARG;
  return M(c).SetPolicyFightable(c->m_Owner, AsI32(gang), on != 0);
}

int32_t gtasamf_host_gangs_set_defensive_wars_anywhere(wasm_exec_env_t env,
                                                       uint32_t on) {
  GTASAMF_ENTER("gangs_set_defensive_wars_anywhere");
  if (on > 1)
    return HOST_E_ARG;
  return M(c).SetPolicyDefensive(c->m_Owner, on != 0);
}

int32_t gtasamf_host_gangs_set_zone_colour_mode(wasm_exec_env_t env,
                                                uint32_t mode) {
  GTASAMF_ENTER("gangs_set_zone_colour_mode");
  if (mode > 1)
    return HOST_E_ARG;
  return M(c).SetPolicyColour(c->m_Owner, AsI32(mode));
}

// --- collectibles ---

int32_t gtasamf_host_collectible_count(wasm_exec_env_t env, uint32_t kind,
                                       uint32_t out) {
  GTASAMF_ENTER("collectible_count");
  if (!Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  if (AsI32(kind) < 0 || AsI32(kind) >= COLLECTIBLE_KINDS)
    return HOST_E_ARG;
  return Put(c, fn_name, out,
             B(c).CollectibleCount(static_cast<eCollectibleKind>(kind)))
             ? HOST_OK
             : HOST_E_ARG;
}

int32_t gtasamf_host_collectible_get(wasm_exec_env_t env, uint32_t kind,
                                     uint32_t index, uint32_t out) {
  GTASAMF_ENTER("collectible_get");
  if (!Mem(c, fn_name, out, sizeof(CGuestCollectible)))
    return HOST_E_ARG;
  if (AsI32(kind) < 0 || AsI32(kind) >= COLLECTIBLE_KINDS)
    return HOST_E_ARG;
  auto v = B(c).Collectible(static_cast<eCollectibleKind>(kind), AsI32(index));
  if (!v)
    return HOST_E_NOT_FOUND;
  CGuestCollectible g{
      {v->m_Position.m_fX, v->m_Position.m_fY, v->m_Position.m_fZ},
      v->m_bCollected ? 1 : 0};
  return Put(c, fn_name, out, g) ? HOST_OK : HOST_E_ARG;
}

// --- blips ---

int32_t gtasamf_host_blip_add(wasm_exec_env_t env, uint32_t position,
                              uint32_t icon, uint32_t rgba, uint32_t out) {
  GTASAMF_ENTER("blip_add");
  CGuestVec3 p;
  if (!Get(c, fn_name, position, p) || !Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  if (!Finite(p) || icon > 5)
    return HOST_E_ARG;
  if (M(c).Blips().Count(c->m_Owner) >= MAX_BLIPS)
    return HOST_E_LIMIT;
  auto game = B(c).BlipAdd({p.m_fX, p.m_fY, p.m_fZ}, AsI32(icon), rgba);
  if (!game)
    return HOST_E_UNAVAILABLE;
  auto h = M(c).Blips().Create(c->m_Owner, *game);
  if (!h) {
    B(c).BlipRemove(*game);
    return HOST_E_LIMIT;
  }
  return Put(c, fn_name, out, *h) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_blip_move(wasm_exec_env_t env, uint32_t blip,
                               uint32_t position) {
  GTASAMF_ENTER("blip_move");
  CGuestVec3 p;
  if (!Get(c, fn_name, position, p))
    return HOST_E_ARG;
  int32_t *pGame = M(c).Blips().Get(c->m_Owner, AsI32(blip));
  if (!pGame)
    return HOST_E_HANDLE;
  if (!Finite(p))
    return HOST_E_ARG;
  B(c).BlipMove(*pGame, {p.m_fX, p.m_fY, p.m_fZ});
  return HOST_OK;
}

int32_t gtasamf_host_blip_set_always_visible(wasm_exec_env_t env, uint32_t blip,
                                             uint32_t on) {
  GTASAMF_ENTER("blip_set_always_visible");
  int32_t *pGame = M(c).Blips().Get(c->m_Owner, AsI32(blip));
  if (!pGame)
    return HOST_E_HANDLE;
  if (on > 1)
    return HOST_E_ARG;
  B(c).BlipAlwaysVisible(*pGame, on != 0);
  return HOST_OK;
}

int32_t gtasamf_host_blip_remove(wasm_exec_env_t env, uint32_t blip) {
  GTASAMF_ENTER("blip_remove");
  CGameBackend &b = B(c);
  return M(c).Blips().Remove(c->m_Owner, AsI32(blip),
                             [&](int32_t &g) { b.BlipRemove(g); })
             ? HOST_OK
             : HOST_E_HANDLE;
}

// --- notify ---

int32_t gtasamf_host_notify(wasm_exec_env_t env, uint32_t ptr, uint32_t len,
                            uint32_t texture, float seconds) {
  GTASAMF_ENTER("notify");
  auto t = Text(c, fn_name, ptr, len);
  if (!t)
    return HOST_E_ARG;
  if (t->size() > MAX_NOTIFY_TEXT || !(seconds >= 1.0f && seconds <= 10.0f))
    return HOST_E_ARG;
  if (texture != 0 && !M(c).Textures().Get(c->m_Owner, AsI32(texture)))
    return HOST_E_HANDLE;
  auto &q = M(c).Notifications();
  auto mine = std::count_if(q.begin(), q.end(), [&](const CNotification &n) {
    return n.m_Owner == c->m_Owner;
  });
  if (static_cast<size_t>(mine) >= MAX_NOTIFICATIONS)
    return HOST_E_LIMIT;
  q.push_back({c->m_Owner, std::move(*t), AsI32(texture), seconds});
  return HOST_OK;
}

int32_t gtasamf_host_help_message(wasm_exec_env_t env, uint32_t ptr,
                                  uint32_t len) {
  GTASAMF_ENTER("help_message");
  auto t = Text(c, fn_name, ptr, len);
  if (!t)
    return HOST_E_ARG;
  if (t->size() > MAX_NOTIFY_TEXT)
    return HOST_E_ARG;
  B(c).HelpMessage(*t);
  return HOST_OK;
}

// --- textures ---

int32_t gtasamf_host_texture_load(wasm_exec_env_t env, uint32_t ptr,
                                  uint32_t len, uint32_t out) {
  GTASAMF_ENTER("texture_load");
  auto rel = Text(c, fn_name, ptr, len);
  if (!rel || !Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  namespace fs = std::filesystem;
  fs::path r = fs::path(std::u8string(rel->begin(), rel->end()));
  if (rel->empty() || r.is_absolute() || r.has_root_name() ||
      rel->find("..") != std::string::npos)
    return HOST_E_ARG;
  if (M(c).Textures().Count(c->m_Owner) >= MAX_TEXTURES)
    return HOST_E_LIMIT;
  fs::path file =
      M(c).Config().m_Paths.m_ModsDir / c->m_pRecord->m_Folder / "assets" / r;
  std::error_code ec;
  if (!fs::is_regular_file(file, ec))
    return HOST_E_NOT_FOUND;
  if (fs::file_size(file, ec) > 16u * 1024 * 1024)
    return HOST_E_ARG;
  std::ifstream in(file, std::ios::binary);
  std::string bytes((std::istreambuf_iterator<char>(in)), {});
  if (!in && !in.eof())
    return HOST_E_IO;
  int w = 0, h = 0, n = 0;
  if (!stbi_info_from_memory(reinterpret_cast<const stbi_uc *>(bytes.data()),
                             static_cast<int>(bytes.size()), &w, &h, &n))
    return HOST_E_ARG;
  if (w < 1 || h < 1 || w > MAX_TEXTURE_SIDE || h > MAX_TEXTURE_SIDE)
    return HOST_E_ARG;
  stbi_uc *pPx =
      stbi_load_from_memory(reinterpret_cast<const stbi_uc *>(bytes.data()),
                            static_cast<int>(bytes.size()), &w, &h, &n, 4);
  if (!pPx)
    return HOST_E_ARG;
  CTexture tex;
  tex.m_nWidth = w;
  tex.m_nHeight = h;
  tex.m_Rgba.assign(pPx,
                    pPx + static_cast<size_t>(w) * static_cast<size_t>(h) * 4);
  stbi_image_free(pPx);
  auto handle = M(c).Textures().Create(c->m_Owner, std::move(tex));
  if (!handle)
    return HOST_E_LIMIT;
  return Put(c, fn_name, out, *handle) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_texture_free(wasm_exec_env_t env, uint32_t texture) {
  GTASAMF_ENTER("texture_free");
  return M(c).Textures().Remove(c->m_Owner, AsI32(texture)) ? HOST_OK
                                                            : HOST_E_HANDLE;
}

// --- page ---

int32_t gtasamf_host_page_create(wasm_exec_env_t env, uint32_t ptr,
                                 uint32_t len, uint32_t out) {
  GTASAMF_ENTER("page_create");
  auto t = Text(c, fn_name, ptr, len);
  if (!t || !Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  if (t->empty() || t->size() > MAX_PAGE_TITLE)
    return HOST_E_ARG;
  CPage p;
  p.m_Title = std::move(*t);
  auto h = M(c).Pages().Create(c->m_Owner, std::move(p));
  if (!h)
    return HOST_E_LIMIT;
  return Put(c, fn_name, out, *h) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_page_set_items(wasm_exec_env_t env, uint32_t page,
                                    uint32_t items, uint32_t count) {
  GTASAMF_ENTER("page_set_items");
  if (count > MAX_PAGE_ITEMS)
    return HOST_E_ARG;
  uint8_t *pRaw = Mem(c, fn_name, items,
                      count * static_cast<uint32_t>(sizeof(CGuestPageItem)));
  if (!pRaw)
    return HOST_E_ARG;
  CPage *p_ = M(c).Pages().Get(c->m_Owner, AsI32(page));
  if (!p_)
    return HOST_E_HANDLE;
  std::vector<CPageItem> out;
  for (uint32_t i = 0; i < count; ++i) {
    CGuestPageItem g;
    std::memcpy(&g, pRaw + i * sizeof g, sizeof g);
    if (g.m_nKind < 0 || g.m_nKind > 2)
      return HOST_E_ARG;
    CPageItem it;
    it.m_nKind = g.m_nKind;
    if (g.m_nKind != 2) {
      if (g.m_nTextLen < 0)
        return HOST_E_ARG;
      auto t = Text(c, fn_name, static_cast<uint32_t>(g.m_nText),
                    static_cast<uint32_t>(g.m_nTextLen));
      if (!t)
        return HOST_E_ARG;
      if (t->size() > MAX_ITEM_TEXT)
        return HOST_E_ARG;
      it.m_Text = std::move(*t);
    }
    if (g.m_nKind == 1) {
      if (!M(c).Textures().Get(c->m_Owner, g.m_nTexture))
        return HOST_E_HANDLE;
      it.m_Texture = g.m_nTexture;
    }
    out.push_back(std::move(it));
  }
  p_->m_Items = std::move(out);
  return HOST_OK;
}

// --- settings ---

namespace {
std::optional<std::string> SettingName(CModContext *pC, const char *pFn,
                                       uint32_t ptr, uint32_t len) {
  auto n = Text(pC, pFn, ptr, len);
  if (!n)
    return std::nullopt;
  if (!ValidSettingName(*n))
    return std::string(); // empty: a bad name (kEArg)
  return n;
}
} // namespace

int32_t gtasamf_host_setting_get_i32(wasm_exec_env_t env, uint32_t name,
                                     uint32_t nameN, uint32_t def,
                                     uint32_t out) {
  GTASAMF_ENTER("setting_get_i32");
  auto n = SettingName(c, fn_name, name, nameN);
  if (!n || !Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  if (n->empty())
    return HOST_E_ARG;
  int32_t v = AsI32(def);
  if (auto s = S(c).Get(*n)) {
    char *pEnd = nullptr;
    long long parsed = std::strtoll(s->c_str(), &pEnd, 10);
    if (pEnd && *pEnd == '\0' && !s->empty() && parsed >= INT32_MIN &&
        parsed <= INT32_MAX)
      v = static_cast<int32_t>(parsed);
  }
  return Put(c, fn_name, out, v) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_setting_set_i32(wasm_exec_env_t env, uint32_t name,
                                     uint32_t nameN, uint32_t value) {
  GTASAMF_ENTER("setting_set_i32");
  auto n = SettingName(c, fn_name, name, nameN);
  if (!n)
    return HOST_E_ARG;
  if (n->empty())
    return HOST_E_ARG;
  return SettingStatus(S(c).Set(*n, std::to_string(AsI32(value))));
}

int32_t gtasamf_host_setting_get_f32(wasm_exec_env_t env, uint32_t name,
                                     uint32_t nameN, float def, uint32_t out) {
  GTASAMF_ENTER("setting_get_f32");
  auto n = SettingName(c, fn_name, name, nameN);
  if (!n || !Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  if (n->empty())
    return HOST_E_ARG;
  float v = def;
  if (auto s = S(c).Get(*n)) {
    std::istringstream in(*s);
    in.imbue(std::locale::classic());
    float parsed;
    if (in >> parsed && in.eof() && std::isfinite(parsed))
      v = parsed;
  }
  return Put(c, fn_name, out, v) ? HOST_OK : HOST_E_ARG;
}

int32_t gtasamf_host_setting_set_f32(wasm_exec_env_t env, uint32_t name,
                                     uint32_t nameN, float value) {
  GTASAMF_ENTER("setting_set_f32");
  auto n = SettingName(c, fn_name, name, nameN);
  if (!n)
    return HOST_E_ARG;
  if (n->empty() || !std::isfinite(value))
    return HOST_E_ARG;
  std::ostringstream o;
  o.imbue(std::locale::classic());
  o.precision(9);
  o << value;
  return SettingStatus(S(c).Set(*n, o.str()));
}

int32_t gtasamf_host_setting_get_str(wasm_exec_env_t env, uint32_t name,
                                     uint32_t nameN, uint32_t def,
                                     uint32_t defN, uint32_t out, uint32_t outN,
                                     uint32_t outLen) {
  GTASAMF_ENTER("setting_get_str");
  auto n = SettingName(c, fn_name, name, nameN);
  auto d = Text(c, fn_name, def, defN);
  if (!n || !d)
    return HOST_E_ARG;
  uint8_t *pBuf = Mem(c, fn_name, out, outN);
  if (!pBuf || !Mem(c, fn_name, outLen, 4))
    return HOST_E_ARG;
  if (n->empty())
    return HOST_E_ARG;
  std::string v = S(c).Get(*n).value_or(*d);
  // a mod's buffer, with its length given apart (HOST_E_LIMIT when it's cut):
  // no terminator NOLINTNEXTLINE(bugprone-not-null-terminated-result)
  std::memcpy(pBuf, v.data(), std::min<size_t>(v.size(), outN));
  Put(c, fn_name, outLen, static_cast<int32_t>(v.size()));
  return v.size() <= outN ? HOST_OK : HOST_E_LIMIT;
}

int32_t gtasamf_host_setting_set_str(wasm_exec_env_t env, uint32_t name,
                                     uint32_t nameN, uint32_t value,
                                     uint32_t valueN) {
  GTASAMF_ENTER("setting_set_str");
  auto n = SettingName(c, fn_name, name, nameN);
  auto v = n ? Text(c, fn_name, value, valueN) : std::nullopt;
  if (!n || !v)
    return HOST_E_ARG;
  if (n->empty())
    return HOST_E_ARG;
  return SettingStatus(S(c).Set(*n, *v));
}

// --- saved data ---

namespace {
CDataResult ReadSaved(CModContext *pC) {
  auto now = static_cast<uint64_t>(std::time(nullptr));
  CDataResult r = ReadData(M(pC).Config().m_Paths.DataFile(IdOf(pC)), now);
  if (r.m_Status == DATA_READ_DAMAGED)
    ModLog(*pC, 2,
           "gtasamf: the saved data was damaged and has been put aside" +
               (r.m_Moved ? " (" + r.m_Moved->filename().string() + ")"
                          : std::string()));
  return r;
}
} // namespace

int32_t gtasamf_host_data_size(wasm_exec_env_t env, uint32_t out) {
  GTASAMF_ENTER("data_size");
  if (!Mem(c, fn_name, out, 4))
    return HOST_E_ARG;
  CDataResult r = ReadSaved(c);
  return Put(c, fn_name, out, static_cast<int32_t>(r.m_Bytes.size()))
             ? HOST_OK
             : HOST_E_ARG;
}

int32_t gtasamf_host_data_read(wasm_exec_env_t env, uint32_t buffer,
                               uint32_t bufferN, uint32_t outRead) {
  GTASAMF_ENTER("data_read");
  uint8_t *pBuf = Mem(c, fn_name, buffer, bufferN);
  if (!pBuf || !Mem(c, fn_name, outRead, 4))
    return HOST_E_ARG;
  CDataResult r = ReadSaved(c);
  size_t n = std::min<size_t>(r.m_Bytes.size(), bufferN);
  // a mod's buffer, with its length given apart (HOST_E_LIMIT when it's cut):
  // no terminator NOLINTNEXTLINE(bugprone-not-null-terminated-result)
  std::memcpy(pBuf, r.m_Bytes.data(), n);
  Put(c, fn_name, outRead, static_cast<int32_t>(n));
  return r.m_Bytes.size() <= bufferN ? HOST_OK : HOST_E_LIMIT;
}

int32_t gtasamf_host_data_write(wasm_exec_env_t env, uint32_t data,
                                uint32_t dataN) {
  GTASAMF_ENTER("data_write");
  if (dataN > MAX_SAVED_DATA)
    return HOST_E_ARG;
  uint8_t *p_ = Mem(c, fn_name, data, dataN);
  if (!p_)
    return HOST_E_ARG;
  return WriteData(M(c).Config().m_Paths.DataFile(IdOf(c)),
                   std::string_view(reinterpret_cast<char *>(p_), dataN))
             ? HOST_OK
             : HOST_E_IO;
}

// --- debug entries (shown by the debug menu, task T055) ---

namespace {
int32_t AddDebug(CModContext *pC, const char *pFn, uint32_t name,
                 uint32_t nameN, CDebugEntry e, uint32_t varLen) {
  auto n = Text(pC, pFn, name, nameN);
  if (!n)
    return HOST_E_ARG;
  if (e.m_Kind != DEBUG_KIND_ACTION && !Mem(pC, pFn, e.m_nOffset, varLen))
    return HOST_E_ARG;
  if (n->empty() || n->size() > MAX_DEBUG_NAME)
    return HOST_E_ARG;
  e.m_Name = std::move(*n);
  if (e.m_Kind != DEBUG_KIND_ACTION)
    e.m_nCapacity = varLen; // what the debug menu may read and write
  return M(pC).DebugEntries().Create(pC->m_Owner, std::move(e)) ? HOST_OK
                                                                : HOST_E_LIMIT;
}
} // namespace

int32_t gtasamf_host_debug_i32(wasm_exec_env_t env, uint32_t name,
                               uint32_t nameN, uint32_t var, uint32_t min,
                               uint32_t max) {
  GTASAMF_ENTER("debug_i32");
  if (AsI32(min) > AsI32(max))
    return HOST_E_ARG;
  CDebugEntry e;
  e.m_Kind = DEBUG_KIND_I32;
  e.m_nOffset = var;
  e.m_nImin = AsI32(min);
  e.m_nImax = AsI32(max);
  return AddDebug(c, fn_name, name, nameN, e, 4);
}

int32_t gtasamf_host_debug_f32(wasm_exec_env_t env, uint32_t name,
                               uint32_t nameN, uint32_t var, float min,
                               float max) {
  GTASAMF_ENTER("debug_f32");
  if (!std::isfinite(min) || !std::isfinite(max) || min > max)
    return HOST_E_ARG;
  CDebugEntry e;
  e.m_Kind = DEBUG_KIND_F32;
  e.m_nOffset = var;
  e.m_fFmin = min;
  e.m_fFmax = max;
  return AddDebug(c, fn_name, name, nameN, e, 4);
}

int32_t gtasamf_host_debug_bool(wasm_exec_env_t env, uint32_t name,
                                uint32_t nameN, uint32_t var) {
  GTASAMF_ENTER("debug_bool");
  CDebugEntry e;
  e.m_Kind = DEBUG_KIND_BOOL;
  e.m_nOffset = var;
  return AddDebug(c, fn_name, name, nameN, e, 4);
}

int32_t gtasamf_host_debug_text(wasm_exec_env_t env, uint32_t name,
                                uint32_t nameN, uint32_t buffer,
                                uint32_t capacity) {
  GTASAMF_ENTER("debug_text");
  if (capacity < 1 || capacity > MAX_DEBUG_TEXT)
    return HOST_E_ARG;
  CDebugEntry e;
  e.m_Kind = DEBUG_KIND_TEXT;
  e.m_nOffset = buffer;
  e.m_nCapacity = capacity;
  return AddDebug(c, fn_name, name, nameN, e, capacity);
}

int32_t gtasamf_host_debug_action(wasm_exec_env_t env, uint32_t name,
                                  uint32_t nameN, uint32_t id) {
  GTASAMF_ENTER("debug_action");
  CDebugEntry e;
  e.m_Kind = DEBUG_KIND_ACTION;
  e.m_nAction = AsI32(id);
  return AddDebug(c, fn_name, name, nameN, e, 0);
}

} // namespace gtasamf::mods

// --- gtasamf_rt: the language runtimes' access to their mod's scripts
// (research R14, T027) --- Only gtasamf's own runtime modules import these:
// check_mod rejects any import outside "gtasamf" from a compiled mod, and a
// script mod's packed module has no code at all.

namespace gtasamf::mods {
namespace {

const std::vector<CScriptFile> *FilesOf(CModContext *pC) {
  return pC && pC->m_pRecord ? &pC->m_pRecord->m_Manifest.m_Files : nullptr;
}

int32_t rt_file_count(wasm_exec_env_t pEnv) {
  auto *pF = FilesOf(ctx_of(pEnv));
  return pF ? static_cast<int32_t>(pF->size()) : 0;
}

int32_t rt_file_info(wasm_exec_env_t pEnv, int32_t index, uint32_t name,
                     uint32_t cap, uint32_t nameLen, uint32_t size) {
  CModContext *pC = ctx_of(pEnv);
  auto *pF = FilesOf(pC);
  if (!pF)
    return HOST_E_ARG;
  uint8_t *pBuf = Mem(pC, "gtasamf_rt.file_info", name, cap);
  if (!pBuf || !Mem(pC, "gtasamf_rt.file_info", nameLen, 4) ||
      !Mem(pC, "gtasamf_rt.file_info", size, 4))
    return HOST_E_ARG;
  if (index < 0 || static_cast<size_t>(index) >= pF->size())
    return HOST_E_NOT_FOUND;
  const CScriptFile &s = (*pF)[static_cast<size_t>(index)];
  // a mod's buffer, with its length given apart (HOST_E_LIMIT when it's cut):
  // no terminator NOLINTNEXTLINE(bugprone-not-null-terminated-result)
  std::memcpy(pBuf, s.m_Path.data(), std::min<size_t>(s.m_Path.size(), cap));
  Put(pC, "gtasamf_rt.file_info", nameLen,
      static_cast<int32_t>(s.m_Path.size()));
  Put(pC, "gtasamf_rt.file_info", size, static_cast<int32_t>(s.m_Bytes.size()));
  return HOST_OK;
}

int32_t rt_file_read(wasm_exec_env_t pEnv, int32_t index, uint32_t buffer,
                     uint32_t cap) {
  CModContext *pC = ctx_of(pEnv);
  auto *pF = FilesOf(pC);
  if (!pF)
    return HOST_E_ARG;
  uint8_t *pBuf = Mem(pC, "gtasamf_rt.file_read", buffer, cap);
  if (!pBuf)
    return HOST_E_ARG;
  if (index < 0 || static_cast<size_t>(index) >= pF->size())
    return HOST_E_NOT_FOUND;
  const std::string &b = (*pF)[static_cast<size_t>(index)].m_Bytes;
  size_t n = std::min<size_t>(b.size(), cap);
  // a mod's buffer, with its length given apart (HOST_E_LIMIT when it's cut):
  // no terminator NOLINTNEXTLINE(bugprone-not-null-terminated-result)
  std::memcpy(pBuf, b.data(), n);
  return static_cast<int32_t>(n);
}

int32_t rt_entry(wasm_exec_env_t pEnv, uint32_t buffer, uint32_t cap) {
  CModContext *pC = ctx_of(pEnv);
  if (!pC || !pC->m_pRecord)
    return HOST_E_ARG;
  uint8_t *pBuf = Mem(pC, "gtasamf_rt.entry", buffer, cap);
  if (!pBuf)
    return HOST_E_ARG;
  const std::string &e = pC->m_pRecord->m_Manifest.m_Entry;
  // a mod's buffer, with its length given apart (HOST_E_LIMIT when it's cut):
  // no terminator NOLINTNEXTLINE(bugprone-not-null-terminated-result)
  std::memcpy(pBuf, e.data(), std::min<size_t>(e.size(), cap));
  return static_cast<int32_t>(e.size());
}

// A script error that escaped: the mod faults with the runtime's message
// (MOD_FAULT fault="...").
void rt_fail(wasm_exec_env_t pEnv, uint32_t msg, uint32_t len) {
  CModContext *pC = ctx_of(pEnv);
  if (!pC || !pC->m_pManager)
    return;
  len = std::min<uint32_t>(len, static_cast<uint32_t>(MAX_LOG_LINE));
  uint8_t *p_ = pC->m_pInstance->Native(msg, len);
  std::string what = p_ ? std::string(reinterpret_cast<const char *>(p_), len)
                        : std::string("script error");
  for (char &ch : what)
    if (ch == '\n' || ch == '\r' || ch == '\t')
      ch = ' ';
  pC->m_pManager->FaultInCall(*pC, pC->m_pCurrent ? pC->m_pCurrent : "script",
                              what);
}

// --- the game values, for the script runtimes' gtasamf.game (spec 007,
// contracts/bindings.md) --- Names are gtasamf's spellings (`weapon_types`,
// `ak47`). No game access: valid in every phase.

// A set or entry name from the mod's memory, or nothing
// (and the mod has faulted if the pointer was bad).
std::optional<std::string_view> RtName(CModContext *pC, const char *pFn,
                                       uint32_t ptr, uint32_t len) {
  uint8_t *p_ = Mem(pC, pFn, ptr, len);
  if (!p_)
    return std::nullopt;
  return std::string_view(reinterpret_cast<const char *>(p_), len);
}

// The value of set.name into out_value: OK or E_NOT_FOUND. An empty name asks
// whether the set exists, and gives its entry count.
int32_t rt_game_value(wasm_exec_env_t pEnv, uint32_t set, uint32_t setLen,
                      uint32_t name, uint32_t nameLen, uint32_t outValue) {
  CModContext *pC = ctx_of(pEnv);
  if (!pC)
    return HOST_E_ARG;
  auto s = RtName(pC, "gtasamf_rt.game_value", set, setLen);
  if (!s)
    return HOST_E_ARG;
  auto n = RtName(pC, "gtasamf_rt.game_value", name, nameLen);
  if (!n || !Mem(pC, "gtasamf_rt.game_value", outValue, 4))
    return HOST_E_ARG;
  if (n->empty()) {
    if (!game_values::HasSet(*s))
      return HOST_E_NOT_FOUND;
    Put(pC, "gtasamf_rt.game_value", outValue,
        static_cast<int32_t>(game_values::Count(*s)));
    return HOST_OK;
  }
  auto v = game_values::Find(*s, *n);
  if (!v)
    return HOST_E_NOT_FOUND;
  Put(pC, "gtasamf_rt.game_value", outValue, *v);
  return HOST_OK;
}

// Writes a name into the mod's buffer (as much as fits) and its full length
// into out_len.
bool RtPutName(CModContext *pC, const char *pFn, std::string_view text,
               uint8_t *pBuf, uint32_t cap, uint32_t outLen) {
  std::memcpy(pBuf, text.data(), std::min<size_t>(text.size(), cap));
  return Put(pC, pFn, outLen, static_cast<int32_t>(text.size()));
}

// The index-th entry of set, in the game's order: its name and value. OK or
// E_NOT_FOUND.
int32_t rt_game_entry(wasm_exec_env_t pEnv, uint32_t set, uint32_t setLen,
                      int32_t index, uint32_t name, uint32_t cap,
                      uint32_t outLen, uint32_t outValue) {
  CModContext *pC = ctx_of(pEnv);
  if (!pC)
    return HOST_E_ARG;
  const char *pFn = "gtasamf_rt.game_entry";
  auto s = RtName(pC, pFn, set, setLen);
  if (!s)
    return HOST_E_ARG;
  uint8_t *pBuf = Mem(pC, pFn, name, cap);
  if (!pBuf || !Mem(pC, pFn, outLen, 4) || !Mem(pC, pFn, outValue, 4))
    return HOST_E_ARG;
  if (index < 0)
    return HOST_E_NOT_FOUND;
  auto e = game_values::EntryAt(*s, static_cast<uint32_t>(index));
  if (!e)
    return HOST_E_NOT_FOUND;
  RtPutName(pC, pFn, e->m_Name, pBuf, cap, outLen);
  Put(pC, pFn, outValue, e->m_nValue);
  return HOST_OK;
}

// The first name set gives value (aliases come after it). OK or E_NOT_FOUND.
int32_t rt_game_name(wasm_exec_env_t pEnv, uint32_t set, uint32_t setLen,
                     int32_t value, uint32_t name, uint32_t cap,
                     uint32_t outLen) {
  CModContext *pC = ctx_of(pEnv);
  if (!pC)
    return HOST_E_ARG;
  const char *pFn = "gtasamf_rt.game_name";
  auto s = RtName(pC, pFn, set, setLen);
  if (!s)
    return HOST_E_ARG;
  uint8_t *pBuf = Mem(pC, pFn, name, cap);
  if (!pBuf || !Mem(pC, pFn, outLen, 4))
    return HOST_E_ARG;
  auto n = game_values::NameOf(*s, value);
  if (!n)
    return HOST_E_NOT_FOUND;
  RtPutName(pC, pFn, *n, pBuf, cap, outLen);
  return HOST_OK;
}

CNativeFunction g_rt_natives[] = {
    {"file_count", RawNative<&rt_file_count>(), "()i", nullptr},
    {"file_info", RawNative<&rt_file_info>(), "(iiiii)i", nullptr},
    {"file_read", RawNative<&rt_file_read>(), "(iii)i", nullptr},
    {"entry", RawNative<&rt_entry>(), "(ii)i", nullptr},
    {"fail", RawNative<&rt_fail>(), "(ii)", nullptr},
    {"game_value", RawNative<&rt_game_value>(), "(iiiii)i", nullptr},
    {"game_entry", RawNative<&rt_game_entry>(), "(iiiiiii)i", nullptr},
    {"game_name", RawNative<&rt_game_name>(), "(iiiiii)i", nullptr},
};

} // namespace

bool RegisterRuntimeApi(CRuntime &rt) {
  return rt.RegisterNatives("gtasamf_rt", g_rt_natives,
                            sizeof g_rt_natives / sizeof g_rt_natives[0]);
}

} // namespace gtasamf::mods
