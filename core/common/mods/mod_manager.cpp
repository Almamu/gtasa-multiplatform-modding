#include "common/mods/mod_manager.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <system_error>

#include "common/mods/host_api_table.inc" // GTASAMF_HOST_API_MAJOR/MINOR (generated)
#include "runtimes_data.inc"              // kLuaRuntime, kJsRuntime (generated)

namespace gtasamf::mods {

namespace fs = std::filesystem;

const char *to_string(ModState s) {
  switch (s) {
  case ModState::Failed:
    return "failed";
  case ModState::Checked:
    return "checked";
  case ModState::Running:
    return "running";
  case ModState::Disabled:
    return "disabled";
  }
  return "?";
}

const char *export_name(Event e) {
  switch (e) {
  case Event::Loaded:
    return "gtasamf_on_loaded";
  case Event::GameStart:
    return "gtasamf_on_game_start";
  case Event::Frame:
    return "gtasamf_on_frame";
  case Event::GameEnd:
    return "gtasamf_on_game_end";
  case Event::DebugAction:
    return "gtasamf_on_debug_action";
  case Event::Unloading:
    return "gtasamf_on_unloading";
  }
  return "";
}

namespace {

// the interface version this core offers, from api/host-interface.json
constexpr ApiVersion kCoreApi{GTASAMF_HOST_API_MAJOR, GTASAMF_HOST_API_MINOR};
constexpr const char *kRuntimeName = "wamr-2.4.6";

std::string quote_field(std::string_view s) {
  std::string out = "\"";
  for (char c : s) {
    if (c == '"' || c == '\\')
      out += '\\';
    out += c;
  }
  return out + "\"";
}

std::string utf8(const fs::path &p) {
  auto u = p.u8string();
  return std::string(u.begin(), u.end());
}

std::optional<std::string> read_text(const fs::path &p, std::uintmax_t max) {
  std::error_code ec;
  if (!fs::is_regular_file(p, ec))
    return std::nullopt;
  auto size = fs::file_size(p, ec);
  if (ec || size > max)
    return std::nullopt;
  std::ifstream in(p, std::ios::binary);
  if (!in)
    return std::nullopt;
  std::ostringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

// developer mode: every file under src/, by relative path with '/'
std::optional<std::vector<ScriptFile>> read_loose(const fs::path &src) {
  std::error_code ec;
  if (!fs::is_directory(src, ec))
    return std::nullopt;
  std::vector<ScriptFile> files;
  std::uintmax_t total = 0;
  for (auto it = fs::recursive_directory_iterator(src, ec);
       !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
    if (!it->is_regular_file(ec))
      continue;
    auto rel = fs::relative(it->path(), src, ec);
    if (ec)
      continue;
    auto bytes = read_text(it->path(), kMaxModuleBytes);
    if (!bytes)
      continue;
    total += bytes->size();
    if (total > kMaxModuleBytes)
      break;
    auto g = rel.generic_u8string();
    files.push_back({std::string(g.begin(), g.end()), std::move(*bytes)});
  }
  std::sort(
      files.begin(), files.end(),
      [](const ScriptFile &a, const ScriptFile &b) { return a.path < b.path; });
  return files;
}

// The languages this core runs: compiled mods always; Lua and JavaScript when
// their runtime is built in (runtimes/, embedded by cmake/EmbedBinary.cmake).
std::string languages() {
  std::string l = "c,cpp,rust";
  if (kLuaRuntime_present)
    l += ",lua-5.5.1";
  if (kJsRuntime_present)
    l += ",quickjs-ng-0.19.0";
  return l;
}

int field_of_gang(int gang) { return gang; }
constexpr int kFieldDefensive = 10, kFieldColour = 11;

} // namespace

ModManager::ModManager(GameBackend &backend, ModLogSink log)
    : backend_(backend), log_(std::move(log)) {}

ModManager::~ModManager() { stop(); }

std::int64_t ModManager::now_ms() const {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now() - epoch_)
      .count();
}

ModRecord *ModManager::find(std::string_view id) {
  for (auto &m : mods_)
    if (m->id == id)
      return m.get();
  return nullptr;
}

ModRecord *ModManager::record(OwnerId owner) {
  if (owner < 0 || owner >= static_cast<OwnerId>(mods_.size()))
    return nullptr;
  return mods_[static_cast<std::size_t>(owner)].get();
}

bool ModManager::start(const ModManagerConfig &config) {
  if (runtime_)
    return true;
  config_ = config;
  std::string err;
  runtime_ = Runtime::create(&err);
  if (!runtime_ || !register_host_api(*runtime_) ||
      !register_runtime_api(*runtime_) || !register_wasi_subset(*runtime_)) {
    runtime_.reset();
    log_(LogLevel::Warn, "MODS",
         "state=unavailable reason=" +
             quote_field(err.empty() ? "the engine failed to start" : err));
    return false;
  }
  discover();

  log_(config_.dev_mode ? LogLevel::Warn : LogLevel::Info, "MODS",
       std::string("state=available runtime=") + kRuntimeName +
           " api=" + std::to_string(kCoreApi.major) + "." +
           std::to_string(kCoreApi.minor) + " languages=" + languages() +
           " dev_mode=" + (config_.dev_mode ? "on" : "off") +
           " folder=" + quote_field(utf8(config_.paths.mods_dir)) +
           " found=" + std::to_string(mods_.size()));

  static const char *kCapNames[] = {"player", "script_vars",  "stats",
                                    "gangs",  "collectibles", "blips",
                                    "notify"};
  std::string caps;
  for (int i = 0; i < kCapabilityCount; ++i) {
    if (i)
      caps += ' ';
    caps +=
        std::string(kCapNames[i]) + "=" +
        (backend_.available(static_cast<Capability>(i + 1)) ? "available"
                                                            : "unavailable");
  }
  log_(LogLevel::Info, "MOD_CAPABILITY", caps);

  for (auto &m : mods_) {
    if (m->state == ModState::Failed) {
      log_(LogLevel::Warn, "MOD_REJECTED",
           "id=" + m->id + " reason=" + quote_field(m->failure));
      continue;
    }
    const Manifest &mf = m->manifest;
    log_(LogLevel::Info, "MOD_FOUND",
         "id=" + m->id + " name=" + quote_field(mf.ini.name) +
             " version=" + (mf.ini.version.empty() ? "-" : mf.ini.version) +
             " api=" + std::to_string(mf.api.major) + "." +
             std::to_string(mf.api.minor) + " kind=" + to_string(mf.kind));
  }

  auto enabled = load_enabled(config_.paths.enabled_file());
  for (auto &m : mods_) {
    auto it = enabled.find(m->id);
    m->enabled = it == enabled.end() ||
                 it->second; // FR-009: enabled unless the player said no
    if (m->state != ModState::Checked)
      continue;
    if (!m->enabled) {
      m->state = ModState::Disabled;
      continue;
    }
    load(*m);
  }
  return true;
}

void ModManager::discover() {
  mods_.clear();
  std::error_code ec;
  std::vector<fs::path> folders;
  if (fs::is_directory(config_.paths.mods_dir, ec))
    for (auto it = fs::directory_iterator(config_.paths.mods_dir, ec);
         !ec && it != fs::directory_iterator(); it.increment(ec))
      if (it->is_directory(ec))
        folders.push_back(it->path());
  std::sort(folders.begin(), folders.end());

  for (const fs::path &dir : folders) {
    auto rec = std::make_unique<ModRecord>();
    rec->folder = utf8(dir.filename());
    ModFolder f;
    f.folder_name = rec->folder;
    f.ini_text = read_text(dir / "mod.ini", 64 * 1024);
    fs::path wasm = dir / "mod.wasm";
    if (fs::is_regular_file(wasm, ec)) {
      f.wasm_size = fs::file_size(wasm, ec);
      if (f.wasm_size <= kMaxModuleBytes) {
        auto bytes = read_text(wasm, kMaxModuleBytes);
        if (bytes)
          f.wasm = std::vector<std::uint8_t>(bytes->begin(), bytes->end());
      } else {
        f.wasm = std::vector<std::uint8_t>{}; // present but too big: check_mod
                                              // reports the size
      }
    }
    if (config_.dev_mode)
      f.loose = read_loose(dir / "src");

    CheckResult r = check_mod(f, kCoreApi, host_signature, config_.dev_mode);
    rec->id = r.ok ? r.manifest.ini.id : rec->folder;
    if (r.ok && find(rec->id)) {
      r.ok = false;
      r.reason = "another mod has the id " + rec->id;
    }
    rec->state = r.ok ? ModState::Checked : ModState::Failed;
    rec->failure = r.reason;
    rec->manifest = std::move(r.manifest);
    mods_.push_back(std::move(rec));
  }
}

void ModManager::load(ModRecord &m) {
  auto fail = [&](const std::string &why) {
    m.state = ModState::Failed;
    m.failure = why;
    log_(LogLevel::Warn, "MOD_REJECTED",
         "id=" + m.id + " reason=" + quote_field(why));
    m.instance.reset();
    m.module.reset();
    m.context.reset();
  };
  auto t0 = std::chrono::steady_clock::now();
  const bool script = m.manifest.kind != ModKind::Compiled;
  std::string err;
  Module *module = nullptr;
  if (script) { // the shared runtime module; the mod's own module only carries
                // its scripts
    module = script_runtime(m.manifest.kind, &err);
    if (!module)
      return fail(err);
  } else {
    m.module = runtime_->load(m.manifest.wasm, &err);
    if (!m.module)
      return fail("the module doesn't load: " + err);
    module = m.module.get();
  }
  InstanceLimits lim;
  lim.max_memory_pages = script ? kScriptMemoryPages : kCompiledMemoryPages;
  if (script)
    lim.stack_size =
        kScriptStackBytes; // an interpreter in the interpreter recurses deeply
  m.instance = module->instantiate(lim, &err);
  if (!m.instance)
    return fail("the module doesn't instantiate: " + err);

  OwnerId owner = -1;
  for (std::size_t i = 0; i < mods_.size(); ++i)
    if (mods_[i].get() == &m)
      owner = static_cast<OwnerId>(i);
  m.context = std::make_unique<ModContext>();
  m.context->manager = this;
  m.context->record = &m;
  m.context->owner = owner;
  m.context->instance = m.instance.get();
  m.context->phase = PhaseLoading;
  m.instance->set_context(m.context.get());
  m.settings.load(config_.paths.settings_file(m.id));
  for (int e = 0; e < kEventCount; ++e)
    m.exports[e] = m.instance->has_export(export_name(static_cast<Event>(e)));
  m.game_started = false;

  m.state =
      ModState::Running; // host functions see a running mod during on_loaded
  m.ran = true;
  if (script) {
    // the runtime's C library, then the interpreter and the entry script
    // (research R14)
    const std::uint64_t limit = kStartInstructions * kScriptMultiplier;
    if (m.instance->has_export("_initialize") &&
        !invoke(m, "_initialize", {}, limit, PhaseLoading, nullptr))
      return;
    if (!invoke(m, "gtasamf_rt_start", {}, limit, PhaseLoading,
                &m.stats[static_cast<int>(Event::Loaded)]))
      return;
  }
  if (!call(m, Event::Loaded, {Value::from_i32(kCoreApi.minor)}, PhaseLoading))
    return;
  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - t0)
                .count();
  log_(LogLevel::Info, "MOD_LOADED",
       "id=" + m.id + " load_ms=" + std::to_string(ms) +
           " memory_kib=" + std::to_string(m.instance->memory_bytes() / 1024) +
           " source=" + (m.manifest.loose ? "loose" : "module"));
}

bool ModManager::call(ModRecord &m, Event e, const std::vector<Value> &args,
                      Phase phase) {
  if (m.state != ModState::Running || !m.instance)
    return false;
  int ei = static_cast<int>(e);
  if (!m.exports[ei])
    return true;
  std::uint64_t limit = (e == Event::Loaded || e == Event::GameStart)
                            ? kStartInstructions
                            : kEventInstructions;
  if (m.manifest.kind != ModKind::Compiled)
    limit *= kScriptMultiplier;
  return invoke(m, export_name(e), args, limit, phase, &m.stats[ei]);
}

Module *ModManager::script_runtime(ModKind kind, std::string *error) {
  const bool lua = kind == ModKind::Lua;
  std::unique_ptr<Module> &slot = lua ? lua_runtime_ : js_runtime_;
  if (slot)
    return slot.get();
  const bool present = lua ? kLuaRuntime_present : kJsRuntime_present;
  if (!present) {
    *error = std::string("the ") + to_string(kind) +
             " runtime isn't built into this core";
    return nullptr;
  }
  const unsigned char *bytes = lua ? kLuaRuntime : kJsRuntime;
  std::size_t size = lua ? kLuaRuntime_size : kJsRuntime_size;
  std::string err;
  slot = runtime_->load(std::vector<std::uint8_t>(bytes, bytes + size), &err);
  if (!slot)
    *error =
        std::string("the ") + to_string(kind) + " runtime doesn't load: " + err;
  return slot.get();
}

bool ModManager::invoke(ModRecord &m, const char *name,
                        const std::vector<Value> &args, std::uint64_t limit,
                        Phase phase, CallStats *stats) {
  if (m.state != ModState::Running || !m.instance)
    return false;
  ModContext &ctx = *m.context;
  ctx.phase = phase;
  ctx.current = name;
  ctx.fault_in.clear();
  ctx.fault_what.clear();

  auto t0 = std::chrono::steady_clock::now();
  CallResult r = m.instance->call(name, args, 0, limit);
  auto us = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - t0)
                .count();
  if (stats)
    stats->add(static_cast<std::uint64_t>(us));
  ctx.phase =
      game_running_ ? PhaseGame : PhaseMenu; // between calls (the UI, a toggle)
  ctx.current = nullptr;

  if (r.status == CallResult::Ok || r.status == CallResult::NoExport)
    return true;
  std::string in = ctx.fault_in.empty() ? name : ctx.fault_in;
  std::string what;
  if (!ctx.fault_what.empty())
    what = ctx.fault_what;
  else if (r.status == CallResult::LimitReached)
    what = "instruction limit reached (" + std::to_string(limit) + ")";
  else
    what = r.message;
  on_fault(m, in.c_str(), what);
  return false;
}

void ModManager::fault_in_call(ModContext &ctx, const char *where,
                               const std::string &what) {
  if (ctx.fault_in.empty()) {
    ctx.fault_in = where;
    ctx.fault_what = what;
  }
  if (ctx.instance)
    ctx.instance->terminate(what);
}

void ModManager::on_fault(ModRecord &m, const char *in,
                          const std::string &what) {
  ++m.faults;
  if (m.faults == 1)
    log_(LogLevel::Error, "MOD_FAULT",
         "id=" + m.id + " in=" + in + " fault=" + quote_field(what) +
             " action=disabled");
  unload(m, false);
  m.state = ModState::Failed;
  m.failure = what;
  log_(LogLevel::Info, "MOD_DISABLED",
       "id=" + m.id + " by=fault"); // for this session only
}

void ModManager::release_handles(OwnerId owner) {
  blips_.remove_owner(
      owner, [&](std::int32_t &game_blip) { backend_.blip_remove(game_blip); });
  textures_.remove_owner(owner);
  pages_.remove_owner(owner);
  debug_.remove_owner(owner);
  notifications_.erase(
      std::remove_if(notifications_.begin(), notifications_.end(),
                     [&](const Notification &n) { return n.owner == owner; }),
      notifications_.end());
  bool changed = false;
  for (auto &sets : policy_sets_) {
    auto before = sets.size();
    sets.erase(
        std::remove_if(sets.begin(), sets.end(),
                       [&](const PolicySet &s) { return s.owner == owner; }),
        sets.end());
    changed |= sets.size() != before;
  }
  if (changed)
    recompute_policy();
}

void ModManager::unload(ModRecord &m, bool call_unloading) {
  if (!m.instance)
    return;
  if (call_unloading)
    call(m, Event::Unloading, {}, PhaseUnloading);
  if (m.settings.dirty())
    m.settings.save(config_.paths.settings_file(m.id));
  if (m.context)
    release_handles(m.context->owner);
  m.instance.reset();
  m.module.reset();
  m.context.reset();
  m.game_started = false;
  if (m.state == ModState::Running)
    m.state = ModState::Checked;
  log_(LogLevel::Info, "MOD_UNLOADED", "id=" + m.id);
}

void ModManager::frame(float dt) {
  if (!runtime_)
    return;
  bool running = backend_.game_running();
  if (!running && game_running_)
    game_end();
  if (running && !game_running_) {
    game_running_ = true;
    for (auto &m : mods_)
      if (m->state == ModState::Running) {
        m->game_started = true;
        m->context->phase = PhaseGame;
        call(*m, Event::GameStart, {Value::from_i32(0)}, PhaseGame);
      }
  }
  if (!running)
    return;
  ++frames_;
  for (auto &m : mods_)
    if (m->state == ModState::Running && m->game_started)
      call(*m, Event::Frame, {Value::from_f32(dt)}, PhaseGame);
}

void ModManager::game_end() {
  if (!runtime_ || !game_running_)
    return;
  for (auto &m : mods_)
    if (m->state == ModState::Running && m->game_started) {
      call(*m, Event::GameEnd, {}, PhaseGame);
      m->game_started = false;
    }
  game_running_ = false;
  for (auto &m : mods_)
    if (m->context)
      m->context->phase = PhaseMenu;
  // data-model.md "Handles": blips go with the game
  for (std::size_t i = 0; i < mods_.size(); ++i)
    blips_.remove_owner(static_cast<OwnerId>(i),
                        [&](std::int32_t &b) { backend_.blip_remove(b); });
}

void ModManager::debug_action(OwnerId owner, std::int32_t id) {
  ModRecord *m = record(owner);
  if (!m || m->state != ModState::Running)
    return;
  call(*m, Event::DebugAction, {Value::from_i32(id)},
       game_running_ ? PhaseGame : PhaseMenu);
}

namespace {

// Where a debug entry's value lives in its mod's memory, or nullptr
std::uint8_t *debug_bytes(ModManager &m, OwnerId owner, Handle entry,
                          std::uint32_t size) {
  const DebugEntry *e = m.debug_entries().get(owner, entry);
  ModRecord *r = m.record(owner);
  if (!e || e->kind == DebugKind::Action || !r ||
      r->state != ModState::Running || !r->instance)
    return nullptr;
  if (size > e->capacity)
    return nullptr;
  return r->instance->native(e->offset, size);
}

} // namespace

bool ModManager::debug_read(OwnerId owner, Handle entry, void *out,
                            std::uint32_t size) {
  const std::uint8_t *p = debug_bytes(*this, owner, entry, size);
  if (!p)
    return false;
  std::memcpy(out, p, size);
  return true;
}

bool ModManager::debug_write(OwnerId owner, Handle entry, const void *in,
                             std::uint32_t size) {
  std::uint8_t *p = debug_bytes(*this, owner, entry, size);
  if (!p)
    return false;
  std::memcpy(p, in, size);
  return true;
}

void ModManager::stop() {
  if (!runtime_)
    return;
  game_end();
  for (auto &m : mods_) {
    if (m->state == ModState::Running)
      unload(*m, true);
    if (!m->ran)
      continue;
    const CallStats &f = m->stats[static_cast<int>(Event::Frame)];
    log_(LogLevel::Info, "MOD_STATS",
         "id=" + m->id + " frames=" + std::to_string(f.calls) +
             " avg_us=" + std::to_string(f.calls ? f.total_us / f.calls : 0) +
             " max_us=" + std::to_string(f.max_us) +
             " faults=" + std::to_string(m->faults));
  }
  mods_.clear();
  lua_runtime_.reset(); // after every instance of them, before the engine
  js_runtime_.reset();
  if (policy_ != GangPolicy::game_default()) {
    policy_ = GangPolicy::game_default();
    backend_.apply_gang_policy(policy_);
  }
  runtime_.reset();
}

// --- enable and disable (research R12) ---

void ModManager::save_enabled_states() {
  auto states = load_enabled(
      config_.paths.enabled_file()); // keep the entries of absent mods
  for (auto &m : mods_)
    if (m->state != ModState::Failed || m->faults > 0)
      states[m->id] = m->enabled;
  save_enabled(config_.paths.enabled_file(), states);
}

bool ModManager::set_enabled(std::string_view id, bool on, std::string *why) {
  auto no = [&](const char *reason) {
    if (why)
      *why = reason;
    return false;
  };
  if (!runtime_)
    return no("mods are unavailable");
  ModRecord *m = find(id);
  if (!m)
    return no("no such mod");
  const bool check_failed = m->state == ModState::Failed && m->faults == 0;
  if (check_failed)
    return no("the mod failed its checks");
  if (on) {
    if (m->state == ModState::Running)
      return no("already on");
    m->enabled = true;
    m->state = ModState::Checked;
    m->failure.clear();
    save_enabled_states();
    log_(LogLevel::Info, "MOD_ENABLED", "id=" + m->id + " by=player");
    load(*m);
    if (m->state == ModState::Running && game_running_) {
      m->game_started = true;
      call(*m, Event::GameStart, {Value::from_i32(1)}, PhaseGame);
    }
    return true;
  }
  if (!m->enabled && m->state == ModState::Disabled)
    return no("already off");
  if (m->state == ModState::Running)
    unload(*m, true);
  m->enabled = false;
  m->state = ModState::Disabled;
  save_enabled_states();
  log_(LogLevel::Info, "MOD_DISABLED", "id=" + m->id + " by=player");
  return true;
}

// --- the gang-war policy ---

std::int32_t ModManager::set_policy(OwnerId owner, int field, int value) {
  auto &sets = policy_sets_[field];
  bool overridden =
      std::any_of(sets.begin(), sets.end(), [&](const PolicySet &s) {
        return s.owner != owner && s.value != value;
      });
  sets.erase(
      std::remove_if(sets.begin(), sets.end(),
                     [&](const PolicySet &s) { return s.owner == owner; }),
      sets.end());
  sets.push_back({owner, value, ++policy_seq_});
  recompute_policy();
  return overridden ? kOverridden : kOk;
}

void ModManager::recompute_policy() {
  GangPolicy p = GangPolicy::game_default();
  auto latest = [&](int field) -> const PolicySet * {
    const PolicySet *best = nullptr;
    for (const PolicySet &s : policy_sets_[field])
      if (!best || s.seq > best->seq)
        best = &s;
    return best;
  };
  for (int g = 0; g < kGangCount; ++g)
    if (const PolicySet *s = latest(field_of_gang(g)))
      p.fightable[static_cast<std::size_t>(g)] = s->value != 0;
  if (const PolicySet *s = latest(kFieldDefensive))
    p.defensive_wars_anywhere = s->value != 0;
  if (const PolicySet *s = latest(kFieldColour))
    p.zone_colour_mode = s->value;
  if (p != policy_) {
    policy_ = p;
    backend_.apply_gang_policy(policy_);
  }
}

std::int32_t ModManager::set_policy_fightable(OwnerId owner, int gang,
                                              bool on) {
  return set_policy(owner, field_of_gang(gang), on ? 1 : 0);
}
std::int32_t ModManager::set_policy_defensive(OwnerId owner, bool on) {
  return set_policy(owner, kFieldDefensive, on ? 1 : 0);
}
std::int32_t ModManager::set_policy_colour(OwnerId owner, int mode) {
  return set_policy(owner, kFieldColour, mode);
}

} // namespace gtasamf::mods
