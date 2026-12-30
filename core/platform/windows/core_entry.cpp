// Windows backend of the loader <-> core boundary (contracts/loader-core-abi.md, 1.1 delta).
// Two variants are built from this file:
// - gtasamf-core.dll (ASI path, PC 1.0 x86): identifies the game by the SHA-256 of its exe and
//   never reads a host declaration (research R3);
// - gtasamf_embed (GTASAMF_EMBEDDED, linked into a host): identifies the game from the host's
//   declaration and never hashes the exe.
// start() never modifies the game, creates no threads and loads no DLLs (it may run under the
// Windows loader lock): the session log's writer thread starts only with a line logged after
// start() has returned (common/session_log.h). C++ exceptions and SEH faults are contained at the
// boundary.

#include <cstdio>
#include <filesystem>
#include <string>
#include <windows.h>

#include "common/core_start.h"
#include "common/mods/mods_session.h"
#include "gtasamf/boundary.h"
#include "log_sink_win32.h"

#if defined(GTASAMF_EMBEDDED)
#include "common/declared_build.h"
#else
#include "common/build_catalog.h"
#include "exe_fingerprint.h"
#include "symbols_win32.h"
#include <memory>

#include "hook_dispatch.h"
#include "hook_patch_win32.h"
#include "pc_game_backend.h"
#include "pc_ui.h"
#include "pc_resources.h"
#endif

#ifndef GTASAMF_CORE_VERSION
#define GTASAMF_CORE_VERSION "0.0.0"
#endif
#ifndef GTASAMF_CORE_REVISION
#define GTASAMF_CORE_REVISION "unknown"
#endif

namespace gtasamf::pc {
namespace {

std::string hex32(std::uint32_t v)
{
    char buf[11];
    std::snprintf(buf, sizeof(buf), "0x%08x", v);
    return buf;
}

#if !defined(GTASAMF_EMBEDDED)
std::string utf8(const wchar_t* w)
{
    if (!w || !*w) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    if (n <= 1) return {};
    std::string s(static_cast<std::size_t>(n - 1), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
    return s;
}

// The PC DLL: SHA-256 of the running exe against the build catalog (001).
Identification identify_exe(std::optional<Sha256Digest>& exe_sha, std::string& build_name)
{
    std::string error;
    std::optional<Fingerprint> fp = fingerprint_game_exe(error);
    if (!fp)
        return {{CoreOutcome::Failed, LogLevel::Error, error},
                "source=exe-hash platform=pc-win32-x86 error=\"" + error + "\""};
    exe_sha = fp->sha256; // kept for the symbols step (003 research R7)

    BuildMatch match = classify(fp->sha256, fp->platform, builtin_catalog());
    std::string detected = std::string("source=exe-hash platform=") + to_string(fp->platform) +
                           " sha256=" + to_hex(fp->sha256) + " class=" + to_string(match.kind);
    if (match.entry) detected += std::string(" name=\"") + match.entry->name + "\"";
    if (match.entry) build_name = match.entry->name;
    detected += " pe_timestamp=" + hex32(fp->pe_timestamp) +
                " image_size=" + std::to_string(fp->image_size) +
                " hash_ms=" + std::to_string(fp->hash_ms) + " exe=" + utf8(fp->exe_path.c_str());
    return {decide_startup(match), detected};
}
#endif

// How stop() leaves the session log's writer thread. The embedded core stops at the game's exit
// (or atexit) and joins it. The DLL stops in DllMain, under the loader lock, where a thread can't
// finish: it isn't joined, and at process exit it is already gone.
#if defined(GTASAMF_EMBEDDED)
SessionLog::CloseMode g_close_mode = SessionLog::CloseMode::Join;
#else
SessionLog::CloseMode g_close_mode = SessionLog::CloseMode::Detach;
#endif

#if !defined(GTASAMF_EMBEDDED)
// 008: the game's folder (the exe's), where its relative paths and archives start
std::filesystem::path exe_folder()
{
    wchar_t buf[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
    return n ? std::filesystem::path(std::wstring(buf, n)).parent_path() : std::filesystem::current_path();
}
#endif

class Win32Services final : public PlatformServices {
public:
    void open_log(const gtasamf_loader_info& info) override
    {
        log_.open(open_log_file(reinterpret_cast<const wchar_t*>(info.log_path)),
                  host_log_from(info));
    }
    void write(LogLevel level, std::string_view event, std::string_view message) override
    {
        log_.write(level, event, message);
    }
    void close_log() override { log_.close(g_close_mode); }
    void log_async() override { log_.go_async(); }
    void log_sync() override { log_.go_sync(); }
    void flush_log() override { log_.flush(); }
    Identification identify(const gtasamf_loader_info& info) override
    {
#if defined(GTASAMF_EMBEDDED)
        return identify_declared(info);
#else
        (void)info; // the DLL never trusts a declaration (FR-009)
        return identify_exe(exe_sha_, build_name_);
#endif
    }
    // 006: <game folder>\\mods, and gtasamf's state where its log is (gtasamf\\, or 001's fallback)
    std::optional<mods::StoragePaths> mod_paths(const gtasamf_loader_info& info) override
    {
        wchar_t exe[MAX_PATH * 2];
        DWORD n = GetModuleFileNameW(nullptr, exe, static_cast<DWORD>(sizeof exe / sizeof exe[0]));
        if (n == 0 || n >= sizeof exe / sizeof exe[0]) return std::nullopt;
        std::filesystem::path game = std::filesystem::path(exe).parent_path();
        std::filesystem::path state = game / L"gtasamf";
        if (info.log_path && info.log_path[0])
            state = std::filesystem::path(reinterpret_cast<const wchar_t*>(info.log_path)).parent_path().parent_path();
        return mods::StoragePaths{game / L"mods", state};
    }
#if !defined(GTASAMF_EMBEDDED)
    // 003: the game build's symbols file next to the exe, for the exe that was hashed.
    SymbolsLoad load_symbols(const Identification&) override
    {
        if (!exe_sha_) return {}; // can't happen: only a hashed, supported build gets here
        return load_symbols_win32(*exe_sha_);
    }
#if defined(GTASAMF_TEST_SYMBOL_PROBE)
    void after_symbols(const SymbolTable& table) override { run_symbols_probe(table, *this); }
#endif
    // 004: the lifecycle hooks, installed on the thread that owns the game's window (research R4)
    std::vector<HookLogLine> install_hooks(const SymbolTable& table) override
    {
        patcher_ = std::make_unique<Win32CodePatcher>(game_window_thread());
        registry_ = std::make_unique<HookRegistry>(*patcher_);
        backend_.init(table); // 006: what mods read, by name from the symbols file
        backend_.gang_wars().set_patcher(patcher_.get(), [this](const HookLogLine& l) { write(l.level, l.event, l.message); });
        have_backend_ = true;
        dispatch_.registry = registry_.get();
        dispatch_.work = &phase_work;
        dispatch_.fault = &phase_fault;
        dispatch_.user = this;
        LookupResult frames = table.lookup(kFrameCounterSymbol);
        dispatch_.frame_counter = frames.status == LookupStatus::Found
                                      ? reinterpret_cast<const volatile std::uint32_t*>(
                                            static_cast<std::uintptr_t>(frames.address))
                                      : nullptr;
        set_dispatch(&dispatch_);
        registry_->install_all(pc_hook_specs(),
                               [&table](std::string_view n) { return table.lookup(n); });
        std::vector<HookLogLine> lines;
        for (const HookTarget& t : registry_->targets()) lines.push_back(format_hook_line(t));
        // 008: the resource packs' hooks (contracts/embed-resources.md), each kind on its own
        resources_.install(*patcher_, table, exe_folder(), [&lines](const HookLogLine& l) { lines.push_back(l); });
        // 005: the UI, once both of its after-hooks are in
        std::string refused;
        for (HookPointId p : {HookPointId::Menu, HookPointId::Input})
            if (refused.empty() && registry_->point_state(p) != PointState::Installed) refused = to_string(p);
        ui_.init(table, refused.empty(), refused, {GTASAMF_CORE_VERSION, GTASAMF_CORE_REVISION, build_name_},
                 [this](LogLevel l, const char* e, const std::string& m) { write(l, e, m); }, lines);
        return lines;
    }
    mods::GameBackend* game_backend() override { return have_backend_ ? &backend_ : nullptr; }
    resources::session::Kinds resource_kinds() override { return resources_.kinds(); }
    resources::StreamingAccess* resource_streaming() override { return resources_.streaming(); }
    std::vector<HookLogLine> remove_hooks() override
    {
        if (!registry_) return {};
        backend_.gang_wars().remove(); // 006: the gang-war replace hooks, if a policy still had them in
        std::vector<HookLogLine> resource_lines;
        resources_.remove([&resource_lines](const HookLogLine& l) { resource_lines.push_back(l); }); // 008
        registry_->remove_all();
        const long long frames = game_frames();
        set_dispatch(nullptr);
        ui_.shutdown(false); // RW is gone by now if CGame::Shutdown didn't run first
        patcher_->shutdown();
        std::vector<HookLogLine> lines;
        for (const HookTarget& t : registry_->targets())
            if (t.state == TargetState::Removed || t.state == TargetState::RestoreFailed)
                lines.push_back(format_hook_removed(t, frames));
        lines.insert(lines.end(), resource_lines.begin(), resource_lines.end());
        return lines;
    }
#endif

private:
#if !defined(GTASAMF_EMBEDDED)
    // research R6: what each phase does in this feature (logged off the game's thread, async)
    static void phase_work(HookPointId point, std::size_t target, void* user)
    {
        auto* self = static_cast<Win32Services*>(user);
        if (point == HookPointId::Input) return self->ui_.after_update_pads();
        if (point == HookPointId::Menu) return self->ui_.after_draw_menu();
        if (point == HookPointId::HudDraw) return self->ui_.after_hud_draw(); // 006: toasts in play
        // 006: the mods' game end, at the start of CGame::Shutdown and ShutDownForRestart (both targets)
        if (point == HookPointId::GameShutdown) mods::session::game_end();
        // CGame::Shutdown (not ShutDownForRestart): free the UI's rasters while RW is still open
        if (point == HookPointId::GameShutdown && target == 2) self->ui_.shutdown(true);
        if (point == HookPointId::PerFrame) {
            mods::session::frame(); // 006: the start of CGame::Process
            resources::session::frame(); // 008: a pending pack change, live
            if (self->per_frame_seen_) return;
            self->per_frame_seen_ = true;
            self->write(LogLevel::Info, "PHASE", "point=per-frame first");
            return;
        }
        self->write(LogLevel::Info, "PHASE", std::string("point=") + to_string(point));
    }
    static void phase_fault(HookPointId point, const char* what, void* user)
    {
        static_cast<Win32Services*>(user)->write(
            LogLevel::Error, "HOOK_FAULT",
            std::string("point=") + to_string(point) + " fault=" + what + " action=disabled");
    }
#endif

    SessionLog log_{&local_time};
#if !defined(GTASAMF_EMBEDDED)
    std::optional<Sha256Digest> exe_sha_;
    std::unique_ptr<Win32CodePatcher> patcher_;
    std::unique_ptr<HookRegistry> registry_;
    DispatchContext dispatch_;
    bool per_frame_seen_ = false;
    std::string build_name_;
    PcUi ui_;
    PcGameBackend backend_;
    bool have_backend_ = false;
    PcResources resources_; // 008
#endif
};

Win32Services g_services;
CoreSession g_session(g_services);

// SEH faults are contained too. Kept in frames without C++ objects, as __try requires.
gtasamf_i32 start_seh(const gtasamf_loader_info* info, unsigned long* fault)
{
    __try {
        return g_session.start_guarded(info);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        *fault = GetExceptionCode();
        return -1;
    }
}

gtasamf_i32 GTASAMF_CDECL start_entry(const gtasamf_loader_info* info)
{
    unsigned long fault = 0;
    gtasamf_i32 rc = start_seh(info, &fault);
    if (rc == -1) {
        g_session.on_internal_fault("(seh " + hex32(fault) + ")");
        return GTASAMF_START_FAILED;
    }
    return rc;
}

void stop_seh()
{
    __try {
        g_session.stop_guarded();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
}

void GTASAMF_CDECL stop_entry(void) { stop_seh(); }

const gtasamf_core_api g_api = {
    sizeof(gtasamf_core_api),
    GTASAMF_ABI_MAJOR,
    GTASAMF_ABI_MINOR,
    GTASAMF_CORE_VERSION,
    &start_entry,
    &stop_entry,
};

} // namespace
} // namespace gtasamf::pc

#if !defined(GTASAMF_EMBEDDED)
// Called from DllMain on DLL_PROCESS_DETACH. At process exit the loader no longer calls into the
// core (001 research R5), so the core records its own shutdown here.
void gtasamf_core_on_process_detach(bool process_exit)
{
    if (process_exit) gtasamf::pc::g_close_mode = gtasamf::SessionLog::CloseMode::Abandon;
    gtasamf::pc::stop_seh();
}
#endif

extern "C" GTASAMF_CORE_EXPORT const gtasamf_core_api* GTASAMF_CDECL
gtasamf_core_query(gtasamf_u16 /*loader_abi_major*/, gtasamf_u16 /*loader_abi_minor*/)
{
    return &gtasamf::pc::g_api;
}
