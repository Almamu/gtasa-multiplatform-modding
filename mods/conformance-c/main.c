/* 006 T023: the C conformance mod. The checks are in conformance_checks.h
 * (shared with C++). */
#define CONFORMANCE_LANG "c"
#include "conformance_checks.h"

void gtasamf_on_loaded(int32_t api_minor) { conformance_on_loaded(api_minor); }
void gtasamf_on_game_start(int32_t started_mid_game) {
  conformance_on_game_start(started_mid_game);
}
void gtasamf_on_frame(float dt) { conformance_on_frame(dt); }
void gtasamf_on_game_end(void) { conformance_on_game_end(); }
void gtasamf_on_debug_action(int32_t id) { conformance_on_debug_action(id); }
void gtasamf_on_unloading(void) { conformance_on_unloading(); }
