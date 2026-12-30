/* 006 T036: an endless loop in its third on_frame (the instruction limit ends
 * it). */
#include <gtasamf/mod/gtasamf.h>
static int frames;
static volatile int spin = 1;
void gtasamf_on_frame(float dt) {
  (void)dt;
  if (++frames == 3)
    while (spin) {
    }
}
