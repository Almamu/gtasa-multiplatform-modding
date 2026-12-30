/* 006 T036: uses handles that don't exist: GTASAMF_E_HANDLE, and the mod keeps
 * running. */
#include "gtasamf_rt.h"
#include <gtasamf/mod/gtasamf.h>
void gtasamf_on_loaded(int32_t api_minor) {
  (void)api_minor;
  gtasamf_logf(GTASAMF_LOG_INFO, "texture_free(12345)=%d",
               gtasamf_texture_free(12345));
  gtasamf_logf(GTASAMF_LOG_INFO, "texture_free(0)=%d", gtasamf_texture_free(0));
}
static int frames;
void gtasamf_on_frame(float dt) {
  (void)dt;
  if (++frames == 3)
    gtasamf_logf(GTASAMF_LOG_INFO, "still running");
}
