/* 006 T036: passes a pointer outside its memory in its third on_frame (a fatal
 * argument). */
#include <gtasamf/mod/gtasamf.h>
static int frames;
void gtasamf_on_frame(float dt) {
  (void)dt;
  if (++frames == 3)
    gtasamf_log(GTASAMF_LOG_INFO, (const char *)0xFFFFFF00u, 1000);
}
