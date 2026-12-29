// Spec 008 on retail PC 1.0: the resource packs' hooks and the streaming table over named data
// (contracts/embed-resources.md). Every target is a function start or a datum from the symbols file,
// named by key (GTASAMF_SYMBOL); a kind is available only if all of its targets and data resolve.
#pragma once

#include <filesystem>
#include <functional>
#include <memory>
#include <vector>

#include "common/hook_registry.h"
#include "common/resources/resource_backend.h"
#include "common/resources/resources_session.h"
#include "common/symbol_table.h"

namespace gtasamf::pc {

class PcResources {
public:
    using Log = std::function<void(const HookLogLine&)>;

    // Hooks the targets of the archives and loose kinds (sounds and tracks come with T032); logs a
    // HOOK line per target.
    void install(CodePatcher& patcher, const SymbolTable& table, const std::filesystem::path& game_root, Log log);
    void remove(Log log);

    resources::session::Kinds kinds() const { return kinds_; }
    resources::StreamingAccess* streaming();

private:
    resources::session::Kinds kinds_;
    std::unique_ptr<HookRegistry> archives_, loose_;
};

} // namespace gtasamf::pc
