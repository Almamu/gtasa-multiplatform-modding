#include "common/mods/mod_manager.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <system_error>

#include "common/mods/host_api_table.inc" // GTASAMF_HOST_API_MAJOR/MINOR (generated)
#include "runtimes_data.inc"              // LUA_RUNTIME, JS_RUNTIME (generated)

namespace gtasamf::mods {

namespace fs = std::filesystem;

const char *ToString(eModState s) {
  switch (s) {
  case MOD_STATE_FAILED:
    return "failed";
  case MOD_STATE_CHECKED:
    return "checked";
  case MOD_STATE_RUNNING:
    return "running";
  case MOD_STATE_DISABLED:
    return "disabled";
  }
  return "?";
}

const char *ExportName(eEvent e) {
  switch (e) {
  case EVENT_LOADED:
    return "gtasamf_on_loaded";
  case EVENT_GAME_START:
    return "gtasamf_on_game_start";
  case EVENT_FRAME:
    return "gtasamf_on_frame";
  case EVENT_GAME_END:
    return "gtasamf_on_game_end";
  case EVENT_DEBUG_ACTION:
    return "gtasamf_on_debug_action";
  case EVENT_UNLOADING:
    return "gtasamf_on_unloading";
  }
  return "";
}

namespace {

// the interface version this core offers, from api/host-interface.json
constexpr CApiVersion CORE_API{GTASAMF_HOST_API_MAJOR, GTASAMF_HOST_API_MINOR};
constexpr const char *RUNTIME_NAME = "wamr-2.4.6";

std::string QuoteField(std::string_view s) {
  std::string out = "\"";
  for (char c : s) {
    if (c == '"' || c == '\\')
      out += '\\';
    out += c;
  }
  return out + "\"";
}

std::string Utf8(const fs::path &p) {
  auto u = p.u8string();
  return std::string(u.begin(), u.end());
}

std::optional<std::string> ReadText(const fs::path &p, std::uintmax_t max) {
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
std::optional<std::vector<CScriptFile>> ReadLoose(const fs::path &src) {
  std::error_code ec;
  if (!fs::is_directory(src, ec))
    return std::nullopt;
  std::vector<CScriptFile> files;
  std::uintmax_t total = 0;
  for (auto it = fs::recursive_directory_iterator(src, ec);
       !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
    if (!it->is_regular_file(ec))
      continue;
    auto rel = fs::relative(it->path(), src, ec);
    if (ec)
      continue;
    auto bytes = ReadText(it->path(), MAX_MODULE_BYTES);
    if (!bytes)
      continue;
    total += bytes->size();
    if (total > MAX_MODULE_BYTES)
      break;
    auto g = rel.generic_u8string();
    files.push_back({std::string(g.begin(), g.end()), std::move(*bytes)});
  }
  std::sort(files.begin(), files.end(),
            [](const CScriptFile &a, const CScriptFile &b) {
              return a.m_Path < b.m_Path;
            });
  return files;
}

// The languages this core runs: compiled mods always; Lua and JavaScript when
// their runtime is built in (runtimes/, embedded by cmake/EmbedBinary.cmake).
std::string Languages() {
  std::string l = "c,cpp,rust";
  if (LUA_RUNTIME_PRESENT)
    l += ",lua-5.5.1";
  if (JS_RUNTIME_PRESENT)
    l += ",quickjs-ng-0.19.0";
  return l;
}

int FieldOfGang(int gang) { return gang; }
constexpr int FIELD_DEFENSIVE = 10, FIELD_COLOUR = 11;

} // namespace

CModManager::CModManager(CGameBackend &backend, ModLogSink log)
    : m_Backend(backend), m_Log(std::move(log)) {}

CModManager::~CModManager() { Stop(); }

int64_t CModManager::NowMs() const {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now() - m_Epoch)
      .count();
}

CModRecord *CModManager::Find(std::string_view id) {
  for (auto &m : m_Mods)
    if (m->m_Id == id)
      return m.get();
  return nullptr;
}

CModRecord *CModManager::Record(OwnerId owner) {
  if (owner < 0 || owner >= static_cast<OwnerId>(m_Mods.size()))
    return nullptr;
  return m_Mods[static_cast<size_t>(owner)].get();
}

bool CModManager::Start(const CModManagerConfig &config) {
  if (m_Runtime)
    return true;
  m_Config = config;
  std::string err;
  m_Runtime = CRuntime::Create(&err);
  if (!m_Runtime || !RegisterHostApi(*m_Runtime) ||
      !RegisterRuntimeApi(*m_Runtime) || !RegisterWasiSubset(*m_Runtime)) {
    m_Runtime.reset();
    m_Log(LOG_LEVEL_WARN, "MODS",
          "state=unavailable reason=" +
              QuoteField(err.empty() ? "the engine failed to start" : err));
    return false;
  }
  Discover();

  m_Log(m_Config.m_bDevMode ? LOG_LEVEL_WARN : LOG_LEVEL_INFO, "MODS",
        std::string("state=available runtime=") + RUNTIME_NAME +
            " api=" + std::to_string(CORE_API.m_nMajor) + "." +
            std::to_string(CORE_API.m_nMinor) + " languages=" + Languages() +
            " dev_mode=" + (m_Config.m_bDevMode ? "on" : "off") +
            " folder=" + QuoteField(Utf8(m_Config.m_Paths.m_ModsDir)) +
            " found=" + std::to_string(m_Mods.size()));

  static const char *kCapNames[] = {"player", "script_vars",  "stats",
                                    "gangs",  "collectibles", "blips",
                                    "notify"};
  std::string caps;
  for (int i = 0; i < CAPABILITY_COUNT; ++i) {
    if (i)
      caps += ' ';
    caps +=
        std::string(kCapNames[i]) + "=" +
        (m_Backend.Available(static_cast<eCapability>(i + 1)) ? "available"
                                                              : "unavailable");
  }
  m_Log(LOG_LEVEL_INFO, "MOD_CAPABILITY", caps);

  for (auto &m : m_Mods) {
    if (m->m_State == MOD_STATE_FAILED) {
      m_Log(LOG_LEVEL_WARN, "MOD_REJECTED",
            "id=" + m->m_Id + " reason=" + QuoteField(m->m_Failure));
      continue;
    }
    const CManifest &mf = m->m_Manifest;
    m_Log(
        LOG_LEVEL_INFO, "MOD_FOUND",
        "id=" + m->m_Id + " name=" + QuoteField(mf.m_Ini.m_Name) + " version=" +
            (mf.m_Ini.m_Version.empty() ? "-" : mf.m_Ini.m_Version) +
            " api=" + std::to_string(mf.m_Api.m_nMajor) + "." +
            std::to_string(mf.m_Api.m_nMinor) + " kind=" + ToString(mf.m_Kind));
  }

  auto enabled = LoadEnabled(m_Config.m_Paths.EnabledFile());
  for (auto &m : m_Mods) {
    auto it = enabled.find(m->m_Id);
    m->m_bEnabled = it == enabled.end() ||
                    it->second; // FR-009: enabled unless the player said no
    if (m->m_State != MOD_STATE_CHECKED)
      continue;
    if (!m->m_bEnabled) {
      m->m_State = MOD_STATE_DISABLED;
      continue;
    }
    Load(*m);
  }
  return true;
}

void CModManager::Discover() {
  m_Mods.clear();
  std::error_code ec;
  std::vector<fs::path> folders;
  if (fs::is_directory(m_Config.m_Paths.m_ModsDir, ec))
    for (auto it = fs::directory_iterator(m_Config.m_Paths.m_ModsDir, ec);
         !ec && it != fs::directory_iterator(); it.increment(ec))
      if (it->is_directory(ec))
        folders.push_back(it->path());
  std::sort(folders.begin(), folders.end());

  for (const fs::path &dir : folders) {
    auto rec = std::make_unique<CModRecord>();
    rec->m_Folder = Utf8(dir.filename());
    CModFolder f;
    f.m_FolderName = rec->m_Folder;
    f.m_IniText = ReadText(dir / "mod.ini", 64 * 1024);
    fs::path wasm = dir / "mod.wasm";
    if (fs::is_regular_file(wasm, ec)) {
      f.m_nWasmSize = fs::file_size(wasm, ec);
      if (f.m_nWasmSize <= MAX_MODULE_BYTES) {
        auto bytes = ReadText(wasm, MAX_MODULE_BYTES);
        if (bytes)
          f.m_Wasm = std::vector<uint8_t>(bytes->begin(), bytes->end());
      } else {
        f.m_Wasm = std::vector<uint8_t>{}; // present but too big: check_mod
                                           // reports the size
      }
    }
    if (m_Config.m_bDevMode)
      f.m_Loose = ReadLoose(dir / "src");

    CCheckResult r = CheckMod(f, CORE_API, HostSignature, m_Config.m_bDevMode);
    rec->m_Id = r.m_bOk ? r.m_Manifest.m_Ini.m_Id : rec->m_Folder;
    if (r.m_bOk && Find(rec->m_Id)) {
      r.m_bOk = false;
      r.m_Reason = "another mod has the id " + rec->m_Id;
    }
    rec->m_State = r.m_bOk ? MOD_STATE_CHECKED : MOD_STATE_FAILED;
    rec->m_Failure = r.m_Reason;
    rec->m_Manifest = std::move(r.m_Manifest);
    m_Mods.push_back(std::move(rec));
  }
}

void CModManager::Load(CModRecord &m) {
  auto fail = [&](const std::string &why) {
    m.m_State = MOD_STATE_FAILED;
    m.m_Failure = why;
    m_Log(LOG_LEVEL_WARN, "MOD_REJECTED",
          "id=" + m.m_Id + " reason=" + QuoteField(why));
    m.m_Instance.reset();
    m.m_Module.reset();
    m.m_Context.reset();
  };
  auto t0 = std::chrono::steady_clock::now();
  const bool script = m.m_Manifest.m_Kind != MOD_KIND_COMPILED;
  std::string err;
  CModule *pModule = nullptr;
  if (script) { // the shared runtime module; the mod's own module only carries
                // its scripts
    pModule = ScriptRuntime(m.m_Manifest.m_Kind, &err);
    if (!pModule)
      return fail(err);
  } else {
    m.m_Module = m_Runtime->Load(m.m_Manifest.m_Wasm, &err);
    if (!m.m_Module)
      return fail("the module doesn't load: " + err);
    pModule = m.m_Module.get();
  }
  CInstanceLimits lim;
  lim.m_nMaxMemoryPages = script ? SCRIPT_MEMORY_PAGES : COMPILED_MEMORY_PAGES;
  if (script)
    lim.m_nStackSize =
        SCRIPT_STACK_BYTES; // an interpreter in the interpreter recurses deeply
  m.m_Instance = pModule->Instantiate(lim, &err);
  if (!m.m_Instance)
    return fail("the module doesn't instantiate: " + err);

  OwnerId owner = -1;
  for (size_t i = 0; i < m_Mods.size(); ++i)
    if (m_Mods[i].get() == &m)
      owner = static_cast<OwnerId>(i);
  m.m_Context = std::make_unique<CModContext>();
  m.m_Context->m_pManager = this;
  m.m_Context->m_pRecord = &m;
  m.m_Context->m_Owner = owner;
  m.m_Context->m_pInstance = m.m_Instance.get();
  m.m_Context->m_Phase = PHASE_LOADING;
  m.m_Instance->SetContext(m.m_Context.get());
  m.m_Settings.Load(m_Config.m_Paths.SettingsFile(m.m_Id));
  for (int e = 0; e < EVENT_COUNT; ++e)
    m.m_aExports[e] =
        m.m_Instance->HasExport(ExportName(static_cast<eEvent>(e)));
  m.m_bGameStarted = false;

  m.m_State =
      MOD_STATE_RUNNING; // host functions see a running mod during on_loaded
  m.m_bRan = true;
  if (script) {
    // the runtime's C library, then the interpreter and the entry script
    // (research R14)
    const uint64_t limit = START_INSTRUCTIONS * SCRIPT_MULTIPLIER;
    if (m.m_Instance->HasExport("_initialize") &&
        !Invoke(m, "_initialize", {}, limit, PHASE_LOADING, nullptr))
      return;
    if (!Invoke(m, "gtasamf_rt_start", {}, limit, PHASE_LOADING,
                &m.m_aStats[static_cast<int>(EVENT_LOADED)]))
      return;
  }
  if (!Call(m, EVENT_LOADED, {CValue::FromI32(CORE_API.m_nMinor)},
            PHASE_LOADING))
    return;
  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - t0)
                .count();
  m_Log(LOG_LEVEL_INFO, "MOD_LOADED",
        "id=" + m.m_Id + " load_ms=" + std::to_string(ms) + " memory_kib=" +
            std::to_string(m.m_Instance->MemoryBytes() / 1024) +
            " source=" + (m.m_Manifest.m_bLoose ? "loose" : "module"));
}

bool CModManager::Call(CModRecord &m, eEvent e, const std::vector<CValue> &args,
                       ePhase phase) {
  if (m.m_State != MOD_STATE_RUNNING || !m.m_Instance)
    return false;
  int ei = static_cast<int>(e);
  if (!m.m_aExports[ei])
    return true;
  uint64_t limit = (e == EVENT_LOADED || e == EVENT_GAME_START)
                       ? START_INSTRUCTIONS
                       : EVENT_INSTRUCTIONS;
  if (m.m_Manifest.m_Kind != MOD_KIND_COMPILED)
    limit *= SCRIPT_MULTIPLIER;
  return Invoke(m, ExportName(e), args, limit, phase, &m.m_aStats[ei]);
}

CModule *CModManager::ScriptRuntime(eModKind kind, std::string *pError) {
  const bool lua = kind == MOD_KIND_LUA;
  std::unique_ptr<CModule> &slot = lua ? m_LuaRuntime : m_JsRuntime;
  if (slot)
    return slot.get();
  const bool present = lua ? LUA_RUNTIME_PRESENT : JS_RUNTIME_PRESENT;
  if (!present) {
    *pError = std::string("the ") + ToString(kind) +
              " runtime isn't built into this core";
    return nullptr;
  }
  const unsigned char *pBytes = lua ? LUA_RUNTIME : JS_RUNTIME;
  size_t size = lua ? LUA_RUNTIME_SIZE : JS_RUNTIME_SIZE;
  std::string err;
  slot = m_Runtime->Load(std::vector<uint8_t>(pBytes, pBytes + size), &err);
  if (!slot)
    *pError =
        std::string("the ") + ToString(kind) + " runtime doesn't load: " + err;
  return slot.get();
}

bool CModManager::Invoke(CModRecord &m, const char *pName,
                         const std::vector<CValue> &args, uint64_t limit,
                         ePhase phase, CCallStats *pStats) {
  if (m.m_State != MOD_STATE_RUNNING || !m.m_Instance)
    return false;
  CModContext &ctx = *m.m_Context;
  ctx.m_Phase = phase;
  ctx.m_pCurrent = pName;
  ctx.m_FaultIn.clear();
  ctx.m_FaultWhat.clear();

  auto t0 = std::chrono::steady_clock::now();
  CCallResult r = m.m_Instance->Call(pName, args, 0, limit);
  auto us = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - t0)
                .count();
  if (pStats)
    pStats->Add(static_cast<uint64_t>(us));
  ctx.m_Phase = m_bGameRunning ? PHASE_GAME
                               : PHASE_MENU; // between calls (the UI, a toggle)
  ctx.m_pCurrent = nullptr;

  if (r.m_Status == CCallResult::CALL_OK ||
      r.m_Status == CCallResult::CALL_NO_EXPORT)
    return true;
  std::string in = ctx.m_FaultIn.empty() ? pName : ctx.m_FaultIn;
  std::string what;
  if (!ctx.m_FaultWhat.empty())
    what = ctx.m_FaultWhat;
  else if (r.m_Status == CCallResult::CALL_LIMIT_REACHED)
    what = "instruction limit reached (" + std::to_string(limit) + ")";
  else
    what = r.m_Message;
  OnFault(m, in.c_str(), what);
  return false;
}

void CModManager::FaultInCall(CModContext &ctx, const char *pWhere,
                              const std::string &what) {
  if (ctx.m_FaultIn.empty()) {
    ctx.m_FaultIn = pWhere;
    ctx.m_FaultWhat = what;
  }
  if (ctx.m_pInstance)
    ctx.m_pInstance->Terminate(what);
}

void CModManager::OnFault(CModRecord &m, const char *pIn,
                          const std::string &what) {
  ++m.m_nFaults;
  if (m.m_nFaults == 1)
    m_Log(LOG_LEVEL_ERROR, "MOD_FAULT",
          "id=" + m.m_Id + " in=" + pIn + " fault=" + QuoteField(what) +
              " action=disabled");
  Unload(m, false);
  m.m_State = MOD_STATE_FAILED;
  m.m_Failure = what;
  m_Log(LOG_LEVEL_INFO, "MOD_DISABLED",
        "id=" + m.m_Id + " by=fault"); // for this session only
}

void CModManager::ReleaseHandles(OwnerId owner) {
  m_Blips.RemoveOwner(
      owner, [&](int32_t &gameBlip) { m_Backend.BlipRemove(gameBlip); });
  m_Textures.RemoveOwner(owner);
  m_Pages.RemoveOwner(owner);
  m_Debug.RemoveOwner(owner);
  m_Notifications.erase(std::remove_if(m_Notifications.begin(),
                                       m_Notifications.end(),
                                       [&](const CNotification &n) {
                                         return n.m_Owner == owner;
                                       }),
                        m_Notifications.end());
  bool changed = false;
  for (auto &sets : m_aPolicySets) {
    auto before = sets.size();
    sets.erase(
        std::remove_if(sets.begin(), sets.end(),
                       [&](const CPolicySet &s) { return s.m_Owner == owner; }),
        sets.end());
    changed |= sets.size() != before;
  }
  if (changed)
    RecomputePolicy();
}

void CModManager::Unload(CModRecord &m, bool callUnloading) {
  if (!m.m_Instance)
    return;
  if (callUnloading)
    Call(m, EVENT_UNLOADING, {}, PHASE_UNLOADING);
  if (m.m_Settings.Dirty())
    m.m_Settings.Save(m_Config.m_Paths.SettingsFile(m.m_Id));
  if (m.m_Context)
    ReleaseHandles(m.m_Context->m_Owner);
  m.m_Instance.reset();
  m.m_Module.reset();
  m.m_Context.reset();
  m.m_bGameStarted = false;
  if (m.m_State == MOD_STATE_RUNNING)
    m.m_State = MOD_STATE_CHECKED;
  m_Log(LOG_LEVEL_INFO, "MOD_UNLOADED", "id=" + m.m_Id);
}

void CModManager::Frame(float dt) {
  if (!m_Runtime)
    return;
  bool running = m_Backend.GameRunning();
  if (!running && m_bGameRunning)
    GameEnd();
  if (running && !m_bGameRunning) {
    m_bGameRunning = true;
    for (auto &m : m_Mods)
      if (m->m_State == MOD_STATE_RUNNING) {
        m->m_bGameStarted = true;
        m->m_Context->m_Phase = PHASE_GAME;
        Call(*m, EVENT_GAME_START, {CValue::FromI32(0)}, PHASE_GAME);
      }
  }
  if (!running)
    return;
  ++m_nFrames;
  for (auto &m : m_Mods)
    if (m->m_State == MOD_STATE_RUNNING && m->m_bGameStarted)
      Call(*m, EVENT_FRAME, {CValue::FromF32(dt)}, PHASE_GAME);
}

void CModManager::GameEnd() {
  if (!m_Runtime || !m_bGameRunning)
    return;
  for (auto &m : m_Mods)
    if (m->m_State == MOD_STATE_RUNNING && m->m_bGameStarted) {
      Call(*m, EVENT_GAME_END, {}, PHASE_GAME);
      m->m_bGameStarted = false;
    }
  m_bGameRunning = false;
  for (auto &m : m_Mods)
    if (m->m_Context)
      m->m_Context->m_Phase = PHASE_MENU;
  // data-model.md "Handles": blips go with the game
  for (size_t i = 0; i < m_Mods.size(); ++i)
    m_Blips.RemoveOwner(static_cast<OwnerId>(i),
                        [&](int32_t &b) { m_Backend.BlipRemove(b); });
}

void CModManager::DebugAction(OwnerId owner, int32_t id) {
  CModRecord *pM = Record(owner);
  if (!pM || pM->m_State != MOD_STATE_RUNNING)
    return;
  Call(*pM, EVENT_DEBUG_ACTION, {CValue::FromI32(id)},
       m_bGameRunning ? PHASE_GAME : PHASE_MENU);
}

namespace {

// Where a debug entry's value lives in its mod's memory, or nullptr
uint8_t *DebugBytes(CModManager &m, OwnerId owner, Handle entry,
                    uint32_t size) {
  const CDebugEntry *pE = m.DebugEntries().Get(owner, entry);
  CModRecord *pR = m.Record(owner);
  if (!pE || pE->m_Kind == DEBUG_KIND_ACTION || !pR ||
      pR->m_State != MOD_STATE_RUNNING || !pR->m_Instance)
    return nullptr;
  if (size > pE->m_nCapacity)
    return nullptr;
  return pR->m_Instance->Native(pE->m_nOffset, size);
}

} // namespace

bool CModManager::DebugRead(OwnerId owner, Handle entry, void *pOut,
                            uint32_t size) {
  const uint8_t *p_ = DebugBytes(*this, owner, entry, size);
  if (!p_)
    return false;
  std::memcpy(pOut, p_, size);
  return true;
}

bool CModManager::DebugWrite(OwnerId owner, Handle entry, const void *pIn,
                             uint32_t size) {
  uint8_t *p_ = DebugBytes(*this, owner, entry, size);
  if (!p_)
    return false;
  std::memcpy(p_, pIn, size);
  return true;
}

void CModManager::Stop() {
  if (!m_Runtime)
    return;
  GameEnd();
  for (auto &m : m_Mods) {
    if (m->m_State == MOD_STATE_RUNNING)
      Unload(*m, true);
    if (!m->m_bRan)
      continue;
    const CCallStats &f = m->m_aStats[static_cast<int>(EVENT_FRAME)];
    m_Log(LOG_LEVEL_INFO, "MOD_STATS",
          "id=" + m->m_Id + " frames=" + std::to_string(f.m_nCalls) +
              " avg_us=" +
              std::to_string(f.m_nCalls ? f.m_nTotalUs / f.m_nCalls : 0) +
              " max_us=" + std::to_string(f.m_nMaxUs) +
              " faults=" + std::to_string(m->m_nFaults));
  }
  m_Mods.clear();
  m_LuaRuntime.reset(); // after every instance of them, before the engine
  m_JsRuntime.reset();
  if (m_Policy != CGangPolicy::GameDefault()) {
    m_Policy = CGangPolicy::GameDefault();
    m_Backend.ApplyGangPolicy(m_Policy);
  }
  m_Runtime.reset();
}

// --- enable and disable (research R12) ---

void CModManager::SaveEnabledStates() {
  auto states = LoadEnabled(
      m_Config.m_Paths.EnabledFile()); // keep the entries of absent mods
  for (auto &m : m_Mods)
    if (m->m_State != MOD_STATE_FAILED || m->m_nFaults > 0)
      states[m->m_Id] = m->m_bEnabled;
  SaveEnabled(m_Config.m_Paths.EnabledFile(), states);
}

bool CModManager::SetEnabled(std::string_view id, bool on, std::string *pWhy) {
  auto no = [&](const char *pReason) {
    if (pWhy)
      *pWhy = pReason;
    return false;
  };
  if (!m_Runtime)
    return no("mods are unavailable");
  CModRecord *pM = Find(id);
  if (!pM)
    return no("no such mod");
  const bool checkFailed =
      pM->m_State == MOD_STATE_FAILED && pM->m_nFaults == 0;
  if (checkFailed)
    return no("the mod failed its checks");
  if (on) {
    if (pM->m_State == MOD_STATE_RUNNING)
      return no("already on");
    pM->m_bEnabled = true;
    pM->m_State = MOD_STATE_CHECKED;
    pM->m_Failure.clear();
    SaveEnabledStates();
    m_Log(LOG_LEVEL_INFO, "MOD_ENABLED", "id=" + pM->m_Id + " by=player");
    Load(*pM);
    if (pM->m_State == MOD_STATE_RUNNING && m_bGameRunning) {
      pM->m_bGameStarted = true;
      Call(*pM, EVENT_GAME_START, {CValue::FromI32(1)}, PHASE_GAME);
    }
    return true;
  }
  if (!pM->m_bEnabled && pM->m_State == MOD_STATE_DISABLED)
    return no("already off");
  if (pM->m_State == MOD_STATE_RUNNING)
    Unload(*pM, true);
  pM->m_bEnabled = false;
  pM->m_State = MOD_STATE_DISABLED;
  SaveEnabledStates();
  m_Log(LOG_LEVEL_INFO, "MOD_DISABLED", "id=" + pM->m_Id + " by=player");
  return true;
}

// --- the gang-war policy ---

int32_t CModManager::SetPolicy(OwnerId owner, int field, int value) {
  auto &sets = m_aPolicySets[field];
  bool overridden =
      std::any_of(sets.begin(), sets.end(), [&](const CPolicySet &s) {
        return s.m_Owner != owner && s.m_nValue != value;
      });
  sets.erase(
      std::remove_if(sets.begin(), sets.end(),
                     [&](const CPolicySet &s) { return s.m_Owner == owner; }),
      sets.end());
  sets.push_back({owner, value, ++m_nPolicySeq});
  RecomputePolicy();
  return overridden ? HOST_OVERRIDDEN : HOST_OK;
}

void CModManager::RecomputePolicy() {
  CGangPolicy p = CGangPolicy::GameDefault();
  auto latest = [&](int field) -> const CPolicySet * {
    const CPolicySet *pBest = nullptr;
    for (const CPolicySet &s : m_aPolicySets[field])
      if (!pBest || s.m_nSeq > pBest->m_nSeq)
        pBest = &s;
    return pBest;
  };
  for (int g = 0; g < GANG_COUNT; ++g)
    if (const CPolicySet *pS = latest(FieldOfGang(g)))
      p.m_Fightable[static_cast<size_t>(g)] = pS->m_nValue != 0;
  if (const CPolicySet *pS = latest(FIELD_DEFENSIVE))
    p.m_bDefensiveWarsAnywhere = pS->m_nValue != 0;
  if (const CPolicySet *pS = latest(FIELD_COLOUR))
    p.m_nZoneColourMode = pS->m_nValue;
  if (p != m_Policy) {
    m_Policy = p;
    m_Backend.ApplyGangPolicy(m_Policy);
  }
}

int32_t CModManager::SetPolicyFightable(OwnerId owner, int gang, bool on) {
  return SetPolicy(owner, FieldOfGang(gang), on ? 1 : 0);
}
int32_t CModManager::SetPolicyDefensive(OwnerId owner, bool on) {
  return SetPolicy(owner, FIELD_DEFENSIVE, on ? 1 : 0);
}
int32_t CModManager::SetPolicyColour(OwnerId owner, int mode) {
  return SetPolicy(owner, FIELD_COLOUR, mode);
}

} // namespace gtasamf::mods
