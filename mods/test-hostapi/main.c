/* 006 T041: host-interface scenarios the conformance mods don't cover, chosen
 * by the setting "scenario" (and "value"): limits, unavailable capabilities,
 * the shared gang policy. Each result is logged as "<what>=<value>" for
 * tests/host/test_mods_hostapi.cpp to check. */
#include <gtasamf/mod/gtasamf.h>

#include "gtasamf_rt.h"

#define S(lit) lit, (uint32_t)(sizeof(lit) - 1)

static char scenario[32];
static int32_t value;

static int is(const char *s) { return strcmp(scenario, s) == 0; }

static void limits(void) {
  int32_t r = 0, n = 0, i;
  gtasamf_handle h;
  gtasamf_vec3 at = {1, 2, 3};
  static char long_text[300];
  gtasamf_page_item items[65];

  while ((r = gtasamf_blip_add(&at, GTASAMF_BLIP_MARKER, 0, &h)) == GTASAMF_OK)
    ++n;
  gtasamf_logf(GTASAMF_LOG_INFO, "blips=%d then=%d", n, r);
  n = 0;
  while ((r = gtasamf_texture_load(S("icon.png"), &h)) == GTASAMF_OK)
    ++n;
  gtasamf_logf(GTASAMF_LOG_INFO, "textures=%d then=%d", n, r);
  n = 0;
  while ((r = gtasamf_notify(S("toast"), 0, 2.0f)) == GTASAMF_OK)
    ++n;
  gtasamf_logf(GTASAMF_LOG_INFO, "notifications=%d then=%d", n, r);

  memset(long_text, 'x', sizeof long_text);
  gtasamf_logf(GTASAMF_LOG_INFO, "notify_257=%d",
               gtasamf_notify(long_text, 257, 0, 2.0f));
  gtasamf_logf(GTASAMF_LOG_INFO, "notify_256_ok_or_limit=%d",
               gtasamf_notify(long_text, 256, 0, 2.0f));
  gtasamf_logf(GTASAMF_LOG_INFO, "notify_10.5s=%d",
               gtasamf_notify(S("x"), 0, 10.5f));
  gtasamf_logf(GTASAMF_LOG_INFO, "page_title_65=%d",
               gtasamf_page_create(long_text, 65, &h));
  gtasamf_logf(GTASAMF_LOG_INFO, "page_title_64=%d",
               r = gtasamf_page_create(long_text, 64, &h));
  for (i = 0; i < 65; ++i) {
    items[i].kind = GTASAMF_ITEM_TEXT;
    items[i].texture = 0;
    items[i].text = (int32_t)(uintptr_t)long_text;
    items[i].text_len = 10;
  }
  gtasamf_logf(GTASAMF_LOG_INFO, "page_items_65=%d",
               gtasamf_page_set_items(h, items, 65));
  gtasamf_logf(GTASAMF_LOG_INFO, "page_items_64=%d",
               gtasamf_page_set_items(h, items, 64));
  items[0].text_len = 257;
  gtasamf_logf(GTASAMF_LOG_INFO, "page_item_text_257=%d",
               gtasamf_page_set_items(h, items, 1));
}

static void textures(void) {
  gtasamf_handle h;
  gtasamf_logf(GTASAMF_LOG_INFO, "max_1024=%d",
               gtasamf_texture_load(S("max.png"), &h));
  gtasamf_logf(GTASAMF_LOG_INFO, "too_wide=%d",
               gtasamf_texture_load(S("too-wide.png"), &h));
  gtasamf_logf(GTASAMF_LOG_INFO, "not_png=%d",
               gtasamf_texture_load(S("bad.png"), &h));
  gtasamf_logf(GTASAMF_LOG_INFO, "absolute=%d",
               gtasamf_texture_load(S("/etc/passwd"), &h));
}

void gtasamf_on_loaded(int32_t api_minor) {
  int32_t len = 0;
  (void)api_minor;
  gtasamf_setting_get_str(S("scenario"), S(""), scenario, sizeof scenario - 1,
                          &len);
  if (len >= 0 && len < (int32_t)sizeof scenario)
    scenario[len] = 0;
  gtasamf_setting_get_i32(S("value"), 0, &value);
  if (is("policy"))
    gtasamf_logf(GTASAMF_LOG_INFO, "set_fightable=%d",
                 gtasamf_gangs_set_fightable(GTASAMF_GANG_GROVE, value));
  if (is("textures"))
    textures();
}

void gtasamf_on_game_start(int32_t mid_game) {
  gtasamf_vec3 v;
  float f;
  int32_t n;
  (void)mid_game;
  if (is("limits"))
    limits();
  if (is("unavailable")) {
    gtasamf_logf(GTASAMF_LOG_INFO, "capability_player=%d",
                 gtasamf_capability(GTASAMF_CAP_PLAYER));
    gtasamf_logf(GTASAMF_LOG_INFO, "player_position=%d",
                 gtasamf_player_position(&v));
    gtasamf_logf(GTASAMF_LOG_INFO, "stat_get=%d", gtasamf_stat_get(1, &f));
    gtasamf_logf(GTASAMF_LOG_INFO, "zone_count=%d", gtasamf_zone_count(&n));
    gtasamf_logf(GTASAMF_LOG_INFO, "notify=%d",
                 gtasamf_notify(S("x"), 0, 2.0f));
    gtasamf_logf(GTASAMF_LOG_INFO, "help_message=%d",
                 gtasamf_help_message(S("x")));
    gtasamf_logf(GTASAMF_LOG_INFO, "setting_set_i32=%d",
                 gtasamf_setting_set_i32(S("still"), 1));
  }
  if (is("no-player"))
    gtasamf_logf(GTASAMF_LOG_INFO, "player_health=%d",
                 gtasamf_player_health(&f));
}
