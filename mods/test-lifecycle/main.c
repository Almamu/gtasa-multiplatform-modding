/* 006 T018: logs each lifecycle event, every 100th frame, and one phase check
 * per phase. */
#include <gtasamf/mod/gtasamf.h>

#include "gtasamf_rt.h"

static int frames;

void gtasamf_on_loaded(int32_t api_minor) {
  int64_t t;
  gtasamf_logf(GTASAMF_LOG_INFO, "on_loaded api_minor=%d api=%x", api_minor,
               gtasamf_api_version());
  /* game_time_ms is M/G only: in loading it must answer GTASAMF_E_PHASE */
  gtasamf_logf(GTASAMF_LOG_INFO, "phase loading game_time_ms=%d",
               gtasamf_game_time_ms(&t));
}

void gtasamf_on_game_start(int32_t started_mid_game) {
  int32_t f = -1;
  float health = 0;
  int32_t r = gtasamf_player_health(&health);
  gtasamf_frame_counter(&f);
  gtasamf_logf(
      GTASAMF_LOG_INFO,
      "on_game_start mid_game=%d running=%d health_status=%d health=%d",
      started_mid_game, gtasamf_game_running(), r, (int)health);
  frames = 0;
}

void gtasamf_on_frame(float dt) {
  ++frames;
  if (frames % 100 == 0)
    gtasamf_logf(GTASAMF_LOG_INFO, "on_frame n=%d dt_ms=%d", frames,
                 (int)(dt * 1000.0f));
}

void gtasamf_on_game_end(void) {
  gtasamf_logf(GTASAMF_LOG_INFO, "on_game_end frames=%d", frames);
}

void gtasamf_on_unloading(void) {
  int32_t f;
  /* frame_counter is M/G only: in unloading it must answer GTASAMF_E_PHASE */
  gtasamf_logf(GTASAMF_LOG_INFO,
               "on_unloading phase unloading frame_counter=%d",
               gtasamf_frame_counter(&f));
}
