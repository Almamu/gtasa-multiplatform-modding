/* 007 T015: a compiled mod importing gtasamf_rt.game_value, which only
 * gtasamf's own language runtimes may import (contracts/bindings.md): it must
 * be rejected at load, as for file_read. */
#include <gtasamf/mod/gtasamf.h>
__attribute__((import_module("gtasamf_rt"), import_name("game_value"))) int32_t
rt_game_value(const char *set, uint32_t set_len, const char *name,
              uint32_t name_len, int32_t *out_value);
void gtasamf_on_loaded(int32_t api_minor) {
  int32_t v = 0;
  (void)api_minor;
  rt_game_value("weapon_types", 12, "ak47", 4, &v);
}
