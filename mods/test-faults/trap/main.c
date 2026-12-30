/* 006 T036: traps (unreachable) in its third on_frame. */
#include <gtasamf/mod/gtasamf.h>
static int frames;
void gtasamf_on_frame(float dt) {
  (void)dt;
  if (++frames == 3)
    __builtin_trap();
}
