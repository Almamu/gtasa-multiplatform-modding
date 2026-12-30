// The embedded core's UI (specs/005-pause-menu-ui, contracts/embed-ui.md): the
// host's RenderWare arrives at start (Principle VIII's start exception) and the
// host calls the two per-frame functions of gtasamf/embed.h, implemented here,
// in the core, not across the loader <-> core boundary. Compiled only into
// gtasamf_embed.
#pragma once

#include "common/ui/ui.h"
#include "gtasamf/embed.h"

namespace gtasamf::mods {
class GameBackend;
}

// The embed glue, right before it starts the core: the host's table, or NULL
// (copied).
extern "C" void gtasamf_ui_embed_set_rw(const gtasamf_embed_rw *rw);
extern "C" void gtasamf_ui_embed_set_game(const gtasamf_embed_game *game);

namespace gtasamf::ui {

// From the core's start, once the build is supported: starts the UI and logs
// its `UI` line.
void embed_start(const UiInfo &info, Ui::Log log);
// From the core's stop: UI_STATS, then everything freed except RenderWare's
// rasters (RW may be gone).
void embed_stop();

// 006: the mods' game backend over the host's gtasamf_embed_game, or nullptr
// without one.
mods::GameBackend *embed_game_backend();

} // namespace gtasamf::ui
