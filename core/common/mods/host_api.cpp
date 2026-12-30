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

const char *phase_name(Phase p) {
  switch (p) {
  case PhaseLoading:
    return "loading";
  case PhaseMenu:
    return "menu";
  case PhaseGame:
    return "game";
  case PhaseUnloading:
    return "unloading";
  }
  return "?";
}

// --- the generated table ---

#define GTASAMF_HOST_DECLARE
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_DECLARE

namespace {

struct EntryInfo {
  const char *name;
  const char *signature;
  std::uint32_t phases;
  int capability;
};

constexpr EntryInfo kInfo[] = {
#define GTASAMF_HOST_ENTRY(n, fn, sig, ph, cap) {n, sig, ph, cap},
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_ENTRY
};
constexpr std::size_t kCount = sizeof kInfo / sizeof kInfo[0];

NativeFunction g_natives[] = {
#define GTASAMF_HOST_ENTRY(n, fn, sig, ph, cap) {n, nullptr, sig, nullptr},
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_ENTRY
};

void fill_natives() {
  std::size_t i = 0;
#define GTASAMF_HOST_ENTRY(n, f, sig, ph, cap)                                 \
  g_natives[i++].fn = raw_native<&f>();
#include "common/mods/host_api_table.inc"
#undef GTASAMF_HOST_ENTRY
}

constexpr bool same(const char *a, const char *b) {
  while (*a && *a == *b)
    ++a, ++b;
  return *a == *b;
}
constexpr int index_of(const char *name) {
  for (std::size_t i = 0; i < kCount; ++i)
    if (same(kInfo[i].name, name))
      return static_cast<int>(i);
  return -1;
}

ModContext *ctx_of(wasm_exec_env_t env) {
  return static_cast<ModContext *>(Runtime::context_of(env));
}

// phase, then capability
std::int32_t gate(ModContext *c, int index) {
  if (!c || !c->manager || index < 0)
    return kEArg;
  const EntryInfo &e = kInfo[index];
  if (!(e.phases & c->phase))
    return kEPhase;
  if (e.capability &&
      !c->manager->backend().available(static_cast<Capability>(e.capability)))
    return kEUnavailable;
  return kOk;
}

// Every function starts with this: the context, the phase and the capability.
#define GTASAMF_ENTER(nm)                                                      \
  static constexpr int kIndex = index_of(nm);                                  \
  static_assert(kIndex >= 0, "not in the host interface: " nm);                \
  ModContext *c = ctx_of(env);                                                 \
  if (c)                                                                       \
    c->host_fn = "gtasamf_" nm;                                                \
  if (std::int32_t gated = gate(c, kIndex); gated != kOk)                      \
    return gated;                                                              \
  const char *const fn_name = "gtasamf_" nm;                                   \
  (void)fn_name

// The mod's memory at [ptr, ptr+len), or nullptr after faulting the mod (a
// fatal argument).
std::uint8_t *mem(ModContext *c, const char *fn, std::uint32_t ptr,
                  std::uint32_t len) {
  std::uint8_t *p = c->instance->native(ptr, len);
  if (!p && len == 0 && c->instance->valid(ptr, 0)) {
    static std::uint8_t empty;
    return &empty;
  }
  if (!p)
    c->manager->fault_in_call(
        *c, fn,
        "argument outside the mod's memory (ptr=" + std::to_string(ptr) +
            " len=" + std::to_string(len) + ")");
  return p;
}

template <typename T>
bool put(ModContext *c, const char *fn, std::uint32_t ptr, const T &v) {
  std::uint8_t *p = mem(c, fn, ptr, sizeof(T));
  if (!p)
    return false;
  std::memcpy(p, &v, sizeof(T));
  return true;
}

template <typename T>
bool get(ModContext *c, const char *fn, std::uint32_t ptr, T &v) {
  std::uint8_t *p = mem(c, fn, ptr, sizeof(T));
  if (!p)
    return false;
  std::memcpy(&v, p, sizeof(T));
  return true;
}

std::optional<std::string> text(ModContext *c, const char *fn,
                                std::uint32_t ptr, std::uint32_t len) {
  std::uint8_t *p = mem(c, fn, ptr, len);
  if (!p)
    return std::nullopt;
  return std::string(reinterpret_cast<const char *>(p), len);
}

std::int32_t as_i32(std::uint32_t v) { return static_cast<std::int32_t>(v); }

struct GuestVec3 {
  float x, y, z;
};
static_assert(sizeof(GuestVec3) == 12);
struct GuestZoneInfo {
  float centre_x, centre_y;
  std::int32_t owner;
  std::uint8_t densities[10];
  std::uint8_t reserved[2];
};
static_assert(sizeof(GuestZoneInfo) == 24);
struct GuestCollectible {
  GuestVec3 position;
  std::int32_t collected;
};
static_assert(sizeof(GuestCollectible) == 16);
struct GuestPageItem {
  std::int32_t kind, texture, text, text_len;
};
static_assert(sizeof(GuestPageItem) == 16);

bool finite(const GuestVec3 &v) {
  return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

ModManager &M(ModContext *c) { return *c->manager; }
GameBackend &B(ModContext *c) { return c->manager->backend(); }
Settings &S(ModContext *c) { return c->record->settings; }
const std::string &id_of(ModContext *c) { return c->record->id; }

std::int32_t setting_status(Settings::Set s) {
  switch (s) {
  case Settings::Set::Ok:
    return kOk;
  case Settings::Set::BadName:
    return kEArg;
  case Settings::Set::TooLong:
    return kEArg;
  case Settings::Set::TooMany:
    return kELimit;
  }
  return kEArg;
}

} // namespace

// --- the interface's lists ---

std::optional<std::string> host_signature(std::string_view name) {
  for (const EntryInfo &e : kInfo)
    if (name == e.name)
      return std::string(e.signature);
  return std::nullopt;
}

namespace {

// A host function threw or faulted natively while serving a mod (T038): that
// mod's fault.
void on_native_fault(void *env, int kind, unsigned long code) {
  ModContext *c = ctx_of(static_cast<wasm_exec_env_t>(env));
  char what[96];
  if (kind == 1)
    std::snprintf(what, sizeof what, "the host function threw an exception");
  else
    std::snprintf(what, sizeof what,
                  "the host function faulted natively (code 0x%08lx)", code);
  if (c && c->magic == ModContext::kMagic && c->manager)
    c->manager->fault_in_call(*c, c->host_fn ? c->host_fn : "a host function",
                              what);
  else if (Instance *inst = Runtime::instance_of(env))
    inst->terminate(what);
}

} // namespace

bool register_host_api(Runtime &rt) {
  set_native_fault_handler(&on_native_fault);
  static bool filled = (fill_natives(), true);
  (void)filled;
  return rt.register_natives("gtasamf", g_natives, kCount);
}

// --- logging ---

void mod_log(ModContext &ctx, std::int32_t level, std::string_view line) {
  std::int64_t now = ctx.manager->now_ms();
  if (now - ctx.log_window_ms >= 1000) {
    if (ctx.log_dropped)
      ctx.manager->log(LogLevel::Warn, "MOD_LOG",
                       "id=" + ctx.record->id + " (" +
                           std::to_string(ctx.log_dropped) +
                           " lines dropped: more than 100 a second)");
    ctx.log_window_ms = now;
    ctx.log_lines = 0;
    ctx.log_dropped = 0;
  }
  if (++ctx.log_lines > kLogLinesPerSecond) {
    ++ctx.log_dropped;
    return;
  }
  std::string t(line.substr(0, kMaxLogLine));
  for (char &ch : t)
    if (ch == '\r' || ch == '\n')
      ch = ' ';
  LogLevel l = level <= 0   ? LogLevel::Debug
               : level == 1 ? LogLevel::Info
               : level == 2 ? LogLevel::Warn
                            : LogLevel::Error;
  ctx.manager->log(l, "MOD_LOG", "id=" + ctx.record->id + " " + t);
}

void ModContext::write_line(int fd, std::string_view line) {
  mod_log(*this, fd == 2 ? 2 : 1, line);
}

// --- core ---

std::int32_t gtasamf_host_api_version(wasm_exec_env_t env) {
  GTASAMF_ENTER("api_version");
  return (GTASAMF_HOST_API_MAJOR << 16) | GTASAMF_HOST_API_MINOR;
}

std::int32_t gtasamf_host_capability(wasm_exec_env_t env, std::uint32_t id) {
  GTASAMF_ENTER("capability");
  std::int32_t i = as_i32(id);
  if (i < 1 || i > kCapabilityCount)
    return 0;
  return B(c).available(static_cast<Capability>(i)) ? 1 : 0;
}

std::int32_t gtasamf_host_log(wasm_exec_env_t env, std::uint32_t level,
                              std::uint32_t ptr, std::uint32_t len) {
  GTASAMF_ENTER("log");
  auto t = text(c, fn_name, ptr, len);
  if (!t)
    return kEArg;
  if (as_i32(level) < 0 || as_i32(level) > 3)
    return kEArg;
  mod_log(*c, as_i32(level), *t);
  return kOk;
}

std::int32_t gtasamf_host_game_time_ms(wasm_exec_env_t env, std::uint32_t out) {
  GTASAMF_ENTER("game_time_ms");
  return put(c, fn_name, out, B(c).game_time_ms()) ? kOk : kEArg;
}

std::int32_t gtasamf_host_frame_counter(wasm_exec_env_t env,
                                        std::uint32_t out) {
  GTASAMF_ENTER("frame_counter");
  return put(c, fn_name, out, B(c).frame_counter()) ? kOk : kEArg;
}

std::int32_t gtasamf_host_game_running(wasm_exec_env_t env) {
  GTASAMF_ENTER("game_running");
  return B(c).game_running() ? 1 : 0;
}

// --- player ---

std::int32_t gtasamf_host_player_position(wasm_exec_env_t env,
                                          std::uint32_t out) {
  GTASAMF_ENTER("player_position");
  if (!mem(c, fn_name, out, sizeof(GuestVec3)))
    return kEArg;
  auto p = B(c).player_position();
  if (!p)
    return kENotFound;
  return put(c, fn_name, out, GuestVec3{p->x, p->y, p->z}) ? kOk : kEArg;
}

namespace {
template <typename T, typename F>
std::int32_t player_value(ModContext *c, const char *fn, std::uint32_t out,
                          F pick) {
  if (!mem(c, fn, out, sizeof(T)))
    return kEArg;
  auto s = B(c).player_status();
  if (!s)
    return kENotFound;
  return put(c, fn, out, static_cast<T>(pick(*s))) ? kOk : kEArg;
}
} // namespace

std::int32_t gtasamf_host_player_health(wasm_exec_env_t env,
                                        std::uint32_t out) {
  GTASAMF_ENTER("player_health");
  return player_value<float>(c, fn_name, out,
                             [](const PlayerStatus &s) { return s.health; });
}

std::int32_t gtasamf_host_player_armour(wasm_exec_env_t env,
                                        std::uint32_t out) {
  GTASAMF_ENTER("player_armour");
  return player_value<float>(c, fn_name, out,
                             [](const PlayerStatus &s) { return s.armour; });
}

std::int32_t gtasamf_host_player_money(wasm_exec_env_t env, std::uint32_t out) {
  GTASAMF_ENTER("player_money");
  return player_value<std::int32_t>(
      c, fn_name, out, [](const PlayerStatus &s) { return s.money; });
}

std::int32_t gtasamf_host_player_wanted_level(wasm_exec_env_t env,
                                              std::uint32_t out) {
  GTASAMF_ENTER("player_wanted_level");
  return player_value<std::int32_t>(
      c, fn_name, out, [](const PlayerStatus &s) { return s.wanted; });
}

std::int32_t gtasamf_host_player_in_vehicle(wasm_exec_env_t env,
                                            std::uint32_t out) {
  GTASAMF_ENTER("player_in_vehicle");
  if (!mem(c, fn_name, out, 4))
    return kEArg;
  auto v = B(c).player_vehicle_model();
  if (!v)
    return kENotFound;
  return put(c, fn_name, out, *v) ? kOk : kEArg;
}

// --- script globals, stats ---

std::int32_t gtasamf_host_script_global_i32(wasm_exec_env_t env,
                                            std::uint32_t index,
                                            std::uint32_t out) {
  GTASAMF_ENTER("script_global_i32");
  if (!mem(c, fn_name, out, 4))
    return kEArg;
  if (as_i32(index) < 0)
    return kEArg;
  auto v = B(c).script_global(as_i32(index));
  if (!v)
    return kENotFound;
  return put(c, fn_name, out, *v) ? kOk : kEArg;
}

std::int32_t gtasamf_host_script_global_f32(wasm_exec_env_t env,
                                            std::uint32_t index,
                                            std::uint32_t out) {
  GTASAMF_ENTER("script_global_f32");
  if (!mem(c, fn_name, out, 4))
    return kEArg;
  if (as_i32(index) < 0)
    return kEArg;
  auto v = B(c).script_global(as_i32(index));
  if (!v)
    return kENotFound;
  float f;
  std::memcpy(&f, &*v, 4); // the same 4-byte slot, read as a float
  return put(c, fn_name, out, f) ? kOk : kEArg;
}

std::int32_t gtasamf_host_stat_get(wasm_exec_env_t env, std::uint32_t id,
                                   std::uint32_t out) {
  GTASAMF_ENTER("stat_get");
  if (!mem(c, fn_name, out, 4))
    return kEArg;
  auto v = B(c).stat(as_i32(id));
  if (!v)
    return kENotFound;
  return put(c, fn_name, out, *v) ? kOk : kEArg;
}

// --- gangs ---

std::int32_t gtasamf_host_zone_count(wasm_exec_env_t env, std::uint32_t out) {
  GTASAMF_ENTER("zone_count");
  return put(c, fn_name, out, B(c).zone_count()) ? kOk : kEArg;
}

std::int32_t gtasamf_host_zone_get(wasm_exec_env_t env, std::uint32_t zone,
                                   std::uint32_t out) {
  GTASAMF_ENTER("zone_get");
  if (!mem(c, fn_name, out, sizeof(GuestZoneInfo)))
    return kEArg;
  auto z = B(c).zone(as_i32(zone));
  if (!z)
    return kENotFound;
  GuestZoneInfo g{};
  g.centre_x = z->centre_x;
  g.centre_y = z->centre_y;
  g.owner = z->owner;
  std::memcpy(g.densities, z->densities.data(), sizeof g.densities);
  return put(c, fn_name, out, g) ? kOk : kEArg;
}

std::int32_t gtasamf_host_gangs_set_fightable(wasm_exec_env_t env,
                                              std::uint32_t gang,
                                              std::uint32_t on) {
  GTASAMF_ENTER("gangs_set_fightable");
  if (as_i32(gang) < 0 || as_i32(gang) >= kGangCount || on > 1)
    return kEArg;
  return M(c).set_policy_fightable(c->owner, as_i32(gang), on != 0);
}

std::int32_t gtasamf_host_gangs_set_defensive_wars_anywhere(wasm_exec_env_t env,
                                                            std::uint32_t on) {
  GTASAMF_ENTER("gangs_set_defensive_wars_anywhere");
  if (on > 1)
    return kEArg;
  return M(c).set_policy_defensive(c->owner, on != 0);
}

std::int32_t gtasamf_host_gangs_set_zone_colour_mode(wasm_exec_env_t env,
                                                     std::uint32_t mode) {
  GTASAMF_ENTER("gangs_set_zone_colour_mode");
  if (mode > 1)
    return kEArg;
  return M(c).set_policy_colour(c->owner, as_i32(mode));
}

// --- collectibles ---

std::int32_t gtasamf_host_collectible_count(wasm_exec_env_t env,
                                            std::uint32_t kind,
                                            std::uint32_t out) {
  GTASAMF_ENTER("collectible_count");
  if (!mem(c, fn_name, out, 4))
    return kEArg;
  if (as_i32(kind) < 0 || as_i32(kind) >= kCollectibleKinds)
    return kEArg;
  return put(c, fn_name, out,
             B(c).collectible_count(static_cast<CollectibleKind>(kind)))
             ? kOk
             : kEArg;
}

std::int32_t gtasamf_host_collectible_get(wasm_exec_env_t env,
                                          std::uint32_t kind,
                                          std::uint32_t index,
                                          std::uint32_t out) {
  GTASAMF_ENTER("collectible_get");
  if (!mem(c, fn_name, out, sizeof(GuestCollectible)))
    return kEArg;
  if (as_i32(kind) < 0 || as_i32(kind) >= kCollectibleKinds)
    return kEArg;
  auto v = B(c).collectible(static_cast<CollectibleKind>(kind), as_i32(index));
  if (!v)
    return kENotFound;
  GuestCollectible g{{v->position.x, v->position.y, v->position.z},
                     v->collected ? 1 : 0};
  return put(c, fn_name, out, g) ? kOk : kEArg;
}

// --- blips ---

std::int32_t gtasamf_host_blip_add(wasm_exec_env_t env, std::uint32_t position,
                                   std::uint32_t icon, std::uint32_t rgba,
                                   std::uint32_t out) {
  GTASAMF_ENTER("blip_add");
  GuestVec3 p;
  if (!get(c, fn_name, position, p) || !mem(c, fn_name, out, 4))
    return kEArg;
  if (!finite(p) || icon > 5)
    return kEArg;
  if (M(c).blips().count(c->owner) >= kMaxBlips)
    return kELimit;
  auto game = B(c).blip_add({p.x, p.y, p.z}, as_i32(icon), rgba);
  if (!game)
    return kEUnavailable;
  auto h = M(c).blips().create(c->owner, *game);
  if (!h) {
    B(c).blip_remove(*game);
    return kELimit;
  }
  return put(c, fn_name, out, *h) ? kOk : kEArg;
}

std::int32_t gtasamf_host_blip_move(wasm_exec_env_t env, std::uint32_t blip,
                                    std::uint32_t position) {
  GTASAMF_ENTER("blip_move");
  GuestVec3 p;
  if (!get(c, fn_name, position, p))
    return kEArg;
  std::int32_t *game = M(c).blips().get(c->owner, as_i32(blip));
  if (!game)
    return kEHandle;
  if (!finite(p))
    return kEArg;
  B(c).blip_move(*game, {p.x, p.y, p.z});
  return kOk;
}

std::int32_t gtasamf_host_blip_set_always_visible(wasm_exec_env_t env,
                                                  std::uint32_t blip,
                                                  std::uint32_t on) {
  GTASAMF_ENTER("blip_set_always_visible");
  std::int32_t *game = M(c).blips().get(c->owner, as_i32(blip));
  if (!game)
    return kEHandle;
  if (on > 1)
    return kEArg;
  B(c).blip_always_visible(*game, on != 0);
  return kOk;
}

std::int32_t gtasamf_host_blip_remove(wasm_exec_env_t env, std::uint32_t blip) {
  GTASAMF_ENTER("blip_remove");
  GameBackend &b = B(c);
  return M(c).blips().remove(c->owner, as_i32(blip),
                             [&](std::int32_t &g) { b.blip_remove(g); })
             ? kOk
             : kEHandle;
}

// --- notify ---

std::int32_t gtasamf_host_notify(wasm_exec_env_t env, std::uint32_t ptr,
                                 std::uint32_t len, std::uint32_t texture,
                                 float seconds) {
  GTASAMF_ENTER("notify");
  auto t = text(c, fn_name, ptr, len);
  if (!t)
    return kEArg;
  if (t->size() > kMaxNotifyText || !(seconds >= 1.0f && seconds <= 10.0f))
    return kEArg;
  if (texture != 0 && !M(c).textures().get(c->owner, as_i32(texture)))
    return kEHandle;
  auto &q = M(c).notifications();
  auto mine = std::count_if(q.begin(), q.end(), [&](const Notification &n) {
    return n.owner == c->owner;
  });
  if (static_cast<std::size_t>(mine) >= kMaxNotifications)
    return kELimit;
  q.push_back({c->owner, std::move(*t), as_i32(texture), seconds});
  return kOk;
}

std::int32_t gtasamf_host_help_message(wasm_exec_env_t env, std::uint32_t ptr,
                                       std::uint32_t len) {
  GTASAMF_ENTER("help_message");
  auto t = text(c, fn_name, ptr, len);
  if (!t)
    return kEArg;
  if (t->size() > kMaxNotifyText)
    return kEArg;
  B(c).help_message(*t);
  return kOk;
}

// --- textures ---

std::int32_t gtasamf_host_texture_load(wasm_exec_env_t env, std::uint32_t ptr,
                                       std::uint32_t len, std::uint32_t out) {
  GTASAMF_ENTER("texture_load");
  auto rel = text(c, fn_name, ptr, len);
  if (!rel || !mem(c, fn_name, out, 4))
    return kEArg;
  namespace fs = std::filesystem;
  fs::path r = fs::path(std::u8string(rel->begin(), rel->end()));
  if (rel->empty() || r.is_absolute() || r.has_root_name() ||
      rel->find("..") != std::string::npos)
    return kEArg;
  if (M(c).textures().count(c->owner) >= kMaxTextures)
    return kELimit;
  fs::path file =
      M(c).config().paths.mods_dir / c->record->folder / "assets" / r;
  std::error_code ec;
  if (!fs::is_regular_file(file, ec))
    return kENotFound;
  if (fs::file_size(file, ec) > 16u * 1024 * 1024)
    return kEArg;
  std::ifstream in(file, std::ios::binary);
  std::string bytes((std::istreambuf_iterator<char>(in)), {});
  if (!in && !in.eof())
    return kEIo;
  int w = 0, h = 0, n = 0;
  if (!stbi_info_from_memory(reinterpret_cast<const stbi_uc *>(bytes.data()),
                             static_cast<int>(bytes.size()), &w, &h, &n))
    return kEArg;
  if (w < 1 || h < 1 || w > kMaxTextureSide || h > kMaxTextureSide)
    return kEArg;
  stbi_uc *px =
      stbi_load_from_memory(reinterpret_cast<const stbi_uc *>(bytes.data()),
                            static_cast<int>(bytes.size()), &w, &h, &n, 4);
  if (!px)
    return kEArg;
  Texture tex;
  tex.width = w;
  tex.height = h;
  tex.rgba.assign(px, px + static_cast<std::size_t>(w) *
                               static_cast<std::size_t>(h) * 4);
  stbi_image_free(px);
  auto handle = M(c).textures().create(c->owner, std::move(tex));
  if (!handle)
    return kELimit;
  return put(c, fn_name, out, *handle) ? kOk : kEArg;
}

std::int32_t gtasamf_host_texture_free(wasm_exec_env_t env,
                                       std::uint32_t texture) {
  GTASAMF_ENTER("texture_free");
  return M(c).textures().remove(c->owner, as_i32(texture)) ? kOk : kEHandle;
}

// --- page ---

std::int32_t gtasamf_host_page_create(wasm_exec_env_t env, std::uint32_t ptr,
                                      std::uint32_t len, std::uint32_t out) {
  GTASAMF_ENTER("page_create");
  auto t = text(c, fn_name, ptr, len);
  if (!t || !mem(c, fn_name, out, 4))
    return kEArg;
  if (t->empty() || t->size() > kMaxPageTitle)
    return kEArg;
  Page p;
  p.title = std::move(*t);
  auto h = M(c).pages().create(c->owner, std::move(p));
  if (!h)
    return kELimit;
  return put(c, fn_name, out, *h) ? kOk : kEArg;
}

std::int32_t gtasamf_host_page_set_items(wasm_exec_env_t env,
                                         std::uint32_t page,
                                         std::uint32_t items,
                                         std::uint32_t count) {
  GTASAMF_ENTER("page_set_items");
  if (count > kMaxPageItems)
    return kEArg;
  std::uint8_t *raw =
      mem(c, fn_name, items,
          count * static_cast<std::uint32_t>(sizeof(GuestPageItem)));
  if (!raw)
    return kEArg;
  Page *p = M(c).pages().get(c->owner, as_i32(page));
  if (!p)
    return kEHandle;
  std::vector<PageItem> out;
  for (std::uint32_t i = 0; i < count; ++i) {
    GuestPageItem g;
    std::memcpy(&g, raw + i * sizeof g, sizeof g);
    if (g.kind < 0 || g.kind > 2)
      return kEArg;
    PageItem it;
    it.kind = g.kind;
    if (g.kind != 2) {
      if (g.text_len < 0)
        return kEArg;
      auto t = text(c, fn_name, static_cast<std::uint32_t>(g.text),
                    static_cast<std::uint32_t>(g.text_len));
      if (!t)
        return kEArg;
      if (t->size() > kMaxItemText)
        return kEArg;
      it.text = std::move(*t);
    }
    if (g.kind == 1) {
      if (!M(c).textures().get(c->owner, g.texture))
        return kEHandle;
      it.texture = g.texture;
    }
    out.push_back(std::move(it));
  }
  p->items = std::move(out);
  return kOk;
}

// --- settings ---

namespace {
std::optional<std::string> setting_name(ModContext *c, const char *fn,
                                        std::uint32_t ptr, std::uint32_t len) {
  auto n = text(c, fn, ptr, len);
  if (!n)
    return std::nullopt;
  if (!valid_setting_name(*n))
    return std::string(); // empty: a bad name (kEArg)
  return n;
}
} // namespace

std::int32_t gtasamf_host_setting_get_i32(wasm_exec_env_t env,
                                          std::uint32_t name,
                                          std::uint32_t name_n,
                                          std::uint32_t def,
                                          std::uint32_t out) {
  GTASAMF_ENTER("setting_get_i32");
  auto n = setting_name(c, fn_name, name, name_n);
  if (!n || !mem(c, fn_name, out, 4))
    return kEArg;
  if (n->empty())
    return kEArg;
  std::int32_t v = as_i32(def);
  if (auto s = S(c).get(*n)) {
    char *end = nullptr;
    long long parsed = std::strtoll(s->c_str(), &end, 10);
    if (end && *end == '\0' && !s->empty() && parsed >= INT32_MIN &&
        parsed <= INT32_MAX)
      v = static_cast<std::int32_t>(parsed);
  }
  return put(c, fn_name, out, v) ? kOk : kEArg;
}

std::int32_t gtasamf_host_setting_set_i32(wasm_exec_env_t env,
                                          std::uint32_t name,
                                          std::uint32_t name_n,
                                          std::uint32_t value) {
  GTASAMF_ENTER("setting_set_i32");
  auto n = setting_name(c, fn_name, name, name_n);
  if (!n)
    return kEArg;
  if (n->empty())
    return kEArg;
  return setting_status(S(c).set(*n, std::to_string(as_i32(value))));
}

std::int32_t gtasamf_host_setting_get_f32(wasm_exec_env_t env,
                                          std::uint32_t name,
                                          std::uint32_t name_n, float def,
                                          std::uint32_t out) {
  GTASAMF_ENTER("setting_get_f32");
  auto n = setting_name(c, fn_name, name, name_n);
  if (!n || !mem(c, fn_name, out, 4))
    return kEArg;
  if (n->empty())
    return kEArg;
  float v = def;
  if (auto s = S(c).get(*n)) {
    std::istringstream in(*s);
    in.imbue(std::locale::classic());
    float parsed;
    if (in >> parsed && in.eof() && std::isfinite(parsed))
      v = parsed;
  }
  return put(c, fn_name, out, v) ? kOk : kEArg;
}

std::int32_t gtasamf_host_setting_set_f32(wasm_exec_env_t env,
                                          std::uint32_t name,
                                          std::uint32_t name_n, float value) {
  GTASAMF_ENTER("setting_set_f32");
  auto n = setting_name(c, fn_name, name, name_n);
  if (!n)
    return kEArg;
  if (n->empty() || !std::isfinite(value))
    return kEArg;
  std::ostringstream o;
  o.imbue(std::locale::classic());
  o.precision(9);
  o << value;
  return setting_status(S(c).set(*n, o.str()));
}

std::int32_t
gtasamf_host_setting_get_str(wasm_exec_env_t env, std::uint32_t name,
                             std::uint32_t name_n, std::uint32_t def,
                             std::uint32_t def_n, std::uint32_t out,
                             std::uint32_t out_n, std::uint32_t out_len) {
  GTASAMF_ENTER("setting_get_str");
  auto n = setting_name(c, fn_name, name, name_n);
  auto d = text(c, fn_name, def, def_n);
  std::uint8_t *buf = n && d ? mem(c, fn_name, out, out_n) : nullptr;
  if (!buf || !mem(c, fn_name, out_len, 4))
    return kEArg;
  if (n->empty())
    return kEArg;
  std::string v = S(c).get(*n).value_or(*d);
  std::memcpy(buf, v.data(), std::min<std::size_t>(v.size(), out_n));
  put(c, fn_name, out_len, static_cast<std::int32_t>(v.size()));
  return v.size() <= out_n ? kOk : kELimit;
}

std::int32_t gtasamf_host_setting_set_str(wasm_exec_env_t env,
                                          std::uint32_t name,
                                          std::uint32_t name_n,
                                          std::uint32_t value,
                                          std::uint32_t value_n) {
  GTASAMF_ENTER("setting_set_str");
  auto n = setting_name(c, fn_name, name, name_n);
  auto v = n ? text(c, fn_name, value, value_n) : std::nullopt;
  if (!n || !v)
    return kEArg;
  if (n->empty())
    return kEArg;
  return setting_status(S(c).set(*n, *v));
}

// --- saved data ---

namespace {
DataResult read_saved(ModContext *c) {
  auto now = static_cast<std::uint64_t>(std::time(nullptr));
  DataResult r = read_data(M(c).config().paths.data_file(id_of(c)), now);
  if (r.status == DataRead::Damaged)
    mod_log(*c, 2,
            "gtasamf: the saved data was damaged and has been put aside" +
                (r.moved ? " (" + r.moved->filename().string() + ")"
                         : std::string()));
  return r;
}
} // namespace

std::int32_t gtasamf_host_data_size(wasm_exec_env_t env, std::uint32_t out) {
  GTASAMF_ENTER("data_size");
  if (!mem(c, fn_name, out, 4))
    return kEArg;
  DataResult r = read_saved(c);
  return put(c, fn_name, out, static_cast<std::int32_t>(r.bytes.size()))
             ? kOk
             : kEArg;
}

std::int32_t gtasamf_host_data_read(wasm_exec_env_t env, std::uint32_t buffer,
                                    std::uint32_t buffer_n,
                                    std::uint32_t out_read) {
  GTASAMF_ENTER("data_read");
  std::uint8_t *buf = mem(c, fn_name, buffer, buffer_n);
  if (!buf || !mem(c, fn_name, out_read, 4))
    return kEArg;
  DataResult r = read_saved(c);
  std::size_t n = std::min<std::size_t>(r.bytes.size(), buffer_n);
  std::memcpy(buf, r.bytes.data(), n);
  put(c, fn_name, out_read, static_cast<std::int32_t>(n));
  return r.bytes.size() <= buffer_n ? kOk : kELimit;
}

std::int32_t gtasamf_host_data_write(wasm_exec_env_t env, std::uint32_t data,
                                     std::uint32_t data_n) {
  GTASAMF_ENTER("data_write");
  if (data_n > kMaxSavedData)
    return kEArg;
  std::uint8_t *p = mem(c, fn_name, data, data_n);
  if (!p)
    return kEArg;
  return write_data(M(c).config().paths.data_file(id_of(c)),
                    std::string_view(reinterpret_cast<char *>(p), data_n))
             ? kOk
             : kEIo;
}

// --- debug entries (shown by the debug menu, task T055) ---

namespace {
std::int32_t add_debug(ModContext *c, const char *fn, std::uint32_t name,
                       std::uint32_t name_n, DebugEntry e,
                       std::uint32_t var_len) {
  auto n = text(c, fn, name, name_n);
  if (!n)
    return kEArg;
  if (e.kind != DebugKind::Action && !mem(c, fn, e.offset, var_len))
    return kEArg;
  if (n->empty() || n->size() > kMaxDebugName)
    return kEArg;
  e.name = std::move(*n);
  if (e.kind != DebugKind::Action)
    e.capacity = var_len; // what the debug menu may read and write
  return M(c).debug_entries().create(c->owner, std::move(e)) ? kOk : kELimit;
}
} // namespace

std::int32_t gtasamf_host_debug_i32(wasm_exec_env_t env, std::uint32_t name,
                                    std::uint32_t name_n, std::uint32_t var,
                                    std::uint32_t min, std::uint32_t max) {
  GTASAMF_ENTER("debug_i32");
  if (as_i32(min) > as_i32(max))
    return kEArg;
  DebugEntry e;
  e.kind = DebugKind::I32;
  e.offset = var;
  e.imin = as_i32(min);
  e.imax = as_i32(max);
  return add_debug(c, fn_name, name, name_n, e, 4);
}

std::int32_t gtasamf_host_debug_f32(wasm_exec_env_t env, std::uint32_t name,
                                    std::uint32_t name_n, std::uint32_t var,
                                    float min, float max) {
  GTASAMF_ENTER("debug_f32");
  if (!std::isfinite(min) || !std::isfinite(max) || min > max)
    return kEArg;
  DebugEntry e;
  e.kind = DebugKind::F32;
  e.offset = var;
  e.fmin = min;
  e.fmax = max;
  return add_debug(c, fn_name, name, name_n, e, 4);
}

std::int32_t gtasamf_host_debug_bool(wasm_exec_env_t env, std::uint32_t name,
                                     std::uint32_t name_n, std::uint32_t var) {
  GTASAMF_ENTER("debug_bool");
  DebugEntry e;
  e.kind = DebugKind::Bool;
  e.offset = var;
  return add_debug(c, fn_name, name, name_n, e, 4);
}

std::int32_t gtasamf_host_debug_text(wasm_exec_env_t env, std::uint32_t name,
                                     std::uint32_t name_n, std::uint32_t buffer,
                                     std::uint32_t capacity) {
  GTASAMF_ENTER("debug_text");
  if (capacity < 1 || capacity > kMaxDebugText)
    return kEArg;
  DebugEntry e;
  e.kind = DebugKind::Text;
  e.offset = buffer;
  e.capacity = capacity;
  return add_debug(c, fn_name, name, name_n, e, capacity);
}

std::int32_t gtasamf_host_debug_action(wasm_exec_env_t env, std::uint32_t name,
                                       std::uint32_t name_n, std::uint32_t id) {
  GTASAMF_ENTER("debug_action");
  DebugEntry e;
  e.kind = DebugKind::Action;
  e.action = as_i32(id);
  return add_debug(c, fn_name, name, name_n, e, 0);
}

} // namespace gtasamf::mods

// --- gtasamf_rt: the language runtimes' access to their mod's scripts
// (research R14, T027) --- Only gtasamf's own runtime modules import these:
// check_mod rejects any import outside "gtasamf" from a compiled mod, and a
// script mod's packed module has no code at all.

namespace gtasamf::mods {
namespace {

const std::vector<ScriptFile> *files_of(ModContext *c) {
  return c && c->record ? &c->record->manifest.files : nullptr;
}

std::int32_t rt_file_count(wasm_exec_env_t env) {
  auto *f = files_of(ctx_of(env));
  return f ? static_cast<std::int32_t>(f->size()) : 0;
}

std::int32_t rt_file_info(wasm_exec_env_t env, std::int32_t index,
                          std::uint32_t name, std::uint32_t cap,
                          std::uint32_t name_len, std::uint32_t size) {
  ModContext *c = ctx_of(env);
  auto *f = files_of(c);
  if (!f)
    return kEArg;
  std::uint8_t *buf = mem(c, "gtasamf_rt.file_info", name, cap);
  if (!buf || !mem(c, "gtasamf_rt.file_info", name_len, 4) ||
      !mem(c, "gtasamf_rt.file_info", size, 4))
    return kEArg;
  if (index < 0 || static_cast<std::size_t>(index) >= f->size())
    return kENotFound;
  const ScriptFile &s = (*f)[static_cast<std::size_t>(index)];
  std::memcpy(buf, s.path.data(), std::min<std::size_t>(s.path.size(), cap));
  put(c, "gtasamf_rt.file_info", name_len,
      static_cast<std::int32_t>(s.path.size()));
  put(c, "gtasamf_rt.file_info", size,
      static_cast<std::int32_t>(s.bytes.size()));
  return kOk;
}

std::int32_t rt_file_read(wasm_exec_env_t env, std::int32_t index,
                          std::uint32_t buffer, std::uint32_t cap) {
  ModContext *c = ctx_of(env);
  auto *f = files_of(c);
  if (!f)
    return kEArg;
  std::uint8_t *buf = mem(c, "gtasamf_rt.file_read", buffer, cap);
  if (!buf)
    return kEArg;
  if (index < 0 || static_cast<std::size_t>(index) >= f->size())
    return kENotFound;
  const std::string &b = (*f)[static_cast<std::size_t>(index)].bytes;
  std::size_t n = std::min<std::size_t>(b.size(), cap);
  std::memcpy(buf, b.data(), n);
  return static_cast<std::int32_t>(n);
}

std::int32_t rt_entry(wasm_exec_env_t env, std::uint32_t buffer,
                      std::uint32_t cap) {
  ModContext *c = ctx_of(env);
  if (!c || !c->record)
    return kEArg;
  std::uint8_t *buf = mem(c, "gtasamf_rt.entry", buffer, cap);
  if (!buf)
    return kEArg;
  const std::string &e = c->record->manifest.entry;
  std::memcpy(buf, e.data(), std::min<std::size_t>(e.size(), cap));
  return static_cast<std::int32_t>(e.size());
}

// A script error that escaped: the mod faults with the runtime's message
// (MOD_FAULT fault="...").
void rt_fail(wasm_exec_env_t env, std::uint32_t msg, std::uint32_t len) {
  ModContext *c = ctx_of(env);
  if (!c || !c->manager)
    return;
  len = std::min<std::uint32_t>(len, static_cast<std::uint32_t>(kMaxLogLine));
  std::uint8_t *p = c->instance->native(msg, len);
  std::string what = p ? std::string(reinterpret_cast<const char *>(p), len)
                       : std::string("script error");
  for (char &ch : what)
    if (ch == '\n' || ch == '\r' || ch == '\t')
      ch = ' ';
  c->manager->fault_in_call(*c, c->current ? c->current : "script", what);
}

// --- the game values, for the script runtimes' gtasamf.game (spec 007,
// contracts/bindings.md) --- Names are gtasamf's spellings (`weapon_types`,
// `ak47`). No game access: valid in every phase.

// A set or entry name from the mod's memory, or nothing
// (and the mod has faulted if the pointer was bad).
std::optional<std::string_view> rt_name(ModContext *c, const char *fn,
                                        std::uint32_t ptr, std::uint32_t len) {
  std::uint8_t *p = mem(c, fn, ptr, len);
  if (!p)
    return std::nullopt;
  return std::string_view(reinterpret_cast<const char *>(p), len);
}

// The value of set.name into out_value: OK or E_NOT_FOUND. An empty name asks
// whether the set exists, and gives its entry count.
std::int32_t rt_game_value(wasm_exec_env_t env, std::uint32_t set,
                           std::uint32_t set_len, std::uint32_t name,
                           std::uint32_t name_len, std::uint32_t out_value) {
  ModContext *c = ctx_of(env);
  if (!c)
    return kEArg;
  auto s = rt_name(c, "gtasamf_rt.game_value", set, set_len);
  if (!s)
    return kEArg;
  auto n = rt_name(c, "gtasamf_rt.game_value", name, name_len);
  if (!n || !mem(c, "gtasamf_rt.game_value", out_value, 4))
    return kEArg;
  if (n->empty()) {
    if (!game_values::has_set(*s))
      return kENotFound;
    put(c, "gtasamf_rt.game_value", out_value,
        static_cast<std::int32_t>(game_values::count(*s)));
    return kOk;
  }
  auto v = game_values::find(*s, *n);
  if (!v)
    return kENotFound;
  put(c, "gtasamf_rt.game_value", out_value, *v);
  return kOk;
}

// Writes a name into the mod's buffer (as much as fits) and its full length
// into out_len.
bool rt_put_name(ModContext *c, const char *fn, std::string_view text,
                 std::uint8_t *buf, std::uint32_t cap, std::uint32_t out_len) {
  std::memcpy(buf, text.data(), std::min<std::size_t>(text.size(), cap));
  return put(c, fn, out_len, static_cast<std::int32_t>(text.size()));
}

// The index-th entry of set, in the game's order: its name and value. OK or
// E_NOT_FOUND.
std::int32_t rt_game_entry(wasm_exec_env_t env, std::uint32_t set,
                           std::uint32_t set_len, std::int32_t index,
                           std::uint32_t name, std::uint32_t cap,
                           std::uint32_t out_len, std::uint32_t out_value) {
  ModContext *c = ctx_of(env);
  if (!c)
    return kEArg;
  const char *fn = "gtasamf_rt.game_entry";
  auto s = rt_name(c, fn, set, set_len);
  if (!s)
    return kEArg;
  std::uint8_t *buf = mem(c, fn, name, cap);
  if (!buf || !mem(c, fn, out_len, 4) || !mem(c, fn, out_value, 4))
    return kEArg;
  if (index < 0)
    return kENotFound;
  auto e = game_values::entry_at(*s, static_cast<std::uint32_t>(index));
  if (!e)
    return kENotFound;
  rt_put_name(c, fn, e->name, buf, cap, out_len);
  put(c, fn, out_value, e->value);
  return kOk;
}

// The first name set gives value (aliases come after it). OK or E_NOT_FOUND.
std::int32_t rt_game_name(wasm_exec_env_t env, std::uint32_t set,
                          std::uint32_t set_len, std::int32_t value,
                          std::uint32_t name, std::uint32_t cap,
                          std::uint32_t out_len) {
  ModContext *c = ctx_of(env);
  if (!c)
    return kEArg;
  const char *fn = "gtasamf_rt.game_name";
  auto s = rt_name(c, fn, set, set_len);
  if (!s)
    return kEArg;
  std::uint8_t *buf = mem(c, fn, name, cap);
  if (!buf || !mem(c, fn, out_len, 4))
    return kEArg;
  auto n = game_values::name_of(*s, value);
  if (!n)
    return kENotFound;
  rt_put_name(c, fn, *n, buf, cap, out_len);
  return kOk;
}

NativeFunction g_rt_natives[] = {
    {"file_count", raw_native<&rt_file_count>(), "()i", nullptr},
    {"file_info", raw_native<&rt_file_info>(), "(iiiii)i", nullptr},
    {"file_read", raw_native<&rt_file_read>(), "(iii)i", nullptr},
    {"entry", raw_native<&rt_entry>(), "(ii)i", nullptr},
    {"fail", raw_native<&rt_fail>(), "(ii)", nullptr},
    {"game_value", raw_native<&rt_game_value>(), "(iiiii)i", nullptr},
    {"game_entry", raw_native<&rt_game_entry>(), "(iiiiiii)i", nullptr},
    {"game_name", raw_native<&rt_game_name>(), "(iiiiii)i", nullptr},
};

} // namespace

bool register_runtime_api(Runtime &rt) {
  return rt.register_natives("gtasamf_rt", g_rt_natives,
                             sizeof g_rt_natives / sizeof g_rt_natives[0]);
}

} // namespace gtasamf::mods
