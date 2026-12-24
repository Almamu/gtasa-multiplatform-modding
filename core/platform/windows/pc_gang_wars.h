// Retail's side of the gang-war policy (spec 006, research R9, task T045; constitution VIII): the
// core's five gang-war functions (common/mods/gang_wars) reach PC 1.0 through a
// gtasamf_embed_gang_wars filled from the symbols file, and run as **replace** hooks at the start of
// the game's five functions, installed while a mod's policy differs from the game's rules and removed
// when it's back to them. Only function-start hooks and named data: StartOffensiveGangWar is replaced
// only when the symbols file names CGangWars::pDriveByCar, which it resets. PC DLL only.
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "common/hook_registry.h"
#include "common/mods/game_backend.h"
#include "common/symbol_table.h"
#include "gtasamf/embed.h"

namespace gtasamf::pc {

class PcGangWars {
public:
    using Log = std::function<void(const HookLogLine&)>;

    // Resolves the names; false (the gangs capability off) when one the four always-replaced
    // functions need is missing.
    bool init(const SymbolTable& table);
    bool available() const { return available_; }
    // Where the hooks go and where their HOOK lines are written; set once the patcher exists.
    void set_patcher(CodePatcher* patcher, Log log);
    // Installs the replace hooks when the policy first differs from the game's, removes them when
    // it's back.
    void apply(const mods::GangPolicy& policy);
    // At stop: every hook removed (HOOK_REMOVED lines).
    void remove();

private:
    bool available_ = false;
    bool start_war_ = false; // pDriveByCar is in the symbols file
    gtasamf_embed_gang_wars access_{};
    std::vector<std::pair<std::string, std::uint64_t>> functions_; // the five, by name
    CodePatcher* patcher_ = nullptr;
    Log log_;
    std::unique_ptr<HookRegistry> registry_;
};

} // namespace gtasamf::pc
